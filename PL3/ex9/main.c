#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#include <fcntl.h>

#define NUMBERS 1000

typedef struct{
	int arrayMax[10];
}ex9;

int main(){
	int numbers[NUMBERS];
	time_t t;
	
	srand((unsigned)time(&t));
	for(int i=0; i<NUMBERS; i++){
		numbers[i] = 1 + (rand() % 1000);
	}
	
	ex9 *shared_memory;
	int fd;
	int data_size = sizeof(ex9);
	
	if((fd = shm_open("/shared9",  O_CREAT|O_RDWR, S_IRUSR|S_IWUSR)) == -1){
		perror("Error on shm_open(), line 23");
		exit(0);
	}
	
	if(ftruncate(fd, data_size) == -1){
		perror("Error on ftruncate(), line 73");
		exit(0);
	}
	
	shared_memory = (ex9*)mmap(NULL, data_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	
	pid_t pid;
	for(int i=0; i<10; i++){
		pid = fork();
		
		if(pid>0){ //father
			wait(NULL);
		}else{ //children
			int max = 0;
			for(int j = i*100; j < (i*100) + 100; j++){
				if(numbers[j]>max){
					max = numbers[j];
				}
			}
			shared_memory->arrayMax[i] = max;
			printf("Number Max: %d\n", shared_memory->arrayMax[i]);
			
			if(munmap(shared_memory, data_size) < 0){
				perror("Error on munmap(), line 48");
				exit(0);
			}
		
			if(close(fd) < 0){
				perror("Error on close(), line 56");
				exit(0);
			}
			
			exit(0);
		}
		
	}
	
	int max = 0;
	for(int i=0; i<10; i++){
		if(shared_memory->arrayMax[i] > max){
			max = shared_memory->arrayMax[i];
		}
	}
	
	printf("Max Value of Shared Memory: %d\n", max);
	
	if(munmap(shared_memory, data_size) < 0){
		perror("Error on munmap(), line 48");
		exit(0);
	}
	
	if(close(fd) < 0){
		perror("Error on close(), line 56");
		exit(0);
	}
	
	if(shm_unlink("/shared9") < 0){
		perror("Error on shm_unlink(), line 112");
		exit(0);
	}
	
	return 0;
}

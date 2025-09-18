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

#define TIMES 1000000

typedef struct{
	int big;
	int small;
} ex4;


int main(){
	ex4 *shared_memory;
	int fd;
	int data_size = sizeof(ex4);
	
	if((fd = shm_open("/shared4",  O_CREAT|O_RDWR, S_IRUSR|S_IWUSR)) == -1){
		perror("Error on shm_open(), line 66");
		exit(0);
	}
	
	if(ftruncate(fd, data_size) == -1){
		perror("Error on ftruncate(), line 73");
		exit(0);
	}
	
	shared_memory = (ex4*)mmap(NULL, data_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	
	if(shared_memory == NULL){
		perror("Error on mmap(), line 78");
		exit(0);
	}
	
	shared_memory->big = 8000;
	shared_memory->small = 200;
	
	pid_t child = fork();
	
	if(child == -1){
		perror("Error while creating children, line 87");
		
	}else if(child > 0){ //this statement if for children process
		for(int i=0; i<TIMES; i++){
			shared_memory->big--;
			shared_memory->small++;
		}
	
		if(munmap(shared_memory, data_size) < 0){
			perror("Error on munmap(), line 48");
			exit(0);
		}
	
		if(close(fd) < 0){
			perror("Error on close(), line 56");
			exit(0);
		}
		
		exit(0);
		
	}else{ //this statement is for parent process
		for(int i=0; i<TIMES; i++){
			shared_memory->big++;
			shared_memory->small--;
		}
		
		wait(NULL);
		
		printf("Big Value = %d\nSmall Value = %d\n", shared_memory->big, shared_memory->small);
		if(munmap(shared_memory, data_size) < 0){
			perror("Error on munmap(), line 48");
			exit(0);
		}
	
		if(close(fd) < 0){
			perror("Error on close(), line 56");
			exit(0);
		}
	
		if(shm_unlink("/shared4") < 0){
			perror("Error on shm_unlink(), line 112");
			exit(0);
		}
	}
	
	return 0;
}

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
	int occurences[10];
	char filePath[20];
	char search[10][10];
}ex13;

int main(){
	FILE *file;
	ex13 *shared_memory;
	int fd;
	int data_size = sizeof(ex13);
	
	if((fd = shm_open("/shared9",  O_CREAT|O_RDWR, S_IRUSR|S_IWUSR)) == -1){
		perror("Error on shm_open(), line 23");
		exit(0);
	}
	
	if(ftruncate(fd, data_size) == -1){
		perror("Error on ftruncate(), line 73");
		exit(0);
	}
	
	shared_memory = (ex13*)mmap(NULL, data_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if(shared_memory == NULL){
		perror("Error on mmap(), line 78");
		exit(0);
	}
	
	strcpy(shared_memory->filePath, "text.txt");
	strcpy(shared_memory->search[0], "the"); //5 times
	strcpy(shared_memory->search[1], "a"); //10 times
	strcpy(shared_memory->search[2], "by"); //3 times
	strcpy(shared_memory->search[3], "is"); //4 times
	strcpy(shared_memory->search[4], "are"); //5 times
	strcpy(shared_memory->search[5], "as"); //1 time
	strcpy(shared_memory->search[6], "you"); //3 times
	strcpy(shared_memory->search[7], "he"); //7 times
	strcpy(shared_memory->search[8], "she"); //5 times
	strcpy(shared_memory->search[9], "they"); //4 times

	pid_t pid;
	for(int i=0; i<10; i++){
		pid = fork();
		if(pid > 0){ //father
			wait(NULL);
		}else{ //children
			file = fopen(shared_memory->filePath, "r");
			char word[40];
			int count = 0;
			while(fscanf(file,"%s",word) != EOF){
				if(strcmp(word, shared_memory->search[i]) == 0){
					count++;
				}
			}
			shared_memory->occurences[i] = count;
			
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
	
	for(int i=0; i<10; i++){
		printf("%s appeared %d times\n", shared_memory->search[i], shared_memory->occurences[i]);
	}
	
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

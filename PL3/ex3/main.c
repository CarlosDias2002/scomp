#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <time.h>
#include <string.h>

#define STRUCTURES_NUMBER 100000
#define CHILDREN 1

typedef struct {
	int number;
	char string[50];
} ex3;

int makeChilds(int n){
	int pid;
	for(int i=0; i<n; i++){
		pid = fork();
		if(pid<0){
			perror("Error on fork(), line 22");
			exit(0);
		}else{
			return i+1;
		}
	}
	return 0;
}

void deadChilds(int n){
	int keep, status, exitCode;
	for(int i=0; i<n; i++){
		
		keep = wait(NULL);
		if(WIFEXITED(status)){
			exitCode = WEXITSTATUS(status);
			printf("Child %d died with exit code: %d\n", keep, exitCode);
		}
		
	}
}

void fillArray(ex3 *array){
	for(int i=0; i<STRUCTURES_NUMBER; i++){
		ex3 toAdd;
		toAdd.number = i;
		strcpy(toAdd.string,"ISEP-SCOMP 2020");
		array[i] = toAdd;
	}
}

int main(){
	ex3 *shared_memory;
	ex3 array[STRUCTURES_NUMBER];
	int fd;
	int data_size = sizeof(ex3);
	
	clock_t start, end;
	
	//Shared Memory
	printf("SHARED MEMORY\n");
	fd = shm_open("/shared3",  O_CREAT|O_RDWR, S_IRUSR|S_IWUSR);
	
	if(fd == -1){
		perror("Error on shm_open(), line 66");
		exit(0);
	}
	
	if(ftruncate(fd, data_size) == -1){
		perror("Error on ftruncate(), line 73");
		exit(0);
	}
	
	shared_memory = (ex3*) mmap(NULL, data_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	
	if(shared_memory == NULL){
		perror("Error on mmap(), line 78");
		exit(0);
	}
	
	start = clock();
	pid_t child;
	child = fork();
	if(child == -1){
		perror("Error while creating children, line 87");
	}else if(child > 0){ //this statement if for parent process
		wait(NULL);
		end = clock();
		printf("Shared Memory took %f seconds to complete the process\n\n", ((double) (end-start)/CLOCKS_PER_SEC));
		if(munmap(shared_memory, data_size) < 0){
			perror("Error on munmap(), line 100");
			exit(0);
		}
		
		if(close(fd) < 0){
			perror("Error on close(), line 106");
			exit(0);
		}
		
		if(shm_unlink("/shared3") < 0){
			perror("Error on shm_unlink(), line 112");
			exit(1);
		}
	}else{ //this statement is for children process
		fillArray(array);
		if(munmap(shared_memory, data_size) < 0){
			perror("Error on munmap(), line 100");
			exit(0);
		}
		
		if(close(fd) < 0){
			perror("Error on close(), line 106");
			exit(0);
		}
			exit(0);
	}
	
	
	//PIPES
	printf("PIPES\n");
	
	int fdButPipes[2]; 
	//fd[0] - LEITURA
	//fd[1] - ESCRITA
	
	if(pipe(fdButPipes) == -1){
		perror("Error at pipe(), line 125");
		return 1;
	}
	
	child = fork();
	if(child == -1){
		perror("Error while creating children, line 87");
	}
	
	if(child==0){ //leitura
		
		close(fdButPipes[1]); //fecha escrita
		read(fdButPipes[0],array,sizeof(array));
		close(fdButPipes[0]);
		wait(NULL);
		end = clock();
		printf("Pipes took %f seconds to complete the process\n", ((double)(end-start)/CLOCKS_PER_SEC));
		
	}else if(child > 0){ //escrita
		
		close(fdButPipes[0]); //fecha leitura
		write(fdButPipes[1],array, sizeof(array));
		close(fdButPipes[1]);
		exit(0);
		
	}
	
	
	return 0;
}

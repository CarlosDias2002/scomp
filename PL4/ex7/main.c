#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <semaphore.h>

int main(){
	sem_t *sem[3];
	char semNames[3][20];
	
	sprintf(semNames[0],"sem7-0");
	if((sem[0] = sem_open("sem7-0", O_CREAT|O_EXCL, 0644, 1)) == SEM_FAILED){
			perror("Error in sem_open(), line 18");
			exit(1);
	}
	
	for(int i=1; i<3; i++){
		sprintf(semNames[i],"sem7-%d", i);
		if((sem[i] = sem_open(semNames[i], O_CREAT|O_EXCL, 0644, 0)) == SEM_FAILED){
			perror("Error in sem_open(), line 18");
			exit(1);
		}
	}
	
	
	if(fork() == 0){
		sem_wait(sem[0]);
		printf("Sistemas ");
		fflush(stdout);
		sem_post(sem[1]);
		sem_wait(sem[0]);
		printf("a ");
		fflush(stdout);
		sem_post(sem[1]);
		for(int i=0; i<3; i++){
			sem_close(sem[i]);
		}
		exit(0);
	}
	
	if(fork() == 0){
		sem_wait(sem[1]);
		printf("de ");
		fflush(stdout);
		sem_post(sem[2]);
		sem_wait(sem[1]);
		printf("melhor ");
		fflush(stdout);
		sem_post(sem[2]);
		for(int i=0; i<3; i++){
			sem_close(sem[i]);
		}
		exit(0);
	}
	
	if(fork() == 0){
		sem_wait(sem[2]);
		printf("Computadores - ");
		fflush(stdout);
		sem_post(sem[0]);
		sem_wait(sem[2]);
		printf("disciplina! ");
		fflush(stdout);
		for(int i=0; i<3; i++){
			sem_close(sem[i]);
		}
		exit(0);
	}
	
	for(int i = 0; i < 3; i++){
		wait(NULL);
	}
	
	for(int i=0; i<3; i++){
		sem_close(sem[i]);
	}
	
	for(int i=0; i<3; i++){
		if(sem_unlink(semNames[i]) == -1){
			perror("Error on sem_unlink(), line 90");
			exit(0);
		}
	}
	
	return 0;
}

/**
 * É usado o padrão de exclusão mútua, uma vez que numa dada altura só pode haver um processo a abrir um ficheiro
 * 
 * É criado um semáforo que é inicializado com o valor 0
 * O child não precisa de esperar pelo semáforo pelo que quando acaba abre o semáforo para o parent
 * O parent escreve a sua parte na consola
 */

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
	sem_t *sem;
	
	if((sem = sem_open("sem5", O_CREAT|O_EXCL, 0644, 0)) == SEM_FAILED){
		perror("Error in sem_open(), line 18");
		exit(1);
	}
	
	pid_t pid;
	pid = fork();
	
	if(pid == 0){
		printf("I'm the child\n");
		sem_post(sem);
		exit(0);
	}else{
		sem_wait(sem);
		printf("I'm the father\n");
		sem_post(sem);
	}
	
	sem_close(sem);
	
	if(sem_unlink("sem5") == -1){
		perror("Error on sem_unlink(), line 90");
		exit(0);
	}
	
	return 0;
}

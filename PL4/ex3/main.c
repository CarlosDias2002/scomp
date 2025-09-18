/**
 * É usado o padrão de exclusão mútua, uma vez que numa dada altura só pode haver um processo a abrir um ficheiro
 * 
 * É criada uma shared memory responsável por guardar as strings que vão ser geradas
 * É criado um semaforo com valor 1 para deixar passar o primeiro processo 
 * O primeiro processo decrementa o valor do semaforo parando todos os outros processos
 * Este processo preenche a sua localização da memória e depois incrementa o semáforo deixando outros processos progredirem
 * Processos irão progredir enquanto 50 strings não tiverem sido postas sendo possíveis diferentes processos do mesmo programa intervirem na introdução de strings
 * Quando todos os filhos morrerem o pai mostrará todas as strings da estrutura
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

typedef struct{
	char string[50][80];
	int written;
} ex3;

int main(){
	ex3 *shared_memory;
	int fd;
	int data_size = sizeof(ex3);
	
	if((fd = shm_open("/shared4",  O_CREAT|O_RDWR, S_IRUSR|S_IWUSR)) == -1){
		perror("Error on shm_open(), line 66");
		exit(0);
	}
	
	if(ftruncate(fd, data_size) == -1){
		perror("Error on ftruncate(), line 73");
		exit(0);
	}
	
	shared_memory = (ex3*)mmap(NULL, data_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	
	if(shared_memory == NULL){
		perror("Error on mmap(), line 78");
		exit(0);
	}
	
	sem_t *sem;
	
	if((sem = sem_open("semRead", O_CREAT|O_EXCL, 0644, 1)) == SEM_FAILED){
		perror("Error in sem_open(), line 18");
		exit(1);
	}
	
	shared_memory->written=0;
	pid_t pid;
	for(int i=0; i<50; i++){
		pid = fork();
		
		if(pid== 0 && shared_memory->written!=50){
			sem_wait(sem);
			sprintf(shared_memory->string[shared_memory->written], "I'm the father - with PID %d", getpid());
			sleep(1);
			
			printf("Running");
			shared_memory->written++;
			if(munmap(shared_memory, data_size) < 0){
				perror("Error on munmap(), line 48");
				exit(0);
			}
		
			if(close(fd) < 0){
				perror("Error on close(), line 56");
				exit(0);
			}
			
			sem_post(sem);
			
			exit(0);
		}
	}
	
	for(int i=0; i<50; i++){
		wait(NULL);	
	}
	
	for(int i=0; i<50; i++){
		printf("%s\n", shared_memory->string[i]);
	}
	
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
	
	sem_close(sem);
	
	if(sem_unlink("semRead") == -1){
		perror("Error on sem_unlink(), line 90");
		exit(0);
	}
	
	return 0;
}

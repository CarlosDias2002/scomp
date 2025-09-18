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
	int nproc_at_barrier;
} ex9;

void buy_beer(){
	printf("Pid - %d, is buying beer\n", getpid());
}

void buy_chips(){
	printf("Pid - %d, is buying chips\n", getpid());
}

void eat_and_drink(){
	printf("Pid - %d, is eating and/or drinking\n", getpid());
}

void exec_buy(int i){
	if(i==1){
		buy_beer();
	}else{
		buy_chips();
	}
}

int main(){
	ex9 *shared_memory;
	int fd;
	int data_size = sizeof(ex9);
	
	if((fd = shm_open("/shared9",  O_CREAT|O_RDWR, S_IRUSR|S_IWUSR)) == -1){
		perror("Error on shm_open(), line 66");
		exit(0);
	}
	
	if(ftruncate(fd, data_size) == -1){
		perror("Error on ftruncate(), line 73");
		exit(0);
	}
	
	shared_memory = (ex9*)mmap(NULL, data_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	
	if(shared_memory == NULL){
		perror("Error on mmap(), line 78");
		exit(0);
	}
	
	sem_t *sem[10];
	char semNames[10][20];
	for(int i=0; i<10; i++){
		sprintf(semNames[i],"sem9-%d", i);
		if((sem[i] = sem_open(semNames[i], O_CREAT|O_EXCL, 0644, 0)) == SEM_FAILED){
			perror("Error in sem_open(), line 18");
			exit(1);
		}
	}
	
	shared_memory->nproc_at_barrier = 0;
	
	for(int i=0; i<10; i++){
		if(fork() == 0){
			srand(getpid());
			int option = (rand() % 2) + 1;
			sleep(rand() % 2);
			exec_buy(option);
			shared_memory->nproc_at_barrier++;
			if(shared_memory->nproc_at_barrier == 10){
				for(int i=0; i<10; i++){
					sem_post(sem[i]);
				}
			}
			sem_wait(sem[i]);
			eat_and_drink();
			exit(0);
		}
	}
	
	for(int i=0; i<10; i++){
		wait(NULL);	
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
	
	for(int i=0; i<10; i++){
		sem_close(sem[i]);
	}
	
	for(int i=0; i<10; i++){
		if(sem_unlink(semNames[i]) == -1){
			perror("Error on sem_unlink(), line 90");
			exit(0);
		}
	}
	
	return 0;
}

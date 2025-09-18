#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>
#include <time.h>
#include <stdlib.h>

int spawn_children(int n){
	pid_t pid;
    int i;
    for (i = 0; i < n; i++){
		pid = fork();
        if (pid < 0)
            return -1;
        else if (pid == 0)
            return i + 1;
    }
    return 0;
}

void wait_for_children(int n){
	int i;
	for(i = 0; i < n; i++){
		wait(NULL);
	}
}

int random_number_between(int min,int max){
	time_t t;
	srand(((unsigned)time(&t))*(getpid()));
	int number = (rand() % max) + min;
	return number;
}

typedef struct{
	int data[10];
	int head;
	int tail;
}ex13;

int main(){
	
	ex13 *shared_data;
	int i,id;
	int size = sizeof(ex13);
	int fd = shm_open("/ex13",O_CREAT|O_EXCL|O_RDWR,S_IRUSR|S_IWUSR);
	ftruncate(fd,size);
	shared_data = (ex13*) mmap(NULL,size,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
	shared_data -> head = 0;
	shared_data -> tail = 0;
	
	char names[3][80] = {"ex13-1", "ex13-2", "ex13-3"};
	int values[3] = {1,0,10};
	sem_t *sem[3];	
	for(i = 0;i < 3;i++){
		if((sem[i] = sem_open(names[i],O_CREAT|O_EXCL,0644,values[i])) == SEM_FAILED){
			perror("Error in sem_open()");
			exit(EXIT_FAILURE);
		}	
	}
	
	id = spawn_children(2);
	if(id > 0){
		for(i = 0;i < 15;i++){
			sem_wait(sem[2]);
			sem_wait(sem[0]);
			shared_data -> data[shared_data->head] = random_number_between(1,9);
			
			if(shared_data->head == 10 - 1){
				shared_data->head = 0;
			}else{
				shared_data->head++;
			}
			sem_post(sem[0]);
			sem_post(sem[1]);	
		}
		exit(0);
	}else{
		for(i = 0;i < 30;i++){
			sem_wait(sem[1]);
			sem_wait(sem[0]);
			printf("Number: %d \n",shared_data->data[shared_data->tail]);
			
			if(shared_data->tail == 10 - 1){
				shared_data->tail = 0;
			}else{
				shared_data->tail++;
			}
			sem_post(sem[0]);
			sem_post(sem[2]);	
		}
	}
	
	wait_for_children(2);
	
	for(i = 0;i < 3;i++){
		sem_close(sem[i]);
		sem_unlink(names[i]);
	}
    
    
    if (munmap(shared_data,size) < 0){
		exit(1);
	}     
	if (close(fd) < 0){
		exit(1);
	}   
	
	if (shm_unlink("/ex13") < 0){
		exit(1);
	}
	
	return 0;
}


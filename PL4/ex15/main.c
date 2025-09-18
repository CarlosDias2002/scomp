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


int main(){
	
	int i,id;
	
	char names[5][80] = {"ex15-1","ex15-2","ex15-3", "ex15-4","ex15-5"};
	int values[5] = {0,5,5,5,5};

	sem_t *sem[5];	
	for(i = 0;i < 5;i++){
		if((sem[i] = sem_open(names[i],O_CREAT|O_EXCL,0644,values[i])) == SEM_FAILED){
			perror("Error in sem_open()");
			exit(1);
		}	
	}
	
	id = spawn_children(26);
	if(id >= 1 && id <= 25){
		int show_atending = random_number_between(1,4);
		
		while(1){
			if(sem_trywait(sem[show_atending]) == 0){
				if(sem_trywait(sem[0]) == 0){    
					sem_post(sem[0]);
					printf("%d just entered the room %d \n",id,show_atending);
					sleep(5);
					sem_wait(sem[0]);
					sem_post(sem[0]);
					sem_post(sem[show_atending]);
					printf("%d left the room %d \n",id,show_atending);
					break;
				}else{
					sem_post(sem[show_atending]);
				}
			}
			
		}
		exit(0);	
	}

	if(id == 26){
			printf("Doors Are Open!\n");
			sem_post(sem[0]);
		for(i = 1;i <= 2;i++){
			sleep(1);
			printf("Show %d - is about to start - closing doors\n",i);
			sem_wait(sem[0]);
			sleep(5);
			printf("Show %d has ended, opening doors\n",i);
			sem_post(sem[0]);
			if(i == 2){
				sleep(1);
				sem_wait(sem[0]);
				printf("All shows have ended!\n");
			}
		}
		exit(0);
	} 
	
	wait_for_children(26);
	
	for(i = 0;i < 5 ;i++){
		sem_close(sem[i]);
		sem_unlink(names[i]);
	}
	
	return 0;
}

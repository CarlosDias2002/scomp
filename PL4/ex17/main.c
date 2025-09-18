#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <semaphore.h>
#include <time.h>
#include <stdlib.h>

int random_number_between(int min,int max){
	time_t t;
	srand(((unsigned)time(&t))*(getpid()));
	int number = (rand() % max) + min;
	return number;
}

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

int main(){
	int i,id;
	char names[3][80] = {"ex17-1","ex17-2","ex17-3"};
	int values[3] = {1,1,300};

	sem_t *sem[3];	
	for(i = 0;i < 3;i++){
		if((sem[i] = sem_open(names[i], O_CREAT|O_EXCL, 0644, values[i])) == SEM_FAILED){
			perror("Error in sem_open()");
			exit(EXIT_FAILURE);
		}	
	}
	
	int sleepy = 0;
	id = spawn_children(100);
	if(id > 0){
		sem_wait(sem[0]);
		sem_wait(sem[2]);
		sleepy = random_number_between(1,60);
		printf("VIP: %d - Entered the Social Club \n",id);
		sem_post(sem[0]);
		sleep(sleepy);
		sem_post(sem[2]);
		printf("VIP: %d - Left the Social Club. Was in for %d\n",id,sleepy);
		exit(0);
	}
	
	
	id = spawn_children(200);
	if(id > 0){
		sem_wait(sem[0]);
		sem_post(sem[0]);
		
		sem_wait(sem[1]);
		sem_wait(sem[2]);
		sleepy = random_number_between(1,60);
		printf("Special: %d - Entered the Social Club \n",id);
		sem_post(sem[1]);
		sleep(sleepy);
		sem_post(sem[2]);
		printf("Special: %d - Left the Social Club. Was in for %d\n",id,sleepy);
		exit(0);
	}


	id = spawn_children(300);
	if(id > 0){
		sem_wait(sem[0]);
		sem_post(sem[0]);
		
		sem_wait(sem[1]);
		sem_post(sem[1]);
		
		sem_wait(sem[2]);
		sleepy = random_number_between(1,60);
		printf("Normal: %d - Entered the Social Club \n",id);
		sleep(sleepy);
		sem_post(sem[2]);
		printf("Normal: %d - Left the Social Club. Was in for %d\n",id,sleepy);
		exit(0);
	}
	
	wait_for_children(300);
	wait_for_children(200);
	wait_for_children(100);
	
	for(i = 0;i < 3;i++){
		sem_close(sem[i]);
		sem_unlink(names[i]);
	}
	
	return 0;
}

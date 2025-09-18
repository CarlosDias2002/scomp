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

int main(){
	int numbers[NUMBERS];
	time_t t;
	
	srand((unsigned)time(&t));
	for(int i=0; i<NUMBERS; i++){
		numbers[i] = 1 + (rand() % 1000);
	}
	
	int big[10];
	int fd[2];
	if(pipe(fd) == -1){
		perror("Error at pipe(), line 125");
		return 1;
	}
	
	pid_t pid;
	for(int i=0; i<10; i++){
		pid = fork();
		if(pid>0){ //father, leitura
			wait(NULL);
		}else{ //children, escrita
			int max = 0;
			for(int j = i*100; j < (i*100) + 100; j++){
				if(numbers[j] > max){
					max = numbers[j];
				}
			}
			
			close(fd[0]);
			write(fd[1], &max, sizeof(max));
			close(fd[1]);
			exit(0);
		}
	}
	
	close(fd[1]);
	for(int i=0; i<10; i++){
		read(fd[0], &big[i], sizeof(int));
	}
	close(fd[0]);
	
	int max = 0;
	for(int i=0; i<10; i++){
		if(big[i] > max){
			max = big[i];
		}
	}
	
	printf("Max Value of Pipe: %d\n", max);

	return 0;
	
}

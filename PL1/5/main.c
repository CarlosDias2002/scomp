#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

int main(){
	int status;

	for(int i=0; i<2; i++){
		if(fork() == 0){
			int waitingTime = i+1;
			sleep(waitingTime);
			exit(waitingTime);
		}
	}
	
	for(int i=0; i<2; i++){
		wait(&status);
		printf("filho morreu %d\n", WEXITSTATUS(status));
	}
}

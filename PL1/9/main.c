#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main(){
	pid_t pid[10];
	for(int i=0; i<10; i++){
		pid[i] = fork();
		if(pid[i]==0){
            int begin = 100*i+1;
            int final = 100*(i+1) + 1;
            for(int j=begin; j<final; j++){
                printf("Number %d\n ", j);
            }
            exit(0);
        }
	}
	for(int i=0; i<10; i++){
        waitpid(pid[i], NULL, 0);
    }
}

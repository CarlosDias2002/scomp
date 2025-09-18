#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>


int main(){
	
	int fd[2];
	
	char mesage[80];
	int numb;
	
	if(pipe(fd) == -1){
		perror("Pipe failed");
		return 1;
	}
	
	if(fork() > 0){
		close(fd[0]);
		printf("Input a message : ");
		scanf("%s", mesage);
		printf("\nInput a number : ");
		scanf("%d", &numb);
		write(fd[1], &mesage, sizeof(mesage));
		write(fd[1], &numb, sizeof(numb));
		close(fd[1]);
	} else {
		close(fd[1]);
		read(fd[0], &mesage, 80);
		read(fd[0], &numb, sizeof(numb));
		close(fd[0]);
		printf("\nMessage recieved : %s", mesage);
		printf("\nNumber recieved : %d\n", numb);
		exit(0);
	}
	
	
	

	return 0;
}

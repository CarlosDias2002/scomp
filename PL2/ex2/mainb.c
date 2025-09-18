#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>


struct box{
	int i;
	char mesage[80];
};

int main(){
	
	int fd[2];
	struct box b1;
	
	if(pipe(fd) == -1){
		perror("Pipe failed");
		return 1;
	}
	
	if(fork() > 0){
		close(fd[0]);
		printf("Input a message : ");
		scanf("%s", b1.mesage);
		printf("\nInput a number : ");
		scanf("%d", &b1.i);
		write(fd[1], &b1, sizeof(b1));
		close(fd[1]);
	} else {
		close(fd[1]);
		read(fd[0], &b1, sizeof(b1));
		close(fd[0]);
		printf("\nMessage recieved : %s", b1.mesage);
		printf("\nNumber recieved : %d\n", b1.i);
		exit(0);
	}
	
	
	

	return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

//Reading = 0
//Writing = 1

int main(){
	int fd[2];
	if(pipe(fd) == -1){
		perror("Pipe Failed");
		return 1;
	}
	
	pid_t pid = fork();
	
	if(pid > 0){
		close(fd[0]);
		pid_t pidParent = getpid();
		write(fd[1], &pidParent, sizeof(pidParent));
		printf("Father Pid: %d\n", pidParent);
		close(fd[1]);
	}else if(pid == 0){
		close(fd[1]);
		pid_t pidParent2 = 100;
		read(fd[0], &pidParent2, sizeof(pidParent2));	
		printf("Son read: %d\n", pidParent2);
		close(fd[0]);
		exit(0);
	}
	return 0;
}

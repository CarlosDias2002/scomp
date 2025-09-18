#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>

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
		char hello[100] = "Hello World";
		char goodbye[100] = "Goodbye!";
		write(fd[1], hello, 100);
		write(fd[1], goodbye, 100);
		close(fd[1]);
	}else if(pid == 0){
		close(fd[1]);
		char hello2[100];
		char goodbye2[100];
		read(fd[0], hello2, 100);
		read(fd[0], goodbye2, 100);
		printf("First message: %s\n", hello2);
		printf("Second message: %s\n", goodbye2);
		close(fd[0]);
		exit(0);
	}
	
	int status;
	pid_t exit = wait(&status);
	int exitStatus = WEXITSTATUS(status);
	printf("Process finished with pid %d and value %d", exit, exitStatus);
	return 0;
}

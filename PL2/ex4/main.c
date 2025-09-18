#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>


int main(){
	
	FILE *f;
	
	const int BUFFER = 100;
	int fd[2];
	
	
	if(pipe(fd) == -1){
		perror("Pipe failed");
		return 1;
	}
	
	pid_t pid = fork();
	if(pid > 0){
		close(fd[0]);
		f = fopen("file.txt", "r");
		if(f == NULL){
			perror("Couldn't open file");
			return(1);
		} else {
			char line[BUFFER];
			while (fgets(line, BUFFER, f) != NULL) {
				write(fd[1], &line, sizeof(line));
			}
		}
		close(fd[1]);
		int status;
		wait(&status);
		if(WIFEXITED(status))
			printf("Child pid = %d, exit value = %d\n", pid, WEXITSTATUS(status));
	} else {
		close(fd[1]);
		char line[BUFFER];
		while(read(fd[0], &line, BUFFER)){
			printf("%s\n", line);
		}
		close(fd[0]);
		exit(123);
	}
	
	
	

	return 0;
}


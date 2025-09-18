#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>

void handle_ALRM(int signo){
	char msg[80];
	sprintf(msg, "To slow, that is why the program will end!\n");
	write(STDOUT_FILENO, msg, strlen(msg));
	exit(0);
}

int main() {
	
	struct sigaction act;
	
	memset(&act, 0, sizeof(struct sigaction));
	sigemptyset(&act.sa_mask); /* No signals blocked */
	
	act.sa_handler = handle_ALRM;
	act.sa_flags = 1;
	sigaction(SIGALRM, &act, NULL);
	
	
	pid_t pid = fork();
	
	if(pid == 0){
		alarm(1);
		printf("Input a string\n");
		char str[80];
		scanf("%[^\n]%*c", str);
		printf("The string has %ld characters\n", strlen(str));
		alarm(0);
		exit(1);
	} else {
		int status;
		wait(&status);
		if(WIFEXITED(status) && WEXITSTATUS(status) == 1){
			sleep(2);
			printf("Successful execution");
		}
	}
	return 0;
}


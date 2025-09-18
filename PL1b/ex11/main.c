#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>

volatile sig_atomic_t pid;

typedef struct {
	char cmd[32];
	int tempo;
} comando; 

void handle_ALRM(int signo){
	kill(pid, SIGKILL);
	char msg[80];
	sprintf(msg, "The proces %d didn’t end in its allowed time!", pid);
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
	
	
	comando c1[2];
	strcpy(c1[0].cmd, "./pequeno");
	c1[0].tempo = 4;
	strcpy(c1[1].cmd, "./grande");
	c1[1].tempo = 3;
	
	for (int i = 0; i < 2; i++)
	{
		pid = fork();
		if(pid == 0){
			execlp(c1[i].cmd, c1[i].cmd, NULL);
		}
		alarm(c1[i].tempo);
		int status;
		waitpid(pid, &status, 0);
		alarm(0);
	}
}


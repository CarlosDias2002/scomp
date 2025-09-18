#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>

void handler_SIGINT(int signo){
	if(signo==2){
		write(STDOUT_FILENO, "I won’t let the process end with CTRL-C!\n",30);
	}else if(signo==3){
		write(STDOUT_FILENO, "I won't let the proccess end by CTRL+\n",30);
	}
}

int main(int argc, char *argv[]) {
	struct sigaction act;
	/* Clear the act variable. */
	memset(&act, 0, sizeof(struct sigaction));
	act.sa_handler = handler_SIGINT;
	sigaction(SIGINT, &act, NULL);
	/* SIGINT will now be ignored. */
	/* (...) */

	for(;;){
		printf("I Like Signal\n");
		sleep(1);
	}
}

#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>


int main(){
	pid_t pid;
	int sig;
	printf("input the signal : ");
	scanf("%d", &sig);
	printf("input the signal : ");
	scanf("%d", &pid);
	kill(pid, sig);
}

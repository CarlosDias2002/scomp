#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>

struct win{
	char mesage[3];
	int win_numb;	
};


int main(){
	int fd[2];
	
	
	if(pipe(fd) == -1){
		perror("Pipe failed");
		return 1;
	}
	
	for(int i = 0; i < 10; i++){
		if(fork() == 0){
			close(fd[1]);
			struct win w1;
			read(fd[0], &w1, sizeof(w1));
			close(fd[0]);
			printf("%s, round number : %d\n", w1.mesage, w1.win_numb);
			exit(w1.win_numb);
		}
	}
	
	close(fd[0]);
	for (int i = 0; i < 10; i++)
	{
		struct win w1;
		strcpy(w1.mesage, "Win");
		w1.win_numb = i + 1;
		write(fd[1], &w1, sizeof(w1));
		sleep(2);
	}
	close(fd[1]);
	
	int status;
    for (int i = 0; i < 10; i++)
    {
        pid_t pid = wait(&status);
        if (WIFEXITED(status))
        {
            int win_numb = WEXITSTATUS(status);
            printf("Child pid : %d won round number: %d\n", pid, win_numb);
        }
    }
	return 0;
}


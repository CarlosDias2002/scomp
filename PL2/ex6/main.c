#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include <ctype.h>


int main(){
	
	const int size = 1000;
	int vec1[size];
	int vec2[size];
	
	
	for(int i = 0; i < size; i++){
		vec1[i] = i+1;
		vec2[i] = i+1 ;
	}
	
	int fd[2];
	
	
	if(pipe(fd) == -1){
		perror("Pipe failed");
		return 1;
	}
	
	
	for(int i = 0; i < 5; i++){
		if(fork() == 0){
			close(fd[0]);
			int tmp = 0;
			for(int j = 200 * i; j < 200 * (i+1); j++)
				tmp+= vec1[j] + vec2[j];
			write(fd[1], &tmp, sizeof(tmp));
			close(fd[1]);
			exit(0);
		}
	}
	
	int tmp[5];
	int total = 0;
	close(fd[1]);
	for (int i = 0; i < 5; i++)
	{
		read(fd[0], &tmp[i], sizeof(tmp[i]));
		total += tmp[i];
		printf("tmp = %d\n", tmp[i]);
	}
	close(fd[0]);
	printf("total = %d\n", total);

	return 0;
}

//There isn't a need for a synchroniation process because the write and read function block in case there is another process with the oposite 
//command active therefore if a second child tries to write to the pipe but is detects that some process is trying to read what's in the pipe 
//then it waits for the value to be read and only then writes the new value to the pipe.

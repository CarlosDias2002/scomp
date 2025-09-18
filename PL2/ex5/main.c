#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/types.h>

//Reading = 0
//Writing = 1

int main(){
	int up[2]; //client
	int down[2]; //server
	if(pipe(up) == -1){
		perror("Pipe Failed");
		return 1;
	}
	if(pipe(down) == -1){
		perror("Pipe Failed");
		return 1;
	}
	
	pid_t pid = fork();
	char message[80];
	
	if(pid > 0){
		close(up[1]);
		close(down[0]);
		int size = read(up[0], message, 80);
		close(up[0]);
		for(int i=0; i<size; i++){
			if(message[i]>64 && message[i]<91){
                message[i] = message[i] + 32;
            }else if(message[i]>96 && message[i]<123){
                message[i] = message[i] - 32;
            }
		}
		write(down[1], message, size);
		close(down[1]);
	}else if(pid == 0){
		close(up[0]);
		close(down[1]);
		printf("Insert message:\n");
		scanf("%s", message);
		int size = strlen(message);
		write(up[1], message,size);
		close(up[1]);
		read(down[0], message,size);
		close(down[0]);
		printf("Son received: %s\n", message);
	}
	return 0;
}

#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int main(){
	
	char lines[3][30] = {"I’m..\n", "the..\n", "father!\n"};
	
	//Loops the creation of childs and exits them before they create sub-Childs
	for (int i = 0; i < 3; i++)
	{
		printf("%s", lines[i]);
		pid_t p = fork();
	
	
		if(p == 0){
			printf("I'll never join you!\n");
			exit(0);
		}
	}
	
	return 0;
}




#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#include <fcntl.h>

typedef struct{
	int array[10];
}ex7;

int main(){
	ex7 *shared_memory;
	int fd;
	int data_size = sizeof(ex7);
	
	if((fd = shm_open("/shared7",  O_RDWR|O_EXCL, S_IRUSR|S_IWUSR)) == -1){
		perror("Error on shm_open(), line 22");
		exit(0);
	}
	
	if(ftruncate(fd, data_size) == -1){
		perror("Error on ftruncate(), line 73");
		exit(0);
	}
	
	shared_memory = (ex7*)mmap(NULL, data_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	
	int average;
	for(int i=0; i<10; i++){
		average += shared_memory->array[i];
	}
	average /= 10;
	
	printf("Average = %d\n",average);
	
	if(munmap(shared_memory, data_size) < 0){
		perror("Error on munmap(), line 48");
		exit(0);
	}

	if(close(fd) < 0){
		perror("Error on close(), line 56");
		exit(0);
	}
	
	if(shm_unlink("/shared7") < 0){
		perror("Error on shm_unlink(), line 112");
		exit(0);
	}
	return 0;
}

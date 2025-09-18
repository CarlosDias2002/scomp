#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define CHARACTERS 50

typedef struct {
	char name[CHARACTERS];
	int number;
} structA;

int main(){
	structA *shared_memory;
	int fd;
	int data_size = sizeof(structA);
	fd = shm_open("/shm1", 	O_CREAT | O_EXCL | O_RDWR, S_IRUSR | S_IWUSR);
	
	if(fd == -1){
		perror("Error on shm_open(), line 22");
		exit(0);
	}
	
	if(ftruncate(fd, data_size) == -1){
		perror("Error on ftruncate(), line 29");
		exit(0);
	}
	
	shared_memory = (structA*) mmap(NULL, data_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	
	if(shared_memory == NULL){
		perror("Error on mmap(), line 34");
		exit(0);
	}
	
	printf("Type student's name\n");
	scanf("%s", shared_memory->name);
	
	printf("Type student's number\n");
	scanf("%d", &shared_memory->number);
	
	int byeMap;
	byeMap = munmap(shared_memory, data_size);
	if(byeMap < 0){
		perror("Error on munmap(), line 48");
		exit(0);
	}
	
	byeMap = close(fd);
	if(byeMap < 0){
		perror("Error on close(), line 56");
		exit(0);
	}
	
	return 0;
}

#include <errno.h>
#include <fcntl.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

typedef struct{
    char string[80];
    int total_readers;
    int total_writters;
} shared_data_type;

int main()
{

    shared_data_type *shared_data;

    int size = sizeof(shared_data_type);
    
    int fd = shm_open("/ex1401", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    ftruncate(fd, size);
    
    shared_data = (shared_data_type *)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    sem_t *sem_writer;
    sem_t *sem_reader;

    if ((sem_writer = sem_open("/ex1402", O_CREAT | O_RDWR, 0644, 1)) == SEM_FAILED || (sem_reader = sem_open("/ex1403", O_CREAT | O_RDWR, 0644, 1)) == SEM_FAILED){
        perror("Error in sem_open()");
        exit(1);
    }
    
	shared_data->total_readers++;
	
	while(shared_data->total_writters > 0){	
		sem_wait(sem_writer);
		sem_wait(sem_reader);
	}
	
	sleep(3);
	printf("%s\n", shared_data->string);
	printf("number of readers\n", shared_data->total_readers);
	
	shared_data->total_readers--;
	
	
	sem_post(sem_writer);
	sem_wait(sem_reader); 

    return 0;
}

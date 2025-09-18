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
    int client;
    int ticket;
} shared_data_type;

int main()
{

    shared_data_type *shared_data;

    int size = sizeof(shared_data_type);
    
    int fd = shm_open("/ex1201", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    ftruncate(fd, size);
    
    shared_data = (shared_data_type *)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    sem_t *sem_srv;
    sem_t *sem_cli;

    if ((sem_srv = sem_open("/ex1202", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED || (sem_cli = sem_open("/ex1203", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED){
        perror("Error in sem_open()");
        exit(1);
    }

	
	shared_data->client++;
	sem_wait(sem_cli);
	printf("Client got ticket number %d\n", shared_data->ticket);
	sem_post(sem_srv);

    return 0;
}

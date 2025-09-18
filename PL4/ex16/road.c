#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <semaphore.h>

typedef struct
{
    int direction;
    int going_east;
    int going_west;
} shared_data_type;

int main()
{
    
    
    shared_data_type *shared_data;

    int size = sizeof(shared_data_type);
    
    int fd = shm_open("/ex1601", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    ftruncate(fd, size);
    
    shared_data = (shared_data_type *)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    sem_t *sem_right;
    sem_t *sem_left;
    sem_t *sem_finish;

    if ((sem_right = sem_open("/ex1602", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED || (sem_left = sem_open("/ex1603", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED || (sem_finish = sem_open("/ex1604", O_CREAT | O_RDWR, 0644, 0)) == SEM_FAILED)
    {
        perror("Error in sem_open()");
        exit(1);
    }
    
	puts("Awaiting cars");
	
	sem_wait(sem_finish);
	puts("road closed");
    
    munmap(shared_data, size);
    close(fd);
    shm_unlink("/ex1601");
    
    sem_close(sem_right);
    sem_unlink("/ex1602");
    sem_close(sem_left);
    sem_unlink("/ex1603");
    sem_close(sem_finish);
    sem_unlink("/ex1604");

    return 0;
}

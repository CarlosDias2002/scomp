/*
 * Este exercicio necessita do uso de uma exclusao mutua pela parte de writer e barreira pela parte do reader
 * 
 * é criado uma memoria partilhada responsavel por guardar a ultima string escrita e tambem responsavel por saber quandos writers e reader existem a qualquer momento
 * São criados dois semaforos um para controlar o reader e o outro para controlar o writer
 * O writer usa exclusão mutua pois não pode correr ao mesmo tempo que outros writer ou readers
 * O reader tem uma menor preoridade que o writer pelo que este tem de ter a certeza de que o semaforo de witer e o semaforo  de reader tem de estar os dois livres e nenhum outro wrier pode existir
 * logo o reader so funciona se na memoria partilhada o valor do numero de writers for 0
 * 
 */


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

	shared_data->total_writters++;
	
	sem_wait(sem_writer);
	
	sleep(3);
	sprintf(shared_data->string, "Last writer pid = %d", getpid());
	printf("Number of writers %d\n", shared_data->total_writters);
	
	shared_data->total_writters--;
	
	
	sem_post(sem_writer);
	sem_post(sem_reader); 

    return 0;
}

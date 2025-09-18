/*
 * Este exercicio necessita do uso da exclusão mutua pelo que so um processo pode interferir na memoria partilhada ao mesmo tempo
 * 
 * O ficheiro principal (main) so é corrido assim que todos os os clients subscrevem ao programa
 * dois semaforos sao criados para controlar quem acede a memoria partilhada, ou seja qual dos clientes e assim que um acaba o main acede a memoria para voltar a dar  controlo aos restantes clientes
 * quando um cliente se subscreve a contagem de clientes aumenta e quando um deles é atendido o main decrementa a contagem aumentando tambem o numero do bilhete
 * o main acaba quando todos os clientes forem atendidos.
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

	while(shared_data->client != 0){
		shared_data->client--;
		shared_data->ticket++;
		sem_post(sem_cli);
		sem_wait(sem_srv);
		sleep(2);
	}
    
    munmap(shared_data, size);
    close(fd);
    shm_unlink("/ex1201");
    
    sem_close(sem_srv);
    sem_unlink("/ex1202");
    sem_close(sem_cli);
    sem_unlink("/ex1203");

    return 0;
}

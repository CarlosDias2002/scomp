/*
 * Este exercicio necessita do uso da exclusão mutua pelo que so um processo pode interferir na memoria partilhada ao mesmo tempo
 * 
 * O exercicio pede para criar varios programas que seria gerados por um semaforo commum mas foi decidido incorporar tudo num unico programa e simplesmente correr ourta instanca do programa para testar
 * é criada uma memoria partilhada que contem 100 instancias da estrutura "client"
 * é criado um semaforo responsavel por ter a certeza que mais do que um processo a aceder a memoria de cada vez
 * 
 */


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

typedef struct{
    int number;
    char name[20];
    char address[20];
} Client;
 
typedef struct{
    Client clients[100];
    int elements;
} Client_list;

void insert(sem_t *sem, Client_list *shared_data){

	sem_wait(sem);
	
	puts("Insert the clients id number\n");
	scanf("%d", &shared_data->clients[shared_data->elements].number);
	
	puts("Insert the clients name\n");
	scanf("%s", shared_data->clients[shared_data->elements].name);
	
	puts("Insert the clients address\n");
	scanf("%s", shared_data->clients[shared_data->elements].address);
	
	shared_data->elements++;
    sem_post(sem);
}


void consult_all(sem_t *sem, Client_list *shared_data){

	sem_wait(sem);
	
	for (int i = 0; i < shared_data->elements; i++){
		printf("Name - %s\nAddress - %s\n\n\n",shared_data->clients[i].name, shared_data->clients[i].address);
	}

    sem_post(sem);
}

void consult(sem_t *sem, Client_list *shared_data){

	sem_wait(sem);
	
	int num;
	puts("Insert the clients id number\n");
	scanf("%d", &num);
	
	for (int i = 0; i < shared_data->elements; i++){
		if(shared_data->clients[i].number == num)
			printf("Name - %s\nAddress - %s\n",shared_data->clients[i].name, shared_data->clients[i].address);
	}

    sem_post(sem);
}

int main(){

	Client_list *shared_data;

    int size = sizeof(Client_list);
    
    int fd = shm_open("/ex1001", O_CREAT | O_RDWR, S_IRUSR | S_IWUSR);
    ftruncate(fd, size);
    
    shared_data = (Client_list *)mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    sem_t *sem;

    if ((sem = sem_open("/ex1002", O_CREAT | O_RDWR, 0644, 1)) == SEM_FAILED)
    {
        perror("Error in sem_open()");
        exit(1);
    }

	while(1){
		int num;
		
		printf("\n\n1. insert\n2. consult\n3. consult all\n4. exit\n5. shutdown\n");
		scanf("%d",  &num);
		
		switch(num){
			case 1:
				insert(sem, shared_data);
				break;
			case 2:
				consult(sem, shared_data);
				break;
			case 3:
				consult_all(sem, shared_data);
				break;
			case 4:
				return 0;
			case 5:
				munmap(shared_data, size);
				close(fd);
				shm_unlink("/ex301");
 
				sem_close(sem);
				sem_unlink("/ex302");
				return 0;	
		}
	}
}

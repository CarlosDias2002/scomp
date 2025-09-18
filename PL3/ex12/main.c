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

#define STR_SIZE 50
#define NR_DISC 10

struct aluno{
	int numero;
	char nome[STR_SIZE];
	int disciplinas[NR_DISC];
};

int main(){
	
	time_t t;
    srand((unsigned)time(&t));
	
	int data_size = sizeof(struct aluno);
	int fd = shm_open("/shared12", O_CREAT|O_RDWR, S_IRUSR|S_IWUSR);
	
	ftruncate(fd, data_size);

	struct aluno *shared_data = (struct aluno *)mmap(NULL, data_size, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);
	
	
	
	pid_t pid = fork();
	
	if(pid == 0){
		kill(getpid(), SIGSTOP);
		
		printf("Numero do aluno: %d\nNome do Aluno: %s\n", shared_data->numero, shared_data->nome);
		
		int max = 0;
		int min = 10;
		float avg = 0;
		for (int i = 0; i < NR_DISC; i++){
			if (max < shared_data->disciplinas[i]){
				max = shared_data->disciplinas[i];
			}
			
			if (min > shared_data->disciplinas[i]){
				min = shared_data->disciplinas[i];
			}
			
			avg += shared_data->disciplinas[i];
		}
		printf("Highest grade: %d\nSmallest grade: %d\nAverage grade: %f\n",max, min, avg/NR_DISC);
		
		if (munmap((void *)shared_data, data_size) < 0) {
			printf("Error at munmap()!\n");
			exit(EXIT_FAILURE);
		}

		if (close(fd) < 0) {
			printf("Error at close()!\n");
			exit(EXIT_FAILURE);
		}
		
		exit(0);
	}
    
		
	printf("Introduza o numero do aluno:\n");
	scanf("%d", &shared_data->numero);
	printf("Introduza o nome do aluno:\n");
	scanf("%s", shared_data->nome);
	for (int i = 0; i < NR_DISC; i++)
	{
		printf("Introduza as disciplinas do aluno:\n");
		scanf("%d", &shared_data->disciplinas[i]);
	}
	
	kill(pid, SIGCONT);
	wait(NULL);
		
	if (munmap((void *)shared_data, data_size) < 0) {
		printf("Error at munmap()!\n");
		exit(EXIT_FAILURE);
	}
	
	if (close(fd) < 0) {
		printf("Error at close()!\n");
		exit(EXIT_FAILURE);
	}

	if (shm_unlink("/shared12") < 0) {
		printf("Error at shm_unlink()!\n");
		exit(EXIT_FAILURE);
	} 
 
	return 0;
	
}

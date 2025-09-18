/**
 * É usado o padrão de exclusão mútua, uma vez que numa dada altura só pode haver um processo a abrir um ficheiro
 * 
 * Dois semáforos são criados, um para leitura do ficheiro e outro para escrita num ficheiro separado que será preenchido com um array de números.
 * Ambos os semáforos são iniciados com valor 1, assim o primeiro processo a chegar a esse ponto passa direto e exclui todos os outros
 * Assim que o processo tiver criado o array de números fecha a conecção ao ficheiro e abre o semáforo para outro processo, passando para a escrita do array
 * Assim que o processo tiver escrito o array de números n novo ficheiro este abre o semáforo de escrita para um outro processo que esteja à espera, terminando
 * Depois de todos os processos terminarem o processo pai mostra todos os numeros no ficheiro criado e apaga-o.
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

int main(){
	sem_t *semRead; //to read from numbers.txt
	sem_t *semWrite; //to write on output.txt
	
	if((semRead = sem_open("semRead", O_CREAT|O_EXCL, 0644, 1)) == SEM_FAILED){
		perror("Error in sem_open(), line 18");
		exit(1);
	}
	
	if((semWrite = sem_open("semWrite", O_CREAT|O_EXCL, 0644, 1)) == SEM_FAILED){
		perror("Error in sem_open(), line 23");
		exit(1);
	}
	
	FILE *read;
	FILE *write;
	pid_t pid;
		
	int elementsOnFile = 200;
	
	
	for(int i=0; i<8; i++){
		pid = fork();
		if(pid==0){ //child
			int numbers[200];
			sem_wait(semRead);
			
			read = fopen("numbers.txt", "r");
			
			if(read == NULL){
				perror("No file found");
				exit(0);
			}
			
			int number1;
			for(int i=0; i<elementsOnFile; i++){
				fscanf(read,"%d",&number1);
				numbers[i] = number1;
			}
			
			fclose(read);
			sem_wait(semWrite);
			sem_post(semRead);
			
			write = fopen("write.txt", "a");

			if(write == NULL){
				perror("No file found");
				exit(0);
			}
			
			for(int i=0; i<elementsOnFile; i++){
				fprintf(write,"%d\n",numbers[i]);
			}
			
			fclose(write);
			sem_post(semWrite);
			exit(0);
		}
	}
	
	for(int i=0; i<8; i++){
		wait(NULL);
	}
	
			
	write = fopen("write.txt", "r");
		
	int num;
	for(int i=0; i<8*elementsOnFile; i++){
		fscanf(write,"%d", &num);
		printf("%d\n ", num);
	}
			
	fclose(write);
	
	
	if(sem_unlink("semRead") == -1){
		perror("Error on sem_unlink(), line 90");
		exit(0);
	}
	
	if(sem_unlink("semWrite") == -1){
		perror("Error on sem_unlink(), line 95");
		exit(0);
	}
	
	return 0;
}

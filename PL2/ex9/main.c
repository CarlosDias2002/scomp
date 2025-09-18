#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/types.h>
#include <time.h>

//Reading = 0
//Writing = 1

typedef struct{
	int customer_code;
	int product_code;
	int quantity;
}Sale;

int main(){
	const int numberArrays = 50000;
	const int structSize = sizeof(Sale);
	
	Sale sales[numberArrays];
	
	time_t t;
	srand ((unsigned) time (&t)); 
	for(int i=0; i<numberArrays; i++){
		Sale sale;
        sale.customer_code = i;
        sale.product_code = i;
        sale.quantity =  rand () % 22;
        sales[i] = sale;
	}
	
	int fd[2];
	if(pipe(fd) == -1){
			perror("Pipe failed");
			return 1;
	}
	
	for(int i=0; i<10; i++){
		if(fork() == 0){
			close(fd[0]);
			for(int j = 5000 * i; j < 5000 * (i+1); j++){
				if(sales[j].quantity >= 20){
					write(fd[1], &sales[j], structSize);
				}
			}
			close(fd[1]);
			exit(0);
		}
	}
	
	int products[numberArrays];
	int array_numb = 0;
	close(fd[1]);
	Sale sale;
	while(read(fd[0], &sale, sizeof(sale)) > 0){
		products[array_numb] = sale.product_code;
		array_numb++;
	}
	close(fd[0]);
	for(int i=0; i<array_numb; i++){
		printf("Product with more than 20 quatity sold: %d\n", products[i]);
	}
	return 0;
}

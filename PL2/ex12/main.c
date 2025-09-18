#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>
#include <ctype.h>

typedef struct{
	int barcode;
	float price;
	char name[20];
}Product;

typedef struct{
	int barcode;
	int child_id;
}Request;

int main(){
	
	int fd[2];
	int fd_response[5][2];
	if(pipe(fd) == -1){
		perror("Pipe failed");
		return 1;
	}
	
	for(int i = 0; i < 5; i++){
		if(pipe(fd_response[i]) == -1){
			perror("Pipe failed");
			return 1;
		}
	}
	
	
	for(int i = 0; i < 5; i++){
		if(fork() == 0){
			close(fd[0]);
			Request tmp;
			tmp.barcode = i+1;
			tmp.child_id = i;
			write(fd[1], &tmp, sizeof(tmp));
			close(fd[1]);
			
			close(fd_response[i][1]);
			Product product;
			if(read(fd_response[i][0], &product, sizeof(Product)))
				printf("product with barcode %d, name %s, costs : %f\n", tmp.barcode, product.name, product.price);
			close(fd_response[i][0]);
			
			
			exit(0);
		}
		
	}
	Product pr[5];
	pr[0].barcode = 1;
	pr[0].price = 3.45;
	strcpy(pr[0].name, "Chicken");
	pr[1].barcode = 2;
	pr[1].price = 1.34;
	strcpy(pr[1].name, "broccoli");
	pr[2].barcode = 3;
	pr[2].price = 7.69;
	strcpy(pr[2].name, "steak");
	pr[3].barcode = 4;
	pr[3].price = 2.54;
	strcpy(pr[3].name, "sausage");
	pr[4].barcode = 5;
	pr[4].price = 0.51;
	strcpy(pr[4].name, "cheese");
	
	for(int i = 0; i < 5; i++){
		
		Request barcode;
		
		close(fd[1]);
		read(fd[0], &barcode, sizeof(Request));
		
			
		close(fd_response[barcode.child_id][0]);
		for(int j = 0; j < 5; j++)
			if(barcode.barcode == pr[j].barcode)
				write(fd_response[barcode.child_id][1], &pr[j], sizeof(Product));
		close(fd_response[barcode.child_id][1]);
		
		
	}
	close(fd[0]);
	return 0;
	
}
	

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>


typedef struct {
    int code;
    char description[80];
    float price;
} Product;

int main() {
	int data_size = sizeof(Product);
    int fd = shm_open("/shared2", O_CREAT|O_EXCL|O_RDWR, S_IRUSR|S_IWUSR);
    
    ftruncate(fd, data_size);

    Product *product = (Product*)mmap(NULL, data_size, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);

    printf("Insert a produt code:\n");
    scanf("%d", &product->code);

    printf("Insert a product description:\n");
    scanf("%s", product->description);

	printf("Insert a product price:\n");
    scanf("%f", &product->price);
    
    if (munmap((void *)product, data_size) < 0) {
        printf("Error at munmap()!\n");
        exit(EXIT_FAILURE);
    }

    if (close(fd) < 0) {
        printf("Error at close()!\n");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}

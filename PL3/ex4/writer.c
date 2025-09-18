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

int main() {
	time_t t;
    srand((unsigned)time(&t));
    
    char chars[100];
    
    for (int i = 0; i < 100; i++)
	{
		chars[i] = 'A' + (rand() % 26);
	}
	
	int data_size = sizeof(char) * 100;
    int fd = shm_open("/shared4", O_CREAT|O_EXCL|O_RDWR, S_IRUSR|S_IWUSR);
    
    ftruncate(fd, data_size);

    char *shared_data = (char*)mmap(NULL, data_size, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);

    for (int i = 0; i < 100; i++)
	{
		shared_data[i] = chars[i];
	}

    if (munmap((void *)shared_data, data_size) < 0) {
        printf("Error at munmap()!\n");
        exit(EXIT_FAILURE);
    }

    if (close(fd) < 0) {
        printf("Error at close()!\n");
        exit(EXIT_FAILURE);
    }

    return EXIT_SUCCESS;
}

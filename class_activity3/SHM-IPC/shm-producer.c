#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>   // For shm_open, mmap
#include <sys/stat.h>   // For mode constants
#include <unistd.h>     // For ftruncate

int main()
{
    /* the size (in bytes) of shared memory object */
    const int SIZE = 4096;

    /* name of the shared memory object */
    const char *name = "OS-piseth";

    /* strings written to shared memory */
    const char *message_0 = "Hello";
    const char *message_1 = "Piseth!";

    /* shared memory file descriptor */
    int shm_fd;

    /* pointer to shared memory object */
    void *ptr;

    /* create the shared memory object */
    shm_fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    if(shm_fd == -1){
        perror("shm_open failed");
        exit(1);
    }

    /* configure the size of the shared memory object */
    if(ftruncate(shm_fd, SIZE) == -1){
        perror("ftruncate failed");
        exit(1);
    }

    /* memory map the shared memory object */
    ptr = mmap(0, SIZE, PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if(ptr == MAP_FAILED){
        perror("mmap failed");
        exit(1);
    }

    /* write to the shared memory object */
    sprintf(ptr, "%s", message_0);
    ptr += strlen(message_0);
    sprintf(ptr, "%s", message_1);
    ptr += strlen(message_1);

    /* debug print to see what was written */
    printf("Written to shared memory: %s%s\n", message_0, message_1);

    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main()
{
    const int SIZE = 4096;
    const char *name = "OS-piseth";  // Must match producer
    int shm_fd;
    void *ptr;

    // Open the shared memory object in read-only mode
    shm_fd = shm_open(name, O_RDONLY, 0666);
    if (shm_fd == -1) {
        perror("shm_open failed");
        exit(EXIT_FAILURE);
    }

    // Memory map the shared memory object
    ptr = mmap(0, SIZE, PROT_READ, MAP_SHARED, shm_fd, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap failed");
        exit(EXIT_FAILURE);
    }

    // Read and print the content from shared memory
    printf("Shared Memory Content: %s\n", (char *)ptr);

    // Optional: remove the shared memory object if done testing
    // shm_unlink(name);

    return 0;
}

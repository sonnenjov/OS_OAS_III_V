#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>
#define BUFF_SIZE 10
#define buff_name "/my_buff"
typedef struct {
        
        
        }item;

// int shm_open(const char *name,int oflag, mode_t mode );
int shm_open(buff_name, O_CREATE || O_RDWR, 0666);



typedef struct {

    item buffer[BUFF_SIZE];
    int in;
    int out;
} data;


item next_produced;
while (true) {
    while(((in+1) % BUFF_SIZE) == out) 
        ;

    buffer[in];
    in = (in+1) % BUFF_SIZE;
}

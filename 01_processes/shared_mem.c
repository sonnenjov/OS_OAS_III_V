#include <stdio.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <stdbool.h>
#include <sys/stat.h>
#define BUFF_SIZE 10
#define BUFF_NAME "/my_buff"
typedef struct {
        int value;
        
        }item;

typedef struct {

    item buffer[BUFF_SIZE];
    int in;
    int out;
} data;


int main (void) {


data *p;

 pv



int shm_open(const char *name,int oflag, mode_t mode );
int fd = shm_open(BUFF_NAME, O_CREAT | O_RDWR, 0666);


item next_produced;
while (true) {
    while(((p->in+1) % BUFF_SIZE) == p->out) 
        ;

    p->buffer[p->in] = next_produced;
    p->in = (p->in+1) % BUFF_SIZE;
}
}

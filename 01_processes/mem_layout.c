#include <stdio.h>
#include <stdlib.h>


int x;
int y = 15;

int main(int argc, char *argv[]) {

int *values;
int i;



values = (int *)malloc(sizeof(int)*5);

        for (int i=0;i < 5;i++) {
            
            values[i] = i;
    
        }
        return 0;

}


// after compiling gcc -o mem_layout mem_layout.c 
// running cmd size mem_layout we get info on text,data, bss, size in dec and hex and file name

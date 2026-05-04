#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <stdio.h>

#define MEN_SIZE 64

int main(int argc, char *argv[])
{

    printf("reading a file ...\n");

    if ( argc == 0 ){

        printf("%s you need to have a file name !", argv[0]);

    } 

    // ./escpe file.txt

    if ( argc == 2 ) {

        if ( argc != ".txt"){

            printf("usage : ./escape <filename> ");

        }

        char memory[MEN_SIZE];
        int n;

        int source = open(argv[1], O_RDWR);
        n = read(source, memory, MEN_SIZE);
        

        // printf(source file %d\n, fd -);

    }


}
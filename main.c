/*
main.c
the idea is to try to implement a simple shell in C
1. stdio.h
2. stdlib.h
3. string.h
4. unistd.h
5. sys/types.h
6. sys/wait.h
*/
#include "funcs.h"

#define MAX_LINE 80 /* The maximum length command */

int main(){
    if (startup() != 0){
        printf("An error occurred");
        return 1;
    }
    else{
        printf("Shell01> ");
        char *str = NULL; // init char
        size_t len = 0; // tells getline to allocate mem buffer because nothing is there rn
        if (getline(&str, &len, stdin) == -1){
            printf("Error");
            free(str);
            return -1;
        }
        printf("Command: %s", str);
        free(str);
        return 0;
    }
}




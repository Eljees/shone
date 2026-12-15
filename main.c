#include "funcs.h"

#define MAX_LINE 80 /* The maximum length command */

int main(){
    if (startup() != 0){
        printf("An error occurred");
        return 1;
    }
    else{
        char *str = NULL; // init char
        size_t len = 0; // tells getline to allocate mem buffer because nothing is there rn

        while (isOn){
            char cwd[1024];
            getcwd(cwd, sizeof(cwd));

            printf("%s on Shell01s> ", cwd);

            if (getline(&str, &len, stdin) == -1){
                printf("Error");
                free(str);
                return -1;
            }
            char *cmd;
            str[strcspn(str, "\n")] = '\0';
            cmd = strtok(str, " \t");
            char *arg = strtok(NULL, " \t");

            if (cmd == NULL){
                continue;
            }

            if (strcmp(cmd, "sayhi") == 0){
                printf("hii\n");
            }

            else if(strcmp(cmd, "cd") == 0){
                if (arg == NULL){
                    chdir(getenv("HOME"));
                }
                else{
                    if (chdir(arg) == -1){
                        printf("Path not traceable\n");
                    }
                }
            }

            else if(strcmp(cmd, "exit") == 0){
                raise(SIGTERM);
            }
        }
        free(str);
        return 0;
    }
}




/*
=================================================================================================

Copyright (c) 2026 Navigator000 (AKA "Navigator0", "navigator0")
Except for certain parties as explicitly mentioned, anyone is legally permitted
to copy, modify, merge, publish, distribute, sublicense,
and/or sell copies of this software and its source code (including funcs.c,
main.c and funcs.h) This does not apply to any and all parties (unless
explicitly exempted) that use scrapers/automated tools or any other methods to
find code and use it to train/fine-tune/etc.., AI models. This does NOT apply to
GitHub Inc. For further information, see LICENSE.md (AKA LICENSE)

==================================================================================================
*/

#include "funcs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main() {
	if (startup() != 0) {
		printf("An error occurred");
		return 1;
	}
	else {
		while (isOn) {
			char cwd[1024];
			getcwd(cwd, sizeof(cwd));

			char prompt[1100];
			snprintf(prompt, sizeof(prompt), "%s on Shell01> ", cwd);

			char *str = readCL(prompt);
			if (str == NULL) {
				printf(RED "Error\n" RESET);
				return -1;
			}

			char *args[MAX_LINE / 2 + 1];
			int i = 0;
			str[strcspn(str, "\n")] = '\0';
			char *token = strtok(str, " \t\"");

			while (token != NULL && i < MAX_LINE / 2) {
				args[i] = token;
				i++;
				token = strtok(NULL, " \t\"");
			}

			args[i] = NULL;

			if (args[0] == NULL) {
				free(str);
				continue;
			}

			if (strcmp(args[0], "sayhi") == 0)
				printf(BLUE "hii\n" RESET);

			else if (strcmp(args[0], "cd") == 0) {
				if (args[1] == NULL)
					chdir(getenv("HOME"));
				else {
					if (chdir(args[1]) == -1)
						printf(RED "Path not traceable\n" RESET);
				}
			}
			else if (strcmp(args[0], "plsmake") == 0){
				if (args[1] != NULL && strcmp(args[1], "flagch") == 0){
					printf("predefined flags:\n");
					printf("safe:		gcc -Wall -Wextra -g -fsanitize=address\n");
					printf("fast:		gcc -O2\n");
					printf("fastdebug:	gcc -O2 -g\n");
					printf("release:		gcc -O3 -DNDEBUG\n");
					continue;
				}
				
				// variables for arguments inside the first part: [args1]....[argsn]
				char *files[128];
				int file_count = 0;
				char *flags = "-Wall -Wextra -g -fsanitize=address";
				char *output = "main";
				
				
			}

			else if (strcmp(args[0], "exit") == 0)
				raise(SIGTERM);

				
			else {
				int pipe_pos = -1;
				for (int j = 0; args[j] != NULL; j++) {
					if (strcmp(args[j], "|") == 0) {
						pipe_pos = j;
						args[j] = NULL;
						break;
					}
				}

				if (pipe_pos == -1) {
					pid_t pid = fork();

					if (pid < 0)
						perror("fork");

					else if (pid == 0) {
						execvp(args[0], args);
						perror(args[0]);
						_exit(1);
					}

					else {
						int status;
						waitpid(pid, &status, 0);
					}
				}

				else {
					char **cmd1 = args;
					char **cmd2 = &args[pipe_pos + 1];
					if (cmd1[0] == NULL || cmd2[0] == NULL) {
						printf(RED "Syntax Error\n" RESET);
						free(str);
						continue;
					}
					int fd[2];
					if (pipe(fd) == -1) {
						perror("Pipe");
						free(str);
						continue;
					}
					else {
						pid_t pid1 = fork();
						if (pid1 < 0)
							perror("fork");
						else if (pid1 == 0) {
							dup2(fd[1], STDOUT_FILENO);
							close(fd[0]);
							close(fd[1]);
							execvp(cmd1[0], cmd1);
							perror(cmd1[0]);
							_exit(1);
						}
						pid_t pid2 = fork();

						if (pid2 < 0) {
							perror("fork");
						}
						else if (pid2 == 0) {
							dup2(fd[0], STDIN_FILENO);
							close(fd[0]);
							close(fd[1]);
							execvp(cmd2[0], cmd2);
							perror(cmd2[0]);
							_exit(1);
						}
						close(fd[0]);
						close(fd[1]);
						waitpid(pid1, NULL, 0);
						waitpid(pid2, NULL, 0);
					}
				}
			}
			free(str);
		}
		return 0;
	}
}

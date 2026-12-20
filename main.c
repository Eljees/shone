/*
=================================================================================================

Copyright (c) 2026 Navigator000 (AKA "Navigator0", "navigator0")
This program is licensed under the MIT License. You may distribute and edit this code with
attribution. For more details, see LICENSE.

Credits to contributors:
- nafia1337
- maxlongartist

=================================================================================================
*/


#include "funcs.h"
#include <fcntl.h>

typedef struct {
	char *input;
	int output_mode; // 0 none, 1 truncate (>), 2 append (>>)
	char *output;
} Redirect;

// Parse redirection tokens from args and remove them (and their targets) from argv.
static int parse_redirection(char **args, Redirect *redir) {
	redir->input = NULL;
	redir->output_mode = 0;
	redir->output = NULL;

	for (int i = 0; args[i] != NULL; i++) {
		int kind = 0; // 1 input, 2 output, 3 append
		char *path = NULL;
		int consumed = 0;

		if (strcmp(args[i], "<") == 0) {
			kind = 1;
			path = args[i + 1];
			consumed = 2;
		}
		else if (strcmp(args[i], ">") == 0) {
			kind = 2;
			path = args[i + 1];
			consumed = 2;
		}
		else if (strcmp(args[i], ">>") == 0) {
			kind = 3;
			path = args[i + 1];
			consumed = 2;
		}
		else if (args[i][0] == '<' && args[i][1] != '\0') {
			kind = 1;
			path = &args[i][1];
			consumed = 1;
		}
		else if (args[i][0] == '>' && args[i][1] == '>' && args[i][2] != '\0') {
			kind = 3;
			path = &args[i][2];
			consumed = 1;
		}
		else if (args[i][0] == '>' && args[i][1] != '\0' && args[i][1] != '>') {
			kind = 2;
			path = &args[i][1];
			consumed = 1;
		}

		if (kind == 0)
			continue;

		if (kind == 1 && redir->input != NULL) {
			fprintf(stderr, "shone: multiple input redirections are not supported\n");
			return -1;
		}
		if (kind != 1 && redir->output_mode != 0) {
			fprintf(stderr, "shone: multiple output redirections are not supported\n");
			return -1;
		}
		if (path == NULL || path[0] == '\0') {
			fprintf(stderr, "shone: syntax error: expected a file after '%s'\n", args[i]);
			return -1;
		}

		if (kind == 1)
			redir->input = path;
		else {
			redir->output_mode = kind == 2 ? 1 : 2;
			redir->output = path;
		}

		int j = i;
		while (args[j + consumed] != NULL) {
			args[j] = args[j + consumed];
			j++;
		}
		args[j] = NULL;
		i--;
	}
	return 0;
}

static int open_redirect(const char *path, int flags, int target) {
	int fd = open(path, flags, 0644);
	if (fd == -1) {
		perror(path);
		return -1;
	}
	if (dup2(fd, target) == -1) {
		perror("dup2");
		close(fd);
		return -1;
	}
	if (fd != target)
		close(fd);
	return 0;
}

static int apply_redirection(const Redirect *redir) {
	if (redir->input != NULL && open_redirect(redir->input, O_RDONLY, STDIN_FILENO) != 0)
		return -1;
	if (redir->output_mode == 1 && open_redirect(redir->output, O_WRONLY | O_CREAT | O_TRUNC, STDOUT_FILENO) != 0)
		return -1;
	if (redir->output_mode == 2 && open_redirect(redir->output, O_WRONLY | O_CREAT | O_APPEND, STDOUT_FILENO) != 0)
		return -1;
	return 0;
}

volatile sig_atomic_t child_running = 0;

int execute_command(char **args) {
	if (args[0] == NULL)
		return 0;

	if (strcmp(args[0], "sayhi") == 0) {
		printf(BLUE "hii\n" RESET);
		return 0;
	}
	else if (strcmp(args[0], "cd") == 0) {
		if (args[1] == NULL) {
			return chdir(getenv("HOME")) == 0 ? 0 : 1;
		}
		else {
			if (chdir(args[1]) == -1) {
				printf(RED "Path not traceable\n" RESET);
				return 1;
			}
			return 0;
		}
	}
	else if (strcmp(args[0], "plsmake") == 0) {
		if (args[1] != NULL && strcmp(args[1], "flagch") == 0) {
			printf("predefined flags:\n");
			printf("safe:		gcc -Wall -Wextra -g -fsanitize=address\n");
			printf("fast:		gcc -O2\n");
			printf("fastdebug:	gcc -O2 -g\n");
			printf("release:	gcc -O3 -DNDEBUG\n");
			printf("Syntax: plsmake" YELLOW " [file1.c] ... [fileN.c]" GREEN " as" YELLOW " <bin>" GREEN " with" YELLOW " <flag>" RESET " (or " GREEN "with" YELLOW " <flag>" GREEN " as" YELLOW " <bin>" RESET ")\n");
			return 0;
		}

		char *files[128];
		int file_count = 0;
		char *flags = "-Wall -Wextra -g -fsanitize=address";
		char *output = "main";
		int i = 1;

		while (args[i] != NULL && strcmp(args[i], "with") != 0 && strcmp(args[i], "as") != 0) {
			if (file_count < 128) {
				files[file_count] = args[i];
				file_count++;
			}
			i++;
		}

		if (file_count == 0) {
			printf(RED "No files added\n" RESET);
			return 1;
		}

		bool has_with = false;
		bool has_as = false;

		while (args[i] != NULL) {
			if (strcmp(args[i], "with") == 0) {
				if (has_with) {
					printf(RED "Cannot pair flags. Provide a single valid flag. (hint: use flagch to see usable flags)\n" RESET);
					return 1;
				}
				i++;
				if (args[i] == NULL) {
					printf(RED "No flag provided (hint: use flagch to see usable flags)\n" RESET);
					return 1;
				}
				if (strcmp(args[i], "safe") == 0) {
					flags = "-Wall -Wextra -g -fsanitize=address";
				}
				else if (strcmp(args[i], "fast") == 0) {
					flags = "-O2";
				}
				else if (strcmp(args[i], "fastdebug") == 0) {
					flags = "-O2 -g";
				}
				else if (strcmp(args[i], "release") == 0) {
					flags = "-O3 -DNDEBUG";
				}
				else {
					printf(RED "Invalid flag. (hint: use flagch to see usable flags)\n" RESET);
					return 1;
				}
				has_with = true;
				i++;
			}
			else if (strcmp(args[i], "as") == 0) {
				if (has_as) {
					printf(RED "Error: Duplicate 'as' keyword.\n" RESET);
					return 1;
				}
				i++;
				if (args[i] == NULL) {
					printf(RED "Error:" RESET " No filename provided\n");
					return 1;
				}
				output = args[i];
				has_as = true;
				i++;
			}
			else {
				break;
			}
		}

		if (args[i] != NULL) {
			printf(YELLOW "warning:" RESET " ignoring everything starting from '%s'. Do you want to continue? [y/n]\n", args[i]);
			char *choice = readCL("> ");

			if (choice == NULL) {
				printf("Writing to makefile...\n");
			}
			else {
				choice[strcspn(choice, "\n")] = '\0';

				if (strcmp(choice, "y") == 0 || strcmp(choice, "Y") == 0) {
					printf("Writing to makefile...\n");
					free(choice);
				}
				else if (strcmp(choice, "n") == 0 || strcmp(choice, "N") == 0) {
					printf("Restarting...\n");
					free(choice);
					return 1;
				}
				else {
					printf("Invalid choice\n");
					free(choice);
					return 1;
				}
			}
		}

		return makeFiles(files, file_count, flags, output);
	}
	else if (strcmp(args[0], "exit") == 0) {
		raise(SIGTERM);
		return 0;
	}
	else {
		int pipe_pos = -1;
		for (int j = 0; args[j] != NULL; j++) {
			if (strcmp(args[j], "|") == 0) {
				pipe_pos = j;
				break;
			}
		}

		if (pipe_pos == -1) {
			Redirect redir;
			if (parse_redirection(args, &redir) != 0)
				return 1;
			if (args[0] == NULL) {
				fprintf(stderr, "shone: syntax error: missing command\n");
				return 1;
			}

			pid_t pid = fork();

			if (pid < 0) {
				perror("fork");
				return 1;
			}
			else if (pid == 0) {
				if (apply_redirection(&redir) != 0)
					_exit(1);
				execvp(args[0], args);
				perror(args[0]);
				_exit(1);
			}
			else {
				int status;
				waitpid(pid, &status, 0);
				if (WIFEXITED(status))
					return WEXITSTATUS(status);
				return 1;
			}
		}
		else {
			char **cmd1 = args;
			char **cmd2 = &args[pipe_pos + 1];
			args[pipe_pos] = NULL;
			Redirect r1, r2;
			if (cmd1[0] == NULL || cmd2[0] == NULL) {
				printf(RED "Syntax Error\n" RESET);
				return 1;
			}
			if (parse_redirection(cmd1, &r1) != 0 || parse_redirection(cmd2, &r2) != 0)
				return 1;
			if (cmd1[0] == NULL || cmd2[0] == NULL) {
				printf(RED "Syntax Error\n" RESET);
				return 1;
			}
			int fd[2];
			if (pipe(fd) == -1) {
				perror("Pipe");
				return 1;
			}

			//child_running = 1; // here
			pid_t pid1 = fork();
			if (pid1 < 0) {
				perror("fork");
				return 1;
			}
			else if (pid1 == 0) {
				dup2(fd[1], STDOUT_FILENO);
				close(fd[0]);
				close(fd[1]);
				if (apply_redirection(&r1) != 0)
					_exit(1);
				execvp(cmd1[0], cmd1);
				perror(cmd1[0]);
				_exit(1);
			}

			//child_running = 1;
			pid_t pid2 = fork();
			if (pid2 < 0) {
				perror("fork");
				return 1;
			}
			else if (pid2 == 0) {
				dup2(fd[0], STDIN_FILENO);
				close(fd[0]);
				close(fd[1]);
				if (apply_redirection(&r2) != 0)
					_exit(1);
				execvp(cmd2[0], cmd2);
				perror(cmd2[0]);
				_exit(1);
			}
			close(fd[0]);
			close(fd[1]);
			int status2;
			waitpid(pid1, NULL, 0);
			waitpid(pid2, &status2, 0);
			if (WIFEXITED(status2))
				return WEXITSTATUS(status2);
			return 1;
		}
	}
}
int shell_prompt()
{
	char cwd[1024];
	getcwd(cwd, sizeof(cwd));

	char prompt[1100];
	snprintf(prompt, sizeof(prompt), "%s on shone> ", cwd);

	write(1, prompt, sizeof(prompt));
	return 0;
}

void	handler(int sig)
{
	(void)sig;
	if (!child_running)
	{
		write(1., "^C\n", 3);
		//write(1., "\n", 1);
		shell_prompt();
	}
	if (child_running)
	{
		write (1, "\n", 1);
	}
	return;
}



int main() {
	
	signal(SIGINT, handler);

	if (startup() != 0) {
		printf("An error occurred");
		return 1;
	}
	else {
		while (isOn) {
			char cwd[1024];
			getcwd(cwd, sizeof(cwd));

			char prompt[1100];
			snprintf(prompt, sizeof(prompt), "%s on shone> ", cwd);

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
			char **current_cmd = args;
			bool syntax_error = false;

			for (int j = 0; args[j] != NULL; j++) {
				if (strcmp(args[j], "&&") == 0) {
					if (current_cmd == &args[j] || args[j + 1] == NULL) {
						printf(RED "Syntax Error near '&&'\n" RESET);
						syntax_error = true;
						break;
					}
					args[j] = NULL;
					child_running = 1;
					int status = execute_command(current_cmd);
						
					child_running = 0;
					if (status != 0) {
						current_cmd = NULL; // Stop chain if command failed
						break;
					}
					current_cmd = &args[j + 1];
				}
			}

			if (!syntax_error && current_cmd != NULL) {	
				child_running = 1;
				execute_command(current_cmd);
				child_running = 0;
			}
			
			free(str);
		}
		return 0;
	}
}

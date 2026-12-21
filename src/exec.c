#include "shone.h"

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
		return builtin_plsmake(args);
	}
	else if (strcmp(args[0], "history") == 0) {
		return builtin_history(args);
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

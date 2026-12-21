/*
=================================================================================================

Copyright (c) 2026 Navigator000 (AKA "Navigator0", "navigator0")
This program is licensed under the MIT License. You may distribute and edit this code with
attribution. For more details, see LICENSE.

Credits to contributors:
- nafia1337
- maxlongartist
- MonkeFaceMode
=================================================================================================
*/

#include "shone.h"

int main(void) {
	signal(SIGINT, handler);

	if (startup() != 0) {
		printf("An error occurred");
		return 1;
	}
	else {
		loadHistory();
		atexit(saveHistory);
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

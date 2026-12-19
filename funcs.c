#include "funcs.h"
#include <stdio.h>
#include <termios.h>

char *history[MAX_HISTORY];
int history_count = 0;
struct termios orig_termios;
volatile sig_atomic_t isOn = false;

const char *getOS() {
#if defined(_WIN32) || defined(_WIN64)
	return "Windows";
#elif defined(__APPLE__) && defined(__MACH__)
	return "macOS";
#elif defined(__ANDROID__)
	return "Android"; // Check before __linux__ since Android defines both
#elif defined(__linux__)
	return "Linux";
#elif defined(__FreeBSD__)
	return "FreeBSD";
#elif defined(__unix__)
	return "Unix";
#else
	return "Unknown OS";
#endif
}
void disableRaw() {
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enableRaw() {
	tcgetattr(STDIN_FILENO, &orig_termios);
	atexit(disableRaw);
	struct termios raw = orig_termios;
	raw.c_lflag &= ~(ECHO | ICANON);
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void addHist(const char *cmd) {
	if (strlen(cmd) == 0)
		return;
	if (history_count > 0 && strcmp(history[history_count - 1], cmd) == 0)
		return;

	if (history_count < MAX_HISTORY) {
		history[history_count++] = strdup(cmd);
	}
	else {
		free(history[0]);
		memmove(history, history + 1, sizeof(char *) * (MAX_HISTORY - 1));
		history[MAX_HISTORY - 1] = strdup(cmd);
	}
}

void refLine(const char *prompt, const char *buf, int cursor) {
	printf("\r\033[K%s%s", prompt, buf);
	int back = strlen(buf) - cursor;
	if (back > 0)
		printf("\033[%dD", back);
	fflush(stdout);
}

char *readCL(const char *prompt) {
	enableRaw();
	char *buf = calloc(MAX_LINE, sizeof(char));
	int len = 0, cursor = 0;
	int hist_idx = history_count;

	printf("%s", prompt);
	fflush(stdout);

	while (true) {
		char c;
		if (read(STDIN_FILENO, &c, 1) <= 0)
			break;

		if (c == '\n' || c == '\r') {
			printf("\n");
			break;
		}
		else if (c == 127 || c == '\b') {
			if (cursor > 0) {
				memmove(&buf[cursor - 1], &buf[cursor], len - cursor + 1);
				cursor--;
				len--;
				refLine(prompt, buf, cursor);
			}
		}
		else if (c == '\033') {
			char seq[2];
			if (read(STDIN_FILENO, &seq[0], 1) == 0)
				continue;
			if (read(STDIN_FILENO, &seq[1], 1) == 0)
				continue;

			if (seq[0] == '[') {
				if (seq[1] == 'A' && hist_idx > 0) {
					hist_idx--;
					strcpy(buf, history[hist_idx]);
					len = cursor = strlen(buf);
					refLine(prompt, buf, cursor);
				}
				else if (seq[1] == 'B') {
					if (hist_idx < history_count - 1) {
						hist_idx++;
						strcpy(buf, history[hist_idx]);
					}
					else {
						hist_idx = history_count;
						buf[0] = '\0';
					}
					len = cursor = strlen(buf);
					refLine(prompt, buf, cursor);
				}
				else if (seq[1] == 'C' && cursor < len) {
					cursor++;
					refLine(prompt, buf, cursor);
				}
				else if (seq[1] == 'D' && cursor > 0) {
					cursor--;
					refLine(prompt, buf, cursor);
				}
			}
		}
		else if (c >= 32 && c < 127 && len < MAX_LINE - 1) {
			memmove(&buf[cursor + 1], &buf[cursor], len - cursor + 1);
			buf[cursor++] = c;
			len++;
			refLine(prompt, buf, cursor);
		}
	}

	disableRaw();
	addHist(buf);
	return buf;
}

void printCentered(const char *color, const char *text) {
	struct winsize w;
	ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
	int pad = (w.ws_col - strlen(text)) / 2;
	if (pad < 0)
		pad = 0;
	printf("%*s%s%s\n" RESET, pad, "", color, text);
}

void onSignalReceived(int signum) {
	if (signum == SIGCONT)
		isOn = 1;
	else if (signum == SIGTERM)
		isOn = 0;
}

int startup(void) {
	printf("\033[H\033[2J");
	fflush(stdout);
	printCentered(YELLOW, getOS());
	printCentered(BLUE, "Welcome to shone!");

	if (signal(SIGCONT, onSignalReceived) == SIG_ERR) {
		printf(RED "An error occurred" RESET);
		return -1;
	}
	if (signal(SIGTERM, onSignalReceived) == SIG_ERR) {
		printf(RED "Could not register SIGTERM" RESET);
		return -1;
	}
	raise(SIGCONT);
	return 0;
}

int makeFiles(char *files[], int file_count, char *flags, char *output) {
	FILE *fp;
	fp = fopen("Makefile", "w");
	if (fp == NULL) {
		printf("Makefile writing failed");
		return 1;
	}
	fprintf(fp, "CC = gcc\n");
	fprintf(fp, "CFLAGS = %s\n", flags);
	fprintf(fp, "TARGET = %s\n", output);
	fprintf(fp, "SRC =");
	for (int j = 0; j < file_count; j++) {
		fprintf(fp, " %s", files[j]);
	}
	fprintf(fp, "\n\n");
	fprintf(fp, "all: $(TARGET)\n\n");
	fprintf(fp, "$(TARGET): $(SRC)\n");
	fprintf(fp, "\t$(CC) $(CFLAGS) $(SRC) -o $(TARGET)\n\n");
	fprintf(fp, "clean:\n");
	fprintf(fp, "\trm -f $(TARGET)\n");
	fclose(fp);
	return 0;
}

/*
CC = gcc
CFLAGS = -Wall -Wextra -g -fsanitize=address
TARGET = [TARGET]
SRC = main.c funcs.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
*/
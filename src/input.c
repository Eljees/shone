#include "shone.h"
#include <termios.h>

static char *history[MAX_HISTORY];
static int history_count = 0;
static struct termios orig_termios;

void disableRaw(void) {
	tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enableRaw(void) {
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

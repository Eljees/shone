#include "shone.h"

const char *getOS(void) {
#if defined(_WIN32) || defined(_WIN64)
	return "Windows";
#elif defined(__APPLE__) && defined(__MACH__)
	return "macOS";
#elif defined(__ANDROID__)
	return "Android";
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

void printCentered(const char *color, const char *text) {
	struct winsize w;
	ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
	int pad = (w.ws_col - strlen(text)) / 2;
	if (pad < 0)
		pad = 0;
	printf("%*s%s%s\n" RESET, pad, "", color, text);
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

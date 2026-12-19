#ifndef funcs
#define funcs

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdbool.h>
#include <signal.h>
#include <sys/ioctl.h>

#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RESET   "\033[0m"

#define MAX_HISTORY 100
#define MAX_LINE 1024

extern char *files;
extern int file_count;
extern char *flags;
extern char *output;

void disableRaw();
void enableRaw();
void addHist(const char *cmd);
void refLine(const char *prompt, const char *buf, int cursor); 
char *readCL(const char *prompt);
void printCentered(const char *color, const char *text);
extern volatile sig_atomic_t isOn;
extern bool isBackground;
const char* getOS();
extern void onSignalReceived(int signum);
int main();
int startup(void);
int makeFiles(char *files[], int file_count, char *flags, char *output);

#endif

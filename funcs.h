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

extern volatile sig_atomic_t isOn;
extern void onSignalReceived(int signum);
int main();
int startup(void);
int initProcess(void);
int modifyProcess(void);
int shutDown(void);

#endif

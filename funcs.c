#include "funcs.h"

volatile sig_atomic_t isOn = false;

void onSignalReceived(int signum){
    if (signum == SIGCONT){
        isOn = 1;
    }
    else if (signum == SIGTERM){
        isOn = 0;
    }
}

int startup(){
    if (signal(SIGCONT, onSignalReceived) == SIG_ERR){
        printf("An error occurred");
        return -1;
    }
    if (signal(SIGTERM, onSignalReceived) == SIG_ERR){
        printf("Could not register SIGTERM");
        return -1;
    }
    raise(SIGCONT);
    return 0;
}
#include <_stdio.h>
#include <_string.h>
#include <signal.h>
#include <stdbool.h>
#include <sys/param.h>
#include <sys/signal.h>
#include <unistd.h>
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <libproc.h>
#include <stdlib.h>
#include <time.h>

#include "flags.h"


#define MAIN_UID 501
#define MAX_PROCESS_NAME_LEN 50

struct procs {
    char **procs;
    int nprocs;
};
struct lock_config {
    double lockin_duration;
    time_t start_time;
    struct procs P;
    c_flags flags;
};

struct lock_config LC;

/* Cleanup & Error Handling */
void lockin_error(char *s) {
    perror(s);
    exit(1);
}

void lockin_free() {
    printf("Cleaning up LockIn\n");
    for (int i =0; i < LC.P.nprocs; i++) {
        free(LC.P.procs[i]);
    }
    free(LC.P.procs);
    printf("Finished cleaning up\n");
}

/* Process Handling */
char* lower(char *name) {
    for (int i=0; name[i] != '\0'; i++) {
        name[i] = tolower(name[i]);
    }

    return name;
}

void terminate_procs(pid_t pid) {
   
    char name[2*MAXCOMLEN];
    proc_name(pid, name, sizeof(name));
    
    char *name_lower = lower(name);

    for (int i=0; i < LC.P.nprocs; i++) {
        if (strncmp(name_lower, LC.P.procs[i], strlen(LC.P.procs[i])) == 0) {
            kill(pid, SIGTERM);
            printf("terminating process: %s with PID: %d\n", name, pid);
        }
    }
}

void append_proc(char *s) {
    // allocate the linelength at P.procs
    LC.P.procs = realloc(LC.P.procs, sizeof(char *) * (LC.P.nprocs + 1));
    LC.P.procs[LC.P.nprocs] = s;
    LC.P.nprocs++;
}

void read_procs() {

    printf("\nPlease provide names of processes you would like to block and 'done' when finished\n");

    while (1) {
        char *proc = malloc( MAX_PROCESS_NAME_LEN);
        scanf("%s", proc);
        if (strcmp(proc, "done") == 0 || strcmp(proc, "Done") == 0) break;
        append_proc(proc);
    }
}

/* SIGNAL Control */
void sigint_handler(int signal) {
    (void)signal;

    if (LC.flags & HARDWARE_KEY) {
        printf("\n"); // go new line so ^C doesn't stick
        lockin_free();
        exit(1);
    } else {
        printf("\nStay locked in you got this");
    }
}

/* Main */
void lockin_init() {
    LC.P.nprocs = 0;

    printf("Welcome to LockIn!\n");
    printf("Please provide the amount of time (hours) that you would like to sleep for\n");
    
    int v = scanf("%lf", &LC.lockin_duration);
    if (v == 0 || v == EOF){ 
        lockin_error("Invalid LockIn duration provided");
    }

    LC.lockin_duration = LC.lockin_duration * 3600; // turn hours to seconds
    LC.start_time = time(NULL);

    read_procs();

    LC.flags = HARDWARE_KEY; // tmp add flag too allow control c logic. 
    signal(SIGINT, sigint_handler); // After user locks in catch sigint and don't let them out.
}

int main(int argc, char *argv[]) {
    lockin_init();

    while (difftime(time(NULL), LC.start_time) < LC.lockin_duration) {
        int n = proc_listpids(PROC_RUID_ONLY, MAIN_UID, NULL, 0); 
        pid_t *pids = malloc(n); // Returns size in bytes. so we don't need to multiple processs by the bytes or would end up wit h4x more mem the needed
        int k = proc_listpids(PROC_RUID_ONLY, MAIN_UID, pids, n);  // Returns the bytes written not the number of processes
        int p_amount = k / sizeof(pid_t);
    
    
        for (int i=0; i < p_amount; i++){ 
            int pid = pids[i];
            if (pid == 0) continue;
            terminate_procs(pid);
        }

        free(pids);
        sleep(1); // Sleep for 1 sec because the time loop will put a lot of load on the cpu
    }

    lockin_free();

    return 0;
}
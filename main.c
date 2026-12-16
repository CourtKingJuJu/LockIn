#include <_stdio.h>
#include <_string.h>
#include <signal.h>
#include <sys/signal.h>
#include <unistd.h>
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <libproc.h>
#include <stdlib.h>

#define MAIN_UID 501
#define MAX_PROCESS_NAME_LEN 50

struct procs {
    char **procs;
    int nprocs;
};
struct lock_config {
    unsigned int sleep_time;
    pid_t *pids;
    int npids;
    struct procs P;
};

struct lock_config LC;

char* lower(char *name) {
    for (int i=0; name[i] != '\0'; i++) {
        name[i] = tolower(name[i]);
    }

    return name;
}

void block_process(pid_t pid) {
    kill(pid, SIGSTOP);
    printf("Blocking process: %d\n", pid);

}

void unblock_process(pid_t pid) {
    kill(pid, SIGCONT);
    printf("Unblocking process: %d\n", pid);
}

void add_pid(pid_t pid) {
    // Add Pid to list of pids. 
    LC.pids = realloc(LC.pids, sizeof(int) * (LC.npids + 1));
    LC.pids[LC.npids] = pid;
    LC.npids++;
} 

void sort_process(pid_t pid) {
   
    char name[2*MAXCOMLEN];
    proc_name(pid, name, sizeof(name));
    
    char *name_lower = lower(name);

    for (int i=0; i < LC.P.nprocs; i++) {
        if (strncmp(name_lower, LC.P.procs[i], strlen(LC.P.procs[i])) == 0) {
            add_pid(pid);
            printf("Adding process: %s with PID: %d\n", name, pid);
        }
    }   
}

void append_proc(char *s) {
    // allocate the linelength at P.procs
    LC.P.procs = realloc(LC.P.procs, sizeof(char *) * (LC.P.nprocs + 1));

    LC.P.procs[LC.P.nprocs] = malloc( MAX_PROCESS_NAME_LEN);
    LC.P.procs[LC.P.nprocs] = s;

    printf("Process Name: %s\n", LC.P.procs[LC.P.nprocs]);

    LC.P.nprocs++;
}

void read_procs() {

    printf("\nPlease provide names of processes you would like to block and 'done' when finished\n");

    while (1) {
        char *proc = malloc( MAX_PROCESS_NAME_LEN);
        scanf("%s", proc);
        if (strcmp(proc, "done") == 0 || strcmp(proc, "Done") == 0) break;
        append_proc(proc);
        free(proc);
    }
}

void lockin_init() {
    LC.P.nprocs = 0;
    LC.npids = 0;

    printf("Welcome to LockIn!\n");
    printf("Please provide the amount of time (hours) that you would like to sleep for\n");
    scanf("%d", &LC.sleep_time);
    LC.sleep_time = LC.sleep_time * 3600;

    read_procs();
}

int main(int argc, char *argv[]) {
    // if (argc >= 2) {
    //     LC.P.nprocs = 0;
    //     LC.npids = 0;
    //     char *filename = argv[1];
    //     read_procs(filename);
    // } 
    // else {
    //     printf("Please provide file of processes to block");
    //     return 1;
    // }
    lockin_init();

    // int n = proc_listpids(PROC_RUID_ONLY, MAIN_UID, NULL, 0); 
    // pid_t *pids = malloc(n); // Returns size in bytes. so we don't need to multiple processs by the bytes or would end up wit h4x more mem the needed
    // int k = proc_listpids(PROC_RUID_ONLY, MAIN_UID, pids, n);  // Returns the bytes written not the number of processes

    // int p_amount = k / sizeof(pid_t);


    // for (int i=0; i < p_amount; i++){ 
    //     int pid = pids[i];
    //     if (pid == 0) continue;
    //     sort_process(pid);
    // }

    // for (int i=0; i < LC.npids; i++){
    //     block_process(LC.pids[i]);
    // }

    // sleep(120);

    // for (int i=0; i < LC.npids; i++){
    //     unblock_process( LC.pids[i]);
    // }

    return 0;
}
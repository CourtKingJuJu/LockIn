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

struct procs {
    char **procs;
    int nprocs;
};
struct lock_config {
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

void append_procs(char *s, int len) {
    // allocate the linelength at P.procs
    LC.P.procs = realloc(LC.P.procs, sizeof(char *) * (LC.P.nprocs + 1));

    LC.P.procs[LC.P.nprocs] = malloc(len + 1);
    memcpy(LC.P.procs[LC.P.nprocs], s, len);
    LC.P.procs[LC.P.nprocs][len] = '\0';

    LC.P.nprocs++;

    printf("Process Name: %s\n", LC.P.procs[LC.P.nprocs-1]);
}

void read_procs(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        printf("Unable to read file");
        exit(1);
    }

    char *line = NULL;
    size_t linecap = 0;
    ssize_t linelen;

    while ((linelen = getline(&line, &linecap, fp)) != -1){ 
        while (linelen > 0 && (line[linelen - 1] == '\n' || line[linelen - 1] == '\r')) 
            linelen--;
        append_procs(line, linelen);
    }
}

int main(int argc, char *argv[]) {
    // read file of procs to block
    if (argc >= 2) {
        LC.P.nprocs = 0;
        LC.npids = 0;
        char *filename = argv[1];
        read_procs(filename);
    } 
    else {
        printf("Please provide file of processes to block");
        return 1;
    }

    int n = proc_listpids(PROC_RUID_ONLY, MAIN_UID, NULL, 0); 
    pid_t *pids = malloc(n); // Returns size in bytes. so we don't need to multiple processs by the bytes or would end up wit h4x more mem the needed
    int k = proc_listpids(PROC_RUID_ONLY, MAIN_UID, pids, n);  // Returns the bytes written not the number of processes

    int p_amount = k / sizeof(pid_t);


    for (int i=0; i < p_amount; i++){ 
        int pid = pids[i];
        if (pid == 0) continue;
        sort_process(pid);
    }

    for (int i=0; i < LC.npids; i++){
        block_process(LC.pids[i]);
    }

    sleep(120);

    for (int i=0; i < LC.npids; i++){
        unblock_process( LC.pids[i]);
    }

    return 0;
}
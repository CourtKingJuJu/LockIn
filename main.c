#include <_stdio.h>
#include <_string.h>
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <libproc.h>
#include <stdlib.h>
#include <sys/proc_info.h>

#define MAIN_UID 501

struct procs {
    char **procs;
    int nprocs;
};

struct procs P;

char* lower(char *name) {
    for (int i=0; name[i] != '\0'; i++) {
        name[i] = tolower(name[i]);
    }

    return name;
}

void sort_process(pid_t pid) {
    struct proc_bsdinfo info;    
    proc_pidinfo(pid, PROC_PIDTBSDINFO, 0, &info, sizeof(info));

    char name[2*MAXCOMLEN];
    proc_name(pid, name, sizeof(name));
    
    char *name_lower = lower(name);

    for (int i=0; i < P.nprocs; i++) {
        if (strncmp(name_lower, P.procs[i], strlen(P.procs[i])) == 0) {
            printf("PID: %d PID name: %s Parent ID: %d\n", pid, name, info.pbi_ppid);
        }
    }   
}

void append_procs(char *s, int len) {
    // allocate the linelength at P.procs
    P.procs = realloc(P.procs, sizeof(char *) * (P.nprocs + 1));

    P.procs[P.nprocs] = malloc(len + 1);
    memcpy(P.procs[P.nprocs], s, len);
    P.procs[P.nprocs][len] = '\0';

    P.nprocs++;

    printf("Process Name: %s | Num Procs %d\n", P.procs[P.nprocs-1], P.nprocs);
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
        P.nprocs = 0;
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


    return 0;
}
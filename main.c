#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <libproc.h>
#include <stdlib.h>
#include <sys/proc_info.h>

char* lower(char *name) {
    for (int i=0; name[i] != '\0'; i++) {
        name[i] = tolower(name[i]);
    }

    return name;
}

void print_process(pid_t pid) {
    struct proc_bsdinfo info;    
    proc_pidinfo(pid, PROC_PIDTBSDINFO, 0, &info, sizeof(info));

    char name[2*MAXCOMLEN];
    proc_name(pid, name, sizeof(name));
    
    char *name_lower = lower(name);

    if (strncmp(name_lower, "steam", 4) == 0) {
        printf("PID: %d PID name: %s Parent ID: %d\n", pid, name, info.pbi_ppid);
    }   
}

int main(int argc, char *argv[]) {
    // Plan so far. 1. Get size of for all process ids
    // 2. Create buffer with size of the processes
    // 3. Loop through the processes if the name is equal to a input file with the processes we want to lock out then kill.
    // 4. let this loop run until specified time is reached. 


    int n = proc_listpids(PROC_RUID_ONLY, 501, NULL, 0); 
    pid_t *pids = malloc(n); // Returns size in bytes. so we don't need to multiple processs by the bytes or would end up wit h4x more mem the needed
    int k = proc_listpids(PROC_RUID_ONLY, 501, pids, n);  // Returns the bytes written not the number of processes

    int p_amount = k / sizeof(pid_t);


    for (int i=0; i < p_amount; i++){ 
        int pid = pids[i];
        if (pid == 0) continue;
        print_process(pid);
    }


    return 0;
}
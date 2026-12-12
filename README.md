# LockIn

A project that locks down specific applications and streamlines focus.

Plan so far

1. Read in a file with lines of processes to block in all lowercase.
2. Get a buffer with size of all the current running process with UID 501 (my user id).
3. Fill the buffer with the current processes.
4. Termination condition: If a name in the read file matches the name of the process kill the process. (this condition should be able to get better)
5. But this in a loop (2-4). Constantly check the processes fill the buffer and check the names of the processes and kill them.

# LockIn

A project that locks down specific applications and streamlines focus.

Plan so far

1. Read in a file with lines of processes to block in all lowercase.
2. Get a buffer with size of all the current running process with UID 501 (my user id).
3. Fill the buffer with the current processes.
4. Termination condition: If a name in the read file matches the name of the process kill the process. (this condition should be able to get better)
5. But this in a loop (2-4). Constantly check the processes fill the buffer and check the names of the processes and kill them.

Read in the file with the processes name to block. Take the processes names and save them in an array of strings. keep track of the number of process names that have been read in. Use the name of the processes to create an array of PIDs.
Use this array of PIDs to block all the relevant processes in hopes we block something that blocks that specific process.
Wait a certain amount of time then loop through the array of PIDs and unblock all the processes.

Version 2

Instead of reading a file we will use the standard input. this works well because then we can run this anywhere on my pc without needing to edit a file.
Currently we are pausing and unpausing processes. This works but instead we will create a thread that watches for the specific amount of time. we can have this thread repeatedly 1. get the size of the buffer needed for the current processes running. 2. fill the buffer with the current processes running. 3. get the names of all the current pids we just got. 4. kill if any match the processes that are being blocked.

Version 2 To do

- Error handling making sure time is put in a decimal value.
- Update code base to C23 from C17

Finished

- make input seconds take in decimal numbers so people can block for 1.5 hours.

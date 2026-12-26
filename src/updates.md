# Plan + Code Updates

Plan so far

Read in the file with the processes name to block. Take the processes names and save them in an array of strings. keep track of the number of process names that have been read in. Use the name of the processes to create an array of PIDs.
Use this array of PIDs to block all the relevant processes in hopes we block something that blocks that specific process.
Wait a certain amount of time then loop through the array of PIDs and unblock all the processes.

## Update 3 (Current)

This update is all about handling SIGINT and only termination logic. we don't want someone to easily be able to get out of being locked in once they have set their day. If someone uses SIGINT we want to catch it then check if a hardware flag is present. This will be a USB that is required to unlock. The USB implementation has a few steps.

1. Setting up the flags in a flags.h
2. Getting an USB and reading it's properties through some c lib (Not sure what lib but a lib). Match these properties to hardcoded properties of that usb and if the properties match set the flag True
3. Once we have all the usb logic we want to allow the user to dynamically set their hardware key. This will be a onetime run that saves a file of their master usb keys data and will only unlock when the properties are matched.

## Update 2 (Done)

Instead of reading a file we will use the standard input. this works well because then we can run this anywhere on my pc without needing to edit a file.
Currently we are pausing and unpausing processes. This works but instead we will create a thread that watches for the specific amount of time. we can have this thread repeatedly 1. get the size of the buffer needed for the current processes running. 2. fill the buffer with the current processes running. 3. get the names of all the current pids we just got. 4. kill if any match the processes that are being blocked.

- make input seconds take in decimal numbers so people can block for 1.5 hours.
- Error handling making sure time is put in a decimal value.

## Update 4 (Backlog)

This update would be all about process termination case. Currently LockIn process is responsible for handling the blocking of the process. So even though at this point we handle SIGINT if the user just x's the program they are unlocked. Thats why would we would change the termination condition to be monitored by the OS. Something we genuinely set in the OS and then unset after the time is hit or the early unblocking conditions are met.

1. Figure out a way to block processes using the OS and not reading in PIDs.
2. Remove legacy PID reading.
3. Handle the case where someone does kill lockIn the process. we would still want to return their os to normal after the set time, this would be important and actually rewards the user for not trying to get out of being locked in without the hardware key.

## Update 5 (Backlog)

At some point I would like to change from using C17 to using C23. this could be for next project but ideally we start now.

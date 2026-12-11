#include<stdio.h>
#include<stdlib.h>
#include<errno.h>
#include<sys/utsname.h>

int main()
{
    int r=system("cat /proc/1/status");

}
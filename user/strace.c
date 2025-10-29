#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(2, "Usage: strace command [args...]\n");
        exit(1);
    }

    int pid = fork();
    if (pid < 0)
    {
        fprintf(2, "strace: fork failed\n");
        exit(1);
    }

    if (pid == 0)
    {
        // child process: exec the target program
        exec(argv[1], &argv[1]);
        fprintf(2, "strace: exec %s failed\n", argv[1]);
        exit(1);
    }
    else
    {
        // parent process: trace the child
        if (trace(pid) < 0)
        {
            fprintf(2, "strace: trace %d failed\n", pid);
            exit(1);
        }
        wait(0);
    }

    exit(0);
}

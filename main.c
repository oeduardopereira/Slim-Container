#define _GNU_SOURCE
#include <sched.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>
#include <sys/mount.h>
#include <sys/stat.h>
#include <unistd.h>

#define STACK_SIZE (1024 * 1024)

int setup_cgroups(int child_pid) {
    printf("[Host]: Setting up memory to 50MB!\n");

    mkdir("/sys/fs/cgroup/slim-container", 0755);

    FILE *fl_mem = fopen("/sys/fs/cgroup/slim-container/memory.max", "w");
    if (fl_mem != NULL) {
        fprintf(fl_mem, "50000000\n");
        fclose(fl_mem);
    } else perror("[Host]: Error to handle memory.max file!\n");
    
    FILE *fl_mem_swap = fopen("/sys/fs/cgroup/slim-container/memory.swap.max", "w");
    if (fl_mem_swap != NULL) {
        fprintf(fl_mem_swap, "0\n");
        fclose(fl_mem_swap);
    } else perror("[Host]: Error to handle memory.swap.max file!\n");
    
    FILE *fl_proc = fopen("/sys/fs/cgroup/slim-container/cgroup.procs", "w");
    if (fl_proc != NULL) {
        fprintf(fl_proc, "%d\n", child_pid);
        fclose(fl_proc);
    } else perror("[Host]: Error to add container pid to cgroup!\n");

    return 1;
}

int container_main(void *arg) {
    printf("\n[Container] PID: %d\n", getpid());

    mount("none", "/", NULL, MS_REC | MS_PRIVATE, NULL);

    if(chdir("./rootfs") != 0) {
        perror("[Container]: Error to entry /rootfs dir!\n");
        return 1;
    }

    if(chroot(".") != 0) {
        perror("[Container]: Error to isolate proccess!\n");
        return 1;
    }

    printf("[Container]: Success to create new root directory!\n");

    if (mount("proc", "/proc", "proc", 0, NULL) != 0) {
        perror("[Container]: Error to mount /proc dir!\n");
        return 1;
    }
    printf("[Container]: Success to mount /proc dir!\n\n");

    char *cmd[] = {"/bin/sh", NULL};
    execv(cmd[0], cmd);

    printf("[Container] Error to exec bash!\n");
    return 1;
}

int main() {
    printf("[Host]: Starting slim-container. PID: %d\n", getpid());
    
    char *stack = malloc(STACK_SIZE);
    if (stack == NULL) {
        perror("[Host]: Error to alloc mem to stack\n");
        exit(1);
    }

    char *stack_top = stack + STACK_SIZE;

    int pid = clone(container_main, stack_top, CLONE_NEWPID | CLONE_NEWNS | CLONE_NEWNET | SIGCHLD, NULL);
    if (pid == -1) {
        perror("[Host]: Error with clone() syscall\n");
        exit(1);
    }

    setup_cgroups(pid);

    waitpid(pid, NULL, 0);
    printf("[Host]: Finish container!\n");

    free(stack);

    return 0;
}

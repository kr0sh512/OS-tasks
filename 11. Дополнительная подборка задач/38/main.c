#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

unsigned VirtIntoPhis(segment *SegTable, unsigned VirtAddr);

int main(void)
{
    segment SegTable[8] = {{0, 0}};
    unsigned VirtAddr;
    unsigned SegNum;
    unsigned SegAddr;
    unsigned size;

    if (scanf("%x", &VirtAddr) != 1) {
        return 1;
    }
    while (scanf("%u %x %u", &SegNum, &SegAddr, &size) == 3) {
        if (SegNum >= 8) {
            return 1;
        }
        SegTable[SegNum].size = size;
        SegTable[SegNum].SegAddr = SegAddr;
    }
    if (!feof(stdin)) {
        return 1;
    }

    pid_t child = fork();
    if (child < 0) {
        return 1;
    }
    if (child == 0) {
        printf("0x%08X\n", VirtIntoPhis(SegTable, VirtAddr));
        return 0;
    }

    int status;
    while (waitpid(child, &status, 0) < 0) {
        if (errno != EINTR) {
            return 1;
        }
    }
    if (WIFEXITED(status)) {
        int code = WEXITSTATUS(status);
        if (code == 0) {
            return 0;
        }
        printf("exit %d\n", code);
        return 0;
    }
    return 1;
}

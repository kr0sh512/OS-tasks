#include <errno.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

unsigned int VirtIntoPhys(unsigned int VirtAdr, segment *SegTable);

int main(void)
{
    segment SegTable[16] = {{0}};
    unsigned int VirtAdr;
    unsigned int index;
    unsigned int base;
    unsigned int size;

    if (scanf("%x", &VirtAdr) != 1) {
        return 1;
    }
    while (scanf("%u %x %u", &index, &base, &size) == 3) {
        if (index >= 16) {
            return 1;
        }
        SegTable[index].size = size;
        SegTable[index].SegAdr = base;
    }
    if (!feof(stdin)) {
        return 1;
    }

    pid_t child = fork();
    if (child < 0) {
        return 1;
    }
    if (child == 0) {
        printf("0x%08X\n", VirtIntoPhys(VirtAdr, SegTable));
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

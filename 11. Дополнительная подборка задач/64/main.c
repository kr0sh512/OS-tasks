#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* segment должен быть определён решением перед включением этого harness. */
unsigned int VirtIntoPhys(unsigned int VirtAdr, segment *SegTable);

static void sigusr1_handler(int signo)
{
    static const char message[] = "signal SIGUSR1\n";
    (void)signo;
    (void)write(STDOUT_FILENO, message, sizeof(message) - 1);
    _exit(0);
}

int main(void)
{
    segment SegTable[4] = {{0}};
    unsigned int VirtAdr;
    unsigned int index;
    unsigned int base;
    unsigned int size;

    if (scanf("%x", &VirtAdr) != 1) {
        return 1;
    }
    while (scanf("%u %x %x", &index, &base, &size) == 3) {
        if (index >= 4) {
            return 1;
        }
        SegTable[index].SegAdr = base;
        SegTable[index].size = size;
    }
    if (!feof(stdin)) {
        return 1;
    }

    if (signal(SIGUSR1, sigusr1_handler) == SIG_ERR) {
        return 1;
    }
    printf("0x%08X\n", VirtIntoPhys(VirtAdr, SegTable));
    return 0;
}

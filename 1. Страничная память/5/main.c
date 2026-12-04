#include <signal.h>
#include <stdio.h>
#include <unistd.h>

const int SIGPL = SIGUSR1;
const int No_Page = 1;

enum { PAGE_COUNT = 1U << 23 };
static unsigned Page_Tab[PAGE_COUNT];

int main(void)
{
    unsigned Virt_A;
    int requested_pid;
    unsigned vpn;
    unsigned entry;

    if (scanf("%x %d %x %x", &Virt_A, &requested_pid, &vpn, &entry) != 4) {
        return 1;
    }
    if (vpn >= PAGE_COUNT) {
        return 1;
    }

    /* Тестовый PID из входа не используем, чтобы не посылать сигнал чужому процессу. */
    (void)requested_pid;
    (void)signal(SIGPL, SIG_IGN);
    Page_Tab[vpn] = entry;
    printf("0x%08X\n", To_PA(Page_Tab, Virt_A, (int)getpid()));
    return 0;
}

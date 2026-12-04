#include <signal.h>
#include <stdio.h>
#include <unistd.h>

const int SIGPL = SIGUSR1;
const int No_Page = 1;

enum { PAGE_COUNT = 1U << 20 };
static record table[PAGE_COUNT];
static unsigned packed_table[PAGE_COUNT];

static void record_signal_handler(int signo)
{
    static const char message[] = "record signal=SIGUSR2\n";
    (void)signo;
    (void)write(STDOUT_FILENO, message, sizeof(message) - 1);
}

int main(void)
{
    unsigned VA;
    unsigned PP;
    unsigned present;
    unsigned packed_entry;

    if (scanf("%x %x %u %x", &VA, &PP, &present, &packed_entry) != 4) {
        return 1;
    }

    unsigned vp = VA >> 12;
    table[vp].PP = PP;
    table[vp].p = (unsigned char)present;
    packed_table[vp] = packed_entry;

    (void)signal(SIGUSR2, record_signal_handler);
    printf("0x%08X\n", VA_to_PA(VA, table));
    printf("0x%08X\n", VA_to_PA_packed(VA, packed_table, getpid()));
    return 0;
}

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

const int SIGPL = SIGUSR1;
const int No_Page = 1;

enum { PAGE_COUNT = 1U << 20 };
static record table[PAGE_COUNT];
static unsigned packed_table[PAGE_COUNT];
static volatile sig_atomic_t packed_signal_received;

static void packed_signal_handler(int signo)
{
    (void)signo;
    packed_signal_received = 1;
}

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

    if (signal(SIGPL, packed_signal_handler) == SIG_ERR) {
        return 2;
    }
    pid_t controller = getpid();
    pid_t child = fork();
    if (child < 0) {
        return 2;
    }
    if (child == 0) {
        (void)signal(SIGPL, SIG_DFL);
        (void)signal(SIGUSR2, record_signal_handler);
        printf("0x%08X\n", VA_to_PA(VA, table));
        printf("0x%08X\n", VA_to_PA_packed(VA, packed_table, controller));
        return 0;
    }

    int status;
    pid_t waited;
    do {
        waited = waitpid(child, &status, 0);
    } while (waited < 0 && errno == EINTR);
    if (waited != child || !WIFEXITED(status)) {
        return 1;
    }
    int packed_missing = table[vp].p != 0 && (packed_entry & 0x80000000U) == 0;
    int expected_exit = table[vp].p == 0 ? 1 : (packed_missing ? No_Page : 0);
    return WEXITSTATUS(status) == expected_exit && packed_signal_received == packed_missing ? 0 : 1;
}

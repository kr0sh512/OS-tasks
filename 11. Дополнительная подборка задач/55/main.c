#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#ifndef SIGPL
const int SIGPL = SIGUSR1;
#endif
#ifndef No_Page
const int No_Page = 42;
#endif

static volatile sig_atomic_t signal_received = 0;

static void note_signal(int signal_number)
{
    (void)signal_number;
    signal_received = 1;
}

int main(void)
{
    const size_t table_size = (size_t)1 << 23;
    unsigned Virt_A;
    unsigned *Page_Tab;
    unsigned page;
    unsigned entry;
    pid_t child;
    int status;

    if (scanf("%x", &Virt_A) != 1) {
        return 1;
    }

    Page_Tab = calloc(table_size, sizeof(*Page_Tab));
    if (Page_Tab == NULL) {
        return 1;
    }

    while (scanf("%x %x", &page, &entry) == 2) {
        if (page >= table_size) {
            free(Page_Tab);
            return 1;
        }
        Page_Tab[page] = entry;
    }
    if (!feof(stdin)) {
        free(Page_Tab);
        return 1;
    }

    if (signal(SIGUSR1, note_signal) == SIG_ERR) {
        free(Page_Tab);
        return 1;
    }

    child = fork();
    if (child < 0) {
        free(Page_Tab);
        return 1;
    }
    if (child == 0) {
        unsigned result = To_PA(Page_Tab, Virt_A, (int)getppid());
        printf("0x%08X\n", result);
        free(Page_Tab);
        return 0;
    }

    while (waitpid(child, &status, 0) < 0) {
        if (errno != EINTR) {
            free(Page_Tab);
            return 1;
        }
    }
    free(Page_Tab);

    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
        return 0;
    }
    if (signal_received && WIFEXITED(status) && WEXITSTATUS(status) == No_Page) {
        puts("signal SIGUSR1");
        printf("exit %d\n", No_Page);
        return 0;
    }
    return 1;
}

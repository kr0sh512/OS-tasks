#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

enum { HARNESS_FRAME_COUNT = 128 };
static record table[HARNESS_FRAME_COUNT];

int main(void)
{
    unsigned VA;
    unsigned count;

    if (scanf("%x %u", &VA, &count) != 2 || VA > 0xffffU || count > HARNESS_FRAME_COUNT) {
        return 1;
    }

    for (unsigned i = 0; i < HARNESS_FRAME_COUNT; ++i) {
        table[i].PID = -1;
        table[i].VP = 0;
    }

    pid_t current = getpid();
    for (unsigned i = 0; i < count; ++i) {
        unsigned frame;
        unsigned owner;
        unsigned vp;
        if (scanf("%x %u %x", &frame, &owner, &vp) != 3 ||
            frame >= HARNESS_FRAME_COUNT || vp > 0x7fU) {
            return 1;
        }
        table[frame].PID = owner == 0 ? current : current + 1;
        table[frame].VP = (unsigned short)vp;
    }

    printf("0x%04X\n", To_PA_Inverted16(table, (unsigned short)VA));
    return 0;
}

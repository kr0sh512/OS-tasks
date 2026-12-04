#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

/* record должен быть определён решением: поля PID и VP. */
unsigned int To_PA_Inverted32(unsigned int Virt_A, const record *table);

enum { HARNESS_FRAME_COUNT = 1U << 20 };
static record table[HARNESS_FRAME_COUNT];

static int consume_literal(const char *text)
{
    int ch;
    do {
        ch = getchar();
    } while (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n');
    if (ch != *text) {
        return 0;
    }
    for (++text; *text != '\0'; ++text) {
        if (getchar() != *text) {
            return 0;
        }
    }
    return 1;
}

static int peek_nonspace(void)
{
    int ch;
    do {
        ch = getchar();
    } while (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n');
    return ch;
}

int main(void)
{
    unsigned int va;
    unsigned int ignored_pid;

    if (!consume_literal("{") || !consume_literal("\"va\"") ||
        !consume_literal(":") || !consume_literal("\"") ||
        scanf("%x", &va) != 1 || !consume_literal("\"") ||
        !consume_literal(",") || !consume_literal("\"pid\"") ||
        !consume_literal(":") || scanf("%u", &ignored_pid) != 1 ||
        !consume_literal(",") || !consume_literal("\"swap\"") ||
        !consume_literal(":") || !consume_literal("[")) {
        return 1;
    }
    (void)ignored_pid;

    pid_t pid = getpid();
    for (unsigned i = 0; i < HARNESS_FRAME_COUNT; ++i) {
        table[i].PID = pid;
        table[i].VP = i;
    }

    int first_swap = peek_nonspace();
    int swap_empty = first_swap == ']';
    if (!swap_empty) {
        ungetc(first_swap, stdin);
        unsigned first;
        unsigned second;
        if (scanf("%u", &first) != 1 || !consume_literal(",") ||
            scanf("%u", &second) != 1 || first >= HARNESS_FRAME_COUNT ||
            second >= HARNESS_FRAME_COUNT) {
            return 1;
        }
        record temporary = table[first];
        table[first] = table[second];
        table[second] = temporary;
    }
    if ((!swap_empty && !consume_literal("]")) || !consume_literal("}")) {
        return 1;
    }

    printf("0x%08X\n", To_PA_Inverted32(va, table));
    return 0;
}

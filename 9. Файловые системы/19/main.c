#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef N
#define N 8
#endif
#ifndef EINVALID
#define EINVALID (-1)
#endif

enum { MABF_COUNT = 13, MAX_BLOCKS = 256 };

typedef struct block_info {
    unsigned number;
    unsigned *values;
    int error;
} block_info;

static block_info blocks[MAX_BLOCKS];
static unsigned block_count;
static unsigned q_value;

unsigned *give_block(unsigned num)
{
    if (num == 0) {
        return NULL;
    }
    for (unsigned i = 0; i < block_count; ++i) {
        if (blocks[i].number == num) {
            return blocks[i].error ? NULL : blocks[i].values;
        }
    }
    return NULL;
}

int main(void)
{
    unsigned mabf[MABF_COUNT];
    unsigned blocks_count;

    if (scanf("q %u", &q_value) != 1 ||
        q_value != N / sizeof(unsigned) || q_value < 1 ||
        scanf(" mabf") != 0) {
        return 1;
    }
    for (unsigned i = 0; i < MABF_COUNT; ++i) {
        if (scanf("%u", &mabf[i]) != 1) {
            return 1;
        }
    }
    if (scanf(" blocks %u", &blocks_count) != 1 || blocks_count > MAX_BLOCKS) {
        return 1;
    }

    for (unsigned i = 0; i < blocks_count; ++i) {
        unsigned number;
        if (scanf("%u:", &number) != 1) {
            return 1;
        }
        blocks[i].number = number;
        blocks[i].error = 0;
        blocks[i].values = calloc(q_value, sizeof(*blocks[i].values));
        if (blocks[i].values == NULL) {
            return 1;
        }

        int ch = getchar();
        if (ch != ' ') {
            return 1;
        }
        ch = getchar();
        if (ch == 'E') {
            char rest[8];
            if (scanf("%7s", rest) != 1 || strcmp(rest, "RROR") != 0) {
                return 1;
            }
            blocks[i].error = 1;
        } else {
            ungetc(ch, stdin);
            for (unsigned j = 0; j < q_value; ++j) {
                if (scanf("%u", &blocks[i].values[j]) != 1) {
                    return 1;
                }
            }
        }
    }
    block_count = blocks_count;

    long long result = file_block_size(mabf);
    if (result == (long long)EINVALID) {
        puts("EINVALID");
    } else {
        printf("%lld\n", result);
    }

    for (unsigned i = 0; i < block_count; ++i) {
        free(blocks[i].values);
    }
    return 0;
}

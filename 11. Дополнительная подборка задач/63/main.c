#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

void print_count(const unsigned *freebits, int nblk);

int main(void)
{
    int nblk;
    if (scanf("%d", &nblk) != 1 || nblk < 0) {
        return 1;
    }

    size_t words = ((size_t)nblk + sizeof(unsigned) * CHAR_BIT - 1) /
                   (sizeof(unsigned) * CHAR_BIT);
    unsigned *freebits = calloc(words == 0 ? 1 : words, sizeof(*freebits));
    if (freebits == NULL) {
        return 1;
    }

    const unsigned elem_bit = sizeof(*freebits) * CHAR_BIT;
    for (int i = 0; i < nblk; ++i) {
        char bit;
        if (scanf(" %c", &bit) != 1 || (bit != '0' && bit != '1')) {
            free(freebits);
            return 1;
        }
        if (bit == '1') {
            freebits[(unsigned)i / elem_bit] |= 1U << ((unsigned)i % elem_bit);
        }
    }

    print_count(freebits, nblk);
    free(freebits);
    return 0;
}

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const unsigned ELEM_BIT = sizeof(unsigned) * CHAR_BIT;
    int nblk;
    unsigned *freebits;

    if (scanf("%d", &nblk) != 1 || nblk <= 0) {
        return 1;
    }

    freebits = calloc(((size_t)nblk + ELEM_BIT - 1) / ELEM_BIT,
                      sizeof(*freebits));
    if (freebits == NULL) {
        return 1;
    }

    for (int i = 0; i < nblk; ++i) {
        char bit;
        if (scanf(" %c", &bit) != 1 || (bit != '0' && bit != '1')) {
            free(freebits);
            return 1;
        }
        if (bit == '1') {
            freebits[(unsigned)i / ELEM_BIT] |= 1U << ((unsigned)i % ELEM_BIT);
        }
    }

    print_count(freebits, nblk);
    free(freebits);
    return 0;
}

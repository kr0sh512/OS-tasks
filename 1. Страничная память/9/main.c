#include <stdio.h>
#include <stdlib.h>

enum {
    HARNESS_LEVEL1_COUNT = 2048,
    HARNESS_LEVEL2_COUNT = 512
};

static record *table[HARNESS_LEVEL1_COUNT];

int main(void)
{
    unsigned VA;
    unsigned first_count;

    if (scanf("%x %u", &VA, &first_count) != 2 || first_count > HARNESS_LEVEL1_COUNT) {
        return 1;
    }

    for (unsigned i = 0; i < first_count; ++i) {
        unsigned vp1;
        unsigned second_count;
        if (scanf("%x %u", &vp1, &second_count) != 2 ||
            vp1 >= HARNESS_LEVEL1_COUNT || second_count > HARNESS_LEVEL2_COUNT) {
            return 1;
        }

        table[vp1] = calloc(HARNESS_LEVEL2_COUNT, sizeof(*table[vp1]));
        if (table[vp1] == NULL) {
            return 1;
        }

        for (unsigned j = 0; j < second_count; ++j) {
            unsigned repeated_vp1;
            unsigned vp2;
            unsigned PP;
            unsigned valid;
            if (scanf("%x %x %x %u", &repeated_vp1, &vp2, &PP, &valid) != 4 ||
                repeated_vp1 != vp1 || vp2 >= HARNESS_LEVEL2_COUNT || valid > 1U) {
                return 1;
            }
            table[vp1][vp2].PP = PP;
            table[vp1][vp2].valid = valid;
        }
    }

    printf("0x%08X\n", To_PA_TwoLevel(VA, table));
    return 0;
}

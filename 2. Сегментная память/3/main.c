#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    record table[16];
    uint32_t VA;

    for (int i = 0; i < 16; ++i) {
        if (scanf("%" SCNx32 " %" SCNx32,
                  &table[i].base, &table[i].size) != 2) {
            return 1;
        }
    }
    if (scanf("%" SCNx32, &VA) != 1) {
        return 1;
    }

    printf("%08" PRIX32 "\n", VAtoPA(table, VA));
    return 0;
}

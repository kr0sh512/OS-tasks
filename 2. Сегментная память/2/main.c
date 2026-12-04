#include <stdio.h>

int main(void)
{
    segment SegTable[8];
    unsigned int VirtAdr;

    for (int i = 0; i < 8; ++i) {
        if (scanf("%x %x", &SegTable[i].size, &SegTable[i].SegAdr) != 2) {
            return 1;
        }
    }
    if (scanf("%x", &VirtAdr) != 1) {
        return 1;
    }

    printf("%08X\n", VirtIntoPhys(SegTable, VirtAdr));
    return 0;
}

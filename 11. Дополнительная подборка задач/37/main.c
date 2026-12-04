#include <stdio.h>
#include <stdlib.h>

unsigned VA_to_PA(unsigned Virt_A, unsigned *Page_Tab);

int main(void)
{
    enum { PAGE_COUNT = 1 << 22 };
    unsigned Virt_A;
    unsigned vpn;
    unsigned entry;
    unsigned *Page_Tab = calloc((size_t)PAGE_COUNT, sizeof(*Page_Tab));

    if (Page_Tab == NULL || scanf("%x", &Virt_A) != 1) {
        free(Page_Tab);
        return 1;
    }

    while (scanf("%x %x", &vpn, &entry) == 2) {
        if (vpn >= PAGE_COUNT) {
            free(Page_Tab);
            return 1;
        }
        Page_Tab[vpn] = entry;
    }

    printf("0x%08X\n", VA_to_PA(Virt_A, Page_Tab));
    free(Page_Tab);
    return 0;
}

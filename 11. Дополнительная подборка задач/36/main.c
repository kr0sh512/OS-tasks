#include <stdio.h>
#include <stdlib.h>

int calculateSize(unsigned num, unsigned *fat);

int main(void)
{
    unsigned num;
    unsigned value;
    unsigned *fat = NULL;
    size_t size = 0;
    size_t capacity = 0;

    if (scanf("%u", &num) != 1) {
        return 1;
    }

    while (scanf("%u", &value) == 1) {
        if (size == capacity) {
            size_t new_capacity = capacity == 0 ? 16 : capacity * 2;
            unsigned *new_fat = realloc(fat, new_capacity * sizeof(*fat));
            if (new_fat == NULL) {
                free(fat);
                return 1;
            }
            fat = new_fat;
            capacity = new_capacity;
        }
        fat[size++] = value;
    }

    printf("%d\n", calculateSize(num, fat));
    free(fat);
    return 0;
}

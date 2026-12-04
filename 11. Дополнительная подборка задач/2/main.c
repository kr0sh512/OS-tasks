#include <stdio.h>

void view_IP(const unsigned char *bytes);

int main(void)
{
    unsigned int input[4];
    unsigned char bytes[4];

    if (scanf("%u %u %u %u", &input[0], &input[1], &input[2], &input[3]) != 4) {
        return 1;
    }
    for (int i = 0; i < 4; ++i) {
        if (input[i] > 255) {
            return 1;
        }
        bytes[i] = (unsigned char)input[i];
    }

    view_IP(bytes);
    return 0;
}

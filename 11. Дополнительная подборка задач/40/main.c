#include <stdio.h>
#include <string.h>

void Init_Raid0(void);
void Read_Raid0(int num, char *buf);

int main(void)
{
    char disks[4][4096];
    int num;
    char buf[4];

    if (scanf(" {\"disks\": [\"%4095[^\"]\", \"%4095[^\"]\", "
              "\"%4095[^\"]\", \"%4095[^\"]\"], \"num\": %d}",
              disks[0], disks[1], disks[2], disks[3], &num) != 5) {
        return 1;
    }

    for (int i = 0; i < 4; ++i) {
        char name[] = "Disk0";
        name[4] = (char)('0' + i);
        FILE *disk = fopen(name, "wb");
        if (disk == NULL) {
            return 1;
        }
        if (fwrite(disks[i], 1, strlen(disks[i]), disk) != strlen(disks[i]) ||
            fclose(disk) != 0) {
            return 1;
        }
    }

    Init_Raid0();
    Read_Raid0(num, buf);
    if (fwrite(buf, 1, sizeof(buf), stdout) != sizeof(buf)) {
        return 1;
    }
    putchar('\n');

    for (int i = 0; i < 4; ++i) {
        char name[] = "Disk0";
        name[4] = (char)('0' + i);
        remove(name);
    }
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef N
#define N 20
#endif
#ifndef K
#define K 4
#endif
#ifndef ENOSPACE
#define ENOSPACE 1
#endif
#ifndef ENOUPD
#define ENOUPD 2
#endif
#ifndef ENOFILE
#define ENOFILE 3
#endif

static struct table files[K];

static void print_result(int result)
{
    if (result == ENOSPACE) {
        puts("ENOSPACE");
    } else if (result == ENOUPD) {
        puts("ENOUPD");
    } else if (result == ENOFILE) {
        puts("ENOFILE");
    } else {
        printf("%d\n", result);
    }
}

int main(void)
{
    unsigned n;
    unsigned k;
    char fill_name[16];
    char fill;
    char requests_name[16];
    unsigned requests;

    if (scanf("N %u K %u %15s %c %15s %u",
              &n, &k, fill_name, &fill, requests_name, &requests) != 6 ||
        n != (unsigned)N || k != (unsigned)K ||
        strcmp(fill_name, "fill") != 0 || strcmp(requests_name, "requests") != 0) {
        return 1;
    }

    FILE *memory = tmpfile();
    if (memory == NULL) {
        return 1;
    }
    for (unsigned i = 0; i < n; ++i) {
        if (fputc((unsigned char)fill, memory) == EOF) {
            return 1;
        }
    }

    int *results = calloc(requests, sizeof(*results));
    if (results == NULL) {
        return 1;
    }

    char line[128];
    if (fgets(line, sizeof(line), stdin) == NULL && requests != 0) {
        return 1;
    }
    for (unsigned i = 0; i < requests; ++i) {
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 1;
        }
        line[strcspn(line, "\n")] = '\0';
        results[i] = memory_control(memory, files, line);
    }

    puts("returns");
    for (unsigned i = 0; i < requests; ++i) {
        print_result(results[i]);
    }

    puts("files");
    for (unsigned i = 0; i < k; ++i) {
        if (files[i].name[0] == '\0') {
            printf("%u FREE\n", i);
            continue;
        }
        printf("%u %s %u %u ", i, files[i].name,
               files[i].start_pos, files[i].length);
        if (fseek(memory, (long)files[i].start_pos, SEEK_SET) != 0) {
            return 1;
        }
        for (unsigned j = 0; j < files[i].length; ++j) {
            int ch = fgetc(memory);
            if (ch == EOF || putchar(ch) == EOF) {
                return 1;
            }
        }
        putchar('\n');
    }

    puts("memory");
    if (fseek(memory, 0L, SEEK_SET) != 0) {
        return 1;
    }
    for (unsigned i = 0; i < n; ++i) {
        int ch = fgetc(memory);
        if (ch == EOF || putchar(ch) == EOF) {
            return 1;
        }
    }
    putchar('\n');

    free(results);
    fclose(memory);
    return 0;
}

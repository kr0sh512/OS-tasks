#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

/* Проверяемый интерфейс функции из условия. */
int blockInFile(unsigned int blockNum, unsigned int *pBlocks,
                unsigned long size, int fdFS);

enum { BLOCK_SIZE = 1024, INODE_COUNT = 13 };

static int consume_literal(const char *text)
{
    int ch;
    do {
        ch = getchar();
    } while (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n');
    if (ch != *text) {
        return 0;
    }
    for (++text; *text != '\0'; ++text) {
        if (getchar() != *text) {
            return 0;
        }
    }
    return 1;
}

static int peek_nonspace(void)
{
    int ch;
    do {
        ch = getchar();
    } while (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n');
    return ch;
}

static int parse_unsigned(unsigned long *value)
{
    int ch = peek_nonspace();
    if (ch < '0' || ch > '9') {
        return 0;
    }
    ungetc(ch, stdin);
    return scanf("%lu", value) == 1;
}

int main(void)
{
    unsigned int inode[INODE_COUNT];
    unsigned long size;
    unsigned long target;

    if (!consume_literal("{") || !consume_literal("\"inode\"") ||
        !consume_literal(":") || !consume_literal("[")) {
        return 1;
    }
    for (int i = 0; i < INODE_COUNT; ++i) {
        unsigned long value;
        if (!parse_unsigned(&value)) {
            return 1;
        }
        inode[i] = (unsigned int)value;
        if (i + 1 < INODE_COUNT && !consume_literal(",")) {
            return 1;
        }
    }
    if (!consume_literal("]") || !consume_literal(",") ||
        !consume_literal("\"size\"") || !consume_literal(":") ||
        !parse_unsigned(&size) || !consume_literal(",") ||
        !consume_literal("\"target\"") || !consume_literal(":") ||
        !parse_unsigned(&target) || !consume_literal(",") ||
        !consume_literal("\"indirect\"") || !consume_literal(":") ||
        !consume_literal("{")) {
        return 1;
    }

    char path[] = "/tmp/os-task-15-XXXXXX";
    int fd = mkstemp(path);
    if (fd < 0) {
        return 1;
    }
    (void)unlink(path);

    int first_indirect = peek_nonspace();
    int indirect_empty = first_indirect == '}';
    if (!indirect_empty) {
        ungetc(first_indirect, stdin);
        for (;;) {
            unsigned long block;
            if (!consume_literal("\"") || !parse_unsigned(&block) ||
                !consume_literal("\"") || !consume_literal(":") ||
                !consume_literal("[")) {
                return 1;
            }
            unsigned int values[BLOCK_SIZE / sizeof(unsigned int)] = {0};
            size_t count = 0;
            int first_value = peek_nonspace();
            if (first_value != ']') {
                ungetc(first_value, stdin);
                for (;;) {
                    unsigned long value;
                    if (!parse_unsigned(&value) || count >= sizeof(values) / sizeof(values[0])) {
                        return 1;
                    }
                    values[count++] = (unsigned int)value;
                    int ch = peek_nonspace();
                    if (ch == ',') {
                        continue;
                    }
                    ungetc(ch, stdin);
                    break;
                }
            }
            if (!consume_literal("]") ||
                pwrite(fd, values, sizeof(values), (off_t)block * BLOCK_SIZE) != (ssize_t)sizeof(values)) {
                return 1;
            }
            int ch = peek_nonspace();
            if (ch == ',') {
                continue;
            }
            ungetc(ch, stdin);
            break;
        }
    }
    if ((!indirect_empty && !consume_literal("}")) || !consume_literal("}")) {
        return 1;
    }

    printf("%d\n", blockInFile((unsigned int)target, inode, size, fd));
    close(fd);
    return 0;
}

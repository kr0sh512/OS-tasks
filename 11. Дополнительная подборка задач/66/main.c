#include <stdio.h>
#include <stdlib.h>

/* Проверяемый интерфейс: функция решения и модель чтения косвенного блока. */
void print_min_block(int *inode);

enum { INODE_COUNT = 13, INDIRECT_VALUES = 2, MAX_BLOCKS = 256 };

typedef struct {
    unsigned number;
    int values[INDIRECT_VALUES];
} indirect_block;

static indirect_block blocks[MAX_BLOCKS];
static unsigned block_count;

int *give_block(unsigned num)
{
    for (unsigned i = 0; i < block_count; ++i) {
        if (blocks[i].number == num) {
            return blocks[i].values;
        }
    }
    return NULL;
}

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

static int parse_unsigned(unsigned *value)
{
    int ch = peek_nonspace();
    if (ch < '0' || ch > '9') {
        return 0;
    }
    ungetc(ch, stdin);
    return scanf("%u", value) == 1;
}

int main(void)
{
    int inode[INODE_COUNT];

    if (!consume_literal("{") || !consume_literal("\"inode\"") ||
        !consume_literal(":") || !consume_literal("[")) {
        return 1;
    }
    for (int i = 0; i < INODE_COUNT; ++i) {
        unsigned value;
        if (!parse_unsigned(&value)) {
            return 1;
        }
        inode[i] = (int)value;
        if (i + 1 < INODE_COUNT && !consume_literal(",")) {
            return 1;
        }
    }
    if (!consume_literal("]") || !consume_literal(",") ||
        !consume_literal("\"indirect\"") || !consume_literal(":") ||
        !consume_literal("{")) {
        return 1;
    }

    int first_indirect = peek_nonspace();
    int indirect_empty = first_indirect == '}';
    if (!indirect_empty) {
        ungetc(first_indirect, stdin);
        for (;;) {
            if (block_count == MAX_BLOCKS || !consume_literal("\"") ||
                !parse_unsigned(&blocks[block_count].number) ||
                !consume_literal("\"") || !consume_literal(":") ||
                !consume_literal("[")) {
                return 1;
            }
            for (int i = 0; i < INDIRECT_VALUES; ++i) {
                unsigned value = 0;
                if (!parse_unsigned(&value)) {
                    return 1;
                }
                blocks[block_count].values[i] = (int)value;
                if (i + 1 < INDIRECT_VALUES && !consume_literal(",")) {
                    return 1;
                }
            }
            if (!consume_literal("]")) {
                return 1;
            }
            ++block_count;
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

    print_min_block(inode);
    return 0;
}

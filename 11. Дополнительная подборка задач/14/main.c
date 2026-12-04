#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define HARNESS_BLOCK_SIZE 4096

void makeRaid(unsigned int N, char *buf, int Disks[5]);

typedef struct {
    char *data;
    size_t length;
    size_t position;
} HarnessParser;

static void harness_skip_space(HarnessParser *parser)
{
    while (parser->position < parser->length) {
        char c = parser->data[parser->position];
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
            break;
        }
        ++parser->position;
    }
}

static int harness_take(HarnessParser *parser, char expected)
{
    harness_skip_space(parser);
    if (parser->position >= parser->length ||
        parser->data[parser->position] != expected) {
        return 0;
    }
    ++parser->position;
    return 1;
}

static int harness_string(HarnessParser *parser, char *output, size_t capacity)
{
    size_t used = 0;

    harness_skip_space(parser);
    if (parser->position >= parser->length ||
        parser->data[parser->position++] != '"') {
        return 0;
    }
    while (parser->position < parser->length) {
        char c = parser->data[parser->position++];
        if (c == '"') {
            if (used >= capacity) {
                return 0;
            }
            output[used] = '\0';
            return 1;
        }
        if (c == '\\') {
            if (parser->position >= parser->length) {
                return 0;
            }
            c = parser->data[parser->position++];
            switch (c) {
            case '"': case '\\': case '/': break;
            case 'b': c = '\b'; break;
            case 'f': c = '\f'; break;
            case 'n': c = '\n'; break;
            case 'r': c = '\r'; break;
            case 't': c = '\t'; break;
            default: return 0;
            }
        }
        if (used + 1 >= capacity) {
            return 0;
        }
        output[used++] = c;
    }
    return 0;
}

static int harness_number(HarnessParser *parser, unsigned long *value)
{
    char *end;

    harness_skip_space(parser);
    if (parser->position >= parser->length) {
        return 0;
    }
    *value = strtoul(parser->data + parser->position, &end, 10);
    if (end == parser->data + parser->position) {
        return 0;
    }
    parser->position = (size_t)(end - parser->data);
    return 1;
}

static int harness_write_all(int fd, const void *buffer, size_t size)
{
    const char *position = buffer;

    while (size != 0) {
        ssize_t written = write(fd, position, size);
        if (written <= 0) {
            return 0;
        }
        position += written;
        size -= (size_t)written;
    }
    return 1;
}

static int harness_read_all(int fd, void *buffer, size_t size)
{
    char *position = buffer;

    while (size != 0) {
        ssize_t received = read(fd, position, size);
        if (received <= 0) {
            return 0;
        }
        position += received;
        size -= (size_t)received;
    }
    return 1;
}

static int harness_write_block(int fd, unsigned int value)
{
    unsigned char block[HARNESS_BLOCK_SIZE];

    if (value > 255) {
        return 0;
    }
    memset(block, (int)value, sizeof(block));
    return harness_write_all(fd, block, sizeof(block));
}

static int harness_parse_disks(HarnessParser *parser, int disks[5], size_t counts[5])
{
    if (!harness_take(parser, '[')) {
        return 0;
    }
    for (int disk = 0; disk < 5; ++disk) {
        unsigned long value;

        counts[disk] = 0;
        if (disk != 0 && !harness_take(parser, ',')) {
            return 0;
        }
        if (!harness_take(parser, '[')) {
            return 0;
        }
        harness_skip_space(parser);
        if (parser->position < parser->length &&
            parser->data[parser->position] == ']') {
            ++parser->position;
        } else {
            for (;;) {
                if (!harness_number(parser, &value) || value > 255 ||
                    !harness_write_block(disks[disk], (unsigned int)value)) {
                    return 0;
                }
                ++counts[disk];
                harness_skip_space(parser);
                if (parser->position < parser->length &&
                    parser->data[parser->position] == ']') {
                    ++parser->position;
                    break;
                }
                if (!harness_take(parser, ',')) {
                    return 0;
                }
            }
        }
    }
    return harness_take(parser, ']');
}

int main(void)
{
    HarnessParser parser = {0};
    size_t capacity = 4096;
    int disks[5];
    size_t counts[5] = {0};
    unsigned long stripe = 0;
    unsigned long value = 0;
    int have_disks = 0;
    int have_stripe = 0;
    int have_value = 0;
    int status = 1;

    parser.data = malloc(capacity);
    if (parser.data == NULL) {
        return 1;
    }
    for (;;) {
        size_t received;
        if (capacity - parser.length < 2) {
            char *larger;
            capacity *= 2;
            larger = realloc(parser.data, capacity);
            if (larger == NULL) {
                goto cleanup_input;
            }
            parser.data = larger;
        }
        received = fread(parser.data + parser.length, 1,
                         capacity - parser.length - 1, stdin);
        parser.length += received;
        if (received == 0) {
            break;
        }
    }
    if (ferror(stdin)) {
        goto cleanup_input;
    }
    parser.data[parser.length] = '\0';

    for (int i = 0; i < 5; ++i) {
        disks[i] = fileno(tmpfile());
        if (disks[i] < 0) {
            goto cleanup_disks;
        }
    }

    if (!harness_take(&parser, '{')) {
        goto cleanup_disks;
    }
    harness_skip_space(&parser);
    if (parser.position < parser.length && parser.data[parser.position] == '}') {
        ++parser.position;
    } else {
        for (;;) {
            char key[32];
            unsigned long number;

            if (!harness_string(&parser, key, sizeof(key)) ||
                !harness_take(&parser, ':')) {
                goto cleanup_disks;
            }
            if (strcmp(key, "disks") == 0) {
                if (have_disks || !harness_parse_disks(&parser, disks, counts)) {
                    goto cleanup_disks;
                }
                have_disks = 1;
            } else if (strcmp(key, "N") == 0) {
                if (have_stripe || !harness_number(&parser, &number)) {
                    goto cleanup_disks;
                }
                stripe = number;
                have_stripe = 1;
            } else if (strcmp(key, "value") == 0) {
                if (have_value || !harness_number(&parser, &number)) {
                    goto cleanup_disks;
                }
                value = number;
                have_value = 1;
            } else {
                goto cleanup_disks;
            }
            harness_skip_space(&parser);
            if (parser.position < parser.length && parser.data[parser.position] == '}') {
                ++parser.position;
                break;
            }
            if (!harness_take(&parser, ',')) {
                goto cleanup_disks;
            }
        }
    }
    harness_skip_space(&parser);
    if (!have_disks || !have_stripe || !have_value || value > 255 ||
        stripe > 0xffffffffUL || parser.position != parser.length) {
        goto cleanup_disks;
    }

    {
        char buffer[HARNESS_BLOCK_SIZE];
        memset(buffer, (int)value, sizeof(buffer));
        for (int i = 0; i < 5; ++i) {
            if (lseek(disks[i], 0, SEEK_SET) < 0) {
                goto cleanup_disks;
            }
        }
        makeRaid((unsigned int)stripe, buffer, disks);
    }

    putchar('[');
    for (int disk = 0; disk < 5; ++disk) {
        if (disk != 0) {
            printf(", ");
        }
        putchar('[');
        if (lseek(disks[disk], 0, SEEK_SET) < 0) {
            goto cleanup_disks;
        }
        for (size_t block_index = 0; block_index < counts[disk]; ++block_index) {
            unsigned char block[HARNESS_BLOCK_SIZE];
            if (block_index != 0) {
                printf(", ");
            }
            if (!harness_read_all(disks[disk], block, sizeof(block))) {
                goto cleanup_disks;
            }
            printf("%u", (unsigned int)block[0]);
        }
        putchar(']');
    }
    puts("]");
    status = 0;

cleanup_disks:
    for (int i = 0; i < 5; ++i) {
        if (disks[i] >= 0) {
            close(disks[i]);
        }
    }
cleanup_input:
    free(parser.data);
    return status;
}

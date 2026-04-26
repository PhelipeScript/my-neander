#include "shared/common.h"
#include "parser/parser.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input.expr> <output.asm>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "rb");
    if (!f) {
        perror("Failed to open input file");
        return 1;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *source = (char *)malloc((size_t)size + 1);
    if (!source) {
        fclose(f);
        perror("Failed to allocate input buffer");
        return 1;
    }
    size_t read_sz = fread(source, 1, (size_t)size, f);
    source[read_sz] = '\0';
    fclose(f);

    parse(source, argv[2]);

    free(source);
    printf("Compilation to assembly completed successfully.\n");
    return 0;
}

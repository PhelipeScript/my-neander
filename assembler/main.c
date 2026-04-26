#include "shared/common.h"
#include "assembler/assembler.h"

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("Usage: %s <input.asm> <output.mem>\n", argv[0]);
    return 1;
  }

  if (assemble(argv[1], argv[2])) {
    printf("Assembly completed successfully.\n");
    return 0;
  } else {
    printf("Assembly failed.\n");
    return 1;
  }
}

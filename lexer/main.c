#include "shared/common.h"
#include "lexer/lexer.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <expression>\n", argv[0]);
    return 1;
  }

  lexer_init(argv[1]);

  while (1) {
    struct Token tok = lexer_next_token();
    printf("type=%d text='%s' value=%d\n", tok.type, tok.text, tok.value);
    if (tok.type == TOKEN_EOF || tok.type == TOKEN_ERROR) {
      break;
    }
  }

  return 0;
}

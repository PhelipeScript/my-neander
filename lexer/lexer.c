#include "shared/common.h"
#include "lexer/lexer.h"

static const char *src;
static int pos;

void lexer_init(const char *input_file) {
  src = input_file;
  pos = 0;
}

struct Token lexer_next_token() {
  struct Token t;
  t.text[0] = '\0';
  t.value = 0;

  while (isspace(src[pos])) pos++;

  if (src[pos] == '\0') {
    t.type = TOKEN_EOF;
    return t;
  }

  if (isalpha(src[pos])) {
    int start = pos;
    while (isalnum(src[pos])) pos++;
    int len = pos - start;
    if (len >= 64) len = 63;
    strncpy(t.text, &src[start], len);
    t.text[len] = '\0';

    if (strcmp(t.text, "OR") == 0) t.type = TOKEN_OR;
    else if (strcmp(t.text, "AND") == 0) t.type = TOKEN_AND;
    else if (strcmp(t.text, "NOT") == 0) t.type = TOKEN_NOT;
    else t.type = TOKEN_IDENT;

    return t;
  }

  if (isdigit(src[pos])) {
    int start = pos;
    while (isdigit(src[pos])) pos++;
    int len = pos - start;
    if (len >= 64) len = 63;
    strncpy(t.text, &src[start], len);
    t.text[len] = '\0';

    t.value = atoi(t.text);
    t.type = TOKEN_NUMBER;

    return t;
  }

  char c = src[pos++];
  switch (c) {
    case '=': t.type = TOKEN_ASSIGN; strcpy(t.text, "="); break;
    case '+': t.type = TOKEN_PLUS; strcpy(t.text, "+"); break;
    case '-': t.type = TOKEN_MINUS; strcpy(t.text, "-"); break;
    case '*': t.type = TOKEN_STAR; strcpy(t.text, "*"); break;
    case '|': t.type = TOKEN_OR; strcpy(t.text, "|"); break;
    case '&': t.type = TOKEN_AND; strcpy(t.text, "&"); break;
    case '~': t.type = TOKEN_NOT; strcpy(t.text, "~"); break;
    case '(': t.type = TOKEN_LPAREN; strcpy(t.text, "("); break;
    case ')': t.type = TOKEN_RPAREN; strcpy(t.text, ")"); break;
    default:  t.type = TOKEN_ERROR; t.text[0] = c; t.text[1] = '\0'; break;
  }

  return t;
}

#ifndef __LEXER_H__
#define __LEXER_H__

#include "types/token.h"

void lexer_init(const char *input_file);
struct Token lexer_next_token();

#endif

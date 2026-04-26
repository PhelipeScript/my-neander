#ifndef __TOKEN_H__
#define __TOKEN_H__

enum TokenType {
  TOKEN_EOF,
  TOKEN_IDENT,
  TOKEN_NUMBER,
  TOKEN_ASSIGN,
  TOKEN_PLUS,
  TOKEN_MINUS,
  TOKEN_STAR,
  TOKEN_OR,
  TOKEN_AND,
  TOKEN_NOT,
  TOKEN_LPAREN,
  TOKEN_RPAREN,
  TOKEN_ERROR
};

struct Token {
  enum TokenType type;
  char text[64];
  int value;
};

#endif

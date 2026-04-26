#include "shared/common.h"
#include "types/expr_result.h"
#include "types/token.h"
#include "types/variable.h"
#include "lexer/lexer.h"
#include "parser/parser.h"

static struct Token curr_tok;
static FILE *out;
static int current_temp = 0;
static int max_temp = 0;
static int has_const_1 = 0;
static int label_counter = 0;

struct Variable vars[256];
int var_count = 0;

void advance() { curr_tok = lexer_next_token(); }

void match(enum TokenType type) {
  if (curr_tok.type == type) advance();
  else {
    printf("Syntax Error: Expected token type %d, got %d (%s)\n", type, curr_tok.type, curr_tok.text);
    exit(1);
  }
}

int alloc_temp() {
  int t = current_temp++;
  if (current_temp > max_temp) max_temp = current_temp;
  return t;
}

void free_temp() { if (current_temp > 0) current_temp--; }

void add_var(const char *name) {
  for (int i = 0; i < var_count; i++) if (strcmp(vars[i].name, name) == 0) return;

  strcpy(vars[var_count].name, name);
  vars[var_count].is_const = 0;
  var_count++;
}

void add_const(int value) {
  char name[64];
  sprintf(name, "CONST_%d", value);
  for (int i = 0; i < var_count; i++) if (strcmp(vars[i].name, name) == 0) return;

  strcpy(vars[var_count].name, name);
  vars[var_count].value = value;
  vars[var_count].is_const = 1;
  var_count++;
}

void ensure_ac(struct ExprResult r) {
  if (r.is_mem) fprintf(out, "    LDA %s\n", r.name);
}

struct ExprResult parse_expr();

struct ExprResult parse_factor() {
  struct ExprResult res;
  res.is_mem = 0;
  res.name[0] = '\0';

  if (curr_tok.type == TOKEN_NOT) {
    advance();
    struct ExprResult r = parse_factor();
    ensure_ac(r);
    fprintf(out, "    NOT\n");
    return res;
  } else if (curr_tok.type == TOKEN_LPAREN) {
    advance();
    res = parse_expr();
    match(TOKEN_RPAREN);
    return res;
  } else if (curr_tok.type == TOKEN_IDENT) {
    add_var(curr_tok.text);
    strcpy(res.name, curr_tok.text);
    res.is_mem = 1;
    advance();
    return res;
  } else if (curr_tok.type == TOKEN_NUMBER) {
    add_const(curr_tok.value);
    sprintf(res.name, "CONST_%d", curr_tok.value);
    res.is_mem = 1;
    advance();
    return res;
  } else {
    printf("Syntax Error: Unexpected token %s\n", curr_tok.text);
    exit(1);
  }
}

struct ExprResult parse_expr_mul() {
  struct ExprResult left = parse_factor();
  while (curr_tok.type == TOKEN_STAR) {
    advance();

    char left_name[64];
    int saved_left = -1;
    if (left.is_mem) strcpy(left_name, left.name);
    else {
      saved_left = alloc_temp();
      fprintf(out, "    STA TEMP_%d\n", saved_left);
      sprintf(left_name, "TEMP_%d", saved_left);
    }

    struct ExprResult right = parse_factor();
    int t_right = alloc_temp();
    ensure_ac(right);
    fprintf(out, "    STA TEMP_%d\n", t_right);

    int l_id = label_counter++;
    int t_result = alloc_temp();

    add_const(0);
    add_const(255);

    fprintf(out, "    LDA CONST_0\n");
    fprintf(out, "    STA TEMP_%d\n", t_result);
    
    fprintf(out, "MUL_LOOP_%d:\n", l_id);
    fprintf(out, "    LDA TEMP_%d\n", t_right);
    fprintf(out, "    JZ MUL_END_%d\n", l_id);
    
    fprintf(out, "    LDA TEMP_%d\n", t_result);
    fprintf(out, "    ADD %s\n", left_name);
    fprintf(out, "    STA TEMP_%d\n", t_result);
    
    fprintf(out, "    LDA TEMP_%d\n", t_right);
    fprintf(out, "    ADD CONST_255\n");
    fprintf(out, "    STA TEMP_%d\n", t_right);
    
    fprintf(out, "    JMP MUL_LOOP_%d\n", l_id);
    fprintf(out, "MUL_END_%d:\n", l_id);
    fprintf(out, "    LDA TEMP_%d\n", t_result);

    free_temp(); // t_result
    free_temp(); // t_right
    if (saved_left != -1) free_temp();

    left.is_mem = 0;
    left.name[0] = '\0';
  }
  return left;
}

struct ExprResult parse_expr_add() {
  struct ExprResult left = parse_expr_mul();
  while (curr_tok.type == TOKEN_PLUS || curr_tok.type == TOKEN_MINUS) {
    enum TokenType op = curr_tok.type;
    advance();

    int saved_left_temp = -1;
    if (!left.is_mem) {
      saved_left_temp = alloc_temp();
      fprintf(out, "    STA TEMP_%d\n", saved_left_temp);
      sprintf(left.name, "TEMP_%d", saved_left_temp);
      left.is_mem = 1;
    }

    struct ExprResult right = parse_expr_mul();

    if (op == TOKEN_PLUS)
      if (!right.is_mem)
        fprintf(out, "    ADD %s\n", left.name);
      else {
        fprintf(out, "    LDA %s\n", left.name);
        fprintf(out, "    ADD %s\n", right.name);
      }
    else if (op == TOKEN_MINUS) {
      ensure_ac(right);
      fprintf(out, "    NOT\n");
      add_const(1);
      has_const_1 = 1;
      fprintf(out, "    ADD CONST_1\n");
      fprintf(out, "    ADD %s\n", left.name);
    }

    if (saved_left_temp != -1) free_temp();
    left.is_mem = 0;
    left.name[0] = '\0';
  }
  return left;
}

struct ExprResult parse_expr_and() {
  struct ExprResult left = parse_expr_add();
  while (curr_tok.type == TOKEN_AND) {
    advance();
    int saved_left_temp = -1;
    if (!left.is_mem) {
      saved_left_temp = alloc_temp();
      fprintf(out, "    STA TEMP_%d\n", saved_left_temp);
      sprintf(left.name, "TEMP_%d", saved_left_temp);
      left.is_mem = 1;
    }

    struct ExprResult right = parse_expr_add();
    if (!right.is_mem) fprintf(out, "    AND %s\n", left.name);
    else {
      fprintf(out, "    LDA %s\n", left.name);
      fprintf(out, "    AND %s\n", right.name);
    }

    if (saved_left_temp != -1) free_temp();
    left.is_mem = 0;
    left.name[0] = '\0';
  }
  return left;
}

struct ExprResult parse_expr_or() {
  struct ExprResult left = parse_expr_and();
  while (curr_tok.type == TOKEN_OR) {
    advance();
    int saved_left_temp = -1;
    if (!left.is_mem) {
      saved_left_temp = alloc_temp();
      fprintf(out, "    STA TEMP_%d\n", saved_left_temp);
      sprintf(left.name, "TEMP_%d", saved_left_temp);
      left.is_mem = 1;
    }

    struct ExprResult right = parse_expr_and();
    if (!right.is_mem) fprintf(out, "    OR %s\n", left.name);
    else {
      fprintf(out, "    LDA %s\n", left.name);
      fprintf(out, "    OR %s\n", right.name);
    }
    
    if (saved_left_temp != -1) free_temp();
    left.is_mem = 0;
    left.name[0] = '\0';
  }
  return left;
}

struct ExprResult parse_expr() {
  return parse_expr_or();
}

void parse_statement() {
  if (curr_tok.type == TOKEN_IDENT) {
    char id[64];
    strcpy(id, curr_tok.text);
    add_var(id);
    advance();
    match(TOKEN_ASSIGN);
    struct ExprResult res = parse_expr();
    ensure_ac(res);
    fprintf(out, "    STA %s\n", id);
  } else {
    printf("Syntax Error: Expected identifier at start of statement\n");
    exit(1);
  }
}

void parse(const char *input_source, const char *output_file) {
  out = fopen(output_file, "w");
  if (!out) {
    printf("Failed to open output file");
    exit(1);
  }

  lexer_init(input_source);
  advance();

  fprintf(out, "    JMP INICIO\n");
  // Placeholder for variables and constants
  // We'll write them at the end of the file, or we can use ORG

  fprintf(out, "INICIO:\n");

  while (curr_tok.type != TOKEN_EOF) parse_statement();

  fprintf(out, "    HLT\n");

  fprintf(out, "ORG 128\n");
  for (int i = 0; i < var_count; i++) 
    if (vars[i].is_const) 
      fprintf(out, "%s: DATA %d\n", vars[i].name, vars[i].value);
    else 
      fprintf(out, "%s: SPACE 1\n", vars[i].name);

  if (has_const_1) {
    int found = 0;
    for (int i = 0; i < var_count; i++)
      if (strcmp(vars[i].name, "CONST_1") == 0) found = 1;
    if (!found) fprintf(out, "CONST_1: DATA 1\n");
  }
  for (int i = 0; i < max_temp; i++) fprintf(out, "TEMP_%d: SPACE 1\n", i);

  fclose(out);
}

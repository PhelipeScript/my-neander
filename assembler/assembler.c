#include "shared/common.h"
#include "assembler/assembler.h"
#include "types/label.h"

struct Label symbol_table[MAX_LABELS];
int symbol_count = 0;

void add_label(const char *name, int address) {
  for (int i = 0; i < symbol_count; i++)
    if (strcmp(symbol_table[i].name, name) == 0) {
      printf("Error: Duplicate label '%s'\n", name);
      exit(1);
    }

  if (symbol_count >= MAX_LABELS) {
    printf("Error: Too many labels\n");
    exit(1);
  }
  strcpy(symbol_table[symbol_count].name, name);
  symbol_table[symbol_count].address = address;
  symbol_count++;
}

int get_label_address(const char *name) {
  for (int i = 0; i < symbol_count; i++)
   if (strcmp(symbol_table[i].name, name) == 0) return symbol_table[i].address;

  return -1;
}

// Function to parse a line into label, instruction, and operand
// Returns 1 if non-empty line, 0 if empty
int parse_line(char *line, char *label, char *instruction, char *operand) {
  label[0] = '\0';
  instruction[0] = '\0';
  operand[0] = '\0';

  // Remove comments
  char *comment = strchr(line, ';');
  if (comment) *comment = '\0';

  char *token = strtok(line, " \t\n\r");
  if (!token) return 0;

  // Check if first token is a label (ends with ":")
  int len = strlen(token);
  if (token[len-1] == ':') {
    strncpy(label, token, len-1);
    label[len-1] = '\0';
    token = strtok(NULL, " \t\n\r");
    if (!token) return 1;
  } 

  strcpy(instruction, token);

  token = strtok(NULL, " \t\n\r");
  if (token) strcpy(operand, token);

  return 1;
}

unsigned char get_opcode(const char *inst, int *has_operand) {
  if (strcmp(inst, "NOP") == 0) { *has_operand = 0; return 0x00; }
  if (strcmp(inst, "STA") == 0) { *has_operand = 1; return 0x10; }
  if (strcmp(inst, "LDA") == 0) { *has_operand = 1; return 0x20; }
  if (strcmp(inst, "ADD") == 0) { *has_operand = 1; return 0x30; }
  if (strcmp(inst, "OR") == 0)  { *has_operand = 1; return 0x50; }
  if (strcmp(inst, "AND") == 0) { *has_operand = 1; return 0x60; }
  if (strcmp(inst, "NOT") == 0) { *has_operand = 0; return 0x70; }
  if (strcmp(inst, "JMP") == 0) { *has_operand = 1; return 0x80; }
  if (strcmp(inst, "JN") == 0)  { *has_operand = 1; return 0x90; }
  if (strcmp(inst, "JZ") == 0)  { *has_operand = 1; return 0xA0; }
  if (strcmp(inst, "HLT") == 0) { *has_operand = 0; return 0xF0; }
  
  return 0xFF; // Not an instruction
}

int assemble(const char *input_file, const char *output_file) {
  FILE *in = fopen(input_file, "r");
  if (!in) {
    printf("Failed to open input file\n");
    return 0;
  }

  char line[MAX_LINE_LEN];
  char label[64], inst[64], operand[64];
  int address = 0;

  symbol_count = 0; // Reset for each assemble

  // pass 1: Build symbol table
  while (fgets(line, sizeof(line), in)) {
    if (!parse_line(line, label, inst, operand)) continue;

    if (label[0] != '\0') add_label(label, address);

    if (inst[0] == '\0') continue;

    if (strcmp(inst, "ORG") == 0) {
      address = (int)strtol(operand, NULL, 0);
    } else if (strcmp(inst, "SPACE") == 0) {
      address += (int)strtol(operand, NULL, 0);
    } else if (strcmp(inst, "DATA") == 0) {
      address += 1;
    }
    else {
      int has_operand = 0;
      unsigned char opcode = get_opcode(inst, &has_operand);
      if (opcode != 0xFF) address += has_operand ? 2 : 1;
      else {
        printf("Error: Unknown instruction or directive '%s'\n", inst);
        fclose(in);
        return 0;
      }
    }

    if (address < 0 || address > 256) {
      printf("Error: Memory limit exceeded in pass 1 at address %d\n", address);
      fclose(in);
      return 0;
    }
  }

  // pass 2: Generate code
  rewind(in);
  unsigned char memory[256] = {0};
  address = 0;

  while (fgets(line, sizeof(line), in)) {
    if (!parse_line(line, label, inst, operand)) continue;

    if (inst[0] == '\0') continue;

    if (strcmp(inst, "ORG") == 0) {
      address = (int)strtol(operand, NULL, 0);
    }
    else if (strcmp(inst, "SPACE") == 0) {
      address += (int)strtol(operand, NULL, 0);
    }
    else if (strcmp(inst, "DATA") == 0) {
      if (address >= 256) {
        printf("Error: Memory limit exceeded at address %d\n", address); 
        fclose(in);
        return 0;
      }
      memory[address] = (unsigned char)(strtol(operand, NULL, 0) & 0xFF);
      address += 1;
    } else {
      int has_operand = 0;
      unsigned char opcode = get_opcode(inst, &has_operand);
      if (opcode != 0xFF) {
        if (address >= 256) {
          printf("Error: Memory limit exceeded at address %d\n", address); 
          fclose(in);
          return 0;
        }
        memory[address] = opcode;
        address += 1;

        if (has_operand) {
          if (address >= 256) {
            printf("Error: Memory limit exceeded at address %d\n", address); 
            return 0;
          }
          int op_val = 0;
          if (isdigit(operand[0]) || (operand[0] == '-' && isdigit(operand[1])))
            op_val = strtol(operand, NULL, 0);
          else {
            op_val = get_label_address(operand);
            if (op_val == -1) {
              printf("Error: Undefined label '%s'\n", operand);
              fclose(in);
              return 0;
            }
          }
          memory[address] = op_val & 0xFF;
          address += 1;
        }
      } else {
        printf("Error: Unknown instruction '%s'\n", inst);
        fclose(in);
        return 0;
      }
    }

    if (address < 0 || address > 256) {
      printf("Error: Memory limit exceeded in pass 2 at address %d\n", address);
      fclose(in);
      return 0;
    }
  }

  fclose(in);

  // Write output
  FILE *out = fopen(output_file, "wb");
  if (!out) {
    printf("Failed to open output file\n");
    return 0;
  }

  // Write header
  unsigned char header[4] = {0x03, 0x4E, 0x44, 0x52};
  fwrite(header, 1, 4, out);

  // Write memory (each byte is padded with 0x00 to make it 16 bits)
  for (int i = 0; i < 256; i++) {
    fputc(memory[i], out);
    fputc(0x00, out);
  }

  fclose(out);
  return 1;
}

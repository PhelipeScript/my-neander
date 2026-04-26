#include "executor/ui.h"
#include "shared/common.h"

#if defined(_WIN32)
#include <io.h>
#define UI_ISATTY _isatty
#define UI_FILENO _fileno
#else
#include <unistd.h>
#define UI_ISATTY isatty
#define UI_FILENO fileno
#endif

#define MEM_COL_WIDTH 30
#define PANEL_COL_WIDTH 30

static void ui_clear_screen(void) {
  if (UI_ISATTY(UI_FILENO(stdout))) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
  } else {
    printf("\n==============================\n");
  }
}



static void print_value(unsigned int value, int hex_mode) {
  if (hex_mode) {
    printf("%02X", value & 0xFFU);
  } else {
    printf("%03u", value & 0xFFU);
  }
}

static void print_mnemonic(unsigned char opcode, unsigned char operand, int has_operand, int hex_mode) {
  const char *name = cpu_opcode_name(opcode);
  if (name[0] == '?' && name[1] == '?' && name[2] == '?') {
    printf("???");
    return;
  }

  if (has_operand) {
    if (hex_mode) {
      printf("%-3s %02X", name, operand);
    } else {
      printf("%-3s %03u", name, operand);
    }
  } else {
    printf("%-3s", name);
  }
}

void ui_render(const struct CPU *cpu, const struct MemoryImage *mem, int show_last_instruction, int hex_mode) {
  (void)show_last_instruction;

  ui_clear_screen();

  printf("========================================\n");
  printf("      NEANDER EXECUTOR - PAINEL CPU     \n");
  printf("========================================\n");
  printf(" AC:           ");
  print_value(cpu->AC, hex_mode);
  printf("\n");
  
  printf(" PC:           ");
  print_value(cpu->PC, hex_mode);
  printf("\n");
  
  printf(" IR:           ");
  print_value(cpu->IR, hex_mode);
  printf("\n");
  
  printf(" N:            %u\n", cpu->N);
  printf(" Z:            %u\n", cpu->Z);
  printf(" Acessos mem:  %-12u\n", cpu->mem_accesses);
  printf(" Instrucoes:   %-12u\n", cpu->instructions);
  printf("----------------------------------------\n");
  
  unsigned char next_opcode = mem->bytes[cpu->PC];
  unsigned char next_operand = mem->bytes[(unsigned char)(cpu->PC + 1U)];
  printf(" Prox:         ");
  print_mnemonic(next_opcode, next_operand, cpu_opcode_has_operand(next_opcode), hex_mode);
  printf("\n");

  if (cpu->instructions > 0) {
    printf(" Atual:        ");
    print_mnemonic(cpu->last_ir, cpu->last_operand, cpu->last_has_operand, hex_mode);
    printf("\n");
  } else {
    printf(" Atual:        (nenhuma)\n");
  }

  printf("========================================\n");
  if (hex_mode) {
    printf(" Modo: HEXADECIMAL\n");
  } else {
    printf(" Modo: DECIMAL\n");
  }
}

void ui_wait_for_enter(void) {
  printf("\nPressione Enter para avancar...\n");
  fflush(stdout);

  int ch;
  do {
    ch = getchar();
  } while (ch != '\n' && ch != EOF);
}

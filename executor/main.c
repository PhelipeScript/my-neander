#include "executor/cpu.h"
#include "executor/loader.h"
#include "executor/memory_image.h"
#include "executor/ui.h"
#include "shared/common.h"

static void print_usage(const char *prog) {
  printf("Usage: %s <program.mem> [--step] [--ui] [--trace] [--max-steps N]\n", prog);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    print_usage(argv[0]);
    return 1;
  }

  int step_mode = 0;
  int ui_mode = 0;
  int trace_mode = 0;
  int hex_mode = 1;
  unsigned long max_steps = 100000;

  for (int i = 2; i < argc; i++) {
    if (strcmp(argv[i], "--step") == 0) {
      step_mode = 1;
      ui_mode = 1;
    } else if (strcmp(argv[i], "--ui") == 0) {
      ui_mode = 1;
    } else if (strcmp(argv[i], "--trace") == 0) {
      trace_mode = 1;
    } else if (strcmp(argv[i], "--max-steps") == 0) {
      if (i + 1 >= argc) {
        fprintf(stderr, "Missing value for --max-steps\n");
        return 1;
      }
      max_steps = strtoul(argv[i + 1], NULL, 10);
      i++;
    } else {
      fprintf(stderr, "Unknown argument: %s\n", argv[i]);
      print_usage(argv[0]);
      return 1;
    }
  }

  struct MemoryImage mem;
  if (!load_mem_file(argv[1], &mem)) {
    return 1;
  }

  struct CPU cpu;
  cpu_reset(&cpu);

  if (ui_mode) {
    printf("Deseja iniciar a execucao em modo hexadecimal? (S/n): ");
    fflush(stdout);

    int c = getchar();
    if (c == 'n' || c == 'N') {
      hex_mode = 0;
    }

    while (c != '\n' && c != EOF) {
      c = getchar();
    }
  }

  while (!cpu.halted && cpu.instructions < max_steps) {
    if (ui_mode) {
      ui_render(&cpu, &mem, 1, hex_mode);
    }

    if (step_mode) {
      ui_wait_for_enter();
    }

    if (cpu_step(&cpu, &mem, trace_mode, stdout) != 0) {
      return 1;
    }
  }

  if (ui_mode) {
    ui_render(&cpu, &mem, 1, hex_mode);
  }

  if (!cpu.halted) {
    fprintf(stderr, "Execution aborted: max steps (%lu) reached.\n", max_steps);
    return 1;
  }

  printf("Execution finished.\n");
  printf("Final CPU: AC=%u (0x%02X), PC=%u (0x%02X), N=%u, Z=%u, instructions=%u\n",
         cpu.AC, cpu.AC, cpu.PC, cpu.PC, cpu.N, cpu.Z, cpu.instructions);

  printf("Final non-zero memory:\n");
  for (int i = 0; i < 256; i++) {
    if (mem.bytes[i] != 0) {
      printf("  [%02X] = %u (0x%02X)\n", i, mem.bytes[i], mem.bytes[i]);
    }
  }

  return 0;
}

#ifndef __CPU_H__
#define __CPU_H__

#include "shared/common.h"
#include "executor/memory_image.h"

struct CPU {
  uint8_t AC;
  uint8_t PC;
  uint8_t IR;
  uint8_t MAR;
  uint8_t MDR;
  uint8_t N;
  uint8_t Z;
  uint8_t last_pc;
  uint8_t last_ir;
  uint8_t last_operand;
  uint8_t last_has_operand;
  uint32_t mem_accesses;
  uint32_t instructions;
  int halted;
};

int cpu_opcode_has_operand(uint8_t opcode);
const char *cpu_opcode_name(uint8_t opcode);
void cpu_reset(struct CPU *cpu);
int cpu_step(struct CPU *cpu, struct MemoryImage *mem, int trace, FILE *trace_out);

#endif

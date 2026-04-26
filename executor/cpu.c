#include "executor/cpu.h"

static void update_flags(struct CPU *cpu) {
  cpu->Z = (cpu->AC == 0) ? 1 : 0;
  cpu->N = (cpu->AC & 0x80U) ? 1 : 0;
}

int cpu_opcode_has_operand(uint8_t opcode) {
  switch (opcode) {
    case 0x10: /* STA */
    case 0x20: /* LDA */
    case 0x30: /* ADD */
    case 0x50: /* OR */
    case 0x60: /* AND */
    case 0x80: /* JMP */
    case 0x90: /* JN */
    case 0xA0: /* JZ */
      return 1;
    default:
      return 0;
  }
}

const char *cpu_opcode_name(uint8_t opcode) {
  switch (opcode) {
    case 0x00: return "NOP";
    case 0x10: return "STA";
    case 0x20: return "LDA";
    case 0x30: return "ADD";
    case 0x50: return "OR";
    case 0x60: return "AND";
    case 0x70: return "NOT";
    case 0x80: return "JMP";
    case 0x90: return "JN";
    case 0xA0: return "JZ";
    case 0xF0: return "HLT";
    default: return "???";
  }
}

void cpu_reset(struct CPU *cpu) {
  cpu->AC = 0;
  cpu->PC = 0;
  cpu->IR = 0;
  cpu->MAR = 0;
  cpu->MDR = 0;
  cpu->N = 0;
  cpu->Z = 1;
  cpu->last_pc = 0;
  cpu->last_ir = 0;
  cpu->last_operand = 0;
  cpu->last_has_operand = 0;
  cpu->mem_accesses = 0;
  cpu->instructions = 0;
  cpu->halted = 0;
}

int cpu_step(struct CPU *cpu, struct MemoryImage *mem, int trace, FILE *trace_out) {
  if (cpu->halted) {
    return 0;
  }

  uint8_t fetch_pc = cpu->PC;
  cpu->MAR = fetch_pc;
  cpu->MDR = memory_read(mem, fetch_pc);
  cpu->mem_accesses++; /* fetch opcode */
  cpu->IR = cpu->MDR;
  cpu->PC = (uint8_t)(cpu->PC + 1U);

  uint8_t operand = 0;
  int has_operand = cpu_opcode_has_operand(cpu->IR);
  if (has_operand) {
    cpu->MAR = cpu->PC;
    cpu->MDR = memory_read(mem, cpu->PC);
    cpu->mem_accesses++; /* fetch operand */
    operand = cpu->MDR;
    cpu->PC = (uint8_t)(cpu->PC + 1U);
  }

  cpu->last_pc = fetch_pc;
  cpu->last_ir = cpu->IR;
  cpu->last_operand = operand;
  cpu->last_has_operand = has_operand ? 1 : 0;

  if (trace) {
    if (has_operand) {
      fprintf(trace_out, "PC=%02X IR=%02X %-3s %02X AC=%02X N=%u Z=%u\n",
              fetch_pc, cpu->IR, cpu_opcode_name(cpu->IR), operand, cpu->AC, cpu->N, cpu->Z);
    } else {
      fprintf(trace_out, "PC=%02X IR=%02X %-3s    AC=%02X N=%u Z=%u\n",
              fetch_pc, cpu->IR, cpu_opcode_name(cpu->IR), cpu->AC, cpu->N, cpu->Z);
    }
  }

  switch (cpu->IR) {
    case 0x00: /* NOP */
      break;

    case 0x10: /* STA */
      memory_write(mem, operand, cpu->AC);
      cpu->mem_accesses++; /* write */
      break;

    case 0x20: /* LDA */
      cpu->AC = memory_read(mem, operand);
      cpu->mem_accesses++; /* read */
      update_flags(cpu);
      break;

    case 0x30: /* ADD */
      cpu->AC = (uint8_t)(cpu->AC + memory_read(mem, operand));
      cpu->mem_accesses++; /* read */
      update_flags(cpu);
      break;

    case 0x50: /* OR */
      cpu->AC = (uint8_t)(cpu->AC | memory_read(mem, operand));
      cpu->mem_accesses++; /* read */
      update_flags(cpu);
      break;

    case 0x60: /* AND */
      cpu->AC = (uint8_t)(cpu->AC & memory_read(mem, operand));
      cpu->mem_accesses++; /* read */
      update_flags(cpu);
      break;

    case 0x70: /* NOT */
      cpu->AC = (uint8_t)(~cpu->AC);
      update_flags(cpu);
      break;

    case 0x80: /* JMP */
      cpu->PC = operand;
      break;

    case 0x90: /* JN */
      if (cpu->N) {
        cpu->PC = operand;
      }
      break;

    case 0xA0: /* JZ */
      if (cpu->Z) {
        cpu->PC = operand;
      }
      break;

    case 0xF0: /* HLT */
      cpu->halted = 1;
      break;

    default:
      fprintf(stderr, "Executor error: unknown opcode 0x%02X at 0x%02X\n", cpu->IR, fetch_pc);
      return -1;
  }

  cpu->instructions++;
  return 0;
}

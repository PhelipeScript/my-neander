#include "executor/memory_image.h"

void memory_init(struct MemoryImage *mem) {
  memset(mem->bytes, 0, sizeof(mem->bytes));
}

uint8_t memory_read(const struct MemoryImage *mem, uint8_t addr) {
  return mem->bytes[addr];
}

void memory_write(struct MemoryImage *mem, uint8_t addr, uint8_t value) {
  mem->bytes[addr] = value;
}

#ifndef __MEMORY_IMAGE_H__
#define __MEMORY_IMAGE_H__

#include "shared/common.h"

struct MemoryImage {
  uint8_t bytes[256];
};

void memory_init(struct MemoryImage *mem);
uint8_t memory_read(const struct MemoryImage *mem, uint8_t addr);
void memory_write(struct MemoryImage *mem, uint8_t addr, uint8_t value);

#endif

#ifndef __LOADER_H__
#define __LOADER_H__

#include "executor/memory_image.h"

int load_mem_file(const char *path, struct MemoryImage *mem);

#endif

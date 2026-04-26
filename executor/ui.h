#ifndef __EXECUTOR_UI_H__
#define __EXECUTOR_UI_H__

#include "executor/cpu.h"
#include "executor/memory_image.h"

void ui_render(const struct CPU *cpu, const struct MemoryImage *mem, int show_last_instruction, int hex_mode);
void ui_wait_for_enter(void);

#endif

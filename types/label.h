#ifndef __LABEL_H__
#define __LABEL_H__

#define MAX_LABELS 256
#define MAX_LINE_LEN 256

struct Label {
  char name[64];
  int address;
};

#endif

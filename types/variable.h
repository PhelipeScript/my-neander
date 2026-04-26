#ifndef __VARIABLE_H__
#define __VARIABLE_H__

struct Variable {
  char name[64];
  int value;
  int is_const;
};

#endif

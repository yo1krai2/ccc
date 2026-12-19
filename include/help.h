#ifndef HELP_H
#define HELP_H


typedef struct {
  const char *title;
  const char *version;
  const char *license;
  const char* const* authors; 
} ProgramInfo; 

void help(
    ProgramInfo* info
);

#endif // HELP_H

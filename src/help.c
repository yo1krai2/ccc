#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

typedef struct {
    const char *option;
    const char *description;
} ArgumentsHelp;

static const ArgumentsHelp arguments[] = {
    {"-l", "Read line count"},
    {"-w", "Read word count"},
    {"-b", "Read byte count"},
    {"-h", "Display the help message"},
    {"-f", "Hide errors"},
    {"-I", "Ignore errors"},
    {"--", "Stop parsing options (useful if file name starts with '-')"},
};


typedef struct {
  const char *title;
  const char *version;
  const char *license;
  const char* const* authors; 
} ProgramInfo; 

static void __arguments__help(void) {
    fprintf(stderr, "Arguments:\n");

    for (size_t i = 0; i < sizeof(arguments) / sizeof(arguments[0]); i++) {
        char *option = pad_end((char *)arguments[i].option, 14, 5);

        if (option == NULL)
            exit(3);

        fprintf(stderr, "%s%s\n", option, arguments[i].description);

        free(option);
    }
}


static void __program_title_help(ProgramInfo* info) {
    fprintf(stderr, "%s by ", info->title);

    for (size_t i = 0; info->authors[i] != NULL; i++) {
        if (i != 0)
            fprintf(stderr, ", ");

        fprintf(stderr, "%s", info->authors[i]);
    }

    fprintf(stderr, " version %s licensed under %s\n", info->version, info->license);
}

static void __usage_help(ProgramInfo* info) {
    fprintf(stderr, "Usage: %s [Options] (Files)\n", info->title);
}

void help(
    ProgramInfo* info
) {
    __program_title_help(info);
    fputc('\n', stderr);

    __usage_help(info);
    fputc('\n', stderr);

    __arguments__help();
}

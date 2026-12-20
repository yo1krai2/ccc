
#include <stdio.h>
#include <stdlib.h>

#include "utils.h"
#include "parser.h"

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

static void arguments_help(void) {
    fprintf(stderr, "Arguments:\n");

    for (size_t i = 0; i < sizeof(arguments) / sizeof(arguments[0]); i++) {
        char *option = pad_end((char *)arguments[i].option, 14, 5);

        if (!option)
            exit(3);

        fprintf(stderr, "%s%s\n", option, arguments[i].description);
        free(option);
    }
}

static void program_title_help(const Metadata *metadata) {
    fprintf(stderr, "%s by ", metadata->title);

    for (size_t i = 0; i < metadata->authors_count; i++) {
        if (i != 0)
            fprintf(stderr, ", ");

        fprintf(stderr, "%s", metadata->authors[i]);
    }

    fprintf(stderr, " version %s licensed under %s\n", metadata->version,
            metadata->license);
    if (metadata->under_development)
      fprintf(stderr, "Still under development!\n");
    
}

static void usage_help(const Metadata *metadata) {
    fprintf(stderr, "Usage: %s [Options] (Files)\n", metadata->title);
}

void help(const Metadata *metadata) {
    program_title_help(metadata);
    fputc('\n', stderr);

    usage_help(metadata);
    fputc('\n', stderr);

    arguments_help();
}

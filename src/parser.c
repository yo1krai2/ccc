#include <stddef.h>
#include <string.h>
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <yyjson.h>
#include <string.h>

typedef struct {
  char **authors;
  size_t authors_count;

  char *license;
  char *title;
  char *version;
  bool under_development;
} Metadata;

const char *get_file_path() {
  const char *home = getenv("HOME");
  if (home == nullptr) {
    fprintf(stderr, "HOME is not set!\n");
    return nullptr;
  }
  static char path[4096];

  snprintf(path, sizeof(path), "%s/.local/share/ccc/ccc.json", home);

  return path; 
} 

typedef enum {
  NUMBER,
  NUMBERS,
  STRING,
  STRINGS,
  BOOLEAN,
  BOOLEANS,
} ExpectedTypes;

void metadata_free(Metadata *metadata) {
    if (!metadata)
        return;

    if (metadata->authors) {
        for (size_t i = 0; i < metadata->authors_count; i++)
            free(metadata->authors[i]);

        free(metadata->authors);
    }

    free(metadata->license);
    free(metadata->title);
    free(metadata->version);

    *metadata = (Metadata){0};
}


bool verify_type(yyjson_val *object, ExpectedTypes type) {
    switch (type) {
    case NUMBER:
        return yyjson_is_num(object);

    case STRING:
        return yyjson_is_str(object);

    case BOOLEAN:
        return yyjson_is_bool(object);

    case NUMBERS:
    case STRINGS:
    case BOOLEANS: {
        if (!yyjson_is_arr(object))
            return false;

        size_t idx, max;
        yyjson_val *value;

        yyjson_arr_foreach(object, idx, max, value) {
            switch (type) {
            case NUMBERS:
                if (!yyjson_is_num(value))
                    return false;
                break;

            case STRINGS:
                if (!yyjson_is_str(value))
                    return false;
                break;

            case BOOLEANS:
                if (!yyjson_is_bool(value))
                    return false;
                break;

            default:
                return false;
            }
        }

        return true;
    }

    default:
        return false;
    }
}


bool parse_metadata(Metadata *metadata) {
  const char *metadata_file = get_file_path();
  if (metadata_file == nullptr) return false; 
  if (!metadata)
    return false;

  *metadata = (Metadata){0};

  yyjson_read_err err = {0};

  yyjson_doc *doc = yyjson_read_file(metadata_file, 0, NULL, &err);

  if (!doc) {
    fprintf(
        stderr,
        "Failed to parse \"%s\"\n"
        "    Error: %s\n"
        "    Position: %zu\n"
        "    Hint: probably because you have not created '%s', you can run "
        "`python3 ./setup.py` to automatically create '%s'\n",
        metadata_file,
        err.msg, err.pos, metadata_file,
	   metadata_file);
    return false; 
  }

  yyjson_val *root = yyjson_doc_get_root(doc);
  if (!yyjson_is_obj(root))
    goto fail;

  yyjson_val *authors = yyjson_obj_get(root, "authors");
  if (!verify_type(authors, STRINGS))
    goto fail;

  metadata->authors_count = yyjson_arr_size(authors);

  metadata->authors =
      calloc(metadata->authors_count, sizeof(*metadata->authors));

  if (metadata->authors_count > 0 && !metadata->authors)
    goto fail;

  size_t idx, max;
  yyjson_val *author;

  yyjson_arr_foreach(authors, idx, max, author) {
    metadata->authors[idx] = strdup(yyjson_get_str(author));

    if (!metadata->authors[idx]) goto fail;
  }

  const char *keys[] = {
      "license",
      "title",
      "version",
  };

  char **destinations[] = {&metadata->license, &metadata->title,
                          &metadata->version};

  for (size_t i = 0; i < 3; i++) {
    yyjson_val* value= yyjson_obj_get(root, keys[i]);

    if (!verify_type(value, STRING))
      goto fail;

    *destinations[i] = strdup(yyjson_get_str(value));

    if (!*destinations[i])
      goto fail;
  }

  yyjson_val *under_development = yyjson_obj_get(root, "under_development");

  if (!verify_type(under_development, BOOLEAN))
    goto fail;
  
  yyjson_doc_free(doc);
  return true; 
fail:
  metadata_free(metadata);
  return false; 
} 

typedef enum {
  ARGS_UNSET,
  ARGS_NO_FILE,
  ARGS_INVALID_OPTIONS,
  ARGS_MALLOC_FAILED, 
  ARGS_CONTINUE
} ArgsStatus;

typedef struct {
  const char **files;
  size_t file_count; 
  bool lines;
  bool words;
  bool bytes;
  bool ignore_errors;
  bool hide_errors;
  bool help_mode; 
  ArgsStatus status; 
} ArgsResult;

void display_args_error(ArgsStatus status) {
  switch (status) {
  case ARGS_NO_FILE: 
    prog_exit(1); 
  case ARGS_INVALID_OPTIONS:
    prog_exit(1);
  case ARGS_MALLOC_FAILED:
    fprintf(stderr, "Allocation failed, unexpected error\n");
    exit(3); 
  default: 
  }
}

void parse_args(ArgsResult *args, size_t argc, char **argv) {
  *args = (ArgsResult){0};
  args->files = malloc(argc * sizeof(char*));

  if (args->files == nullptr) {
    args->status = ARGS_MALLOC_FAILED;
    return; 
  }
  
  bool stop_parsing_options = false; 
  for (size_t i = 1; i < argc; i++) {
   
    if (argv[i][0] != '-' || stop_parsing_options) {
      args->files[args->file_count++] = argv[i];
      continue;
    }

    if (strcmp(argv[i], "--") == 0) {
      stop_parsing_options = true;
      continue; 
    }
    
    size_t len = strlen(argv[i]);
    for (size_t j = 1; j < len; j++) {      
      switch (argv[i][j]) {
	      case 'l':
        args->lines = true;
        break;
      case 'w':
        args->words = true;
        break;
      case 'b':
        args->bytes = true;
        break;
      case 'h':
        args->help_mode = true;
        return;
      case 'f':
        args->ignore_errors = true; 
        args->hide_errors = true;
        break;
      case 'I':
        args->ignore_errors = true;
        break; 
      default:
        args->status = ARGS_INVALID_OPTIONS;
        return; 
      }
    }
  }
  if (!args->words && !args->lines && !args->bytes) {
    args->bytes = true;
    args->words = true; 
    args->lines = true;
  }
  if (args->file_count == 0) {
    args->status = ARGS_NO_FILE;
    CallResult result;

    read_stream(&result, stdin, REQUIREMENT_NOT_EMPTY);

    if (result.status != CALL_SUCCESS) {
      switch (result.status) {
      case CALL_NOT_SATISFIED:
        prog_exit(1); 
      default:
        prog_exit(3);
      }
      
    }
    char *token = strtok(result.args[0], " \t\n\r"); 
    while (token != NULL) {
      args->files[args->file_count++] = token;
      token = strtok(NULL, " \t\n\r"); 
    }
    if (args->file_count == 0)
      prog_exit(1);
    args->status = ARGS_CONTINUE; 
  }
  else if (args->status == ARGS_UNSET) args->status = ARGS_CONTINUE; 
}

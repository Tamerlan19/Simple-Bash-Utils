#include "cat.h"

int main(int argc, char** argv) {
  struct Flags flags = get_flags(argc, argv);
  if (optind == argc && flags.error == 0) {
    read_input();
  } else if (flags.error == 0) {
    int st_num = 0;
    while (optind < argc) {
      int t = 0;
      flags.fname = argv[optind];
      t = read_file_flags(flags, st_num);
      optind++;
      st_num = +t;
    }
  } else
    return 1;
  return 0;
}

int read_file_flags(struct Flags flags, int st_num) {
  FILE* file = fopen(flags.fname, "r");
  if (file == NULL) {
    fprintf(stderr, "cat: %s: No such file or directory\n", flags.fname);
    return 1;
  }

  char line[MAX_BUFF_SIZE];
  int empty_line = 0;
  int skip = 0;

  while (fgets(line, MAX_BUFF_SIZE, file) != NULL) {
    if (flags.s == 1) {
      if (empty_line == 1 && line[0] == '\n') {
        skip = 1;
      } else if (line[0] == '\n') {
        empty_line = 1;
        skip = 0;
      } else {
        skip = 0;
        empty_line = 0;
      }
    }
    if (flags.n == 1 && flags.b == 0 && !skip) {
      st_num++;
      printf("%6d\t", st_num);
    }
    if (flags.b == 1 && line[0] != '\n' && !skip) {
      st_num++;
      printf("%6d\t", st_num);
    }
    if (flags.e == 1 && !skip) {
      char* end_str_pos = strchr(line, '\n');
      *end_str_pos = '$';
      char const eol[2] = {'\n', '\0'};
      strcat(line, eol);
    }
    if (flags.t == 1) {
      char r[3] = "^I";
      find_replace(line, '\t', r);
    }
    if (!skip) {
      printf("%s", line);
    }
  }

  fclose(file);
  return st_num;
}

int find_replace(char* line, char tgt, char const repl[]) {
  const char* pos_sym = strchr(line, tgt);
  if (pos_sym != NULL) {
    char tmp[MAX_BUFF_SIZE] = "";
    for (size_t j = 0, i = 0; i < strlen(line); i++, j++) {
      if (line[i] == tgt) {
        strcat(tmp, repl);
        j = j + strlen(repl) - 1;  // replace EoL symbol next symbol from line
      } else {
        tmp[j] = line[i];
      }
    }
    strcpy(line, tmp);
  }
  return 0;
}

struct Flags get_flags(int argc, char** argv) {
  int opt;
  struct Flags flags = {0};
  flags.fname = NULL;

  while (flags.error != 1 &&
         (opt = getopt_long(argc, argv, "beEnstTv", long_flags, NULL)) != -1) {
    switch (opt) {
      case 'b':
        flags.b = 1;
        break;
      case 'e':
        flags.e = 1;
        flags.v = 1;
        break;
      case 'E':
        flags.e = 1;
        break;
      case 'n':
        flags.n = 1;
        break;
      case 's':
        flags.s = 1;
        break;
      case 't':
        flags.t = 1;
        flags.v = 1;
        break;
      case 'T':
        flags.t = 1;
        break;
      case '?':
        flags.error = 1;
        printf(
            "Usage: cat [OPTION]... [FILE]...\n"
            "Concatenate FILE(s) to standard output. \n\n"
            "Options	\t\t\t\tDescription \n"
            "-b (GNU: --number-nonblank)	\tnumbers only non-empty lines "
            "\n"
            "-e implies -v (GNU only: -E the same, \n"
            "\tbut without implying -v)	but also display end-of-line "
            "characters as $\n"
            "-n (GNU: --number)	\t\tnumber all output lines\n"
            "-s (GNU: --squeeze-blank)	\tsqueeze multiple adjacent blank "
            "lines\n"
            "-t implies -v (GNU: -T the same, \n"
            "\tbut without implying -v)	but also display tabs as ^I\n");
        break;
      default:
        flags.error = 1;
        printf("Try 'cat --help' for more information.\n");
        break;
    }
  }

  return flags;
};

int read_input() {
  char buf[MAX_BUFF_SIZE];
  while ((fgets(buf, sizeof(buf), stdin)) != NULL) {
    printf("%s", buf);
  }
  return 0;
}
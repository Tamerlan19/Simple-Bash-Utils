#include "grep.h"

int main(int argc, char** argv) {
  struct Flags flags = get_flags(argc, argv);
  if (optind == argc && flags.error == 0) {
    printf(
        "Usage: grep [OPTION]... PATTERNS [FILE]...\n"
        "Try 'grep --help' for more information.\n");
    flags.error = 130;
  } else if (flags.error == 0) {
    if (!flags.e && !flags.f) {
      flags.e = 1;
      flags.pattern = argv[optind];
      optind++;
    }
    flags.multi_file =
        argc - optind - 1;  // get quantity of file name. If
                            // flags.multifl>0, user enter two o more files
    while (optind < argc) {
      flags.fname = argv[optind];
      read_file_flags(flags);
      optind++;
    }
  }
  return flags.error;
}

int proc_line(struct Flags flags, char* line, int str_num, regex_t* regex) {
  int reg_res;
  reg_res = find_pattern(flags, regex, line, 0, NULL);
  if ((!flags.v && reg_res == 0) || (flags.v && reg_res != 0)) {
    if (!(flags.c || flags.l)) {
      char t[MAX_FILENAME_LEN + 1] = {0};
      char n[20] = {0};
      if (flags.multi_file && flags.h == 0) {
        snprintf(t, sizeof(t), "%s:", flags.fname);
      }
      if (flags.n) {
        snprintf(n, sizeof(n), "%d:", str_num);
      }

      if (!flags.o) {
        printf("%s%s%s", t, n, line);
      } else {
        regmatch_t pmatch[1];
        char* start_find;
        start_find = line;
        while (find_pattern(flags, regex, start_find, 1, pmatch) == 0) {
          char match[pmatch[0].rm_eo - pmatch[0].rm_so + 1];
          strncpy(match, start_find + pmatch[0].rm_so,
                  pmatch[0].rm_eo - pmatch[0].rm_so);
          match[pmatch[0].rm_eo - pmatch[0].rm_so] = '\0';
          printf("%s%s%s\n", t, n, match);
          start_find = start_find + pmatch[0].rm_eo;
        }
      }
    }
  }
  return reg_res;
}

int find_pattern(struct Flags flags, regex_t* regex, char* line, int k,
                 regmatch_t* pmatch) {
  int res = 1;  // not found;
  if (flags.e) {
    res = regexec(regex, line, k, pmatch, 0);
  }
  if (flags.f) {
    FILE* file_pattern = fopen(flags.fl_pattern, "r");
    if (file_pattern != NULL) {
      char str_pattern[MAX_BUFF_SIZE];
      flags.pattern = NULL;
      while (fgets(str_pattern, MAX_BUFF_SIZE, file_pattern) != NULL) {
        regex_t reg_expr;
        int reg_res = 0;
        flags.pattern =
            strtok(str_pattern, "\n");  // Cut <CR> symbol in end of line
        compile_regex(&reg_expr, flags);
        reg_res = regexec(&reg_expr, line, k, pmatch, 0);
        if (!reg_res) res = reg_res;  // find pattern in line
        regfree(&reg_expr);
      }
      fclose(file_pattern);
    }
  } else {
    res = regexec(regex, line, k, pmatch, 0);
  }
  return res;
}

int read_file_flags(struct Flags flags) {
  FILE* file = fopen(flags.fname, "r");
  regex_t regex;
  char line[MAX_BUFF_SIZE];
  int cnt_found = 0;
  int cnt_str = 0;
  compile_regex(&regex, flags);

  if (file == NULL) {
    if (!flags.s)
      fprintf(stderr, "grep: %s: No such file or directory\n", flags.fname);
    flags.error = 1;
  }
  while (flags.error == 0 && fgets(line, MAX_BUFF_SIZE, file) != NULL) {
    cnt_str++;
    if (proc_line(flags, line, cnt_str, &regex) == 0) {
      cnt_found++;
    }
  }

  if (flags.c && !flags.l && !flags.error) {
    if (flags.multi_file) {
      printf("%s:%d\n", flags.fname, cnt_found);
    } else {
      printf("%d\n", cnt_found);
    }
  } else if (flags.l && cnt_found > 0) {
    printf("%s\n", flags.fname);
  }

  if (file != NULL) fclose(file);

  if (flags.pattern != NULL) regfree(&regex);
  return flags.error;
}

int compile_regex(regex_t* regex, struct Flags flags) {
  if (flags.pattern != NULL) {
    int reg_res;
    if (flags.i) {
      reg_res = regcomp(regex, flags.pattern, REG_ICASE);
      if (reg_res) {
        flags.error = 2;  // regex compile error
      }
    } else {
      reg_res = regcomp(regex, flags.pattern, 0);
      if (reg_res) {
        flags.error = 2;  // regex compile error
      }
    }
  } else {
    flags.error = 2;
  }
  return flags.error;
}

struct Flags get_flags(int argc, char** argv) {
  int opt;
  struct Flags flags = {0};
  flags.fname = NULL;
  while (flags.error != 1 && (opt = getopt_long(argc, argv, "e:ivclnhsf:o",
                                                long_flags, NULL)) != -1) {
    switch (opt) {
      case 'e':
        flags.e = 1;
        flags.pattern = optarg;
        break;
      case 'v':
        flags.v = 1;
        break;
      case 'i':
        flags.i = 1;
        break;
      case 'c':
        flags.c = 1;
        break;
      case 'l':
        flags.l = 1;
        break;
      case 'n':
        flags.n = 1;
        break;
      case 'h':
        flags.h = 1;
        break;
      case 's':
        flags.s = 1;
        break;
      case 'f':
        flags.f = 1;
        flags.fl_pattern = optarg;
        break;
      case 'o':
        flags.o = 1;
        break;
      case '?':
        flags.error = 1;
        printf(
            "Usage: grep [OPTION]... PATTERNS [FILE]...\n"
            "Search for PATTERNS in each FILE.\n"
            "Example: grep -i 'hello world' menu.h main.c\n"
            "PATTERNS can contain multiple patterns separated by "
            "newlines.\n"
            "No.\tOptions \tDescription\n"
            "1\t-e\t	pattern\n"
            "2\t-i\t	Ignore uppercase vs. lowercase.\n"
            "3\t-v\t	Invert match.\n"
            "4\t-c\t	Output count of matching lines only.\n"
            "5\t-l\t	Output matching files only.\n"
            "6\t-n\t	Precede each matching line with a line "
            "number.\n"
            "7\t-h\t	Output matching lines without preceding them "
            "by file "
            "names.\n"
            "8\t-s\t	Suppress error messages about nonexistent or "
            "unreadable files.\n"
            "9\t-f\t file	Take regexes from a file.\n"
            "10\t-o\t	Output the matched parts of a matching "
            "line.\n");
        break;
      default:
        flags.error = 1;
        printf(
            "Usage: grep [OPTION]... PATTERNS [FILE]...\n"
            "Try 'grep --help' for more information\n");
        break;
    }
  }
  return flags;
}
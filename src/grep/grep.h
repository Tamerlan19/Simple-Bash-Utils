#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <string.h>

#define MAX_BUFF_SIZE 4096
#define MAX_FILENAME_LEN 255

struct Flags {
  int e;
  int i;
  int v;
  int c;
  int l;
  int n;
  int h;
  int s;
  int f;
  int o;
  char* pattern;
  char* fl_pattern;
  char* fname;
  int error;
  int multi_file;
};

struct option long_flags[] = {{"help", no_argument, 0, '?'}};

struct Flags get_flags(int argc, char** argv);
int read_file_flags(struct Flags flags);
int compile_regex(regex_t* regex, struct Flags flags);
int proc_pattern_file(struct Flags flags);
int find_pattern(struct Flags flags, regex_t* regex, char* line, int k,
                 regmatch_t* pmatch);
int proc_line(struct Flags flags, char* line, int str_num, regex_t* regex);
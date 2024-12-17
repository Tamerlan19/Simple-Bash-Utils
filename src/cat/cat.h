#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFF_SIZE 4096
#define MAX_FILENAME_LEN 255

struct Flags {
  int b;
  int e;
  int n;
  int s;
  int t;
  int v;
  char* fname;
  int error;
};

int read_input();
int read_file_flags(struct Flags flag, int st_num);
int find_replace(char* line, char tgt, char const repl[]);
struct Flags get_flags(int argc, char** argv);

struct option long_flags[] = {
    {"help", no_argument, 0, '?'},
    {"number-nonblank", no_argument, 0, 'b'},
    {"number", no_argument, 0, 'n'},
    {"squeeze-blank", no_argument, 0, 's'},
};
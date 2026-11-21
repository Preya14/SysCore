#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_LINES 512

void trim_newline(char *text);
int equals_ignore_case(const char *a, const char *b);
void read_until_end(char lines[][MAX_LINE], int *count);
void print_lines(char lines[][MAX_LINE], int count);

#endif

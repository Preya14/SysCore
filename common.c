#include "common.h"
void trim_newline(char *text) {
    size_t length = strlen(text);
    while (length > 0 && (text[length - 1] == '\n' || text[length - 1] == '\r')) {
        text[--length] = '\0';
    }
}
int equals_ignore_case(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        ++a;
        ++b;
    }
    return *a == '\0' && *b == '\0';
}
void read_until_end(char lines[][MAX_LINE], int *count) {
    char line[MAX_LINE];
    while (*count < MAX_LINES && fgets(line, sizeof(line), stdin)) {
        trim_newline(line);
        if (equals_ignore_case(line, "END")) break;
        strcpy(lines[(*count)++], line);
    }
}
void print_lines(char lines[][MAX_LINE], int count) {
    int i;
    for (i = 0; i < count; ++i) puts(lines[i]);
}

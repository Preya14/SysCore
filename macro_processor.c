#include "common.h"
#include "macro_processor.h"
void macro_processor_run(int default_mode) {
    char lines[MAX_LINES][MAX_LINE];
    int count = 0, i;
    const char *defaults[] = {"MACRO", "INCR &X", "ADD AREG, &X", "MOVER BREG, &X",
                              "MEND", "START", "INCR NUM", "STOP", NULL};
    printf("\n===== MACRO PROCESSOR =====\n");
    if (default_mode) {
        while (defaults[count]) { strcpy(lines[count], defaults[count]); ++count; }
    } else {
        printf("\nEnter macro program. Type END to finish:\n");
        read_until_end(lines, &count);
    }
    printf("\nInput Macro Program:\n"); print_lines(lines, count);
    printf("\nMacro Table:\n");
    for (i = 0; i < count; ++i) {
        char name[64], parameter[64];
        if (equals_ignore_case(lines[i], "MACRO") && i + 1 < count) {
            parameter[0] = '\0';
            sscanf(lines[++i], "%63s %63s", name, parameter);
            printf("%s %s\n", name, parameter);
            while (++i < count && !equals_ignore_case(lines[i], "MEND")) ++i;
        }
    }
    printf("\nExpanded Code:\n");
    for (i = 0; i < count; ++i) {
        char name[64], parameter[64], argument[64];
        if (equals_ignore_case(lines[i], "MACRO")) {
            while (i < count && !equals_ignore_case(lines[i], "MEND")) ++i;
            continue;
        }
        if (sscanf(lines[i], "%63s %63s", name, argument) >= 1 &&
            strcmp(name, "INCR") == 0) {
            int j = i;
            while (j > 0 && !equals_ignore_case(lines[j], "MACRO")) --j;
            if (j < i) {
                sscanf(lines[j + 1], "%63s %63s", name, parameter);
                for (j = j + 2; j < count && !equals_ignore_case(lines[j], "MEND"); ++j) {
                    char expanded[MAX_LINE];
                    strcpy(expanded, lines[j]);
                    { char *p = strstr(expanded, parameter); if (p) { char tail[MAX_LINE]; strcpy(tail, p + strlen(parameter)); strcpy(p, argument); strcat(expanded, tail); } }
                    puts(expanded);
                }
            }
        } else puts(lines[i]);
    }
}

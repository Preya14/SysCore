#include "common.h"
#include "symbol_table.h"
static const char *operations[] = {
    "STOP", "ADD", "SUB", "MULT", "MOVER", "MOVEM", "COMP",
    "BC", "DIV", "READ", "PRINT", "START", "END", "LTORG", "DS", "DC", NULL
};
static int is_operation(const char *token) {
    int i;
    for (i = 0; operations[i] != NULL; ++i)
        if (strcmp(token, operations[i]) == 0) return 1;
    return 0;
}
static int is_label(const char *token) {
    int i;
    if (!isalpha((unsigned char)token[0]) && token[0] != '_') return 0;
    for (i = 1; token[i] != '\0'; ++i)
        if (!isalnum((unsigned char)token[i]) && token[i] != '_') return 0;
    return 1;
}
static int is_data_type(const char *token) {
    const char *types[] = {"int", "float", "double", "char", "long", "short", "void", NULL};
    int i;
    for (i = 0; types[i] != NULL; ++i)
        if (strcmp(token, types[i]) == 0) return 1;
    return 0;
}
static void add_program_symbols(const char *line, int *address) {
    char type[32], names[MAX_LINE], *name;
    if (sscanf(line, "%31s %1023[^\n]", type, names) != 2 || !is_data_type(type))
        return;
    name = strtok(names, ",;");
    while (name != NULL) {
        char *equals = strchr(name, '=');
        while (isspace((unsigned char)*name)) ++name;
        if (equals != NULL) *equals = '\0';
        while (*name != '\0' && isspace((unsigned char)name[strlen(name) - 1]))
            name[strlen(name) - 1] = '\0';
        if (is_label(name))
            printf("%-12s %-12s %-12d %-10s\n", name, type, *address, "Global");
        if (is_label(name)) *address += 4;
        name = strtok(NULL, ",;");
    }
}
void symbol_table_run(int default_mode) {
    char lines[MAX_LINES][MAX_LINE];
    int count = 0, i, address = 0, program_address = 1000, literals = 0;
    const char *defaults[] = {
        "START 200", "MOVER AREG, NUM", "ADD BREG, ='5'",
        "MOVEM AREG, TOTAL", "NUM DS 1", "TOTAL DS 1", "END", NULL
    };
    printf("\n===== SYMBOL TABLE =====\n");
    if (default_mode) {
        while (defaults[count]) {
            strcpy(lines[count], defaults[count]);
            ++count;
        }
    } else {
        printf("\nEnter assembly or programming code. Type END to finish:\n");
        read_until_end(lines, &count);
    }
    printf("\nInput Declarations:\n");
    print_lines(lines, count);
    printf("\nSymbol Table:\n%-12s %-12s %-12s %-10s\n", "Name", "Type", "Address", "Scope");
    for (i = 0; i < count; ++i) {
        char copy[MAX_LINE], *tokens[8], *token;
        int token_count = 0, operation_index = 0;
        strcpy(copy, lines[i]);
        token = strtok(copy, " ,\t");
        while (token != NULL && token_count < 8) {
            tokens[token_count++] = token;
            token = strtok(NULL, " ,\t");
        }
        if (token_count == 0) continue;
        if (is_data_type(tokens[0])) {
            add_program_symbols(lines[i], &program_address);
            continue;
        }
        if (strcmp(tokens[0], "START") == 0) {
            if (token_count > 1) address = atoi(tokens[1]);
            continue;
        }
        if (strcmp(tokens[0], "END") == 0) break;
        if (strcmp(tokens[0], "LTORG") == 0) {
            address += literals;
            literals = 0;
            continue;
        }
        if (!is_operation(tokens[0]) && is_label(tokens[0])) {
            if (token_count < 2 || !is_operation(tokens[1])) continue;
            printf("%-12s %-12s %-12d %-10s\n",
                   tokens[0], tokens[1], address, "Global");
            operation_index = 1;
        }
        if (operation_index == 0 && !is_operation(tokens[0])) continue;
        if (strcmp(tokens[operation_index], "DS") == 0) {
            if (token_count > operation_index + 1)
                address += atoi(tokens[operation_index + 1]);
        } else if (strcmp(tokens[operation_index], "DC") == 0) {
            ++address;
        } else {
            if (strstr(lines[i], "='") != NULL) ++literals;
            ++address;
        }
    }
    address += literals;
}

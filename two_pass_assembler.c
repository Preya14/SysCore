#include "common.h"
#include "two_pass_assembler.h"
typedef struct { char name[64]; int value; } Entry;
static Entry symbols[256], literals[256];
static int symbol_count, literal_count, start_address;
static char intermediate[512][MAX_LINE];
static int intermediate_count;
static const char *opcode(const char *s) {
    static const char *ops[] = {"STOP","ADD","SUB","MULT","MOVER","MOVEM","COMP","BC","DIV","READ","PRINT"};
    static char code[3]; int i;
    for (i = 0; i < 11; ++i) if (strcmp(s, ops[i]) == 0) { sprintf(code, "%02d", i); return code; }
    return NULL;
}
static int reg_code(const char *s) {
    const char *a[] = {"AREG","BREG","CREG","DREG"}; int i;
    for (i = 0; i < 4; ++i) if (strcmp(s, a[i]) == 0) return i + 1;
    return 0;
}
static int cond_code(const char *s) {
    const char *a[] = {"LT","LE","EQ","GT","GE","ANY"}; int i;
    for (i = 0; i < 6; ++i) if (strcmp(s, a[i]) == 0) return i + 1;
    return 0;
}
static int find_entry(Entry *table, int count, const char *name) {
    int i; for (i = 0; i < count; ++i) if (strcmp(table[i].name, name) == 0) return i;
    return -1;
}
static int ensure_entry(Entry *table, int *count, const char *name) {
    int index = find_entry(table, *count, name);
    if (index >= 0) return index + 1;
    strcpy(table[*count].name, name); table[*count].value = -1;
    return ++(*count);
}
static int constant_value(const char *text) {
    const char *start = strstr(text, "(C,");
    return start ? atoi(start + 3) : 0;
}
static int add_literals(int lc) {
    int i;
    for (i = 0; i < literal_count; ++i) if (literals[i].value == -1) {
        char value[64];
        literals[i].value = lc++;
        strncpy(value, literals[i].name + 2, sizeof(value) - 1);
        value[sizeof(value) - 1] = '\0';
        if (strlen(value) > 0 && value[strlen(value) - 1] == '\'')
            value[strlen(value) - 1] = '\0';
        sprintf(intermediate[intermediate_count++], "(DL,01) (C,%s)", value);
    }
    return lc;
}
static void pass1(char source[][MAX_LINE], int count) {
    int i, lc = 0;
    symbol_count = literal_count = intermediate_count = 0;
    printf("\n===== PASS 1 : ANALYSIS =====\n");
    for (i = 0; i < count; ++i) {
        char line[MAX_LINE], *p, *parts[32]; int n = 0, j;
        strcpy(line, source[i]); p = strtok(line, " ,\t");
        while (p && n < 32) { parts[n++] = p; p = strtok(NULL, " ,\t"); }
        if (!n) continue;
        if (strcmp(parts[0], "START") == 0) { lc = atoi(parts[1]); start_address = lc; sprintf(intermediate[intermediate_count++], "(AD,01) (C,%d)", lc); continue; }
        if (strcmp(parts[0], "END") == 0) { lc = add_literals(lc); strcpy(intermediate[intermediate_count++], "(AD,02)"); break; }
        if (strcmp(parts[0], "LTORG") == 0) { strcpy(intermediate[intermediate_count++], "(AD,05)"); lc = add_literals(lc); continue; }
        if (!opcode(parts[0]) && strcmp(parts[0], "DS") != 0 && strcmp(parts[0], "DC") != 0) {
            int index = find_entry(symbols, symbol_count, parts[0]);
            if (index < 0) { strcpy(symbols[symbol_count].name, parts[0]); symbols[symbol_count++].value = lc; }
            else symbols[index].value = lc;
            for (j = 0; j < n - 1; ++j) parts[j] = parts[j + 1];
            --n;
        }
        if (strcmp(parts[0], "DS") == 0) { sprintf(intermediate[intermediate_count++], "(DL,02) (C,%s)", parts[1]); lc += atoi(parts[1]); continue; }
        if (strcmp(parts[0], "DC") == 0) { sprintf(intermediate[intermediate_count++], "(DL,01) (C,%s)", parts[1]); ++lc; continue; }
        if (opcode(parts[0])) {
            char result[MAX_LINE]; sprintf(result, "(IS,%s)", opcode(parts[0]));
            for (j = 1; j < n; ++j) {
                int code = reg_code(parts[j]);
                if (code) { char x[16]; sprintf(x, " (%d)", code); strcat(result, x); }
                else if ((code = cond_code(parts[j])) != 0) { char x[16]; sprintf(x, " (%d)", code); strcat(result, x); }
                else if (strncmp(parts[j], "='", 2) == 0) { char x[16]; sprintf(x, " (L,%d)", ensure_entry(literals, &literal_count, parts[j])); strcat(result, x); }
                else { char x[16]; sprintf(x, " (S,%d)", ensure_entry(symbols, &symbol_count, parts[j])); strcat(result, x); }
            }
            strcpy(intermediate[intermediate_count++], result); ++lc;
        }
    }
    printf("\nSymbol Table:\n"); for (i = 0; i < symbol_count; ++i) printf("%s -> %d\n", symbols[i].name, symbols[i].value);
    printf("\nLiteral Table:\n"); for (i = 0; i < literal_count; ++i) printf("%s -> %d\n", literals[i].name, literals[i].value);
    printf("\nIntermediate Code:\n"); for (i = 0; i < intermediate_count; ++i) puts(intermediate[i]);
}
static void pass2(void) {
    int i, address = start_address;
    printf("\n===== PASS 2 : SYNTHESIS =====\nAddress   Machine Code\n");
    for (i = 0; i < intermediate_count; ++i) {
        char line[MAX_LINE]; strcpy(line, intermediate[i]);
        if (strncmp(line, "(IS,", 4) == 0) {
            char *token = strtok(line, " "); char reg[8] = "00", operand[8] = "000";
            while ((token = strtok(NULL, " "))) {
                if (token[0] == '(' && isdigit((unsigned char)token[1]) && token[2] == ')') sprintf(reg, "0%c", token[1]);
                else if (token[0] == '(' && token[1] == 'S') { int n = atoi(token + 3), x = symbols[n - 1].value; sprintf(operand, "%03d", x); }
                else if (token[0] == '(' && token[1] == 'L') { int n = atoi(token + 3), x = literals[n - 1].value; sprintf(operand, "%03d", x); }
            }
            printf("%-9d %c%c %s %s\n", address++, intermediate[i][4], intermediate[i][5], reg, operand);
        } else if (strncmp(line, "(DL,01)", 7) == 0) {
            printf("%-9d DATA %d\n", address++, constant_value(line));
        } else if (strncmp(line, "(DL,02)", 7) == 0) {
            address += constant_value(line);
        }
    }
}
void two_pass_assembler_run(int default_mode) {
    char source[MAX_LINES][MAX_LINE]; int count = 0;
    const char *defaults[] = {"START 200","READ A","LOOP MOVER AREG, A","SUB AREG, ='1'","BC GT, LOOP","STOP","A DS 1","LTORG","END",NULL};
    printf("\n===== TWO-PASS ASSEMBLER =====\n");
    if (default_mode) while (defaults[count]) { strcpy(source[count], defaults[count]); ++count; }
    else { printf("\nEnter assembly code. Type END to finish:\n"); read_until_end(source, &count); strcpy(source[count++], "END"); }
    printf("\nInput Assembly Code:\n"); print_lines(source, count); pass1(source, count); pass2();
}

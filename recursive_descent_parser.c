#include "common.h"
#include "recursive_descent_parser.h"
typedef struct { char left[32]; char rules[16][128]; int count; } Grammar;
static Grammar grammar[32]; static int grammar_count, position, parse_depth; static char input[MAX_LINE];
static int find_nonterminal(const char *name) { int i; for (i = 0; i < grammar_count; ++i) if (strcmp(grammar[i].left, name) == 0) return i; return -1; }
static char *find_arrow(char *text, int *arrow_length) {
    char *arrow = strstr(text, "->");
    if (arrow != NULL) {
        *arrow_length = 2;
        return arrow;
    }
    arrow = strstr(text, "\xE2\x86\x92");
    if (arrow != NULL) *arrow_length = 3;
    return arrow;
}
static void trim_spaces(char *text) {
    char *start = text, *end;
    while (isspace((unsigned char)*start)) ++start;
    if (start != text) memmove(text, start, strlen(start) + 1);
    end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) --end;
    *end = '\0';
}
static void build_grammar(char rules[][MAX_LINE], int count) {
    int i;
    grammar_count = 0;
    for (i = 0; i < count; ++i) {
        int arrow_length;
        char *arrow = find_arrow(rules[i], &arrow_length), *part, *right;
        if (!arrow) continue;
        right = arrow + arrow_length;
        *arrow = '\0';
        trim_spaces(rules[i]);
        strcpy(grammar[grammar_count].left, rules[i]);
        grammar[grammar_count].count = 0;
        part = strtok(right, "|");
        while (part && grammar[grammar_count].count < 16) {
            trim_spaces(part);
            strcpy(grammar[grammar_count].rules[grammar[grammar_count].count++], part);
            part = strtok(NULL, "|");
        }
        ++grammar_count;
    }
}
static void eliminate(void) {
    Grammar result[32]; int result_count = 0, i, j;
    for (i = 0; i < grammar_count; ++i) {
        char alpha[16][128], beta[16][128]; int ac = 0, bc = 0; char prime[32];
        for (j = 0; j < grammar[i].count; ++j)
            if (strncmp(grammar[i].rules[j], grammar[i].left, strlen(grammar[i].left)) == 0) {
                strcpy(alpha[ac++], grammar[i].rules[j] + strlen(grammar[i].left));
                trim_spaces(alpha[ac - 1]);
            }
            else strcpy(beta[bc++], grammar[i].rules[j]);
        strcpy(result[result_count].left, grammar[i].left);
        result[result_count].count = 0;
        if (!ac) {
            for (j = 0; j < bc; ++j) strcpy(result[result_count].rules[result[result_count].count++], beta[j]);
            printf("%s -> ", grammar[i].left); for (j = 0; j < bc; ++j) printf("%s%s", j ? " | " : "", beta[j]); puts("");
            ++result_count;
            continue;
        }
        sprintf(prime, "%s'", grammar[i].left);
        for (j = 0; j < bc; ++j) sprintf(result[result_count].rules[result[result_count].count++], "%s %s", beta[j], prime);
        printf("%s -> ", grammar[i].left); for (j = 0; j < bc; ++j) printf("%s%s %s", j ? " | " : "", beta[j], prime); puts("");
        ++result_count;
        strcpy(result[result_count].left, prime);
        result[result_count].count = 0;
        for (j = 0; j < ac; ++j) sprintf(result[result_count].rules[result[result_count].count++], "%s %s", alpha[j], prime);
        strcpy(result[result_count].rules[result[result_count].count++], "epsilon");
        printf("%s -> ", prime); for (j = 0; j < ac; ++j) printf("%s%s %s", j ? " | " : "", alpha[j], prime); puts(" | epsilon");
        ++result_count;
    }
    memcpy(grammar, result, sizeof(result));
    grammar_count = result_count;
}
static int parse_symbol(const char *symbol);
static int parse_rule(const char *rule) {
    int offset = 0;
    while (rule[offset]) {
        char token[32]; int length = 0, i, found = -1;
        while (isspace((unsigned char)rule[offset])) ++offset;
        if (!rule[offset]) break;
        if (strncmp(rule + offset, "epsilon", 7) == 0) {
            offset += 7;
            continue;
        }
        for (i = 0; i < grammar_count; ++i) {
            int candidate = (int)strlen(grammar[i].left);
            if (candidate > length && strncmp(rule + offset, grammar[i].left, candidate) == 0) {
                length = candidate; found = i;
            }
        }
        if (found >= 0) {
            strncpy(token, rule + offset, length); token[length] = '\0'; offset += length;
        } else if (strncmp(rule + offset, "ID", 2) == 0 || strncmp(rule + offset, "id", 2) == 0) {
            strcpy(token, "ID"); offset += 2;
        } else {
            token[0] = rule[offset++]; token[1] = '\0';
        }
        if (strcmp(token, "epsilon") != 0 && !parse_symbol(token)) return 0;
    }
    return 1;
}
static int parse_symbol(const char *symbol) {
    int index = find_nonterminal(symbol), old, i;
    if (++parse_depth > 256) {
        --parse_depth;
        return 0;
    }
    if (index < 0) {
        if (strcmp(symbol, "ID") == 0 || strcmp(symbol, "id") == 0) {
            if (!isalnum((unsigned char)input[position])) { --parse_depth; return 0; }
            ++position; while (isalnum((unsigned char)input[position])) ++position;
            --parse_depth;
            return 1;
        }
        if (strncmp(input + position, symbol, strlen(symbol)) == 0) {
            position += (int)strlen(symbol);
            --parse_depth;
            return 1;
        }
        --parse_depth;
        return 0;
    }
    for (i = 0; i < grammar[index].count; ++i) {
        old = position;
        if (parse_rule(grammar[index].rules[i])) { --parse_depth; return 1; }
        position = old;
    }
    --parse_depth;
    return 0;
}
void recursive_descent_parser_run(int default_mode) {
    char rules[64][MAX_LINE]; int count = 0;
    printf("\n===== RECURSIVE DESCENT PARSER =====\n");
    if (default_mode) { strcpy(rules[count++], "E -> E+T|T"); strcpy(rules[count++], "T -> T*F|F"); strcpy(rules[count++], "F -> (E)|ID"); strcpy(input, "a+b*(c-d)+e"); printf("\nInput Grammar:\n"); print_lines(rules, count); }
    else { printf("\nEnter grammar rules. Type END to finish:\n"); read_until_end(rules, &count); printf("\nEnter arithmetic expression: "); fgets(input, sizeof(input), stdin); trim_newline(input); }
    build_grammar(rules, count); printf("\nGrammar after Left Recursion Elimination:\n"); eliminate();
    { char compact[MAX_LINE] = ""; int i; for (i = 0; input[i]; ++i) if (!isspace((unsigned char)input[i])) { int n = (int)strlen(compact); compact[n] = input[i]; compact[n + 1] = '\0'; } strcpy(input, compact); }
    position = 0; parse_depth = 0; printf("\nInput Expression: %s\n", input);
    if (grammar_count > 0 && parse_symbol(grammar[0].left) && position == (int)strlen(input))
        puts("Result: VALID EXPRESSION");
    else
        puts("Result: INVALID EXPRESSION");
}

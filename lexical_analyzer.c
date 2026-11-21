#include "common.h"
#include "lexical_analyzer.h"
static int is_keyword(const char *token) {
    const char *keywords[] = {"int", "float", "double", "char", "if", "else",
                              "while", "for", "return", NULL};
    int i;
    for (i = 0; keywords[i] != NULL; ++i)
        if (strcmp(token, keywords[i]) == 0) return 1;
    return 0;
}
static int is_identifier(const char *token) {
    int i;
    if (!isalpha((unsigned char)token[0]) && token[0] != '_') return 0;
    for (i = 1; token[i]; ++i)
        if (!isalnum((unsigned char)token[i]) && token[i] != '_') return 0;
    return 1;
}
static int is_number(const char *token) {
    int dots = 0, digits = 0, i;
    for (i = 0; token[i]; ++i) {
        if (token[i] == '.') {
            if (++dots > 1) return 0;
        } else if (isdigit((unsigned char)token[i])) {
            digits = 1;
        } else return 0;
    }
    return digits;
}
static void print_token(const char *token) {
    const char *type;
    int i;
    if (is_keyword(token)) type = "KEYWORD";
    else if (is_identifier(token)) type = "IDENTIFIER";
    else if (is_number(token)) type = "NUMBER";
    else if (token[0] == '"' || token[0] == '\'') type = "LITERAL";
    else {
        type = "SEPARATOR";
        for (i = 0; token[i]; ++i)
            if (strchr("+-*/%=<>!", token[i])) { type = "OPERATOR"; break; }
    }
    printf("%-12s %s\n", type, token);
}
void lexical_analyzer_run(int default_mode) {
    char lines[MAX_LINES][MAX_LINE], code[MAX_LINES * MAX_LINE] = "";
    int count = 0, i = 0;
    const char *defaults[] = {"int total = 25;", "float average = total / 5.0;",
                              "if (average > 4) {", "    total = total + 10;", "}", NULL};
    printf("\n===== LEXICAL ANALYZER =====\n\nInput Code:\n");
    if (default_mode) {
        while (defaults[count]) { strcpy(lines[count], defaults[count]); ++count; }
    } else {
        printf("\nEnter source code. Type END to finish:\n");
        read_until_end(lines, &count);
    }
    for (i = 0; i < count; ++i) {
        strcat(code, lines[i]);
        strcat(code, "\n");
    }
    printf("%s\nTokens:\n", code);
    i = 0;
    while (code[i]) {
        char token[MAX_LINE];
        int n = 0;
        if (isspace((unsigned char)code[i])) { ++i; continue; }
        if (code[i] == '"' || code[i] == '\'') {
            char quote = code[i++];
            token[n++] = quote;
            while (code[i] && code[i] != quote) token[n++] = code[i++];
            if (code[i]) token[n++] = code[i++];
        } else if (isdigit((unsigned char)code[i])) {
            while (isdigit((unsigned char)code[i]) || code[i] == '.') token[n++] = code[i++];
        } else if (isalpha((unsigned char)code[i]) || code[i] == '_') {
            while (isalnum((unsigned char)code[i]) || code[i] == '_') token[n++] = code[i++];
        } else if ((code[i] == '=' || code[i] == '>' || code[i] == '<' || code[i] == '!') &&
                   code[i + 1] == '=') {
            token[n++] = code[i++]; token[n++] = code[i++];
        } else if (strchr("+-*/%=<>();{},", code[i])) token[n++] = code[i++];
        else { ++i; continue; }
        token[n] = '\0';
        print_token(token);
    }
}

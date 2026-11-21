#include "common.h"
#include "lexical_analyzer.h"
#include "symbol_table.h"
#include "two_pass_assembler.h"
#include "macro_processor.h"
#include "recursive_descent_parser.h"
int main(void) {
    int default_mode, choice;
    char line[MAX_LINE];
    printf("\n===== Input Mode =====\n1. Use Default Code\n2. Enter Your Own Code\nChoose: ");
    fgets(line, sizeof(line), stdin); default_mode = (line[0] == '1');
    puts(default_mode ? "Default mode selected." : "Dynamic mode selected.");
    while (1) {
        printf("\n===== SysCore - System Software Toolkit =====\n1. Lexical Analyzer\n2. Symbol Table\n3. Two-Pass Assembler\n4. Macro Processor\n5. Recursive Descent Parser\n6. Change Input Mode\n7. Exit\nEnter choice: ");
        if (!fgets(line, sizeof(line), stdin)) break;
        choice = atoi(line);
        switch (choice) {
            case 1: lexical_analyzer_run(default_mode); break;
            case 2: symbol_table_run(default_mode); break;
            case 3: two_pass_assembler_run(default_mode); break;
            case 4: macro_processor_run(default_mode); break;
            case 5: recursive_descent_parser_run(default_mode); break;
            case 6:
                printf("\n===== INPUT MODE =====\n1. Use Default Code\n2. Enter Your Own Code\nChoose: ");
                fgets(line, sizeof(line), stdin); default_mode = (line[0] == '1');
                puts(default_mode ? "Default mode selected." : "Dynamic mode selected."); break;
            case 7: puts("Program terminated."); return 0;
            default: puts("Invalid choice.");
        }
    }
    return 0;
}

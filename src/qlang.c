#include "lexer.h"
#include "tokenPrint.h"
#include "errors.h"
#include "parser.h"
#include "astPrint.h"
#include "ast.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc > 1) {
        FILE *file = fopen(argv[1], "rb");
        if (!file) return -1;
        if (fseek(file, 0, SEEK_END) != 0) {
            fclose(file);
            return -1;
        }
        long size = ftell(file);
        rewind(file);
        char *text = malloc(size + 1);
        size_t bytes_read = fread(
            text,          // where the bytes go
            1,               // size of each item
            size,       // number of items
            file             // where they come from
        );
        text[bytes_read] = '\0';

        TokenArray tokenStream;
        ErrorArray LexerErrors = Lexer(text, &tokenStream);

        if (LexerErrors.length > 0) {
            PrintErrors(&LexerErrors);
        }

        print_tokens(&tokenStream);


        ASTArray resultingArray;
        ErrorArray ParserErrors = ParserRun(&tokenStream, &resultingArray);
        if (ParserErrors.length > 0) {
            printf("errors :(");
        } else {
            PrintAST(&resultingArray);
        }
        
    }
}
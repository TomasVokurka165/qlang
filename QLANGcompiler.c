#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <llvm-c/Core.h>


#define CAPACITY 1000
#define KEYWORD_NUM 13


typedef enum {
    INT,
    INT_LITERAL,
    SEMICOLON,
    IF,
    EQUAL_EQUAL,
    EQUAL,
    LBRACE,
    RBRACE,
    LPAREN,
    RPAREN,
    PRINT,
    IDENTIFIER,
    EOF_TOKEN,
    BOOL_EXPR,
    PLUS,
    MINUS,
    MULT,
    DIV,
    GREATER,
    LESS,
    GE,
    LE,
    WHILE,
    FN,
    RETURN,
    COMMA,
    BOOL,
    CHAR,
    QUOTE,
    TRUETYPE,
    FALSETYPE,
    CHAR_LITERAL,
    BOOL_LITERAL,
    ELSE,
    ELF,
    FLOAT,
    FLOAT_LITERAL,
    LBRACKET,
    RBRACKET
} TokenType;


// convert into header file eventually??
TokenType GetTokenTypeIdentifier(char *lexeme_start, size_t length);
int IsValidIdentifier(const char *, bool);
typedef struct {
    TokenType type;
    char *lexeme_start;
    size_t length;
    size_t line;
} Token;


typedef struct {
    Token *tokens;
    size_t length;
    size_t capacity;
} TokenArray;

typedef struct {
    const char *name;
    const TokenType type;
} keyword;


keyword keywords[] = {
    {"if", IF},
    {"print", PRINT},
    {"int", INT},
    {"while", WHILE},
    {"fn", FN},
    {"return", RETURN},
    {"bool", BOOL},
    {"char", CHAR},
    {"false", FALSETYPE},
    {"true", TRUETYPE},
    {"else", ELSE},
    {"elf", ELF},
    {"float", FLOAT}
};

TokenArray Lexer(const char *src) {
    size_t i = 0;
    size_t line = 1;
    TokenArray tokenarray;
    tokenarray.capacity = CAPACITY;
    tokenarray.length = 0;
    tokenarray.tokens = malloc(sizeof(Token) * CAPACITY);
    while (src[i] != '\0') {
        if (isblank(src[i])) {
            i++;
        } else if (isdigit(src[i])) {
            char *lexeme_start = &src[i];
            size_t start = i;
            while (isdigit(src[i])) {
                i++;
            }
            if (src[i] == '.') {
                i++;
                while (isdigit(src[i])) {
                    i++;
                }
                Token new = {FLOAT_LITERAL, lexeme_start, i - start, line};
                tokenarray.tokens[tokenarray.length] = new;
                tokenarray.length ++;

            } else {
                Token new = {INT_LITERAL, lexeme_start, i - start, line};
                tokenarray.tokens[tokenarray.length] = new;
                tokenarray.length ++;
            }
            
            // while the src[i] is still an int, then continue until no longer a digit then add to lit :3
        } else if (IsValidIdentifier(&src[i], true)) {
            printf("VALID IDENTIFIER \n");
            if (src[i + 1] != '\'') {
                printf("VALID IDENTIFIER \n");
                char *lexeme_start = &src[i];
                size_t start = i;
                while (IsValidIdentifier(&src[i], false)) {
                    i++;
                }
                Token new = {GetTokenTypeIdentifier(lexeme_start, i-start), lexeme_start, i - start, line};
                tokenarray.tokens[tokenarray.length] = new;
                tokenarray.length ++;
            } else {
                printf("VALID CHAR \n");
                char *lexeme_start = &src[i];
                Token new = {CHAR_LITERAL, lexeme_start, 1, line};
                tokenarray.tokens[tokenarray.length] = new;
                tokenarray.length++;
                i++;
            }
        } else if (src[i] == '\n') {
            line++;
            i++;
        } else {
            switch (src[i]) {
                Token new;
                case '=':
                    if (src[i+1] == '=') {
                        Token new =  {EQUAL_EQUAL, &src[i], 2, line};
                        tokenarray.tokens[tokenarray.length] = new;
                        tokenarray.length ++;
                        i++;

                    } else {
                        Token new = {EQUAL, &src[i], 1, line};
                        tokenarray.tokens[tokenarray.length] = new;
                        tokenarray.length ++;

                    }
                    break;
                case '{':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = LBRACE;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case ',':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = COMMA;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case '[':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = LBRACKET;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case ']':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = RBRACKET;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case '\'':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = QUOTE;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case '}':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = RBRACE;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case '(':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = LPAREN;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case ')':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = RPAREN;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case ';':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = SEMICOLON;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case '*':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = MULT;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case '/':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = DIV;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case '+':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = PLUS;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case '-':
                    new.length = 1;
                    new.lexeme_start = &src[i];
                    new.type = MINUS;
                    new.line = line;
                    tokenarray.tokens[tokenarray.length] = new;
                    tokenarray.length ++;
                    break;
                case '>':
                    if (src[i+1] == '=') {
                        new.length = 2;
                        new.lexeme_start = &src[i];
                        new.type = GE;
                        new.line = line;
                        tokenarray.tokens[tokenarray.length] = new;
                        tokenarray.length ++;
                        i++;
                    } else {
                        new.length = 1;
                        new.lexeme_start = &src[i];
                        new.type = GREATER;
                        new.line = line;
                        tokenarray.tokens[tokenarray.length] = new;
                        tokenarray.length ++;
                    }
                    break;
                case '<':
                    if (src[i+1] == '=') {
                        new.length = 2;
                        new.lexeme_start = &src[i];
                        new.type = LE;
                        new.line = line;
                        tokenarray.tokens[tokenarray.length] = new;
                        tokenarray.length ++;
                        i++;
                    } else {
                        new.length = 1;
                        new.lexeme_start = &src[i];
                        new.type = LESS;
                        new.line = line;
                        tokenarray.tokens[tokenarray.length] = new;
                        tokenarray.length ++;
                    }
                    break;
        }
            i++;
        }
    }
    Token new = {EOF_TOKEN, &src[i], 0, line};
    tokenarray.tokens[tokenarray.length] = new;
    tokenarray.length ++;
    return tokenarray;
}

TokenType GetTokenTypeIdentifier(char *lexeme_start, size_t length) {
    for (size_t i = 0; i < KEYWORD_NUM; i++) {
    // printf("%d-", strlen(keywords[i].name));
        if (strlen(keywords[i].name) == length) {
            if (strncmp(lexeme_start, keywords[i].name, length) == 0) {
                
                return keywords[i].type;
            }
        }
    }
    return IDENTIFIER;
}

int IsValidIdentifier(const char *c, bool start) {
    if (start) {
        if (isalpha(*c) || c == "_") {
            return 1;
        } else {
            return 0;
        }
    } else {
        if (isalpha(*c) || c == "_" || isdigit(*c)) {
            return 1;
        } else {
            return 0;
        }
    }
}

typedef struct {
    TokenType Type;
    char name[20];
} MapItem;

typedef enum {
    PRIMITIVE,
    ARRAY,
} TypeDef;


typedef struct Type Type;


struct Type {
    TypeDef type;

    union {
        TokenType primitive;

        struct {
            Type *elementType;
            size_t length;
        } array;
    };
};

MapItem map[] = {
    {IF, "IF"},
    {PRINT, "PRINT"},
    {INT, "INT"},
    {SEMICOLON, "SEMICOLON"},
    {LBRACE, "LBRACE"},
    {RBRACE, "RBRACE"},
    {LPAREN, "LPAREN"},
    {RPAREN, "RPAREN"},
    {EQUAL, "EQUAL"},
    {EQUAL_EQUAL, "EQUAL EQUAL"},
    {INT_LITERAL, "INT_LITERAL"},
    {IDENTIFIER, "IDENTIFIER"},
    {GE, "GE"},
    {LE, "LE"},
    {GREATER, "GREATER"},
    {LESS, "LESS"},
    {MULT, "MULT"},
    {DIV, "DIV"},
    {PLUS, "PLUS"},
    {MINUS, "MINUS"},
    {EOF_TOKEN, "EOF"},
    {FN, "FN"},
    {COMMA, "COMMA"},
    {BOOL, "BOOL"},
    {CHAR, "CHAR"},
    {QUOTE, "QUOTE"},
    {FALSETYPE, "FALSE"},
    {TRUETYPE, "TRUE"},
    {ELSE, "ELSE"},
    {CHAR_LITERAL, "CHAR_LITERAL"},
    {FLOAT, "FLOAT"},
    {FLOAT_LITERAL, "FLOAT_LITERAL"},
    {LBRACKET, "["},
    {RBRACKET, "]"}
};

MapItem ReturnMapItem(TokenType Type) {
    for (int i=0; i < 32; i++) {
        if (Type == map[i].Type) {
            return map[i];
        }
    }
    MapItem unknown = {Type, "UNKNOWN"};
    return unknown;
}

void print_tokens(TokenArray *tokenArray) {
    for (int i = 0; i < tokenArray->length;i++) {
        Token currentToken = tokenArray->tokens[i];
        MapItem returned_item = ReturnMapItem(currentToken.type);
        if (returned_item.name != "UNKNOWN") {
            printf("Line: %d |", currentToken.line);
            printf("Type: %s\n", returned_item.name);
        } else {
            printf("%s\n", "UNKNOWN");            
        }
    }
}


typedef struct Expr Expr;
typedef union ExprDef ExprDef;
typedef struct Statement Statement;
typedef union StatementDef StatementDef;
typedef struct StatementArray StatementArray;
typedef enum {
    INT_LIT,
    BIN_EXPR,
    UNARY_EXPR,
    VARIABLE,
    FUNC_CALL,
    BOOL_LIT,
    CHAR_LIT,
    FLOAT_LIT,
    ARRAY_ACCESS,
    ARRAY_LIT
} ExprType;

typedef enum {
    IF_STATEMENT,
    VARIABLE_DECLARATION_STATEMENT,
    PRINT_STATEMENT,
    VARIABLE_ASSIGNMENT_STATEMENT,
    WHILE_LOOP,
    FUNC_DECLARATION_STATEMENT,
    RETURN_STATEMENT,
    ARRAY_ASSIGNMENT_STATEMENT
} StatementType;

typedef struct {
    Type type;
    char *name;
    size_t length;
} Param;


typedef struct {
    Param *params;
    size_t length;
    size_t capacity;

} ParamArray;

typedef struct {
    Expr *value;
} CallParam;


typedef struct {
    CallParam *params;
    size_t length;
    size_t capacity;

} CallParamArray;





union ExprDef {
    struct {
        int value;
    } IntLiteral;
    struct {
        float value;
    } FloatLiteral;
    struct {
        Expr *left;
        Expr *right;
        TokenType operator;
    } BinaryExpr;
    struct {
        TokenType operator;
        Expr *value;
    } UnaryExpr;
    struct {
        char *name;
        size_t length;
    } Variable;
    struct {
        char *name;
        size_t length;
        CallParamArray params;

    } FunctionCall;
    struct {
        int boolean;
    } BooleanLiteral;
    struct {
        char character;
    } CharacterLiteral;
    struct {
        char *name;
        size_t length;
        Expr *index;
    } ArrayAccess;
    struct {
        Expr *arrayitems;
        size_t length;
    } ArrayLiteral;
};

struct Expr {
    ExprType type;
    ExprDef expression;
};

struct Statement {
    StatementType type;
    StatementDef *statement;
};

struct StatementArray {
    Statement *statements;
    size_t length;
    size_t capacity;
};

union StatementDef {
    struct {
        Expr *expression;
        StatementArray *body;
        StatementArray *elsebody;
    } IfStatement;
    struct {
        Expr *expression;
    } PrintStatement;
    struct {
        char *name;
        size_t length;
        Expr *value;
        Type var_type;
    } VariableDeclarationStatement;
    struct {
        char *name;
        size_t length;
        Expr *value;
    } VariableAssignmentStatement;
    struct {
        Expr *expression;
        StatementArray *body;
    } WhileLoop;
    struct {
        char *name;
        size_t length;
        Type returnType;
        ParamArray *ParamList;
        StatementArray *body;
    } FunctionDeclarationStatement;
    struct {
        Expr *expression;
    } ReturnStatement;
    struct {
        char *name;
        size_t length;
        Expr *index;
        Expr *value;
    } ArrayAssignmentStatement;
};




typedef struct {
    Statement *nodes;
    size_t length;
    size_t capacity;

} ASTArray;



typedef struct {
    TokenArray *tokens;
    size_t pos;
} Parser;

int ParserAdvance(Parser *, Token *);
int ParserPeek(Parser *, Token *);
int ParserConsume(Parser *, TokenType , Token *);
int TypeComparisonAny(TokenType, TokenType [], size_t);
int TokenToInt(Token);
int ParserMult(Parser *, Expr *);
int ParserAdd(Parser *, Expr *);
int ParserComp(Parser *, Expr *);
int ParserUnary(Parser *, Expr *);
int ParserExpression(Parser *, Expr *);
void printAST(const Expr *);

int ParserPeek(Parser *parser, Token *result) {
    if (parser->pos < parser->tokens->length) {
        *result = parser->tokens->tokens[parser->pos];
        return 1;
    } else {
        return 0;
    }
}

int ParserAdvance(Parser *parser, Token *result) {
    Token current;
    if (ParserPeek(parser, &current)) {
        parser->pos++;
        if (result) {
            *result = current;
        }
        return 1;
    } else {
        return 0;
    }
}

int ParserConsume(Parser *parser, TokenType expected_type, Token *result) {
    Token current;
    if (ParserPeek(parser, &current)) {
        if (current.type == expected_type) {
            ParserAdvance(parser, result);
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

int TokenToInt(Token token) {
    int res = 0;
    for (size_t i =0; i < token.length;i++) {
        res = res * 10 + (token.lexeme_start[i] - '0');
    }
    return res;
}

float TokenToFloat(Token token) {
    float res = 0.0f;
    float decimal = 0.1f;
    bool after_decimal = false;

    for (size_t i = 0; i < token.length; i++) {
        char c = token.lexeme_start[i];

        if (c == '.') {
            after_decimal = true;
            continue;
        }

        int digit = c - '0';

        if (!after_decimal) {
            res = res * 10.0f + digit;
        } else {
            res += digit * decimal;
            decimal *= 0.1f;
        }
    }

    return res;
}

int ParserPrimary(Parser *parser, Expr *result) {
    Token current;
    if (!ParserPeek(parser, &current)) {
        return 0;
    }
    if (current.type == INT_LITERAL) {
        ParserAdvance(parser, &current);
        result->type = INT_LIT;
        result->expression.IntLiteral.value = TokenToInt(current);
        return 1;
    }

    if (current.type == FLOAT_LITERAL) {
        ParserAdvance(parser, &current);
        result->type = FLOAT_LIT;
        result->expression.FloatLiteral.value = TokenToFloat(current);
        return 1;

    }
    
    if (current.type == QUOTE) {
        printf("IN CHAR DECLARATION");
            ParserAdvance(parser, &current);
            ParserAdvance(parser, &current);
            result->type = CHAR_LIT;
            result->expression.CharacterLiteral.character = *current.lexeme_start;
            if (!ParserConsume(parser, QUOTE, &current)) {
                return 0;
            }
            return 1;

        } 

    if (current.type == TRUETYPE || current.type == FALSETYPE) {
        ParserAdvance(parser, &current);
        result->type = BOOL_LIT;
        result->expression.BooleanLiteral.boolean = current.type == TRUETYPE ? 1 : 0;
        return 1;
    }
    if (current.type == LPAREN) {
        ParserAdvance(parser, &current);
        if (!ParserExpression(parser, result)) {
            return 0;
        }
        if (!ParserConsume(parser, RPAREN, &current)) {
            return 0;
        }
        return 1;
    }
    if (current.type == LBRACKET) {
        ParserAdvance(parser, &current);
        Expr *temp = malloc(sizeof(Expr) * 100);
        size_t i = 0;
        result->type = ARRAY_LIT;
        while (!ParserConsume(parser, RBRACKET, &current)) {
            Expr tempor;
            if (!ParserExpression(parser, &tempor)) {
                return 0;
            }
            Token peek;
            if (!ParserPeek(parser, &peek)) {
                return 0;
            }
            if (peek.type == COMMA) {
                ParserConsume(parser, COMMA, &current);
            }
            temp[i] = tempor;
            i++;
        }
        result->expression.ArrayLiteral.arrayitems = temp;
        result->expression.ArrayLiteral.length = i;
        return 1;
    }
    if (current.type == IDENTIFIER) {
        ParserAdvance(parser, &current);
        
        Token peek;
        if (!ParserPeek(parser, &peek)) {
            return 0;
        }

        if (peek.type == LPAREN) {
            printf(
                "current='%.*s' type=%d\n",
                (int)current.length,
                current.lexeme_start,
                current.type
            );

            printf(
                "peek='%.*s' type=%d pos=%zu\n",
                (int)peek.length,
                peek.lexeme_start,
                peek.type,
                parser->pos
            );
            result->type = FUNC_CALL; // Placeholder for variable handling
            result->expression.FunctionCall.name = current.lexeme_start;
            result->expression.FunctionCall.length = current.length;
            ParserAdvance(parser, &current);

            CallParamArray params;
            params.params  = malloc(sizeof(CallParam) * CAPACITY); 
            params.capacity = 100;
            params.length = 0;
            Token peek;
            if (!ParserPeek(parser, &peek)) {
                return 0;
            }
            printf("current = %d\n", current.type);
            printf("peek = %d\n", peek.type);
            if (!(peek.type == RPAREN)) {
                while (1) {
                    if (!ParserPeek(parser, &peek)) {return 0;}
                    CallParam param;
                    Expr *value = malloc(sizeof(Expr));
                    if (!ParserExpression(parser, value)) {
                        return 0;
                    }
                    param.value = value;
                    params.params[params.length] = param;
                    params.length++;
                    if (!ParserPeek(parser, &peek)) {return 0;}
                    if (!TypeComparisonAny(peek.type, (TokenType[]){COMMA}, 1)) {
                        if (!TypeComparisonAny(peek.type, (TokenType[]){RPAREN}, 1)) {
                            return 0;
                        } else {
                            if (!ParserConsume(parser, RPAREN, &current)) {
                                return 0;
                            }
                            break;
                        }
                    } else {
                        if (!ParserAdvance(parser, &current)) {
                            return 0;
                        }
                    }
                }
            } else {
                if (!ParserConsume(parser, RPAREN, &current)) {
                    return 0;
                }
            }
            result->expression.FunctionCall.params = params;
            return 1;

        } else if (peek.type == LBRACKET) {
            result->type = ARRAY_ACCESS; // Placeholder for variable handling
            result->expression.ArrayAccess.name = current.lexeme_start;
            result->expression.ArrayAccess.length = current.length;
            if (!ParserConsume(parser, LBRACKET, &current)) {
                return 0;
            }
            result->expression.ArrayAccess.index = malloc(sizeof(Expr));
            ParserExpression(parser, result->expression.ArrayAccess.index);
            if (!ParserConsume(parser, RBRACKET, &current)) {
                return 0;
            }
            return 1;
        
        } else {
            result->type = VARIABLE; // Placeholder for variable handling
            result->expression.Variable.name = current.lexeme_start; // Placeholder for variable name assignment
            result->expression.Variable.length = current.length; // Placeholder for variable length assignment
            return 1;
        }

    }
    
    return 0;
}

int ParserComp(Parser *parser, Expr *result) {
    Expr left; 
    printf("Reached ParserComp\n");
    ParserAdd(parser, &left);
    printf("Finished parsing left\n");
    Token current;
    ParserPeek(parser, &current);
    printf("Got current\n");
    TokenType validTokens[] = {EQUAL_EQUAL, GREATER, LESS, GE, LE};
    while (TypeComparisonAny(current.type, validTokens, 5)) {
        printf("===In loop=== \n");
        if (ParserPeek(parser, &current)) {
            Token op;
            int success = ParserAdvance(parser, &op);
            Expr right;
            ParserAdd(parser, &right);
            Expr *right_ptr = malloc(sizeof *right_ptr);
            Expr *left_ptr = malloc(sizeof *left_ptr);

            if (left_ptr == NULL || right_ptr == NULL) {
                free(left_ptr);
                free(right_ptr);
                return 0;
            }

            *left_ptr = left;
            *right_ptr = right;

            Expr binary_expr;
            binary_expr.type = BIN_EXPR;
            binary_expr.expression.BinaryExpr.left = left_ptr;
            binary_expr.expression.BinaryExpr.right = right_ptr;
            binary_expr.expression.BinaryExpr.operator = op.type;

            left = binary_expr;
        } else {
            break;
        }

        if (!ParserPeek(parser, &current)) {
            break;
        }
    }
    printf("FINISHED \n");
    *result = left;
    return 1;

}   

int ParserAdd(Parser *parser, Expr *result) {
    Expr left; 
    printf("Reached ParserAdd\n");
    ParserMult(parser, &left);
    printf("Finished parsing left\n");
    Token current;
    ParserPeek(parser, &current);
    printf("Got current\n");
    TokenType validTokens[] = {PLUS, MINUS};
    while (TypeComparisonAny(current.type, validTokens, 2)) {
        printf("===In loop=== \n");
        if (ParserPeek(parser, &current)) {
            Token op;
            int success = ParserAdvance(parser, &op);
            Expr right;
            ParserMult(parser, &right);
            Expr *right_ptr = malloc(sizeof *right_ptr);
            Expr *left_ptr = malloc(sizeof *left_ptr);

            if (left_ptr == NULL || right_ptr == NULL) {
                free(left_ptr);
                free(right_ptr);
                return 0;
            }

            *left_ptr = left;
            *right_ptr = right;

            Expr binary_expr;
            binary_expr.type = BIN_EXPR;
            binary_expr.expression.BinaryExpr.left = left_ptr;
            binary_expr.expression.BinaryExpr.right = right_ptr;
            binary_expr.expression.BinaryExpr.operator = op.type;

            left = binary_expr;
        } else {
            break;
        }

        if (!ParserPeek(parser, &current)) {
            break;
        }
    }
    printf("FINISHED \n");
    *result = left;
    return 1;

}   



int ParserMult(Parser *parser, Expr *result) {
    Expr left; 
    printf("Reached ParserMult\n");
    ParserUnary(parser, &left);
    printf("Finished parsing left\n");
    Token current;
    ParserPeek(parser, &current);
    printf("Got current\n");
    TokenType validTokens[] = {MULT, DIV};
    while (TypeComparisonAny(current.type, validTokens, 2)) {
        printf("===In loop=== \n");
        if (ParserPeek(parser, &current)) {
            Token op;
            int success = ParserAdvance(parser, &op);
            Expr right;
            ParserUnary(parser, &right);
            Expr *right_ptr = malloc(sizeof *right_ptr);
            Expr *left_ptr = malloc(sizeof *left_ptr);

            if (left_ptr == NULL || right_ptr == NULL) {
                free(left_ptr);
                free(right_ptr);
                return 0;
            }

            *left_ptr = left;
            *right_ptr = right;

            Expr binary_expr;
            binary_expr.type = BIN_EXPR;
            binary_expr.expression.BinaryExpr.left = left_ptr;
            binary_expr.expression.BinaryExpr.right = right_ptr;
            binary_expr.expression.BinaryExpr.operator = op.type;

            left = binary_expr;
        } else {
            break;
        }

        if (!ParserPeek(parser, &current)) {
            break;
        }
    }
    printf("FINISHED \n");
    *result = left;
    return 1;

}   


int ParserUnary(Parser *parser, Expr *result) {
    // Check for unary operators
    // If found, parse the operand and create a unary expression node
    // If not found, call ParserPrimary to parse a primary expression
    printf("Reached ParserUnary\n");
    Token current;
    ParserPeek(parser, &current);
    TokenType validTokens[] = {MINUS};
    if (TypeComparisonAny(current.type, validTokens, 1)) {
        Token op;
        int flag = 0;
        while (TypeComparisonAny(current.type, validTokens, 1)) {
            ParserAdvance(parser, &op);
            flag = flag == 0 ? 1 : 0; // Toggle flag for unary minus
            ParserPeek(parser, &current);
        }
        Token value;
        if (ParserPrimary(parser, result)) {
            if (flag) { // If there was an odd number of unary minuses
                Expr *value_ptr = malloc(sizeof *value_ptr);
                if (value_ptr == NULL) {
                    return 0;
                }
                *value_ptr = *result;

                Expr unary_expr;
                unary_expr.type = UNARY_EXPR;
                unary_expr.expression.UnaryExpr.operator = MINUS;
                unary_expr.expression.UnaryExpr.value = value_ptr;

                *result = unary_expr;
            }
            return 1;
        } else {
            return 0; // Failed to parse primary after unary operator
        }

    } else {
        return ParserPrimary(parser, result);
    }
}   


int TypeComparisonAny(TokenType input, TokenType output[], size_t length_output) {
    for (int i = 0; i < length_output; ++i) {
        if (input == output[i]) {
            printf("Success!\n");
            return 1;
        }
    }
    printf("Failure!\n");
    return 0;
}

int ParserExpression(Parser *parser, Expr *result) {
    return ParserComp(parser, result);
}

int ParserStatement(Parser *parser, Statement *result) {
    Token peeked;
    if (!ParserPeek(parser, &peeked)) {
        return 0;
    }
    TokenType validTokens[] = {INT, CHAR, BOOL, FLOAT};
    if (TypeComparisonAny(peeked.type, validTokens, 4)) {

        Token current;
        ParserAdvance(parser, &current);
        TokenType declaredType = current.type;
        StatementDef *statement_def = malloc(sizeof(StatementDef));
        Token peek;
        if (!(ParserPeek(parser, &peek))) {
            return 0;
        }

        Type varType;

        if (peek.type != LBRACKET) {
            if (!ParserConsume(parser, IDENTIFIER, &current)) {
                return 0;
            }
            varType.primitive = peeked.type;
            varType.type = PRIMITIVE;
            statement_def->VariableDeclarationStatement.name = current.lexeme_start;
            statement_def->VariableDeclarationStatement.length = current.length;
            statement_def->VariableDeclarationStatement.var_type = varType;

            if (ParserConsume(parser, EQUAL, &current)) {
                Expr value_expr;
                if (ParserExpression(parser, &value_expr)) {
                    statement_def->VariableDeclarationStatement.value = malloc(sizeof(Expr));
                    *(statement_def->VariableDeclarationStatement.value) = value_expr;

                } else {
                    statement_def->VariableDeclarationStatement.value = NULL;

                }
            } else {
                statement_def->VariableDeclarationStatement.value = NULL;
            }
            if (!ParserConsume(parser, SEMICOLON, &current)) {
                return 0;
            }

            
            

            result->type = VARIABLE_DECLARATION_STATEMENT; // Placeholder for variable declaration type
            result->statement = statement_def;
        } else {
           varType.array.elementType = malloc(sizeof(Type));

            varType.array.elementType->type = PRIMITIVE;
            varType.array.elementType->primitive = declaredType;
            printf("ELEMENT TOKEN TYPE: %d\n",
       varType.array.elementType->primitive);
            ParserAdvance(parser, &current);
            Expr length;
            ParserExpression(parser, &length);
            varType.array.length = length.expression.IntLiteral.value;
            varType.type = ARRAY;

            if (!ParserConsume(parser, RBRACKET, &current)) {
                return 0;
            }
            if (!ParserConsume(parser, IDENTIFIER, &current)) {
                return 0;
            }
            
            statement_def->VariableDeclarationStatement.name = current.lexeme_start;
            statement_def->VariableDeclarationStatement.length = current.length;
            statement_def->VariableDeclarationStatement.var_type = varType;
            statement_def->VariableDeclarationStatement.value = NULL;
            
            if (ParserConsume(parser, EQUAL, &current)) {
                Expr value_expr;
                if (ParserExpression(parser, &value_expr)) {
                    statement_def->VariableDeclarationStatement.value = malloc(sizeof(Expr));
                    *(statement_def->VariableDeclarationStatement.value) = value_expr;

                } else {
                    statement_def->VariableDeclarationStatement.value = NULL;

                }
            } else {
                statement_def->VariableDeclarationStatement.value = NULL;
            }
            if (!ParserConsume(parser, SEMICOLON, &current)) {
                return 0;
            }
            
            result->type = VARIABLE_DECLARATION_STATEMENT; // Placeholder for variable declaration type
            result->statement = statement_def;
            
        }

        

        return 1;
    }
    if (peeked.type == ELF) {
        Token current;
        StatementDef *statement_def = malloc(sizeof(StatementDef));
        ParserAdvance(parser, &current);
        if (!ParserConsume(parser, LPAREN, &current)) {
            return 0;
        }
        statement_def->IfStatement.expression = malloc(sizeof(Expr));
        if (!ParserExpression(parser, statement_def->IfStatement.expression)) {
            return 0;
        }
        if (!ParserConsume(parser, RPAREN, &current)) {
            return 0;
        }
        if (!ParserConsume(parser, LBRACE, &current)) {
            return 0;
        }
        StatementArray body;
        body.capacity = 100; // Initial capacity, can be adjusted
        body.length = 0;
        body.statements = malloc(sizeof(Statement) * body.capacity);
        while (!ParserConsume(parser, RBRACE, &current)) {
            Statement body_stmt;
            if (!ParserStatement(parser, &body_stmt)) {
                return 0;
            }
            // Here you would typically add the body_stmt to a list of statements in the IfStatement
            body.statements[body.length] = body_stmt; // Assuming you have allocated enough space
            body.length++;
        }
        statement_def->IfStatement.body = malloc(sizeof(StatementArray));
        *(statement_def->IfStatement.body) = body;
        printf("GENERATED IF PART\n");

        Token peek;
        if (!ParserPeek(parser, &peek)) { return 0;}
        printf("START ELSE PART\n");
        if (peek.type == ELSE) {
            ParserAdvance(parser, &current);
            if (!ParserConsume(parser, LBRACE, &current)) {
                return 0;
            }
            StatementArray Elsebody;
            Elsebody.capacity = 100; // Initial capacity, can be adjusted
            Elsebody.length = 0;
            Elsebody.statements = malloc(sizeof(Statement) * Elsebody.capacity);
            while (!ParserConsume(parser, RBRACE, &current)) {
                Statement body_stmt;
                if (!ParserStatement(parser, &body_stmt)) {
                    return 0;
                }
                // Here you would typically add the body_stmt to a list of statements in the IfStatement
                Elsebody.statements[Elsebody.length] = body_stmt; // Assuming you have allocated enough space
                Elsebody.length++;
            }
            statement_def->IfStatement.elsebody = malloc(sizeof(StatementArray));
            *(statement_def->IfStatement.elsebody) = Elsebody;
        } else if (peek.type == ELF) {
            StatementArray Elsebody;
            Elsebody.capacity = 1; // Initial capacity, can be adjusted
            Elsebody.length = 1;
            Elsebody.statements = malloc(sizeof(Statement) * Elsebody.capacity);
            Statement temp;
            ParserStatement(parser, &temp);
            Elsebody.statements[0] = temp;
            statement_def->IfStatement.elsebody = malloc(sizeof(StatementArray));
            *(statement_def->IfStatement.elsebody) = Elsebody;

        } 
        
        else {
            statement_def->IfStatement.elsebody = NULL;
        }

        printf("GENERATED IF\n");
        result->type = IF_STATEMENT;
        result->statement = statement_def;
        return 1;

    }

    if (peeked.type == IF) {
        Token current;
        StatementDef *statement_def = malloc(sizeof(StatementDef));
        ParserAdvance(parser, &current);
        if (!ParserConsume(parser, LPAREN, &current)) {
            return 0;
        }
        statement_def->IfStatement.expression = malloc(sizeof(Expr));
        if (!ParserExpression(parser, statement_def->IfStatement.expression)) {
            return 0;
        }
        if (!ParserConsume(parser, RPAREN, &current)) {
            return 0;
        }
        if (!ParserConsume(parser, LBRACE, &current)) {
            return 0;
        }
        StatementArray body;
        body.capacity = 100; // Initial capacity, can be adjusted
        body.length = 0;
        body.statements = malloc(sizeof(Statement) * body.capacity);
        while (!ParserConsume(parser, RBRACE, &current)) {
            Statement body_stmt;
            if (!ParserStatement(parser, &body_stmt)) {
                return 0;
            }
            // Here you would typically add the body_stmt to a list of statements in the IfStatement
            body.statements[body.length] = body_stmt; // Assuming you have allocated enough space
            body.length++;
        }
        statement_def->IfStatement.body = malloc(sizeof(StatementArray));
        *(statement_def->IfStatement.body) = body;
        printf("GENERATED IF PART\n");

        Token peek;
        if (!ParserPeek(parser, &peek)) { return 0;}
        printf("START ELSE PART\n");
        if (peek.type == ELSE) {
            ParserAdvance(parser, &current);
            if (!ParserConsume(parser, LBRACE, &current)) {
                return 0;
            }
            StatementArray Elsebody;
            Elsebody.capacity = 100; // Initial capacity, can be adjusted
            Elsebody.length = 0;
            Elsebody.statements = malloc(sizeof(Statement) * Elsebody.capacity);
            while (!ParserConsume(parser, RBRACE, &current)) {
                Statement body_stmt;
                if (!ParserStatement(parser, &body_stmt)) {
                    return 0;
                }
                // Here you would typically add the body_stmt to a list of statements in the IfStatement
                Elsebody.statements[Elsebody.length] = body_stmt; // Assuming you have allocated enough space
                Elsebody.length++;
            }
            statement_def->IfStatement.elsebody = malloc(sizeof(StatementArray));
            *(statement_def->IfStatement.elsebody) = Elsebody;
        } else if (peek.type == ELF) {
            StatementArray Elsebody;
            Elsebody.capacity = 1; // Initial capacity, can be adjusted
            Elsebody.length = 1;
            Elsebody.statements = malloc(sizeof(Statement) * Elsebody.capacity);
            Statement temp;
            ParserStatement(parser, &temp);
            Elsebody.statements[0] = temp;
            statement_def->IfStatement.elsebody = malloc(sizeof(StatementArray));
            *(statement_def->IfStatement.elsebody) = Elsebody;

        } 
        
        else {
            statement_def->IfStatement.elsebody = NULL;
        }

        printf("GENERATED IF\n");
        result->type = IF_STATEMENT;
        result->statement = statement_def;
        return 1;

    }

    if (peeked.type == WHILE) {
        Token current;
        StatementDef *statement_def = malloc(sizeof(StatementDef));
        ParserAdvance(parser, &current);
        if (!ParserConsume(parser, LPAREN, &current)) {
            return 0;
        }
        statement_def->WhileLoop.expression = malloc(sizeof(Expr));
        if (!ParserExpression(parser, statement_def->WhileLoop.expression)) {
            return 0;
        }
        if (!ParserConsume(parser, RPAREN, &current)) {
            return 0;
        }
        if (!ParserConsume(parser, LBRACE, &current)) {
            return 0;
        }
        StatementArray body;
        body.capacity = 100; // Initial capacity, can be adjusted
        body.length = 0;
        body.statements = malloc(sizeof(Statement) * body.capacity);
        while (!ParserConsume(parser, RBRACE, &current)) {
            Statement body_stmt;
            if (!ParserStatement(parser, &body_stmt)) {
                return 0;
            }
            // Here you would typically add the body_stmt to a list of statements in the IfStatement
            body.statements[body.length] = body_stmt; // Assuming you have allocated enough space
            body.length++;
        }
        statement_def->WhileLoop.body = malloc(sizeof(StatementArray));
        *(statement_def->WhileLoop.body) = body;
        result->type = WHILE_LOOP;
        result->statement = statement_def;
        return 1;
    }

    if (peeked.type == PRINT) {
        Token current;
        StatementDef *statement_def = malloc(sizeof(StatementDef));
        ParserAdvance(parser, &current);
        if (!ParserConsume(parser, LPAREN, &current)) {
            return 0;
        }
        statement_def->PrintStatement.expression = malloc(sizeof(Expr));
        if (!ParserExpression(parser, statement_def->PrintStatement.expression)) {
            return 0;
        }
        if (!ParserConsume(parser, RPAREN, &current)) {
            return 0;
        }
        if (!ParserConsume(parser, SEMICOLON, &current)) {
            return 0;
        }
        result->type = PRINT_STATEMENT; // Placeholder for print statement type
        result->statement = statement_def;
        return 1;
    }

    if (peeked.type == IDENTIFIER) {
        Token current;
        StatementDef *statement_def = malloc(sizeof(StatementDef));
        ParserAdvance(parser, &current);
        Token peek;
        if (!ParserPeek(parser, &peek)) {
            return 0;
        }
        printf("%d\n", current.type);
        printf("%d\n", peek.type);
        if (peek.type != LBRACKET) {
            statement_def->VariableAssignmentStatement.name = current.lexeme_start;
            statement_def->VariableAssignmentStatement.length = current.length;

            if (!ParserConsume(parser, EQUAL, &current)) {
                return 0;
            }

            statement_def->VariableAssignmentStatement.value = malloc(sizeof(Expr));
            if (!ParserExpression(parser, statement_def->VariableAssignmentStatement.value)) {
                return 0;
            }

            if (!ParserConsume(parser, SEMICOLON, &current)) {
                return 0;
            }

            result->type = VARIABLE_ASSIGNMENT_STATEMENT; // Placeholder for variable assignment type
            result->statement = statement_def;

            return 1;
        } else {
            statement_def->ArrayAssignmentStatement.name = current.lexeme_start;
            statement_def->ArrayAssignmentStatement.length = current.length;
            if (!ParserConsume(parser, LBRACKET, &current)) {
                return 0;
            }
            
            statement_def->ArrayAssignmentStatement.index = malloc(sizeof(Expr));
            if (!ParserExpression(parser, statement_def->ArrayAssignmentStatement.index)) {
                return 0;
            }
            if (!ParserConsume(parser, RBRACKET, &current)) {
                return 0;
            }
            
            if (!ParserConsume(parser, EQUAL, &current)) {
                return 0;
            }
            
            statement_def->ArrayAssignmentStatement.value = malloc(sizeof(Expr));
            if (!ParserExpression(parser, statement_def->ArrayAssignmentStatement.value)) {
                return 0;
            }

            if (!ParserConsume(parser, SEMICOLON, &current)) {
                return 0;
            }

            result->type = ARRAY_ASSIGNMENT_STATEMENT; // Placeholder for variable assignment type
            result->statement = statement_def;
        }
        
    }

    if (peeked.type == FN) {
        Token current;
        printf("PARSER POS: %d\n", parser->pos);
        ParserAdvance(parser, &current);
        printf("PARSER POS: %d\n", parser->pos);
        StatementDef *statement_def = malloc(sizeof(StatementDef));
        statement_def->FunctionDeclarationStatement.ParamList = malloc(sizeof(ParamArray));
        ParserAdvance(parser, &current);
        printf("PARSER POS: %d\n", parser->pos);
        TokenType validTokens[] = {INT, CHAR, BOOL, FLOAT};
        printf("SUCCESSFULLY GOT PAST FIRST 2 ADVANCES!\n");
        if (!TypeComparisonAny(current.type, validTokens, 4)) {
            return 0;
        }
        printf("PARSER POS: %d\n", parser->pos);
        printf("SUCCESSFULLY GOT PAST FIRST 3 ADVANCES!\n");
        statement_def->FunctionDeclarationStatement.returnType = (Type){.primitive= current.type, .type = PRIMITIVE};
        if (!ParserConsume(parser, IDENTIFIER, &current)) {
            return 0;
        }
        printf("SUCCESSFULLY GOT PAST FIRST 4 ADVANCES!\n");
        statement_def->FunctionDeclarationStatement.name = current.lexeme_start;
        statement_def->FunctionDeclarationStatement.length = current.length;

        if (!ParserConsume(parser, LPAREN, &current)) {
            return 0;
        }
        printf("SUCCESSFULLY GOT PAST FIRST 5 ADVANCES!\n");
        ParamArray params;
        params.params  = malloc(sizeof(Param) * CAPACITY); 
        params.capacity = 100;
        params.length = 0;
        Token peek;
        if (!ParserPeek(parser, &peek)) {
            return 0;
        }
        if (!(peek.type == RPAREN)) {
            while (1) {
                printf("PARAM LOOP START: pos=%zu\n", parser->pos);
                if (!ParserPeek(parser, &peek)) {return 0;}
                
                Param param;
                if (!TypeComparisonAny(peek.type, validTokens, 4)) {
                    return 0;
                }
                Token type;
                ParserAdvance(parser, &type);
                
                param.type = (Type){.primitive=type.type};
                
                if (!ParserPeek(parser, &peek)) {return 0;}
                if (peek.type == LBRACKET) {
                    param.type.type = ARRAY;
                    param.type.array.elementType = malloc(sizeof(Type));
                    param.type.array.elementType->type = PRIMITIVE;
                    param.type.array.elementType->primitive = type.type;
                    ParserAdvance(parser, &current);
                    Expr length;
                    ParserExpression(parser, &length);
                    param.type.array.length = length.expression.IntLiteral.value;

                    if (!ParserConsume(parser, RBRACKET, &current)) {
                        return 0;
                    }
                    
                } else {
                    param.type.type = PRIMITIVE;
                    param.type.primitive = type.type;

                }
                if (!ParserConsume(parser, IDENTIFIER, &current)) {
                    return 0;
                }
                param.name = current.lexeme_start;
                param.length = current.length;
                params.params[params.length] = param;
                params.length++;
                printf(
                    "PARSED PARAM: '%.*s', pos=%zu\n",
                    (int)param.length,
                    param.name,
                    parser->pos
                );

                if (!ParserPeek(parser, &peek)) {return 0;}
                if (!TypeComparisonAny(peek.type, (TokenType[]){COMMA}, 1)) {
                    if (!TypeComparisonAny(peek.type, (TokenType[]){RPAREN}, 1)) {
                        return 0;
                    } else {
                        if (!ParserConsume(parser, RPAREN, &current)) {
                            return 0;
                        }
                        break;
                    }
                } else {
                    if (!ParserAdvance(parser, &current)) {
                        return 0;
                    }
                }
            }
        } else {
            ParserAdvance(parser, &current);
        }
        printf("SUCCESSFULLY GOT PAST FIRST 6 ADVANCES!\n");
        if (!ParserConsume(parser, LBRACE, &current)) {
            return 0;
        }
        printf("SUCCESSFULLY GOT PAST FIRST 7 ADVANCES!\n");
        *statement_def->FunctionDeclarationStatement.ParamList = params;
        printf("SUCCESSFULLY GOT PAST FIRST 7 ADVANCES!\n");
        
        StatementArray body;
        body.capacity = 100; // Initial capacity, can be adjusted
        body.length = 0;
        body.statements = malloc(sizeof(Statement) * body.capacity);
        while (!ParserConsume(parser, RBRACE, &current)) {
            Statement body_stmt;
            if (!ParserStatement(parser, &body_stmt)) {
                return 0;
            }
            // Here you would typically add the body_stmt to a list of statements in the IfStatement
            body.statements[body.length] = body_stmt; // Assuming you have allocated enough space
            body.length++;
        }
        statement_def->FunctionDeclarationStatement.body = malloc(sizeof(StatementArray));
        *(statement_def->FunctionDeclarationStatement.body) = body;


        result->type = FUNC_DECLARATION_STATEMENT; // Placeholder for variable assignment type
        result->statement = statement_def;

    }

    if (peeked.type == RETURN) {
        Token current;
        StatementDef *statement_def = malloc(sizeof(StatementDef));
        ParserAdvance(parser, &current);
        statement_def->ReturnStatement.expression= malloc(sizeof(Expr));
        if (!ParserExpression(parser, statement_def->ReturnStatement.expression)) {
            return 0;
        }
        if (!ParserConsume(parser, SEMICOLON, &current)) {
            return 0;
        }
        result->type = RETURN_STATEMENT; // Placeholder for return statement type
        result->statement = statement_def;
        return 1;
    }
}

int ParserLoop(TokenArray *tokenstream, ASTArray *result) {
    Parser parser;
    parser.pos = 0;
    parser.tokens = tokenstream;
    size_t num_of_parsed = 0;
    Token current;
    while (ParserPeek(&parser, &current)) {
        printf(
            "LOOP: pos=%zu token='%.*s' type=%d\n",
            parser.pos,
            (int)current.length,
            current.lexeme_start,
            current.type
        );
        if (current.type == EOF_TOKEN) {
            break;
        }
        printf("\n NEXT ITERATION\n");
        MapItem returned_item = ReturnMapItem(current.type);
        printf("CURRENT TOKEN: %s\n", returned_item.name);
        Statement temp_result;

        int success = ParserStatement(&parser, &temp_result);

        if (success) {
            result->nodes[num_of_parsed] = temp_result;
        } else {
            return 0;
        }
        printf("ParserStatement success: %d\n", success);
        num_of_parsed++;
    }
    result->length = num_of_parsed;
}


/*
BACKEND OF THE COMPILER:
Using LLVM.
Structure should use a 'Generate Statement' array.
*/


LLVMTypeRef GetType(Type type, LLVMContextRef context) {
    if (type.type == PRIMITIVE) {
        switch (type.primitive) {
            case INT:
            return LLVMInt32TypeInContext(context);
            case BOOL:
            return LLVMInt1TypeInContext(context);
            case CHAR:
            return LLVMInt8TypeInContext(context);
            case FLOAT:
            return LLVMFloatTypeInContext(context);
        }
    } else if (type.type == ARRAY) {
        return GetType(*type.array.elementType, context);
    }
}


typedef struct {
    char *name;
    LLVMValueRef function;
    Type type;
    ParamArray *params;
} FunctionStorageIndicator;


typedef struct {
    FunctionStorageIndicator *arr;
    size_t length;
    size_t capacity;
} FunctionStorageArr;

typedef struct {
    char *name;
    LLVMValueRef storageLocation;
    Type type;
} VariableStorageIndicator;


typedef struct {
    VariableStorageIndicator *arr;
    size_t length;
    size_t capacity;
} VariableStorageArr;

typedef struct Scope Scope;
typedef struct Codegen Codegen;
struct Scope{
    VariableStorageArr varStorage;
    Scope *parent;
};


struct Codegen {
    LLVMContextRef context;
    LLVMModuleRef module;
    LLVMBuilderRef builder;
    LLVMValueRef currentFunc;
    Scope *CurrentScope;
    FunctionStorageArr *FunctionArray;
};






int AddToStorage(Scope *storage, char *name, LLVMValueRef storageLocation, Type type) {
    if (storage->varStorage.length < storage->varStorage.capacity) {
        VariableStorageIndicator new;
        new.name = malloc(sizeof(char) * strlen(name) + 1);
        strcpy(new.name, name);
        new.storageLocation = storageLocation;
        new.type = type;
        storage->varStorage.arr[storage->varStorage.length] = new;
        storage->varStorage.length++;
        printf("SUCCESS STORAGE\n");
        return 1;
    }
}

VariableStorageIndicator GetAtStorage(Scope *storage, char *name) {
    // Linear search through storage. if we encounter one with name name, then return the variablestorage indicator currently on.
    printf("IN ACCESS\n");
    
    for (size_t i = 0; i < storage->varStorage.length; i++) {
        printf("%c\n", name);
        if (!strcmp(storage->varStorage.arr[i].name, name)) {
            printf("SUCCESS ACCESS\n");
            return storage->varStorage.arr[i];
        }
           
        
    }
     if (storage->parent != NULL) {
        return GetAtStorage(storage->parent, name);
    }
}

int AddToStorageFunc(FunctionStorageArr *storage, char *name, LLVMValueRef function, Type type, ParamArray *params) {
    if (storage->length < storage->capacity) {
        FunctionStorageIndicator new;
        new.name = malloc(sizeof(char) * strlen(name) + 1);
        strcpy(new.name, name);
        new.function = function;
        new.type = type;
        new.params = params;
        printf("STORING FUNCTION PARAMS: %zu\n", params->length);

        for (size_t i = 0; i < params->length; i++) {
            printf(
                "PARAM %zu KIND = %d, ARRAY = %d\n",
                i,
                params->params[i].type.type,
                ARRAY
            );
        }
        storage->arr[storage->length] = new;
        storage->length++;
        printf("SUCCESS FUNC STORAGE\n");
        return 1;
    }
}

FunctionStorageIndicator GetAtStorageFunc(FunctionStorageArr *storage, char *name) {
    // Linear search through storage. if we encounter one with name name, then return the variablestorage indicator currently on.
    printf("IN ACCESS\n");
    
    for (size_t i = 0; i < storage->length; i++) {
        printf("%c\n", name);
        if (!strcmp(storage->arr[i].name, name)) {
            printf("SUCCESS ACCESS\n");
            return storage->arr[i];
        }   
    }
}

Type GetExpressionType(Codegen *codegen, Expr expression) {
    switch (expression.type) {
        case INT_LIT: {
            return (Type){.type=PRIMITIVE, .primitive=INT};
        }
        case FLOAT_LIT: {
            return (Type){.type=PRIMITIVE, .primitive=FLOAT};
        }
        case CHAR_LIT: {
            return (Type){.type=PRIMITIVE, .primitive=CHAR};
        }
        case BOOL_LIT: {
            return (Type){.type=PRIMITIVE, .primitive=BOOL};
        }
        case BIN_EXPR: {
            Type leftType = GetExpressionType(codegen, *expression.expression.BinaryExpr.left);
            Type rightType = GetExpressionType(codegen, *expression.expression.BinaryExpr.right);

            TokenType leftTypePrim = leftType.primitive; 
            TokenType rightTypePrim = rightType.primitive; 
            switch (expression.expression.BinaryExpr.operator) {
                case PLUS:
                case MINUS:
                case MULT:
                case DIV: {
                    if (leftTypePrim == rightTypePrim) {
                        return leftType;
                    } else if ((leftTypePrim == INT && rightTypePrim == FLOAT) || (leftTypePrim == FLOAT && rightTypePrim == INT)) {
                        return (Type){.type=PRIMITIVE, .primitive=FLOAT};
                    } else {
                        return leftType; //Will throw error in the future.
                    }
                }
                case EQUAL_EQUAL:
                case GE:
                case GREATER:
                case LE:
                case LESS: {
                    return (Type){.type=PRIMITIVE, .primitive=BOOL};
                }
            }   

            
        }
        case VARIABLE: {
            size_t length = expression.expression.Variable.length;
            char *namePointer = expression.expression.Variable.name;
            char name[length + 1];
            memcpy(name, namePointer, length);
            name[length] = '\0';
            return GetAtStorage(codegen->CurrentScope, name).type;
        }
        case FUNC_CALL: {
            size_t length = expression.expression.FunctionCall.length;
            char *namePointer = expression.expression.FunctionCall.name;
            char name[length + 1];
            memcpy(name, namePointer, length);
            name[length] = '\0';
            return GetAtStorageFunc(codegen->FunctionArray, name).type;
        }
        case ARRAY_ACCESS: {
            size_t length =
                expression.expression.ArrayAccess.length;

            char *namePointer =
                expression.expression.ArrayAccess.name;

            char name[length + 1];

            memcpy(name, namePointer, length);
            name[length] = '\0';

            Type arrayType =
                GetAtStorage(
                codegen->CurrentScope,
                name
                ).type;

            return *arrayType.array.elementType;
        }
    }
}

LLVMValueRef PerformBinaryExpression(LLVMBuilderRef builder, Expr expression, LLVMValueRef left, LLVMValueRef right, TokenType type) {

    TokenType operator = expression.expression.BinaryExpr.operator;
    switch (operator) {
        case PLUS: {
            if (type == FLOAT) {
                return LLVMBuildFAdd(builder, left, right, "");
            } else {
                return LLVMBuildAdd(builder, left, right, "");
            }
        }
        case MINUS: {
            if (type == FLOAT) {
                return LLVMBuildFSub(builder, left, right, "");
            } else {
                return LLVMBuildSub(builder, left, right, "");
            }
        }
        case MULT: {
            if (type == FLOAT) {
                return LLVMBuildFMul(builder, left, right, "");
            } else {
                return LLVMBuildMul(builder, left, right, "");
            }
        }
        case DIV: {
            if (type == FLOAT) {
                return LLVMBuildFDiv(builder, left, right, "");
            } else {
                return LLVMBuildUDiv(builder, left, right, "");
            }
        }
        case EQUAL_EQUAL: {
            if (type == FLOAT) {
                return LLVMBuildFCmp(builder, LLVMRealOEQ, left, right, "");
            } else {
                return LLVMBuildICmp(builder, LLVMIntEQ, left, right, "");
            }
            
        }
        case GREATER: {
            if (type == FLOAT) {
                return LLVMBuildFCmp(builder, LLVMRealUGT, left, right, "");
            } else {
                return LLVMBuildICmp(builder, LLVMIntUGT, left, right, "");
            }
        }
        case GE: {
            if (type == FLOAT) {
                return LLVMBuildFCmp(builder, LLVMRealUGE, left, right, "");
            } else {
                return LLVMBuildICmp(builder, LLVMIntUGE, left, right, "");
            }
        }
        case LESS: {
            if (type == FLOAT) {
                return LLVMBuildFCmp(builder, LLVMRealULT, left, right, "");
            } else {
                return LLVMBuildICmp(builder, LLVMIntULT, left, right, "");
            }
        }
        case LE: {
            if (type == FLOAT) {
                return LLVMBuildFCmp(builder, LLVMRealULE, left, right, "");
            } else {
                return LLVMBuildICmp(builder, LLVMIntULE, left, right, "");
            }
        }
    }
}


LLVMValueRef GenerateExpression(Codegen *codegen, Expr expression, Type *ExpectedType) {
    LLVMValueRef main = LLVMGetNamedFunction(codegen->module, "main");
    LLVMBasicBlockRef entry = LLVMGetEntryBasicBlock(main);
    switch (expression.type) {
        case INT_LIT: {
        LLVMValueRef temp = LLVMConstInt(LLVMInt32TypeInContext(codegen->context), expression.expression.IntLiteral.value, 0);
        return temp;
        }
        case BOOL_LIT: {
            LLVMValueRef temp = LLVMConstInt(LLVMInt1TypeInContext(codegen->context), expression.expression.BooleanLiteral.boolean, 0);
            return temp;
        }
        case CHAR_LIT: {
            LLVMValueRef temp = LLVMConstInt(LLVMInt8TypeInContext(codegen->context), expression.expression.CharacterLiteral.character, 0);
            return temp;
        }
        case FLOAT_LIT: {
            LLVMValueRef temp = LLVMConstReal(LLVMFloatTypeInContext(codegen->context), expression.expression.FloatLiteral.value);
            return temp;
        }
        case VARIABLE: {
            size_t length = expression.expression.Variable.length;
            char *namePointer = expression.expression.Variable.name;
            char name[length + 1];
            memcpy(name, namePointer, length);
            name[length] = '\0';
            printf("PAST NAME\n");
            LLVMValueRef storageLoc = GetAtStorage(codegen->CurrentScope, name).storageLocation;
            if (ExpectedType != NULL && ExpectedType->type == ARRAY) {
                return storageLoc;
            }

            return LLVMBuildLoad2(
                codegen->builder,
                LLVMGetAllocatedType(storageLoc),
                storageLoc,
                name
            );
        }
        case BIN_EXPR: {
            printf("IN BINARY\n");
            Expr left = *expression.expression.BinaryExpr.left;
            Expr right = *expression.expression.BinaryExpr.right;
            LLVMValueRef leftVal = GenerateExpression(codegen, left, NULL);
            LLVMValueRef rightVal = GenerateExpression(codegen, right, NULL);
            Type leftType = GetExpressionType(codegen, left);
            Type rightType = GetExpressionType(codegen, right);
            if (rightType.primitive == FLOAT && leftType.primitive == INT) {
                leftVal = LLVMBuildUIToFP(codegen->builder, leftVal, LLVMFloatTypeInContext(codegen->context), "");
                leftType = (Type){.type=PRIMITIVE, .primitive=FLOAT};
            }
            if (rightType.primitive == INT && leftType.primitive == FLOAT) {
                rightVal = LLVMBuildUIToFP(codegen->builder, rightVal, LLVMFloatTypeInContext(codegen->context), "");
                rightType = (Type){.type=PRIMITIVE, .primitive=FLOAT};
            }

            return PerformBinaryExpression(codegen->builder, expression, leftVal, rightVal, leftType.primitive);

        }
        case FUNC_CALL: {
            printf("GOT TO FUNC CALL \n");
            size_t length = expression.expression.FunctionCall.length;
            char *namePointer = expression.expression.FunctionCall.name;
            char name[length + 1];
            memcpy(name, namePointer, length);
            name[length] = '\0';
            LLVMValueRef func = LLVMGetNamedFunction(codegen->module, name);
            LLVMTypeRef funcType = LLVMGlobalGetValueType(func);
            FunctionStorageIndicator funcStoragePointer = GetAtStorageFunc(codegen->FunctionArray, name);
            printf("GOT PAST NAME \n");
            size_t paramslength = expression.expression.FunctionCall.params.length;
            LLVMValueRef *argArr = malloc(sizeof(LLVMValueRef) * paramslength);
            for (size_t i = 0; i < paramslength; i++) {
                printf("IN LOOP \n");
                Type *temporary = NULL;

                printf("PARAM %zu TYPE KIND = %d, ARRAY = %d\n",
    i,
    funcStoragePointer.params->params[i].type.type,
    ARRAY
);

                if (funcStoragePointer.params->params[i].type.type == ARRAY) {
                    temporary = &funcStoragePointer.params->params[i].type;
                    
                    printf("SET TEMPORARY \n");
                }
                printf("PAST TEMPORARY \n");
                LLVMValueRef temp = GenerateExpression(codegen, *expression.expression.FunctionCall.params.params[i].value, temporary);
                if (funcStoragePointer.params->params[i].type.type == ARRAY) {
                    LLVMTypeRef arrayType = LLVMArrayType2(GetType(funcStoragePointer.params->params[i].type, codegen->context), funcStoragePointer.params->params[i].type.array.length);
                    LLVMValueRef array = LLVMBuildLoad2(codegen->builder, arrayType, temp, name);
                    argArr[i] = array;
                } else {
                    argArr[i] = temp;
                }
                
                
            }
            return LLVMBuildCall2(codegen->builder, funcType, func, argArr, paramslength, name);
        }
    
        case ARRAY_ACCESS: {
            char name[expression.expression.ArrayAccess.length + 1];
            memcpy(name,expression.expression.ArrayAccess.name, expression.expression.ArrayAccess.length);
            name[expression.expression.ArrayAccess.length] = '\0';
            Type arrayType = GetAtStorage(codegen->CurrentScope, name).type;

            LLVMTypeRef llvmArrayType = LLVMArrayType2(
                GetType(*arrayType.array.elementType, codegen->context),
                arrayType.array.length
            );
            LLVMValueRef indices[] = {LLVMConstInt(LLVMInt32TypeInContext(codegen->context), 0, 0), GenerateExpression(codegen, *expression.expression.ArrayAccess.index, NULL)};
            LLVMValueRef storageLoc = GetAtStorage(codegen->CurrentScope, name).storageLocation;
            LLVMValueRef ptr = LLVMBuildGEP2(codegen->builder, llvmArrayType, storageLoc, indices, 2, "arr_ptr");
            return LLVMBuildLoad2(codegen->builder, GetType(*arrayType.array.elementType, codegen->context), ptr, name);
        }

        case ARRAY_LIT: {

            LLVMTypeRef llvmArrayType = LLVMArrayType2(
                GetType(*ExpectedType, codegen->context),
                expression.expression.ArrayLiteral.length
            );
            printf("FOUND IT LOL\n");
            LLVMValueRef arrayStorage =
            LLVMBuildAlloca(
                codegen->builder,
                llvmArrayType,
                "array_literal"
            );
            printf("FOUND IT LOL\n");
            for (int i = 0; i < expression.expression.ArrayLiteral.length; i++) {
                LLVMValueRef indices[] = {LLVMConstInt(LLVMInt32TypeInContext(codegen->context), 0, 0), LLVMConstInt(LLVMInt32TypeInContext(codegen->context), i, 0)};
                LLVMValueRef ptr = LLVMBuildGEP2(codegen->builder, llvmArrayType, arrayStorage, indices, 2, "arr_ptr");
                LLVMValueRef item = GenerateExpression(codegen, expression.expression.ArrayLiteral.arrayitems[i], ExpectedType->array.elementType);
                LLVMBuildStore(codegen->builder, item, ptr);
            }
           return arrayStorage;
        }
    }
}



int GenerateStatement(Codegen *codegen, Statement statement) {
    printf("GENERATING STATEMENT TYPE: %d\n", statement.type);
    fflush(stdout);
    switch (statement.type) {
        case VARIABLE_DECLARATION_STATEMENT:
        {
            LLVMPositionBuilderAtEnd(codegen->builder, LLVMGetInsertBlock(codegen->builder));
            if (statement.statement->VariableDeclarationStatement.var_type.type == PRIMITIVE) {
                 LLVMTypeRef type = GetType(statement.statement->VariableDeclarationStatement.var_type, codegen->context);
                char name[statement.statement->VariableDeclarationStatement.length + 1];
                memcpy(name, statement.statement->VariableDeclarationStatement.name, statement.statement->VariableDeclarationStatement.length);
                name[statement.statement->VariableDeclarationStatement.length] = '\0';
                
                LLVMValueRef variable = LLVMBuildAlloca(codegen->builder, type, name);
                AddToStorage(codegen->CurrentScope, name, variable, statement.statement->VariableDeclarationStatement.var_type);
                for (size_t i = 0; i < codegen->CurrentScope->varStorage.length; i++) {
                    printf(
                        "storage[%zu]: name='%s', location=%p\n",
                        i,
                        codegen->CurrentScope->varStorage.arr[i].name,
                        (void *)codegen->CurrentScope->varStorage.arr[i].storageLocation
                    );
                }
                if (statement.statement->VariableDeclarationStatement.value != NULL) {
                    LLVMValueRef temp = GenerateExpression(codegen, *statement.statement->VariableDeclarationStatement.value, NULL);
                    LLVMBuildStore(codegen->builder, temp, variable);
                }
                break;
            } else if(statement.statement->VariableDeclarationStatement.var_type.type == ARRAY) {
                LLVMTypeRef arrType = LLVMArrayType2(GetType(*(statement.statement->VariableDeclarationStatement.var_type.array.elementType), codegen->context), statement.statement->VariableDeclarationStatement.var_type.array.length);
                char name[statement.statement->VariableDeclarationStatement.length + 1];
                memcpy(name, statement.statement->VariableDeclarationStatement.name, statement.statement->VariableDeclarationStatement.length);
                name[statement.statement->VariableDeclarationStatement.length] = '\0';
                
                LLVMValueRef variable = LLVMBuildAlloca(codegen->builder, arrType, name);
                AddToStorage(codegen->CurrentScope, name, variable, statement.statement->VariableDeclarationStatement.var_type);
                if (statement.statement->VariableDeclarationStatement.value != NULL) {
                    LLVMValueRef temp = GenerateExpression(codegen, *statement.statement->VariableDeclarationStatement.value, &statement.statement->VariableDeclarationStatement.var_type);
                    LLVMValueRef finished_array = LLVMBuildLoad2(codegen->builder, arrType, temp, "");
                    LLVMBuildStore(codegen->builder, finished_array, variable);
                }
                break;
            }
           
        }
        case IF_STATEMENT: {
            LLVMValueRef condition = GenerateExpression(
                codegen,
                *statement.statement->IfStatement.expression,
                NULL
            );

            LLVMBasicBlockRef if_body = LLVMAppendBasicBlockInContext(
                codegen->context,
                codegen->currentFunc,
                "if_body"
            );

            LLVMBasicBlockRef if_else = NULL;
            LLVMBasicBlockRef if_end = NULL;

            int has_else =
                statement.statement->IfStatement.elsebody != NULL;

            /*
            * Build the conditional branch before moving the builder
            * into either branch.
            */
            if (has_else) {
                if_else = LLVMAppendBasicBlockInContext(
                    codegen->context,
                    codegen->currentFunc,
                    "if_else"
                );

                LLVMBuildCondBr(
                    codegen->builder,
                    condition,
                    if_body,
                    if_else
                );
            } else {
                /*
                * Without an else, a false condition must continue
                * somewhere, so if_end must already exist.
                */
                if_end = LLVMAppendBasicBlockInContext(
                    codegen->context,
                    codegen->currentFunc,
                    "if_end"
                );

                LLVMBuildCondBr(
                    codegen->builder,
                    condition,
                    if_body,
                    if_end
                );
            }

            /*
            * Generate the true branch.
            */
            LLVMPositionBuilderAtEnd(
                codegen->builder,
                if_body
            );

            VariableStorageArr bodyVarStorage;
            bodyVarStorage.arr =
                malloc(sizeof(VariableStorageIndicator) * 100);
            bodyVarStorage.capacity = 100;
            bodyVarStorage.length = 0;

            Scope *bodyPastScope = codegen->CurrentScope;

            Scope bodyScope;
            bodyScope.parent = bodyPastScope;
            bodyScope.varStorage = bodyVarStorage;

            codegen->CurrentScope = &bodyScope;

            size_t bodyLength =
                statement.statement->IfStatement.body->length;

            for (size_t i = 0; i < bodyLength; i++) {
                GenerateStatement(
                    codegen,
                    statement.statement
                        ->IfStatement.body->statements[i]
                );
            }

            /*
            * This is important for nested IF/ELF statements.
            *
            * The builder may no longer be positioned in if_body,
            * because a nested statement may have moved it.
            */
            LLVMBasicBlockRef trueFinalBlock =
                LLVMGetInsertBlock(codegen->builder);

            int trueFallsThrough =
                LLVMGetBasicBlockTerminator(trueFinalBlock) == NULL;

            codegen->CurrentScope = bodyPastScope;
            free(bodyVarStorage.arr);

            /*
            * Generate the else branch, if one exists.
            */
            LLVMBasicBlockRef falseFinalBlock = NULL;
            int falseFallsThrough = 0;

            if (has_else) {
                LLVMPositionBuilderAtEnd(
                    codegen->builder,
                    if_else
                );

                VariableStorageArr elseVarStorage;
                elseVarStorage.arr =
                    malloc(sizeof(VariableStorageIndicator) * 100);
                elseVarStorage.capacity = 100;
                elseVarStorage.length = 0;

                Scope *elsePastScope = codegen->CurrentScope;

                Scope elseScope;
                elseScope.parent = elsePastScope;
                elseScope.varStorage = elseVarStorage;

                codegen->CurrentScope = &elseScope;

                size_t elseLength =
                    statement.statement->IfStatement.elsebody->length;

                for (size_t i = 0; i < elseLength; i++) {
                    GenerateStatement(
                        codegen,
                        statement.statement
                            ->IfStatement.elsebody->statements[i]
                    );
                }

                /*
                * If the else contains an ELF, this may be one of the
                * nested IF's final blocks rather than if_else itself.
                */
                falseFinalBlock =
                    LLVMGetInsertBlock(codegen->builder);

                falseFallsThrough =
                    LLVMGetBasicBlockTerminator(falseFinalBlock) == NULL;

                codegen->CurrentScope = elsePastScope;
                free(elseVarStorage.arr);
            }

            /*
            * If either branch can continue, it needs an if_end block.
            *
            * With no else, if_end was created earlier because the false
            * condition must fall through.
            */
            if ((trueFallsThrough || falseFallsThrough) &&
                if_end == NULL) {

                if_end = LLVMAppendBasicBlockInContext(
                    codegen->context,
                    codegen->currentFunc,
                    "if_end"
                );
            }

            /*
            * Connect the true branch to the continuation, but only if
            * it did not already terminate with ret or another branch.
            */
            if (trueFallsThrough) {
                LLVMPositionBuilderAtEnd(
                    codegen->builder,
                    trueFinalBlock
                );

                LLVMBuildBr(
                    codegen->builder,
                    if_end
                );
            }

            /*
            * Connect the else branch if it falls through.
            */
            if (has_else && falseFallsThrough) {
                LLVMPositionBuilderAtEnd(
                    codegen->builder,
                    falseFinalBlock
                );

                LLVMBuildBr(
                    codegen->builder,
                    if_end
                );
            }

            /*
            * Only position at if_end if one exists.
            *
            * For:
            *
            * if (...) { return ...; }
            * else     { return ...; }
            *
            * both branches terminate, so no if_end is needed.
            */
            if (if_end != NULL) {
                LLVMPositionBuilderAtEnd(
                    codegen->builder,
                    if_end
                );
            }

            break;
        }
        case PRINT_STATEMENT: {
            LLVMPositionBuilderAtEnd(codegen->builder, LLVMGetInsertBlock(codegen->builder));
            printf("%d", statement.statement->PrintStatement.expression->type);
            fflush(stdout);
            LLVMValueRef expression = GenerateExpression(codegen, *statement.statement->PrintStatement.expression, NULL);
            LLVMTypeRef integer = LLVMInt32TypeInContext(codegen->context);
            LLVMTypeRef character = LLVMInt8TypeInContext(codegen->context);
            LLVMTypeRef boolean = LLVMInt1TypeInContext(codegen->context);
            LLVMTypeRef floatingPoint = LLVMFloatTypeInContext(codegen->context);
            if (LLVMTypeOf(expression) == integer) {
                printf("IN INT");
                fflush(stdout);
                LLVMValueRef printf_func = LLVMGetNamedFunction(codegen->module, "q_print_int");
                LLVMTypeRef params[] = {LLVMInt32TypeInContext(codegen->context)};
                LLVMTypeRef returnType = LLVMVoidTypeInContext(codegen->context);
                LLVMTypeRef funcType = LLVMFunctionType(returnType, params, 1, 0);
                LLVMBuildCall2(codegen->builder, funcType, printf_func, (LLVMValueRef[]){expression}, 1, "");
            } else if (LLVMTypeOf(expression) == character) {
                LLVMValueRef printf_func = LLVMGetNamedFunction(codegen->module, "q_print_char");
                printf("IN CHAR");
                fflush(stdout);
                LLVMTypeRef params[] = {LLVMInt8TypeInContext(codegen->context)};
                LLVMTypeRef returnType = LLVMVoidTypeInContext(codegen->context);
                LLVMTypeRef funcType = LLVMFunctionType(returnType, params, 1, 0);
                LLVMValueRef expression = GenerateExpression(codegen, *statement.statement->PrintStatement.expression, NULL);
                LLVMBuildCall2(codegen->builder, funcType, printf_func, (LLVMValueRef[]){expression}, 1, "");
            } else if (LLVMTypeOf(expression) == boolean) {
                printf("IN BOOL");
                LLVMValueRef printf_func = LLVMGetNamedFunction(codegen->module, "q_print_bool");
                LLVMTypeRef params[] = {LLVMInt1TypeInContext(codegen->context)};
                LLVMTypeRef returnType = LLVMVoidTypeInContext(codegen->context);
                LLVMTypeRef funcType = LLVMFunctionType(returnType, params, 1, 0);
                LLVMValueRef expression = GenerateExpression(codegen, *statement.statement->PrintStatement.expression, NULL);
                LLVMBuildCall2(codegen->builder, funcType, printf_func, (LLVMValueRef[]){expression}, 1, "");
            
            } else if (LLVMTypeOf(expression) == floatingPoint) {
                printf("IN FLOAT");
                LLVMValueRef printf_func = LLVMGetNamedFunction(codegen->module, "q_print_float");
                LLVMTypeRef params[] = {floatingPoint};
                LLVMTypeRef returnType = LLVMVoidTypeInContext(codegen->context);
                LLVMTypeRef funcType = LLVMFunctionType(returnType, params, 1, 0);
                LLVMValueRef expression = GenerateExpression(codegen, *statement.statement->PrintStatement.expression, NULL);
                LLVMBuildCall2(codegen->builder, funcType, printf_func, (LLVMValueRef[]){expression}, 1, "");
            }
            break;
        }

        case VARIABLE_ASSIGNMENT_STATEMENT: {
            LLVMPositionBuilderAtEnd(codegen->builder, LLVMGetInsertBlock(codegen->builder));
            char name[statement.statement->VariableAssignmentStatement.length + 1];
            memcpy(name, statement.statement->VariableAssignmentStatement.name, statement.statement->VariableAssignmentStatement.length);
            name[statement.statement->VariableAssignmentStatement.length] = '\0';
            LLVMValueRef storageLoc = GetAtStorage(codegen->CurrentScope, name).storageLocation;
            LLVMValueRef temp = GenerateExpression(codegen, *statement.statement->VariableAssignmentStatement.value, NULL);;
            LLVMBuildStore(codegen->builder, temp, storageLoc);
            break;
        }

        case ARRAY_ASSIGNMENT_STATEMENT: {
            LLVMPositionBuilderAtEnd(codegen->builder, LLVMGetInsertBlock(codegen->builder));
            char name[statement.statement->ArrayAssignmentStatement.length + 1];
            memcpy(name, statement.statement->ArrayAssignmentStatement.name, statement.statement->ArrayAssignmentStatement.length);
            name[statement.statement->ArrayAssignmentStatement.length] = '\0';
            Type arrayType = GetAtStorage(codegen->CurrentScope, name).type;

            LLVMTypeRef llvmArrayType = LLVMArrayType2(
                GetType(*arrayType.array.elementType, codegen->context),
                arrayType.array.length
            );
            LLVMValueRef indices[] = {LLVMConstInt(LLVMInt32TypeInContext(codegen->context), 0, 0), GenerateExpression(codegen, *statement.statement->ArrayAssignmentStatement.index, NULL)};
            LLVMValueRef storageLoc = GetAtStorage(codegen->CurrentScope, name).storageLocation;
            LLVMValueRef temp = GenerateExpression(codegen, *statement.statement->ArrayAssignmentStatement.value, NULL);
            LLVMValueRef ptr = LLVMBuildGEP2(codegen->builder, llvmArrayType, storageLoc, indices, 2, "arr_ptr");
            LLVMBuildStore(codegen->builder, temp, ptr);
            break;
        }

        case WHILE_LOOP: {
            LLVMPositionBuilderAtEnd(codegen->builder, LLVMGetInsertBlock(codegen->builder));
            LLVMBasicBlockRef while_cond = LLVMAppendBasicBlockInContext(codegen->context, codegen->currentFunc, "while_cond");
            LLVMBasicBlockRef while_body = LLVMAppendBasicBlockInContext(codegen->context, codegen->currentFunc, "while_body");
            LLVMBasicBlockRef while_end = LLVMAppendBasicBlockInContext(codegen->context, codegen->currentFunc, "while_end");
            LLVMBuildBr(codegen->builder, while_cond);
            LLVMPositionBuilderAtEnd(codegen->builder, while_cond);
            LLVMValueRef express = GenerateExpression(codegen, *statement.statement->WhileLoop.expression, NULL);
            LLVMBuildCondBr(codegen->builder, express, while_body, while_end);
            LLVMPositionBuilderAtEnd(codegen->builder, while_body);

            VariableStorageArr varStorage;
            varStorage.arr = malloc(sizeof(VariableStorageIndicator) * 100);
            varStorage.capacity = 100;
            varStorage.length = 0;

            Scope *pastScope = codegen->CurrentScope;
            Scope scope;
            scope.parent = pastScope;
            scope.varStorage = varStorage;
            codegen->CurrentScope = &scope;

            size_t array_length = statement.statement->WhileLoop.body->length;
            for (size_t i = 0; i < array_length; i++) {
                GenerateStatement(codegen, statement.statement->WhileLoop.body->statements[i]);
            }
            LLVMBuildBr(codegen->builder, while_cond);
            LLVMPositionBuilderAtEnd(codegen->builder, while_end);
            codegen->CurrentScope = pastScope;
            free(varStorage.arr);
            break;

        }

        case FUNC_DECLARATION_STATEMENT: {
            LLVMValueRef prevFunction = codegen->currentFunc;
            LLVMBasicBlockRef prevBlock = LLVMGetInsertBlock(codegen->builder);
            VariableStorageArr varStorage;
            varStorage.arr = malloc(sizeof(VariableStorageIndicator) * 100);
            varStorage.capacity = 100;
            varStorage.length = 0;

            Scope *pastScope = codegen->CurrentScope;
            Scope scope;
            scope.parent = NULL;
            scope.varStorage = varStorage;
            codegen->CurrentScope = &scope;


            LLVMPositionBuilderAtEnd(codegen->builder, LLVMGetInsertBlock(codegen->builder));
            // need to get function_name, return type, parameters and body.
            char name[statement.statement->FunctionDeclarationStatement.length + 1];
            memcpy(name, statement.statement->FunctionDeclarationStatement.name, statement.statement->FunctionDeclarationStatement.length);
            name[statement.statement->FunctionDeclarationStatement.length] = '\0';
            LLVMTypeRef return_type = GetType(statement.statement->FunctionDeclarationStatement.returnType, codegen->context);
            size_t num_of_params = statement.statement->FunctionDeclarationStatement.ParamList->length;
            LLVMTypeRef *params = malloc(sizeof(LLVMTypeRef) *num_of_params);
            for (int i = 0; i < num_of_params; i++) {
                if (statement.statement->FunctionDeclarationStatement.ParamList->params[i].type.type == PRIMITIVE) {
                    params[i] = GetType(statement.statement->FunctionDeclarationStatement.ParamList->params[i].type, codegen->context);
                } else {
                    LLVMTypeRef temp = GetType(statement.statement->FunctionDeclarationStatement.ParamList->params[i].type, codegen->context);
                    params[i] = LLVMArrayType2(temp, statement.statement->FunctionDeclarationStatement.ParamList->params[i].type.array.length);
                }
            }

            LLVMTypeRef func_type = LLVMFunctionType(return_type, params, num_of_params, 0);
            LLVMValueRef function = LLVMAddFunction(codegen->module, name, func_type);
            codegen->currentFunc = function;
            AddToStorageFunc(codegen->FunctionArray, name, function, statement.statement->FunctionDeclarationStatement.returnType, statement.statement->FunctionDeclarationStatement.ParamList);
            LLVMBasicBlockRef entry = LLVMAppendBasicBlockInContext(codegen->context, function, "entry");
            LLVMPositionBuilderAtEnd(codegen->builder, entry);
            
            for (int i = 0; i < num_of_params; i++) {
                VariableStorageIndicator temp;
                if (statement.statement->FunctionDeclarationStatement.ParamList->params[i].type.type == PRIMITIVE) {
                    LLVMTypeRef type = GetType(statement.statement->FunctionDeclarationStatement.ParamList->params[i].type, codegen->context);
                    char name[statement.statement->FunctionDeclarationStatement.ParamList->params[i].length + 1];
                    memcpy(name, statement.statement->FunctionDeclarationStatement.ParamList->params[i].name, statement.statement->FunctionDeclarationStatement.ParamList->params[i].length);
                    name[statement.statement->FunctionDeclarationStatement.ParamList->params[i].length] = '\0';
                    temp.name = name;
                    LLVMValueRef a = LLVMGetParam(function, i);
                    LLVMValueRef b = LLVMBuildAlloca(codegen->builder, type, name);
                    LLVMBuildStore(codegen->builder, a, b);
                    AddToStorage(codegen->CurrentScope, name, b, statement.statement->FunctionDeclarationStatement.ParamList->params[i].type);
                } else {
                    LLVMTypeRef arrType = LLVMArrayType2(GetType(statement.statement->FunctionDeclarationStatement.ParamList->params[i].type, codegen->context), statement.statement->FunctionDeclarationStatement.ParamList->params[i].type.array.length);
                    char name[statement.statement->FunctionDeclarationStatement.ParamList->params[i].length + 1];
                    memcpy(name, statement.statement->FunctionDeclarationStatement.ParamList->params[i].name, statement.statement->FunctionDeclarationStatement.ParamList->params[i].length);
                    name[statement.statement->FunctionDeclarationStatement.ParamList->params[i].length] = '\0';
                    
                    LLVMValueRef variable = LLVMBuildAlloca(codegen->builder, arrType, name);
                    LLVMValueRef a = LLVMGetParam(function, i);
                    LLVMBuildStore(codegen->builder, a, variable);
                    AddToStorage(codegen->CurrentScope, name, variable, statement.statement->FunctionDeclarationStatement.ParamList->params[i].type);
                }
                

            }
            
            size_t array_length = statement.statement->FunctionDeclarationStatement.body->length;
            for (size_t i = 0; i < array_length; i++) {
                GenerateStatement(codegen, statement.statement->FunctionDeclarationStatement.body->statements[i]);
            }
            
            LLVMPositionBuilderAtEnd(codegen->builder, prevBlock);
            codegen->currentFunc = prevFunction;
            codegen->CurrentScope = pastScope;
            free(varStorage.arr);
            break;

        }

        case RETURN_STATEMENT: {
            printf("RETURN: before expression\n");
            fflush(stdout);

            LLVMValueRef returnValue = GenerateExpression(
                codegen,
                *statement.statement->ReturnStatement.expression,
                NULL
            );

            printf("RETURN: after expression\n");
            fflush(stdout);

            LLVMBuildRet(
                codegen->builder,
                returnValue
            );

            printf("RETURN: after LLVMBuildRet\n");
            fflush(stdout);

            break;
        }

    }
}

int GenerateIR(ASTArray *astarr) {
    Statement *nodes = astarr->nodes;
    size_t num_of_nodes = astarr->length;

    VariableStorageArr varStorage;
    varStorage.arr = malloc(sizeof(VariableStorageIndicator) * 100);
    varStorage.capacity = 100;
    varStorage.length = 0;

    Scope mainScope;
    mainScope.parent = NULL;
    mainScope.varStorage = varStorage;

    FunctionStorageArr funcStore;
    funcStore.arr = malloc(sizeof(FunctionStorageIndicator) * 100);
    funcStore.capacity = 100;
    funcStore.length = 0;

    LLVMContextRef context = LLVMContextCreate();
    LLVMModuleRef module = LLVMModuleCreateWithNameInContext("My_Module", context);
    LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);

    

    LLVMTypeRef mainReturnRef = LLVMInt32TypeInContext(context);
    LLVMTypeRef mainType = LLVMFunctionType(mainReturnRef, NULL, 0, 0);
    LLVMValueRef main = LLVMAddFunction(module, "main", mainType);
    LLVMBasicBlockRef entry = LLVMAppendBasicBlockInContext(context, main, "entry");
    // Declaring built in functions
    LLVMTypeRef paramsPrintInt[] = {LLVMInt32TypeInContext(context)};
    LLVMTypeRef returnType = LLVMVoidTypeInContext(context);
    LLVMTypeRef funcTypePrintInt = LLVMFunctionType(returnType, paramsPrintInt, 1, 0);
    LLVMAddFunction(module, "q_print_int", funcTypePrintInt);

    LLVMTypeRef paramsPrintChar[] = {LLVMInt8TypeInContext(context)};
    LLVMTypeRef funcTypePrintChar = LLVMFunctionType(returnType, paramsPrintChar, 1, 0);
    LLVMAddFunction(module, "q_print_char", funcTypePrintChar);

    LLVMTypeRef paramsPrintBool[] = {LLVMInt1TypeInContext(context)};
    LLVMTypeRef funcTypePrintBool = LLVMFunctionType(returnType, paramsPrintBool, 1, 0);
    LLVMAddFunction(module, "q_print_bool", funcTypePrintBool);
    LLVMTypeRef paramsPrintFloat[] = {LLVMFloatTypeInContext(context)};
    LLVMTypeRef funcTypePrintFloat = LLVMFunctionType(returnType, paramsPrintFloat, 1, 0);
    LLVMAddFunction(module, "q_print_float", funcTypePrintFloat);




    LLVMPositionBuilderAtEnd(builder, entry);

    Codegen codegen;
    codegen.builder = builder;
    codegen.context = context;
    codegen.currentFunc = main;
    codegen.module = module;
    codegen.CurrentScope = &mainScope;
    codegen.FunctionArray = &funcStore;
    for (int i = 0; i < num_of_nodes; i++) {
        Statement current = nodes[i];
        GenerateStatement(&codegen, current);

    }
    
    LLVMBuildRet(builder, (LLVMValueRef)LLVMConstInt(mainReturnRef, 0, 0));
    LLVMPrintModuleToFile(module, "output.ll", NULL);
    LLVMDumpModule(module);
    LLVMDisposeBuilder(builder);
    LLVMDisposeModule(module);
    LLVMContextDispose(context);
    
}






void printAST(const Expr *expr)
{
    if (expr == NULL) {
        printf("NULL");
        return;
    }

    switch (expr->type) {

        case INT_LIT:
            printf("INT(%d)",
                expr->expression.IntLiteral.value);
            break;

        case FLOAT_LIT:
            printf("FLOAT(%f)",
                expr->expression.FloatLiteral.value);
            break;

        case CHAR_LIT:
            printf("CHAR(%c)",
                expr->expression.CharacterLiteral.character);
            break;

        case BOOL_LIT:
            printf("CHAR(%d)",
                expr->expression.BooleanLiteral.boolean);
            break;

        case VARIABLE:
            printf("VAR(%.*s)",
                (int)expr->expression.Variable.length,
                expr->expression.Variable.name);
            break;
        
        case ARRAY_LIT: {
            printf("ARRAY_LIT([");

            for (size_t i = 0; i < expr->expression.ArrayLiteral.length; i++) {
                printAST(&expr->expression.ArrayLiteral.arrayitems[i]);

                if (i + 1 < expr->expression.ArrayLiteral.length) {
                    printf(", ");
                }
            }

            printf("])");
            break;
        }
        case FN:
            printf("FN");
            break;

        case UNARY_EXPR: {
            const Expr *operand =
                expr->expression.UnaryExpr.value;

            const char *op =
                ReturnMapItem(
                    expr->expression.UnaryExpr.operator
                ).name;

            printf("UNARY(%s ", op);
            printAST(operand);
            printf(")");
            break;
        }

        case BIN_EXPR: {
            const Expr *left =
                expr->expression.BinaryExpr.left;

            const Expr *right =
                expr->expression.BinaryExpr.right;

            const char *op =
                ReturnMapItem(
                    expr->expression.BinaryExpr.operator
                ).name;

            printf("(");
            printAST(left);
            printf(" %s ", op);
            printAST(right);
            printf(")");
            break;
        }

        case FUNC_CALL: {
            printf(
                "CALL(%.*s(",
                (int)expr->expression.FunctionCall.length,
                expr->expression.FunctionCall.name
            );

            CallParamArray args =
                expr->expression.FunctionCall.params;

            if (args.params != NULL) {
                for (size_t i = 0; i < args.length; i++) {

                    printAST(args.params[i].value);

                    if (i + 1 < args.length) {
                        printf(", ");
                    }
                }
            }

            printf("))");
            break;
        }
        case ARRAY_ACCESS: {
            printf(
                "ARRAY_ACCESS(%.*s[",
                (int)expr->expression.ArrayAccess.length,
                expr->expression.ArrayAccess.name
            );

            printAST(expr->expression.ArrayAccess.index);

            printf("])");
            break;
        }
        default:
            printf("UNKNOWN_EXPR(%d)", expr->type);
            break;
    }
}


void printStatement(const Statement *stmt)
{
    if (stmt == NULL || stmt->statement == NULL) {
        printf("NULL_STATEMENT");
        return;
    }

    switch (stmt->type) {


        case VARIABLE_ASSIGNMENT_STATEMENT: {
            printf(
                "VAR_ASSIGN(%.*s = ",
                (int)stmt->statement->VariableAssignmentStatement.length,
                stmt->statement->VariableAssignmentStatement.name
            );

            printAST(
                stmt->statement->VariableAssignmentStatement.value
            );

            printf(")");
            break;
        }

        case ARRAY_ASSIGNMENT_STATEMENT: {
            printf(
                "ARRAY_ASSIGN(%.*s[",
                (int)stmt->statement->ArrayAssignmentStatement.length,
                stmt->statement->ArrayAssignmentStatement.name
            );

            printAST(
                stmt->statement->ArrayAssignmentStatement.index
            );

            printf("] = ");

            printAST(
                stmt->statement->ArrayAssignmentStatement.value
            );

            printf(")");
            break;
        }
        case VARIABLE_DECLARATION_STATEMENT:
            printf("VAR_DECLARE(");
            if (stmt->statement->VariableDeclarationStatement.var_type.type == PRIMITIVE) {
                // Type
                printf("%s ",
                    ReturnMapItem(
                        stmt->statement->VariableDeclarationStatement.var_type.primitive
                    ).name
                );

                // Identifier
                printf("%.*s",
                    (int)stmt->statement->VariableDeclarationStatement.length,
                    stmt->statement->VariableDeclarationStatement.name
                );

                printf(" = ");

                // Expression initializer
                printAST(
                    stmt->statement->VariableDeclarationStatement.value
                );

                printf(")");
            } else {
                printf("ARRAY[%s] ",
                    ReturnMapItem(
                        stmt->statement->VariableDeclarationStatement.var_type.array.elementType->primitive
                    ).name
                );

                // Identifier
                printf("%.*s",
                    (int)stmt->statement->VariableDeclarationStatement.length,
                    stmt->statement->VariableDeclarationStatement.name
                );

                printf(" = ");

                // Expression initializer
                printAST(
                    stmt->statement->VariableDeclarationStatement.value
                );
                printf(")");
            }
            break;

        case IF_STATEMENT:
            printf("IF(");
            // Condition
            printAST(
                stmt->statement->IfStatement.expression
            );

            printf(") {\n");

            // Body
            for (size_t i = 0;
                i < stmt->statement->IfStatement.body->length;
                i++) {

                printStatement(
                    &stmt->statement->IfStatement.body->statements[i]
                );

                printf("\n");
            }


            printf("}");
            // Body
            if (stmt->statement->IfStatement.elsebody != NULL) {
                printf("ELSE {\n");
                for (size_t i = 0;
                i < stmt->statement->IfStatement.elsebody->length;
                i++) {

                printStatement(
                    &stmt->statement->IfStatement.elsebody->statements[i]
                );

                printf("\n");
            }
            printf("}");
            }
            
            break;

        case PRINT_STATEMENT:
            printf("PRINT(");
            printAST(stmt->statement->PrintStatement.expression);
            printf(")");
            break;

        case RETURN_STATEMENT:
            printf("RETURN(");
            printAST(stmt->statement->ReturnStatement.expression);
            printf(")");
            break;

        case WHILE_LOOP:
            printf("WHILE(");
            // Condition
            printAST(
                stmt->statement->WhileLoop.expression
            );

            printf(") {\n");

            // Body
            for (size_t i = 0;
                i < stmt->statement->WhileLoop.body->length;
                i++) {

                printStatement(
                    &stmt->statement->WhileLoop.body->statements[i]
                );

                printf("\n");
            }

            printf("}");
            break;
        case FUNC_DECLARATION_STATEMENT: {
            const StatementDef *def = stmt->statement;

            printf("FUNCTION_DECLARE(");

            /* Return type */
            printf(
                "%s ",
                ReturnMapItem(
                    def->FunctionDeclarationStatement.returnType.primitive
                ).name
            );

            /* Function name */
            printf(
                "%.*s(",
                (int)def->FunctionDeclarationStatement.length,
                def->FunctionDeclarationStatement.name
            );

            /* Parameters */
            ParamArray *params =
                def->FunctionDeclarationStatement.ParamList;

            if (params != NULL) {
                for (size_t i = 0; i < params->length; i++) {
                    Param *param = &params->params[i];

                    if (param->type.type == PRIMITIVE) {
                        printf(
                            "%s %.*s",
                            ReturnMapItem(param->type.primitive).name,
                            (int)param->length,
                            param->name
                        );
                    }
                    else if (param->type.type == ARRAY) {
                        printf(
                            "ARRAY[%s, %zu] %.*s",
                            ReturnMapItem(
                                param->type.array.elementType->primitive
                            ).name,
                            param->type.array.length,
                            (int)param->length,
                            param->name
                        );
                    }

                    if (i + 1 < params->length) {
                        printf(", ");
                    }
                }
            }

            printf(") {\n");

            /* Function body */
            StatementArray *body =
                def->FunctionDeclarationStatement.body;

            if (body != NULL) {
                for (size_t i = 0; i < body->length; i++) {
                    printStatement(&body->statements[i]);
                    printf("\n");
                }
            }

            printf("})");
            break;
        }
        default:
            printf("UNKNOWN_STATEMENT(%d)", stmt->type);
            break;
    }
}

int main(int argc, char *argv[]) {
    fprintf(stderr, "MAIN START\n");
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
        printf("READ FILE: %zu bytes\n", bytes_read);

        TokenArray tokenStream = Lexer(text);
        print_tokens(&tokenStream);
        printf("LEXED: %zu tokens\n", tokenStream.length);

        ASTArray results;
        results.nodes = malloc(sizeof(Statement) * 100);
        results.capacity = 100;
        results.length = 0;
        printf("BEFORE ParserLoop\n");
        fflush(stdout);
        fprintf(stderr, "BEFORE PARSER\n");
        int parsed = ParserLoop(&tokenStream, &results);
        printf("AFTER ParserLoop\n");
        fflush(stdout);

        printf("PARSED: success=%d, statements=%zu\n", parsed, results.length);
        for (size_t i = 0; i < results.length; i++) {
            printStatement(&results.nodes[i]);
            printf("\n");
        }
        printf("ABOUT TO GENERATE IR\n");
        GenerateIR(&results);
        printf("FINISHED GENERATING IR\n");


        fclose(file);
        return 0;
    }
}
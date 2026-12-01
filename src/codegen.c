#include <llvm-c/Core.h>
#include <llvm-c/Target.h>
#include <llvm-c/TargetMachine.h>
#include <llvm-c/Analysis.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "codegen.h"
#include "ast.h"
#include "type.h"
#include "utils.h"

typedef struct {
    char *name;
    LLVMValueRef function;
    LLVMTypeRef functionType;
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

typedef struct CodegenScope CodegenScope;
typedef struct Codegen Codegen;

int EmitObjectFile(Codegen *codegen, char *filename);
typedef struct {
    VariableStorageIndicator *arr;
    size_t length;
    size_t capacity;
} VariableStorageArr;


struct CodegenScope{
    VariableStorageArr varStorage;
    CodegenScope *parent;
};


struct Codegen {
    LLVMContextRef context;
    LLVMModuleRef module;
    LLVMBuilderRef builder;

    LLVMValueRef currentFunc;
    CodegenScope *CurrentScope;

    FunctionStorageArr *FunctionArray;
};

static LLVMTypeRef LLVMTypeFromType(Codegen *codegen, Type *type) {
    if (type->type != ARRAY) {
        switch (type->primitive) {
            case SIGNED_INT:
            case UNSIGNED_INT:
            case INT_LITERAL: {
                return LLVMInt32TypeInContext(codegen->context);
            }
            case UNSIGNED_LONG:
            case SIGNED_LONG: {
                return LLVMInt64TypeInContext(codegen->context);

            }
            case FLOAT:
            case FLOAT_LITERAL: {
                return LLVMFloatTypeInContext(codegen->context);
            }
            case DOUBLE: {
                return LLVMDoubleTypeInContext(codegen->context);
            }
            case CHAR_LIT:
            case CHAR: {
                return LLVMInt8TypeInContext(codegen->context);
            }
            case BOOL_LIT:
            case BOOL: {
                return LLVMInt1TypeInContext(codegen->context);
            }
            case VOID: {
                return LLVMVoidTypeInContext(codegen->context);
            }
            default: {
                return NULL;
            }
        }
    } else {
        LLVMTypeRef elementType = LLVMTypeFromType(codegen, type->array.elementType);
        if (elementType == NULL) {
            return NULL;
        }
        return LLVMArrayType2(elementType, type->array.length);
    }
}

static LLVMValueRef GenerateArrayElementPointer(Codegen *codegen, LLVMValueRef arrayStorage, Type *arrayType, LLVMValueRef index) {
    LLVMTypeRef typeElem = LLVMTypeFromType(codegen, arrayType);
    return LLVMBuildGEP2(codegen->builder, typeElem, arrayStorage, (LLVMValueRef[2]){LLVMConstInt(LLVMInt32TypeInContext(codegen->context),0,0), index}, 2, "");
}

static int InsertIntoVarStorage(CodegenScope *storage, char *name, LLVMValueRef storageLocation, Type type) {
    if (storage->varStorage.length >= storage->varStorage.capacity) {

        size_t newCap = storage->varStorage.capacity == 0 ? 8 : storage->varStorage.capacity * 2;
        VariableStorageIndicator *temp = realloc(storage->varStorage.arr, sizeof(VariableStorageIndicator) * newCap);

        if (temp == NULL) {
           return 0;
        }

        storage->varStorage.capacity = newCap;
        storage->varStorage.arr = temp;
        
    }
    VariableStorageIndicator new;
    new.name = malloc(sizeof(char) * strlen(name) + 1);
    strcpy(new.name, name);
    new.storageLocation = storageLocation;
    new.type = type;
    storage->varStorage.arr[storage->varStorage.length] = new;
    storage->varStorage.length++;
    return 1;
}

static VariableStorageIndicator *LookupVarStorage(CodegenScope *storage, char *name) {
    
    for (size_t i = 0; i < storage->varStorage.length; i++) {
        
        if (!strcmp(storage->varStorage.arr[i].name, name)) {
            
            return &storage->varStorage.arr[i];
        }
        
    }
    if (storage->parent != NULL) {
        return LookupVarStorage(storage->parent, name);
    }
    return NULL;
}

static int InsertIntoFuncStorage(FunctionStorageArr *storage, char *name, LLVMValueRef storageLocation, LLVMTypeRef type) {
    if (storage->length >= storage->capacity) {

        size_t newCap = storage->capacity == 0 ? 8 : storage->capacity * 2;
        FunctionStorageIndicator *temp = realloc(storage->arr, sizeof(FunctionStorageIndicator) * newCap);

        if (temp == NULL) {
           return 0;
        }

        storage->capacity = newCap;
        storage->arr = temp;
        
    }
    FunctionStorageIndicator new;
    new.name = malloc(sizeof(char) * strlen(name) + 1);
    new.functionType = type;
    strcpy(new.name, name);
    new.function = storageLocation;
    storage->arr[storage->length] = new;
    storage->length++;
    return 1;
}

static FunctionStorageIndicator *LookupFuncStorage(FunctionStorageArr *storage, char *name) {
    
    for (size_t i = 0; i < storage->length; i++) {
        
        if (!strcmp(storage->arr[i].name, name)) {
            
            return &storage->arr[i];
        }
        
    }
    return NULL;
}

int isSignedNumber(Type *type) {
    TokenType validTokens[] = {SIGNED_INT, SIGNED_LONG, INT_LITERAL};
    if (TypeComparisonAny(type->primitive, validTokens, 3)) {
        return 1;
    }
    return 0;
}

int isInteger(Type *type) {
    TokenType validTokens[] = {SIGNED_INT, INT_LITERAL, SIGNED_LONG, UNSIGNED_INT, UNSIGNED_LONG};
    if (TypeComparisonAny(type->primitive, validTokens, 5)) {
        return 1;
    }
    return 0;
}
int isFloating(Type *type) {
    TokenType validTokens[] = {FLOAT, FLOAT_LIT, DOUBLE};
    if (TypeComparisonAny(type->primitive, validTokens, 3)) {
        return 1;
    }
    return 0;
}

static LLVMValueRef GenerateImplicitCast(Codegen *codegen, LLVMValueRef value, Type *initialType, Type *implicitType) {
    LLVMTypeRef initialLLVMType = LLVMTypeFromType(codegen, initialType);

    LLVMTypeRef targetLLVMType = LLVMTypeFromType(codegen, implicitType);

    if ( initialLLVMType == NULL || targetLLVMType == NULL) {
        return NULL;
    }

    if (initialLLVMType == targetLLVMType) {
        return value;
    }

    if (isInteger(initialType)) {
        if (isSignedNumber(initialType)) {
            return LLVMBuildSExt(codegen->builder, value, LLVMTypeFromType(codegen, implicitType), "");
        } else {
            return LLVMBuildZExt(codegen->builder, value, LLVMTypeFromType(codegen, implicitType), "");
        }
    } else {
        return LLVMBuildFPExt(codegen->builder, value, LLVMTypeFromType(codegen, implicitType), "");
    }
}


static LLVMValueRef GenerateExpression(Codegen *codegen, Expr *expression) {
    printf(
    "    GEN EXPR ptr=%p type=%d line=%zu\n",
        (void *)expression,
        expression->type, expression->line
    );
    LLVMValueRef varconst = NULL;
    switch (expression->type) {
        case INT_LIT: {
            Type *actualType =
    expression->implicitType != NULL
        ? expression->implicitType
        : expression->resolvedType;
            LLVMTypeRef type = LLVMTypeFromType(codegen, actualType);
            char *temp = StringFromSlice(expression->expression.IntLiteral.start, expression->expression.IntLiteral.length);
            unsigned long long value = strtoull(temp, NULL, 10);
            varconst = LLVMConstInt(type, value, 0);
            break;
        }
        case FLOAT_LIT: {
            Type *actualType =
    expression->implicitType != NULL
        ? expression->implicitType
        : expression->resolvedType;
            LLVMTypeRef type = LLVMTypeFromType(codegen, actualType);
            char *temp = StringFromSlice(expression->expression.FloatLiteral.start, expression->expression.FloatLiteral.length);
            double value = strtod(temp, NULL);
            varconst = LLVMConstReal(type, value);
            break;
        }
        case BOOL_LIT: 
        case CHAR:
        case CHAR_LIT: {
            LLVMTypeRef type = LLVMTypeFromType(codegen, expression->resolvedType);
            unsigned long long value = expression->type == CHAR_LIT ? expression->expression.CharacterLiteral.character: expression->expression.BooleanLiteral.boolean;
            varconst = LLVMConstInt(type, value, 0);
            break;
        }
    
        case BIN_EXPR: {
            Expr *left = expression->expression.BinaryExpr.left;
            Expr *right = expression->expression.BinaryExpr.right;
            TokenType op = expression->expression.BinaryExpr.op;

            LLVMValueRef leftValue = GenerateExpression(codegen, left);
            LLVMValueRef rightValue = GenerateExpression(codegen, right);

            Type *leftType = left->implicitType != NULL ? left->implicitType : left->resolvedType;

            Type *rightType = right->implicitType != NULL ? right->implicitType: right->resolvedType;

            bool floating = isFloating(leftType) && isFloating(rightType);
            bool signedType = isSignedNumber(leftType);
            switch (op) {
                case PLUS: {
                    if (floating) {
                        return LLVMBuildFAdd(codegen->builder, leftValue, rightValue, "");

                    }
                    return LLVMBuildAdd(codegen->builder, leftValue, rightValue, "");
                }
                case MINUS: {
                    if (floating) {
                        return LLVMBuildFSub(codegen->builder, leftValue, rightValue, "");

                    }
                    return LLVMBuildSub(codegen->builder, leftValue, rightValue, "");
                }
                case MULT: {
                    if (floating) {
                        return LLVMBuildFMul(codegen->builder, leftValue, rightValue, "");
                    }
                    return LLVMBuildMul(codegen->builder, leftValue, rightValue, "");
                }
                case DIV: {
                    if (floating) {
                        return LLVMBuildFDiv(codegen->builder, leftValue, rightValue, "");
                    }
                    if (signedType) {
                        return LLVMBuildSDiv(codegen->builder, leftValue, rightValue, "");
                    }
                        return LLVMBuildUDiv(codegen->builder, leftValue, rightValue, "");
                }
                case GE: {
                    if (floating) {
                        return LLVMBuildFCmp(codegen->builder, LLVMRealOGE, leftValue, rightValue, "");
                    }
                    if (signedType) {
                        return LLVMBuildICmp(codegen->builder, LLVMIntSGE, leftValue, rightValue, "");
                    }
                    return LLVMBuildICmp(codegen->builder, LLVMIntUGE, leftValue, rightValue, "");
                }

                case GREATER: {
                    if (floating) {
                        return LLVMBuildFCmp(codegen->builder, LLVMRealOGT, leftValue, rightValue, "");
                    }
                    if (signedType) {
                        return LLVMBuildICmp(codegen->builder, LLVMIntSGT, leftValue, rightValue, "");
                    }
                    return LLVMBuildICmp(codegen->builder, LLVMIntUGT, leftValue, rightValue, "");
                }
                case LE: {
                    if (floating) {
                        return LLVMBuildFCmp(codegen->builder, LLVMRealOLE, leftValue, rightValue, "");
                    }
                    if (signedType) {
                        return LLVMBuildICmp(codegen->builder, LLVMIntSLE, leftValue, rightValue, "");
                    }
                    return LLVMBuildICmp(codegen->builder, LLVMIntULE, leftValue, rightValue, "");
                }
                case LESS: {
                    if (floating) {
                        return LLVMBuildFCmp(codegen->builder, LLVMRealOLT, leftValue, rightValue, "");
                    }
                    if (signedType) {
                        return LLVMBuildICmp(codegen->builder, LLVMIntSLT, leftValue, rightValue, "");
                    }
                    return LLVMBuildICmp(codegen->builder, LLVMIntULT, leftValue, rightValue, "");
                }
                case EQUAL_EQUAL: {
                    if (floating) {
                        return LLVMBuildFCmp(codegen->builder, LLVMRealOEQ, leftValue, rightValue, "");
                    }
                        return LLVMBuildICmp(codegen->builder, LLVMIntEQ, leftValue, rightValue, "");
                }
                case NOT_EQUAL: {
                    if (floating) {
                        return LLVMBuildFCmp(codegen->builder, LLVMRealUNE, leftValue, rightValue, "");
                    }
                        return LLVMBuildICmp(codegen->builder, LLVMIntNE, leftValue, rightValue, "");
                }
                case AND: {
                    return LLVMBuildAnd(codegen->builder, leftValue, rightValue, "");
                }
                case OR: {
                    return LLVMBuildOr(codegen->builder, leftValue, rightValue, "");
                }
                case XOR: {
                    return LLVMBuildXor(codegen->builder, leftValue, rightValue, "");
                }
            }
            break;
        }
        case UNARY_EXPR: {
            LLVMValueRef operand = GenerateExpression(codegen, expression->expression.UnaryExpr.value);

            switch (expression->expression.UnaryExpr.op) {
                case MINUS: {
                    if (isFloating(expression->expression.UnaryExpr.value->resolvedType)) {
                        return LLVMBuildFNeg(codegen->builder, operand, "");
                    }
                    varconst = LLVMBuildNeg(codegen->builder, operand, "");
                }
                case NOT: {
                    varconst = LLVMBuildNot(codegen->builder, operand, "");
                }
            }
            break;
        }
        case ARRAY_LIT: {
            Type *type = expression->implicitType != NULL ? expression->implicitType : expression->resolvedType;
            LLVMTypeRef arrayType = LLVMTypeFromType(codegen, type);
            LLVMValueRef array = LLVMGetUndef(arrayType);

            for (size_t i = 0; i < type->array.length; i++) {
                LLVMValueRef element = GenerateExpression(codegen, &expression->expression.ArrayLiteral.arrayitems.expressions[i]);
                array = LLVMBuildInsertValue(codegen->builder, array, element, i, "");
            }
            varconst = array;
            break;
        }
        case VARIABLE: {
            char *name = StringFromSlice(expression->expression.Variable.name, expression->expression.Variable.length);
            VariableStorageIndicator *ptr = LookupVarStorage(codegen->CurrentScope, name);
            LLVMTypeRef type = LLVMTypeFromType(codegen, &ptr->type);

            varconst = LLVMBuildLoad2(codegen->builder, type, ptr->storageLocation, "");
            break;

        }
        case ARRAY_ACCESS: {
            char *name = StringFromSlice(expression->expression.ArrayAccess.name, expression->expression.ArrayAccess.length);

            VariableStorageIndicator *variableStoragePointer = LookupVarStorage(codegen->CurrentScope, name);
            LLVMValueRef pointer = variableStoragePointer->storageLocation;
            Type type = variableStoragePointer->type;
            for (size_t i = 0; i < expression->expression.ArrayAccess.indices.length; i++) {
                LLVMValueRef index = GenerateExpression(codegen, &expression->expression.ArrayAccess.indices.expressions[i]);
                printf("BEFORE GEP %zu\n", i);
                fflush(stdout);

                pointer = GenerateArrayElementPointer(codegen, pointer, &type, index);
                printf("AFTER GEP %zu\n", i);
                fflush(stdout);
                type = *type.array.elementType;
            }
            LLVMTypeRef llvmType = LLVMTypeFromType(codegen, &type);
            varconst = LLVMBuildLoad2(codegen->builder, llvmType, pointer, "");
            break;
        }
        case FUNC_CALL: {
            printf("DOING FUNCTION CALL\n");
            char *name = StringFromSlice(expression->expression.FunctionCall.name, expression->expression.FunctionCall.length);
            printf("GOT STRING\n");

            FunctionStorageIndicator *functionPointer = LookupFuncStorage(codegen->FunctionArray, name);
            size_t len = expression->expression.FunctionCall.params.length;
            LLVMValueRef params[len];
            printf("DOING FUNCTION CALL\n");
            for (size_t i = 0; i < len; i++) {
            printf("GENERATING PARAM %llu\n", i);
            printf("EXPRESSION TYPE: %d\n", expression->expression.FunctionCall.params.expressions[i].type);
                params[i] = GenerateExpression(codegen, &expression->expression.FunctionCall.params.expressions[i]);
            }
            printf("FINISHED PARAMS\n");
            varconst = LLVMBuildCall2(codegen->builder, functionPointer->functionType, functionPointer->function, params, len, name);
            printf("BYE\n");
            break;
        }
    }
    printf("GOT PAST MAIN \n");
    if (varconst == NULL) {
        return NULL;
    }
    printf("GOT PAST MAIN \n");
  
    char *beforeType =
    LLVMPrintTypeToString(LLVMTypeOf(varconst));

    printf("before cast: %s\n", beforeType);

    LLVMDisposeMessage(beforeType);
    /* should be i32 */
    if (expression->implicitType != NULL) {
        varconst = GenerateImplicitCast(codegen, varconst, expression->resolvedType, expression->implicitType);
    }
    char *afterType =
    LLVMPrintTypeToString(LLVMTypeOf(varconst));

    printf("after cast: %s\n", afterType);

    LLVMDisposeMessage(afterType);
    /* should be i32 */
    return varconst;
}

static int GenerateStatement(Codegen *codegen, Statement *statement) {
    printf(
    "GEN STMT ptr=%p type=%d line=%zu\n",
        (void *)statement,
        statement->type,
        statement->line
    );
    switch (statement->type) {
        case VARIABLE_DECLARATION_STATEMENT: {
            printf("1: starting var declaration\n");
            char *name = StringFromSlice(statement->statement->VariableDeclarationStatement.name, statement->statement->VariableDeclarationStatement.length);
            printf("%d", statement->statement->VariableDeclarationStatement.resolvedType->primitive);
            printf("2: generated initializer\n");
            // Insert into VarArray.
            LLVMTypeRef type = LLVMTypeFromType(codegen, statement->statement->VariableDeclarationStatement.resolvedType);
            LLVMValueRef location = LLVMBuildAlloca(codegen->builder, type, name);
            InsertIntoVarStorage(codegen->CurrentScope, name, location, *statement->statement->VariableDeclarationStatement.resolvedType);

            if (statement->statement->VariableDeclarationStatement.value != NULL) {
                LLVMValueRef evaluted = GenerateExpression(codegen, statement->statement->VariableDeclarationStatement.value);
                LLVMBuildStore(codegen->builder, evaluted, location);
            }
            return 1;
        }
        case VARIABLE_ASSIGNMENT_STATEMENT: {
            char *name = StringFromSlice(statement->statement->VariableAssignmentStatement.name, statement->statement->VariableAssignmentStatement.length);

            VariableStorageIndicator *variableStoragePointer = LookupVarStorage(codegen->CurrentScope, name);
            LLVMValueRef location = variableStoragePointer->storageLocation;
            LLVMValueRef evaluated = GenerateExpression(codegen, statement->statement->VariableAssignmentStatement.value);
            
            LLVMTypeRef expectedType =
                LLVMTypeFromType(
                    codegen,
                    &variableStoragePointer->type
                );

            LLVMTypeRef actualType =
                LLVMTypeOf(evaluated);

            char *expectedStr = LLVMPrintTypeToString(expectedType);
            char *actualStr = LLVMPrintTypeToString(actualType);

            LLVMBuildStore(codegen->builder, evaluated, location);
            return 1;
        }
        case ARRAY_ASSIGNMENT_STATEMENT: {
            char *name = StringFromSlice(statement->statement->ArrayAssignmentStatement.name, statement->statement->ArrayAssignmentStatement.length);

            VariableStorageIndicator *variableStoragePointer = LookupVarStorage(codegen->CurrentScope, name);
            LLVMValueRef pointer = variableStoragePointer->storageLocation;
            LLVMValueRef evaluated = GenerateExpression(codegen, statement->statement->ArrayAssignmentStatement.value);
            Type type = variableStoragePointer->type;
            for (size_t i = 0; i < statement->statement->ArrayAssignmentStatement.indices.length; i++) {
                LLVMValueRef index = GenerateExpression(codegen, &statement->statement->ArrayAssignmentStatement.indices.expressions[i]);
                printf("BEFORE GEP %zu\n", i);
                fflush(stdout);

                pointer = GenerateArrayElementPointer(codegen, pointer, &type, index);
                printf("AFTER GEP %zu\n", i);
                fflush(stdout);
                type = *type.array.elementType;
            }

            LLVMBuildStore(codegen->builder, evaluated, pointer);
            return 1;

        }
        case IF_STATEMENT: {
            //Generate New scope
            bool endExists;
            CodegenScope BodystatementScope;
            VariableStorageArr varStorage = {0};
            BodystatementScope.parent = codegen->CurrentScope;
            BodystatementScope.varStorage = varStorage;

            CodegenScope *currentScope = codegen->CurrentScope;
            codegen->CurrentScope = &BodystatementScope;

            LLVMBasicBlockRef body = LLVMAppendBasicBlockInContext(codegen->context, codegen->currentFunc, "if_body");
            LLVMBasicBlockRef end = LLVMAppendBasicBlockInContext(codegen->context, codegen->currentFunc, "if_end");
            LLVMBasicBlockRef elsebody;
            // Just getting it to recognise if (condition) {};
            LLVMValueRef condition = GenerateExpression(codegen, statement->statement->IfStatement.expression);
            if (statement->statement->IfStatement.elsebody != NULL) {
                elsebody = LLVMAppendBasicBlockInContext(codegen->context, codegen->currentFunc, "if_else");
                LLVMBuildCondBr(codegen->builder, condition, body, elsebody);
            } else {
                LLVMBuildCondBr(codegen->builder, condition, body, end);
                endExists = true;

            }

            LLVMPositionBuilderAtEnd(codegen->builder, body);

            for (size_t i = 0; i < statement->statement->IfStatement.body->length; i++) { 
                LLVMBasicBlockRef block = LLVMGetInsertBlock(codegen->builder);

                    if (LLVMGetBasicBlockTerminator(block) != NULL) {
                        break;
                    }

                    GenerateStatement(codegen, &statement->statement->IfStatement.body->statements[i]);
            }
            LLVMBasicBlockRef currentBlock = LLVMGetInsertBlock(codegen->builder);
            if (LLVMGetBasicBlockTerminator(currentBlock) == NULL) {
                LLVMBuildBr(codegen->builder, end);
                endExists = true;
            }
            codegen->CurrentScope = currentScope;
            if (statement->statement->IfStatement.elsebody != NULL) {
                CodegenScope elseScope;
                VariableStorageArr varStorage = {0};
                elseScope.parent = codegen->CurrentScope;
                elseScope.varStorage = varStorage;

                CodegenScope *currentScope = codegen->CurrentScope;
                codegen->CurrentScope = &elseScope;



                LLVMPositionBuilderAtEnd(codegen->builder, elsebody);
                for (size_t i = 0; i < statement->statement->IfStatement.elsebody->length; i++) {
                    LLVMBasicBlockRef block = LLVMGetInsertBlock(codegen->builder);

                    if (LLVMGetBasicBlockTerminator(block) != NULL) {
                        break;
                    }

                    GenerateStatement(codegen, &statement->statement->IfStatement.elsebody->statements[i]);
                }
                
                currentBlock = LLVMGetInsertBlock(codegen->builder);
                if (LLVMGetBasicBlockTerminator(currentBlock) == NULL) {
                    LLVMBuildBr(codegen->builder, end);
                    endExists = true;
                }
                codegen->CurrentScope = currentScope;
            }
            
            if (endExists) {
                LLVMPositionBuilderAtEnd(codegen->builder, end);

            } else {

                LLVMDeleteBasicBlock(end);
            }
            codegen->CurrentScope = currentScope;
            return 1;
        }
        case WHILE_LOOP: {
            CodegenScope BodystatementScope;
            VariableStorageArr varStorage = {0};
            BodystatementScope.parent = codegen->CurrentScope;
            BodystatementScope.varStorage = varStorage;

            CodegenScope *currentScope = codegen->CurrentScope;
            codegen->CurrentScope = &BodystatementScope;

            LLVMBasicBlockRef cond = LLVMAppendBasicBlockInContext(codegen->context, codegen->currentFunc, "while_cond");
            LLVMBasicBlockRef body = LLVMAppendBasicBlockInContext(codegen->context, codegen->currentFunc, "while_body");
            LLVMBasicBlockRef end = LLVMAppendBasicBlockInContext(codegen->context, codegen->currentFunc, "while_end");
            
            LLVMBuildBr(codegen->builder, cond);

            LLVMPositionBuilderAtEnd(codegen->builder, cond);
            printf("BEFORE COND \n");
            LLVMValueRef condition = GenerateExpression(codegen, statement->statement->WhileLoop.expression);
            printf("AFTER COND \n");
            
            LLVMBuildCondBr(codegen->builder, condition, body, end);
            LLVMPositionBuilderAtEnd(codegen->builder, body);

            for (size_t i = 0; i < statement->statement->WhileLoop.body->length; i++) {
                printf("Statement %zu \n", i);
                GenerateStatement(codegen, &statement->statement->WhileLoop.body->statements[i]);
                printf("Finished %zu \n", i);
            }
            LLVMBasicBlockRef current = LLVMGetInsertBlock(codegen->builder);
            if (LLVMGetBasicBlockTerminator(current) == NULL) {
                LLVMBuildBr(codegen->builder, cond);
            }
            LLVMPositionBuilderAtEnd(
                codegen->builder,
                end
            );
            codegen->CurrentScope = currentScope;
            return 1;
        }
        case FUNC_DECLARATION_STATEMENT: {
            char *name = StringFromSlice(statement->statement->FunctionDeclarationStatement.name, statement->statement->FunctionDeclarationStatement.length);

            FunctionStorageIndicator *functionPointer = LookupFuncStorage(codegen->FunctionArray, name);

            LLVMValueRef currentFunction = codegen->currentFunc;
            CodegenScope *currentScope = codegen->CurrentScope;

            LLVMBasicBlockRef previous = LLVMGetInsertBlock(codegen->builder);
            LLVMBasicBlockRef new = LLVMAppendBasicBlockInContext(codegen->context, functionPointer->function, "func_decl_entry");
            CodegenScope functionScope = {0};
            functionScope.parent = NULL;
            LLVMPositionBuilderAtEnd(codegen->builder, new);
            codegen->currentFunc = functionPointer->function;
            codegen->CurrentScope = &functionScope;
            for (size_t i = 0; i < statement->statement->FunctionDeclarationStatement.ParamList.length; i++) {
                LLVMValueRef param = LLVMGetParam(functionPointer->function, i);
                char *name = StringFromSlice(statement->statement->FunctionDeclarationStatement.ParamList.params[i].name, statement->statement->FunctionDeclarationStatement.ParamList.params[i].length);

                LLVMTypeRef type = LLVMTypeFromType(codegen, statement->statement->FunctionDeclarationStatement.ParamList.params[i].resolvedType);
                LLVMValueRef location = LLVMBuildAlloca(codegen->builder, type, name);
                InsertIntoVarStorage(codegen->CurrentScope, name, location, *statement->statement->FunctionDeclarationStatement.ParamList.params[i].resolvedType);
                LLVMBuildStore(codegen->builder, param, location);
            }

            for (size_t i = 0; i < statement->statement->FunctionDeclarationStatement.body->length; i++) {
                GenerateStatement(codegen, &statement->statement->FunctionDeclarationStatement.body->statements[i]);
            }
            if (statement->statement->FunctionDeclarationStatement.resolvedReturnType->primitive == VOID) {
                if (LLVMGetBasicBlockTerminator(new) == NULL) {
                    LLVMBuildRetVoid(codegen->builder);
                }
            }
            codegen->currentFunc = currentFunction;
            codegen->CurrentScope = currentScope;
            LLVMPositionBuilderAtEnd(codegen->builder, previous);
            return 1;

        }
        case RETURN_STATEMENT: {
            //Get return value return;
            LLVMValueRef returnValue = GenerateExpression(codegen, statement->statement->ReturnStatement.expression);
            if (statement->statement->ReturnStatement.expression == NULL) {
                LLVMBuildRetVoid(codegen->builder);
                return 1;
            }
            LLVMBuildRet(codegen->builder, returnValue);
            return 1;
        }
        case PRINT_STATEMENT: {

            LLVMValueRef expression = GenerateExpression(codegen, statement->statement->PrintStatement.expression);
            Type *type = statement->statement->PrintStatement.expression->implicitType ? statement->statement->PrintStatement.expression->implicitType : statement->statement->PrintStatement.expression->resolvedType;
            LLVMTypeRef returnType = LLVMVoidTypeInContext(codegen->context);
            LLVMValueRef printf_func;
            LLVMTypeRef params[1];

            if (type == NULL) {
    printf("PRINT ERROR: NULL type\n");
    break;
}

if (type->type != PRIMITIVE) {
    printf("PRINT ERROR: expected primitive, got type kind %d\n", type->type);
    break;
}
            switch (type->primitive) {

                case SIGNED_INT:{
                    printf_func = LLVMGetNamedFunction(codegen->module, "q_print_int");
                    params[0] = (LLVMTypeRef){LLVMInt32TypeInContext(codegen->context)};
                    break;
                }
                case UNSIGNED_INT:{
                    printf_func = LLVMGetNamedFunction(codegen->module, "q_print_uint");
                    params[0] = (LLVMTypeRef){LLVMInt32TypeInContext(codegen->context)};
                    break;
                }
                case SIGNED_LONG:{
                    printf_func = LLVMGetNamedFunction(codegen->module, "q_print_long");
                    params[0] = (LLVMTypeRef){LLVMInt64TypeInContext(codegen->context)};
                    break;
                }
                case UNSIGNED_LONG:{
                    printf_func = LLVMGetNamedFunction(codegen->module, "q_print_ulong");
                    params[0] = (LLVMTypeRef){LLVMInt64TypeInContext(codegen->context)};
                    break;
                }
                case FLOAT:{
                    printf_func = LLVMGetNamedFunction(codegen->module, "q_print_float");
                    params[0] = (LLVMTypeRef){LLVMFloatTypeInContext(codegen->context)};
                    break;
                }
                case DOUBLE:{
                    printf_func = LLVMGetNamedFunction(codegen->module, "q_print_double");
                    params[0] = (LLVMTypeRef){LLVMDoubleTypeInContext(codegen->context)};
                    break;
                }
                case CHAR:{
                    printf_func = LLVMGetNamedFunction(codegen->module, "q_print_char");
                    params[0] = (LLVMTypeRef){LLVMInt8TypeInContext(codegen->context)};
                    break;
                }
                case BOOL:{
                    printf_func = LLVMGetNamedFunction(codegen->module, "q_print_bool");
                    params[0] = (LLVMTypeRef){LLVMInt1TypeInContext(codegen->context)};
                    break;
                }
                default: {
                    printf("CODEGEN ERROR!!! MISSING PARAM SMH %d\n", type->primitive);
                    return 0;
                }
            }
            LLVMTypeRef funcType = LLVMFunctionType(returnType, params, 1, 0);
            LLVMBuildCall2(codegen->builder, funcType, printf_func, (LLVMValueRef[]){expression}, 1, "");
            break;
        }
        case EXPRESSION_CALL: {
            GenerateExpression(codegen, statement->statement->ExpressionStatement.expression);
            printf("FINISHED FULLY WITH EPXRESSION \n");
            return 1;
        }
    }
}

static int GenerateFunctions(Codegen *codegen, Statement *statement) {
    if (statement->type == FUNC_DECLARATION_STATEMENT) {
        // Sorting function return types.

        LLVMTypeRef returnType = LLVMTypeFromType(codegen, statement->statement->FunctionDeclarationStatement.resolvedReturnType);
        size_t paramNum = statement->statement->FunctionDeclarationStatement.ParamList.length;
        LLVMTypeRef paramTypeRefs[paramNum];
        
        for (size_t i = 0; i < paramNum; i++) {
            paramTypeRefs[i] = LLVMTypeFromType(codegen, statement->statement->FunctionDeclarationStatement.ParamList.params[i].resolvedType);
        }
        LLVMTypeRef functionType = LLVMFunctionType(returnType, paramTypeRefs, paramNum, 0);
        char *name = StringFromSlice(statement->statement->FunctionDeclarationStatement.name, statement->statement->FunctionDeclarationStatement.length);
        LLVMValueRef function = LLVMAddFunction(codegen->module, name, functionType);
        InsertIntoFuncStorage(codegen->FunctionArray, name, function, functionType);
        
    }   
    return 1;
}


int EmitObjectFile(Codegen *codegen, char *filename) {
    printf("EMITTING CODE :3\n");
    LLVMInitializeNativeTarget();
    LLVMInitializeNativeAsmPrinter();
    LLVMInitializeNativeAsmParser();
    printf("EMITTING CODE :3\n");

    char *triple = LLVMGetDefaultTargetTriple();


    LLVMTargetRef target;
    char *error = NULL;
    if (LLVMGetTargetFromTriple(triple, &target, &error)) {
        printf("%s", error);
        LLVMDisposeMessage(error);
    }

    printf("EMITTING CODE :3\n");
    LLVMTargetMachineRef targetMachine = LLVMCreateTargetMachine(target, triple, "generic", "", LLVMCodeGenLevelDefault, LLVMRelocDefault, LLVMCodeModelDefault);
    LLVMSetTarget(codegen->module, triple);

    LLVMTargetDataRef dataLayout = LLVMCreateTargetDataLayout(targetMachine);
    char *layoutString = LLVMCopyStringRepOfTargetData(dataLayout);
    LLVMSetDataLayout(codegen->module, layoutString);

    printf("EMITTING CODE :3\n");
    if (LLVMTargetMachineEmitToFile(targetMachine, codegen->module, "resultobj/output.o", LLVMObjectFile, &error)) {
        printf("%s", error);
        return 0;
    }
    if (error != NULL) {
        LLVMDisposeMessage(error);        // only if error is non-NULL
        return 0;
    }
    printf("EMITTING CODE :3\n");
    LLVMDisposeMessage(layoutString);
    LLVMDisposeMessage(triple);

    LLVMDisposeTargetData(dataLayout);
    LLVMDisposeTargetMachine(targetMachine);

    system("gcc resultobj/output.o resultobj/runtime.o -o resultbin/output.exe");
    return 1;
}

int CodegenRun(ASTArray *ast) {
    LLVMContextRef context = LLVMContextCreate();
    LLVMModuleRef module = LLVMModuleCreateWithNameInContext("mymodule", context);
    LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);
    Codegen codegen = {0};
    codegen.context = context;
    codegen.builder = builder;
    codegen.module = module;

    CodegenScope scope = {0};
    scope.parent = NULL;
    VariableStorageArr varArr = {0};
    scope.varStorage = varArr;

    FunctionStorageArr funcArray = {0};

    codegen.CurrentScope = &scope;
    codegen.FunctionArray = &funcArray;

    
    LLVMTypeRef mainReturnRef = LLVMInt32TypeInContext(context);
    LLVMTypeRef mainType = LLVMFunctionType(mainReturnRef, NULL, 0, 0);
    LLVMValueRef main = LLVMAddFunction(module, "main", mainType);
    LLVMBasicBlockRef entry = LLVMAppendBasicBlockInContext(context, main, "entry");
    
    // Declaring built in functions
    LLVMTypeRef paramsPrintInt[] = {LLVMInt32TypeInContext(context)};
    LLVMTypeRef returnType = LLVMVoidTypeInContext(context);
    LLVMTypeRef funcTypePrintInt = LLVMFunctionType(returnType, paramsPrintInt, 1, 0);
    LLVMAddFunction(module, "q_print_int", funcTypePrintInt);

    LLVMTypeRef paramsPrintUInt[] = {LLVMInt32TypeInContext(context)};
    LLVMTypeRef funcTypePrintUInt = LLVMFunctionType(returnType, paramsPrintUInt, 1, 0);
    LLVMAddFunction(module, "q_print_uint", funcTypePrintUInt);

    LLVMTypeRef paramsPrintLong[] = {LLVMInt64TypeInContext(context)};
    LLVMTypeRef funcTypePrintLong = LLVMFunctionType(returnType, paramsPrintLong, 1, 0);
    LLVMAddFunction(module, "q_print_long", funcTypePrintLong);

    LLVMTypeRef paramsPrintULong[] = {LLVMInt64TypeInContext(context)};
    LLVMTypeRef funcTypePrintULong = LLVMFunctionType(returnType, paramsPrintULong, 1, 0);
    LLVMAddFunction(module, "q_print_ulong", funcTypePrintULong);

    LLVMTypeRef paramsPrintChar[] = {LLVMInt8TypeInContext(context)};
    LLVMTypeRef funcTypePrintChar = LLVMFunctionType(returnType, paramsPrintChar, 1, 0);
    LLVMAddFunction(module, "q_print_char", funcTypePrintChar);

    LLVMTypeRef paramsPrintBool[] = {LLVMInt1TypeInContext(context)};
    LLVMTypeRef funcTypePrintBool = LLVMFunctionType(returnType, paramsPrintBool, 1, 0);
    LLVMAddFunction(module, "q_print_bool", funcTypePrintBool);
    
    LLVMTypeRef paramsPrintFloat[] = {LLVMFloatTypeInContext(context)};
    LLVMTypeRef funcTypePrintFloat = LLVMFunctionType(returnType, paramsPrintFloat, 1, 0);
    LLVMAddFunction(module, "q_print_float", funcTypePrintFloat);
    LLVMTypeRef paramsPrintDouble[] = {LLVMDoubleTypeInContext(context)};
    LLVMTypeRef funcTypePrintDouble = LLVMFunctionType(returnType, paramsPrintDouble, 1, 0);
    LLVMAddFunction(module, "q_print_double", funcTypePrintDouble);

    codegen.currentFunc = main;
    LLVMPositionBuilderAtEnd(builder, entry);

    for (size_t i = 0; i < ast->length; i++) {
        GenerateFunctions(&codegen, &ast->nodes[i]);
    }
    printf("%llu", funcArray.length);

    for (int i = 0; i < ast->length; i++) {
        Statement current = ast->nodes[i];
        if (!GenerateStatement(&codegen, &current)) {
            printf("ERROR!");
            return 0;
        }

    }
    printf("Finished generating everything lol");
    LLVMBuildRet(builder, LLVMConstInt(LLVMInt32TypeInContext(context), 0, 0));
    printf("Finishing everything return\n");
    EmitObjectFile(&codegen, "hello");
    printf("Finishing everything return\n");
    LLVMDumpModule(module);
    return 1;
}


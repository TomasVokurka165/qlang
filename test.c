#include <llvm-c/Core.h>
#include <stdio.h>

int main() {
    printf("STARTING\n");
    LLVMContextRef context = LLVMContextCreate();
    LLVMModuleRef module = LLVMModuleCreateWithNameInContext("my_module", context);

    LLVMBuilderRef builder = LLVMCreateBuilderInContext(context);
    printf("INITIALISED\n");
    LLVMTypeRef returnType = LLVMInt32TypeInContext(context);

    LLVMTypeRef functionType = LLVMFunctionType(returnType, NULL, 0, 0);

    printf("BEFORE MAIN\n");
    LLVMValueRef function = LLVMAddFunction(module, "main", functionType);
    printf("AFTER MAIN\n");




    LLVMBasicBlockRef entry = LLVMAppendBasicBlockInContext(context, function, "entry");
    LLVMTypeRef params[] = {returnType, returnType};

    LLVMTypeRef addfuncType = LLVMFunctionType(returnType, params, 2, 0);
    LLVMValueRef addfunc = LLVMAddFunction(module, "add", addfuncType);
    LLVMBasicBlockRef addfuncEntry = LLVMAppendBasicBlockInContext(context, addfunc, "add_entry");
    
    printf("AFTER DECLARATION AND NEW SCOPE.\n");
    LLVMPositionBuilderAtEnd(builder, addfuncEntry);
    printf("AT entry add func.\n");
    LLVMValueRef a = LLVMGetParam(addfunc, 0);
    LLVMValueRef b = LLVMGetParam(addfunc, 1);
    printf("GOT PARAMS\n");
    LLVMValueRef addition = LLVMBuildAdd(builder, a, b, "result");
    printf("FINISHED ADDITION\n");
    LLVMBuildRet(builder, addition);
    printf("AFTER RETURN\n");

    LLVMPositionBuilderAtEnd(builder, entry);
    LLVMValueRef numten = LLVMConstInt(LLVMInt32TypeInContext(context), 10, 0);
    LLVMValueRef numtwenty = LLVMConstInt(LLVMInt32TypeInContext(context), 20, 0);
    LLVMValueRef parameters[] = {numten, numtwenty};
    LLVMValueRef result = LLVMBuildCall2(builder, addfuncType, addfunc, parameters, 2, "return_result");
    LLVMBuildRet(builder, result);
    printf("FULL PROGRAM DONE.\n");

    LLVMPrintModuleToFile(module, "output.ll", NULL);
    LLVMDumpModule(module);
    LLVMDisposeBuilder(builder);
    LLVMDisposeModule(module);
    LLVMContextDispose(context);
    return 0;
}
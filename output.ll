; ModuleID = 'My_Module'
source_filename = "My_Module"

define i32 @main() {
entry:
  %x = alloca i32, align 4
  store i32 5, ptr %x, align 4
  %y = alloca i32, align 4
  store i32 3, ptr %y, align 4
  %result = alloca i32, align 4
  %x1 = load i32, ptr %x, align 4
  %y2 = load i32, ptr %y, align 4
  %0 = mul i32 %x1, %y2
  %1 = add i32 %0, 10
  store i32 %1, ptr %result, align 4
  %result3 = load i32, ptr %result, align 4
  call void @q_print_int(i32 %result3)
  %classify = call i8 @classify(i32 5)
  %classify4 = call i8 @classify(i32 5)
  call void @q_print_char(i8 %classify4)
  %classify5 = call i8 @classify(i32 42)
  %classify6 = call i8 @classify(i32 42)
  call void @q_print_char(i8 %classify6)
  %classify7 = call i8 @classify(i32 500)
  %classify8 = call i8 @classify(i32 500)
  call void @q_print_char(i8 %classify8)
  %factorial = call i32 @factorial(i32 5)
  call void @q_print_int(i32 %factorial)
  %sumTo = call i32 @sumTo(i32 10)
  call void @q_print_int(i32 %sumTo)
  %isBetween = call i1 @isBetween(i32 15, i32 10, i32 20)
  %isBetween9 = call i1 @isBetween(i32 15, i32 10, i32 20)
  call void @q_print_bool(i1 %isBetween9)
  %isBetween10 = call i1 @isBetween(i32 25, i32 10, i32 20)
  %isBetween11 = call i1 @isBetween(i32 25, i32 10, i32 20)
  call void @q_print_bool(i1 %isBetween11)
  %hello = alloca [5 x i8], align 1
  %array_literal = alloca [5 x i8], align 1
  %arr_ptr = getelementptr [5 x i8], ptr %array_literal, i32 0, i32 0
  store i8 104, ptr %arr_ptr, align 1
  %arr_ptr12 = getelementptr [5 x i8], ptr %array_literal, i32 0, i32 1
  store i8 101, ptr %arr_ptr12, align 1
  %arr_ptr13 = getelementptr [5 x i8], ptr %array_literal, i32 0, i32 2
  store i8 108, ptr %arr_ptr13, align 1
  %arr_ptr14 = getelementptr [5 x i8], ptr %array_literal, i32 0, i32 3
  store i8 108, ptr %arr_ptr14, align 1
  %arr_ptr15 = getelementptr [5 x i8], ptr %array_literal, i32 0, i32 4
  store i8 111, ptr %arr_ptr15, align 1
  %2 = load [5 x i8], ptr %array_literal, align 1
  store [5 x i8] %2, ptr %hello, align 1
  %i = alloca i32, align 4
  store i32 0, ptr %i, align 4
  br label %while_cond

while_cond:                                       ; preds = %while_body, %entry
  %i16 = load i32, ptr %i, align 4
  %3 = icmp ult i32 %i16, 5
  br i1 %3, label %while_body, label %while_end

while_body:                                       ; preds = %while_cond
  %i17 = load i32, ptr %i, align 4
  %arr_ptr18 = getelementptr [5 x i8], ptr %hello, i32 0, i32 %i17
  %hello19 = load i8, ptr %arr_ptr18, align 1
  %i20 = load i32, ptr %i, align 4
  %arr_ptr21 = getelementptr [5 x i8], ptr %hello, i32 0, i32 %i20
  %hello22 = load i8, ptr %arr_ptr21, align 1
  call void @q_print_char(i8 %hello22)
  %i23 = load i32, ptr %i, align 4
  %4 = add i32 %i23, 1
  store i32 %4, ptr %i, align 4
  br label %while_cond

while_end:                                        ; preds = %while_cond
  %numbers = alloca [5 x i32], align 4
  %array_literal24 = alloca [5 x i32], align 4
  %arr_ptr25 = getelementptr [5 x i32], ptr %array_literal24, i32 0, i32 0
  store i32 2, ptr %arr_ptr25, align 4
  %arr_ptr26 = getelementptr [5 x i32], ptr %array_literal24, i32 0, i32 1
  store i32 4, ptr %arr_ptr26, align 4
  %arr_ptr27 = getelementptr [5 x i32], ptr %array_literal24, i32 0, i32 2
  store i32 6, ptr %arr_ptr27, align 4
  %arr_ptr28 = getelementptr [5 x i32], ptr %array_literal24, i32 0, i32 3
  store i32 8, ptr %arr_ptr28, align 4
  %arr_ptr29 = getelementptr [5 x i32], ptr %array_literal24, i32 0, i32 4
  store i32 10, ptr %arr_ptr29, align 4
  %5 = load [5 x i32], ptr %array_literal24, align 4
  store [5 x i32] %5, ptr %numbers, align 4
  %arr_ptr30 = getelementptr [5 x i32], ptr %numbers, i32 0, i32 0
  %numbers31 = load i32, ptr %arr_ptr30, align 4
  %arr_ptr32 = getelementptr [5 x i32], ptr %numbers, i32 0, i32 1
  %numbers33 = load i32, ptr %arr_ptr32, align 4
  %6 = mul i32 %numbers33, 3
  %7 = add i32 %numbers31, %6
  %arr_ptr34 = getelementptr [5 x i32], ptr %numbers, i32 0, i32 2
  store i32 %7, ptr %arr_ptr34, align 4
  %arr_ptr35 = getelementptr [5 x i32], ptr %numbers, i32 0, i32 2
  %numbers36 = load i32, ptr %arr_ptr35, align 4
  call void @q_print_int(i32 %numbers36)
  %expressionValues = alloca [4 x i32], align 4
  %array_literal37 = alloca [4 x i32], align 4
  %arr_ptr38 = getelementptr [4 x i32], ptr %array_literal37, i32 0, i32 0
  store i32 10, ptr %arr_ptr38, align 4
  %arr_ptr39 = getelementptr [4 x i32], ptr %array_literal37, i32 0, i32 1
  store i32 20, ptr %arr_ptr39, align 4
  %arr_ptr40 = getelementptr [4 x i32], ptr %array_literal37, i32 0, i32 2
  store i32 30, ptr %arr_ptr40, align 4
  %arr_ptr41 = getelementptr [4 x i32], ptr %array_literal37, i32 0, i32 3
  store i32 40, ptr %arr_ptr41, align 4
  %8 = load [4 x i32], ptr %array_literal37, align 4
  store [4 x i32] %8, ptr %expressionValues, align 4
  %arrayExpressionTest = load [4 x i32], ptr %expressionValues, align 4
  %arrayExpressionTest42 = call i32 @arrayExpressionTest([4 x i32] %arrayExpressionTest, i32 1)
  call void @q_print_int(i32 %arrayExpressionTest42)
  %weights = alloca [5 x i32], align 4
  %array_literal43 = alloca [5 x i32], align 4
  %arr_ptr44 = getelementptr [5 x i32], ptr %array_literal43, i32 0, i32 0
  store i32 1, ptr %arr_ptr44, align 4
  %arr_ptr45 = getelementptr [5 x i32], ptr %array_literal43, i32 0, i32 1
  store i32 2, ptr %arr_ptr45, align 4
  %arr_ptr46 = getelementptr [5 x i32], ptr %array_literal43, i32 0, i32 2
  store i32 3, ptr %arr_ptr46, align 4
  %arr_ptr47 = getelementptr [5 x i32], ptr %array_literal43, i32 0, i32 3
  store i32 4, ptr %arr_ptr47, align 4
  %arr_ptr48 = getelementptr [5 x i32], ptr %array_literal43, i32 0, i32 4
  store i32 5, ptr %arr_ptr48, align 4
  %9 = load [5 x i32], ptr %array_literal43, align 4
  store [5 x i32] %9, ptr %weights, align 4
  %weightedSum = load [5 x i32], ptr %numbers, align 4
  %weightedSum49 = load [5 x i32], ptr %weights, align 4
  %weightedSum50 = call i32 @weightedSum([5 x i32] %weightedSum, [5 x i32] %weightedSum49)
  call void @q_print_int(i32 %weightedSum50)
  %array_literal51 = alloca [5 x i32], align 4
  %arr_ptr52 = getelementptr [5 x i32], ptr %array_literal51, i32 0, i32 0
  store i32 1, ptr %arr_ptr52, align 4
  %arr_ptr53 = getelementptr [5 x i32], ptr %array_literal51, i32 0, i32 1
  store i32 2, ptr %arr_ptr53, align 4
  %arr_ptr54 = getelementptr [5 x i32], ptr %array_literal51, i32 0, i32 2
  store i32 3, ptr %arr_ptr54, align 4
  %arr_ptr55 = getelementptr [5 x i32], ptr %array_literal51, i32 0, i32 3
  store i32 4, ptr %arr_ptr55, align 4
  %arr_ptr56 = getelementptr [5 x i32], ptr %array_literal51, i32 0, i32 4
  store i32 5, ptr %arr_ptr56, align 4
  %weightedSum57 = load [5 x i32], ptr %array_literal51, align 4
  %array_literal58 = alloca [5 x i32], align 4
  %arr_ptr59 = getelementptr [5 x i32], ptr %array_literal58, i32 0, i32 0
  store i32 5, ptr %arr_ptr59, align 4
  %arr_ptr60 = getelementptr [5 x i32], ptr %array_literal58, i32 0, i32 1
  store i32 4, ptr %arr_ptr60, align 4
  %arr_ptr61 = getelementptr [5 x i32], ptr %array_literal58, i32 0, i32 2
  store i32 3, ptr %arr_ptr61, align 4
  %arr_ptr62 = getelementptr [5 x i32], ptr %array_literal58, i32 0, i32 3
  store i32 2, ptr %arr_ptr62, align 4
  %arr_ptr63 = getelementptr [5 x i32], ptr %array_literal58, i32 0, i32 4
  store i32 1, ptr %arr_ptr63, align 4
  %weightedSum64 = load [5 x i32], ptr %array_literal58, align 4
  %weightedSum65 = call i32 @weightedSum([5 x i32] %weightedSum57, [5 x i32] %weightedSum64)
  call void @q_print_int(i32 %weightedSum65)
  %measurements = alloca [4 x float], align 4
  %array_literal66 = alloca [4 x float], align 4
  %arr_ptr67 = getelementptr [4 x float], ptr %array_literal66, i32 0, i32 0
  store float 2.000000e+00, ptr %arr_ptr67, align 4
  %arr_ptr68 = getelementptr [4 x float], ptr %array_literal66, i32 0, i32 1
  store float 4.000000e+00, ptr %arr_ptr68, align 4
  %arr_ptr69 = getelementptr [4 x float], ptr %array_literal66, i32 0, i32 2
  store float 6.000000e+00, ptr %arr_ptr69, align 4
  %arr_ptr70 = getelementptr [4 x float], ptr %array_literal66, i32 0, i32 3
  store float 8.000000e+00, ptr %arr_ptr70, align 4
  %10 = load [4 x float], ptr %array_literal66, align 4
  store [4 x float] %10, ptr %measurements, align 4
  %average = load [4 x float], ptr %measurements, align 4
  %average71 = call float @average([4 x float] %average)
  %average72 = load [4 x float], ptr %measurements, align 4
  %average73 = call float @average([4 x float] %average72)
  call void @q_print_float(float %average73)
  %mixed = alloca float, align 4
  store float 5.500000e+00, ptr %mixed, align 4
  %mixed74 = load float, ptr %mixed, align 4
  %11 = fmul float %mixed74, 2.000000e+00
  %mixed75 = load float, ptr %mixed, align 4
  %12 = fmul float %mixed75, 2.000000e+00
  call void @q_print_float(float %12)
  %temperature = alloca float, align 4
  store float 2.150000e+01, ptr %temperature, align 4
  %temperature76 = load float, ptr %temperature, align 4
  %13 = fcmp ugt float %temperature76, 2.000000e+01
  br i1 %13, label %if_body, label %if_else

if_body:                                          ; preds = %while_end
  call void @q_print_char(i8 119)
  br label %if_end

if_else:                                          ; preds = %while_end
  call void @q_print_char(i8 99)
  br label %if_end

if_end:                                           ; preds = %if_else, %if_body
  %truths = alloca [2 x i1], align 1
  %array_literal77 = alloca [2 x i1], align 1
  %arr_ptr78 = getelementptr [2 x i1], ptr %array_literal77, i32 0, i32 0
  store i1 false, ptr %arr_ptr78, align 1
  %arr_ptr79 = getelementptr [2 x i1], ptr %array_literal77, i32 0, i32 1
  store i1 true, ptr %arr_ptr79, align 1
  %14 = load [2 x i1], ptr %array_literal77, align 1
  store [2 x i1] %14, ptr %truths, align 1
  %arr_ptr80 = getelementptr [2 x i1], ptr %truths, i32 0, i32 0
  %truths81 = load i1, ptr %arr_ptr80, align 1
  %arr_ptr82 = getelementptr [2 x i1], ptr %truths, i32 0, i32 0
  %truths83 = load i1, ptr %arr_ptr82, align 1
  call void @q_print_bool(i1 %truths83)
  %arr_ptr84 = getelementptr [2 x i1], ptr %truths, i32 0, i32 1
  %truths85 = load i1, ptr %arr_ptr84, align 1
  %arr_ptr86 = getelementptr [2 x i1], ptr %truths, i32 0, i32 1
  %truths87 = load i1, ptr %arr_ptr86, align 1
  call void @q_print_bool(i1 %truths87)
  %original = alloca [3 x i32], align 4
  %array_literal88 = alloca [3 x i32], align 4
  %arr_ptr89 = getelementptr [3 x i32], ptr %array_literal88, i32 0, i32 0
  store i32 1, ptr %arr_ptr89, align 4
  %arr_ptr90 = getelementptr [3 x i32], ptr %array_literal88, i32 0, i32 1
  store i32 2, ptr %arr_ptr90, align 4
  %arr_ptr91 = getelementptr [3 x i32], ptr %array_literal88, i32 0, i32 2
  store i32 3, ptr %arr_ptr91, align 4
  %15 = load [3 x i32], ptr %array_literal88, align 4
  store [3 x i32] %15, ptr %original, align 4
  %modifyCopy = load [3 x i32], ptr %original, align 4
  %modifyCopy92 = call i32 @modifyCopy([3 x i32] %modifyCopy)
  call void @q_print_int(i32 %modifyCopy92)
  %arr_ptr93 = getelementptr [3 x i32], ptr %original, i32 0, i32 0
  %original94 = load i32, ptr %arr_ptr93, align 4
  call void @q_print_int(i32 %original94)
  ret i32 0
}

declare void @q_print_int(i32)

declare void @q_print_char(i8)

declare void @q_print_bool(i1)

declare void @q_print_float(float)

define i32 @factorial(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, ptr %n, align 4
  %n1 = load i32, ptr %n, align 4
  %1 = icmp ule i32 %n1, 1
  br i1 %1, label %if_body, label %if_else

if_body:                                          ; preds = %entry
  ret i32 1

if_else:                                          ; preds = %entry
  %n2 = load i32, ptr %n, align 4
  %n3 = load i32, ptr %n, align 4
  %2 = sub i32 %n3, 1
  %factorial = call i32 @factorial(i32 %2)
  %3 = mul i32 %n2, %factorial
  ret i32 %3
}

define i32 @sumTo(i32 %0) {
entry:
  %n = alloca i32, align 4
  store i32 %0, ptr %n, align 4
  %total = alloca i32, align 4
  %i = alloca i32, align 4
  store i32 1, ptr %i, align 4
  store i32 0, ptr %total, align 4
  br label %while_cond

while_cond:                                       ; preds = %while_body, %entry
  %i1 = load i32, ptr %i, align 4
  %n2 = load i32, ptr %n, align 4
  %1 = icmp ule i32 %i1, %n2
  br i1 %1, label %while_body, label %while_end

while_body:                                       ; preds = %while_cond
  %total3 = load i32, ptr %total, align 4
  %i4 = load i32, ptr %i, align 4
  %2 = add i32 %total3, %i4
  store i32 %2, ptr %total, align 4
  %i5 = load i32, ptr %i, align 4
  %3 = add i32 %i5, 1
  store i32 %3, ptr %i, align 4
  br label %while_cond

while_end:                                        ; preds = %while_cond
  %total6 = load i32, ptr %total, align 4
  ret i32 %total6
}

define i8 @classify(i32 %0) {
entry:
  %value = alloca i32, align 4
  store i32 %0, ptr %value, align 4
  %value1 = load i32, ptr %value, align 4
  %1 = icmp ult i32 %value1, 10
  br i1 %1, label %if_body, label %if_else

if_body:                                          ; preds = %entry
  ret i8 115

if_else:                                          ; preds = %entry
  %value2 = load i32, ptr %value, align 4
  %2 = icmp ult i32 %value2, 100
  br i1 %2, label %if_body3, label %if_else4

if_body3:                                         ; preds = %if_else
  ret i8 109

if_else4:                                         ; preds = %if_else
  ret i8 108
}

define float @average([4 x float] %0) {
entry:
  %values = alloca [4 x float], align 4
  store [4 x float] %0, ptr %values, align 4
  %total = alloca float, align 4
  store float 0.000000e+00, ptr %total, align 4
  %i = alloca i32, align 4
  store i32 0, ptr %i, align 4
  br label %while_cond

while_cond:                                       ; preds = %while_body, %entry
  %i1 = load i32, ptr %i, align 4
  %1 = icmp ult i32 %i1, 4
  br i1 %1, label %while_body, label %while_end

while_body:                                       ; preds = %while_cond
  %total2 = load float, ptr %total, align 4
  %i3 = load i32, ptr %i, align 4
  %arr_ptr = getelementptr [4 x float], ptr %values, i32 0, i32 %i3
  %values4 = load float, ptr %arr_ptr, align 4
  %2 = fadd float %total2, %values4
  store float %2, ptr %total, align 4
  %i5 = load i32, ptr %i, align 4
  %3 = add i32 %i5, 1
  store i32 %3, ptr %i, align 4
  br label %while_cond

while_end:                                        ; preds = %while_cond
  %total6 = load float, ptr %total, align 4
  %4 = fdiv float %total6, 4.000000e+00
  ret float %4
}

define i32 @weightedSum([5 x i32] %0, [5 x i32] %1) {
entry:
  %values = alloca [5 x i32], align 4
  store [5 x i32] %0, ptr %values, align 4
  %weights = alloca [5 x i32], align 4
  store [5 x i32] %1, ptr %weights, align 4
  %total = alloca i32, align 4
  store i32 0, ptr %total, align 4
  %i = alloca i32, align 4
  store i32 0, ptr %i, align 4
  br label %while_cond

while_cond:                                       ; preds = %while_body, %entry
  %i1 = load i32, ptr %i, align 4
  %2 = icmp ult i32 %i1, 5
  br i1 %2, label %while_body, label %while_end

while_body:                                       ; preds = %while_cond
  %total2 = load i32, ptr %total, align 4
  %i3 = load i32, ptr %i, align 4
  %arr_ptr = getelementptr [5 x i32], ptr %values, i32 0, i32 %i3
  %values4 = load i32, ptr %arr_ptr, align 4
  %i5 = load i32, ptr %i, align 4
  %arr_ptr6 = getelementptr [5 x i32], ptr %weights, i32 0, i32 %i5
  %weights7 = load i32, ptr %arr_ptr6, align 4
  %3 = mul i32 %values4, %weights7
  %4 = add i32 %total2, %3
  store i32 %4, ptr %total, align 4
  %i8 = load i32, ptr %i, align 4
  %5 = add i32 %i8, 1
  store i32 %5, ptr %i, align 4
  br label %while_cond

while_end:                                        ; preds = %while_cond
  %total9 = load i32, ptr %total, align 4
  ret i32 %total9
}

define i1 @isBetween(i32 %0, i32 %1, i32 %2) {
entry:
  %value = alloca i32, align 4
  store i32 %0, ptr %value, align 4
  %lower = alloca i32, align 4
  store i32 %1, ptr %lower, align 4
  %upper = alloca i32, align 4
  store i32 %2, ptr %upper, align 4
  %value1 = load i32, ptr %value, align 4
  %lower2 = load i32, ptr %lower, align 4
  %3 = icmp uge i32 %value1, %lower2
  br i1 %3, label %if_body, label %if_else

if_body:                                          ; preds = %entry
  %value3 = load i32, ptr %value, align 4
  %upper4 = load i32, ptr %upper, align 4
  %4 = icmp ule i32 %value3, %upper4
  br i1 %4, label %if_body5, label %if_else6

if_else:                                          ; preds = %entry
  ret i1 false

if_body5:                                         ; preds = %if_body
  ret i1 true

if_else6:                                         ; preds = %if_body
  ret i1 false
}

define i32 @arrayExpressionTest([4 x i32] %0, i32 %1) {
entry:
  %values = alloca [4 x i32], align 4
  store [4 x i32] %0, ptr %values, align 4
  %index = alloca i32, align 4
  store i32 %1, ptr %index, align 4
  %index1 = load i32, ptr %index, align 4
  %arr_ptr = getelementptr [4 x i32], ptr %values, i32 0, i32 %index1
  %values2 = load i32, ptr %arr_ptr, align 4
  %index3 = load i32, ptr %index, align 4
  %2 = add i32 %index3, 1
  %arr_ptr4 = getelementptr [4 x i32], ptr %values, i32 0, i32 %2
  %values5 = load i32, ptr %arr_ptr4, align 4
  %3 = mul i32 %values5, 2
  %4 = add i32 %values2, %3
  ret i32 %4
}

define i32 @modifyCopy([3 x i32] %0) {
entry:
  %values = alloca [3 x i32], align 4
  store [3 x i32] %0, ptr %values, align 4
  %arr_ptr = getelementptr [3 x i32], ptr %values, i32 0, i32 0
  store i32 999, ptr %arr_ptr, align 4
  %arr_ptr1 = getelementptr [3 x i32], ptr %values, i32 0, i32 0
  %values2 = load i32, ptr %arr_ptr1, align 4
  ret i32 %values2
}

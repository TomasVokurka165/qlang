fn int add(int a, int b) {
    return a + b;
}

fn int power(int base, int exponent) {
    int result = 1;
    int i = 0;

    while (i < exponent) {
        result = result * base;
        i = i + 1;
    }

    return result;
}

fn int factorial(int value) {
    if (value <= 1) {
        return 1;
    }

    return value * factorial(value - 1);
}

fn int fibonacci(int value) {
    if (value <= 1) {
        return value;
    }

    return fibonacci(value - 1) + fibonacci(value - 2);
}

fn int gcd(int a, int b) {
    while (b != 0) {
        int remainder = a - (a / b) * b;

        a = b;
        b = remainder;
    }

    return a;
}

fn bool isEven(int value) {
    return value / 2 * 2 == value;
}

fn int classify(int value) {
    if (value < 25) {
        return 1;
    }
    elf (value < 100) {
        return 2;
    }
    else {
        return 3;
    }
}

fn int sumArray(int[6] values) {
    int total = 0;
    int i = 0;

    while (i < 6) {
        total = total + values[i];
        i = i + 1;
    }

    return total;
}

fn int weightedArray(int[6] values) {
    int total = 0;
    int i = 0;

    while (i < 6) {
        total = total + values[i] * (i + 1);
        i = i + 1;
    }

    return total;
}

fn int mutateArrayCopy(int[6] values) {
    values[0] = 100;
    values[5] = values[0] + values[1];

    return sumArray(values);
}

fn int sumMatrix(int[2][3] matrix) {
    int total = 0;
    int row = 0;

    while (row < 2) {
        int column = 0;

        while (column < 3) {
            total = total + matrix[row][column];
            column = column + 1;
        }

        row = row + 1;
    }

    return total;
}

fn int weightedMatrix(int[2][3] matrix) {
    int total = 0;
    int row = 0;

    while (row < 2) {
        int column = 0;

        while (column < 3) {
            total =
                total +
                matrix[row][column] *
                (row + 1) *
                (column + 1);

            column = column + 1;
        }

        row = row + 1;
    }

    return total;
}

fn int matrixDiagonal(int[2][3] matrix) {
    return matrix[0][0] + matrix[1][1];
}

fn int mutateMatrixCopy(int[2][3] matrix) {
    matrix[0][0] = 50;
    matrix[1][2] = matrix[0][0] + matrix[0][1];

    return sumMatrix(matrix);
}

fn bool validateMatrix(int[2][3] matrix) {
    int sum = sumMatrix(matrix);
    int weighted = weightedMatrix(matrix);

    return
        sum == 21 &&
        weighted == 78 &&
        matrixDiagonal(matrix) == 6 &&
        isEven(weighted);
}

fn float multiplyFloat(float a, float b) {
    return a * b;
}

fn double combineDouble(double a, double b) {
    return a + b;
}

fn char chooseChar(bool condition, char first, char second) {
    if (condition) {
        return first;
    }
    else {
        return second;
    }
}

fn int combinedCalculation(int[6] values, int[2][3] matrix) {
    int arrayResult = weightedArray(values);
    int matrixResult = weightedMatrix(matrix);
    int recursiveResult = factorial(5);

    return arrayResult + matrixResult + recursiveResult;
}

fn int main() {
    int[6] values = [2, 4, 6, 8, 10, 12];

    int[2][3] matrix = [
        [1, 2, 3],
        [4, 5, 6]
    ];

    print(sumArray(values));
    print('|');

    print(weightedArray(values));
    print('|');

    print(mutateArrayCopy(values));
    print('|');

    print(values[0]);
    print('|');

    print(sumMatrix(matrix));
    print('|');

    print(weightedMatrix(matrix));
    print('|');

    print(matrixDiagonal(matrix));
    print('|');

    print(mutateMatrixCopy(matrix));
    print('|');

    print(matrix[0][0]);
    print('|');

    matrix[1][2] = add(matrix[0][2], values[5]);

    print(matrix[1][2]);
    print('|');

    print(sumMatrix(matrix));
    print('|');

    print(factorial(6));
    print('|');

    print(fibonacci(8));
    print('|');

    print(power(3, 4));
    print('|');

    print(gcd(84, 30));
    print('|');

    print(classify(weightedMatrix(matrix)));
    print('|');

    print(validateMatrix([
        [1, 2, 3],
        [4, 5, 6]
    ]));
    print('|');

    bool logicalResult =
        sumArray(values) == 42 &&
        factorial(5) == 120 &&
        fibonacci(8) == 21;

    print(logicalResult);
    print('|');

    bool alternateResult =
        sumArray(values) < 10 ||
        matrixDiagonal(matrix) == 6;

    print(alternateResult);
    print('|');

    uint unsignedValue = 4000000000;
    long longValue = 5000000000;
    ulong unsignedLongValue = 10000000000;

    print(unsignedValue);
    print('|');

    print(longValue);
    print('|');

    print(unsignedLongValue);
    print('|');

    float floatResult = multiplyFloat(2.5, 4.0);
    double doubleResult = combineDouble(7.25, 2.75);

    print(floatResult);
    print('|');

    print(doubleResult);
    print('|');

    char selected = chooseChar(validateMatrix([
        [1, 2, 3],
        [4, 5, 6]
    ]), 'Q', 'X');

    print(selected);
    print('|');

    print(combinedCalculation(values, [
        [1, 2, 3],
        [4, 5, 6]
    ]));

    return 0;
}

main();
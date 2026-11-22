fn int factorial(int n) {
    if (n <= 1) {
        return 1;
    } else {
        return n * factorial(n - 1);
    }
}

fn int sumTo(int n) {
    int total;
    int i = 1;

    total = 0;

    while (i <= n) {
        total = total + i;
        i = i + 1;
    }

    return total;
}

fn char classify(int value) {
    if (value < 10) {
        return 's';
    } elf (value < 100) {
        return 'm';
    } else {
        return 'l';
    }
}

fn float average(float[4] values) {
    float total = 0.0;
    int i = 0;

    while (i < 4) {
        total = total + values[i];
        i = i + 1;
    }

    return total / 4;
}

fn int weightedSum(int[5] values, int[5] weights) {
    int total = 0;
    int i = 0;

    while (i < 5) {
        total = total + values[i] * weights[i];
        i = i + 1;
    }

    return total;
}

fn bool isBetween(int value, int lower, int upper) {
    if (value >= lower) {
        if (value <= upper) {
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}

fn int arrayExpressionTest(int[4] values, int index) {
    return values[index] + values[index + 1] * 2;
}

fn int modifyCopy(int[3] values) {
    values[0] = 999;
    return values[0];
}


int x = 5;
int y = 3;
int result;

result = x * y + 10;

print(result);


print(classify(5));
print(classify(42));
print(classify(500));


print(factorial(5));


print(sumTo(10));


print(isBetween(15, 10, 20));
print(isBetween(25, 10, 20));


char[5] hello = ['h', 'e', 'l', 'l', 'o'];

int i = 0;

while (i < 5) {
    print(hello[i]);
    i = i + 1;
}

int[5] numbers = [2, 4, 6, 8, 10];

numbers[2] = numbers[0] + numbers[1] * 3;

print(numbers[2]);


int[4] expressionValues = [10, 20, 30, 40];

print(arrayExpressionTest(expressionValues, 1));

int[5] weights = [1, 2, 3, 4, 5];

print(weightedSum(numbers, weights));

print(weightedSum(
    [1, 2, 3, 4, 5],
    [5, 4, 3, 2, 1]
));


float[4] measurements = [2.0, 4.0, 6.0, 8.0];

print(average(measurements));

float mixed = 2 + 3.5;
print(mixed * 2);


float temperature = 21.5;

if (temperature > 20) {
    print('w');
} else {
    print('c');
}


bool[2] truths = [false, true];

print(truths[0]);
print(truths[1]);


int[3] original = [1, 2, 3];

print(modifyCopy(original));
print(original[0]);
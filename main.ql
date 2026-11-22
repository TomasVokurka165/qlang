/* 1. Literals, negative numbers, and assignment */
float a = 3.5;
float b = -1.25;
float sum = a + b;
print("Sum (expected 2.25): " + sum);

/* 2. Mixed int and float arithmetic */
int whole = 4;
float mixed = whole * 2.5;
print("Mixed (expected 10.0): " + mixed);

/* 3. Comparisons */
if (a > b & mixed == 10.0) {
    print("Comparisons: PASS");
} else {
    print("Comparisons: FAIL");
}

/* 4. Functions taking and returning floats */
fn float average(float x, float y) {
    return (x + y) / 2.0;
}
print("Average (expected 1.125): " + average(a, b));

/* 5. User input test (try typing 2.5 when prompted) */
float user_val = input("Enter a decimal like 2.5: ");
print("Doubled input: " + (user_val * 2.0));

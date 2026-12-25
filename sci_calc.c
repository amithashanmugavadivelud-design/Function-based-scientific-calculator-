/*
 * Function Based Scientific Calculator
 * Concepts: functions, recursion, math library, input validation
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

/* ---------- function prototypes ---------- */
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double power(double base, int exp);
double factorial(int n);
int    gcd(int a, int b);
double toRadians(double degrees);
double readNumber(const char *prompt);
int    readInteger(const char *prompt);
void   showMenu(void);
void   calculate(int choice);

double add(double a, double b)      { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }

/* recursive power by repeated squaring */
double power(double base, int exp)
{
    double half;
    if (exp == 0)
        return 1.0;
    if (exp < 0)
        return 1.0 / power(base, -exp);
    half = power(base, exp / 2);
    return (exp % 2 == 0) ? half * half : base * half * half;
}

/* recursive factorial */
double factorial(int n)
{
    if (n <= 1)
        return 1.0;
    return n * factorial(n - 1);
}

/* recursive Euclidean algorithm */
int gcd(int a, int b)
{
    if (b == 0)
        return abs(a);
    return gcd(b, a % b);
}

double toRadians(double degrees)
{
    return degrees * PI / 180.0;
}

double readNumber(const char *prompt)
{
    double x;
    int c;
    printf("%s", prompt);
    while (scanf("%lf", &x) != 1) {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        if (c == EOF)
            exit(0);
        printf("Invalid input. %s", prompt);
    }
    return x;
}

int readInteger(const char *prompt)
{
    double x = readNumber(prompt);
    while (x != floor(x) || fabs(x) > 10000)
        x = readNumber("Enter a whole number (max 10000): ");
    return (int)x;
}

void showMenu(void)
{
    printf("\n===== SCIENTIFIC CALCULATOR =====\n");
    printf(" 1. Add            2. Subtract\n");
    printf(" 3. Multiply       4. Divide\n");
    printf(" 5. Power          6. Square root\n");
    printf(" 7. Factorial      8. GCD\n");
    printf(" 9. Sine          10. Cosine\n");
    printf("11. Tangent       12. Log base 10\n");
    printf("13. Natural log    0. Exit\n");
}

void calculate(int choice)
{
    double a, b, x;
    int n, m;

    switch (choice) {
    case 1: case 2: case 3: case 4:
        a = readNumber("Enter first number : ");
        b = readNumber("Enter second number: ");
        if (choice == 1)
            printf("Result = %.4f\n", add(a, b));
        else if (choice == 2)
            printf("Result = %.4f\n", subtract(a, b));
        else if (choice == 3)
            printf("Result = %.4f\n", multiply(a, b));
        else if (b == 0)
            printf("Error: cannot divide by zero.\n");
        else
            printf("Result = %.4f\n", a / b);
        break;
    case 5:
        a = readNumber("Enter base : ");
        n = readInteger("Enter whole number exponent: ");
        if (a == 0 && n < 0)
            printf("Error: cannot divide by zero.\n");
        else
            printf("Result = %.4f\n", power(a, n));
        break;
    case 6:
        x = readNumber("Enter number: ");
        if (x < 0)
            printf("Error: number must not be negative.\n");
        else
            printf("Result = %.4f\n", sqrt(x));
        break;
    case 7:
        n = readInteger("Enter n: ");
        if (n < 0 || n > 170)
            printf("Error: n must be from 0 to 170.\n");
        else
            printf("Result = %.10g\n", factorial(n));
        break;
    case 8:
        n = readInteger("Enter first integer : ");
        m = readInteger("Enter second integer: ");
        printf("Result = %d\n", gcd(n, m));
        break;
    case 9: case 10: case 11:
        x = toRadians(readNumber("Enter angle in degrees: "));
        if (choice == 9)
            printf("Result = %.4f\n", sin(x));
        else if (choice == 10)
            printf("Result = %.4f\n", cos(x));
        else if (fabs(cos(x)) < 1e-9)
            printf("Error: tangent is undefined.\n");
        else
            printf("Result = %.4f\n", tan(x));
        break;
    case 12: case 13:
        x = readNumber("Enter number: ");
        if (x <= 0)
            printf("Error: number must be positive.\n");
        else
            printf("Result = %.4f\n", choice == 12 ? log10(x) : log(x));
        break;
    default:
        printf("Invalid choice. Try again.\n");
    }
}

int main(void)
{
    int choice;

    do {
        showMenu();
        choice = readInteger("Enter your choice: ");
        if (choice != 0)
            calculate(choice);
    } while (choice != 0);

    printf("Thank you.\n");
    return 0;
}

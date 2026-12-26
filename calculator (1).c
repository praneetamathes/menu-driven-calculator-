/*
 * Menu-Driven Calculator
 * Concepts: functions, structures, pointers, file handling, error handling
 */
#include <stdio.h>

#define FILE_NAME "history.dat"

typedef struct {
    double a, b, result;
    char   op;
} Calculation;

/* ---------- function prototypes ---------- */
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double power(double base, int exp);
int    calculate(int choice, Calculation *c);
void   saveHistory(const Calculation *c);
void   showHistory(void);
void   printCalculation(const Calculation *c);
void   clearInput(void);

double add(double a, double b)      { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }

double power(double base, int exp)
{
    double r = 1;
    int i, n = (exp < 0) ? -exp : exp;

    for (i = 0; i < n; i++)
        r *= base;
    return (exp < 0) ? 1 / r : r;
}

/* throws away the rest of the input line */
void clearInput(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
        ;
}

/* reads two numbers, fills c and returns 1 on success, 0 on error */
int calculate(int choice, Calculation *c)
{
    printf("Enter first number  : ");
    if (scanf("%lf", &c->a) != 1) {
        printf("Error: invalid number.\n");
        clearInput();
        return 0;
    }
    printf("Enter second number : ");
    if (scanf("%lf", &c->b) != 1) {
        printf("Error: invalid number.\n");
        clearInput();
        return 0;
    }

    switch (choice) {
        case 1: c->op = '+'; c->result = add(c->a, c->b);      break;
        case 2: c->op = '-'; c->result = subtract(c->a, c->b); break;
        case 3: c->op = '*'; c->result = multiply(c->a, c->b); break;
        case 4:
            if (c->b == 0) {
                printf("Error: division by zero.\n");
                return 0;
            }
            c->op = '/'; c->result = c->a / c->b;
            break;
        case 5:
            if (c->a != (int)c->a || c->b != (int)c->b) {
                printf("Error: modulus needs whole numbers.\n");
                return 0;
            }
            if ((int)c->b == 0) {
                printf("Error: division by zero.\n");
                return 0;
            }
            c->op = '%'; c->result = (int)c->a % (int)c->b;
            break;
        case 6:
            if (c->b != (int)c->b) {
                printf("Error: exponent must be a whole number.\n");
                return 0;
            }
            if (c->a == 0 && c->b < 0) {
                printf("Error: division by zero.\n");
                return 0;
            }
            c->op = '^'; c->result = power(c->a, (int)c->b);
            break;
    }
    return 1;
}

void printCalculation(const Calculation *c)
{
    printf("%g %c %g = %g\n", c->a, c->op, c->b, c->result);
}

void saveHistory(const Calculation *c)
{
    FILE *fp = fopen(FILE_NAME, "ab");

    if (fp == NULL) {
        printf("Error: cannot open history file.\n");
        return;
    }
    fwrite(c, sizeof(Calculation), 1, fp);
    fclose(fp);
}

void showHistory(void)
{
    Calculation c;
    int count = 0;
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No history found.\n");
        return;
    }
    printf("\n--------- HISTORY ---------\n");
    while (fread(&c, sizeof(Calculation), 1, fp) == 1) {
        printf("%d. ", ++count);
        printCalculation(&c);
    }
    fclose(fp);
    printf("---------------------------\n");
}

int main(void)
{
    int choice;
    Calculation c;

    do {
        printf("\n===== MENU-DRIVEN CALCULATOR =====\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. Modulus\n");
        printf("6. Power\n");
        printf("7. View history\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            if (feof(stdin))
                break;
            clearInput();
            choice = 0;
        }
        switch (choice) {
            case 1: case 2: case 3:
            case 4: case 5: case 6:
                if (calculate(choice, &c)) {
                    printf("Result: ");
                    printCalculation(&c);
                    saveHistory(&c);
                }
                break;
            case 7: showHistory();          break;
            case 8: printf("Thank you.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 8);
    return 0;
}

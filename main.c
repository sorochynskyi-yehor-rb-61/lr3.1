#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Прототипи власних функцій (без глобальних змінних) */
double math_function(double x);
double derivative_function(double x);

unsigned int input_mode(void);
void input_by_count(double *x1, double *x2, unsigned int *n);
void input_by_step(double *x1, double *x2, double *delta);

void print_header_info(int mode, double x1, double x2, unsigned int n, double delta);
void print_function_table(double x1, double x2, unsigned int n, double delta, int use_step);
void print_derivative_table(double x1, double x2, unsigned int n, double delta, int use_step);

int main(void)
{
    unsigned int mode;
    double x1 = 0.0, x2 = 0.0, delta = 0.0;
    unsigned int n = 0;

    mode = input_mode();

    if (mode == 0) {
        printf("Exit program.\n");
        return 0;
    }

    if (mode == 1) {
        input_by_count(&x1, &x2, &n);
        print_header_info(1, x1, x2, n, 0.0);
        print_function_table(x1, x2, n, 0.0, 0);
        print_derivative_table(x1, x2, n, 0.0, 0);
    } else {
        input_by_step(&x1, &x2, &delta);
        print_header_info(2, x1, x2, 0, delta);
        print_function_table(x1, x2, 0, delta, 1);
        print_derivative_table(x1, x2, 0, delta, 1);
    }

    return 0;
}

/* Вихідна функція f(x) — замініть на свій варіант */
double math_function(double x)
{
    return 2.0 * pow(x, 3) - 0.2 * pow(x, 2) + 0.5 * x + 3.0;
}

/* Перша похідна f'(x) — замініть на похідну свого варіанта */
double derivative_function(double x)
{
    return 6.0 * pow(x, 2) - 0.4 * x + 0.5;
}

/* Вибір режиму введення даних з валідацією (do...while) */
unsigned int input_mode(void)
{
    unsigned int choice;
    int status;

    do {
        printf("\n=== LAB 3. PART 1: FUNCTION & DERIVATIVE TABLE ===\n");
        printf("1 - Input X1, X2, N (number of points)\n");
        printf("2 - Input X1, X2, delta (step)\n");
        printf("0 - Exit\n");
        printf("Choice: ");

        status = scanf("%u", &choice);
        while (getchar() != '\n'); /* очищення буфера вводу */

        if (status != 1 || choice > 2) {
            printf("Invalid input! Enter 0, 1, or 2.\n");
            choice = 99;
        }
    } while (choice > 2);

    return choice;
}

/* Варіант 1: введення X1, X2 та N */
void input_by_count(double *x1, double *x2, unsigned int *n)
{
    int status;

    do {
        printf("Enter X1 and X2 (X1 != X2): ");
        status = scanf("%lf %lf", x1, x2);
        while (getchar() != '\n');
        if (status != 2 || *x1 == *x2) {
            printf("Error: enter two valid numbers with X1 != X2.\n");
        }
    } while (status != 2 || *x1 == *x2);

    do {
        printf("Enter number of points N (N >= 2): ");
        status = scanf("%u", n);
        while (getchar() != '\n');
        if (status != 1 || *n < 2) {
            printf("Error: N must be an integer >= 2.\n");
        }
    } while (status != 1 || *n < 2);
}

/* Варіант 2: введення X1, X2 та delta */
void input_by_step(double *x1, double *x2, double *delta)
{
    int status;

    do {
        printf("Enter X1 and X2 (X1 != X2): ");
        status = scanf("%lf %lf", x1, x2);
        while (getchar() != '\n');
        if (status != 2 || *x1 == *x2) {
            printf("Error: enter two valid numbers with X1 != X2.\n");
        }
    } while (status != 2 || *x1 == *x2);

    do {
        printf("Enter step delta (delta > 0): ");
        status = scanf("%lf", delta);
        while (getchar() != '\n');
        if (status != 1 || *delta <= 0.0) {
            printf("Error: delta must be greater than 0.\n");
        }
    } while (status != 1 || *delta <= 0.0);
}

/* Вивід вхідних параметрів перед таблицями */
void print_header_info(int mode, double x1, double x2, unsigned int n, double delta)
{
    printf("\n--- Input parameters ---\n");
    printf("X1 = %.6lf, X2 = %.6lf\n", x1, x2);
    if (mode == 1) {
        printf("Mode: by count, N = %u\n", n);
    } else {
        printf("Mode: by step, delta = %.6lf\n", delta);
    }
}

/* Таблиця значень функції f(x) */
void print_function_table(double x1, double x2, unsigned int n, double delta, int use_step)
{
    unsigned int idx = 1;
    double x, step;

    printf("\nTable f(x):\n");
    printf("+-------+---------------+-----------------+\n");
    printf("| Point |       x       |      f(x)       |\n");
    printf("+-------+---------------+-----------------+\n");

    if (!use_step) {
        step = (x2 - x1) / (double)(n - 1);
        for (unsigned int i = 0; i < n; i++) {
            x = x1 + i * step;
            printf("| %5u | %13.6lf | %15.6lf |\n", idx++, x, math_function(x));
        }
    } else {
        double signed_step = (x2 >= x1) ? fabs(delta) : -fabs(delta);
        x = x1;
        if (signed_step > 0.0) {
            while (x <= x2 + 1e-12) {
                printf("| %5u | %13.6lf | %15.6lf |\n", idx++, x, math_function(x));
                x += signed_step;
            }
        } else {
            while (x >= x2 - 1e-12) {
                printf("| %5u | %13.6lf | %15.6lf |\n", idx++, x, math_function(x));
                x += signed_step;
            }
        }
    }

    printf("+-------+---------------+-----------------+\n");
}

/* Таблиця значень похідної f'(x) */
void print_derivative_table(double x1, double x2, unsigned int n, double delta, int use_step)
{
    unsigned int idx = 1;
    double x, step;

    printf("\nTable f'(x):\n");
    printf("+-------+---------------+-----------------+\n");
    printf("| Point |       x       |      f'(x)      |\n");
    printf("+-------+---------------+-----------------+\n");

    if (!use_step) {
        step = (x2 - x1) / (double)(n - 1);
        for (unsigned int i = 0; i < n; i++) {
            x = x1 + i * step;
            printf("| %5u | %13.6lf | %15.6lf |\n", idx++, x, derivative_function(x));
        }
    } else {
        double signed_step = (x2 >= x1) ? fabs(delta) : -fabs(delta);
        x = x1;
        if (signed_step > 0.0) {
            while (x <= x2 + 1e-12) {
                printf("| %5u | %13.6lf | %15.6lf |\n", idx++, x, derivative_function(x));
                x += signed_step;
            }
        } else {
            while (x >= x2 - 1e-12) {
                printf("| %5u | %13.6lf | %15.6lf |\n", idx++, x, derivative_function(x));
                x += signed_step;
            }
        }
    }

    printf("+-------+---------------+-----------------+\n");
}

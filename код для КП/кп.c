#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define EPS 1e-6
#define MAX_ITER 100

double f(double x);
void calculate_value(void);
void build_table(void);
void find_x_by_y(void);
void calculate_derivative(void);
void calculate_integral(void);

int main(void)
{
    setlocale(LC_ALL, "RUS");
    int choice;

    do
    {
        printf("\n--- МЕНЮ ---\n");
        printf("1. Значение в точке\n");
        printf("2. Таблица значений\n");
        printf("3. Интеграл (метод трапеций)\n");
        printf("4. Поиск X по Y\n");
        printf("5. Производная в точке\n");
        printf("0. Выход\n");
        printf("Выберите: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1: calculate_value(); break;
        case 2: build_table(); break;
        case 3: calculate_integral(); break;
        case 4: find_x_by_y(); break;
        case 5: calculate_derivative(); break;
        case 0: printf("Выход.\n"); break;
        default: printf("Неверный выбор!\n");
        }
    } while (choice != 0);

    return 0;
}

double f(double x)
{
    if (x < -0.5)
        return sin(2 * x) / x;
    else if (x < 0)
        return exp(1 / x);
    else
    {
        double sum = 0, fact = 1;
        for (int n = 0; n <= 4; n++)
        {
            if (n > 0) fact *= n;
            sum += pow(-1, n) * pow(x, 2 * n) / sqrt(fact);
        }
        return sum;
    }
}

void calculate_value(void)
{
    double x;
    printf("\nВведите x: ");
    scanf("%lf", &x);
    printf("f(%.4f) = %.6f\n", x, f(x));
}

void build_table(void)
{
    double start, end, step;
    int steps;

    printf("\nНачало интервала: ");
    scanf("%lf", &start);
    printf("Конец интервала: ");
    scanf("%lf", &end);
    printf("Количество шагов: ");
    scanf("%d", &steps);

    if (steps <= 0) { printf("Ошибка!\n"); return; }

    step = (end - start) / steps;
    printf("\n|     x     |    f(x)    |\n");
    printf("|-----------|------------|\n");

    for (int i = 0; i <= steps; i++)
    {
        double x = start + i * step;
        printf("| %9.4f | %10.6f |\n", x, f(x));
    }
}

void calculate_integral(void)
{
    double a, b, sum = 0, step;
    int n;

    printf("\nНачало интервала: ");
    scanf("%lf", &a);
    printf("Конец интервала: ");
    scanf("%lf", &b);
    printf("Количество разбиений: ");
    scanf("%d", &n);

    if (n <= 0 || a >= b) { printf("Ошибка!\n"); return; }

    step = (b - a) / n;

    for (int i = 0; i <= n; i++)
    {
        double x = a + i * step;
        double y = f(x);
        if (i == 0 || i == n)
            sum += y / 2;
        else
            sum += y;
    }

    sum *= step;
    printf("f(x)dx = %.6f на [%.2f, %.2f]\n", sum, a, b);
}

void find_x_by_y(void)
{
    double y, x, dx = 0.1;
    int found = 0;

    printf("\nВведите Y: ");
    scanf("%lf", &y);

    for (x = -10; x <= 10; x += dx)
    {
        double f1 = f(x) - y;
        double f2 = f(x + dx) - y;

        if (f1 * f2 <= 0)
        {
            double a = x, b = x + dx;
            for (int i = 0; i < MAX_ITER; i++)
            {
                double mid = (a + b) / 2;
                double fmid = f(mid) - y;

                if (fabs(fmid) < EPS) { x = mid; break; }
                if ((f(a) - y) * fmid < 0) b = mid;
                else a = mid;
            }
            printf("Найден x = %.6f (f(x) = %.6f)\n", x, f(x));
            found = 1;
        }
    }

    if (!found) printf("Решений не найдено на [-10, 10]\n");
}

void calculate_derivative(void)
{
    double x, h = 0.0001;

    printf("\nВведите x: ");
    scanf("%lf", &x);

    double deriv = (f(x + h) - f(x - h)) / (2 * h);
    printf("f'(%.4f) = %.6f\n", x, deriv);
}
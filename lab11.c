
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define N 10
#define M 100

typedef double (*TFun)(double);
double y_x(double);
double v_x(double);
double s_x(double);

int task_1(void);
int task_2(void);
int homework(void);

void calculate_array(float A[], int n);
void generate_array(TFun f, double A[], double a, double b);
void calculate_statistics(double A[], int n);
void calculate_homework(int A[], int n);

int main(void) {
    setlocale(LC_ALL, "RUS");

    task_1();
    task_2();
    homework();

    return 0;
}


double y_x(double x) {
    if (x > 0)
        return log(sqrt(pow(x, 3)));
    else
        return 0.0;
}


double v_x(double x) {
    if (x > 1) {
        double t = tan(x * x - 1);

        if (t < 0)
            return NAN;

        return sqrt(t);
    }
    else if (x >= 0 && x <= 1) {
        return -2 * x;
    }
    else {
        return exp(cos(x));
    }
}

double s_x(double x) {
    if (x == -1)
        return 0.0;

    double t = (x - 1) / (x + 1);

    return t + pow(t, 3) / 3.0
        + pow(t, 5) / 5.0
        + pow(t, 7) / 7.0;
}


int task_1(void) {
    float A[N];
    float temp;
    double sum = 0;
    puts("Введите 10 вещественных чисел:");

    for (int i = 0; i < N; i++) {
        printf("A[%d] = ", i + 1);

        if (scanf("%f", &temp) != 1) {
            puts("Ошибка ввода!");
            return 1;
        }

        A[i] = temp;
    }

    calculate_array(A, N);

    for (int i = 0; i < N; i++) {
        sum += A[i];
    }

    printf("\nСреднее арифметическое нового массива: %.3lf\n",
        sum / N);

    return 0;
}

void calculate_array(float A[], int n) {
    float old;

    printf("\n%-12s %-20s %-20s\n",
        "Индекс", "Исходное значение", "Новое значение");

    printf("------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        old = A[i];
        A[i] = -A[i];

        printf("%-12d %-20.3f %-20.3f\n",
            i + 1, old, A[i]);
    }
}

int task_2(void) {
    double A[M];
    double a, b;
    int choice;
    TFun f;
    puts("Выберите функцию:");
    puts("1 - Y(x)");
    puts("2 - V(x)");
    puts("3 - S(x)");

    printf("Ваш выбор: ");

    if (scanf("%d", &choice) != 1)
        return 1;

    switch (choice) {
    case 1:
        f = y_x;
        break;

    case 2:
        f = v_x;
        break;

    case 3:
        f = s_x;
        break;

    default:
        puts("Неверный выбор функции!");
        return 1;
    }

    printf("Введите начало и конец интервала a, b: ");

    if (scanf("%lf%lf", &a, &b) != 2 || a >= b) {
        puts("Некорректный интервал!");
        return 1;
    }

    generate_array(f, A, a, b);
    calculate_statistics(A, M);

    return 0;
}

void generate_array(TFun f, double A[], double a, double b) {
    double h = (b - a) / (M - 1);

    for (int i = 0; i < M; i++) {
        double x = a + i * h;
        A[i] = f(x);
    }
}


void calculate_statistics(double A[], int n) {
    double sum_pos = 0;
    double sum_neg = 0;
    double average;

    int count_pos = 0;
    int count_neg = 0;
    int count_invalid = 0;

    for (int i = 0; i < n; i++) {
        if (!isfinite(A[i])) {
            count_invalid++;
            continue;
        }

        if (A[i] > 0) {
            sum_pos += A[i];
            count_pos++;
        }
        else if (A[i] < 0) {
            sum_neg += A[i];
            count_neg++;
        }
    }

    printf("\nИмя массива: A\n");

    printf("Сумма положительных элементов: %.4lf\n",
        sum_pos);

    printf("Сумма отрицательных элементов: %.4lf\n",
        sum_neg);

    printf("Количество положительных элементов: %d\n",
        count_pos);

    printf("Количество отрицательных элементов: %d\n",
        count_neg);

    printf("Количество некорректных значений: %d\n",
        count_invalid);

    if (count_pos > 0) {
        average = sum_pos / count_pos;

        printf("Среднее значение положительных элементов: %.4lf\n",
            average);
    }
    else {
        puts("Положительных элементов нет.");
    }
}


int homework(void) {
    int A[100];
    int n;
    puts("Вариант 6");
    puts("Введите количество элементов массива:");

    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        puts("Некорректный размер массива!");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("A[%d] = ", i + 1);

        if (scanf("%d", &A[i]) != 1) {
            puts("Ошибка ввода!");
            return 1;
        }
    }

    calculate_homework(A, n);

    return 0;
}


void calculate_homework(int A[], int n) {
    int first = -1;
    int second = -1;
    int count = 0;
    long long sum = 0;

    for (int i = 0; i < n; i++) {
        if (A[i] < 0) {
            if (first == -1) {
                first = i;
            }
            else {
                second = i;
                break;
            }
        }
    }

    printf("\nИсходный массив:\n");

    for (int i = 0; i < n; i++) {
        printf("%d ", A[i]);
    }

    printf("\n");

    if (first == -1 || second == -1) {
        puts("В массиве недостаточно отрицательных элементов.");
        return;
    }

    for (int i = first + 1; i < second; i++) {
        sum += A[i];
        count++;
    }

    printf("Первый отрицательный элемент: A[%d] = %d\n",
        first + 1, A[first]);

    printf("Второй отрицательный элемент: A[%d] = %d\n",
        second + 1, A[second]);

    if (count > 0) {
        printf("Сумма элементов между ними: %lld\n", sum);
        printf("Количество элементов между ними: %d\n", count);

        printf("Среднее арифметическое: %.3lf\n",
            (double)sum / count);
    }
    else {
        puts("Между отрицательными элементами нет чисел.");
        puts("Среднее арифметическое вычислить невозможно.");
    }
}

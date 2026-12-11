# Домашняя работа 11
# Вариант 6
# Условие 
Сумму всех элементов массива, расположенных до последнего положительного элемента.


![](11.png)

# Код

```c
int homework(void);

void calculate_array(float A[], int n);
void generate_array(TFun f, double A[], double a, double b);
void calculate_statistics(double A[], int n);
void calculate_homework(int A[], int n);

int main(void) {
    setlocale(LC_ALL, "RUS");
    homework();

    return 0;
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
```

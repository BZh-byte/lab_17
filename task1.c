#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

int* full_array(int* ptrarr, int n);
int put_array(int* ptrarr, int n);
int* copy_array(const int* src, int n);

void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);

int main(void)
{
    setlocale(LC_ALL, "Rus");
    srand((unsigned)time(NULL));

    int n = 0;
    printf("Введите размер массива для проверки сортировок: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        puts("error: некорректный размер");
        return -1;
    }

    int* base = (int*)malloc((size_t)n * sizeof(int));
    if (!base)
    {
        puts("error: malloc failed");
        return -1;
    }

    full_array(base, n);
    printf("\nИсходный массив:\n");
    put_array(base, n);

    int* a = copy_array(base, n);
    sort_bubble(a, n);
    printf("\nа) Пузырьковая сортировка:\n");
    put_array(a, n);
    free(a);

    int* b = copy_array(base, n);
    sort_kokteil(b, n);
    printf("\nб) Шейкерная (коктейльная) сортировка:\n");
    put_array(b, n);
    free(b);

    int* c = copy_array(base, n);
    sort_select(c, n);
    printf("\nв) Сортировка простым выбором:\n");
    put_array(c, n);
    free(c);

    int* d = copy_array(base, n);
    sort_insert(d, n);
    printf("\nг) Сортировка вставками:\n");
    put_array(d, n);
    free(d);

    free(base);
    return 0;
}

int* full_array(int* ptrarr, int n)
{
    for (int i = 0; i < n; i++)
        ptrarr[i] = rand() % 100;
    return ptrarr;
}

int put_array(int* ptrarr, int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", ptrarr[i]);
    printf("\n");
    return n;
}

int* copy_array(const int* src, int n)
{
    int* dst = (int*)malloc((size_t)n * sizeof(int));
    if (!dst) return NULL;
    for (int i = 0; i < n; i++) dst[i] = src[i];
    return dst;
}

void sort_bubble(int* ptrarr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (ptrarr[j] > ptrarr[j + 1])
            {
                int tmp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}

void sort_kokteil(int* ptrarr, int n)
{
    int left = 0, right = n - 1, swapped = 1;
    while (left < right && swapped)
    {
        swapped = 0;
        for (int i = left; i < right; i++)
        {
            if (ptrarr[i] > ptrarr[i + 1])
            {
                int tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = tmp;
                swapped = 1;
            }
        }
        right--;
        for (int i = right; i > left; i--)
        {
            if (ptrarr[i - 1] > ptrarr[i])
            {
                int tmp = ptrarr[i - 1];
                ptrarr[i - 1] = ptrarr[i];
                ptrarr[i] = tmp;
                swapped = 1;
            }
        }
        left++;
    }
}

void sort_select(int* ptrarr, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (ptrarr[j] < ptrarr[min_idx])
                min_idx = j;
        if (min_idx != i)
        {
            int tmp = ptrarr[i];
            ptrarr[i] = ptrarr[min_idx];
            ptrarr[min_idx] = tmp;
        }
    }
}

void sort_insert(int* ptrarr, int n)
{
    for (int i = 1; i < n; i++)
    {
        int temp = ptrarr[i];
        int j = i;
        while (j > 0 && ptrarr[j - 1] > temp)
        {
            ptrarr[j] = ptrarr[j - 1];
            j--;
        }
        ptrarr[j] = temp;
    }
}

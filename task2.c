#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

int* full_array(int* ptrarr, int n);
int put_array(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);

int main(void)
{
    setlocale(LC_ALL, "Rus");
    srand((unsigned)time(NULL));

    int size = 0;
    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0)
    {
        puts("error: некорректный размер");
        return -1;
    }

    int* ptrarr = (int*)malloc((size_t)size * sizeof(int));
    if (!ptrarr)
    {
        puts("error: malloc failed");
        return -1;
    }

    full_array(ptrarr, size);

    clock_t t = clock();
    sort_insert(ptrarr, size);
    double elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;

    printf("Сортировка вставками (%d элементов): %.6f сек.\n", size, elapsed);
    if (size <= 30)
    {
        printf("Отсортированный массив:\n");
        put_array(ptrarr, size);
    }

    free(ptrarr);
    return 0;
}

int* full_array(int* ptrarr, int n)
{
    for (int i = 0; i < n; i++)
        ptrarr[i] = rand() % 10000;
    return ptrarr;
}

int put_array(int* ptrarr, int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", ptrarr[i]);
    printf("\n");
    return n;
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

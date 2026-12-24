#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

typedef void (*sort_fn)(int*, int);

typedef struct {
    const char* name;
    sort_fn fn;
} sort_algo;

void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);

int* copy_array(const int* src, int n);
int* gen_random(int n);
int* gen_partially_sorted(int n);
int* gen_reversed(int n);
int* gen_nearly_sorted(int n);

static double measure_avg_time(sort_fn fn, const int* base, int n, int runs)
{
    double total = 0.0;
    for (int r = 0; r < runs; r++)
    {
        int* copy = copy_array(base, n);
        if (!copy) return -1.0;

        clock_t t = clock();
        fn(copy, n);
        total += (clock() - t) * 1.0 / CLOCKS_PER_SEC;

        free(copy);
    }
    return total / runs;
}

int main(void)
{
    setlocale(LC_ALL, "Rus");
    srand((unsigned)time(NULL));

    sort_algo algos[4] = {
        {"Выбором",     sort_select},
        {"Пузырьковая", sort_bubble},
        {"Коктейльная", sort_kokteil},
        {"Вставками",   sort_insert}
    };

    const int sizes[3] = {100, 1000, 10000};
    const int runs[3]  = {50,  50,   10};
    const char* types[4] = {
        "Случайный",
        "Частично отсортированный",
        "Обратно отсортированный",
        "Почти отсортированный"
    };

    printf("%-12s | %-6s | %-26s | %-12s | %-12s\n",
           "Алгоритм", "Размер", "Тип данных", "Время (с)", "Отн. скорость");
    printf("-------------+--------+----------------------------+--------------+--------------\n");

    for (int s = 0; s < 3; s++)
    {
        int n = sizes[s];
        int r = runs[s];

        for (int t = 0; t < 4; t++)
        {
            int* base = NULL;
            if (t == 0) base = gen_random(n);
            else if (t == 1) base = gen_partially_sorted(n);
            else if (t == 2) base = gen_reversed(n);
            else base = gen_nearly_sorted(n);

            if (!base)
            {
                puts("error: malloc failed");
                return -1;
            }

            double times[4];
            double min_time = 1e18;
            for (int a = 0; a < 4; a++)
            {
                times[a] = measure_avg_time(algos[a].fn, base, n, r);
                if (times[a] < min_time) min_time = times[a];
            }

            for (int a = 0; a < 4; a++)
            {
                double rel = (min_time > 0.0) ? (times[a] / min_time) : 1.0;
                printf("%-12s | %-6d | %-26s | %-12.6f | %.2fx\n",
                       algos[a].name, n, types[t], times[a], rel);
            }

            free(base);
        }
    }

    return 0;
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

int* copy_array(const int* src, int n)
{
    int* dst = (int*)malloc((size_t)n * sizeof(int));
    if (!dst) return NULL;
    for (int i = 0; i < n; i++) dst[i] = src[i];
    return dst;
}

int* gen_random(int n)
{
    int* arr = (int*)malloc((size_t)n * sizeof(int));
    if (!arr) return NULL;
    for (int i = 0; i < n; i++) arr[i] = rand() % 100000;
    return arr;
}

int* gen_partially_sorted(int n)
{
    int* arr = gen_random(n);
    if (!arr) return NULL;
    sort_insert(arr, (int)(n * 0.75));
    return arr;
}

int* gen_reversed(int n)
{
    int* arr = (int*)malloc((size_t)n * sizeof(int));
    if (!arr) return NULL;
    for (int i = 0; i < n; i++) arr[i] = n - i;
    return arr;
}

int* gen_nearly_sorted(int n)
{
    int* arr = (int*)malloc((size_t)n * sizeof(int));
    if (!arr) return NULL;
    for (int i = 0; i < n; i++) arr[i] = i;
    for (int s = 0; s < n / 5; s++)
    {
        int i = rand() % n;
        int j = i + (rand() % 11) - 5;
        if (j >= 0 && j < n)
        {
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
        }
    }
    return arr;
}

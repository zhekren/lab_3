#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

double measure_insertion(char *filename)
{
    Stack *stack = read_stack_from_file(filename);
    if (stack == NULL)
    {
        return -1;
    }

    clock_t start = clock();
    insertion_sort(stack);
    clock_t end = clock();

    destroy_stack(stack);
    return (double)(end - start) / CLOCKS_PER_SEC;
}

double measure_merge(char *filename)
{
    Stack *stack = read_stack_from_file(filename);
    if (stack == NULL)
    {
        return -1;
    }

    clock_t start = clock();
    merge_sort(stack);
    clock_t end = clock();

    destroy_stack(stack);
    return (double)(end - start) / CLOCKS_PER_SEC;
}

int writing(void)
{
    char *files[8] = {
        "test_5.txt",
        "test_10.txt",
        "test_1000.txt",
        "test_5000.txt",
        "test_7500.txt",
        "test_10000.txt",
        "test_15000.txt",
        "test_30000.txt"
        };
    
    int sizes[8] = {5, 10, 1000, 5000, 7500, 10000, 15000, 30000};

    FILE *out = fopen("results.txt", "w");
    if (out == NULL)
    {
        return 1;
    }

    for (int i = 0; i < 8; i++)
    {
        double time_insertion = measure_insertion(files[i]);
        double time_merge = measure_merge(files[i]);

        fprintf(out, "%d %.6f %.6f\n", sizes[i], time_insertion, time_merge);
    }

    fclose(out);
    return 0;
}
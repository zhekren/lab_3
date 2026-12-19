#include "common.h"
#include <stdio.h>
#include <stdlib.h>

void reverse_stack(Stack *stack)
{
    if (stack == NULL)
    {
        return;
    }

    Stack *temp_1 = create_stack();
    Stack *temp_2 = create_stack();
    if (temp_1 == NULL || temp_2 == NULL)
    {
        destroy_stack(temp_1);
        destroy_stack(temp_2);
        return;
    }

    int value;
    while (pop(stack, &value))
    {
        push(temp_1, value);
    }

    while (pop(temp_1, &value))
    {
        push(temp_2, value);
    }

    while (pop(temp_2, &value))
    {
        push(stack, value);
    }

    destroy_stack(temp_1);
    destroy_stack(temp_2);
}

void write_stack_to_file(Stack *stack, char *filename)
{
    if (stack == NULL || filename == NULL)
    {
        return;
    }

    FILE *file = fopen(filename, "a");
    if (file == NULL)
    {
        return;
    }

    Stack *backup = create_stack();
    if (backup == NULL)
    {
        fclose(file);
        return;
    }

    int value;
    int first = 1;
    while (pop(stack, &value))
    {
        if (first == 0)
        {
            fprintf(file, " ");
        }
        fprintf(file, "%d", value);
        first = 0;
        push(backup, value);
    }
    fprintf(file, "\n");

    while (pop(backup, &value))
    {
        push(stack, value);
    }

    destroy_stack(backup);
    fclose(file);
}

Stack *read_stack_from_file(char *filename)
{
    if (filename == NULL)
    {
        return NULL;
    }

    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        return NULL;
    }

    Stack *stack = create_stack();
    if (stack == NULL)
    {
        fclose(file);
        return NULL;
    }

    int value;
    while (fscanf(file, "%d", &value) == 1)
    {
        push(stack, value);
    }

    fclose(file);
    reverse_stack(stack);
    return stack;
}
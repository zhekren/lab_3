#include "common.h"
#include <stdlib.h>

void insertion_sort(Stack *stack)
{
    if (stack == NULL)
    {
        return;
    }

    Stack *sorted = create_stack();
    Stack *temp = create_stack();
    int value;

    if (sorted == NULL || temp == NULL)
    {
        destroy_stack(sorted);
        destroy_stack(temp);
        return;
    }

    while (pop(stack, &value))
    {
        int top_sorted;
        while (peek(sorted, &top_sorted) && top_sorted > value)
        {
            pop(sorted, &top_sorted);
            push(temp, top_sorted);
        }
        push(sorted, value);

        int temp_value;
        while (pop(temp, &temp_value))
        {
            push(sorted, temp_value);
        }
    }
    int sorted_value;
    while (pop(sorted, &sorted_value))
    {
        push(stack, sorted_value);
    }
    destroy_stack(sorted);
    destroy_stack(temp);
}

void merge_sort(Stack *stack)
{
    if (stack == NULL)
    {
        return;
    }
    
    int first;
    if (!pop(stack, &first))
    {
        return;
    }

    int second;
    if (!pop(stack, &second))
    {
        push(stack, first);
        return;
    }

    Stack *left = create_stack();
    Stack *right = create_stack();
    if (left == NULL || right == NULL)
    {
        push(stack, second);
        push(stack, first);
        destroy_stack(left);
        destroy_stack(right);
        return;
    }

    push(left, first);
    push(right, second);

    int value;
    int flag = 0;
    while (pop(stack, &value))
    {
        if (flag == 0)
        {
            push(left, value);
            flag = 1;
        }
        else
        {
            push(right, value);
            flag = 0;
        }
    }

    merge_sort(left);
    merge_sort(right);
    merge_stacks(left, right, stack);

    destroy_stack(left);
    destroy_stack(right);
}

void merge_stacks(Stack *left, Stack *right, Stack *result)
{
    Stack *buffer = create_stack();
    if (buffer == NULL)
    {
        return;
    }

    int left_value, right_value;
    while (peek(left, &left_value) && peek(right, &right_value))
    {
        if (left_value <= right_value)
        {
            pop(left, &left_value);
            push(buffer, left_value);
        }
        else
        {
            pop(right, &right_value);
            push(buffer, right_value);
        }
    }

    while (pop(left, &left_value))
    {
        push(buffer, left_value);
    }
    while (pop(right, &right_value))
    {
        push(buffer, right_value);
    }

    int value;
    while (pop(buffer, &value))
    {
        push(result, value);
    }

    destroy_stack(buffer);
}
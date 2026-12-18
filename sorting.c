#include "common.h"
#include <stdlib.h>

void insertion_sort(Stack *stack)
{
    if (stack == NULL)
    {
        return;
    }

    Stack *sorted = create_stack();
    Stack *temp = create_steck();
    int value;

    if (sorted == NULL || temp == NULL)
    {
        if (sorted != NULL)
        {
            destroy_stack(sorted);
        }
        if (temp != NULL)
        {
            destroy_stack(temp);
        }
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
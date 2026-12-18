#include "common.h"
#include <stdlib.h>

Stack *create_stack(void)
{
    Stack *stack = calloc(1, sizeof(Stack));
    if (stack == NULL)
    {
        return NULL;
    }
    return stack;
}

int push(Stack *stack, int value)
{
    if (stack == NULL)
    {
        return 0;
    }

    Node *node = calloc(1, sizeof(Node));
    if (node == NULL)
    {
        return 0;
    }

    node->value = value;
    node->next = stack->top;
    stack->top = node;
    return 1;
}

int pop(Stack *stack, int *value)
{
    if (stack == NULL || stack->top == NULL)
    {
        return 0;
    }

    Node *node = stack->top;
    if (value != NULL)
    {
        *value = node->value;
    }

    stack->top = node->next;
    free(node);
    return 1;
}

int peek(Stack *stack, int *value)
{
    if (stack == NULL || stack->top == NULL)
    {
        return 0;
    }

    if (value != NULL)
    {
        *value = stack->top->value;
    }
    return 1;
}

void destroy_stack(Stack *stack)
{
    if (stack == NULL)
    {
        return;
    }
    
    while (stack->top != NULL)
    {
        Node *node = stack->top;
        stack->top = node->next;
        free(node);
    }
    free(stack);
}
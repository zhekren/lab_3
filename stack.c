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

void push(Stack *stack, int value)
{
    Node *node = calloc(1, sizeof(Node));
    if (node == NULL)
    {
        return;
    }
    node->value = value;
    node->next = stack->top;
    stack->top = node;
}

int pop(Stack *stack)
{
    Node *node = stack->top;
    int value = node->value;
    stack->top = node->next;
    free(node);
    return value;
}

int peek(Stack *stack)
{
    return stack->top->value;
}

void destroy_stack(Stack *stack)
{
    while (stack->top != NULL)
    {
        Node *node = stack->top;
        stack->top = node->next;
        free(node);
    }
    free(stack);
}
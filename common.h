#pragma once

typedef struct Node 
{
    int value;
    struct Node *next;
} Node;

typedef struct
{
    Node *top;
} Stack;

Stack *create_stack(void);
void push(Stack *stack, int value);
int pop(Stack *stack);
int peek(Stack *stack);
void destroy_stack(Stack *stack);

void insertion_sort(Stack *stack);
void merge_sort(Stack *stack);

void write_stack_to_file(Stack *stack, char *filename);
Stack *read_stack_from_file(char *filename);
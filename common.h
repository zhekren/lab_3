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
int push(Stack *stack, int value);
int pop(Stack *stack, int *value);
int peek(Stack *stack, int *value);
void destroy_stack(Stack *stack);

void insertion_sort(Stack *stack);
void merge_sort(Stack *stack);
void merge_stacks(Stack *left, Stack *right, Stack *result);

void reverse_stack(Stack *stack);
void write_stack_to_file(Stack *stack, char *filename);
Stack *read_stack_from_file(char *filename);

void print_and_restore(Stack *stack);
void show_previous_file(char *filename);
Stack *read_user_stack(void);

double measure_insertion(char *filename);
double measure_merge(char *filename);
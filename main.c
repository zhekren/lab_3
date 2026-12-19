#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_and_restore(Stack *stack)
{
    if (stack == NULL)
    {
        return;
    }

    Stack *temp = create_stack();
    if (temp == NULL)
    {
        return;
    }

    int value;
    int first = 1;
    while (pop(stack, &value))
    {
        if (first == 0)
        {
            printf(" ");
        }
        printf("%d", value);
        first = 0;
        push(temp, value);
    }
    printf("\n");

    while (pop(temp, &value))
    {
        push(stack, value);
    }
    destroy_stack(temp);
}

void show_previous_file(char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        printf("Не удалось открыть файл: %s\n", filename);
        return;
    }

    char buffer[1024];
    int empty = 1;
    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        empty = 0;
        fputs(buffer, stdout);
    }

    if (ferror(file))
    {
        printf("Ошибка чтения файла.\n");
        fclose(file);
        return;
    }

    if (empty == 1)
    {
        printf("Файл пуст.\n");
    }

    fclose(file);
}

Stack *read_user_stack(void)
{
    char buffer[4096];
    printf("Введите последовательность целых чисел через пробел:\n");
    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
    {
        return NULL;
    }

    if (strchr(buffer, '\n') == NULL)
    {
        while (fgets(buffer, sizeof(buffer), stdin) != NULL &&
               strchr(buffer, '\n') == NULL)
        {
        }
        printf("Слишком длинный ввод!\n");
        return NULL;
    }

    Stack *temp = create_stack();
    Stack *result = create_stack();
    if (temp == NULL || result == NULL)
    {
        destroy_stack(temp);
        destroy_stack(result);
        return NULL;
    }

    char *ptr = buffer;
    char *endptr;
    int count = 0;

    while (*ptr != '\0')
    {
        while (*ptr == ' ' || *ptr == '\t' || *ptr == '\n')
        {
            ptr++;
        }
        if (*ptr == '\0')
        {
            break;
        }

        long number = strtol(ptr, &endptr, 10);
        if (ptr == endptr)
        {
            printf("Ошибка ввода: обнаружены некорректные символы.\n");
            destroy_stack(temp);
            destroy_stack(result);
            return NULL;
        }

        push(temp, (int)number);
        count++;
        ptr = endptr;
    }

    if (count == 0)
    {
        printf("Вы не ввели ни одного числа.\n");
        destroy_stack(temp);
        destroy_stack(result);
        return NULL;
    }

    int value;
    while (pop(temp, &value))
    {
        push(result, value);
    }
    destroy_stack(temp);

    return result;
}

int main(int argc, char *argv[])
{
    char *default_file = "data.txt";

    if (argc == 3 && strcmp(argv[1], "--file") == 0)
    {
        show_previous_file(argv[2]);
        return 0;
    }
    else if (argc > 1)
    {
        printf("Использование: %s [--file <имя_файла>]\n", argv[0]);
        return 1;
    }

    int repeat = 1;
    while (repeat)
    {
        Stack *stack = read_user_stack();
        if (stack != NULL)
        {
            FILE *file = fopen(default_file, "w");
            if (file != NULL)
            {
                fputs("Исходный ряд:\n", file);
                fclose(file);
            }
            write_stack_to_file(stack, default_file);

            printf("Выберите метод сортировки (1 - Прямым включением, 2 - Слиянием): ");
            char choice[64];
            if (fgets(choice, sizeof(choice), stdin) != NULL && choice[0] == '2')
            {
                merge_sort(stack);
            }
            else
            {
                insertion_sort(stack);
            }

            file = fopen(default_file, "a");
            if (file != NULL)
            {
                fputs("Отсортированный ряд:\n", file);
                fclose(file);
            }
            write_stack_to_file(stack, default_file);

            printf("Отсортированный ряд: ");
            print_and_restore(stack);
            printf("Исходный и отсортированный ряды сохранены в %s\n", default_file);

            destroy_stack(stack);
        }

        printf("\nПовторить работу программы? (1 - да, 0 - нет): ");
        char ans[64];
        if (fgets(ans, sizeof(ans), stdin) != NULL && ans[0] == '1')
        {
            repeat = 1;
        }
        else
        {
            repeat = 0;
        }
    }

    return 0;
}
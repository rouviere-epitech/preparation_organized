/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/
#include "bootstrap.h"

static int print_typed_value(void *data, type_t type)
{
    if (type == 2)
        printf("%d\n", *(int *)data);
    if (type == 0)
        printf("%c\n", *(char *)data);
    if (type == 1)
        printf("%s\n", (char *)data);
    if (type == 3) {
        printf("%s ", ((player_t *)data)->name);
        printf("lvl.%d\n", ((player_t *)data)->lvl);
    }
    return 0;
}

static void display_function(void *data)
{
    print_typed_value(data, INTEGER);
}

static int compare_function(void *data, void *ref)
{
    int x = *(int *)data;
    int y = *(int *)ref;

    if (x == y)
        return 0;
    return 1;
}

void delete_in_list(linked_list_t **begin, void const *ref,
    int(*cmp_fct)(void *data, void *ref))
{
    linked_list_t *tmp = *begin;
    linked_list_t *to_delete;
    void *mao = (void *) ref;

    while (tmp != NULL && cmp_fct(tmp->data, mao) == 0) {
        to_delete = tmp;
        tmp = tmp->next;
        free(to_delete);
    }
    *begin = tmp;
    while (tmp != NULL && tmp->next != NULL) {
        if (cmp_fct(tmp->next->data, mao) == 0) {
            to_delete = tmp->next;
            tmp->next = tmp->next->next;
            free(to_delete);
        } else
            tmp = tmp->next;
    }
}

static void display_list(linked_list_t *begin, void (*disp_fct)(void *))
{
    while (begin != NULL) {
        disp_fct(begin->data);
        begin = begin->next;
    }
}

static void push_to_list(linked_list_t **begin, void *data)
{
    linked_list_t *new_node = malloc(sizeof(linked_list_t));

    if (new_node == NULL)
        return;
    new_node->data = data;
    new_node->next = *begin;
    *begin = new_node;
}

static void free_list(linked_list_t *head)
{
    linked_list_t *current = head;
    linked_list_t *next;

    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

static int is_sorted(int *array, int len)
{
    int pos = 0;

    while (pos < len - 1) {
        if (array[pos] > array[pos + 1])
            return 0;
        pos++;
    }
    return 1;
}

static void print_array(int *array)
{
    for (int i = 0; i != 6; i++)
        printf("test %d\n", array[i]);
    printf("\n");
}

static int *bubble_sort(int *array, int len)
{
    int pos = 0;
    int temp = 0;

    while (is_sorted(array, len) != 1) {
        if (array[pos] > array[pos + 1]) {
            temp = array[pos];
            array[pos] = array[pos + 1];
            array[pos + 1] = temp;
            pos = 0;
        }
        pos++;
        if (pos >= len - 1)
            pos = 0;
    }
    return array;
}

int main(void)
{
    linked_list_t *list = NULL;
    int a = 1;
    int b = 2;
    int c = 3;
    int d = 4;
    int e = 5;
    int f = 6;
    int array[7] = {4, 5, 3, 6, 2, 1};
    int *array2;
    int count = 0;

    while (array[count])
        count++;
    print_array(array);
    array2 = bubble_sort(array, count);
    print_array(array2);
    push_to_list(&list, &f);
    push_to_list(&list, &a);
    push_to_list(&list, &f);
    push_to_list(&list, &f);
    display_list(list, &display_function);
    delete_in_list(&list, &f, &compare_function);
    printf("\n");
    display_list(list, &display_function);
    free_list(list);
    return 0;
}

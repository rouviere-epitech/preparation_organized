/*
** EPITECH PROJECT, 2025
** my_strlen
** File description:
** Task03 of day04
*/
#include "bootstrap.h"

int print_typed_value(void *data, type_t type)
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

int main(void)
{
    int nb = 3;
    char c = 'k';
    char *str = strdup("Jonathan");
    player_t player = {strdup("Nau"), 98};

    print_typed_value(&nb, INTEGER);
    print_typed_value(&c, CHAR);
    print_typed_value(str, STRING);
    print_typed_value(&player, PLAYER);
    return 0;
}

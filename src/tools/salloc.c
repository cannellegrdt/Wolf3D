/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** salloc.c
*/

#include "wolf3d.h"

void *salloc(size_t size)
{
    void *ptr = NULL;

    do {
        ptr = malloc(size);
    } while (ptr == NULL);
    return ptr;
}

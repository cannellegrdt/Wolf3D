/*
** EPITECH PROJECT, 2025
** wolf3d
** File description:
** ray_utils.c
*/

#include "wolf3d.h"

float normalize_angle(float angle)
{
    while (angle < 0)
        angle += 2 * PI;
    while (angle >= (2 * PI))
        angle -= 2 * PI;
    return angle;
}

float distance_between_points(float x1, float y1, float x2, float y2)
{
    return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

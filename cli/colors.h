#ifndef _COLORS_H
#define _COLORS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "myjson/myjson.h" //From: https://github.com/airtoncomp/myjson

struct rgb_space {
    uint8_t r, g, b;
};

// {"Name":"Black","Hex":"#000000","Rgb":{"R":0,"G":0,"B":0},"Category":"neutral"}
struct color {
    char *name;
    char *hex;
    struct rgb_space rgb;
    char *category;
};

int parse_colors(const char *data, struct color **colors, size_t *colors_len);

#endif

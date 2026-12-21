#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "colors.h"

int parse_colors(const char *data, struct color **colors, size_t *len)
{
    myjson_t *root = myjson_create_root();
    int err = myjson_parse(root, data);
    if (err < 0) {
        fprintf(stderr, "myjson_parse() failed\n");
        return -1;
    }

    const myjson_t *colors_pair = myjson_get_obj_pair(root, MJ_STR("Colors"));
    const myjson_t *arr = myjson_get_arr_from_pair(colors_pair);

    size_t colors_len = myjson_get_arr_len(arr);
    printf("Number of colors retrieved from server: %zu\n", colors_len);
    *len = colors_len;

    *colors = malloc(sizeof(**colors) * colors_len);
    if (!colors) {
        fprintf(stderr, "malloc() failed\n");
        return -1;
    }

    for (size_t i = 0; i < colors_len; i++) {
        const myjson_t *color_obj = myjson_get_arr_elem(arr, i);

        const myjson_t *pair = myjson_get_obj_pair(color_obj, MJ_STR("Name"));
        strval_t strval = myjson_get_strval_from_pair(pair);
        (*colors)[i].name = strndup(strval.value, strval.len);

        pair = myjson_get_obj_pair(color_obj, MJ_STR("Hex"));
        strval = myjson_get_strval_from_pair(pair);
        (*colors)[i].hex = strndup(strval.value, strval.len);

        pair = myjson_get_obj_pair(color_obj, MJ_STR("Category"));
        strval = myjson_get_strval_from_pair(pair);
        (*colors)[i].category = strndup(strval.value, strval.len);

        pair = myjson_get_obj_pair(color_obj, MJ_STR("Rgb"));
        const myjson_t *rgb_obj = myjson_get_obj_from_pair(pair);

        pair = myjson_get_obj_pair(rgb_obj, MJ_STR("R"));
        int r = myjson_get_int_from_pair(pair); 

        pair = myjson_get_obj_pair(rgb_obj, MJ_STR("G"));
        int g = myjson_get_int_from_pair(pair); 

        pair = myjson_get_obj_pair(rgb_obj, MJ_STR("B"));
        int b = myjson_get_int_from_pair(pair); 

        (*colors)[i].rgb = (struct rgb_space) {r, g, b};
    }

    myjson_free_root(root);

    return 0;
}

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <raylib.h>

#include "request.h"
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

int main()
{
    printf("Requesting color set to server...\n");

    struct raw_data raw = {0};
    if (make_get_request(&raw) < 0 )
        return -1;

    myjson_t *root = myjson_create_root();
    myjson_parse(root, raw.data);

    const myjson_t *colors_pair = myjson_get_obj_pair(root, MJ_STR("Colors"));
    const myjson_t *arr = myjson_get_arr_from_pair(colors_pair);

    size_t colors_len = myjson_get_arr_len(arr);
    printf("Number of colors retrieved from server: %zu\n", colors_len);

    struct color colors[colors_len];

    for (size_t i = 0; i < colors_len; i++) {
        const myjson_t *color_obj = myjson_get_arr_elem(arr, i);
        colors[i] = (struct color) {
            .name = "",
            .hex = "",
            .rgb = {0, 0, 0},
            .category = ""
        };
    }

    //const strval_t str = myjson_get_strval_from_pair(name_pair);
    //printf("string len: %zu, string value: %.*s\n", str.len, (int) str.len, str.value);

    myjson_free_root(root);
    
    const int screen_w = 800;
    const int screen_h = 450;

    InitWindow(screen_w, screen_h, "Color Set Window");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        //TODO: process data
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("OUR COLOR SET IS HERE", 50, 50, 20, DARKGRAY);
        DrawRectangle(190, 300, 20, 20, RED);
        EndDrawing();
    }

    CloseWindow();
     
    return 0;
}

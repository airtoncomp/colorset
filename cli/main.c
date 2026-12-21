#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include <raylib.h>
#include <unistd.h>

#include "request.h"
#include "colors.h"

int main()
{
    printf("Requesting color set to server...\n");

    struct raw_data raw = {0};
    if (make_get_request(&raw) < 0 )
        return -1;

    struct color *colors = nullptr;
    size_t colors_len;

    int err = parse_colors(raw.data, &colors, &colors_len);
    if (err < 0)
        return -1;

    const int screen_w = 800;
    const int screen_h = 600;
    const size_t slot_sz = 5;
    const float slot_interval = 3.0f;

    InitWindow(screen_w, screen_h, "Color Set Window");
    SetTargetFPS(60);

    size_t slot_start = 0;
    float timer = 0.0f;

    while (!WindowShouldClose()) {
        timer += GetFrameTime();
        if (timer >= slot_interval) {
            timer = 0.0f;
            slot_start += slot_sz;
            if (slot_start >= colors_len) {
                slot_start = 0;
            }
        }

        size_t slot_end = slot_start + slot_sz;
        if (slot_end > colors_len) {
            slot_end = colors_len;
        }

        int offset_y = 10;

        BeginDrawing();
        ClearBackground(BLACK);

        DrawText("OUR COLOR SET IS HERE", 50, 50, 20, DARKGRAY);

        for (size_t i = slot_start; i < slot_end; i++) {
            DrawRectangle(50, 100+offset_y, 60, 20, (Color){colors[i].rgb.r, colors[i].rgb.g, colors[i].rgb.b, 255});
            DrawText(colors[i].name, 150, 100+offset_y, 20, (Color){colors[i].rgb.r, colors[i].rgb.g, colors[i].rgb.b, 255}); 
            DrawText(colors[i].hex, 250, 100+offset_y, 20, (Color){colors[i].rgb.r, colors[i].rgb.g, colors[i].rgb.b, 255}); 
            DrawText(colors[i].category, 400, 100+offset_y, 20, (Color){colors[i].rgb.r, colors[i].rgb.g, colors[i].rgb.b, 255}); 
            offset_y += 50;
        }

        EndDrawing();
    }

    CloseWindow();

    free(colors);
     
    return 0;
}

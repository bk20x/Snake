#include <stdio.h>
#include <stdlib.h>
#include "listh.h"
#include "raylib.h"
#include "raymath.h"
#define  SQUARES 16
#define  UP    (Vector2){0,-1}
#define  DOWN  (Vector2){0,1}
#define  LEFT  (Vector2){-1,0}
#define  RIGHT (Vector2){1,0}
#define  GRID_LINE_THICK 2.0f
#define  SPEED_MULTIPLIER 0.95f

typedef struct {
    Cons*   body;
    Vector2 head;
    Vector2 dir;
} Snake;


int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 600, "Snake");
    SetTargetFPS(60);

    Snake player  = { .head = {10, 10}, .dir = RIGHT, .body = NULL };
    Vector2 fruit = { GetRandomValue(0, SQUARES - 1), GetRandomValue(0, SQUARES - 1) };

    int score            = 0;
    float speed          = 0.2f;
    bool game_over       = false;
    bool movement_locked = false;
    double last_update   = GetTime();

    while (!WindowShouldClose()) {
        if (!game_over) {
            if ((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && player.dir.x == 0 && !movement_locked) { player.dir = RIGHT; movement_locked = true; }
            if ((IsKeyPressed(KEY_LEFT)  || IsKeyPressed(KEY_A)) && player.dir.x == 0 && !movement_locked) { player.dir = LEFT;  movement_locked = true; }
            if ((IsKeyPressed(KEY_UP)    || IsKeyPressed(KEY_W)) && player.dir.y == 0 && !movement_locked) { player.dir = UP;    movement_locked = true; }
            if ((IsKeyPressed(KEY_DOWN)  || IsKeyPressed(KEY_S)) && player.dir.y == 0 && !movement_locked) { player.dir = DOWN;  movement_locked = true; }

            if (GetTime() - last_update > speed) {
                last_update = GetTime();
                movement_locked = false;

                Vector2* segment = malloc(sizeof(Vector2));
                *segment = player.head;
                ListPrepend(&player.body, segment);

                player.head = Vector2Add(player.head, player.dir);
                if (player.head.x < 0 || player.head.x >= SQUARES || player.head.y < 0 || player.head.y >= SQUARES) game_over = true;
                for (const Cons* it = player.body; it != NULL; it = it->cdr) {
                    if (Vector2Equals(player.head, *(Vector2*)it->car)) game_over = true;
                }
                if (Vector2Equals(player.head, fruit)) {
                    /*because it kept spawning fruit inside the snake*/
                    bool occupied;
                    do {
                        occupied = false;
                        fruit = (Vector2){ GetRandomValue(0, SQUARES - 1), GetRandomValue(0, SQUARES - 1) };
                        if (Vector2Equals(fruit, player.head)) occupied = true;
                        for (const Cons* it = player.body; it != NULL; it = it->cdr) {
                            if (Vector2Equals(fruit, *(Vector2*)it->car)) {
                                occupied = true;
                                break;
                            }
                        }
                    } while (occupied);
                    // now he's eating the fruit
                    score += 100;
                    speed *= SPEED_MULTIPLIER;
                } else {
                    void* old_tail = ListPopBack(&player.body);
                    free(old_tail);
                }
            }
        } // end update

        BeginDrawing();
            ClearBackground(LIGHTGRAY);
            const int screen_w = GetRenderWidth();
            const int screen_h = GetRenderHeight();

            const float score_scale = (screen_w < screen_h ? screen_w : screen_h) * 0.05f;
            const int padding       = (int)(score_scale * 0.5f);
            const int available_w   = screen_w - (padding * 4);
            const int available_h   = screen_h - (padding * 4);
            const int square_size   = (available_w < available_h ? available_w : available_h) / SQUARES;
            const int grid_dim      = square_size * SQUARES;

            int offset_x = (screen_w - grid_dim) / 2;
            int offset_y = (screen_h - grid_dim) / 2;

            const int min_y = padding + (int)score_scale + 5;
            const int min_x = padding;

            if (offset_y < min_y) offset_y = min_y;
            if (offset_x < min_x) offset_x = min_x;

            DrawText(TextFormat("Score: %d", score), padding, padding, (int)score_scale, BLACK);
            DrawRectangle(offset_x, offset_y, grid_dim, grid_dim, WHITE);

            for (int i = 0; i <= SQUARES; i++) {
                DrawLineEx(
                    (Vector2){ (float)offset_x, (float)(offset_y + i * square_size) },
                    (Vector2){ (float)(offset_x + grid_dim), (float)(offset_y + i * square_size) },
                    GRID_LINE_THICK,
                    LIGHTGRAY
                );
                DrawLineEx(
                    (Vector2){ (float)(offset_x + i * square_size), (float)offset_y },
                    (Vector2){ (float)(offset_x + i * square_size), (float)(offset_y + grid_dim) },
                    GRID_LINE_THICK,
                    LIGHTGRAY
                );
            }
            for (const Cons* it = player.body; it != NULL; it = it->cdr) {
                const Vector2* point = (Vector2*)it->car;
                DrawRectangle(
                    offset_x + point->x * square_size + 1,
                    offset_y + point->y * square_size + 1,
                    square_size - 1,
                    square_size - 1,
                    DARKGREEN
                );
            }
            DrawRectangle(
                offset_x + player.head.x * square_size,
                offset_y + player.head.y * square_size,
                square_size,
                square_size,
                MAROON
            );
            DrawRectangle(
                offset_x + fruit.x * square_size,
                offset_y + fruit.y * square_size,
                square_size,
                square_size,
                GOLD
            );

        if (game_over) {
                DrawRectangle(offset_x, offset_y, grid_dim, grid_dim, Fade(BLACK, 0.5f));
                const char* gameOverText = TextFormat("GAME OVER - Score: %d - Press R to Restart", score);
                const int fontSize  = square_size * 0.4;
                const int textWidth = MeasureText(gameOverText, fontSize);
                const int textPosX  = offset_x + (grid_dim - textWidth) / 2;
                const int textPosY  = offset_y + (grid_dim / 2) - (fontSize / 2);
                DrawText(
                    gameOverText,
                    textPosX,
                    textPosY,
                    fontSize,
                    WHITE
                );
        }
        EndDrawing();
        if (game_over && IsKeyPressed(KEY_R)) {
            ListDestroy(player.body, free);
            player = (Snake){ .head = {10, 10}, .dir = RIGHT, .body = NULL };
            fruit  = (Vector2){GetRandomValue(0, SQUARES - 1), GetRandomValue(0, SQUARES - 1)};
            game_over = false;
            speed     = 0.2f;
            score     = 0;
        }
    }

    ListDestroy(player.body, free);
    CloseWindow();
    return 0;
}

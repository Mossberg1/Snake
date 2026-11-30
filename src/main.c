#include <raylib.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 640
#define WINDOW_TITLE "opengl"
#define FPS 60
#define SPRITESHEET_PATH "../assets/snake-spritesheet.png"

typedef enum 
{
    EMPTY = 0,
    APPLE,
    HEAD_UP,
    BODY_VERTICAL,
    TAIL_UP,
}
Tile;

typedef enum 
{
    RIGHT,
    UP,
    DOWN,
    LEFT,
}
Direction;

static Texture2D spritesheet; 

static Rectangle appleRect    = {   0,  32, 32, 32 };
static Rectangle headRight    = {  32,  32, 32, 32 };
static Rectangle headUp       = {  64,  32, 32, 32 };
static Rectangle headDown     = {  96,  32, 32, 32 };
static Rectangle headLeft     = { 128,  32, 32, 32 };
static Rectangle bodyVertical = { 128,   0, 32, 32 };
static Rectangle tailUp       = {  32,  64, 32, 32 };

static Tile grid[20][20];

void SpawnApple(void)
{
    int row = 0, col = 0;
    do 
    {
        row = GetRandomValue(0, 19);
        col = GetRandomValue(0, 19);
    }
    while (grid[row][col] != EMPTY);

    grid[row][col] = APPLE;
}

void SpawnSnake(void) 
{
    int row = 0, col = 0;
    do 
    {
        row = GetRandomValue(4, 16);
        col = GetRandomValue(4, 16);
    }
    while (grid[row][col] != EMPTY);

    grid[row][col] = HEAD_UP;
    grid[row + 1][col] = BODY_VERTICAL;
    grid[row + 2][col] = TAIL_UP;
}

void Draw(void) 
{
    for (size_t row = 0; row < 20; row++) 
    {
        for (size_t col = 0; col < 20; col++) 
        {
            Tile* tile = &grid[row][col];
            Rectangle* rect = NULL;

            switch (*tile) 
            {
                case EMPTY:         continue;
                case APPLE:         rect = &appleRect;    break;
                case HEAD_UP:       rect = &headUp;       break;
                case BODY_VERTICAL: rect = &bodyVertical; break;
                case TAIL_UP:       rect = &tailUp;       break;
            }

            Vector2 position = { col * 32, row * 32 };
            DrawTextureRec(spritesheet, *rect, position, WHITE);
        }
    }
}

bool NoApple(void) 
{
    for (size_t row = 0; row < 20; row++) 
    {
        for (size_t col = 0; col < 20; col++)
        {
            if (grid[row][col] == APPLE) 
            {
                return false;
            }
        }
    }

    return true;
}

int main(void) 
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(FPS);
    ChangeDirectory(GetApplicationDirectory());

    spritesheet = LoadTexture(SPRITESHEET_PATH);

    SpawnSnake();
    SpawnApple();

    while (!WindowShouldClose()) 
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        if (NoApple()) 
        {
            SpawnApple();
        }

        Draw();

        EndDrawing();
    } 

    UnloadTexture(spritesheet);
    CloseWindow();

    return 0;
}
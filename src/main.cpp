#include <raylib.h>
#include <cstdlib>
#include <algorithm>
#include <cmath>

float random(double a, double b);

enum Sand
{
    EMPTY,
    SAND
};

int main()
{
    //Screen Dimensions
    constexpr int screenWidth = 1300;
    constexpr int screenHeight = 1300;

    // The width and height of the grid
    constexpr int width = 1000;
    constexpr int height = 1000;

    InitWindow(screenWidth, screenHeight, "Blank");
    // SetTargetFPS(60);

    Texture2D screen = LoadTextureFromImage(GenImageColor(width, height, WHITE));
    static Color pixels[width * height];

    // Brush for the mouse
    float brushSize = 10;
    float brushChangeSpeed = 5;
    float scrollBuffer = 0.5;
    float lastChanged;

    // Grid of sand cells
    static Sand grid[width * height] = {EMPTY};
    static Color colors[width * height] = {BLACK};

    Color currentColor = {(unsigned char)random(0, 255), (unsigned char)random(0, 255), (unsigned char)random(0, 255), 255};
    int variation = 3;

    // Boolians to randomize a color channel or not;
    bool randR = false;
    bool randG = false;
    bool randB = false;

    bool showRandToggles = true;

    // Iterations of physics per frame
    int iterations = 5;

    // Gaps when deleting and creating sand
    bool gaps = false;

    // Show current fps or not
    bool FPS = false;

    bool slideRight = false;

    while (!WindowShouldClose())
    {
        // Reverse slide direction
        slideRight = !slideRight;

        // Change brush size based on scroll
        if (GetMouseWheelMove() != 0.0f)
        {
            lastChanged = GetTime();
            brushSize += GetMouseWheelMove() * brushChangeSpeed;
        }

        if (IsKeyPressed(KEY_F))
        {
            FPS = !FPS;
        }

        if (IsKeyPressed(KEY_TAB))
        {
            gaps = !gaps;
        }

        if (IsKeyPressed(KEY_R))
        {
            randR = !randR;
        }
        if (IsKeyPressed(KEY_G))
        {
            randG = !randG;
        }
        if (IsKeyPressed(KEY_B))
        {
            randB = !randB;
        }
        if (IsKeyPressed(KEY_C))
        {
            currentColor = {(unsigned char)random(0, 255), (unsigned char)random(0, 255), (unsigned char)random(0, 255), 255};
            for (int i = 0; i < width * height; ++i)
            {
                grid[i] = EMPTY;
                colors[i] = BLACK;
            }
        }

        if (IsKeyPressed(KEY_S))
        {
            showRandToggles = !showRandToggles;
        }

        Vector2 mouse = GetMousePosition();
        bool leftMouse = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
        bool rightMouse = IsMouseButtonDown(MOUSE_BUTTON_RIGHT);

        if (leftMouse || rightMouse)
        {

            float gridMouseX = mouse.x / screenWidth * width;
            float gridMouseY = mouse.y / screenHeight * height;

            int minX = std::max(0, (int)(gridMouseX - brushSize / 2));
            int maxX = std::min(width, (int)(gridMouseX + brushSize / 2));
            int minY = std::max(0, (int)(gridMouseY - brushSize / 2));
            int maxY = std::min(height, (int)(gridMouseY + brushSize / 2));

            for (int i = minX; i < maxX; ++i)
                for (int j = minY; j < maxY; ++j)
                {
                    int index = j * width + i;

                    // Convert the mouse to a position reletive to the grid
                    float dx = (float)i - gridMouseX;
                    float dy = (float)j - gridMouseY;
                    if (dx * dx + dy * dy < brushSize * brushSize / 4)
                    {
                        if (grid[index] != SAND)
                        {
                            // Give the current color a slight variation
                            // R
                            if (randR)
                            {
                                int r = (int)currentColor.r + (int)random(-variation, variation);
                                currentColor.r = (unsigned char)std::min(255, std::max(0, r));
                            }
                            // G
                            if (randG)
                            {
                                int g = (int)currentColor.g + (int)random(-variation, variation);
                                currentColor.g = (unsigned char)std::min(255, std::max(0, g));
                            }
                            // B
                            if (randB)
                            {
                                int b = (int)currentColor.b + (int)random(-variation, variation);
                                currentColor.b = (unsigned char)std::min(255, std::max(0, b));
                            }
                            colors[index] = currentColor;
                        }

                        if (leftMouse)
                        {
                            grid[index] = SAND;
                        }
                        else
                        {
                            grid[index] = EMPTY;
                        }
                    }
                }
        }

        int start = slideRight ? 0 : width - 1;
        int end = slideRight ? width : -1;
        int step = slideRight ? 1 : -1;

        for (int j = 0; j < iterations; ++j)
        {
            for (int row = height - 2; row >= 0; --row)
            {
                for (int col = start; col != end; col += step)
                {
                    int parity = slideRight ? 0 : 1;
                    bool calculate = true;
                    if (gaps && row % 2 == parity)
                    {
                        calculate = false;
                    }
                    if (calculate)
                    {
                        int i = row * width + col;
                        if (grid[i] == SAND && i < width * height - width && grid[i + width] == EMPTY)
                        {
                            grid[i] = EMPTY;
                            grid[i + width] = SAND;
                            colors[i + width] = colors[i];
                            colors[i] = BLACK;
                        }
                        else if (grid[i] == SAND && i < width * height - width && grid[i + width] == SAND)
                        {
                            if (col > 0 && col < width - 1)
                            {

                                // If down right AND down left is empty
                                if (grid[i + width + 1] == EMPTY && grid[i + width - 1] == EMPTY)
                                {
                                    grid[i] = EMPTY;
                                    // Chose to put the grain of sand left or right
                                    bool right = (random(0, 1) > 0.5);
                                    // Put the grain of sand in the chosen position
                                    if (right)
                                    {
                                        grid[i + width + 1] = SAND;
                                        colors[i + width + 1] = colors[i];
                                        colors[i] = BLACK;
                                    }
                                    else
                                    {
                                        grid[i + width - 1] = SAND;
                                        colors[i + width - 1] = colors[i];
                                        colors[i] = BLACK;
                                    }
                                }
                                // If down right is empty put the grain of sand there
                                else if (grid[i + width + 1] == EMPTY)
                                {
                                    grid[i] = EMPTY;
                                    grid[i + width + 1] = SAND;
                                    colors[i + width + 1] = colors[i];
                                    colors[i] = BLACK;
                                }
                                // If down left is empty put the grain of sand there
                                else if (grid[i + width - 1] == EMPTY)
                                {
                                    grid[i] = EMPTY;
                                    grid[i + width - 1] = SAND;
                                    colors[i + width - 1] = colors[i];
                                    colors[i] = BLACK;
                                }
                                // If down right and down left are both empty
                            }
                            else if (col == 0 && grid[i + width + 1] == EMPTY)
                            {
                                grid[i] = EMPTY;
                                grid[i + width + 1] = SAND;
                                colors[i + width + 1] = colors[i];
                                colors[i] = BLACK;
                            }
                            else if (col == width - 1 && grid[i + width - 1] == EMPTY)
                            {
                                grid[i] = EMPTY;
                                grid[i + width - 1] = SAND;
                                colors[i + width - 1] = colors[i];
                                colors[i] = BLACK;
                            }
                        }
                    }
                }
            }
        }

        // Render pixels based on sand type
        for (int i = 0; i < width * height; ++i)
        {
            if (grid[i] == EMPTY)
            {
                pixels[i] = BLACK;
            }
            else if (grid[i] == SAND)
            {
                pixels[i] = colors[i];
            }
        }
        // Update the texture by the image
        UpdateTexture(screen, pixels);

        BeginDrawing();

        // Draw the texture
        DrawTexturePro(
            screen,
            {0, 0, (float)width, (float)height}, // Source
            {0, 0, screenWidth, screenHeight},   // Destination
            {0, 0},                              // Origin
            0,                                   // Rotation
            WHITE                                // Tint
        );

        if (FPS)
        {
            DrawFPS(10, 10);
        }

        if (lastChanged + scrollBuffer > GetTime())
            DrawCircleLines((int)mouse.x, (int)mouse.y, (brushSize / 2) * ((float)screenWidth / width), WHITE);

        if (showRandToggles)
        {
            DrawCircle(screenWidth - 80, 20, 10, randR ? Color{255, 0, 0, 255} : Color{60, 0, 0, 255});
            DrawCircleLines(screenWidth - 80, 20, 10, WHITE);
            DrawCircle(screenWidth - 50, 20, 10, randG ? Color{0, 255, 0, 255} : Color{0, 60, 0, 255});
            DrawCircleLines(screenWidth - 50, 20, 10, WHITE);
            DrawCircle(screenWidth - 20, 20, 10, randB ? Color{0, 0, 255, 255} : Color{0, 0, 60, 255});
            DrawCircleLines(screenWidth - 20, 20, 10, WHITE);
        }

        EndDrawing();
    }
    CloseWindow();
}

float random(double a, double b)
{
    return a + (float)rand() / RAND_MAX * (b - a);
}
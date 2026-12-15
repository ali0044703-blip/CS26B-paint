//hassan ali
//bscs26036
#include "helper.h"
#include "raylib.h"
#include <vector>

static bool g_window_open = false;   // window currently open
static bool g_window_closed = false; // window was closed: display() must not reopen it
static int g_fps = 60;
static int g_win_w = 0;
static int g_win_h = 0;
static Texture2D g_texture = {};
static int g_tex_w = 0;
static int g_tex_h = 0;
static std::vector<Color> g_pixels;
float zoom = 1.0;
static int clamp_int(int val, int lo, int hi) {
    if (val < lo) return lo;
    if (val > hi) return hi;
    return val;
}

static void sync_texture(const Picture& img) {
    int w = clamp_int(img.W, 1, 1000);
    int h = clamp_int(img.H, 1, 1000);

    g_pixels.resize(static_cast<size_t>(w) * static_cast<size_t>(h));
    int y = 0;
    while (y < h) {
        int x = 0;
        while (x < w) {
            unsigned char r = img.pic[y][x][0];
            unsigned char g = img.pic[y][x][1];
            unsigned char b = img.pic[y][x][2];
            g_pixels[y * w + x] = Color{ r, g, b, 255 };
            x++;
        }
        y++;
    }

    // Same size as last frame: just upload the new pixels.
    if (g_texture.id != 0 && w == g_tex_w && h == g_tex_h) {
        UpdateTexture(g_texture, g_pixels.data());
        return;
    }

    // Size changed (or first frame): create a new texture.
    if (g_texture.id != 0) {
        UnloadTexture(g_texture);
        g_texture.id = 0;
    }

    Image ray_img = {};
    ray_img.data = g_pixels.data();
    ray_img.width = w;
    ray_img.height = h;
    ray_img.mipmaps = 1;
    ray_img.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

    g_texture = LoadTextureFromImage(ray_img);
    g_tex_w = w;
    g_tex_h = h;
}
//visualization on canvas
void drawToolbar()
{
    DrawRectangle(0, 0, 1000, 135, LIGHTGRAY);
    DrawRectangle(10, 10, 80, 38, WHITE);
    DrawText("Brush", 25, 19, 18, BLACK);

    DrawRectangle(100, 10, 80, 38, WHITE);
    DrawText("Rectangle", 105, 19, 16, BLACK);

    DrawRectangle(200, 10, 80, 38, WHITE);
    DrawText("Circle", 215, 19, 18, BLACK);
    //traingle
    DrawRectangle(290, 10, 70, 38, WHITE);
    DrawText("Triangle", 295, 19, 16, BLACK);

    DrawRectangle(370, 10, 35, 35, RED);
    DrawRectangle(415, 10, 35, 35, GREEN);
    DrawRectangle(460, 10, 35, 35, BLUE);
    DrawRectangle(505, 10, 35, 35, YELLOW);
    DrawRectangle(550, 10, 35, 35, BLACK);
    //purple
    DrawRectangle(370, 58, 35, 35, PURPLE);
    //brown
    DrawRectangle(415, 58, 35, 35, BROWN);
    DrawRectangle(460, 58, 35, 35, DARKGREEN);
    DrawRectangle(505, 58, 35, 35, GRAY);
    DrawRectangle(550, 58, 35, 35, DARKBLUE);
    // Open button
    DrawRectangle(610, 10, 80, 38, WHITE);
    DrawText("Open", 628, 19, 18, BLACK);
    // Save button
    DrawRectangle(700, 10, 80, 38, WHITE);
    DrawText("Save", 718, 19, 18, BLACK);
    //eraser
    DrawRectangle(800, 10, 80, 38, WHITE);
    DrawText("Eraser", 810, 19, 18, BLACK);
    //clear
    DrawRectangle(900, 10, 60, 38, WHITE);
    DrawText("Clear", 905, 19, 18, BLACK);
    // Zoom In
    DrawRectangle(10, 58, 80, 38, WHITE);
    DrawText("Zoom +", 25, 66, 18, BLACK);

    // Zoom Out
    DrawRectangle(100, 58, 80, 38, WHITE);
    DrawText("Zoom -", 105, 66, 18, BLACK);
    // Close button
    DrawRectangle(965, 10, 30, 38, RED);
    DrawText("X", 974, 18, 22, WHITE);
    // Line button
    DrawRectangle(200, 58, 80, 38, WHITE);
    DrawText("Line", 215, 66, 18, BLACK);
    // Arc button
    DrawRectangle(290, 58, 70, 38, WHITE);
    DrawText("Arc", 295, 66, 18, BLACK);
    //graytint
    DrawRectangle(610, 58, 80, 38, WHITE);
    DrawText("Gray Tint", 615, 66, 16, GRAY);
    //redTint
    DrawRectangle(700, 58, 80, 38, WHITE);
    DrawText("Red Tint", 705, 66, 16, RED);
    // greenTint
    DrawRectangle(800, 58, 80, 38, WHITE);
    DrawText("GreenTint", 805, 66, 16, GREEN);
    //mirror
    DrawRectangle(890, 58, 50, 38, WHITE);
    DrawText("H-M", 895, 66, 16, BLACK);
    DrawRectangle(945, 58, 50, 38, WHITE);
    DrawText("V-M", 950, 66, 16, BLACK);
    //border
    DrawRectangle(10, 105, 60, 25, WHITE);
    DrawText("Border", 13, 110, 17, BLACK);
    // Frame button
    DrawRectangle(80, 105, 60, 25, WHITE);
    DrawText("Frame", 88, 110, 17, BLACK);

}
bool display(Picture& img, int fps) {
    if (g_window_closed) return false;

    int w = clamp_int(img.W, 100, 1000);
    int h = clamp_int(img.H, 100, 800);

    if (!g_window_open) {
        SetTraceLogLevel(LOG_NONE);   // hide raylib messages (use LOG_WARNING to see warnings)
        InitWindow(w, h, "Canvas");
        SetExitKey(KEY_NULL);            // Esc does not close the window
        g_win_w = w;
        g_win_h = h;
        if (fps > 0) {
            g_fps = fps;
        }
        else {
            g_fps = 60;
        }
        SetTargetFPS(g_fps);
        g_window_open = true;
    }
    else {
        if (fps > 0 && fps != g_fps) {
            g_fps = fps;
            SetTargetFPS(g_fps);
        }
        if (w != g_win_w || h != g_win_h) {   // picture size changed: resize window
            SetWindowSize(w, h);
            g_win_w = w;
            g_win_h = h;
        }
    }

    if (WindowShouldClose()) {
        close_display();
        return false;
    }

    sync_texture(img);

    BeginDrawing();
    ClearBackground(RAYWHITE);
    if (g_texture.id != 0) {
        DrawTextureEx(g_texture, { 0, 100 }, 0, zoom, WHITE);
        drawToolbar();
    }
    EndDrawing();   // also reads new mouse/keyboard input

    if (WindowShouldClose()) {
        close_display();
        return false;
    }
    return true;
}
void setZoom(float value)
{
    zoom = value;
}
void close_display() {
    g_window_closed = true;
    if (!g_window_open) return;
    if (g_texture.id != 0) {
        UnloadTexture(g_texture);
        g_texture.id = 0;
    }
    CloseWindow();
    g_window_open = false;
}

Position get_mouse_pos() {
    Position pos = { 0, 0 };
    if (g_window_open) {
        pos.x = GetMouseX();
        pos.y = GetMouseY();
    }
    return pos;
}

bool is_mouse_left_down() {
    return g_window_open && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
}

bool is_mouse_right_down() {
    return g_window_open && IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
}

bool is_mouse_left_pressed() {
    return g_window_open && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool is_mouse_right_pressed() {
    return g_window_open && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
}

bool is_key_down(int key_code) {
    return g_window_open && IsKeyDown(key_code);
}

bool is_key_pressed(int key_code) {
    return g_window_open && IsKeyPressed(key_code);
}

double get_time() {
    if (!g_window_open) return 0.0;
    return GetTime();
}

#include "raylib.h"
#include "feature.h"

float zoom = 1.0;

void setZoom(float value)
{
    zoom = value;
}
float getZoom()
{
    return zoom;
}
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
    DrawRectangle(10, 105, 80, 25, WHITE);
    DrawText("Border", 15, 110, 17, BLACK);
    // Frame button
    DrawRectangle(100, 105, 80, 25, WHITE);
    DrawText("Frame", 105, 110, 17, BLACK);

}

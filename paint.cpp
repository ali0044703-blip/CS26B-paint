//hassan ali
//bscs26036
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
#include <cstdint>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
unsigned char brushRed = 0;
unsigned char brushGreen = 0;
unsigned char brushBlue = 0;
void setBlack()
{
    brushRed = 0;
    brushGreen = 0;
    brushBlue = 0;
}

void setRed()
{
    brushRed = 255;
    brushGreen = 0;
    brushBlue = 0;
}

void setGreen()
{
    brushRed = 0;
    brushGreen = 255;
    brushBlue = 0;
}

void setBlue()
{
    brushRed = 0;
    brushGreen = 0;
    brushBlue = 255;
}

void setYellow()
{
    brushRed = 255;
    brushGreen = 255;
    brushBlue = 0;
}
void selectBrushColor(int key)
{
    if (key == '1')
        setRed();

    else if (key == '2')
        setGreen();

    else if (key == '3')
        setBlue();

    else if (key == '4')
        setYellow();

    else if (key == '5')
        setBlack();
}
bool loadbmp(const char* filename, Picture& img) {
    ifstream filein(filename, ios::binary);
    if (!filein) {
        return false;
    }
    unsigned char header[54];
    filein.read((char*)header, 54);
    if (!filein) {
        return false;
    }
    if (header[0] != 'B' || header[1] != 'M') {
        return false;
    }
    if (header[28] != 24 || header[29] != 0) {
        return false;
    }
    if (header[30] != 0 || header[31] != 0 || header[32] != 0 || header[33] != 0){
        return false;
    }
    int width = *(int*)&header[18];
    int height = *(int*)&header[22];
    int dataposition = *(int*)&header[10];
    if (width <= 0 || height <= 0 || width > 1000 || height > 1000) {
        return false;
    }
    if (dataposition > 54) {
        return false;
    }
    int padding = (4 - (width * 3) % 4) % 4;
    unsigned char copy; 
    int i = 0;
    while (i < dataposition - 54) {
        filein.read((char*)&copy, 1);
        i++;
    }
    img.W = width;
    img.H = height;
    int y = height - 1;
    while (y >= 0) {
        int x = 0;
        while (x < width) {
            unsigned char blue, green, red;
            filein.read((char*)&blue, 1);
            filein.read((char*)&green, 1);
            filein.read((char*)&red, 1);
            img.pic[y][x][0] = red;
            img.pic[y][x][1] = green;
            img.pic[y][x][2] = blue;
            x++;
        }
        i = 0;
        while (i < padding) {
            filein.read((char*)&copy, 1);
            i++;
        }
        y--;
    }
    return true;
}
void openBMP(Picture& img)
{
    char filename[100];

    cout << "Enter BMP filename: ";
    cin >> filename;

    if (loadbmp(filename, img))
        cout << "Image opened successfully!" << endl;
    else
        cout << "Unable to open BMP image!" << endl;
}
int main() {
    img.W = 900;
    img.H = 900;

    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 225;
            x++;
        }
        y++;
    }

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('1'))
            selectBrushColor('1');

        if (is_key_pressed('2'))
            selectBrushColor('2');

        if (is_key_pressed('3'))
            selectBrushColor('3');

        if (is_key_pressed('4'))
            selectBrushColor('4');

        if (is_key_pressed('5'))
            selectBrushColor('5');

        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        // Open BMP image
        if (is_key_pressed('O'))
        {
            openBMP(img);
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -2;
            while (dy <= 2) {
                int dx = -2;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = brushRed;
                        img.pic[py][px][1] = brushGreen;
                        img.pic[py][px][2] = brushBlue;
                    }
                    dx++;
                }
                dy++;
            }
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/
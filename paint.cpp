//hassan ali
//bscs26036
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
#include <cstdint>
#include <cmath>
#include "feature.h"
using namespace std;

Picture img;
int imageW = 0;
int imageH = 0;
bool imageopen = false;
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
void setPurple() {
    brushRed = 180;
    brushGreen = 0;
    brushBlue = 255;
}
void setDarkgreen() {
    brushRed = 0;
    brushGreen = 100;
    brushBlue = 0;
}
void setBrown() {
    brushRed = 135;
    brushGreen = 69;
    brushBlue = 19;
}
void setGrey() {
    brushRed = 128;
    brushGreen = 128;
    brushBlue = 128;
}
void setNavyblue() {
    brushRed = 0;
    brushGreen = 0;
    brushBlue = 128;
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
    else if (key == '6')
        setPurple();
}

bool loadbmp(const char* filename, Picture& img)
{
    ifstream filein(filename, ios::binary);

    if (!filein)
        return false;

    unsigned char header[54];

    filein.read((char*)header, 54);

    if (!filein)
        return false;

    if (header[0] != 'B' || header[1] != 'M')
        return false;

    if (header[28] != 24 || header[29] != 0)
        return false;

    if (header[30] != 0 || header[31] != 0 ||
        header[32] != 0 || header[33] != 0)
        return false;

    int width = *(int*)&header[18];
    int height = *(int*)&header[22];
    int dataposition = *(int*)&header[10];

    if (width <= 0 || height <= 0 ||
        width > img.W || height > img.H)
        return false;

    if (dataposition < 54)
        return false;

    int padding = (4 - (width * 3) % 4) % 4;

    unsigned char copy;
    int i = 0;

    while (i < dataposition - 54)
    {
        filein.read((char*)&copy, 1);

        if (!filein)
            return false;

        i++;
    }

    // Set background
    int row = 0;

    while (row < img.H)
    {
        int col = 0;

        while (col < img.W)
        {
            img.pic[row][col][0] = 180;
            img.pic[row][col][1] = 180;
            img.pic[row][col][2] = 180;

            col++;
        }

        row++;
    }

    int y = height - 1;

    while (y >= 0)
    {
        int x = 0;

        while (x < width)
        {
            unsigned char blue, green, red;

            filein.read((char*)&blue, 1);
            filein.read((char*)&green, 1);
            filein.read((char*)&red, 1);

            if (!filein)
                return false;

            img.pic[y][x][0] = red;
            img.pic[y][x][1] = green;
            img.pic[y][x][2] = blue;

            x++;
        }

        i = 0;

        while (i < padding)
        {
            filein.read((char*)&copy, 1);

            if (!filein)
                return false;

            i++;
        }

        y--;
    }
    imageW = width;
    imageH = height;
    imageopen = true;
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

bool savebmp(const char* filename, Picture& img)
{
    ofstream fileout(filename, ios::binary);

    if (!fileout)
        return false;

    unsigned char header[54] = { 0 };

    int padding = (4 - (img.W * 3) % 4) % 4;
    int imagesize = (img.W * 3 + padding) * img.H;
    int filesize = 54 + imagesize;

    header[0] = 'B';
    header[1] = 'M';

    header[2] = filesize;
    header[3] = filesize >> 8;
    header[4] = filesize >> 16;
    header[5] = filesize >> 24;

    header[10] = 54;
    header[14] = 40;

    header[18] = img.W;
    header[19] = img.W >> 8;
    header[20] = img.W >> 16;
    header[21] = img.W >> 24;

    header[22] = img.H;
    header[23] = img.H >> 8;
    header[24] = img.H >> 16;
    header[25] = img.H >> 24;

    header[26] = 1;
    header[28] = 24;

    header[34] = imagesize;
    header[35] = imagesize >> 8;
    header[36] = imagesize >> 16;
    header[37] = imagesize >> 24;

    fileout.write((char*)header, 54);

    if (!fileout)
        return false;

    unsigned char zero = 0;

    int y = img.H - 1;

    while (y >= 0)
    {
        int x = 0;

        while (x < img.W)
        {
            unsigned char blue = img.pic[y][x][2];
            unsigned char green = img.pic[y][x][1];
            unsigned char red = img.pic[y][x][0];

            fileout.write((char*)&blue, 1);
            fileout.write((char*)&green, 1);
            fileout.write((char*)&red, 1);

            x++;
        }

        int i = 0;

        while (i < padding)
        {
            fileout.write((char*)&zero, 1);
            i++;
        }

        y--;
    }

    return true;
}

// Shape variables
int shape = 0;

int startx, starty;
int endx, endy;

bool drawing = false;

float currentZoom = 1.0;
void grayTint(Picture& img)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            int v = (img.pic[y][x][0] +
                img.pic[y][x][1] +
                img.pic[y][x][2]) / 3;

            img.pic[y][x][0] = v;
            img.pic[y][x][1] = v;
            img.pic[y][x][2] = v;
            x++;
        }

        y++;
    }
}
void redTint(Picture& img)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            int v = img.pic[y][x][0] + 30;

            if (v > 255)
            {
                v = 255;
            }

            img.pic[y][x][0] = v;

            x++;
        }

        y++;
    }
}
void GreenTint(Picture& img)
{
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            int v = img.pic[y][x][1] + 30;

            if (v > 255)
            {
                v = 255;
            }

            img.pic[y][x][1] = v;

            x++;
        }

        y++;
    }
}
void mirror(Picture& img, bool horizontal,int width,int height)
{
    if (horizontal)
    {
        int r = 0;

        while (r < height)
        {
            int c = 0;

            while (c < width / 2)
            {
                int opposite_c = width - 1 - c;
                int channel = 0;

                while (channel < 3)
                {
                    unsigned char temp = img.pic[r][c][channel];

                    img.pic[r][c][channel] =
                        img.pic[r][opposite_c][channel];

                    img.pic[r][opposite_c][channel] = temp;

                    channel++;
                }

                c++;
            }

            r++;
        }
    }
    else 
    {
        int r = 0;

        while (r < height / 2)
        {
            int opposite_r = height - 1 - r;
            int c = 0;

            while (c < width)
            {
                int channel = 0;

                while (channel < 3)
                {
                    unsigned char temp = img.pic[r][c][channel];

                    img.pic[r][c][channel] =
                        img.pic[opposite_r][c][channel];

                    img.pic[opposite_r][c][channel] = temp;

                    channel++;
                }

                c++;
            }

            r++;
        }
    }
}
void addBorder(int thickness,int width,int height)
{
    if (thickness <= 0 || width <= 0 || height <= 0)
        return;

    int r = 0;

    while (r < height)
    {
        int c = 0;

        while (c < width)
        {
            if (r < thickness || r >= height - thickness ||
                c < thickness || c >= width - thickness)
            {
                img.pic[r][c][0] = brushRed;
                img.pic[r][c][1] = brushGreen;
                img.pic[r][c][2] = brushBlue;
            }

            c++;
        }

        r++;
    }
}
void addFrame(int thickness)
{
    if (thickness <= 0)
        return;

    // If no image is open, add frame inside canvas
    if (imageopen == false)
    {
        addBorder(thickness, img.W, img.H);
        return;
    }

    // Check available space around opened image
    int max_t_w = (1000 - imageW) / 2;
    int max_t_h = (1000 - imageH) / 2;

    if (max_t_w < thickness)
        thickness = max_t_w;

    if (max_t_h < thickness)
        thickness = max_t_h;

    if (thickness <= 0)
        return;

    int oldW = imageW;
    int oldH = imageH;

    int newW = oldW + 2 * thickness;
    int newH = oldH + 2 * thickness;

    // Move original image pixels
    int r = oldH - 1;

    while (r >= 0)
    {
        int c = oldW - 1;

        while (c >= 0)
        {
            int channel = 0;

            while (channel < 3)
            {
                img.pic[r + thickness][c + thickness][channel] =
                    img.pic[r][c][channel];

                channel++;
            }

            c--;
        }

        r--;
    }

    // Add frame around opened image
    r = 0;

    while (r < newH)
    {
        int c = 0;

        while (c < newW)
        {
            if (r < thickness || r >= newH - thickness ||
                c < thickness || c >= newW - thickness)
            {
                img.pic[r][c][0] = brushRed;
                img.pic[r][c][1] = brushGreen;
                img.pic[r][c][2] = brushBlue;
            }

            c++;
        }

        r++;
    }

    imageW = newW;
    imageH = newH;
}
int main()
{
    img.W = 1000;
    img.H = 730;

    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            img.pic[y][x][0] = 255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 225;

            x++;
        }

        y++;
    }

    // cout << "Hold left mouse: paint | Q: quit\n";

    while (display(img, 60))
    {
        // Keyboard colors
        //if (is_key_pressed('1'))
        //    selectBrushColor('1');

        //if (is_key_pressed('2'))
        //    selectBrushColor('2');

        //if (is_key_pressed('3'))
        //    selectBrushColor('3');

        //if (is_key_pressed('4'))
        //    selectBrushColor('4');

        //if (is_key_pressed('5'))
        //    selectBrushColor('5');

        //if (is_key_pressed('6'))
        //    selectBrushColor('6');

        //if (is_key_pressed('Q'))
        //    close_display();

        //// Open BMP
        //if (is_key_pressed('O'))
        //    openBMP(img);

        //// Save BMP
        //if (is_key_pressed('S'))
        //{
        //    char filename[100];

        //    cout << "Enter filename to save: ";
        //    cin >> filename;

        //    if (savebmp(filename, img))
        //        cout << "Image saved successfully!" << endl;
        //    else
        //        cout << "Unable to save image!" << endl;
        //}

        //if (is_key_pressed('R'))
        //    shape = 1;

        //if (is_key_pressed('P'))
        //    shape = 0;

        // Toolbar buttons
        if (is_mouse_left_pressed())
        {
            Position pos = get_mouse_pos();
            if (pos.y <= 48)
            {
                if (pos.x >= 10 && pos.x <= 90)
                    shape = 0;

                else if (pos.x >= 100 && pos.x <= 190)
                    shape = 1;
                //for triangle
                else if (pos.x >= 290 && pos.x <= 360)
                    shape = 4;

                else if (pos.x >= 200 && pos.x <= 280)
                    shape = 2;

                else if (pos.x >= 370 && pos.x <= 405)
                    setRed();

                else if (pos.x >= 415 && pos.x <= 450)
                    setGreen();

                else if (pos.x >= 460 && pos.x <= 495)
                    setBlue();

                else if (pos.x >= 505 && pos.x <= 540)
                    setYellow();

                else if (pos.x >= 550 && pos.x <= 585)
                    setBlack();
                // Open button
                else if (pos.x >= 610 && pos.x <= 690)
                    openBMP(img);

                // Save button
                else if (pos.x >= 700 && pos.x <= 780)
                {
                    char filename[100];

                    cout << "Enter filename to save: ";
                    cin >> filename;

                    if (savebmp(filename, img))
                        cout << "Image saved successfully!" << endl;
                    else
                        cout << "Unable to save image!" << endl;
                }

                // Eraser
                else if (pos.x >= 800 && pos.x <= 880)
                    shape = 3;

                // Clear All
                else if (pos.x >= 900 && pos.x <= 960)
                {
                    int y = 0;

                    while (y < img.H)
                    {
                        int x = 0;

                        while (x < img.W)
                        {
                            img.pic[y][x][0] = 255;
                            img.pic[y][x][1] = 255;
                            img.pic[y][x][2] = 225;

                            x++;
                        }

                        y++;
                    }
                }
                //close
                else if (pos.x >= 965 && pos.x <= 995)
                    close_display();
            }
            else if (pos.y >= 58 && pos.y <= 93)
            {
                // Zoom In
                if (pos.x >= 10 && pos.x <= 90)
                {
                    if (currentZoom < 3.0)
                        currentZoom += 0.25;

                    setZoom(currentZoom);
                }

                // Zoom Out
                else if (pos.x >= 100 && pos.x <= 180)
                {
                    if (currentZoom > 0.50)
                        currentZoom -= 0.25;

                    setZoom(currentZoom);
                }
                //purple
                else if (pos.x >= 370 && pos.x < 405)
                    setPurple();
                else if (pos.x >= 415 && pos.x <= 450)
                    setBrown();
                else if (pos.x >= 460 && pos.x <= 495)
                    setDarkgreen();
                else if (pos.x >= 505 && pos.x <= 540)
                    setGrey();
                else if (pos.x >= 550 && pos.x <= 585)
                    setNavyblue();
                else if (pos.x >= 200 && pos.x <= 280)
                    shape = 5;
                else if (pos.x >= 290 && pos.x <= 360)
                    shape = 6;
                //graytint
                else if (pos.x >= 610 && pos.x <= 690)
                    grayTint(img);
                //redtint
                else if (pos.x >= 700 && pos.x <= 780)
                    redTint(img);
                else if (pos.x >= 800 && pos.x <= 880)
                    GreenTint(img);
                // Horizontal mirror
                else if (pos.x >= 890 && pos.x <= 940)
                {
                    if (imageopen == true)
                        mirror(img, true, imageW, imageH);
                    else
                        mirror(img, true, img.W, img.H);
                }
                // Vertical mirror
                else if (pos.x >= 945 && pos.x <= 995)
                {
                    if (imageopen == true)
                        mirror(img, false, imageW, imageH);
                    else
                        mirror(img, false, img.W, img.H);
                }
            }
            else if (pos.y >= 105 && pos.y <= 130) 
            {    
                if (pos.x >= 10 && pos.x <= 70)
                    if (imageopen == true) {
                        addBorder(10, imageW, imageH);
                    }
                    else {
                        addBorder(10, img.W, img.H);
                    }
                else if (pos.x >= 80 && pos.x <= 140)
                    addFrame(20);
            }
        }
        // Start rectangle or circle
        if (is_mouse_left_pressed() && (shape == 1 || shape == 2 || shape==4 || shape==5 || shape==6 ))
        {
            Position pos = get_mouse_pos();

            if (pos.y > 100)
            {
                startx = (int)(pos.x / currentZoom);
                starty = (int)((pos.y - 100) / currentZoom);

                drawing = true;
            }
        }

        // Finish rectangle or circle
        if (drawing && !is_mouse_left_down())
        {
            Position pos = get_mouse_pos();

            endx = (int)(pos.x / currentZoom);
            endy = (int)((pos.y - 100) / currentZoom);

            drawing = false;

            if (shape == 1)
            {
                int left = startx;
                int right = endx;
                int top = starty;
                int down = endy;

                if (left > right)
                {
                    int temp = left;
                    left = right;
                    right = temp;
                }

                if (top > down)
                {
                    int temp = top;
                    top = down;
                    down = temp;
                }

                int y = top;

                while (y <= down)
                {
                    int x = left;

                    while (x <= right)
                    {
                        if (x >= 0 && x < img.W &&
                            y >= 0 && y < img.H)
                        {
                            img.pic[y][x][0] = brushRed;
                            img.pic[y][x][1] = brushGreen;
                            img.pic[y][x][2] = brushBlue;
                        }

                        x++;
                    }

                    y++;
                }
            }

            // Circle
            else if (shape == 2)
            {
                int dx = endx - startx;
                int dy = endy - starty;

                int radius = sqrt(dx * dx + dy * dy);

                int y = starty - radius;

                while (y <= starty + radius)
                {
                    int x = startx - radius;

                    while (x <= startx + radius)
                    {
                        int a = x - startx;
                        int b = y - starty;

                        if (a * a + b * b <= radius * radius)
                        {
                            if (x >= 0 && x < img.W &&
                                y >= 0 && y < img.H)
                            {
                                img.pic[y][x][0] = brushRed;
                                img.pic[y][x][1] = brushGreen;
                                img.pic[y][x][2] = brushBlue;
                            }
                        }

                        x++;
                    }

                    y++;
                }
            }
            //for triangle
            else if (shape == 4)
            {
                int middle = (startx + endx) / 2;

                int top = starty;
                int bottom = endy;

                int y = top;

                while (y <= bottom)
                {
                    int width = (y - top) / 2;

                    int x = middle - width;

                    while (x <= middle + width)
                    {
                        if (x >= 0 && x < img.W &&
                            y >= 0 && y < img.H)
                        {
                            img.pic[y][x][0] = brushRed;
                            img.pic[y][x][1] = brushGreen;
                            img.pic[y][x][2] = brushBlue;
                        }

                        x++;
                    }

                    y++;
                }
            }
            else if (shape == 5)
            {
                int x1 = startx;
                int y1 = starty;
                int x2 = endx;
                int y2 = endy;

                int dx = abs(x2 - x1);
                int dy = abs(y2 - y1);

                int steps = dx;

                if (dy > dx)
                    steps = dy;

                if (steps == 0)
                    steps = 1;

                float x = x1;
                float y = y1;

                float xIncrement = (float)(x2 - x1) / steps;
                float yIncrement = (float)(y2 - y1) / steps;

                int i = 0;

                while (i <= steps)
                {
                    if (x >= 0 && x < img.W &&
                        y >= 0 && y < img.H)
                    {
                        img.pic[(int)y][(int)x][0] = brushRed;
                        img.pic[(int)y][(int)x][1] = brushGreen;
                        img.pic[(int)y][(int)x][2] = brushBlue;
                    }

                    x += xIncrement;
                    y += yIncrement;
                    i++;
                }
            }
            else if (shape == 6)
            {
                int dx = endx - startx;
                int dy = endy - starty;
                int radius = sqrt(dx * dx + dy * dy);

                int y;

                if (endy < starty)
                    y = starty - radius;
                else
                    y = starty;

                int lastY;

                if (endy < starty)
                    lastY = starty;
                else
                    lastY = starty + radius;

                while (y <= lastY)
                {
                    int x = startx - radius;

                    while (x <= startx + radius)
                    {
                        int a = x - startx;
                        int b = y - starty;

                        if (a * a + b * b <= radius * radius &&
                            a * a + b * b >= (radius - 1) * (radius - 1))
                        {
                            if (x >= 0 && x < img.W && y >= 0 && y < img.H)
                            {
                                img.pic[y][x][0] = brushRed;
                                img.pic[y][x][1] = brushGreen;
                                img.pic[y][x][2] = brushBlue;
                            }
                        }

                        x++;
                    }

                    y++;
                }
            }
        }

        // Brush
        if (is_mouse_left_down() && shape == 0)
        {
            Position pos = get_mouse_pos();

            if (pos.y > 100)
            {
                int dy = -2;

                while (dy <= 2)
                {
                    int dx = -2;

                    while (dx <= 2)
                    {
                        int px = (int)(pos.x / currentZoom) + dx;
                        int py = (int)((pos.y - 100) / currentZoom) + dy;

                        if (px >= 0 && px < img.W &&
                            py >= 0 && py < img.H)
                        {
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

        // Eraser
        if (is_mouse_left_down() && shape == 3)
        {
            Position pos = get_mouse_pos();

            if (pos.y > 100)
            {
                int dy = -7;

                while (dy <= 7)
                {
                    int dx = -7;

                    while (dx <= 7)
                    {
                        int px = (int)(pos.x / currentZoom) + dx;
                        int py = (int)((pos.y - 100) / currentZoom) + dy;

                        if (px >= 0 && px < img.W &&
                            py >= 0 && py < img.H)
                        {
                            img.pic[py][px][0] = 255;
                            img.pic[py][px][1] = 255;
                            img.pic[py][px][2] = 225;
                        }

                        dx++;
                    }

                    dy++;
                }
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
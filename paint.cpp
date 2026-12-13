// Roll Number Bscs26058
//test
#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
Colour col;
Picture oldImg;

int main() {
    img.W = 400;
    img.H = 300;
    col.scalesize = 10;
    col.lineMode = false;
    col.currentColour[0] = 255;
    col.currentColour[1] = 255;
    col.currentColour[2] = 0;
    col.cropping = false;
    col.cropped = false;
    col.cropToggle = false;


    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = 255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 255;
            x++;
        }
        y++;
    }

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    while (display(img, col.fps)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        if (is_key_pressed('R')) {
            col.red();   // turns the paint colour red
        }
        if (is_key_pressed('W')) {
            col.tint();   // turns the paint colour red
        }
        if (is_key_pressed('D')) {
            col.read_number();   // turns the paint colour red
        }
        if (is_key_pressed('G')) {
            col.grey();   // turns the paint colour grey
        }
        if (is_key_pressed('L')) {
            col.lineToggle();   // turns the paint colour grey
        }
        if (is_key_pressed('P')) {
            col.currentshape += 1;
            if(col.currentshape > 4){ col.currentshape = 1;}
            cout << "Current Shape: " << col.currentshape << "\n"; 
        }
        if (is_key_pressed('K')) {
            col.shape();   // turns the paint colour grey
            cout << "Shape Toggled "<< "\n"; 
        }
        if (is_key_pressed('=')) {
            col.scale();
            col.textSize = col.scalesize;   // turns the paint colour grey
            cout << "Scale: " << col.scalesize << "\n"; 
        }
        if (is_key_pressed('S') && col.cropped == true) {
            col.stretch(img);   // turns the paint colour grey
            cout << "Stretched: \n"; 
        }
        if (is_key_pressed('T') && col.cropped == true) {
            col.text(img);   // turns the paint colour grey
            cout << "Text Written \n"; 
        }
        if (is_key_pressed('M')) {
            col.mirror(img);   // turns the paint colour grey
            cout << "Mirrored Image \n"; 
        }
        if (is_key_pressed('C')) {
            if(col.cropToggle == true){col.cropToggle = false; cout << "Cropping Off \n";}
            else if (col.cropToggle == false){
            col.cropToggle = true;   // turns the paint colour grey
            cout << "Cropping ON \n"; 
            }
        }
        if (is_key_pressed('B')) {
            img.border();   // turns the paint colour grey
            int y = 0;
            while (y < img.H) {
                int x = 0;
            while (x < img.W) {
                img.pic[y][x][0] = 255;
                img.pic[y][x][1] = 255;
                img.pic[y][x][2] = 255;
                x++;
            }
            y++;
            }
            cout << "Width: " << img.W << " Height" << img.H << "\n"; 
        }
        if(is_key_pressed('F')){img.frame();}
        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            col.lineStartx = pos.x;
            col.lineStarty = pos.y;
            oldImg = img;
            if(col.cropToggle == true){col.cropping = true;}
        }
        if(!is_mouse_left_down() && col.cropping == true)
        {
            Position pos = get_mouse_pos();
            col.crop(img,pos.x,pos.y);
            cout << "Cropped Area \n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held and linemode is not true
        if (is_mouse_left_down() && col.lineMode == false && col.cropping == false) {
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = col.scalesize * -1;
            while (dy <= 2) {
                int dx = col.scalesize * -1;
                while (dx <= 2) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        img.pic[py][px][0] = col.currentColour[0];
                        img.pic[py][px][1] = col.currentColour[1];
                        img.pic[py][px][2] = col.currentColour[2];
                    }
                    dx++;
                }
                dy++;
            }
        }
        if (is_mouse_left_down() && col.lineMode == true && col.cropping == false) {
            Position pos = get_mouse_pos();
            img = oldImg;
            col.line(img, col.lineStartx, col.lineStarty,pos.x, pos.y, col);
        }
        if (is_mouse_left_down() && col.shapeMode == true && col.cropping == false) {
            Position pos = get_mouse_pos();
            img = oldImg;
            if(col.currentshape == 1) col.rectangle(img,pos.x,pos.y,col.scalesize,col);
            if(col.currentshape == 2) col.circle(img,pos.x,pos.y,col.scalesize,col);
            if(col.currentshape == 3) col.triangle(img,pos.x,pos.y,col.scalesize,col);
            if(col.currentshape == 4) col.arc(img,pos.x,pos.y,col.scalesize,col);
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
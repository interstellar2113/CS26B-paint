// Roll number: BSCS26094

#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
Picture backup;

const int key_esc = 256;
const int key_down = 264;
const int key_up = 265;

void show_controls() {
    cout << endl;
    cout << "tools (press the key, then use the mouse)" << endl;
    cout << "P pen   E eraser   L line   R rectangle   O circle" << endl;
    cout << "T triangle   A arc   C crop   W text" << endl;
    cout << endl;
    cout << "changes to the whole picture (press once)" << endl;
    cout << "G grey   D red   N tint   M mirror   B border   F frame" << endl;
    cout << "Z scale   X stretch" << endl;
    cout << endl;
    cout << "1 to 9 pick a colour   right click picks the colour under the mouse" << endl;
    cout << "up and down arrows change the brush size" << endl;
    cout << "U undo   S save   Esc cancel   H help   Q quit" << endl;
    cout << endl;
}

void tool_help(char tool) {
    if (tool == 'P') {
        cout << "pen: hold the left mouse button and move" << endl;
    }
    else if (tool == 'E') {
        cout << "eraser: hold the left mouse button and move" << endl;
    }
    else if (tool == 'L') {
        cout << "line: click the start, then the end" << endl;
    }
    else if (tool == 'R') {
        cout << "rectangle: click one corner, then the opposite corner" << endl;
    }
    else if (tool == 'O') {
        cout << "circle: click the centre, then a point on the edge" << endl;
    }
    else if (tool == 'T') {
        cout << "triangle: click the three corners" << endl;
    }
    else if (tool == 'A') {
        cout << "arc: click the centre, then a point on the edge (the top half is drawn)" << endl;
    }
    else if (tool == 'C') {
        cout << "crop: click one corner, then the opposite corner" << endl;
    }
    else if (tool == 'W') {
        cout << "text: click where the text should start" << endl;
    }
}

int main() {
    char filename[100];
    cout << "type the name of a bmp file to open (or type new for a blank canvas): ";
    cin >> filename;
    if (load_bmp(img, filename)) {
        cout << "opened " << filename << endl;
    }
    else {
        cout << "starting with a blank canvas" << endl;
        blank(img, 800, 600);
    }
    copy_picture(img, backup);

    int palette[9][3] = { {0, 0, 0}, {255, 255, 255}, {255, 0, 0}, {0, 180, 0}, {0, 0, 255},
                          {255, 220, 0}, {255, 130, 0}, {150, 0, 200}, {120, 70, 20} };
    int colour[3] = {0, 0, 0};
    int white[3] = {255, 255, 255};
    int size = 4;
    char tool = 'P';
    char keys[] = "PELROTACW";
    int xs[3];
    int ys[3];
    int clicks = 0;
    int last_x = 0;
    int last_y = 0;
    char words[40];

    show_controls();
    tool_help(tool);

    while (display(img, 60)) {
        Position pos = get_mouse_pos();

        if (is_key_pressed('Q')) {
            close_display();
        }
        if (is_key_pressed('H')) {
            show_controls();
        }

        int k = 1;
        while (k <= 9) {
            if (is_key_pressed('0' + k)) {
                colour[0] = palette[k - 1][0];
                colour[1] = palette[k - 1][1];
                colour[2] = palette[k - 1][2];
                cout << "colour " << k << endl;
            }
            k++;
        }
        if (is_mouse_right_pressed() && pos.x >= 0 && pos.x < img.W && pos.y >= 0 && pos.y < img.H) {
            colour[0] = img.pic[pos.y][pos.x][0];
            colour[1] = img.pic[pos.y][pos.x][1];
            colour[2] = img.pic[pos.y][pos.x][2];
            cout << "picked colour " << colour[0] << " " << colour[1] << " " << colour[2] << endl;
        }
        if (is_key_pressed(key_up) && size < 50) {
            size++;
            cout << "brush size " << size << endl;
        }
        if (is_key_pressed(key_down) && size > 1) {
            size--;
            cout << "brush size " << size << endl;
        }

        int t = 0;
        while (keys[t] != '\0') {
            if (is_key_pressed(keys[t])) {
                tool = keys[t];
                clicks = 0;
                tool_help(tool);
            }
            t++;
        }
        if (is_key_pressed(key_esc)) {
            clicks = 0;
            cout << "cancelled" << endl;
        }

        if (is_key_pressed('U')) {
            copy_picture(backup, img);
            cout << "undo" << endl;
        }
        if (is_key_pressed('S')) {
            if (save_bmp(img, "output.bmp")) {
                cout << "saved output.bmp" << endl;
            }
            else {
                cout << "could not save output.bmp" << endl;
            }
        }

        if (is_key_pressed('G')) {
            copy_picture(img, backup);
            grey(img);
        }
        if (is_key_pressed('D')) {
            copy_picture(img, backup);
            red(img);
        }
        if (is_key_pressed('N')) {
            copy_picture(img, backup);
            tint(img, colour);
        }
        if (is_key_pressed('M')) {
            copy_picture(img, backup);
            mirror(img);
        }
        if (is_key_pressed('B')) {
            cout << "type the border size and press enter" << endl;
            int n = read_number(img);
            if (n > 0) {
                copy_picture(img, backup);
                border(img, n, colour);
            }
        }
        if (is_key_pressed('F')) {
            cout << "type the frame size and press enter" << endl;
            int n = read_number(img);
            if (n > 0) {
                copy_picture(img, backup);
                frame(img, n);
            }
        }
        if (is_key_pressed('Z')) {
            cout << "type the new size in percent (50 is half, 200 is double) and press enter" << endl;
            int n = read_number(img);
            if (n > 0) {
                copy_picture(img, backup);
                scale(img, n);
            }
        }
        if (is_key_pressed('X')) {
            cout << "type the new width and press enter" << endl;
            int w = read_number(img);
            cout << "type the new height and press enter" << endl;
            int h = read_number(img);
            if (w > 0 && h > 0) {
                copy_picture(img, backup);
                stretch(img, w, h);
            }
        }

        if ((tool == 'P' || tool == 'E') && is_mouse_left_pressed()) {
            copy_picture(img, backup);
            last_x = pos.x;
            last_y = pos.y;
        }
        if (tool == 'P' && is_mouse_left_down()) {
            line(img, last_x, last_y, pos.x, pos.y, size, colour);
            last_x = pos.x;
            last_y = pos.y;
        }
        if (tool == 'E' && is_mouse_left_down()) {
            line(img, last_x, last_y, pos.x, pos.y, size, white);
            last_x = pos.x;
            last_y = pos.y;
        }

        if (tool != 'P' && tool != 'E' && is_mouse_left_pressed()) {
            xs[clicks] = pos.x;
            ys[clicks] = pos.y;
            clicks++;
            int needed = 2;
            if (tool == 'T') {
                needed = 3;
            }
            if (tool == 'W') {
                needed = 1;
            }
            if (clicks < needed) {
                cout << "now click point " << clicks + 1 << endl;
            }
            else {
                clicks = 0;
                copy_picture(img, backup);
                if (tool == 'C') {
                    crop(img, xs[0], ys[0], xs[1], ys[1]);
                }
                else if (tool == 'W') {
                    cout << "type your text and press enter" << endl;
                    read_text(img, words);
                    text(img, words, xs[0], ys[0], size, colour);
                }
                else {
                    shape(img, tool, xs, ys, size, colour);
                }
            }
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp picture.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp picture.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp picture.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/

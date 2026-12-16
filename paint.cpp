// Roll number: BSCS26094

#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

const int key_down = 264;
const int key_up = 265;

void show_controls() {
    cout << endl;
    cout << "hold the left mouse button and move to draw" << endl;
    cout << endl;
    cout << "1 to 9 pick a colour" << endl;
    cout << "up and down arrows change the brush size" << endl;
    cout << "H help   Q quit" << endl;
    cout << endl;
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

    int palette[9][3] = { {0, 0, 0}, {255, 255, 255}, {255, 0, 0}, {0, 180, 0}, {0, 0, 255},
                          {255, 220, 0}, {255, 130, 0}, {150, 0, 200}, {120, 70, 20} };
    int colour[3] = {0, 0, 0};
    int size = 4;
    int last_x = 0;
    int last_y = 0;

    show_controls();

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
        if (is_key_pressed(key_up) && size < 50) {
            size++;
            cout << "brush size " << size << endl;
        }
        if (is_key_pressed(key_down) && size > 1) {
            size--;
            cout << "brush size " << size << endl;
        }

        if (is_mouse_left_pressed()) {
            last_x = pos.x;
            last_y = pos.y;
        }
        if (is_mouse_left_down()) {
            line(img, last_x, last_y, pos.x, pos.y, size, colour);
            last_x = pos.x;
            last_y = pos.y;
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

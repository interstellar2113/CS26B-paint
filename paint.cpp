// Roll number: BSCS26094

#include "picture.h"
#include "helper.h"
#include <iostream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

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
    cout << "press Q to quit" << endl;

    while (display(img, 60)) {
        if (is_key_pressed('Q')) {
            close_display();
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

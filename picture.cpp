// Roll number: BSCS26094

#include <iostream>
#include <fstream>
#include "picture.h"
#include "helper.h"
using namespace std;

Picture temp;

const int key_esc = 256;
const int key_enter = 257;
const int key_backspace = 259;

const char font[36][7][6] = {
    {".###.", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"},
    {"####.", "#...#", "#...#", "####.", "#...#", "#...#", "####."},
    {".###.", "#...#", "#....", "#....", "#....", "#...#", ".###."},
    {"####.", "#...#", "#...#", "#...#", "#...#", "#...#", "####."},
    {"#####", "#....", "#....", "####.", "#....", "#....", "#####"},
    {"#####", "#....", "#....", "####.", "#....", "#....", "#...."},
    {".###.", "#...#", "#....", "#.###", "#...#", "#...#", ".####"},
    {"#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"},
    {".###.", "..#..", "..#..", "..#..", "..#..", "..#..", ".###."},
    {"..###", "...#.", "...#.", "...#.", "...#.", "#..#.", ".##.."},
    {"#...#", "#..#.", "#.#..", "##...", "#.#..", "#..#.", "#...#"},
    {"#....", "#....", "#....", "#....", "#....", "#....", "#####"},
    {"#...#", "##.##", "#.#.#", "#.#.#", "#...#", "#...#", "#...#"},
    {"#...#", "#...#", "##..#", "#.#.#", "#..##", "#...#", "#...#"},
    {".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."},
    {"####.", "#...#", "#...#", "####.", "#....", "#....", "#...."},
    {".###.", "#...#", "#...#", "#...#", "#.#.#", "#..#.", ".##.#"},
    {"####.", "#...#", "#...#", "####.", "#.#..", "#..#.", "#...#"},
    {".####", "#....", "#....", ".###.", "....#", "....#", "####."},
    {"#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."},
    {"#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."},
    {"#...#", "#...#", "#...#", "#...#", "#...#", ".#.#.", "..#.."},
    {"#...#", "#...#", "#...#", "#.#.#", "#.#.#", "#.#.#", ".#.#."},
    {"#...#", "#...#", ".#.#.", "..#..", ".#.#.", "#...#", "#...#"},
    {"#...#", "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#.."},
    {"#####", "....#", "...#.", "..#..", ".#...", "#....", "#####"},
    {".###.", "#...#", "#..##", "#.#.#", "##..#", "#...#", ".###."},
    {"..#..", ".##..", "..#..", "..#..", "..#..", "..#..", ".###."},
    {".###.", "#...#", "....#", "...#.", "..#..", ".#...", "#####"},
    {"#####", "...#.", "..#..", "...#.", "....#", "#...#", ".###."},
    {"...#.", "..##.", ".#.#.", "#..#.", "#####", "...#.", "...#."},
    {"#####", "#....", "####.", "....#", "....#", "#...#", ".###."},
    {"..##.", ".#...", "#....", "####.", "#...#", "#...#", ".###."},
    {"#####", "....#", "...#.", "..#..", ".#...", ".#...", ".#..."},
    {".###.", "#...#", "#...#", ".###.", "#...#", "#...#", ".###."},
    {".###.", "#...#", "#...#", ".####", "....#", "...#.", ".##.."}
};

bool load_bmp(Picture& img, const char filename[]) {
    ifstream file(filename, ios::in | ios::binary);
    if (!file) {
        return false;
    }
    char header[54];
    file.read(header, 54);
    if (!file || header[0] != 'B' || header[1] != 'M') {
        return false;
    }
    int offset = *((int*)&header[10]);
    int width = *((int*)&header[18]);
    int height = *((int*)&header[22]);
    if (header[28] != 24 || offset < 54 || width < 1 || width > 1000 || height < 1 || height > 1000) {
        return false;
    }
    file.ignore(offset - 54);
    int padding = (4 - (width * 3) % 4) % 4;
    unsigned char row[3000];
    img.W = width;
    img.H = height;
    int i = 0;
    while (i < height) {
        file.read((char*)row, width * 3);
        file.ignore(padding);
        int y = height - 1 - i;
        int x = 0;
        while (x < width) {
            img.pic[y][x][0] = row[x * 3 + 2];
            img.pic[y][x][1] = row[x * 3 + 1];
            img.pic[y][x][2] = row[x * 3];
            x++;
        }
        i++;
    }
    if (!file) {
        return false;
    }
    return true;
}

void blank(Picture& img, int w, int h) {
    img.W = w;
    img.H = h;
    int y = 0;
    while (y < h) {
        int x = 0;
        while (x < w) {
            img.pic[y][x][0] = 255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 255;
            x++;
        }
        y++;
    }
}

void set_pixel(Picture& img, int x, int y, int colour[]) {
    if (x >= 0 && x < img.W && y >= 0 && y < img.H) {
        img.pic[y][x][0] = colour[0];
        img.pic[y][x][1] = colour[1];
        img.pic[y][x][2] = colour[2];
    }
}

void square(Picture& img, int left, int top, int size, int colour[]) {
    int y = top;
    while (y < top + size) {
        int x = left;
        while (x < left + size) {
            set_pixel(img, x, y, colour);
            x++;
        }
        y++;
    }
}

void line(Picture& img, int x1, int y1, int x2, int y2, int size, int colour[]) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps = dx;
    if (steps < 0) {
        steps = -steps;
    }
    if (dy > steps) {
        steps = dy;
    }
    if (-dy > steps) {
        steps = -dy;
    }
    if (steps == 0) {
        steps = 1;
    }
    int i = 0;
    while (i <= steps) {
        int x = x1 + dx * i / steps;
        int y = y1 + dy * i / steps;
        square(img, x - size / 2, y - size / 2, size, colour);
        i++;
    }
}

void copy_picture(Picture& from, Picture& to) {
    to.W = from.W;
    to.H = from.H;
    int y = 0;
    while (y < from.H) {
        int x = 0;
        while (x < from.W) {
            to.pic[y][x][0] = from.pic[y][x][0];
            to.pic[y][x][1] = from.pic[y][x][1];
            to.pic[y][x][2] = from.pic[y][x][2];
            x++;
        }
        y++;
    }
}

bool save_bmp(Picture& img, const char filename[]) {
    ofstream file(filename, ios::out | ios::binary);
    if (!file) {
        return false;
    }
    int padding = (4 - (img.W * 3) % 4) % 4;
    int row_size = img.W * 3 + padding;
    char header[54];
    int i = 0;
    while (i < 54) {
        header[i] = 0;
        i++;
    }
    header[0] = 'B';
    header[1] = 'M';
    *((int*)&header[2]) = 54 + row_size * img.H;
    *((int*)&header[10]) = 54;
    *((int*)&header[14]) = 40;
    *((int*)&header[18]) = img.W;
    *((int*)&header[22]) = img.H;
    header[26] = 1;
    header[28] = 24;
    *((int*)&header[34]) = row_size * img.H;
    file.write(header, 54);
    unsigned char row[3004];
    i = 0;
    while (i < img.H) {
        int y = img.H - 1 - i;
        int x = 0;
        while (x < img.W) {
            row[x * 3] = img.pic[y][x][2];
            row[x * 3 + 1] = img.pic[y][x][1];
            row[x * 3 + 2] = img.pic[y][x][0];
            x++;
        }
        int p = 0;
        while (p < padding) {
            row[img.W * 3 + p] = 0;
            p++;
        }
        file.write((char*)row, row_size);
        i++;
    }
    file.close();
    return true;
}

int get_radius(int x1, int y1, int x2, int y2) {
    int d = (x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1);
    int r = 0;
    while ((r + 1) * (r + 1) <= d) {
        r++;
    }
    return r;
}

void rectangle(Picture& img, int x1, int y1, int x2, int y2, int size, int colour[]) {
    line(img, x1, y1, x2, y1, size, colour);
    line(img, x2, y1, x2, y2, size, colour);
    line(img, x2, y2, x1, y2, size, colour);
    line(img, x1, y2, x1, y1, size, colour);
}

void circle(Picture& img, int cx, int cy, int r, int size, int colour[]) {
    int inner = r - size;
    if (inner < 0) {
        inner = 0;
    }
    int y = cy - r;
    while (y <= cy + r) {
        int x = cx - r;
        while (x <= cx + r) {
            int d = (x - cx) * (x - cx) + (y - cy) * (y - cy);
            if (d <= r * r && d >= inner * inner) {
                set_pixel(img, x, y, colour);
            }
            x++;
        }
        y++;
    }
}

void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, int size, int colour[]) {
    line(img, x1, y1, x2, y2, size, colour);
    line(img, x2, y2, x3, y3, size, colour);
    line(img, x3, y3, x1, y1, size, colour);
}

void arc(Picture& img, int cx, int cy, int r, int size, int colour[]) {
    int inner = r - size;
    if (inner < 0) {
        inner = 0;
    }
    int y = cy - r;
    while (y <= cy) {
        int x = cx - r;
        while (x <= cx + r) {
            int d = (x - cx) * (x - cx) + (y - cy) * (y - cy);
            if (d <= r * r && d >= inner * inner) {
                set_pixel(img, x, y, colour);
            }
            x++;
        }
        y++;
    }
}

void shape(Picture& img, char tool, int xs[], int ys[], int size, int colour[]) {
    if (tool == 'L') {
        line(img, xs[0], ys[0], xs[1], ys[1], size, colour);
    }
    else if (tool == 'R') {
        rectangle(img, xs[0], ys[0], xs[1], ys[1], size, colour);
    }
    else if (tool == 'O') {
        circle(img, xs[0], ys[0], get_radius(xs[0], ys[0], xs[1], ys[1]), size, colour);
    }
    else if (tool == 'T') {
        triangle(img, xs[0], ys[0], xs[1], ys[1], xs[2], ys[2], size, colour);
    }
    else if (tool == 'A') {
        arc(img, xs[0], ys[0], get_radius(xs[0], ys[0], xs[1], ys[1]), size, colour);
    }
}

void grey(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int average = (img.pic[y][x][0] + img.pic[y][x][1] + img.pic[y][x][2]) / 3;
            img.pic[y][x][0] = average;
            img.pic[y][x][1] = average;
            img.pic[y][x][2] = average;
            x++;
        }
        y++;
    }
}

void red(Picture& img) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][1] = 0;
            img.pic[y][x][2] = 0;
            x++;
        }
        y++;
    }
}

void tint(Picture& img, int colour[]) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = (img.pic[y][x][0] + colour[0]) / 2;
            img.pic[y][x][1] = (img.pic[y][x][1] + colour[1]) / 2;
            img.pic[y][x][2] = (img.pic[y][x][2] + colour[2]) / 2;
            x++;
        }
        y++;
    }
}

void mirror(Picture& img) {
    copy_picture(img, temp);
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = temp.pic[y][img.W - 1 - x][0];
            img.pic[y][x][1] = temp.pic[y][img.W - 1 - x][1];
            img.pic[y][x][2] = temp.pic[y][img.W - 1 - x][2];
            x++;
        }
        y++;
    }
}

int read_number(Picture& img) {
    int number = 0;
    int digits = 0;
    while (display(img, 60)) {
        int d = 0;
        while (d <= 9) {
            if (is_key_pressed('0' + d) && digits < 4) {
                number = number * 10 + d;
                digits++;
                cout << "number: " << number << endl;
            }
            d++;
        }
        if (is_key_pressed(key_backspace) && digits > 0) {
            number = number / 10;
            digits--;
            cout << "number: " << number << endl;
        }
        if (is_key_pressed(key_esc)) {
            cout << "cancelled" << endl;
            return 0;
        }
        if (is_key_pressed(key_enter)) {
            return number;
        }
    }
    return 0;
}

void border(Picture& img, int size, int colour[]) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            if (x < size || y < size || x >= img.W - size || y >= img.H - size) {
                set_pixel(img, x, y, colour);
            }
            x++;
        }
        y++;
    }
}

void frame(Picture& img, int size) {
    if (img.W + 2 * size > 1000) {
        size = (1000 - img.W) / 2;
    }
    if (img.H + 2 * size > 1000) {
        size = (1000 - img.H) / 2;
    }
    if (size < 1) {
        return;
    }
    int brown[3] = {110, 60, 20};
    int gold[3] = {220, 170, 40};
    int gold_size = size / 4;
    if (gold_size < 1) {
        gold_size = 1;
    }
    copy_picture(img, temp);
    img.W = temp.W + 2 * size;
    img.H = temp.H + 2 * size;
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int old_x = x - size;
            int old_y = y - size;
            if (old_x >= 0 && old_x < temp.W && old_y >= 0 && old_y < temp.H) {
                img.pic[y][x][0] = temp.pic[old_y][old_x][0];
                img.pic[y][x][1] = temp.pic[old_y][old_x][1];
                img.pic[y][x][2] = temp.pic[old_y][old_x][2];
            }
            else if (old_x >= -gold_size && old_x < temp.W + gold_size && old_y >= -gold_size && old_y < temp.H + gold_size) {
                set_pixel(img, x, y, gold);
            }
            else {
                set_pixel(img, x, y, brown);
            }
            x++;
        }
        y++;
    }
}

void crop(Picture& img, int x1, int y1, int x2, int y2) {
    if (x1 > x2) {
        int t = x1;
        x1 = x2;
        x2 = t;
    }
    if (y1 > y2) {
        int t = y1;
        y1 = y2;
        y2 = t;
    }
    if (x1 < 0) {
        x1 = 0;
    }
    if (y1 < 0) {
        y1 = 0;
    }
    if (x2 > img.W - 1) {
        x2 = img.W - 1;
    }
    if (y2 > img.H - 1) {
        y2 = img.H - 1;
    }
    if (x1 > x2 || y1 > y2) {
        return;
    }
    copy_picture(img, temp);
    img.W = x2 - x1 + 1;
    img.H = y2 - y1 + 1;
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] = temp.pic[y + y1][x + x1][0];
            img.pic[y][x][1] = temp.pic[y + y1][x + x1][1];
            img.pic[y][x][2] = temp.pic[y + y1][x + x1][2];
            x++;
        }
        y++;
    }
}

void stretch(Picture& img, int new_w, int new_h) {
    if (new_w < 1) {
        new_w = 1;
    }
    if (new_w > 1000) {
        new_w = 1000;
    }
    if (new_h < 1) {
        new_h = 1;
    }
    if (new_h > 1000) {
        new_h = 1000;
    }
    copy_picture(img, temp);
    img.W = new_w;
    img.H = new_h;
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            int old_x = x * temp.W / new_w;
            int old_y = y * temp.H / new_h;
            img.pic[y][x][0] = temp.pic[old_y][old_x][0];
            img.pic[y][x][1] = temp.pic[old_y][old_x][1];
            img.pic[y][x][2] = temp.pic[old_y][old_x][2];
            x++;
        }
        y++;
    }
}

void scale(Picture& img, int percent) {
    if (img.W * percent / 100 > 1000) {
        percent = 1000 * 100 / img.W;
    }
    if (img.H * percent / 100 > 1000) {
        percent = 1000 * 100 / img.H;
    }
    stretch(img, img.W * percent / 100, img.H * percent / 100);
}

void read_text(Picture& img, char words[]) {
    int length = 0;
    words[0] = '\0';
    while (display(img, 60)) {
        char c = 'A';
        while (c <= 'Z') {
            if (is_key_pressed(c) && length < 30) {
                words[length] = c;
                length++;
                words[length] = '\0';
                cout << "text: " << words << endl;
            }
            c++;
        }
        c = '0';
        while (c <= '9') {
            if (is_key_pressed(c) && length < 30) {
                words[length] = c;
                length++;
                words[length] = '\0';
                cout << "text: " << words << endl;
            }
            c++;
        }
        if (is_key_pressed(' ') && length < 30) {
            words[length] = ' ';
            length++;
            words[length] = '\0';
            cout << "text: " << words << endl;
        }
        if (is_key_pressed(key_backspace) && length > 0) {
            length--;
            words[length] = '\0';
            cout << "text: " << words << endl;
        }
        if (is_key_pressed(key_esc)) {
            words[0] = '\0';
            cout << "cancelled" << endl;
            return;
        }
        if (is_key_pressed(key_enter)) {
            return;
        }
    }
}

void text(Picture& img, const char words[], int x, int y, int size, int colour[]) {
    int i = 0;
    while (words[i] != '\0') {
        int index = -1;
        if (words[i] >= 'A' && words[i] <= 'Z') {
            index = words[i] - 'A';
        }
        else if (words[i] >= 'a' && words[i] <= 'z') {
            index = words[i] - 'a';
        }
        else if (words[i] >= '0' && words[i] <= '9') {
            index = 26 + words[i] - '0';
        }
        if (index != -1) {
            int row = 0;
            while (row < 7) {
                int col = 0;
                while (col < 5) {
                    if (font[index][row][col] == '#') {
                        square(img, x + col * size, y + row * size, size, colour);
                    }
                    col++;
                }
                row++;
            }
        }
        x = x + 6 * size;
        i++;
    }
}

// Roll number: BSCS26094

#include <fstream>
#include "picture.h"
using namespace std;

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

// Roll number: BSCS26094

#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

// Required function names (students choose parameters)
/*

Must implement the following functions. Use your own judgement for deciding arguments and or return type

stretch
scale
crop
border
frame
mirror
text
shape
rectangle
circle
triangle
arc
line
read_number
tint
grey
red

*/

bool load_bmp(Picture& img, const char filename[]);
void blank(Picture& img, int w, int h);
void set_pixel(Picture& img, int x, int y, int colour[]);
void square(Picture& img, int left, int top, int size, int colour[]);
void line(Picture& img, int x1, int y1, int x2, int y2, int size, int colour[]);

#endif // PICTURE_H

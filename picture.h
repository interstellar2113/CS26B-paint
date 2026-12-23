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
void copy_picture(Picture& from, Picture& to);
bool save_bmp(Picture& img, const char filename[]);
int get_radius(int x1, int y1, int x2, int y2);
void rectangle(Picture& img, int x1, int y1, int x2, int y2, int size, int colour[]);
void circle(Picture& img, int cx, int cy, int r, int size, int colour[]);
void triangle(Picture& img, int x1, int y1, int x2, int y2, int x3, int y3, int size, int colour[]);
void arc(Picture& img, int cx, int cy, int r, int size, int colour[]);
void shape(Picture& img, char tool, int xs[], int ys[], int size, int colour[]);
void grey(Picture& img);
void red(Picture& img);
void tint(Picture& img, int colour[]);
void mirror(Picture& img);
int read_number(Picture& img);
void border(Picture& img, int size, int colour[]);
void frame(Picture& img, int size);
void crop(Picture& img, int x1, int y1, int x2, int y2);
void stretch(Picture& img, int new_w, int new_h);
void scale(Picture& img, int percent);
void read_text(Picture& img, char words[]);
void text(Picture& img, const char words[], int x, int y, int size, int colour[]);

#endif // PICTURE_H

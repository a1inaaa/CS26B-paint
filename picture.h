#ifndef PICTURE_H
#define PICTURE_H

struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

struct Colour {
    int currentColour[2];
    void grey()
    {
        currentColour[0] = 128;
        currentColour[1] = 128;
        currentColour[2] = 128;
    }
    void red()
    {
        currentColour[0] = 255;
        currentColour[1] = 0;
        currentColour[2] = 0;
    }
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
grey  DONE
red   DONE

*/
#endif // PICTURE_H
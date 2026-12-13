#ifndef PICTURE_H
#define PICTURE_H
#include <cstdlib>
struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
};

struct Colour {
    int currentColour[2];
    bool lineMode;
    int lineStartx;
    int lineStarty;
    int lineEndx;
    int lineEndy;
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

    // Using Bresenhams Line Algorithm to calculate how to draw the line
    void line(Picture& img, int startX, int startY, int endX, int endY, Colour col)
{
    int dx = abs(endX - startX);
    int dy = abs(endY - startY);

    int xDirection = (startX < endX) ? 1 : -1;
    int yDirection = (startY < endY) ? 1 : -1;

    int error = dx - dy;

    while (true)
    {
        if (startX >= 0 && startX < img.W &&
            startY >= 0 && startY < img.H)
        {
            img.pic[startY][startX][0] = col.currentColour[0];
            img.pic[startY][startX][1] = col.currentColour[1];
            img.pic[startY][startX][2] = col.currentColour[2];
        }

        if (startX == endX && startY == endY)
            break;

        int error2 = 2 * error;

        if (error2 > -dy)
        {
            error -= dy;
            startX += xDirection;
        }

        if (error2 < dx)
        {
            error += dx;
            startY += yDirection;
        }
    }
}
    void lineToggle()
    {
        if(lineMode == true){lineMode = false;}
        else if(lineMode == false){lineMode = true;}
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
line  DONE
read_number
tint
grey  DONE
red   DONE

*/
#endif // PICTURE_H
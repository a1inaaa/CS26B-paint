#ifndef PICTURE_H
#define PICTURE_H
#include <cstdlib>
struct Picture {
    unsigned char pic[1000][1000][3];
    int W;
    int H;
    void border()
    {
        W += 100;
        H += 100;
        if(W > 1000){W = 500; H = 300;}
    }
};

struct Colour {
    int currentColour[3];
    bool lineMode;
    int lineStartx;
    int lineStarty;
    int scalesize;
    bool shapeMode;
    int currentshape;
    int cropX;
    int cropY;
    int cropW;
    int cropH;
    bool cropping;
    bool cropped;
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
    void shape()
    {
        if(shapeMode == false){shapeMode = true;}
        else if(shapeMode == true){shapeMode = false;}
    }
    void scale()
    {
        if(scalesize < 50){scalesize += 10;}
        else{scalesize = 10;}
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
//draw rectangle
void rectangle(Picture& img, int centerX, int centerY, int disy, Colour col){
    int y = centerY - disy / 2;

    while (y < centerY + disy / 2)
    {
        int x = centerX - disy;

        while (x < centerX + disy)
        {
            if (x >= 0 && x < img.W && y >= 0 && y < img.H)
            {
                if(y == centerY - disy / 2 || y == centerY + disy / 2 - 1 || x == centerX - disy || x == centerX + disy - 1)
                {
                    img.pic[y][x][0] = col.currentColour[0];
                    img.pic[y][x][1] = col.currentColour[1];
                    img.pic[y][x][2] = col.currentColour[2];
                }
            }

            x++;
        }

        y++;
    }
}
//bresenhams circle algorithm
void circle(Picture& img, int centerX, int centerY, int disy, Colour col)
{
    int x = disy;
    int y = 0;
    int error = 3 - 2 * disy;

    while (x >= y)
    {
        int px[8] = {centerX+x,centerX-x,centerX+x,centerX-x,centerX+y,centerX-y,centerX+y,centerX-y};
        int py[8] = {centerY+y,centerY+y,centerY-y,centerY-y,centerY+x,centerY+x,centerY-x,centerY-x};

        int i = 0;
        while(i < 8)
        {
            if(px[i] >= 0 && px[i] < img.W && py[i] >= 0 && py[i] < img.H)
            {
                img.pic[py[i]][px[i]][0] = col.currentColour[0];
                img.pic[py[i]][px[i]][1] = col.currentColour[1];
                img.pic[py[i]][px[i]][2] = col.currentColour[2];
            }
            i++;
        }

        y++;

        if(error > 0)
        {
            x--;
            error = error + 4 * (y - x) + 10;
        }
        else
        {
            error = error + 4 * y + 6;
        }
    }
}
//bresenhams triangle algorithm
void triangle(Picture& img, int centerX, int centerY, int disy, Colour col)
{
    int topX = centerX;
    int topY = centerY - disy / 2;

    int leftX = centerX - disy;
    int leftY = centerY + disy / 2;

    int rightX = centerX + disy;
    int rightY = centerY + disy / 2;

    line(img, topX, topY, leftX, leftY, col);
    line(img, leftX, leftY, rightX, rightY, col);
    line(img, rightX, rightY, topX, topY, col);
}
//arc using bresenhams algorithm, just the half of the circle
void arc(Picture& img, int centerX, int centerY, int disy, Colour col)
{
    int x = disy;
    int y = 0;
    int error = 3 - 2 * disy;

    while (x >= y)
    {
        int px[4] = {centerX+x, centerX-x, centerX+y, centerX-y};
        int py[4] = {centerY-y, centerY-y, centerY-x, centerY-x};

        int i = 0;
        while(i < 4)
        {
            if(px[i] >= 0 && px[i] < img.W && py[i] >= 0 && py[i] < img.H)
            {
                img.pic[py[i]][px[i]][0] = col.currentColour[0];
                img.pic[py[i]][px[i]][1] = col.currentColour[1];
                img.pic[py[i]][px[i]][2] = col.currentColour[2];
            }
            i++;
        }

        y++;

        if(error > 0)
        {
            x--;
            error = error + 4 * (y - x) + 10;
        }
        else
        {
            error = error + 4 * y + 6;
        }
    }
}
// math was just called mirroring image
void mirror(Picture& img)
{
    int y = 0;

    while(y < img.H)
    {
        int x = 0;
        while(x < img.W / 2)
        {
            int oppositeX = img.W - 1 - x;

            int temp = img.pic[y][x][0];
            img.pic[y][x][0] = img.pic[y][oppositeX][0];
            img.pic[y][oppositeX][0] = temp;

            temp = img.pic[y][x][1];
            img.pic[y][x][1] = img.pic[y][oppositeX][1];
            img.pic[y][oppositeX][1] = temp;

            temp = img.pic[y][x][2];
            img.pic[y][x][2] = img.pic[y][oppositeX][2];
            img.pic[y][oppositeX][2] = temp;

            x++;
        }
        y++;
    }
}
void crop(Picture& img, int endX, int endY)
{
    if(lineStartx > endX)
    {
        int temp = lineStartx;
        lineStartx = endX;
        endX = temp;
    }

    if(lineStarty > endY)
    {
        int temp = lineStarty;
        lineStarty = endY;
        endY = temp;
    }

    if(lineStartx < 0) lineStartx = 0;
    if(lineStarty < 0) lineStarty = 0;
    if(endX >= img.W) endX = img.W - 1;
    if(endY >= img.H) endY = img.H - 1;

    cropX = lineStartx;
    cropY = lineStarty;
    cropW = endX - lineStartx + 1;
    cropH = endY - lineStarty + 1;
    cropping = false;
    cropped = true;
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
scale  DONE
crop  DONE
border  DONE
frame
mirror  DONE
text
shape  DONE (technically)
rectangle  DONE
circle  DONE
triangle  DONE
arc  DONE
line  DONE
read_number
tint
grey  DONE
red   DONE

*/
#endif // PICTURE_H
#ifndef PICTURE_H
#define PICTURE_H
#include <cstdlib>
#include <iostream>
using namespace std;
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
    void frame()
    {
    int oldW = W;
    int oldH = H;

    if (W + 100 <= 1000 && H + 100 <= 1000) {
        int y = oldH - 1;
        while (y >= 0) {
            int x = oldW - 1;
            while (x >= 0) {
                pic[y + 50][x + 50][0] = pic[y][x][0];
                pic[y + 50][x + 50][1] = pic[y][x][1];
                pic[y + 50][x + 50][2] = pic[y][x][2];
                x--;
            }
            y--;
        }

        W += 100;
        H += 100;

        y = 0;
        while (y < H) {
            int x = 0;
            while (x < W) {
                if (x < 50 || x >= W - 50 ||
                    y < 50 || y >= H - 50) {
                    pic[y][x][0] = 180;
                    pic[y][x][1] = 180;
                    pic[y][x][2] = 180;
                }
                x++;
            }
            y++;
        }
    }

    cout << "Width: " << W << " Height: " << H << "\n";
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
    bool cropToggle;
    int textSize = 2;
    int fps = 60;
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

// uses the variables in cropp to alter the shape selected
void stretch(Picture& img)
{
    int newW = cropW * scalesize / 10;
    int newH = cropH * scalesize / 20;

    if(newW <= 0 || newH <= 0) return;

    int newX = cropX - (newW - cropW) / 2;
    int newY = cropY - (newH - cropH) / 2;
    // was initially just a copy of the img var but memory issues started occurring
    unsigned char (*temp)[1000][3] = new unsigned char[1000][1000][3];

    int y = 0;
    while(y < newH)
    {
        int x = 0;
        while(x < newW)
        {
            int oldX = x * cropW / newW;
            int oldY = y * cropH / newH;

            temp[y][x][0] = img.pic[cropY + oldY][cropX + oldX][0];
            temp[y][x][1] = img.pic[cropY + oldY][cropX + oldX][1];
            temp[y][x][2] = img.pic[cropY + oldY][cropX + oldX][2];

            x++;
        }
        y++;
    }
    //clean up the old image
    y = 0;
    while(y < cropH)
    {
    int x = 0;
    while(x < cropW)
    {
        img.pic[cropY+y][cropX+x][0] = 255;
        img.pic[cropY+y][cropX+x][1] = 255;
        img.pic[cropY+y][cropX+x][2] = 255;
        x++;
    }
        y++;
    }
    y = 0;
        while(y < newH)
    {
    int x = 0;
    while(x < newW)
    {
        if(newY + y >= 0 && newY + y < img.H &&
           newX + x >= 0 && newX + x < img.W)
        {
            img.pic[newY + y][newX + x][0] = temp[y][x][0];
            img.pic[newY + y][newX + x][1] = temp[y][x][1];
            img.pic[newY + y][newX + x][2] = temp[y][x][2];
        }

            x++;
        }
        y++;
    }

    cropX = newX;
    cropY = newY;
    cropW = newW;
    cropH = newH;
    //memory issues were occuring so had to add this
    delete[] temp;
}
//neede to write characters individually, this was apparently the easiest way to get it done, has wrapping.
void text(Picture& img)
{
    char input[200];

    cout << "Enter text: ";
    cin >> ws;
    cin.getline(input, 200);

    int x = cropX;
    int y = cropY;

    int i = 0;
    while(input[i] != '\0')
    {
        char c = input[i];

        if(c >= 'a' && c <= 'z') c = c - 32;

        if(c == '\n')
        {
            x = cropX;
            y += 7;
            i++;
            continue;
        }

        if(x + 5 * textSize > cropX + cropW && x != cropX)
        {
            x = cropX;
            y += 6 * textSize;
        }

        const char* font[5] = {
            "00000","00000","00000","00000","00000"
        };

        int index = -1;

        if(c >= 'A' && c <= 'Z') index = c - 'A';
        else if(c >= '0' && c <= '9') index = c - '0' + 26;
//random font lookup i found
        const char* glyphs[36][5] = {
            {"01110","10001","10001","11111","10001"}, // A
            {"11110","10001","11110","10001","11110"}, // B
            {"01111","10000","10000","10000","01111"}, // C
            {"11110","10001","10001","10001","11110"}, // D
            {"11111","10000","11110","10000","11111"}, // E
            {"11111","10000","11110","10000","10000"}, // F
            {"01111","10000","10111","10001","01111"}, // G
            {"10001","10001","11111","10001","10001"}, // H
            {"11111","00100","00100","00100","11111"}, // I
            {"00111","00010","00010","10010","01100"}, // J
            {"10001","10010","11100","10010","10001"}, // K
            {"10000","10000","10000","10000","11111"}, // L
            {"10001","11011","10101","10001","10001"}, // M
            {"10001","11001","10101","10011","10001"}, // N
            {"01110","10001","10001","10001","01110"}, // O
            {"11110","10001","11110","10000","10000"}, // P
            {"01110","10001","10101","10010","01101"}, // Q
            {"11110","10001","11110","10010","10001"}, // R
            {"01111","10000","01110","00001","11110"}, // S
            {"11111","00100","00100","00100","00100"}, // T
            {"10001","10001","10001","10001","01110"}, // U
            {"10001","10001","10001","01010","00100"}, // V
            {"10001","10001","10101","11011","10001"}, // W
            {"10001","01010","00100","01010","10001"}, // X
            {"10001","01010","00100","00100","00100"}, // Y
            {"11111","00010","00100","01000","11111"}, // Z

            {"01110","10001","10011","10101","01110"}, // 0
            {"00100","01100","00100","00100","01110"}, // 1
            {"01110","10001","00010","00100","11111"}, // 2
            {"11110","00001","00110","00001","11110"}, // 3
            {"10010","10010","11111","00010","00010"}, // 4
            {"11111","10000","11110","00001","11110"}, // 5
            {"01110","10000","11110","10001","01110"}, // 6
            {"11111","00001","00010","00100","00100"}, // 7
            {"01110","10001","01110","10001","01110"}, // 8
            {"01110","10001","01111","00001","01110"}  // 9
        };

        if(index >= 0)
        {
            int row = 0;
            while(row < 5)
            {
                font[row] = glyphs[index][row];
                row++;
            }
        }
        else
        {
            switch(c)
            {
                case '.':
                    font[4] = "00100";
                    break;
                case ',':
                    font[3] = "00100";
                    font[4] = "01000";
                    break;
                case '!':
                    font[0] = "00100";
                    font[1] = "00100";
                    font[2] = "00100";
                    font[4] = "00100";
                    break;
                case '?':
                    font[0] = "01110";
                    font[1] = "10001";
                    font[2] = "00010";
                    font[3] = "00100";
                    font[4] = "00100";
                    break;
                case '-':
                    font[2] = "11111";
                    break;
                case ':':
                    font[1] = "00100";
                    font[3] = "00100";
                    break;
                case ' ':
                    break;
            }
        }

        int row = 0;
    while(row < 5)
    {
    int col = 0;
        while(col < 5)
        {
            if(font[row][col] == '1')
            {
            int py = 0;
                while(py < textSize)
                {
                int px = 0;
                while(px < textSize)
                {
                    int drawX = x + col * textSize + px;
                    int drawY = y + row * textSize + py;

                    if(drawX >= 0 && drawX < img.W &&
                       drawY >= 0 && drawY < img.H)
                    {
                        img.pic[drawY][drawX][0] = currentColour[0];
                        img.pic[drawY][drawX][1] = currentColour[1];
                        img.pic[drawY][drawX][2] = currentColour[2];
                    }
                    px++;
                }
                py++;
                }
            }
        col++;
        }
        row++;
    }

        x += 6 * textSize;
        i++;
    }
}
void read_number()
{
    bool isreading = true;
    string holder;
    
    while(isreading)
    {
        cout << "Enter New FPS \n";
        cin >> holder;
        if(atoi(holder.c_str()) > 0 && atoi(holder.c_str()) <= 120)
        {
            fps = atoi(holder.c_str());
            isreading = false;
        }
        else{
            cout << "Invalid, enter an integer that is between 0 - 120 \n";
        }
    }
}
void tint()
{
    if(currentColour[0] += -20 > 0)
    {
        currentColour[0] += -20;
    }
    if(currentColour[1] += -20 > 0)
    {
        currentColour[1] += -20;
    }
    if(currentColour[2] += -20 > 0)
    {
        currentColour[2] += -20;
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
stretch  DONE
scale  DONE
crop  DONE
border  DONE
frame   DONE
mirror  DONE
text  DONE
shape  DONE (technically)
rectangle  DONE
circle  DONE
triangle  DONE
arc  DONE
line  DONE
read_number DONE
tint
grey  DONE
red   DONE

*/
#endif // PICTURE_H
#include "tgaimage.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "line.h"

constexpr TGAColor white = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green = {0, 255, 0, 255};
constexpr TGAColor red = {0, 0, 255, 255};
constexpr TGAColor blue = {255, 128, 64, 255};
constexpr TGAColor yellow = {0, 200, 255, 255};

void triangle(int ax, int ay, int bx, int by, int cx, int cy, TGAImage &framebuffer, TGAColor color)
{

    line(ax, ay, bx, by, framebuffer, color);
    line(bx, by, cx, cy, framebuffer, color);
    line(cx, cy, ax, ay, framebuffer, color);
}

void rasterize(int ax, int ay, int bx, int by, int cx, int cy, TGAImage &framebuffer)
{
    //  Bubble sorting
    if (ay > by)
    {
        std::swap(ax, bx);
        std::swap(ay, by);
    }
    if (ay > cy)
    {
        std::swap(ax, cx);
        std::swap(ay, cy);
    }
    if (by > cy)
    {
        std::swap(bx, cx);
        std::swap(by, cy);
    }
    float m = (cy - ay) / static_cast<float>(cx - ax);

    float M = (cy - by) / static_cast<float>(cx - bx);
    std::cout << "m=" << m << "M=" << M << std::endl;
    float y = ay;
    float Y = by;
    int count = 0;
    for (int x = ax; x <= cx; x++)
    {
        y = y + m;

        for (int X = bx + count; X <= cx; X++)
        {
            Y = Y + M;
            if (count % 2 == 0){
                line(x, y, X, Y, framebuffer, green);
            }

            else{
                line(x, y, X, Y, framebuffer, red);
            }
        }
        count++;
        std::cout << "count=" << count << std::endl;
    }
    framebuffer.write_tga_file("framebuffer.tga");

}
int main() {
    TGAImage framebuffer(150, 150, TGAImage::RGB);
    int ax = 50, ay = 50;
    int bx = 80, by = 50;
    int cx = 65, cy = 80;

    triangle(ax, ay, bx, by, cx, cy, framebuffer, red);

    // draw your funky lines here (same code)
    float m = (cy - ay) / static_cast<float>(cx - ax);
    float M = (cy - by) / static_cast<float>(cx - bx);
    float y = ay, Y = by;
    int count = 0;

    for (int x = ax; x <= cx; x++) {
        y = y + m;
         float Y = by;  
        for (int X = bx + count; X <= cx; X++) {
            Y = Y + M;
            if (count % 2 == 0)
                line(x, y, X, Y, framebuffer, green);
            else
                line(x, y, X, Y, framebuffer, blue);
        }
        count++;
    }

    framebuffer.write_tga_file("patterned_triangle.tga");  // 
}
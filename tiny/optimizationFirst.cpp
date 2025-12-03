#include "tgaimage.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>

constexpr TGAColor white   = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green   = {  0, 255,   0, 255};
constexpr TGAColor red     = {  0,   0, 255, 255};
constexpr TGAColor blue    = {255, 128,  64, 255};
constexpr TGAColor yellow  = {  0, 200, 255, 255};


void betterline(int ax,int ay,int bx,int by,TGAImage &framebuffer, TGAColor color){

    bool steep=std::abs(ax-bx)<std::abs(ay-by);
    float increment=(by-ay)/static_cast<float>(bx-ax);

    if(steep){
        std::swap(ax,ay);
        std::swap(bx,by);
    }

    //Always draw from point further away from Y-axis
    if(ax>bx){
        std::swap(ax,bx);
        std::swap(ay,by);
    }


    for(int x=ax;x<=bx;x++){
       // float t=(x-ax)/static_cast<float>(bx-ax);

        float y=ay;

        if(steep){
        framebuffer.set(y,x,color);
        }

        else{
            framebuffer.set(x,y,color);
        }

        y=y+increment;

    }
}



int main(int argc, char** argv) {
    constexpr int width  = 64;
    constexpr int height = 64;
    TGAImage framebuffer(width, height, TGAImage::RGB);

    std::srand(std::time({}));
    for (int i=0; i<(1<<24); i++) {
        int ax = rand()%width, ay = rand()%height;
        int bx = rand()%width, by = rand()%height;
       // uint8_t no =rand()%255;
        //std::cout << no << std::endl;
       // TGAColor Col={no,no,no,255};


        TGAColor Col = { static_cast<uint8_t>(rand()%255),
                 static_cast<uint8_t>(rand()%255),
                 static_cast<uint8_t>(rand()%255),
                 static_cast<uint8_t>(rand()%255) };

       // std::cout <<Col[0]<<"," <<Col[1]<< std::endl;
        betterline(ax, ay, bx, by, framebuffer,Col);
    }

    framebuffer.write_tga_file("framebuffer.tga");
    return 0;
}
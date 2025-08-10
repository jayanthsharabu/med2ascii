#include "edge_detection.h"



const int sobel_x[3][3] = {
    {-1,0,1},
    {-2,0,2},
    {-1,0,1},
};

const int sobel_y[3][3] = {
    {-1,-2,-1},
    {0,0,0},
    {1,2,1},
};

std::vector<float> detectEdges(const Image &img){
    
    std::vector<uint8_t> gray = rgbtoGrayScale(img);
    std::vector<float> edge_magnitude(img.width * img.height, 0.0f);

    for (int y = 1; y < img.height-1; y++){
        for (int x = 1; x < img.width-1; x++){

            int gx = 0;
            int gy = 0;

            for (int ky = -1; ky <= 1; ky ++){
                for (int kx = -1; kx <= 1; kx++){

                    int pixel = gray[(y+ky)* img.width + (x + kx)];

                    gx += pixel * sobel_x[ky+1][kx+1];
                    gy += pixel * sobel_y[ky+1][kx+1];


                }
            }

            edge_magnitude[y*img.width + x] = std::sqrt(static_cast<float>(gx*gx + gy*gy));
        }
    }

    float max_mag = 0.0f;
    if(!edge_magnitude.empty()){
        max_mag = *std::max_element(edge_magnitude.begin(), edge_magnitude.end());
    }

    if (max_mag > 0){
        for (auto &mag : edge_magnitude){
            mag = mag / max_mag * 255.0f;
        }
    }

    return edge_magnitude;


}
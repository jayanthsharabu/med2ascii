#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_RESIZE2_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "stb_image.h"
#include "stb_image_resize2.h"
#include "stb_image_write.h"

#include "image.h"
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <cmath>
#include <stdexcept>

#ifdef WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

namespace constants {
    const float GRAYSCALE_FACTOR_R = 0.299F;
    const float GRAYSCALE_FACTOR_G = 0.587F;
    const float GRAYSCALE_FACTOR_B = 0.114F;
}

Image loadImage(const std::string& path) {
    Image img;
    int height, width, channels;
    uint8_t* data = stbi_load(path.c_str(), &width, &height, &channels, 0);

    if(!data){
        throw std::runtime_error("Failed to load image: " + path + " " + stbi_failure_reason());
    }

    img.width = width;
    img.height = height;
    img.channels = channels;

    img.data.assign(data, data + static_cast<size_t>(width) * static_cast<size_t>(height) * static_cast<size_t>(channels));

    stbi_image_free(data);

    return img;
}

Image resizeImage(const Image& img, float scale, float aspect_ratio) {
    Image resized;

    int new_width = static_cast<int>(static_cast<float>(img.width) / scale);
    int new_height = static_cast<int>(static_cast<float>(img.height) / scale / aspect_ratio);

    new_width = std::max(new_width, 1);
    new_height = std::max(new_height, 1);

    resized.width = new_width;
    resized.height = new_height;
    resized.channels = img.channels;

    resized.data.resize(static_cast<size_t>(new_width) * static_cast<size_t>(new_height) * static_cast<size_t>(img.channels));

    stbir_pixel_layout layout = static_cast<stbir_pixel_layout>(img.channels);

    unsigned char *result_ptr = stbir_resize_uint8_linear(
        img.data.data(),
        img.width,
        img.height,
        img.width * img.channels,
        resized.data.data(),
        new_width,
        new_height,
        new_width * img.channels,
        layout
    );

    if(result_ptr == NULL){
        throw std::runtime_error("Image resize failed");
    }

    return resized;
}

std::vector<uint8_t> rgbtoGrayScale(const Image& img){

    if (img.channels < 3){

        std::cerr << "image has less than 3 channels " << img.channels << "expected 3" << std::endl;

    }

    std::vector<uint8_t> grayscale(static_cast<size_t>(img.width) * static_cast<size_t>(img.height));

    for (int y = 0; y < img.height; y++){
        for (int x = 0; x < img.width; x++){

            size_t i = static_cast<size_t>((y * img.width + x) * img.channels);

            uint8_t r = img.data[i];
            uint8_t g = img.data[i + 1];
            uint8_t b = img.data[i + 2];

            uint8_t gray = static_cast<uint8_t>(constants::GRAYSCALE_FACTOR_R * r + constants::GRAYSCALE_FACTOR_G * g + constants::GRAYSCALE_FACTOR_B * b);

            grayscale[y * img.width + x] = gray;
        }
    }

    return grayscale;
};

TerminalSize getTerminalSize()
{
    TerminalSize size = {80, 24};
#ifdef _WIN32
CONSOLE_SCREEN_BUFFER_INFO csbi;
HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
if (hConsole != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hConsole, &csbi)){
    size.width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    size.height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}
#else 
struct winsize w;
if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) != -1){
    size.width = w.ws_col > 5 ? w.ws_col - 5 : w.ws_col;
    size.height = w.ws_row > 5 ? w.ws_row - 5 : w.ws_row;

    size.width = std::max(size.width, 1);
    size.height = std::max(size.height, 1);
}
#endif
return size;
}

Image resizeToTerminal(const Image& img, float aspect_ratio, bool auto_fit){

    if (!auto_fit){

        return img;
    }

    TerminalSize term = getTerminalSize();
    
    int terminal_height = term.height > 1 ? term.height = 1: 1;
    terminal_height = std::max(terminal_height, 1);

    int terminal_width = term.width > 1 ? term.width = 1: 1;
    terminal_width = std::max(terminal_width, 1);

    float scale_width = static_cast<float>(img.width) / term.width;
    float scale_height = static_cast<float>(img.height) / (static_cast<float>(term.height) * aspect_ratio);

    float scale = std::max(scale_width, scale_height);

    if (scale <= 0.0001f){
        scale = 0.0001f;
    }
    if (scale > 10000.0f){
        scale = 10000.0f;
    }
    return resizeImage(img, scale, aspect_ratio);
};
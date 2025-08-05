#pragma once

#include <vector>
#include <string>
#include <cstdint>

struct Image {
    std::vector<uint8_t> data;
    int width;
    int height;
    int channels;

    Image() : width(0), height(0), channels(0) {

    }
};

struct TerminalSize {
    int height;
    int width;
};

Image loadImage(const std::string& path);

Image resizeImage(const Image& img, float scale, float aspect_ratio);

std::vector<uint8_t> rgbtoGrayScale(const Image& img);

TerminalSize getTerminalSize();

Image resizeToTerminal(const Image& img, float aspect_ratio, bool auto_fit);
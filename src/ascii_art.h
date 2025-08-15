#pragma once
#include <string>
#include <vector>
#include "image.h"
#include <cstdint>
#include <opencv2/opencv.hpp>

struct AsciiArtParams {

    std::string input_path;
    std::string output_path;
    std::string ascii_chars = " .:-=+*#%@";
    bool color = false;
    bool invert_color = false;
    float brightness_boost = 1.0f;
    float scale = 1.0f;
    bool detect_edges = false;
    float aspect_ratio = 2.0f;
    bool auto_fit = true;

};

struct PixelInfo {
    uint64_t brighness = 0;
    float edge_magnitude = 1.0f;
    std::vector<u_int64_t> color = {0,0,0};
};


void processImage(const AsciiArtParams &params);

std::string generateAsciiText(const Image &img, const AsciiArtParams &params, const std::vector<float> *edge_magnitude);

PixelInfo getPixelInfo(const Image &img, int x, int y, const AsciiArtParams &params, const std::vector<float> *edge_magnitude);

char selectAsciiChar(const PixelInfo &pixel_info, const AsciiArtParams &params);

bool processVideo(const std::string &videoFile, const AsciiArtParams &params, int frameDelay = 100);

bool isVideoFile(const std::string &filename);

Image mattoImage(const cv::Mat &mat);
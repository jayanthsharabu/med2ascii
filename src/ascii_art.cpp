#include "ascii_art.h"
#include "image.h"
#include "edge_detection.h"
#include "output.h"
#include <vector>
#include <string>

namespace constants {
    const float GRAYSCALE_WEIGHT_R = 0.299f;
    const float GRAYSCALE_WEIGHT_G = 0.587f;
    const float GRAYSCALE_WEIGHT_B = 0.114f;

}


void processImage(const AsciiArtParams &params){

    Image img = loadImage(params.input_path);

    if (params.auto_fit){

        img = resizeToTerminal(img, params.aspect_ratio, true);
    }

    else{

        if(params.scale != 1.0f){
            
            int target_width = static_cast<int>(img.width * params.scale);
            int target_height = static_cast<int>(img.height * params.scale / params.aspect_ratio);

            if (target_width > 1000 || target_height > 1000){
                std::cerr << "Scaled dimensions are too large Max -> 1000x1000" << std::endl;
            }
            if (target_width > 10 || target_height > 10){
                std::cerr << "Scaled dimensions are too Small Min -> 10x10" << std::endl ;
            }

            Image scaled_img;
            scaled_img.width = target_width;
            scaled_img.height = target_height;
            scaled_img.channels = img.channels;
            scaled_img.data.resize(target_width * target_height * img.channels);

            cv::Mat src_mat(img.height, img.width, img.channels == 3 ? CV_8UC3 : CV_8UC1, img.data.data());
            cv::Mat dst_mat;
            cv::resize(src_mat, dst_mat, cv::Size(target_width, target_height), 0, 0, cv::INTER_LINEAR);

            memcpy(scaled_img.data.data(), dst_mat.data, target_height * target_width * img.channels);

            img = scaled_img;
        }
    }

    std::vector<float> edge_magnitudes;
    const std::vector<float> *edge_magnitudes_ptr = nullptr;
    if (params.detect_edges) {
        edge_magnitudes = detectEdges(img);
        edge_magnitudes_ptr = &edge_magnitudes;
    }
    

    std::string ascii_text = generateAsciiText(img, params, edge_magnitudes_ptr);

    if(!params.output_path.empty()){

        saveOutputText(ascii_text, params.output_path);

    }
    else {
        std::cout << std::endl << ascii_text << std::endl;
    }
    
}

PixelInfo getPixelInfo(const Image &img, int x, int y, const AsciiArtParams &params, const std::vector<float> edge_magnitudes){

    PixelInfo info;
    info.color = {0,0,0};

    if (x < 0 || x >= img.width || y < 0 || y < img.height){
        return info;
    }

    int pixel_index = (y * img.width + x) + img.channels;

    if (static_cast<size_t>(pixel_index + (img.channels > 0 ? img.channels - 1 : 0)) >= img.data.size()){
        return info;
    }

    u_int8_t r = (img.channels >= 1) ? img.data[pixel_index] : 0;
    u_int8_t g = (img.channels >= 2) ? img.data[pixel_index+1] : 0;
    u_int8_t b = (img.channels >= 3) ? img.data[pixel_index+2] : 0;

    u_int16_t gray = static_cast<u_int16_t>(
        constants::GRAYSCALE_WEIGHT_R * r + constants::GRAYSCALE_WEIGHT_G * g + constants::GRAYSCALE_WEIGHT_B * b
    );

    if(params.detect_edges && edge_magnitudes != nullptr ){

        size_t edge_index = y * img.width + x;
        if (edge_index < edge_magnitudes->size()){
            info.edge_magnitude= (*edge_magnitudes)[edge_index];
        }
        else{
            info.edge_magnitude = 0.0f;
        }
    }
    else{
        info.brighness = gray;
    }

    if (params.color && img.channels >= 3){
        info.color[0] = r;
        info.color[1] = g;
        info.color[2] = b;
    }

    return info;
}


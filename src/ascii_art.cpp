#include "ascii_art.h"
#include "image.h"
#include "edge_detection.h"
#include "output.h"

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
        
    }
    
}


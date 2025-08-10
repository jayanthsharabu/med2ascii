#include "output.h"
#include <string>
#include <fstream>
#include <stdexcept>


void saveOutputText(const std::string &ascii_text, const std::string &output_path){

    std::ofstream file(output_path);

    if(!file.is_open()){

        throw std::runtime_error("Failed to opne the file for writing" + output_path);
    }

    file << ascii_text;

    file.close();

}
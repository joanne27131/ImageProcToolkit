#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "ImageProcessor.hpp"
#include <omp.h>

// ImageProcessor::ImageProcessor(int w, int h, int c) : size_{w, h, c} {
//     // 分配記憶體：寬 * 高 * 通道數
//     data_ = std::make_unique<uint8_t[]>(w * h * c);
// }

bool ImageProcessor::loadFromFile(const std::string& path) {
    int w, h, ch;
    unsigned char* data = stbi_load(path.c_str(), &w, &h, &ch, 3); // 強制讀取為 RGB
    if (!data) return false;

    size_ = {w, h, 3};
    raw_data_.assign(data, data + (w * h * 3));
    stbi_image_free(data);
    return true;
}

bool ImageProcessor::saveToFile(const std::string& path, uint8_t* data, int channels) {
    return stbi_write_jpg(path.c_str(), size_.width, size_.height, channels, data, 90);
}

void ImageProcessor::loadDummyData() {
    // 填充簡單的漸層數據
    for (int i = 0; i < size_.width * size_.height * size_.channels; ++i) {
        data_[i] = static_cast<uint8_t>(i % 256);
    }
}

void ImageProcessor::convertToGrayscale(uint8_t* outputData) {
    if (raw_data_.empty()) return;

    for (int i = 0; i < size_.width * size_.height; ++i) {
        int baseIdx = i * size_.channels;
        // 簡單平均值 (R+G+B)/3
        uint8_t r = raw_data_[baseIdx];
        uint8_t g = raw_data_[baseIdx + 1];
        uint8_t b = raw_data_[baseIdx + 2];
        outputData[i] = static_cast<uint8_t>((r + g + b) / 3);
    }
}

void ImageProcessor::SobelOperator(uint8_t* grayinput, uint8_t* edgeoutput, int thr){
    if (!edgeoutput) return;
    int w = size_.width;
    int h = size_.height;

    // 只在第一行印一次，確認有多少個執行緒在跑
    #if 0
    #pragma omp parallel
    {
        #pragma omp master
        {
            std::cout << "系統正在使用 " << omp_get_num_threads() << " 個執行緒進行計算" << std::endl;
        }
    }
    #endif
    
    #pragma omp parallel for schedule(dynamic)
    for(int y=1; y<h-1; y++){
        int y1 = (y-1)*w;
        int y2 = y*w;
        int y3 = (y+1)*w;
            for(int x=1; x<w-1; x++){
            int gx = (grayinput[y1 + (x+1)] + 2*grayinput[y2 + (x+1)] + grayinput[y3 + (x+1)]) -
                     (grayinput[y1 + (x-1)] + 2*grayinput[y2 + (x-1)] + grayinput[y3 + (x-1)]);
            
            int gy = (grayinput[y3 + (x-1)] + 2*grayinput[y3 + x] + grayinput[y3 + (x+1)]) -
                     (grayinput[y1 + (x-1)] + 2*grayinput[y1 + x] + grayinput[y1 + (x+1)]);

            int g = std::abs(gx)+std::abs(gy);
            // edgeoutput[y2+x] = (g>thr) ? 255 : 0;
            edgeoutput[y2+x] = uint8_t(g>thr)*255; // faster
        }
    }
}

void ImageProcessor::GaussianBlur(uint8_t* input, uint8_t* output){
    //         1 2 1 
    // Kernel= 2 4 2 /16
    //         1 2 1
    int w = size_.width;
    int h = size_.height;

    #pragma omp parallel for schedule(dynamic)
    for (int y=1; y<h-1; y++){
        int y1 = (y-1)*w;
        int y2 = y*w;
        int y3 = (y+1)*w;
        for(int x=1; x<w-1; x++){
            int sum = 1*input[y1 + x-1] + 2*input[y1+x] + 1*input[y1+x+1]
            + 2*input[y2+x-1] + 4*input[y2+x] + 2*input[y2+x+1]
            + 1*input[y3 + x-1] + 2*input[y3+x] + 1*input[y3+x+1];
            output[y2+x] = (uint8_t)(sum/16);
        }
    }    
}
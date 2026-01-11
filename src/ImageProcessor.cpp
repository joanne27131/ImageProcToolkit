#include "ImageProcessor.hpp"

ImageProcessor::ImageProcessor(int w, int h, int c) : size_{w, h, c} {
    // 分配記憶體：寬 * 高 * 通道數
    data_ = std::make_unique<uint8_t[]>(w * h * c);
}

void ImageProcessor::loadDummyData() {
    // 填充簡單的漸層數據
    for (int i = 0; i < size_.width * size_.height * size_.channels; ++i) {
        data_[i] = static_cast<uint8_t>(i % 256);
    }
}

void ImageProcessor::convertToGrayscale(uint8_t* outputData) {
    if (!outputData) return;

    for (int i = 0; i < size_.width * size_.height; ++i) {
        int baseIdx = i * size_.channels;
        // 簡單平均值 (R+G+B)/3
        uint8_t r = data_[baseIdx];
        uint8_t g = data_[baseIdx + 1];
        uint8_t b = data_[baseIdx + 2];
        outputData[i] = static_cast<uint8_t>((r + g + b) / 3);
    }
}

void ImageProcessor::SobelOperator(uint8_t* grayinput, uint8_t* edgeoutput){
    if (!edgeoutput) return;
    int w = size_.width;
    int h = size_.height;
    
    for(int y=1; y<h-1; y++){
            for(int x=1; x<w-1; x++){
            int gx = (grayinput[(y-1)*w + (x+1)] + 2*grayinput[y*w + (x+1)] + grayinput[(y+1)*w + (x+1)]) -
                     (grayinput[(y-1)*w + (x-1)] + 2*grayinput[y*w + (x-1)] + grayinput[(y+1)*w + (x-1)]);
            
            int gy = (grayinput[(y+1)*w + (x-1)] + 2*grayinput[(y+1)*w + x] + grayinput[(y+1)*w + (x+1)]) -
                     (grayinput[(y-1)*w + (x-1)] + 2*grayinput[(y-1)*w + x] + grayinput[(y-1)*w + (x+1)]);

            int g = std::abs(gx)+std::abs(gy);
            edgeoutput[y*w+x] = (g>255) ? 255 : (uint8_t)g;
        }
    }
}
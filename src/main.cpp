#include <iostream>
#include <vector>
#include "ImageProcessor.hpp"

int main() {
    // 1. 初始化一個 640x480 的 RGB 影像 (3 通道)
    int width = 640;
    int height = 480;
    int channels = 3;
    
    ImageProcessor processor(width, height, channels);
    
    // 2. 載入模擬數據
    std::cout << "Loading dummy image data..." << std::endl;
    processor.loadDummyData();
    
    // 3. 準備輸出的灰階 Buffer (1 通道)
    std::vector<uint8_t> grayOutput(width * height);
    
    // 4. 執行灰階轉換
    std::cout << "Converting to grayscale..." << std::endl;
    processor.convertToGrayscale(grayOutput.data());
    
    // 5. 驗證結果 (印出前 5 個像素點)
    std::cout << "\nResults (First 5 pixels):" << std::endl;
    const uint8_t* raw = processor.getRawData();
    
    for (int i = 0; i < 10; ++i) {
        int r = raw[i * 3];
        int g = raw[i * 3 + 1];
        int b = raw[i * 3 + 2];
        std::cout << "Pixel [" << i << "]: RGB(" << r << "," << g << "," << b 
                  << ") -> Gray(" << (int)grayOutput[i] << ")" << std::endl;
    }

    std::cout << "\nProcessing Complete!" << std::endl;
    return 0;
}

#include <iostream>
#include <vector>
#include <chrono>
#include "ImageProcessor.hpp"

int main() {
    using Clock = std::chrono::steady_clock;
    auto t0 = Clock::now();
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
    
    // 5. Sobel operate
    std::cout << "Sobel operating..." << std::endl;
    std::vector<uint8_t> edgeOutput(width * height);
    processor.SobelOperator(grayOutput.data(), edgeOutput.data());
    auto t1 = Clock::now();
    double process_t = std::chrono::duration<double, std::milli>(t1 - t0).count();
    std::cout << "Process time: " << process_t << " ms" << std::endl;

    // 6. 驗證結果
    std::cout << "\nResults:" << std::endl;
    const uint8_t* raw = processor.getRawData();
    
    for (int i = 0; i < 5; ++i) {
        int r = raw[i * 3];
        int g = raw[i * 3 + 1];
        int b = raw[i * 3 + 2];
        std::cout << "Pixel [" << i << "]: RGB(" << r << "," << g << "," << b 
                  << ") -> Gray(" << (int)grayOutput[i] << ") -> Edge(" << (int)edgeOutput[i] << ")" << std::endl;
    }

    std::cout << "\nProcessing Complete!" << std::endl;
    return 0;
}

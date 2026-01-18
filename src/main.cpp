#include <iostream>
#include <vector>
#include <chrono>
#include "ImageProcessor.hpp"

int main() {
    using Clock = std::chrono::steady_clock;
    auto t0 = Clock::now();

    ImageProcessor processor;
    
    // 1. Load file
    if(!processor.loadFromFile("res/test_1.jpg")){
        std::cout << "Load file fail !" << std::endl;
        return -1;
    }

    int w = processor.getWidth();
    int h = processor.getHeight();
    
    // 2. load dummy
    // std::cout << "Loading dummy image data..." << std::endl;
    // processor.loadDummyData();
    
    // 3. gray buffer
    std::vector<uint8_t> grayOutput(w * h);
    
    // 4. Gray scale
    std::cout << "Converting to grayscale..." << std::endl;
    processor.convertToGrayscale(grayOutput.data());
    processor.saveToFile("gray_output.jpg", grayOutput.data(), 1); //save gray img

    // Gaussian Blur
    std::cout << "Gaussian Blur..." << std::endl;
    std::vector<uint8_t> blurOutput(w * h);
    processor.GaussianBlur(grayOutput.data(), blurOutput.data());
    processor.saveToFile("blur_output.jpg", blurOutput.data(), 1);

    // 5. Sobel operate
    std::cout << "Sobel operating..." << std::endl;
    std::vector<uint8_t> edgeOutput(w * h);
    processor.SobelOperator(blurOutput.data(), edgeOutput.data(), 50);
    
    // Save file
    processor.saveToFile("output.jpg", edgeOutput.data(), 1);
    
    auto t1 = Clock::now();
    double process_t = std::chrono::duration<double, std::milli>(t1 - t0).count();
    std::cout << "Process time: " << process_t << " ms" << std::endl;

    // 6. validate
    #if 0
    std::cout << "\nResults:" << std::endl;
    const uint8_t* raw = processor.getRawData();
    
    for (int i = 0; i < 5; ++i) {
        int r = raw[i * 3];
        int g = raw[i * 3 + 1];
        int b = raw[i * 3 + 2];
        std::cout << "Pixel [" << i << "]: RGB(" << r << "," << g << "," << b 
                  << ") -> Gray(" << (int)grayOutput[i] << ") -> Edge(" << (int)edgeOutput[i] << ")" << std::endl;
    }
    #endif

    std::cout << "\nProcessing Complete!" << std::endl;
    return 0;
}

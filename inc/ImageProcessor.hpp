#ifndef IMAGE_PROCESSOR_HPP
#define IMAGE_PROCESSOR_HPP

#include <iostream>
#include <vector>
#include <memory>
#include <cstdint>

class ImageProcessor {
public:
    struct ImageSize {
        int width;
        int height;
        int channels;
    };

    ImageProcessor(int w, int h, int c);
    ~ImageProcessor() = default;

    // 禁止拷貝 (避免意外的大量記憶體搬移)
    ImageProcessor(const ImageProcessor&) = delete;
    ImageProcessor& operator=(const ImageProcessor&) = delete;

    // 基礎灰階化演算法 (Level 1)
    void convertToGrayscale(uint8_t* outputData);

    // 模擬載入假數據 (供練習用)
    void loadDummyData();

    void SobelOperator(uint8_t* grayinput, uint8_t* edgeoutput);

    // 取得內部緩衝區指標
    const uint8_t* getRawData() const { return data_.get(); }
    ImageSize getSize() const { return size_; }

private:
    ImageSize size_;
    std::unique_ptr<uint8_t[]> data_; 
};

#endif
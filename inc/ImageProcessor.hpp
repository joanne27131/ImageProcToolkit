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

    ImageProcessor() : size_{0, 0, 0} {}
    int getWidth() const {return size_.width;}
    int getHeight() const {return size_.height;}
    int getChannel() const {return size_.channels;}

    // ImageProcessor(int w, int h, int c);
    // ~ImageProcessor() = default;

    // 禁止拷貝 (避免意外的大量記憶體搬移)
    ImageProcessor(const ImageProcessor&) = delete;
    ImageProcessor& operator=(const ImageProcessor&) = delete;

    bool loadFromFile(const std::string& path);
    bool saveToFile(const std::string& path, uint8_t* data, int channels);

    // 基礎灰階化演算法
    void convertToGrayscale(uint8_t* outputData);

    // 模擬載入假數據
    void loadDummyData();

    void SobelOperator(uint8_t* grayinput, uint8_t* edgeoutput, int thr);

    void GaussianBlur(uint8_t* input, uint8_t* output);

    // 取得內部緩衝區指標
    const uint8_t* getRawData() const { return data_.get(); }
    ImageSize getSize() const { return size_; }

private:
    ImageSize size_;
    std::unique_ptr<uint8_t[]> data_; 
    std::vector<uint8_t> raw_data_;
};

#endif
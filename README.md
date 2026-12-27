# ImageProcToolkit

A small **C++17 image-processing practice project** implementing a basic image-to-edge pipeline. It focuses on pixel-buffer handling, basic filters, and modular C++ implementation.

## Processing pipeline

```text
Input JPEG
   ↓
Load RGB pixel buffer
   ↓
Grayscale conversion
   ↓
Gaussian blur
   ↓
Sobel edge detection + threshold
   ↓
Save intermediate and edge images
```

### Implemented operations

- **Grayscale:** converts RGB pixels to single-channel intensity using the average of the three channels.
- **Gaussian blur:** smooths the grayscale image before edge detection.
- **Sobel operator:** calculates image gradients and generates a thresholded edge image.
- **Image I/O:** reads and writes images using `stb_image` and `stb_image_write`.
- **Processing-time measurement:** measures the pipeline duration using `std::chrono`.
- **OpenMP:** used in the Sobel processing loop. This is not a measured parallel-speedup claim.

## Tech stack

- C++17
- CMake 3.10+
- OpenMP (required by the current build configuration)
- `stb_image` / `stb_image_write` headers present in the project

## Structure

```text
ImageProcToolkit/
├── inc/                   # ImageProcessor declarations and image I/O headers
├── src/
│   ├── main.cpp           # Example processing pipeline
│   └── ImageProcessor.cpp # Processing and image I/O implementation
├── res/                   # Input image assets
└── CMakeLists.txt
```

## Build

A C++17 compiler, CMake, and an available OpenMP toolchain are required.

```bash
git clone https://github.com/joanne27131/ImageProcToolkit.git
cd ImageProcToolkit
cmake -S . -B build
cmake --build build
```

### Run

The current `main.cpp` uses the relative input path `res/test_1.jpg` and writes output images to the **current working directory**. Run the compiled executable from the repository root:

```bash
# Linux / macOS (single-configuration generator)
./build/ImageProcApp

# Windows (single-configuration generator)
.\build\ImageProcApp.exe
```

For Visual Studio or another multi-configuration generator, the executable may instead be under `build/Debug/` or `build/Release/`.

Expected output names in `main.cpp`:

- `gray_output.jpg`
- `blur_output.jpg`
- `output.jpg` (Sobel edges)

The application also prints elapsed processing time. **The build/run commands are derived from the checked-in CMake and source files; they were not executed in this README review.**

## Implementation notes

- Image loading currently converts the input to three-channel RGB.
- The example uses separate `std::vector<uint8_t>` buffers for grayscale, blur, and edge output.
- Input and output paths are fixed in `main.cpp`; this is a demonstration, not a configurable CLI.
- `stb_image_write` currently saves JPEG output, even though the general method name is `saveToFile`.

## Potential improvements

- Add CLI arguments for image paths and processing parameters.
- Add automated tests, including tiny images, border pixels, and invalid inputs.
- Compare single-threaded and OpenMP execution with reproducible benchmarks.
- Improve error reporting and input validation.
- Add example output images and verify build instructions on multiple platforms.

## Purpose

This repository documents hands-on image-processing and C++ practice. It is not presented as a production-grade image-processing framework.

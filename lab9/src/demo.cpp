#include "perlin.h"
#include <iostream>
#include <vector>

int main() {
    const int width = 512;
    const int height = 512;
    PerlinNoise perlin(42);

    // 1. Single-frequency base noise (Slide 32)
    {
        std::vector<unsigned char> image(width * height * 3);
        float frequency = 4.0f;

        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                float u = static_cast<float>(x) / width;
                float v = static_cast<float>(y) / height;

                float n = perlin.Noise2D(u * frequency, v * frequency); //range of n being produced is [-1,1]
                float t = std::max(0.0f, std::min(1.0f, n * 0.5f + 0.5f));
                unsigned char gray = static_cast<unsigned char>(t * 255.0f);

                int idx = (y * width + x) * 3;
                image[idx + 0] = gray;
                image[idx + 1] = gray;
                image[idx + 2] = gray;
                
            }
        }
        SaveBMP("output/demo_base_noise.bmp", image, width, height);
    }

    // 2. Low vs High Frequency
    {
        // Low Frequency
        std::vector<unsigned char> imgLow(width * height * 3);
        float lowFreq = 2.0f;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                float u = static_cast<float>(x) / width;
                float v = static_cast<float>(y) / height;
                float n = perlin.Noise2D(u * lowFreq, v * lowFreq);
                float t = std::max(0.0f, std::min(1.0f, n * 0.5f + 0.5f));
                unsigned char gray = static_cast<unsigned char>(t * 255.0f);
                int idx = (y * width + x) * 3;
                imgLow[idx + 0] = gray;
                imgLow[idx + 1] = gray;
                imgLow[idx + 2] = gray;
            }
        }
        SaveBMP("output/demo_freq_low.bmp", imgLow, width, height);

        // High Frequency
        std::vector<unsigned char> imgHigh(width * height * 3);
        float highFreq = 10.0f;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                float u = static_cast<float>(x) / width;
                float v = static_cast<float>(y) / height;
                float n = perlin.Noise2D(u * highFreq, v * highFreq);
                float t = std::max(0.0f, std::min(1.0f, n * 0.5f + 0.5f));
                unsigned char gray = static_cast<unsigned char>(t * 255.0f);
                int idx = (y * width + x) * 3;
                imgHigh[idx + 0] = gray;
                imgHigh[idx + 1] = gray;
                imgHigh[idx + 2] = gray;
            }
        }
        SaveBMP("output/demo_freq_high.bmp", imgHigh, width, height);
    }


    return 0;
}

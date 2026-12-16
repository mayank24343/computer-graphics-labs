#pragma once

#include <cmath>
#include <vector>
#include <fstream>
#include <iostream>
#include <cstdint>
#include <algorithm>
#include <glm/glm.hpp>


class PerlinNoise {
private:
    int p[512];

    static glm::vec2 GetConstantVector(int v) {
        int h = v & 3;
        if (h == 0) return glm::vec2( 1.0f,  1.0f);
        if (h == 1) return glm::vec2(-1.0f,  1.0f);
        if (h == 2) return glm::vec2(-1.0f, -1.0f);
        return glm::vec2( 1.0f, -1.0f);
    }

    static float Fade(float t) {
        return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
    }

    static float Lerp(float t, float a, float b) {
        return a + t * (b - a);
    }

public:
    PerlinNoise(unsigned int seed = 42) {
        static const int permutation[256] = {
            151,160,137,91,90,15,131,13,201,95,96,53,194,233,7,225,140,36,103,30,69,142,
            8,99,37,240,21,10,23,190,6,148,247,120,234,75,0,26,197,62,94,252,219,203,117,
            35,11,32,57,177,33,88,237,149,56,87,174,20,125,136,171,168,68,175,74,165,71,
            134,139,48,27,166,77,146,158,231,83,111,229,122,60,211,133,230,220,105,92,41,
            55,46,245,40,244,102,143,54,65,25,63,161,1,216,80,73,209,76,132,187,208,89,
            18,169,200,196,135,130,116,188,159,86,164,100,109,198,173,186,3,64,52,217,226,
            250,124,123,5,202,38,147,118,126,255,82,85,212,207,206,59,227,47,16,58,17,182,
            189,28,42,223,183,170,213,119,248,152,2,44,154,163,70,221,153,101,155,167,43,
            172,9,129,22,39,253,19,98,108,110,79,113,224,232,178,185,112,104,218,246,97,
            228,251,34,242,193,238,210,144,12,191,179,162,241,81,51,145,235,249,14,239,
            107,49,192,214,31,181,199,106,157,184,84,204,176,115,121,50,45,127,4,150,254,
            138,236,205,93,222,114,67,29,24,72,243,141,128,195,78,66,215,61,156,180
        };

        for (int i = 0; i < 256; i++) {
            p[i] = permutation[(i + seed) % 256];
            p[256 + i] = p[i];
        }
    }

    float Noise2D(float x, float y) const {
        int X = static_cast<int>(std::floor(x)) & 255;
        int Y = static_cast<int>(std::floor(y)) & 255;

        float xf = x - std::floor(x);
        float yf = y - std::floor(y);

        glm::vec2 d00(xf,        yf);
        glm::vec2 d10(xf - 1.0f, yf);
        glm::vec2 d01(xf,        yf - 1.0f);
        glm::vec2 d11(xf - 1.0f, yf - 1.0f);

        int g00Index = p[p[X]     + Y];
        int g10Index = p[p[X + 1] + Y];
        int g01Index = p[p[X]     + Y + 1];
        int g11Index = p[p[X + 1] + Y + 1];

        glm::vec2 g00 = GetConstantVector(g00Index);
        glm::vec2 g10 = GetConstantVector(g10Index);
        glm::vec2 g01 = GetConstantVector(g01Index);
        glm::vec2 g11 = GetConstantVector(g11Index);

        float n00 = glm::dot(g00, d00);
        float n10 = glm::dot(g10, d10);
        float n01 = glm::dot(g01, d01);
        float n11 = glm::dot(g11, d11);

        float u = Fade(xf);
        float v = Fade(yf);

        float nx0 = Lerp(u, n00, n10);
        float nx1 = Lerp(u, n01, n11);
        return Lerp(v, nx0, nx1);
    }
};

inline bool SaveBMP(const char* filename, const std::vector<unsigned char>& rgbData, int width, int height) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Failed to open file for writing: " << filename << std::endl;
        return false;
    }

    int rowPadding = (4 - (width * 3) % 4) % 4;
    int dataSize = (width * 3 + rowPadding) * height;
    int fileSize = 54 + dataSize;

    unsigned char fileHeader[14] = {
        'B', 'M',
        static_cast<unsigned char>(fileSize),
        static_cast<unsigned char>(fileSize >> 8),
        static_cast<unsigned char>(fileSize >> 16),
        static_cast<unsigned char>(fileSize >> 24),
        0, 0, 0, 0,
        54, 0, 0, 0
    };

    unsigned char infoHeader[40] = {
        40, 0, 0, 0,
        static_cast<unsigned char>(width),
        static_cast<unsigned char>(width >> 8),
        static_cast<unsigned char>(width >> 16),
        static_cast<unsigned char>(width >> 24),
        static_cast<unsigned char>(height),
        static_cast<unsigned char>(height >> 8),
        static_cast<unsigned char>(height >> 16),
        static_cast<unsigned char>(height >> 24),
        1, 0,
        24, 0,
        0, 0, 0, 0,
        static_cast<unsigned char>(dataSize),
        static_cast<unsigned char>(dataSize >> 8),
        static_cast<unsigned char>(dataSize >> 16),
        static_cast<unsigned char>(dataSize >> 24),
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0,
        0, 0, 0, 0
    };

    file.write(reinterpret_cast<const char*>(fileHeader), sizeof(fileHeader));
    file.write(reinterpret_cast<const char*>(infoHeader), sizeof(infoHeader));

    std::vector<unsigned char> paddingBytes(rowPadding, 0);
    for (int y = height - 1; y >= 0; --y) {
        for (int x = 0; x < width; ++x) {
            int idx = (y * width + x) * 3;
            unsigned char r = rgbData[idx + 0];
            unsigned char g = rgbData[idx + 1];
            unsigned char b = rgbData[idx + 2];
            file.put(b);
            file.put(g);
            file.put(r);
        }
        if (rowPadding > 0) {
            file.write(reinterpret_cast<const char*>(paddingBytes.data()), rowPadding);
        }
    }

    file.close();
    std::cout << "Saved: " << filename << std::endl;
    return true;
}

#include "perlin.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <glm/glm.hpp>

const int WIDTH = 512;
const int HEIGHT = 512;
PerlinNoise perlin(42);

// TODO: Sum 1/f(noise) 
// Formula: noise(p) + 1/2 noise(2p) + 1/4 noise(4p) + ...
float SumOneOverFNoise(glm::vec2 p, int octaves, float baseFreq) {
    float result = 0.0f;
    float amplitude = 1.0f;
    float frequency = baseFreq;

    // Refer to the formula in lab9 document and implement the multi-octave loop :
    for (int i = 0; i < octaves; i++) {
        float u = p.x;
        float v = p.y;
        result += amplitude * perlin.Noise2D(u * frequency, v * frequency);
        amplitude /= 2.0f;
        frequency *= 2.0f;
    }

    return result;

    // Return result 

    //(void)octaves;
    //result = amplitude * perlin.Noise2D(p.x * frequency, p.y * frequency);

    //return result;
}


int main() {
    //Clouds 
    {
        std::vector<unsigned char> image(WIDTH * HEIGHT * 3);

        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                glm::vec2 p(static_cast<float>(x) / WIDTH, static_cast<float>(y) / HEIGHT);
                float n = SumOneOverFNoise(p, 6, 4.0f);
                float t = std::max(0.0f, std::min(1.0f, n * 0.5f + 0.5f));
                unsigned char gray = static_cast<unsigned char>(t * 255.0f);

                int idx = (y * WIDTH + x) * 3;
                image[idx + 0] = gray;
                image[idx + 1] = gray;
                image[idx + 2] = gray;
            }
        }
        SaveBMP("output/exercise1_clouds.bmp", image, WIDTH, HEIGHT);
    }

    return 0;
}

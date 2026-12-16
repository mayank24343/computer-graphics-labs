#ifndef RAY_H
#define RAY_H

#include <glm/glm.hpp>
#include <vector>

/**
 * @brief Ray representation in parametric form: p(t) = e + t * d
 * Where 'origin' (e) is ray origin, and 'direction' (d) is normalized direction.
 */
class Ray {
public:
    glm::vec3 origin;
    glm::vec3 direction;

    Ray() {
        origin = glm::vec3(0.0f, 0.0f, 0.0f);
        direction = glm::vec3(0.0f, 0.0f, -1.0f);
    }

    Ray(glm::vec3 orig, glm::vec3 dir) {
        origin = orig;
        direction = glm::normalize(dir);
    }

    // Computes point along ray at distance t: p(t) = e + t * d
    glm::vec3 at(float t) const {
        return origin + t * direction;
    }

    /**
     * @brief Generates perspective viewing rays from camera center.
     *
     * @param cameraCenter Camera position (eye point e)
     * @param lookAt Point the camera is gazing at
     * @param up Camera up vector (e.g., vec3(0, 1, 0))
     * @param d Distance from camera center to image plane
     * @param left Left coordinate of image plane (l < 0)
     * @param right Right coordinate of image plane (r > 0)
     * @param bottom Bottom coordinate of image plane (b < 0)
     * @param top Top coordinate of image plane (t > 0)
     * @param nx Image resolution along horizontal axis
     * @param ny Image resolution along vertical axis
     * @return std::vector<Ray> Array of perspective viewing rays
     */
    static std::vector<Ray> setupPerspectiveRays(
        const glm::vec3& cameraCenter,
        const glm::vec3& lookAt,
        const glm::vec3& up,
        float d,
        float left, float right,
        float bottom, float top,
        int nx, int ny
    ) {
        std::vector<Ray> rays;
        rays.reserve(nx * ny);

        // Camera frame basis vectors {u, v, w}
        // w is opposite to gaze direction: w = normalize(e - lookAt)
        glm::vec3 w = glm::normalize(cameraCenter - lookAt);
        glm::vec3 u = glm::normalize(glm::cross(up, w));
        glm::vec3 v = glm::cross(w, u);

        // For each pixel (i, j) on the raster grid
        for (int j = 0; j < ny; ++j) {
            for (int i = 0; i < nx; ++i) {
                // Pixel sample position on image plane
                float u_pix = left + (right - left) * (i + 0.5f) / float(nx);
                float v_pix = bottom + (top - bottom) * (j + 0.5f) / float(ny);

                // Perspective ray direction: -d * w + u_pix * u + v_pix * v
                glm::vec3 dir = glm::normalize(-d * w + u_pix * u + v_pix * v);

                rays.push_back(Ray(cameraCenter, dir));
            }
        }

        return rays;
    }
};

#endif // RAY_H

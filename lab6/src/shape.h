#ifndef SHAPE_H
#define SHAPE_H

#include "ray.h"
#include <glm/glm.hpp>
#include <vector>
#include <cmath>
#include <iostream>

float det(const glm::vec3&col0, const glm::vec3&col1, const glm::vec3&col2) {
    return glm::dot(col0, glm::cross(col1, col2));
}

/**
 * @brief Abstract base class Shape (Object).
 * Defines virtual methods for ray intersection and outline/boundary generation.
 */
class Shape {
public:
    virtual ~Shape() = default;

    /**
     * @brief Ray-object intersection test.
     * @param ray The viewing ray p(t) = origin + t * direction
     * @param t Output: scalar distance along the ray (t > 0)
     * @param hitPoint Output: 3D coordinates of the intersection point p(t)
     * @return true if ray intersects the shape, false otherwise
     */
    virtual bool intersect(const Ray& ray, float& t, glm::vec3& hitPoint) const = 0;

    /**
     * @brief Generates line segments defining the boundary/outline of the shape.
     */
    virtual std::vector<glm::vec3> getBoundaryVertices() const = 0;
    virtual std::vector<glm::vec3> getBoundary() const { return getBoundaryVertices(); }
};

using Object = Shape;


/**
 * @brief Triangle shape derived from Shape.
 * Defined by 3 vertices: a, b, c.
 */
class Triangle : public Shape {
public:
    glm::vec3 a, b, c;

    Triangle(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2) {
        a = p0;
        b = p1;
        c = p2;
    }

    /**
     * @brief Ray-Triangle intersection test.
     * Solves e + t*d = a + beta*(b - a) + gamma*(c - a) for beta, gamma, t.
     */
    bool intersect(const Ray& ray, float& t, glm::vec3& hitPoint) const override {
        // TODO: Implement Ray-Triangle intersection test
        glm::vec3 soln = glm::inverse(glm::mat3(a - b, a - c, ray.direction)) * (a - ray.origin);
        float beta = soln.x;
        float gamma = soln.y;
        t = soln.z;

        //std::cout << "Triangle intersection: t = " << t << ", beta = " << beta << ", gamma = " << gamma << std::endl;
        if (beta >= 0.0f && gamma >= 0.0f && (beta + gamma) < 1.0f && t > 0.0f) {
            //std::cout << "Triangle intersection: t = " << t << ", beta = " << beta << ", gamma = " << gamma << std::endl;
            hitPoint = ray.at(t);
            return true;
        }

        return false;
    }

    /**
     * @brief Returns line pairs for the 3 edges of the triangle.
     */
    std::vector<glm::vec3> getBoundaryVertices() const override {
        std::vector<glm::vec3> lines;
        // Edge 1: a -> b
        lines.push_back(a); lines.push_back(b);
        // Edge 2: b -> c
        lines.push_back(b); lines.push_back(c);
        // Edge 3: c -> a
        lines.push_back(c); lines.push_back(a);
        return lines;
    }
};


/**
 * @brief Sphere shape derived from Shape.
 * Defined by center c and radius R.
 */
class Sphere : public Shape {
public:
    glm::vec3 center;
    float radius;

    Sphere(glm::vec3 c, float r) {
        center = c;
        radius = r;
    }

    /**
     * @brief Ray-Sphere intersection test.
     * Solves (d.d)*t^2 + 2*d.(e - c)*t + ((e - c).(e - c) - R^2) = 0
     */
    bool intersect(const Ray& ray, float& t, glm::vec3& hitPoint) const override {
        // TODO: Implement Ray-Sphere intersection test
        float t1, t2, dd;
        dd = glm::dot(ray.direction, ray.direction);
        t1 = - glm::dot(ray.direction, ray.origin - center) - glm::sqrt(glm::dot(ray.direction, ray.origin - center)* glm::dot(ray.direction, ray.origin - center) - dd*(glm::dot(ray.origin - center, ray.origin - center) - radius * radius));
        t2 = - glm::dot(ray.direction, ray.origin - center) + glm::sqrt(glm::dot(ray.direction, ray.origin - center)* glm::dot(ray.direction, ray.origin - center) - dd*(glm::dot(ray.origin - center, ray.origin - center) - radius * radius));
        t1 = t1 / dd;
        t2 = t2 / dd;

        if (t1 > 0.0f && t2 > 0.0f) {
            t = (t1 < t2) ? t1 : t2;
            hitPoint = ray.at(t);
            return true;
        } else if (t1 > 0.0f) {
            t = t1;
            hitPoint = ray.at(t);
            return true;
        } else if (t2 > 0.0f) {
            t = t2;
            hitPoint = ray.at(t);
            return true;
        }
        return false; 
    }

    /**
     * @brief Generates line segments for wireframe outline circles of the sphere.
     */
    std::vector<glm::vec3> getBoundaryVertices() const override {
        std::vector<glm::vec3> lines;

        // 3 Principal great circles: XY, XZ, YZ
        glm::vec3 ex(1.0f, 0.0f, 0.0f), ey(0.0f, 1.0f, 0.0f), ez(0.0f, 0.0f, 1.0f);
        addCircle(lines, center, radius, ex, ey); // XY
        addCircle(lines, center, radius, ex, ez); // XZ
        addCircle(lines, center, radius, ey, ez); // YZ

        // Additional latitude rings at +30, -30, +60, -60 degrees
        float angles[] = { 30.0f, -30.0f, 60.0f, -60.0f };
        for (int i = 0; i < 4; ++i) {
            float rad = glm::radians(angles[i]);
            float rRing = radius * std::cos(rad);
            float yOffset = radius * std::sin(rad);
            addCircle(lines, center + glm::vec3(0.0f, yOffset, 0.0f), rRing, ex, ez);
        }

        return lines;
    }

private:
    void addCircle(std::vector<glm::vec3>& lines, glm::vec3 c, float r, glm::vec3 u, glm::vec3 v) const {
        const int segments = 64;
        const float twoPi = 2.0f * 3.14159265358979323846f;
        for (int i = 0; i < segments; ++i) {
            float theta1 = twoPi * float(i) / float(segments);
            float theta2 = twoPi * float(i + 1) / float(segments);
            glm::vec3 p1 = c + r * (std::cos(theta1) * u + std::sin(theta1) * v);
            glm::vec3 p2 = c + r * (std::cos(theta2) * u + std::sin(theta2) * v);
            lines.push_back(p1);
            lines.push_back(p2);
        }
    }
};

#endif // SHAPE_H

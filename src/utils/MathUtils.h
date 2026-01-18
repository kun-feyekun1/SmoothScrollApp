#pragma once
#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <algorithm>
#include <cmath>

namespace MathUtils {
    
    template<typename T>
    T Clamp(T value, T min, T max) {
        return std::max(min, std::min(max, value));
    }
    
    template<typename T>
    T Lerp(T a, T b, double t) {
        return a + (b - a) * t;
    }
    
    template<typename T>
    T SmoothStep(T edge0, T edge1, T x) {
        x = Clamp((x - edge0) / (edge1 - edge0), 0.0, 1.0);
        return x * x * (3 - 2 * x);
    }
    
    double EaseInOut(double t) {
        return t < 0.5 ? 2 * t * t : -1 + (4 - 2 * t) * t;
    }
    
} // namespace MathUtils

#endif // MATH_UTILS_H



// Update src/Utils/MathUtils.h (Add Point struct forward declaration)

// #pragma once
// #ifndef MATH_UTILS_H
// #define MATH_UTILS_H

// #include <algorithm>
// #include <cmath>
// #include <random>

// // Forward declaration
// struct Point;

// namespace MathUtils {
    
//     template<typename T>
//     T Clamp(T value, T min, T max) {
//         return std::max(min, std::min(max, value));
//     }
    
//     template<typename T>
//     T Lerp(T a, T b, double t) {
//         t = Clamp(t, 0.0, 1.0);
//         return a + (b - a) * t;
//     }
    
//     template<typename T>
//     T SmoothStep(T edge0, T edge1, T x) {
//         x = Clamp((x - edge0) / (edge1 - edge0), 0.0, 1.0);
//         return x * x * (3 - 2 * x);
//     }
    
//     // Easing functions
//     double EaseInOut(double t);
//     double EaseInQuad(double t);
//     double EaseOutQuad(double t);
//     double EaseInOutQuad(double t);
//     double EaseInCubic(double t);
//     double EaseOutCubic(double t);
//     double EaseInOutCubic(double t);
    
//     // Physics-based animation
//     double ExponentialDecay(double value, double decayRate, double deltaTime);
//     double DampedSpring(double current, double target, double& velocity,
//                        double stiffness, double damping, double deltaTime);
//     double SmoothDamp(double current, double target, double& currentVelocity,
//                      double smoothTime, double maxSpeed, double deltaTime);
    
//     // Bezier curves
//     Point CubicBezier(Point p0, Point p1, Point p2, Point p3, double t);
    
//     // Random utilities
//     double RandomDouble(double min, double max);
//     int RandomInt(int min, int max);
    
//     // Vector math
//     double Distance(double x1, double y1, double x2, double y2);
//     double Length(double x, double y);
//     void Normalize(double& x, double& y);
//     double DotProduct(double x1, double y1, double x2, double y2);
    
// } // namespace MathUtils

// #endif // MATH_UTILS_H
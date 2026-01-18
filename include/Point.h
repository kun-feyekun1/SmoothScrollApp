#pragma once
#ifndef POINT_H
#define POINT_H

#include <cmath>

struct Point {
    double x, y;
    
    Point();
    Point(double x, double y);
    
    // Arithmetic operators
    Point operator+(const Point& other) const;
    Point operator-(const Point& other) const;
    Point operator*(double scalar) const;
    Point operator/(double scalar) const;
    
    // Compound assignment operators
    Point& operator+=(const Point& other);
    Point& operator-=(const Point& other);
    Point& operator*=(double scalar);
    Point& operator/=(double scalar);
    
    // Comparison operators
    bool operator==(const Point& other) const;
    bool operator!=(const Point& other) const;
    
    // Vector operations
    double Length() const;
    void Normalize();
    double Distance(const Point& other) const;
    double Dot(const Point& other) const;
    
    // Interpolation
    Point Lerp(const Point& other, double t) const;
};

#endif // POINT_H
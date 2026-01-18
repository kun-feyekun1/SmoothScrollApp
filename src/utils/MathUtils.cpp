#include "MathUtils.h"

namespace MathUtils {
    
    // All implementations are in the header (templates)
    // This file exists for consistency in the project structure
    
    // If you need non-template functions, they would go here
    // For example:
    
    double ExponentialDecay(double value, double decayRate, double deltaTime) {
        return value * std::exp(-decayRate * deltaTime);
    }
    
    double DampedSpring(double current, double target, double& velocity, 
                       double stiffness, double damping, double deltaTime) {
        double force = stiffness * (target - current);
        double dampingForce = damping * velocity;
        
        velocity += (force - dampingForce) * deltaTime;
        return current + velocity * deltaTime;
    }
    
    double SmoothDamp(double current, double target, double& currentVelocity,
                     double smoothTime, double maxSpeed, double deltaTime) {
        smoothTime = std::max(0.0001, smoothTime);
        double omega = 2.0 / smoothTime;
        
        double x = omega * deltaTime;
        double exp = 1.0 / (1.0 + x + 0.48 * x * x + 0.235 * x * x * x);
        
        double change = current - target;
        double originalTo = target;
        
        double maxChange = maxSpeed * smoothTime;
        change = Clamp(change, -maxChange, maxChange);
        target = current - change;
        
        double temp = (currentVelocity + omega * change) * deltaTime;
        currentVelocity = (currentVelocity - omega * temp) * exp;
        double output = target + (change + temp) * exp;
        
        if (originalTo - current > 0.0 == output > originalTo) {
            output = originalTo;
            currentVelocity = (output - originalTo) / deltaTime;
        }
        
        return output;
    }
    
    // Bezier curve functions
    Point CubicBezier(Point p0, Point p1, Point p2, Point p3, double t) {
        double u = 1 - t;
        double tt = t * t;
        double uu = u * u;
        double uuu = uu * u;
        double ttt = tt * t;
        
        Point point;
        point.x = uuu * p0.x + 3 * uu * t * p1.x + 3 * u * tt * p2.x + ttt * p3.x;
        point.y = uuu * p0.y + 3 * uu * t * p1.y + 3 * u * tt * p2.y + ttt * p3.y;
        
        return point;
    }
    
    // Easing functions
    double EaseInQuad(double t) {
        return t * t;
    }
    
    double EaseOutQuad(double t) {
        return t * (2 - t);
    }
    
    double EaseInOutQuad(double t) {
        return t < 0.5 ? 2 * t * t : -1 + (4 - 2 * t) * t;
    }
    
    double EaseInCubic(double t) {
        return t * t * t;
    }
    
    double EaseOutCubic(double t) {
        return (--t) * t * t + 1;
    }
    
    double EaseInOutCubic(double t) {
        return t < 0.5 ? 4 * t * t * t : (t - 1) * (2 * t - 2) * (2 * t - 2) + 1;
    }
    
    // Random number utilities
    double RandomDouble(double min, double max) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(min, max);
        return dis(gen);
    }
    
    int RandomInt(int min, int max) {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(min, max);
        return dis(gen);
    }
    
    // Vector math utilities
    double Distance(double x1, double y1, double x2, double y2) {
        double dx = x2 - x1;
        double dy = y2 - y1;
        return std::sqrt(dx * dx + dy * dy);
    }
    
    double Length(double x, double y) {
        return std::sqrt(x * x + y * y);
    }
    
    void Normalize(double& x, double& y) {
        double length = Length(x, y);
        if (length > 0) {
            x /= length;
            y /= length;
        }
    }
    
    double DotProduct(double x1, double y1, double x2, double y2) {
        return x1 * x2 + y1 * y2;
    }
    
} // namespace MathUtils

// Point struct implementation
Point::Point() : x(0), y(0) {}
Point::Point(double x, double y) : x(x), y(y) {}

Point Point::operator+(const Point& other) const {
    return Point(x + other.x, y + other.y);
}

Point Point::operator-(const Point& other) const {
    return Point(x - other.x, y - other.y);
}

Point Point::operator*(double scalar) const {
    return Point(x * scalar, y * scalar);
}

Point Point::operator/(double scalar) const {
    return Point(x / scalar, y / scalar);
}

Point& Point::operator+=(const Point& other) {
    x += other.x;
    y += other.y;
    return *this;
}

Point& Point::operator-=(const Point& other) {
    x -= other.x;
    y -= other.y;
    return *this;
}

Point& Point::operator*=(double scalar) {
    x *= scalar;
    y *= scalar;
    return *this;
}

Point& Point::operator/=(double scalar) {
    x /= scalar;
    y /= scalar;
    return *this;
}

bool Point::operator==(const Point& other) const {
    return x == other.x && y == other.y;
}

bool Point::operator!=(const Point& other) const {
    return !(*this == other);
}

double Point::Length() const {
    return std::sqrt(x * x + y * y);
}

void Point::Normalize() {
    double len = Length();
    if (len > 0) {
        x /= len;
        y /= len;
    }
}

double Point::Distance(const Point& other) const {
    double dx = x - other.x;
    double dy = y - other.y;
    return std::sqrt(dx * dx + dy * dy);
}

double Point::Dot(const Point& other) const {
    return x * other.x + y * other.y;
}

Point Point::Lerp(const Point& other, double t) const {
    t = MathUtils::Clamp(t, 0.0, 1.0);
    return Point(
        x + (other.x - x) * t,
        y + (other.y - y) * t
    );
}
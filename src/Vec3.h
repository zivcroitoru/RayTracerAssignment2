#pragma once
#include <cmath>

struct Vec3
{
    float x, y, z;

    Vec3() : x(0), y(0), z(0) {}

    Vec3(float x, float y, float z)
        : x(x), y(y), z(z) {}

    Vec3 operator+(const Vec3& v) const
    {
        return Vec3(x + v.x, y + v.y, z + v.z);
    }

    Vec3 operator-(const Vec3& v) const
    {
        return Vec3(x - v.x, y - v.y, z - v.z);
    }

    Vec3 operator*(float s) const
    {
        return Vec3(x * s, y * s, z * s);
    }

    Vec3 operator*(const Vec3& v) const
    {
        return Vec3(x * v.x, y * v.y, z * v.z);
    }

    Vec3 operator/(float s) const
    {
        return Vec3(x / s, y / s, z / s);
    }

    float Dot(const Vec3& v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }

    float Length() const
    {
        return std::sqrt(Dot(*this));
    }

    Vec3 Normalize() const
    {
        float len = Length();
        return Vec3(x / len, y / len, z / len);
    }
};

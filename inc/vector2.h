#pragma once
#include <cmath>

class vector2 {
public:
    long long x, y;

    vector2(int _x = 0, int _y = 0) : x(_x), y(_y) {}
    vector2(int* data) : x(data[0]), y(data[1]) {}
};

// 运算符重载
vector2 operator +(vector2 x, vector2 y);
vector2 operator -(vector2 x, vector2 y);
vector2 operator *(vector2 x, vector2 y);
vector2 operator *(vector2, float);
vector2 operator *(float, vector2);
vector2 operator /(vector2 x, vector2 y);
vector2 operator %(vector2 x, vector2 y);

// 数学运算
long long cross(vector2 x, vector2 y);
long long dot(vector2 x, vector2 y);
long long dv(long long a, long long b);
long long len(vector2 x);
long long dis(vector2 x);
vector2 gcd(vector2 x, vector2 y);
vector2 calcBezierPoint(float t, vector2 p0, vector2 p1, vector2 p2, vector2 p3);
/// compiler directive
#ifndef VECTOR3_4620    /// ifndef: if not defined
#define VECTOR3_4620

#include<iostream>
#include<cmath>

/// class representing 3D vector with x, y, z coordinates
struct Vector3
{
  float x,y,z;

  Vector3 &operator+=(const Vector3 &rhs);
  Vector3 &operator-=(const Vector3 &rhs);
  Vector3 &operator*=(const float rhs);
  float dot(const Vector3 &rhs);
  Vector3 cross(const Vector3 &rhs) const;
  float length();
  Vector3 normalize();
}; /// end Vector3 class

Vector3 operator+(Vector3 lhs, const Vector3 &rhs);
Vector3 operator-(Vector3 lhs, const Vector3 &rhs);
Vector3 operator*(Vector3 lhs, const float rhs);
std::ostream &operator<<(std::ostream &os, const Vector3 &v);

#endif

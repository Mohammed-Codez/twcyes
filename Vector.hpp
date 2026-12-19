#pragma once
#include <cmath>

namespace Details {
template <typename T, std::size_t N, class D> class VectorBase {

public:
  T values[N];

  D &operator=(const D &rhs) {
    if (this != &rhs) {
      delete[] values;
      values = new T[N];
      copy(rhs.values, rhs.values + N, values);
    }
    return *this;
  }

  auto &operator+=(const D &rhs) {
    for (int valueIndex = 0; valueIndex < N; valueIndex++) {
      values[valueIndex] += rhs.values[valueIndex];
    }
    return static_cast<D &>(*this);
  }

  friend auto operator+(D lhs, const D &rhs) {
    D result = lhs += rhs;
    return result;
  }

  auto &operator-=(const D &rhs) {
    for (int valueIndex = 0; valueIndex < N; valueIndex++) {
      values[valueIndex] -= rhs.values[valueIndex];
    }
    return static_cast<D &>(*this);
  }

  friend auto operator-(D lhs, const D &rhs) { return lhs -= rhs; }

  auto &operator*=(const T &rhs) {
    for (int valueIndex = 0; valueIndex < N; valueIndex++) {
      values[valueIndex] *= rhs;
    }
    return static_cast<D &>(*this);
  }

  friend auto operator*(D lhs, const T &rhs) {
    D result = lhs *= rhs;
    return result;
  }

  auto &operator/=(const T &rhs) {
    for (int valueIndex = 0; valueIndex < N; valueIndex++) {
      values[valueIndex] /= rhs;
    }
    return static_cast<D &>(*this);
  }

  friend auto operator/(D lhs, const T &rhs) {
    D result = lhs /= rhs;
    return result;
  }

  float magSqr() {
    float magSqr;
    for (int valueIndex = 0; valueIndex < N; valueIndex++) {
      magSqr += values[valueIndex] * values[valueIndex];
    }
    return magSqr;
  }

  float mag() { return sqrt(magSqr()); }

  float distVec(const D &target) {
    failSafeVectorBase(target);
    return this - target;
  }

  float distMagSqr(const D &target) { return magSqr(distVec(target)); }

  float distMag(const D &target) { return mag(distVec(target)); }

  D normal() { return this / mag(); }

  float dotProduct(const D &target) {
    float dotProduct;
    for (int valueIndex = 0; valueIndex < N; valueIndex++) {
      dotProduct = values[valueIndex] * target.values[valueIndex];
    }
    return dotProduct;
  }
};
} // namespace Details

template <typename T, std::size_t N>
class Vector : public Details::VectorBase<T, N, Vector<T, N>> {};

template <typename T>
class Vector<T, 2> : public Details::VectorBase<T, 2, Vector<T, 2>> {
public:
  T &x = this->values[0];
  T &y = this->values[1];

  auto &operator=(Vector const &from) {
    using super = Details::VectorBase<T, 2, Vector<T, 2>>;
    super *base = this;
    super const &from_base = from;
    base->operator=(from_base);
    return *this;
  }

  float getRotation(Vector<T, 2> origin = Vector<T, 2>{0, 0}) {
    return atan((y - origin.y) / (x - origin.x));
  }

  Vector<T, 2> rotated(float theta = 0.0f,
                       Vector<T, 2> origin = Vector<T, 2>{0, 0}) {

    return Vector<T, 2>{
               (x - origin.x) * cos(theta) - (y - origin.y) * sin(theta),
               (x - origin.x) * sin(theta) + (y - origin.y) * cos(theta)} +
           origin;
  }
};

template <typename T>
class Vector<T, 3> : public Details::VectorBase<T, 3, Vector<T, 3>> {
public:
  T &x = this->values[0];
  T &y = this->values[1];
  T &z = this->values[2];

  auto &operator=(Vector const &from) {
    using super = Details::VectorBase<T, 3, Vector<T, 3>>;
    super *base = this;
    super const &from_base = from;
    base->operator=(from_base);
    return *this;
  }

  float getRotationX(Vector<T, 3> origin = Vector<T, 3>{0.0f, 0.0f, 0.0f}) {
    return atan((z - origin.z) / (y - origin.y));
  }

  float getRotationY(Vector<T, 3> origin = Vector<T, 3>{0.0f, 0.0f, 0.0f}) {
    return atan((z - origin.z) / (x - origin.x));
  }

  float getRotationZ(Vector<T, 3> origin = Vector<T, 3>{0.0f, 0.0f, 0.0f}) {
    return atan((y - origin.y) / (x - origin.x));
  }

  Vector<float, 3> getRotationXYZ(Vector<T, 3> origin = Vector<T, 3>{0.0f, 0.0f,
                                                                     0.0f}) {
    return Vector<float, 3>{getRotationX(origin), getRotationY(origin),
                            getRotationZ(origin)};
  }

  Vector<T, 3> rotatedX(float theta = 0.0f,
                        Vector<T, 3> origin = Vector<T, 3>{0.0f, 0.0f, 0.0f}) {
    return Vector<T, 3>{
               x - origin.x,
               (y - origin.y) * cos(theta) - (z - origin.z) * sin(theta),
               (y - origin.y) * sin(theta) + (z - origin.z) * cos(theta)} +
           origin;
  }

  Vector<T, 3> rotatedY(float theta = 0.0f,
                        Vector<T, 3> origin = Vector<T, 3>{0.0f, 0.0f, 0.0f}) {
    // Vector<T, 3> centered = static_cast<Vector<T, 3> &>(*this) -= origin;
    // T newX = centered.x * float(cos(double(theta))) +
    //          centered.z * float(sin(double(theta))) + origin.x;
    // T newZ = centered.x * -float(sin(double(theta))) +
    //          centered.z * float(cos(double(theta))) + origin.z;
    //
    // Vector<T, 3> result{newX, y, newZ};
    return *this;
  }

  Vector<T, 3> rotatedZ(float theta = 0.0f,
                        Vector<T, 3> origin = Vector<T, 3>{0.0f, 0.0f, 0.0f}) {
    return Vector<T, 3>{
               (x - origin.x) * cos(theta) - (y - origin.y) * sin(theta),
               (x - origin.x) * sin(theta) + (y - origin.y) * cos(theta),
               z - origin.z} +
           origin;
  }

  Vector<T, 3>
  rotatedXYZ(Vector<float, 3> thetas = Vector<float, 3>(0.0f, 0.0f, 0.0f),
             Vector<T, 3> origin = Vector<T, 3>{0.0f, 0.0f, 0.0f}) {
    return rotatedX(thetas.x, origin)
        .rotatedY(thetas.y, origin)
        .rotatedZ(thetas.z, origin);
  }

  Vector<T, 3>
  rotatedZYX(Vector<float, 3> thetas = Vector<float, 3>(0.0f, 0.0f, 0.0f),
             Vector<T, 3> origin = Vector<T, 3>{0.0f, 0.0f, 0.0f}) {
    return rotatedZ(thetas.x, origin)
        .rotatedY(thetas.y, origin)
        .rotatedX(thetas.z, origin);
  }
};

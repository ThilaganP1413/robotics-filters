#pragma once
#include <cmath>

constexpr double kPi = 3.14159265358979323846;

// Map any angle to (-pi, pi]. Use it on: headings after prediction,
// bearing innovations (z - h(x)), and averaged angles. Forgetting it is the
// #1 EKF/UKF bug: an error of 359 degrees is really an error of 1 degree.
inline double wrap_angle(double a) { return std::atan2(std::sin(a), std::cos(a)); }

inline double deg2rad(double d) { return d * kPi / 180.0; }
inline double rad2deg(double r) { return r * 180.0 / kPi; }

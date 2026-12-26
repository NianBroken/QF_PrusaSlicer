// 
// 
#ifndef IGL_ANGULAR_DISTANCE_H
#define IGL_ANGULAR_DISTANCE_H
#include "igl_inline.h"
#include <Eigen/Geometry>
namespace igl
{
  // The "angular distance" between two unit quaternions is the angle of the
  // smallest rotation (treated as an Axis and Angle) that takes A to B.
  //
  // Inputs:
  //   A  unit quaternion
  //   B  unit quaternion
  // Returns angular distance
  IGL_INLINE double angular_distance(
    const Eigen::Quaterniond & A,
    const Eigen::Quaterniond & B);
}

#ifndef IGL_STATIC_LIBRARY
#include "angular_distance.cpp"
#endif

#endif

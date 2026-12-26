// 
// 
#ifndef IGL_QUATS_TO_COLUMN_H
#define IGL_QUATS_TO_COLUMN_H
#include "igl_inline.h"
#include <Eigen/Core>
#include <Eigen/Geometry>
#include <Eigen/StdVector>
#include <vector>
namespace igl
{
  // "Columnize" a list of quaternions (q1x,q1y,q1z,q1w,q2x,q2y,q2z,q2w,...)
  //
  // Inputs:
  //   vQ  n-long list of quaternions
  // Outputs:
  //   Q  n*4-long list of coefficients
  IGL_INLINE void quats_to_column(
    const std::vector<
      Eigen::Quaterniond,Eigen::aligned_allocator<Eigen::Quaterniond> > vQ,
      Eigen::VectorXd & Q);
  IGL_INLINE Eigen::VectorXd quats_to_column(
    const std::vector<
      Eigen::Quaterniond,Eigen::aligned_allocator<Eigen::Quaterniond> > vQ);
}

#ifndef IGL_STATIC_LIBRARY
#  include "quats_to_column.cpp"
#endif

#endif


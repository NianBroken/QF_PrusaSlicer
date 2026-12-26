// 
// 
#ifndef IGL_LOOK_AT_H
#define IGL_LOOK_AT_H
#include "igl_inline.h"

#include <Eigen/Dense>

namespace igl 
{
  // Implementation of the deprecated gluLookAt function.
  //
  // Inputs:
  //   eye  3-vector of eye position
  //   center  3-vector of center reference point
  //   up  3-vector of up vector
  // Outputs:
  //   R  4x4 rotation matrix
  //
  template <
    typename Derivedeye,
    typename Derivedcenter,
    typename Derivedup,
    typename DerivedR >
  IGL_INLINE void look_at(
    const Eigen::PlainObjectBase<Derivedeye> & eye,
    const Eigen::PlainObjectBase<Derivedcenter> & center,
    const Eigen::PlainObjectBase<Derivedup> & up,
    Eigen::PlainObjectBase<DerivedR> & R);
}

#ifndef IGL_STATIC_LIBRARY
#  include "look_at.cpp"
#endif

#endif


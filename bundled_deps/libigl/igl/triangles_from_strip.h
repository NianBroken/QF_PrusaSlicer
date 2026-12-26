// 
// 
#ifndef IGL_TRIANGLES_FROM_STRIP_H
#define IGL_TRIANGLES_FROM_STRIP_H
#include "igl_inline.h"
#include <Eigen/Core>
namespace igl
{
  // TRIANGLES_FROM_STRIP Create a list of triangles from a stream of indices
  // along a strip.
  //
  // Inputs:
  //   S  #S list of indices
  // Outputs:
  //   F  #S-2 by 3 list of triangle indices
  //
  template <typename DerivedS, typename DerivedF>
  IGL_INLINE void triangles_from_strip(
    const Eigen::MatrixBase<DerivedS>& S,
    Eigen::PlainObjectBase<DerivedF>& F);
}

#ifndef IGL_STATIC_LIBRARY
#  include "triangles_from_strip.cpp"
#endif

#endif


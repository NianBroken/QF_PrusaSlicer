// 
// 
#ifndef IGL_BOUNDING_BOX_H
#define IGL_BOUNDING_BOX_H
#include "igl_inline.h"
#include <Eigen/Core>
namespace igl
{
  // Build a triangle mesh of the bounding box of a given list of vertices
  // 
  // Inputs:
  //   V  #V by dim list of rest domain positions
  // Outputs:
  //   BV  2^dim by dim list of bounding box corners positions
  //   BF  #BF by dim list of simplex facets 
  template <typename DerivedV, typename DerivedBV, typename DerivedBF>
  IGL_INLINE void bounding_box(
    const Eigen::MatrixBase<DerivedV>& V,
    Eigen::PlainObjectBase<DerivedBV>& BV,
    Eigen::PlainObjectBase<DerivedBF>& BF);
  template <typename DerivedV, typename DerivedBV, typename DerivedBF>
  IGL_INLINE void bounding_box(
    const Eigen::MatrixBase<DerivedV>& V,
    const typename DerivedV::Scalar pad,
    Eigen::PlainObjectBase<DerivedBV>& BV,
    Eigen::PlainObjectBase<DerivedBF>& BF);
}

#ifndef IGL_STATIC_LIBRARY
#  include "bounding_box.cpp"
#endif

#endif


// 
// 
#ifndef IGL_INRADIUS_H
#define IGL_INRADIUS_H
#include "igl_inline.h"
#include <Eigen/Core>
namespace igl
{
  // Compute the inradius of each triangle in a mesh (V,F)
  //
  // Inputs:
  //   V  #V by dim list of mesh vertex positions
  //   F  #F by 3 list of triangle indices into V
  // Outputs:
  //   R  #F list of inradii
  //
  template <
    typename DerivedV, 
    typename DerivedF,
    typename DerivedR>
  IGL_INLINE void inradius(
    const Eigen::PlainObjectBase<DerivedV> & V, 
    const Eigen::PlainObjectBase<DerivedF> & F,
    Eigen::PlainObjectBase<DerivedR> & R);
}
#ifndef IGL_STATIC_LIBRARY
#  include "inradius.cpp"
#endif
#endif


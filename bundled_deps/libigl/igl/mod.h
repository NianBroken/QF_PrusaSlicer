// 
// 
#ifndef IGL_MOD_H
#define IGL_MOD_H
#include "igl_inline.h"
#include <Eigen/Core>
namespace igl
{
  // Compute elementwise mod: B = A % base
  //
  // Inputs:
  //    A  m by n matrix
  //    base  number to mod against
  // Outputs:
  //    B  m by n matrix
  template <typename DerivedA, typename DerivedB>
  IGL_INLINE void mod(
    const Eigen::PlainObjectBase<DerivedA> & A,
    const int base,
    Eigen::PlainObjectBase<DerivedB> & B);
  template <typename DerivedA>
  IGL_INLINE DerivedA mod(
    const Eigen::PlainObjectBase<DerivedA> & A, const int base);
}
#ifndef IGL_STATIC_LIBRARY
#include "mod.cpp"
#endif
#endif

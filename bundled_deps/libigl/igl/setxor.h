// 
// 
#ifndef IGL_SETXOR_H
#define IGL_SETXOR_H
#include "igl_inline.h"
#include <Eigen/Core>
namespace igl
{
  // Set xor of elements of matrices
  //
  // Inputs:
  //   A  m-long vector of indices
  //   B  n-long vector of indices
  // Outputs:
  //   C  (k<=m)-long vector of unique elements appearing in A but not in B or
  //     B but not in A
  //   IA  (<k<=m)-long list of indices into A so that C = sort([A(IA);B(IB)])
  //   IB  (<k<=m)-long list of indices into B so that C = sort([A(IA);B(IB)])
  //
  template <
    typename DerivedA,
    typename DerivedB,
    typename DerivedC,
    typename DerivedIA,
    typename DerivedIB>
  IGL_INLINE void setxor(
    const Eigen::DenseBase<DerivedA> & A,
    const Eigen::DenseBase<DerivedB> & B,
    Eigen::PlainObjectBase<DerivedC> & C,
    Eigen::PlainObjectBase<DerivedIA> & IA,
    Eigen::PlainObjectBase<DerivedIB> & IB);
}

#ifndef IGL_STATIC_LIBRARY
#  include "setxor.cpp"
#endif
#endif


// 
// 
#ifndef IGL_ISDIAG_H
#define IGL_ISDIAG_H
#include "igl_inline.h"
#include <Eigen/Sparse>
namespace igl
{
  // Determine if a given matrix is diagonal: all non-zeros lie on the
  // main diagonal.
  //
  // Inputs:
  //   A  m by n sparse matrix
  // Returns true iff and only if the matrix is diagonal.
  template <typename Scalar>
  IGL_INLINE bool isdiag(const Eigen::SparseMatrix<Scalar> & A);
};
#ifndef IGL_STATIC_LIBRARY
#  include "isdiag.cpp"
#endif
#endif

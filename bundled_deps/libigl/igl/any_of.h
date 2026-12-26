// 
// 
#ifndef IGL_ANY_OF_H
#define IGL_ANY_OF_H
#include "igl_inline.h"
namespace igl
{
  // Wrapper for STL `any_of` for matrix types
  //
  // Inputs:
  //   S  matrix
  // Returns whether any entries are true
  //
  // Seems that Eigen (now) implements this for `Eigen::Array` 
  template <typename Mat>
  IGL_INLINE bool any_of(const Mat & S);
}
#ifndef IGL_STATIC_LIBRARY
#  include "any_of.cpp"
#endif
#endif

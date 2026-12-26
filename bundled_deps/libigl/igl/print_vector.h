// 
// 
#ifndef IGL_PRINT_VECTOR_H
#define IGL_PRINT_VECTOR_H
#include "igl_inline.h"

#include <vector>
namespace igl 
{
  // Not clear what these are supposed to be doing. Currently they print
  // vectors to standard error...
  template <typename T>
  IGL_INLINE void print_vector( std::vector<T>& v);
  template <typename T>
  IGL_INLINE void print_vector( std::vector< std::vector<T> >& v);
  template <typename T>
  IGL_INLINE void print_vector(std::vector< std::vector< std::vector<T> > >& v);
}

#ifndef IGL_STATIC_LIBRARY
#  include "print_vector.cpp"
#endif

#endif

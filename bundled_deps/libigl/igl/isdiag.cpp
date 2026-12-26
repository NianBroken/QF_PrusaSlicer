// 
// 
#include "isdiag.h"

template <typename Scalar>
IGL_INLINE bool igl::isdiag(const Eigen::SparseMatrix<Scalar> & A)
{
  // Iterate over outside of A
  for(int k=0; k<A.outerSize(); ++k)
  {
    // Iterate over inside
    for(typename Eigen::SparseMatrix<Scalar>::InnerIterator it (A,k); it; ++it)
    {
      if(it.row() != it.col() && it.value()!=0)
      {
        return false;
      }
    }
  }
  return true;
}


#ifdef IGL_STATIC_LIBRARY
// Explicit template instantiation
template bool igl::isdiag<double>(class Eigen::SparseMatrix<double,0,int> const &);
#endif

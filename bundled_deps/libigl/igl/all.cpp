// 
// 
#include "all.h"
#include "redux.h"


template <typename AType, typename DerivedB>
IGL_INLINE void igl::all(
  const Eigen::SparseMatrix<AType> & A, 
  const int dim,
  Eigen::PlainObjectBase<DerivedB>& B)
{
  typedef typename DerivedB::Scalar Scalar;
  igl::redux(A,dim,[](Scalar a, Scalar b){ return a && b!=0;},B);
}

#ifdef IGL_STATIC_LIBRARY
// Explicit template instantiation
#endif



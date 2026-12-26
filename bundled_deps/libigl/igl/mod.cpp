// 
// 
#include "mod.h"

template <typename DerivedA, typename DerivedB>
IGL_INLINE void igl::mod(
  const Eigen::PlainObjectBase<DerivedA> & A,
  const int base,
  Eigen::PlainObjectBase<DerivedB> & B)
{
  B.resizeLike(A);
  for(int i = 0;i<A.rows();i++)
  {
    for(int j = 0;j<A.cols();j++)
    {
      B(i,j) = A(i,j)%base;
    }
  }
}
template <typename DerivedA>
IGL_INLINE DerivedA igl::mod(
  const Eigen::PlainObjectBase<DerivedA> & A, const int base)
{
  DerivedA B;
  mod(A,base,B);
  return B;
}
#ifdef IGL_STATIC_LIBRARY
#endif

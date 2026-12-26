//
//

#include "read_triangle_mesh.h"
#include "assign.h"
#include "../../read_triangle_mesh.h"

template <typename DerivedV, typename DerivedF>
IGL_INLINE bool igl::copyleft::cgal::read_triangle_mesh(
  const std::string str,
  Eigen::PlainObjectBase<DerivedV>& V,
  Eigen::PlainObjectBase<DerivedF>& F)
{
  Eigen::MatrixXd Vd;
  bool ret = igl::read_triangle_mesh(str,Vd,F);
  if(ret)
  {
    assign(Vd,V);
  }
  return ret;
}

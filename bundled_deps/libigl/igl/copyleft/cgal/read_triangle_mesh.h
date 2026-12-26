//
//
#ifndef IGL_COPYLEFT_CGAL_READ_TRIANGLE_MESH_H
#define IGL_COPYLEFT_CGAL_READ_TRIANGLE_MESH_H
#include "../../igl_inline.h"

#include <Eigen/Core>
namespace igl
{
  namespace copyleft
  {
    namespace cgal
    {
      // Simple wrapper, reads floating point precision but assigns to
      // DerivedV::Scalar which may be a CGAL type
      //
      // Inputs:
      //   str  path to file
      // Outputs:
      //   V  eigen double matrix #V by 3
      //   F  eigen int matrix #F by 3
      // Returns true iff success
      template <typename DerivedV, typename DerivedF>
      IGL_INLINE bool read_triangle_mesh(
        const std::string str,
        Eigen::PlainObjectBase<DerivedV>& V,
        Eigen::PlainObjectBase<DerivedF>& F);
    }
  }
}

#ifndef IGL_STATIC_LIBRARY
#  include "read_triangle_mesh.cpp"
#endif

#endif


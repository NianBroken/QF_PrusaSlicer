//
//
#ifndef IGL_OPENGL2_UNPROJECT_H
#define IGL_OPENGL2_UNPROJECT_H
#include "../igl_inline.h"
#include <Eigen/Core>
namespace igl
{
  namespace opengl2
  {
    // Wrapper for gluUnproject that uses the current GL_MODELVIEW_MATRIX,
    // GL_PROJECTION_MATRIX, and GL_VIEWPORT
    // Inputs:
    //   win*  screen space x, y, and z coordinates respectively
    // Outputs:
    //   obj*  pointers to 3D objects' x, y, and z coordinates respectively
    // Returns return value of gluUnProject call
    IGL_INLINE void unproject(
      const double winX,
      const double winY,
      const double winZ,
      double* objX,
      double* objY,
      double* objZ);
    template <typename Derivedwin, typename Derivedobj>
    IGL_INLINE void unproject(
      const Eigen::PlainObjectBase<Derivedwin> & win,
      Eigen::PlainObjectBase<Derivedobj> & obj);
    template <typename Derivedwin>
    IGL_INLINE Derivedwin unproject(
      const Eigen::PlainObjectBase<Derivedwin> & win);
  }
}


#ifndef IGL_STATIC_LIBRARY
#  include "unproject.cpp"
#endif

#endif


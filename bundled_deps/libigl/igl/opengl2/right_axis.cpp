// 
// 
#include "right_axis.h"
#include "gl.h"

IGL_INLINE void igl::opengl2::right_axis(double * x, double * y, double * z)
{
  double mv[16];
  glGetDoublev(GL_MODELVIEW_MATRIX, mv);
  igl::opengl2::right_axis(mv,x,y,z);
}

IGL_INLINE void igl::opengl2::right_axis(const double * mv,double * x, double * y, double * z)
{
  *x = -mv[0*4+0];
  *y = -mv[1*4+0];
  *z = -mv[2*4+0];
}


#ifdef IGL_STATIC_LIBRARY
// Explicit template instantiation
#endif

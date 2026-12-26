// 
// 
#ifndef IGL_OPENGL_GL_TYPE_SIZE_H
#define IGL_OPENGL_GL_TYPE_SIZE_H
#include "../igl_inline.h"
#include "gl.h"

namespace igl
{
  namespace opengl
  {
    // Return the number of bytes for a given OpenGL type // Inputs:
    //   type  enum value of opengl type
    // Returns size in bytes of type
    IGL_INLINE int gl_type_size(const GLenum type);
  }
}

#ifndef IGL_STATIC_LIBRARY
#  include "gl_type_size.cpp"
#endif

#endif

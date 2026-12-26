// 
// 
#ifndef IGL_OPENGL_UNIFORM_TYPE_TO_STRING_H
#define IGL_OPENGL_UNIFORM_TYPE_TO_STRING_H
#include "../igl_inline.h"
#include "gl.h"
#include <string>

namespace igl
{
  namespace opengl
  {
    // Convert a GL uniform variable type (say, returned from
    // glGetActiveUniform) and output a string naming that type
    // Inputs:
    //   type  enum for given type
    // Returns string name of that type
    IGL_INLINE std::string uniform_type_to_string(const GLenum type);
  }
}

#ifndef IGL_STATIC_LIBRARY
#  include "uniform_type_to_string.cpp"
#endif

#endif

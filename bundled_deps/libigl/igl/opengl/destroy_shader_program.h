// 
// 
#ifndef IGL_OPENGL_DESTROY_SHADER_PROGRAM_H
#define IGL_OPENGL_DESTROY_SHADER_PROGRAM_H
#include "../igl_inline.h"
#include "gl.h"

namespace igl
{
  namespace opengl
  {
    // Properly destroy a shader program. Detach and delete each of its shaders
    // and delete it
    // Inputs:
    //   id  index id of created shader, set to 0 on error
    // Returns true on success, false on error
    // 
    // Note: caller is responsible for making sure he doesn't foolishly continue
    // to use id as if it still contains a program
    // 
    // See also: create_shader_program
    IGL_INLINE bool destroy_shader_program(const GLuint id);
  }
}

#ifndef IGL_STATIC_LIBRARY
#  include "destroy_shader_program.cpp"
#endif

#endif

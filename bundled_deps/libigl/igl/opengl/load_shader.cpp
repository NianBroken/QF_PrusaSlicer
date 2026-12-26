// 
// 
#include "load_shader.h"

#include "print_shader_info_log.h"
#include <cstdio>
IGL_INLINE GLuint igl::opengl::load_shader(
  const std::string & src,const GLenum type)
{
  if(src.empty())
  {
    return (GLuint) 0;
  }

  GLuint s = glCreateShader(type);
  if(s == 0)
  {
    fprintf(stderr,"Error: load_shader() failed to create shader.\n");
    return 0;
  }
  // Pass shader source string
  const char *c = src.c_str();
  glShaderSource(s, 1, &c, NULL);
  glCompileShader(s);
  // Print info log (if any)
  igl::opengl::print_shader_info_log(s);
  return s;
}

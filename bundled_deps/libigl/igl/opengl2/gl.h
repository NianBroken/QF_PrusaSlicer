//
//
#ifndef IGL_OPENGL2_GL_H
#define IGL_OPENGL2_GL_H

#ifdef IGL_OPENGL_GL_H
#  error "igl/opengl/gl.h already included"
#endif

// Always use this:
//     #include "gl.h"
// Instead of:
//     #include <OpenGL/gl.h>
// or
//     #include <GL/gl.h>
//

// For now this includes glu, glew and glext (perhaps these should be
// separated)
#ifdef _WIN32
#    define NOMINMAX
#    include <Windows.h>
#    undef DrawText
#    undef NOMINMAX
#endif

#ifndef __APPLE__
#  define GLEW_STATIC
#  include <GL/glew.h>
#endif

#ifdef __APPLE__
#  include <OpenGL/gl.h>
#  define __gl_h_ /* Prevent inclusion of the old gl.h */
#else
#  include <GL/gl.h>
#endif

#endif

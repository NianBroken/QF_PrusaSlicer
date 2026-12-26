// 
// 
#ifndef IGL_OPENGL_GLEXT_H
#define IGL_OPENGL_GLEXT_H

#ifdef IGL_OPENGL2_GLEXT_H
#  error "igl/opengl2/glext.h already included"
#endif

// Always use this:
//     #include "gl.h"
// Instead of:
//     #include <OpenGL/glext.h>
// or 
//     #include <GL/glext.h>
//

#ifdef __APPLE__
#  include <OpenGL/glext.h>
#elif _WIN32
// do nothing(?)
#else 
#  include <GL/glext.h>
#endif

#endif


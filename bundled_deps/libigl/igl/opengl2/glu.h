// 
// 
#ifndef IGL_OPENGL2_GLU_H
#define IGL_OPENGL2_GLU_H

#ifdef IGL_OPENGL_GLU_H
#  error "igl/opengl/glu.h already included"
#endif

// Always use this:
//     #include "glu.h"
// Instead of:
//     #include <OpenGL/glu.h>
// or 
//     #include <GL/glu.h>
//

#ifdef __APPLE__
#  include <OpenGL/glu.h>
#else
#  include <GL/glu.h>
#endif

#endif


// 
// 
#ifndef IGL_OPENGL2_DRAW_BEACH_BALL_H
#define IGL_OPENGL2_DRAW_BEACH_BALL_H
#include "../igl_inline.h"

namespace igl
{
  namespace opengl2
  {
    // Draw a beach ball icon/glyph (from AntTweakBar) at the current origin
    // according to the current orientation: ball has radius 0.75 and axis have
    // length 1.15
    IGL_INLINE void draw_beach_ball();
  }
}

#ifndef IGL_STATIC_LIBRARY
#  include "draw_beach_ball.cpp"
#endif

#endif

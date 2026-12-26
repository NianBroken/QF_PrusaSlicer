// 
// 
#ifndef IGL_MATLAB_MEXERRMSGTXT_H
#define IGL_MATLAB_MEXERRMSGTXT_H
#include "../igl_inline.h"
// Overload mexErrMsgTxt to check an assertion then print text only if
// assertion fails
#include "mex.h"
namespace igl
{
  namespace matlab
  {
    // Wrapper for mexErrMsgTxt that only calls error if test fails
    IGL_INLINE void mexErrMsgTxt(bool test, const char * message);
  }
}
#ifndef IGL_STATIC_LIBRARY
#  include "mexErrMsgTxt.cpp"
#endif
#endif

// 
// 
#include "mexErrMsgTxt.h"

IGL_INLINE void igl::matlab::mexErrMsgTxt(bool assertion, const char * text)
{
  if(!assertion)
  {
    ::mexErrMsgTxt(text);
  }
}


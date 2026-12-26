// 
// 
#ifndef IGL_PATH_TO_EXECUTABLE_H
#define IGL_PATH_TO_EXECUTABLE_H
#include "igl_inline.h"
#include <string>
namespace igl
{
  // Return the path of the current executable.
  // Note: Tested for Mac OS X
  IGL_INLINE std::string path_to_executable();
}
#ifndef IGL_STATIC_LIBRARY
#  include "path_to_executable.cpp"
#endif
#endif 

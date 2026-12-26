// 
// 
#include "get_seconds.h"
#include <chrono>
IGL_INLINE double igl::get_seconds()
{
  return 
    std::chrono::duration<double>(
      std::chrono::system_clock::now().time_since_epoch()).count();
}

// 
// 
#include "file_exists.h"

#include <sys/stat.h>

IGL_INLINE bool igl::file_exists(const std::string filename)
{
  struct stat status;
  return (stat(filename.c_str(),&status)==0);
}

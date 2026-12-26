// 
// 
#ifndef IGL_COPYLEFT_CGAL_STRING_TO_MESH_BOOLEAN_H
#define IGL_COPYLEFT_CGAL_STRING_TO_MESH_BOOLEAN_H

#include "../../igl_inline.h"
#include "../../MeshBooleanType.h"
#include <string>

namespace igl
{
  namespace copyleft
  {
    namespace cgal
    {
      // Convert string to boolean type
      //
      //  Inputs:
      //    s  string identifying type, one of the following:
      //      "union","intersect","minus","xor","resolve"
      //  Outputs:
      //    type  type of boolean operation
      // Returns true only on success
      //     
      IGL_INLINE bool string_to_mesh_boolean_type(
        const std::string & s,
        MeshBooleanType & type);
      // Returns type without error handling
      IGL_INLINE MeshBooleanType string_to_mesh_boolean_type(
        const std::string & s);
    }
  }
}

#ifndef IGL_STATIC_LIBRARY
#  include "string_to_mesh_boolean_type.cpp"
#endif

#endif

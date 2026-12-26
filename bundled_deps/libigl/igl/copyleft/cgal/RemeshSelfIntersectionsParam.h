// 
// 
#ifndef IGL_COPYLEFT_CGAL_REMESH_SELF_INTERSECTIONS_PARAM_H
#define IGL_COPYLEFT_CGAL_REMESH_SELF_INTERSECTIONS_PARAM_H

namespace igl
{
  namespace copyleft
  {
    namespace cgal
    {
      // Optional Parameters
      //   DetectOnly  Only compute IF, leave VV and FF alone
      struct RemeshSelfIntersectionsParam
      {
        bool detect_only;
        bool first_only;
        bool stitch_all;
        inline RemeshSelfIntersectionsParam(
          bool _detect_only=false, 
          bool _first_only=false,
          bool _stitch_all=false):
          detect_only(_detect_only),
          first_only(_first_only),
          stitch_all(_stitch_all){};
      };
    }
  }
}

#endif

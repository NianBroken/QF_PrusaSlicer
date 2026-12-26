// 
//               2014 Christian Schüller <schuellchr@gmail.com> 
//
#ifndef IGL_HIT_H
#define IGL_HIT_H

namespace igl
{
  // Reimplementation of the embree::Hit struct from embree1.0
  // 
  // TODO: template on floating point type
  struct Hit
  {
    int id; // primitive id
    int gid; // geometry id
    float u,v; // barycentric coordinates
    float t; // distance = direction*t to intersection
  };
}
#endif 

#ifndef CORNER_H
#define CORNER_H

#include <iostream>

struct Corner {
  Corner() { x=0; y=0; };
  Corner(float x0, float y0) { x=x0; y=y0; };
  friend std::ostream& operator << ( std::ostream& os, Corner& point ) {
    os << " {" << point.x << ", " << point.y << "} ";
    return os;
  };
  float x,y;
};


#endif


#ifndef POINT3D_H
#define POINT3D_H

#include <iostream>
#include <cmath>

struct Point3D {
  float x,y,z;
  
  Point3D();
  Point3D(float, float, float);
  Point3D& operator=(const Point3D &w);
  Point3D& operator=(const int &w);
  Point3D& operator+(const Point3D &w);
  Point3D& operator-(const Point3D &w);
  Point3D& operator*(const Point3D &w);
  Point3D& operator/(const Point3D &w);

  Point3D& operator+(float w);
  Point3D& operator-(float w);
  Point3D& operator*(float w);
  Point3D& operator/(float w);

  float dist(const Point3D &w);
};

inline bool operator==(Point3D x, Point3D y) {
  //return (memcmp(&x, &y, sizeof(x)) == 0);
  return (x.x == y.x && x.y == y.y && x.z == y.z);
}

inline bool operator<(Point3D x, Point3D y) { //This comparison works with spherical coordinates
  if (x.z < y.z) return true; //The radius
  if (x.y < y.y) return true; //The theta angle
  if (x.x < y.x) return true; //The phi angle
  return false;
}

inline bool operator>(Point3D x, Point3D y) { //This comparison works with spherical coordinates
  return !(x<y || x==y);
}

std::ostream& operator<<(std::ostream& out, Point3D w);

#endif

#include "point3d.h"

Point3D::Point3D() {
  x = -1; y = -1; z = -1;
}

Point3D::Point3D(float a, float b, float c) {
  x = a; y = b; z = c;
}

Point3D& Point3D::operator=(const Point3D &w) {
  x = w.x;
  y = w.y;
  z = w.z;
  return (*this);
}

Point3D& Point3D::operator=(const int &w) {
  x = w;
  y = w;
  z = w;
  return (*this);
}

Point3D& Point3D::operator+(const Point3D &w) {
  Point3D *result = new Point3D;
  result->x = x + w.x;
  result->y = y + w.y;
  result->z = z + w.z;
  return (*result);
}

Point3D& Point3D::operator-(const Point3D &w) {
  Point3D *result = new Point3D;
  result->x = x - w.x;
  result->y = y - w.y;
  result->z = z - w.z;
  return (*result);
}

Point3D& Point3D::operator*(const Point3D &w) {
  Point3D *result = new Point3D;
  result->x = x * w.x;
  result->y = y * w.y;
  result->z = z * w.z;
  return (*result);
}

Point3D& Point3D::operator/(const Point3D &w) {
  Point3D *result = new Point3D;
  result->x = x / w.x;
  result->y = y / w.y;
  result->z = z / w.z;
  return (*result);
}

Point3D& Point3D::operator+(float w) {
  Point3D *result = new Point3D;
  result->x = x + w;
  result->y = y + w; 
  result->z = z + w;
  return (*result);
}

Point3D& Point3D::operator-(float w) {
  Point3D *result = new Point3D;
  result->x = x - w;
  result->y = y - w;
  result->z = z - w;
  return (*result);
}

Point3D& Point3D::operator*(float w) {
  Point3D *result = new Point3D;
  result->x = x * w;
  result->y = y * w;
  result->z = z * w;
  return (*result);
}

Point3D& Point3D::operator/(float w) {
  Point3D *result = new Point3D;
  result->x = x / w;
  result->y = y / w;
  result->z = z / w;
  return (*result);
}

float Point3D::dist(const Point3D &w){
  Point3D dif;
  dif.x= x - w.x;
  dif.y= y - w.y;
  dif.z= z - w.z;
  return(std::sqrt(dif.x*dif.x + dif.y*dif.y + dif.z*dif.z));
}

std::ostream& operator<<(std::ostream& out, Point3D w) {
  out << "(" << w.x << ", " << w.y << ", " << w.z << ")";  
  return out;
}


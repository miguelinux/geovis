#ifndef VECTCALC_H
#define VECTCALC_H

#include <iostream>

#ifndef INFINITY 

#define INFINITY 100000000;

#endif

namespace VectCalc {
  
  // Holds a plane equation of the form Ax + By + Cz + D = 0
  typedef struct Plane3D {
    float A, B, C, D;
  };
  
  // A general vector/point in 3D.
  typedef struct Vector3D {
    float Vx, Vy, Vz;
  };
  
  typedef struct Line3D {
    Vector3D dir, startp;    
  };
  
  float magnitude(Vector3D A);
  Vector3D normalize(Vector3D A);
  Vector3D crossProduct(Vector3D A, Vector3D B);
  float dotProduct(Vector3D A, Vector3D B);
  Vector3D calcVectorToFrom(Vector3D To, Vector3D From);
  Plane3D calcPlaneEq(Vector3D normalVector, Vector3D point);
  Plane3D calcPlaneEq(Vector3D p1, Vector3D p2, Vector3D p3);  
  Line3D calcLine(Vector3D p1, Vector3D p2);
  
  // Distance functions
  float distancePointPoint(Vector3D p1, Vector3D p2);
  float distancePointPlane(Vector3D point, Plane3D plane);
  float distancePointLine(Vector3D point, Line3D line);
  float distanceLineLine(Line3D l1, Line3D l2);
  // float distanceLinePlane (useful only if the line runs parallel to the plane)
  // If a line is parallel to a plane, then the distance from the line to the plane is the
  // distance of any point on the line to the plane
  
  // float distancePlanePlane (useful only if both planes are parallel)
  // If both planes are parallel, then their distance is simply the difference between their D's.
  // To calculate this, both planes must be multiplied by some constant such that their A's,B's and C's
  // are equal, then, the difference between their D's is the distance between them.  
  
  std::ostream &operator<<(std::ostream &os, Vector3D &v);
  std::ostream &operator<<(std::ostream &os, Plane3D &p);
}

#endif

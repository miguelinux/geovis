#include <math.h>
#include <iostream>
#include "VectCalc.h"

namespace VectCalc {  
  Vector3D crossProduct(Vector3D A, Vector3D B) { 
    Vector3D result;
    result.Vx = A.Vy * B.Vz - A.Vz * B.Vy;
    result.Vy = A.Vz * B.Vx - A.Vx * B.Vz;
    result.Vz = A.Vx * B.Vy - A.Vy * B.Vx;
    return result;
  }
  
  float dotProduct(Vector3D A, Vector3D B) {
    return A.Vx * B.Vx + A.Vy * B.Vy + A.Vz * B.Vz;
  }
  
  float magnitude(Vector3D A) {
    return sqrt(A.Vx*A.Vx + A.Vy*A.Vy + A.Vz*A.Vz);
  }
  
  Vector3D normalize(Vector3D A) {
    float Mag = magnitude(A);
    if (Mag == 0) return A;
    
    Vector3D result;
    result.Vx = A.Vx / Mag;
    result.Vy = A.Vy / Mag;
    result.Vz = A.Vz / Mag;
    return result;
  }
  
  Vector3D calcVectorToFrom(Vector3D To, Vector3D From) {
    Vector3D result;
    result.Vx = To.Vx - From.Vx;
    result.Vy = To.Vy - From.Vy;
    result.Vz = To.Vz - From.Vz;
    return result;
  }
  
  Plane3D calcPlaneEq(Vector3D normalVector, Vector3D point) {
    Plane3D result;
    result.A = normalVector.Vx;
    result.B = normalVector.Vy;
    result.C = normalVector.Vz;
    result.D = - normalVector.Vx * point.Vx - normalVector.Vy * point.Vy - normalVector.Vz * point.Vz;
    return result;
  }
  
  Plane3D calcPlaneEq(Vector3D p1, Vector3D p2, Vector3D p3) {
    Plane3D result;
    // Calculate two vectors lying on the plane
    Vector3D v1 = calcVectorToFrom( p1, p2 );
    Vector3D v2 = calcVectorToFrom( p1, p3 );
    // Get a normal to the plane
    Vector3D normal = crossProduct( v1, v2 );
    return calcPlaneEq( normal, p3 );
    return result;
  }
  
  Line3D calcLine(Vector3D p1, Vector3D p2) {
    Line3D line;
    line.startp = p1;
    line.dir.Vx = p2.Vx - p1.Vx;
    line.dir.Vy = p2.Vy - p1.Vy;
    line.dir.Vz = p2.Vz - p1.Vz;
    return line;
  }
  
  float distancePointPoint(Vector3D p1, Vector3D p2) {
    float dx = p1.Vx - p2.Vx;
    float dy = p1.Vy - p2.Vy;
    float dz = p1.Vz - p2.Vz;
    return sqrt(dx*dx + dy*dy + dz*dz);
  }
  
  float distancePointPlane(Vector3D point, Plane3D plane) {
    float mag = sqrt( plane.A*plane.A + plane.B*plane.B + plane.C*plane.C );
    if (mag == 0) return INFINITY;
    return fabs( plane.A*point.Vx + plane.B*point.Vy + plane.C*point.Vz + plane.D ) / mag;
  }
  
  float distancePointLine(Vector3D point, Line3D line) {
    Vector3D t = calcVectorToFrom( point, line.startp );
    Vector3D cross = crossProduct( line.dir, t );
    float mag = magnitude( line.dir );
    if (mag == 0) return INFINITY;
	return magnitude( cross ) / mag;
  }
  
  float distanceLineLine(Line3D l1, Line3D l2) {
    Vector3D cross = crossProduct(l1.dir, l2.dir);
    float magcross = magnitude( cross );
    if (magcross == 0) {
      // Special case: parallel lines, Make dir1 unitary
      /*
      Vector3D v1 = normalize( l1.dir );
      // Calc vector from startp1 to startp2
      Vector3D v = calcVectorToFrom( l2.startp, l1.startp );
      // Return magnitude of cross product
      return magnitude( crossProduct(v, v1) );
      */
      // Special case: parallel lines, return the distance from any point in one line to the
      // other line
      return distancePointLine( l1.startp, l2 );
    };
    
    Vector3D t = calcVectorToFrom( l2.startp, l1.startp );  
    return fabs( dotProduct( t, cross ) )/ magcross;
  }
 
  std::ostream &operator<<(std::ostream &os, Vector3D &v) {
    os << "[" << v.Vx << ", " << v.Vy << ", " << v.Vz << "]";
    return os;
  }
  
  std::ostream &operator<<(std::ostream &os, Plane3D &p) {
    os << p.A << "x ";
    if (p.B >= 0) std::cout << "+ ";
    std::cout << p.B << "y ";
    if (p.C >= 0) std::cout << "+ ";
    std::cout << p.C << "z ";
    if (p.D >= 0) std::cout << "+ ";
    std::cout << p.D << " = 0";
    return os;
  }
}

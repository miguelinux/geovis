#include "Constants.h"
#include "FloodFill3D.h"
#include "point3d.h"
#include <math.h>
#include <iostream>

/*
Point3D::Point3D() { 
  x = -1; y = -1; z = -1;
}

Point3D::Point3D(float a, float b, float c) {
  x = a; y = b; z = c;
}
*/

FloodFill3D::FloodFill3D(int w, int h) {
  Width = w;
  Height = h;
  PointMatrix = 0; 
  CosTolerance = (float )cos(30 * DEG2RAD);
  PlaneTolerance = 300.0f; RoundErr = 0.01f;
  InitMem();
}

FloodFill3D::~FloodFill3D() {
  FreeMem();
}

void FloodFill3D::InitMem() {
  int i;

  Normals = new Point3D *[Height];
  for (i = 0; i < Height; i++)
	Normals[i] = new Point3D[Width];
  ClearNormals();

  BoolMatrix = new bool *[Height];
  for (i = 0; i < Height; i++)
	BoolMatrix[i] = new bool[Width];
  ClearBoolMatrix();
  
  MarkMatrix = new bool *[Height];
  for (i = 0; i < Height; i++)
	MarkMatrix[i] = new bool[Width];
  ClearMarkMatrix();  
}

void FloodFill3D::FreeMem() {
  int i;

  for (i = 0; i < Height; i++)
	delete[] Normals[i];
  delete[] Normals;

  for (i = 0; i < Height; i++)
	delete[] BoolMatrix[i];
  delete[] BoolMatrix;

  for (i = 0; i < Height; i++)
	delete[] MarkMatrix[i];
  delete[] MarkMatrix;
}

void FloodFill3D::ClearNormals() {
  Point3D p;
  p.x = p.y = p.z = 0;

  for (int j = 0; j < Height; j++)
	for (int i = 0; i < Width; i++)
	  Normals[j][i] = p;
}

void FloodFill3D::SetPointMatrix(Point3D **p) {
  PointMatrix = p;
}

Point3D FloodFill3D::Normalize(Point3D p) {
  Point3D r = p;
  float V = (float )sqrt(r.x*r.x + r.y*r.y + r.z*r.z);
  if (V != 0) {
	r.x /= V;
	r.y /= V;
	r.z /= V;
  }
  return r;
}

void FloodFill3D::CalcNormals(int x1, int y1, int x2, int y2) {
  int x,y;
  Point3D p1, p2, p3, p4, p5, v1, v2, v3, v4, n1, n2, n3, n4, N;
  std::cerr << "Calculating Normals..." << std::endl;

  for (y = y1; y <= y2; y++)
	for (x = x1; x <= x2; x++) {
	  if (x-1 >= 0 && y-1 >= 0 && x + 1 < Width && y + 1 < Height) {
	    p5 = PointMatrix[y][x];
	    p1 = PointMatrix[y-1][x];
	    p2 = PointMatrix[y][x+1];
	    p3 = PointMatrix[y+1][x];
	    p4 = PointMatrix[y][x-1];
	    // p1 - v1 -> p2
	    // |
	    // v2
	    // |v
	    // p3
	  
	    if (p1.z > 0 && p2.z > 0 && p3.z > 0) {
		  v1.x = p1.x - p5.x;
		  v1.y = p1.y - p5.y;
		  v1.z = p1.z - p5.z;

		  v2.x = p2.x - p5.x;
		  v2.y = p2.y - p5.y;
		  v2.z = p2.z - p5.z;

		  v3.x = p3.x - p5.x;
		  v3.y = p3.y - p5.y;
		  v3.z = p3.z - p5.z;

		  v4.x = p4.x - p5.x;
		  v4.y = p4.y - p5.y;
		  v4.z = p4.z - p5.z;
		  // Wedge product
		  // v2x v2y v2z
		  // v1x v1y v1z		  
		  n1.x = v1.z * v2.y - v1.y * v2.z;
		  n1.y = v1.x * v2.z - v1.z * v2.x;
		  n1.z = v1.y * v2.x - v1.x * v2.y;

		  n2.x = v4.z * v1.y - v4.y * v1.z;
		  n2.y = v4.x * v1.z - v4.z * v1.x;
		  n2.z = v4.y * v1.x - v4.x * v1.y;

		  n3.x = v3.z * v4.y - v3.y * v4.z;
		  n3.y = v3.x * v4.z - v3.z * v4.x;
		  n3.z = v3.y * v4.x - v3.x * v4.y;

		  n4.x = v2.z * v3.y - v2.y * v3.z;
		  n4.y = v2.x * v3.z - v2.z * v3.x;
		  n4.z = v2.y * v3.x - v2.x * v3.y;

		  N.x = n1.x + n2.x + n3.x + n4.x;
		  N.y = n1.y + n2.y + n3.y + n4.y;
		  N.z = n1.z + n2.z + n3.z + n4.z;
		  N = Normalize(N);
		  Normals[y][x] = N;
		}
	  } // if x + 1 && y + 1
	}
}

bool FloodFill3D::NullNormal(int x, int y) {
  Point3D N = Normals[y][x];
  return (N.x == 0 && N.y == 0 && N.z == 0);
}

void FloodFill3D::ClearBoolMatrix() {
  for (int j = 0; j < Height; j++)
	for (int i = 0; i < Width; i++)
	  BoolMatrix[j][i] = false;
}

void FloodFill3D::ClearMarkMatrix() {
  for (int j = 0; j < Height; j++)
	for (int i = 0; i < Width; i++)
	  MarkMatrix[j][i] = false;
}

void FloodFill3D::SetFloodTolerance(float cosT) {
  CosTolerance = cosT;
}

void FloodFill3D::SetPlaneTolerance(float PT) {
  PlaneTolerance = (float )fabs(PT);
}

void FloodFill3D::FloodInner(int x, int y) {
 // Stop conditions
 if (x < 0 || x >= Width || y < 0 || y >= Height || NullNormal(x,y)) return;
 if (BoolMatrix[y][x]) return;
 int i, imin, imax;
 Point3D N, P;
 float cosang;
 bool filling;
 
 // Test current pixel
/* N = Normals[y][x];
 P = PointMatrix[y][x];
 cosang = AvgNormal.x*N.x + AvgNormal.y*N.y + AvgNormal.z*N.z;
 if (cosang < CosTolerance ){//||
     //fabs(A * P.x + B * P.y + C * P.z + D) > PlaneTolerance) {
   return;
 }*/
 
 // Flood to the left
 i = x; filling = true;
 do {
	N = Normals[y][i]; BoolMatrix[y][i] = true;
	P = PointMatrix[y][i];
	cosang = AvgNormal.x*N.x + AvgNormal.y*N.y + AvgNormal.z*N.z;
	if (cosang > CosTolerance){ //&&
	    //fabs(A * P.x + B * P.y + C * P.z + D) < PlaneTolerance) { 
	  MarkMatrix[y][i] = true;
	  AvgNormal.x += N.x;
	  AvgNormal.y += N.y;
	  AvgNormal.z += N.z;
	  AvgNormal = Normalize(AvgNormal);
	  // Recalc avg point
	  AvgPoint.x = (AvgPoint.x + P.x) / 2.0f;
	  AvgPoint.y = (AvgPoint.y + P.y) / 2.0f;
	  AvgPoint.z = (AvgPoint.z + P.z) / 2.0f;
	  // Recalc plane eq
	  A = AvgNormal.x;
	  B = AvgNormal.y;
	  C = AvgNormal.z;
	  D = -(A*AvgPoint.x + B*AvgPoint.y + C*AvgPoint.z);
	} else
	  filling = false;
	
	i--;
 }	while (i >= 0 && filling && !NullNormal(i,y));
 imin = i + 1;

 // Flood to the right
 i = x + 1; filling = true;
 while (i < Width && filling && !NullNormal(i,y)) {
	N = Normals[y][i]; BoolMatrix[y][i] = true;
	P = PointMatrix[y][i];
	cosang = AvgNormal.x*N.x + AvgNormal.y*N.y + AvgNormal.z*N.z;
	if (cosang > CosTolerance ){//&&
	   //fabs(A * P.x + B * P.y + C * P.z + D) < PlaneTolerance) { 
	  MarkMatrix[y][i] = true;
	  AvgNormal.x += N.x;
	  AvgNormal.y += N.y;
	  AvgNormal.z += N.z;	
	  AvgNormal = Normalize(AvgNormal);	  
	  // Recalc avg point
	  AvgPoint.x = (AvgPoint.x + P.x) / 2.0f;
	  AvgPoint.y = (AvgPoint.y + P.y) / 2.0f;
	  AvgPoint.z = (AvgPoint.z + P.z) / 2.0f;
	  // Recalc plane eq
	  A = AvgNormal.x;
	  B = AvgNormal.y;
	  C = AvgNormal.z;
	  D = -(A*AvgPoint.x + B*AvgPoint.y + C*AvgPoint.z);
	} else
	  filling = false;		
	i++;
 }
 imax = i - 1;

 FloodInner(imin, y-1);
 FloodInner(x, y-1);
 FloodInner(imax, y-1);

 FloodInner(imin, y+1);
 FloodInner(x, y+1);
 FloodInner(imax, y+1);
}

void FloodFill3D::Flood(int x, int y) {
 if (x < 0 || x >= Width || y < 0 || y >= Height || NullNormal(x,y)) return;
 if (BoolMatrix[y][x]) return;
 
 AvgNormal = Normals[y][x];
 AvgPoint = PointMatrix[y][x];
 
 A = AvgNormal.x;
 B = AvgNormal.y;
 C = AvgNormal.z;
 D = - (A*AvgPoint.x + B*AvgPoint.y + C*AvgPoint.z);
 
 FloodInner(x,y);
}

void FloodFill3D::SetCube(float x1, float y1, float z1, float x2, float y2, float z2) {
  CubeX1 = x1;
  CubeY1 = y1;
  CubeZ1 = z1;
  
  CubeX2 = x2;
  CubeY2 = y2;
  CubeZ2 = z2;
}

bool FloodFill3D::InsideCurrentCube(float x, float y, float z) {
  return (x >= CubeX1 && y >= CubeY1 && z >= CubeZ1 &&
  		x <= CubeX2 && y <= CubeY2 && z <= CubeZ2);
}

bool FloodFill3D::InsideCurrentCube(Point3D p) {
  return (p.x >= CubeX1 - RoundErr && 
          p.y >= CubeY1 - RoundErr && 
          p.z >= CubeZ1 - RoundErr &&
  		p.x <= CubeX2 + RoundErr && 
  		p.y <= CubeY2 + RoundErr && 
  		p.z <= CubeZ2 + RoundErr);
}


int FloodFill3D::Sign(float x) { if (fabs(x) < 0.001) return 0; else if (x > 0) return 1; else return -1; }

// Rearranges the current polygon calculated by the marching cubes so that it can be
// easily displayed in OpenGL using the GL_TRIANGLE_FAN option
void FloodFill3D::BuildPolygon() {
 int i,j,k, lastselected, NewIdx, sign, lastsign;
 bool Used[12], Found, Change;
 Point3D N[12], Normal, v, a, b;
 float EqA = A, EqB = B, EqC = C, NewD;

 // Clear values
 for (i = 0; i < 12; i++) Used[i] = false;

 // 1. Select a E L, L := L - {a}, N = {a}
 a = N[0] = Inters[0]; Used[0] = true; NewIdx = 1; 
 lastselected = 0;

  for (k = 0; k < TotalInters - 1; k++) {
   // 2. Select b E L such that:
   // (a - b) cross n - (a - b) . xi has the same sign for every xi E L - {y}
   i = 0; Found = false;
   while (i < TotalInters && !Found) {
     if (!Used[i]) {
	   // a = Inters[2]; i = 3;
       b = Inters[i];
       // Calc the vector for the current edge.
       v.x = a.x - b.x;
       v.y = a.y - b.y;
       v.z = a.z - b.z;
       // Calc the cross product between v and the Normal to the plane
       Normal.x = EqC * v.y - EqB * v.z;
       Normal.y = EqA * v.z - EqC * v.x;
       Normal.z = EqB * v.x - EqA * v.y;
	   Normal = Normalize(Normal);
       // Calc the new plane equation NormalX(x) + NormalY(y) + NormalZ(z) + NewD = 0;
       NewD = -(Normal.x * a.x + Normal.y * a.y + Normal.z * a.z);   
	   //DrawPlaneEq( Normal.x, Normal.y, Normal.z, NewD );
	 
	   // Plug all remaining points in the new plane eq and see if there is a change in sign	 
	   lastsign = 0; Change = false;
	   for (j = 0; j < TotalInters && !Change; j++) 
		 if (j != i && j != lastselected) {
	       sign = Sign( Normal.x * Inters[j].x +
			 		    Normal.y * Inters[j].y +
					    Normal.z * Inters[j].z + NewD );
		   if (sign != 0) {
		     if (lastsign == 0) lastsign = sign;
		     else if (lastsign != sign) Change = true;
		   }
		 } // if

	   // Was there a change in sign?
	   if (!Change) {
	     // Mark current point as used and add it to the N array...
	     Found = true; N[ NewIdx++ ] = b; Used[i] = true;
		 a = b; lastselected = i; 
	   }	   
	 } // !Used
     i++;
   } // while
 
 } // for k

 // Overwrite the polygon with the new arrangement
 for (i = 0; i < TotalInters; i++) Inters[i] = N[i];
}

void FloodFill3D::FloodInCubeInner(int x, int y) {
 // Stop conditions
 if (x < 0 || x >= Width || y < 0 || y >= Height || NullNormal(x,y)) return;
 if (BoolMatrix[y][x]) return;
 
 int i, imin, imax;
 Point3D N, P;
 float cosang;
 bool filling;
 
 // Flood to the left
 i = x; filling = true;
 do {
	N = Normals[y][i]; BoolMatrix[y][i] = true;
	P = PointMatrix[y][i];
	cosang = AvgNormal.x*N.x + AvgNormal.y*N.y + AvgNormal.z*N.z;
	if (cosang > CosTolerance && InsideCurrentCube(P)) { //&&
	  MarkMatrix[y][i] = true;
	  AvgNormal.x += N.x;
	  AvgNormal.y += N.y;
	  AvgNormal.z += N.z;
	  AvgNormal = Normalize(AvgNormal);
	  // Recalc avg point
	  AvgPoint.x = (AvgPoint.x + P.x) / 2.0f;
	  AvgPoint.y = (AvgPoint.y + P.y) / 2.0f;
	  AvgPoint.z = (AvgPoint.z + P.z) / 2.0f;
	  // Recalc plane eq
	  A = AvgNormal.x;
	  B = AvgNormal.y;
	  C = AvgNormal.z;
	  D = -(A*AvgPoint.x + B*AvgPoint.y + C*AvgPoint.z);
	} else
	  filling = false;	
	i--;
 }	while (i >= 0 && filling && !NullNormal(i,y));
 imin = i + 1;

 // Flood to the right
 i = x + 1; filling = true;
 while (i < Width && filling && !NullNormal(i,y)) {
	N = Normals[y][i]; BoolMatrix[y][i] = true;
	P = PointMatrix[y][i];
	cosang = AvgNormal.x*N.x + AvgNormal.y*N.y + AvgNormal.z*N.z;
	if (cosang > CosTolerance && InsideCurrentCube(P)) {//&&
	  MarkMatrix[y][i] = true;
	  AvgNormal.x += N.x;
	  AvgNormal.y += N.y;
	  AvgNormal.z += N.z;	
	  AvgNormal = Normalize(AvgNormal);	  
	  // Recalc avg point
	  AvgPoint.x = (AvgPoint.x + P.x) / 2.0f;
	  AvgPoint.y = (AvgPoint.y + P.y) / 2.0f;
	  AvgPoint.z = (AvgPoint.z + P.z) / 2.0f;
	  // Recalc plane eq
	  A = AvgNormal.x;
	  B = AvgNormal.y;
	  C = AvgNormal.z;
	  D = -(A*AvgPoint.x + B*AvgPoint.y + C*AvgPoint.z);
	} else
	  filling = false;		
	i++;
 }
 imax = i - 1;

 FloodInCubeInner(imin, y-1);
 FloodInCubeInner(x, y-1);
 FloodInCubeInner(imax, y-1);

 FloodInCubeInner(imin, y+1);
 FloodInCubeInner(x, y+1);
 FloodInCubeInner(imax, y+1);
}

void FloodFill3D::CalcIntersWithCube() { 
 // Find the intersections with the current cube
 TotalInters = 0;
 // I1
 if (C != 0) {
   Inters[TotalInters].x = CubeX1;
   Inters[TotalInters].y = CubeY1;
   Inters[TotalInters].z = -(A * CubeX1 + B * CubeY1 + D) / C;
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }

 // I2 
 if (A != 0) {
   Inters[TotalInters].x = -(B * CubeY1 + C * CubeZ1 + D) / A;
   Inters[TotalInters].y = CubeY1;
   Inters[TotalInters].z = CubeZ1;
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
 
 // I3
 if (C != 0) {
   Inters[TotalInters].x = CubeX2;
   Inters[TotalInters].y = CubeY1;
   Inters[TotalInters].z = -(A * CubeX2 + B * CubeY1 + D) / C;
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
 
 // I4
 if (A != 0) {
   Inters[TotalInters].x = -(B * CubeY1 + C * CubeZ2 + D) / A;
   Inters[TotalInters].y = CubeY1;
   Inters[TotalInters].z = CubeZ2;
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
 
 // I5
 if (C != 0) {
   Inters[TotalInters].x = CubeX1; 
   Inters[TotalInters].y = CubeY2; 
   Inters[TotalInters].z = -(A * CubeX1 + B * CubeY2 + D) / C;
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
 
 // I6
 if (A != 0) {
   Inters[TotalInters].x = -(B * CubeY2 + C * CubeZ1 + D) / A;
   Inters[TotalInters].y = CubeY2;
   Inters[TotalInters].z = CubeZ1;
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
 
 // I7
 if (C != 0) {
   Inters[TotalInters].x = CubeX2; 
   Inters[TotalInters].y = CubeY2;
   Inters[TotalInters].z = -(A * CubeX2 + B * CubeY2 + D) / C;
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
 
 // I8
 if (A != 0) {
   Inters[TotalInters].x = -(B * CubeY2 + C * CubeZ2 + D) / A; 
   Inters[TotalInters].y = CubeY2;
   Inters[TotalInters].z = CubeZ2; 
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
 
 // I9
 if (B != 0) {
   Inters[TotalInters].x = CubeX1;
   Inters[TotalInters].y = -(A * CubeX1 + C * CubeZ2 + D) / B; 
   Inters[TotalInters].z = CubeZ2; 
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
 
 // I10
 if (B != 0) {
   Inters[TotalInters].x = CubeX1;
   Inters[TotalInters].y = -(A * CubeX1 + C * CubeZ1 + D) / B; 
   Inters[TotalInters].z = CubeZ1; 
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
 
 // I11
 if (B != 0) {
   Inters[TotalInters].x = CubeX2;
   Inters[TotalInters].y = -(A * CubeX2 + C * CubeZ2 + D) / B; 
   Inters[TotalInters].z = CubeZ2; 
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
 
 // I12
 if (B != 0) {
   Inters[TotalInters].x = CubeX2;
   Inters[TotalInters].y = -(A * CubeX2 + C * CubeZ1 + D) / B; 
   Inters[TotalInters].z = CubeZ1; 
   if (InsideCurrentCube(Inters[TotalInters])) TotalInters++;
 }
}

void FloodFill3D::FloodInCube(int x, int y) {
 TotalInters = 0;
 if (x < 0 || x >= Width || y < 0 || y >= Height || NullNormal(x,y)) return;
 if (BoolMatrix[y][x]) return; 
 AvgNormal = Normals[y][x];
 AvgPoint = PointMatrix[y][x];
 
 // Calc first plane equation
 A = AvgNormal.x;
 B = AvgNormal.y;
 C = AvgNormal.z;
 D = - (A*AvgPoint.x + B*AvgPoint.y + C*AvgPoint.z);
 // Flood
 FloodInCubeInner(x,y);
 
 CalcIntersWithCube();
 BuildPolygon(); 
}

// Floods the cube starting at pixel (fx,fy) with limits (x1,y1)-(x2,y2)
void FloodFill3D::DoCube(int fx, int fy, int x1, int y1, int x2, int y2) {
  // Calculate the 3D limits for the given pixels
  float maxx = -1000000, maxy = -1000000, maxz = -1000000;
  float minx = 1000000, miny = 1000000, minz = 1000000;  
  int i, j;
  bool Found;
  Point3D p;
  
  Found = false;
  for (j = y1; j < y2; j++)
    for (i = x1; i < x2; i++) {
      p = PointMatrix[j][i];
      if (p.z > -1) {
        Found = true;
        if (p.x < minx) minx = p.x; else if (p.x > maxx) maxx = p.x;
        if (p.y < miny) miny = p.y; else if (p.y > maxy) maxy = p.y;
        if (p.z < minz) minz = p.z; else if (p.z > maxz) maxz = p.z;
      } // if
    }
    
  // Run the marching cubes algorithm only if there was at least one point found
  if (Found) {
    SetCube(minx,miny,minz, maxx,maxy,maxz);
    FloodInCube(fx, fy);
    // Add the polygon and its equation to the list...
    AddCurrentPolygon();
  }
}

// Finds a polygon inside the given cube. Takes the center of the cube as starting point for the flood fill
void FloodFill3D::DoCube(int x1, int y1, int x2, int y2) {
  DoCube((x1 + x2) / 2, (y1 + y2) / 2,
  		x1,y1, x2,y2);
}

void FloodFill3D::MarchingCubes(int x1, int y1, int x2, int y2, int NumCubes) {
  int x = x1, y = y1;
  int incx = (x2 - x1) / NumCubes;
  int incy = (y2 - y1) / NumCubes;
  ClearPolygons();
  ClearMarkMatrix();
  for (y = y1; y < y2; y += incy)
    for (x = x1; x < x2; x += incx) {
      ClearBoolMatrix();
      DoCube(x,y, x+incx, y+incy);
    }
}

void FloodFill3D::MarchingCubes(int x1, int y1, int incx, int incy, int NumX, int NumY) {
  int x,y, i,j;

  ClearPolygons();  
  ClearMarkMatrix();
  y = y1;
  for (j = 0; j < NumY; j++) {
    x = x1;
    for (i = 0; i < NumX; i++) {
      ClearBoolMatrix();
      DoCube(x,y, x+incx, y+incy);
      x += incx;
    }
    y += incy;
  } // for j
}

void FloodFill3D::ClearPolygons() {
  TotalPolygons = 0;
}

void FloodFill3D::AddPolygon(float EqA, float EqB, float EqC, float EqD, Point3D *Points, int NumPoints) {
  if (TotalPolygons >= MAX_POLYGONS) return;
  
  int i = TotalPolygons;
  Equations[i][0] = EqA;
  Equations[i][1] = EqB;
  Equations[i][2] = EqC;
  Equations[i][3] = EqD;
  
  for (register int j = 0; j < NumPoints; j++) 
    Polygons[i][j] = Points[j];
    
  TotalPoints[i] = NumPoints;
  
  TotalPolygons++;  
}

void FloodFill3D::AddCurrentPolygon() {
  if (TotalInters >= 3)
    AddPolygon(A, B, C, D, Inters, TotalInters);
}


#ifndef FLOODFILL3D_H
#define FLOODFILL3D_H

#include "point3d.h"

#define MAX_POLYGONS 1000

/*
struct Point3D {
  float x,y,z;

  Point3D();
  Point3D(float, float, float);
};
*/
class FloodFill3D {
  private:
    int Width, Height;
	float CosTolerance, PlaneTolerance;	
	
	void FloodInner(int x, int y);

  public:
	Point3D **PointMatrix, **Normals;
	Point3D AvgNormal, AvgPoint;
	bool **BoolMatrix, **MarkMatrix;
	float A,B,C,D; // Ax + By + Cz + D = 0
	Point3D Inters[12];
    int TotalInters;
    float CubeX1, CubeY1, CubeZ1, CubeX2, CubeY2, CubeZ2, RoundErr;
    float Equations[MAX_POLYGONS][4];	
	Point3D Polygons[MAX_POLYGONS][6];
	int TotalPoints[MAX_POLYGONS];
	int TotalPolygons;

    FloodFill3D(int w, int h);
	~FloodFill3D();

	void SetPointMatrix(Point3D **p);
	void InitMem();
	void FreeMem();
	void ClearNormals();
	void ClearBoolMatrix();
	void ClearMarkMatrix();
	void CalcNormals(int x1, int y1, int x2, int y2);
	Point3D Normalize(Point3D p);
	bool NullNormal(int x, int y);	
	void SetFloodTolerance(float cosT);
	void SetPlaneTolerance(float PT);
	
	void Flood(int x, int y);
	
	void SetCube(float x1, float y1, float z1, float x2, float y2, float z2);
	bool InsideCurrentCube(float x, float y, float z);
	bool InsideCurrentCube(Point3D p);
	
	int Sign(float x);
	void BuildPolygon();
	void CalcIntersWithCube();
	void FloodInCubeInner(int x, int y);
	void FloodInCube(int x, int y);
	
	void DoCube(int fx, int fy, int x1, int y1, int x2, int y2);
	void DoCube(int x1, int y1, int x2, int y2);	
	void MarchingCubes(int x1, int y1, int x2, int y2, int NumCubes);
	void MarchingCubes(int x1, int y1, int incx, int incy, int NumX, int NumY);
	
	void ClearPolygons();
	void AddPolygon(float EqA, float EqB, float EqC, float EqD, Point3D *Points, int NumPoints);
	void AddCurrentPolygon();
};

#endif


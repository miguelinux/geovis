#ifndef REPROJECTOR_H
#define REPROJECTOR_H

#include "TMatrix.h"
#include "G410.h"
#include "Corner.h"

// The camera matrices.
extern double PLeft[3][4], PRight[3][4];
			    
class ReProjector {
  private:
    Matrix<double> PR,PL, MLInv, MRInv, pR4, pL4, CL, CR;
    clifford CenterR, CenterL;
    int Width, Height; // The actual max width and height of the camera
    double XScaleFactor, YScaleFactor; // Scale correction applied to corners before triangulation
    
  public:
    ReProjector();
    ReProjector(int width, int height, Matrix<double> Left, Matrix<double> Right);
    ReProjector(int width, int height, double Left[3][4], double Right[3][4]);
    ~ReProjector();
    
    bool LoadFile(char *FileName);
    void SetWidth(int w);
    void SetHeight(int h);
    void SetLeftP(Matrix<double> X);
    void SetRightP(Matrix<double> X);
    void SetLeftP(double X[3][4]);
    void SetRightP(double X[3][4]);    
    Matrix<double> GetLeftP();
    Matrix<double> GetRightP();
    void Setup();
    void Setup(Matrix<double> Left, Matrix<double> Right);
    void Setup(double Left[3][4], double Right[3][4]);

    clifford RetroProjectL(Corner xc);
    clifford RetroProjectR(Corner xc);
    clifford Triangulate(Corner left, Corner right);
    
    // Line reprojection formuale
    clifford RetroProjectLineL(Corner c1, Corner c2);
    clifford RetroProjectLineR(Corner c1, Corner c2);
    clifford TriangulateLine(Corner L1c1, Corner L1c2, Corner L2c1, Corner L2c2);
    void TriangulateLineSegment(Corner L1c1, Corner L1c2, Corner L2c1, Corner L2c2, Point3D &p1, Point3D &p2);
    void TriangulateLineSegment(Corner L1c1, Corner L1c2, Corner L2c1, Corner L2c2, clifford &P, clifford &Q);
};

#endif

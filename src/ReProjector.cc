#include "ReProjector.h"

#include <string>

double PLeft[3][4] = { {6.655602e+02,  1.407811e+01,  6.504311e+02, 0.000000e+00 },
			   {-1.555205e+01, 6.683071e+02,  5.318019e+02, 0.000000e+00 },
			   {-1.807661e-02, -3.823614e-04, 1.000000e+00, 0.000000e+00 } };
			   
double PRight[3][4] = { {6.655602e+02,  1.407811e+01,  6.504312e+02, -5.980568e+04 },
			    {-1.555205e+01, 6.683071e+02,  5.318020e+02, 8.120321e-02 },
			    {-1.807661e-02, -3.823612e-04, 1.000000e+00, 2.022990e-02 } };		


ReProjector::ReProjector() {
  InitG410();
}

ReProjector::ReProjector(int width, int height, Matrix<double> Left, Matrix<double> Right) {
  InitG410();
  SetWidth( width ); SetHeight( height );
  Setup(Left, Right);
}

ReProjector::ReProjector(int width, int height, double Left[3][4], double Right[3][4]) {
  InitG410();
  SetWidth( width ); SetHeight( height );
  Setup(Left, Right);
}

ReProjector::~ReProjector() {}

bool ReProjector::LoadFile(char *FileName) {
  FILE *f = fopen(FileName, "rt");
  if (f == 0) return false;
  
  char buf[256];
  int W,H;
  float f0,f1,f2,f3;
  while (!feof(f)) {
    fscanf(f, "%s\n", buf);

    if (strcmp(buf,"[left") == 0) {
      fscanf(f, "%s\n", buf); // eat up "camera]"
      fscanf(f, "%s %d\n", buf, &W);
      std::cerr << "Width: " << W << std::endl;
      SetWidth(W);
      fscanf(f, "%s %d\n", buf, &H);
      std::cerr << "Height: " << H << std::endl;
      SetHeight(H);
      
      // Read the projection matrix
      do {
        fscanf(f, "%s\n", buf);
      } while (strcmp(buf, "proj") != 0);
      // Read the matrix
      fscanf(f, "%f %f %f %f\n", &f0, &f1, &f2, &f3);
      PLeft[0][0] = f0; PLeft[0][1] = f1; PLeft[0][2] = f2; PLeft[0][3] = f3;

      fscanf(f, "%f %f %f %f\n", &f0, &f1, &f2, &f3);
      PLeft[1][0] = f0; PLeft[1][1] = f1; PLeft[1][2] = f2; PLeft[1][3] = f3;
      
      fscanf(f, "%f %f %f %f\n", &f0, &f1, &f2, &f3);
      PLeft[2][0] = f0; PLeft[2][1] = f1; PLeft[2][2] = f2; PLeft[2][3] = f3;

      SetLeftP( PLeft );
      std::cerr << "PLeft:\n" << PL << std::endl;
      
    }  // Left camera
    
    if (strcmp(buf,"[right") == 0) {     
      // Read the projection matrix
      do {
        fscanf(f, "%s\n", buf);
      } while (strcmp(buf, "proj") != 0);
      // Read the matrix
      fscanf(f, "%f %f %f %f\n", &f0, &f1, &f2, &f3);
      PRight[0][0] = f0; PRight[0][1] = f1; PRight[0][2] = f2; PRight[0][3] = f3;

      fscanf(f, "%f %f %f %f\n", &f0, &f1, &f2, &f3);
      PRight[1][0] = f0; PRight[1][1] = f1; PRight[1][2] = f2; PRight[1][3] = f3;
      
      fscanf(f, "%f %f %f %f\n", &f0, &f1, &f2, &f3);
      PRight[2][0] = f0; PRight[2][1] = f1; PRight[2][2] = f2; PRight[2][3] = f3;

      SetRightP( PRight );
      std::cerr << "PRight:\n" << PR << std::endl;
      
      // Close the file
      std::cerr << "Closing param file" << std::endl;
      fclose(f);
      break;
    } // Right camera

  }
  // Setup the rest of the reprojector
  Setup();
  return true;
}

void ReProjector::SetWidth(int w) { Width = w; XScaleFactor = Width / 640.0; }
void ReProjector::SetHeight(int h) { Height = h; YScaleFactor = Height / 480.0; }
//void ReProjector::SetWidth(int w) { Width = w; XScaleFactor = Width / 320.0; }
//void ReProjector::SetHeight(int h) { Height = h; YScaleFactor = Height / 240.0; }
    
void ReProjector::SetLeftP(Matrix<double> X) { PL = X; }
void ReProjector::SetRightP(Matrix<double> X) { PR = X; }

void ReProjector::SetLeftP(double X[3][4]) {
  Matrix<double> A(3,4); PL = A;
  for (register int j = 0; j < 4; j++)
    for (register int i = 0; i < 3; i++)
      PL[i][j] = X[i][j];
}

void ReProjector::SetRightP(double X[3][4]) {
  Matrix<double> A(3,4); PR = A;
  for (register int j = 0; j < 4; j++)
    for (register int i = 0; i < 3; i++)
      PR[i][j] = X[i][j];
}

Matrix<double> ReProjector::GetLeftP() { return PL; }
Matrix<double> ReProjector::GetRightP() { return PR; }

void ReProjector::Setup(Matrix<double> Left, Matrix<double> Right) {
  SetLeftP( Left ); SetRightP( Right );
  Setup();
}

void ReProjector::Setup(double Left[3][4], double Right[3][4]) {
  SetLeftP( Left ); SetRightP( Right );
  Setup();
}

void ReProjector::Setup() {
  Matrix<Tcomp> A(3,3); MLInv = A; MRInv = A;
  Matrix<Tcomp> B(3,1); pR4 = B; pL4 = B; CL = B; CR = B;
  //clifford CenterR(dim_of_algebra), CenterL(dim_of_algebra);

  register int i,j;
  for (j = 0; j < 3; j++)
	for (i = 0; i < 3; i++) {
	  MLInv[i][j] = PL[i][j];
	  MRInv[i][j] = PR[i][j];
	}
  MLInv = 1.0 / MLInv;
  MRInv = 1.0 / MRInv;

  // First camera center: ~C = -MInv * p4  
  for (i = 0; i < 3; i++) {
	pL4[i][0] = PL[i][3];
	pR4[i][0] = PR[i][3];
  }
  CL = -MLInv * pL4;
  CR = -MRInv * pR4;  

  CenterR.setE(); CenterL.setE();
  for (i = 0; i < 3; i++) {
	CenterR.v[i+1] = CR[i][0];
	CenterL.v[i+1] = CL[i][0];
  }
  std::cerr << "Left camera center:\n" << CenterL << std::endl;
  std::cerr << "Right camera center:\n" << CenterR << std::endl;
}

// Retroprojects the 2D point x from the left camera and returns a line in G410
clifford ReProjector::RetroProjectL(Corner xc) {
  Matrix<Tcomp> x(3,1);
  x[0][0] = xc.x; x[1][0] = xc.y; x[2][0] = 1;
  // First point, mu = 0
  Matrix<Tcomp> X0 = - MLInv * pL4;
  // Second point, mu = 1000
  Matrix<Tcomp> X1 = MLInv * (1000.0 * x - pL4);

  clifford p0(dim_of_algebra), p1(dim_of_algebra);
  p0.setE(); p1.setE();
  for (register int i = 0; i < 3; i++) {
	p0.v[i+1] = X0[i][0];
	p1.v[i+1] = X1[i][0];
  }

  return p0 ^ p1;
}

// Retroprojects the 2D point x from the left camera and returns a line in G410
clifford ReProjector::RetroProjectR(Corner xc) {
  Matrix<Tcomp> x(3,1);
  x[0][0] = xc.x; 
  x[1][0] = xc.y; 
  x[2][0] = 1;
  
  // First point, mu = 0
  Matrix<Tcomp> X0 = - MRInv * pR4;
  // Second point, mu = 1000
  Matrix<Tcomp> X1 = MRInv * (1000.0 * x - pR4);
  
  clifford p0(dim_of_algebra), p1(dim_of_algebra);
  p0.setE(); p1.setE();
  for (register int i = 0; i < 3; i++) {
	p0.v[i+1] = X0[i][0];
	p1.v[i+1] = X1[i][0];
  }

  return p0 ^ p1;
}

//clifford Triangulate(Matrix<Tcomp> xl, Matrix<Tcomp> xr) {
clifford ReProjector::Triangulate(Corner left, Corner right) {
  Corner xl, xr;
  xl.x = left.x * XScaleFactor;
  xl.y = left.y * YScaleFactor;
  
  xr.x = right.x * XScaleFactor;
  xr.y = right.y * YScaleFactor;
	
  clifford P(dim_of_algebra), R(dim_of_algebra);
  clifford RetroL = RetroProjectL(xl);
  clifford RetroR = RetroProjectR(xr);
  ddistLineLineNPoints(RetroL, RetroR, P, R);
  P.normalizeE(); R.normalizeE();
  // Find the midpoint
  P.v[1] += R.v[1]; P.v[1] /= 2.0;
  P.v[2] += R.v[2]; P.v[2] /= 2.0;
  P.v[3] += R.v[3]; P.v[3] /= 2.0;
  return P;
}

clifford ReProjector::RetroProjectLineL(Corner c1, Corner c2) {
  Matrix<Tcomp> l(3,1), Pi(4,1);
  // [  c1.x  c1.y  1  ]
  // [  c2.x  c2.y  1  ]
  l[0][0] = c1.y-c2.y; l[1][0] = c2.x-c1.x; l[2][0] = c1.x*c2.y - c1.y*c2.x;
  
  // Pi = P' l
  Pi = PL.T() * l;
  return planeEqToClifford( Pi[0][0], Pi[1][0], Pi[2][0], Pi[3][0] );
}

clifford ReProjector::RetroProjectLineR(Corner c1, Corner c2) {
  Matrix<Tcomp> l(3,1), Pi(4,1);
  // [  c1.x  c1.y  1  ]
  // [  c2.x  c2.y  1  ]
  l[0][0] = c1.y-c2.y; l[1][0] = c2.x-c1.x; l[2][0] = c1.x*c2.y - c1.y*c2.x;
  
  // Pi = P' l
  Pi = PR.T() * l;
  return planeEqToClifford( Pi[0][0], Pi[1][0], Pi[2][0], Pi[3][0] );
}

clifford ReProjector::TriangulateLine(Corner L1c1, Corner L1c2, Corner L2c1, Corner L2c2) {
  L1c1.x *= XScaleFactor;
  L1c1.y *= YScaleFactor;
  
  L1c2.x *= XScaleFactor;
  L1c2.y *= YScaleFactor;
  
  L2c1.x *= XScaleFactor;
  L2c1.y *= YScaleFactor;
  
  L2c2.x *= XScaleFactor;
  L2c2.y *= YScaleFactor;
  
  clifford Plane1 = RetroProjectLineL(L1c1, L1c2);
  clifford Plane2 = RetroProjectLineR(L2c1, L2c2);
  return meetPlanePlane( Plane1, Plane2 );
}

void ReProjector::TriangulateLineSegment(Corner L1c1, Corner L1c2, Corner L2c1, Corner L2c2, Point3D &p1, Point3D &p2) {
  L1c1.x *= XScaleFactor;
  L1c1.y *= YScaleFactor;
  
  L1c2.x *= XScaleFactor;
  L1c2.y *= YScaleFactor;
  
  L2c1.x *= XScaleFactor;
  L2c1.y *= YScaleFactor;
  
  L2c2.x *= XScaleFactor;
  L2c2.y *= YScaleFactor;
  
  clifford Plane1 = RetroProjectLineL(L1c1, L1c2);
  clifford Plane2 = RetroProjectLineR(L2c1, L2c2);
  clifford Line = meetPlanePlane( Plane1, Plane2 );

  // Retroproject L1c1 and L1c2, find intersections with Line
  clifford L1 = RetroProjectL( L1c1 );
  clifford L2 = RetroProjectL( L1c2 );
  
  clifford Dummy, P,Q;
  ddistLineLineNPoints(L1, Line, Dummy, P);
  ddistLineLineNPoints(L2, Line, Dummy, Q);
  P.normalizeE(); Q.normalizeE();
  p1.x = P.get(1);
  p1.y = P.get(2);
  p1.z = P.get(3);
  
  p2.x = Q.get(1);
  p2.y = Q.get(2);
  p2.z = Q.get(3);
}

void ReProjector::TriangulateLineSegment(Corner L1c1, Corner L1c2, Corner L2c1, Corner L2c2, clifford &P, clifford &Q) {
  L1c1.x *= XScaleFactor;
  L1c1.y *= YScaleFactor;
  
  L1c2.x *= XScaleFactor;
  L1c2.y *= YScaleFactor;
  
  L2c1.x *= XScaleFactor;
  L2c1.y *= YScaleFactor;
  
  L2c2.x *= XScaleFactor;
  L2c2.y *= YScaleFactor;
  
  clifford Plane1 = RetroProjectLineL(L1c1, L1c2);
  clifford Plane2 = RetroProjectLineR(L2c1, L2c2);
  clifford Line = meetPlanePlane( Plane1, Plane2 );

  // Retroproject L1c1 and L1c2, find intersections with Line
  clifford L1 = RetroProjectL( L1c1 );
  clifford L2 = RetroProjectL( L1c2 );
  
  clifford Dummy;
  ddistLineLineNPoints(L1, Line, Dummy, P);
  ddistLineLineNPoints(L2, Line, Dummy, Q);
  P.normalizeE(); Q.normalizeE();
}

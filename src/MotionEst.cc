#include "MotionEst.h"
#include "Svd2.h"

Matrix<Tcomp> LastEDBCMatrix;

//---------------------------------------------------------------------------------------------//
//  void EstimateHomography2D(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> &H) {
//  Estimates the homography of Points in 2D
//  Point3D *firstPoints -> original homogeneus points
//  Point3D *lastPoints -> transformed homogeneus points
//  int numPoints -> number of points
//  Matrix<double> &H -> a 3x3 homography representing the transformation
//---------------------------------------------------------------------------------------------//

void EstimateHomography2D(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> &H){
  int m = 2 * numPoints;
  int n = 9;// m = 6 * # of points, n = # of elements of homography 
  Matrix<double> points(3,numPoints), pointsp(3,numPoints), trans1(3,3), trans2(3,3);
  Matrix<double> a(m,n), h(n,1);
  
  trans1 = trans1.Id(3,3);
  trans2 = trans2.Id(3,3);

  register int i,j;
  for (j = 0; j < numPoints; j++) {
    points[0][j] = (double) firstPoints[j].x; pointsp[0][j] = (double) lastPoints[j].x;
    points[1][j] = (double) firstPoints[j].y; pointsp[1][j] = (double) lastPoints[j].y;
    points[2][j] = (double) firstPoints[j].z; pointsp[2][j] = (double) lastPoints[j].z;
  }
  
/*  std::cerr<<"Points:"<<points;
  std::cerr<<"Points':"<<pointsp;
  */
  //translate centroid to origin  
  for (i = 0; i < 2; i++)
    for (j = 0; j < numPoints; j++) {
	  trans1[i][2] += points[i][j];
	  trans2[i][2] += pointsp[i][j];
	  }
  for (i = 0; i < 2; i++) {
	trans1[i][2] = -1*trans1[i][2]/numPoints;
	trans2[i][2] = -1*trans2[i][2]/numPoints;
	}
  points = trans1 * points;
  pointsp = trans2 * pointsp;
  //scale so that average distance equals sqrt(2)
  double dist = 0, dist2 = 0;
  for (j = 0; j < numPoints; j++) {
    dist += (points.extract(0,j,2,1)).norm();
    dist2 += (pointsp.extract(0,j,2,1)).norm();
    }
  dist /= numPoints;
  dist /= sqrt(2);
  dist2 /= numPoints;
  dist2 /= sqrt(2);
  Matrix<double> Scale(3,3), Scale2(3,3);
  Scale[0][0] = 1.0f/dist; Scale2[0][0] = 1.0f/dist2;
  Scale[1][1] = 1.0f/dist; Scale2[1][1] = 1.0f/dist2;
  Scale[2][2] = 1; Scale2[2][2] = 1;
  points = Scale * points;
  pointsp = Scale2 * pointsp;
  
  trans1 = Scale * trans1;
  trans2 = Scale2 * trans2;

  //Stack the equations to find the homography
  a.setZero();
  for(i = 0; i < numPoints; i++){
	a[i*2+0][3]= -pointsp[2][i]*points[0][i]; a[i*2+0][4]=-pointsp[2][i]*points[1][i]; a[i*2+0][5]=-pointsp[2][i]*points[2][i]; 
	a[i*2+0][6]= pointsp[1][i]*points[0][i]; a[i*2+0][7]=pointsp[1][i]*points[1][i]; a[i*2+0][8]=pointsp[1][i]*points[2][i]; 

	a[i*2+1][0]= pointsp[2][i]*points[0][i]; a[i*2+1][1]=pointsp[2][i]*points[1][i]; a[i*2+1][2]=pointsp[2][i]*points[2][i]; 
	a[i*2+1][6]= -pointsp[0][i]*points[0][i]; a[i*2+1][7]=-pointsp[0][i]*points[1][i]; a[i*2+1][8]=-pointsp[0][i]*points[2][i]; 

  }
  
  h = MatrixSolveSVDZero(a);

  //Form the Homography
  Matrix<double> Haux(h.extract(0,0,3,1));
  Haux.insertCol(1,h.extract(3,0,3,1));
  Haux.insertCol(2,h.extract(6,0,3,1));
  H = Haux.T();
  //Transform the Homography
  H = trans2.inv()*H*trans1;
  H = H / H[2][2];
  std::cerr<<"Homography:\n"<<H;
  
/*  points = trans1.inv() * points;
  pointsp = trans2.inv() * pointsp;
  for (j = 0; j < numPoints; j++)
    for (i = 0; i < 3; i++) {
      points[i][j] /= points[2][j];
      pointsp[i][j] /= pointsp[2][j];
    }
  
  Matrix<double> pointst(3,numPoints);
  pointst = H.inv() * pointsp;
  for (j = 0; j < numPoints; j++)
    for (i = 0; i < 3; i++) 
      pointst[i][j] /= pointst[2][j];

  std::cerr<<"Points:"<<points;
  std::cerr<<"Pointst:"<<pointst;
	*/
}


//---------------------------------------------------------------------------------------------//
//  void RigidMotion(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> &H)
//  Calculates the Rigid Motion of Points in 3D
//  Point3D *firstPoints -> original points
//  Point3D *lastPoints -> transformed points
//  int numPoints -> number of points
//  Matrix<double> &H -> a 4x4 homography representing the rigid motion
//---------------------------------------------------------------------------------------------//

void RigidMotion(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> &H){  
  //int numPoints = 5; 
  std::cerr << "Using modified RigidMotion" << std::endl;
  Matrix<double> points(4,numPoints), pointsp(4,numPoints), trans1(4,4), trans2(4,4);
  
  trans1 = trans1.Id(4,4);
  trans2 = trans2.Id(4,4);

  register int i, j, k;
  for (j = 0; j < numPoints; j++) {
    points[0][j] = (double) firstPoints[j].x; pointsp[0][j] = (double) lastPoints[j].x;
    points[1][j] = (double) firstPoints[j].y; pointsp[1][j] = (double) lastPoints[j].y;
    points[2][j] = (double) firstPoints[j].z; pointsp[2][j] = (double) lastPoints[j].z;
    points[3][j] = (double)1.0f;              pointsp[3][j] = (double) 1.0f;
  }

  //Translate centroid to origin  
  for (i = 0; i < 3; i++)
    for (j = 0; j < numPoints; j++) {
	  trans1[i][3] += points[i][j];
	  trans2[i][3] += pointsp[i][j];
	  }
  for (i = 0; i < 3; i++) {
	trans1[i][3] = -1*trans1[i][3]/numPoints;
	trans2[i][3] = -1*trans2[i][3]/numPoints;
	}
  points = trans1 * points;
  pointsp = trans2 * pointsp;
  
  //Scale so that average distance equals sqrt(2)
  double dist = 0, dist2 = 0;
  for (j = 0; j < numPoints; j++) {
    dist += (points.extract(0,j,3,1)).norm();
    dist2 += (pointsp.extract(0,j,3,1)).norm();
    }
  dist /= numPoints;
  dist /= sqrt(2);
  dist2 /= numPoints;
  dist2 /= sqrt(2);
  Matrix<double> Scale(4,4), Scale2(4,4);
  Scale[0][0] = 1.0f/dist; Scale2[0][0] = 1.0f/dist2;
  Scale[1][1] = 1.0f/dist; Scale2[1][1] = 1.0f/dist2;
  Scale[2][2] = 1.0f/dist; Scale2[2][2] = 1.0f/dist2;
  Scale[3][3] = 1; Scale2[3][3] = 1;
  points = Scale * points;
  pointsp = Scale2 * pointsp;
  
  trans1 = Scale * trans1;
  trans2 = Scale2 * trans2;
  
  Matrix<double> F(3,3);
  F.setZero();
  for (i = 0; i < 3; i++)
    for (j = 0; j < 3; j++)
      for (k = 0; k < numPoints; k++){
        F[i][j] += points[i][k] * pointsp[j][k];
      }

  Matrix<double> w(3,1), v(3,3);
  Matrix<double> xb(3,1), xpb(3,1), T(3,1);

  for (i = 0; i < 3; i++)
    for (j = 0; j < numPoints; j++) {
	  xb[i][0] += points[i][j];
	  xpb[i][0] += pointsp[i][j];
	  }
  for (i = 0; i < 3; i++) {
	xb[i][0] = xb[i][0]/numPoints;
	xpb[i][0] = xpb[i][0]/numPoints;
	}
  //std::cerr<<"Xb:\n"<<xb;
  //std::cerr<<"X'b:\n"<<xpb;

  //SVDcmp(F, w, v);
  Matrix<double> A(F);
  SVDcmp(A, F, w, v);

  Matrix<double> R(v*F.T());
  T = xb - R.T()*xpb;
  
  Matrix<double> Haux(R);
  Matrix<double> temp(1,4);
  temp.setZero();
  temp[0][3] = 1;
  Haux.insertCol(3,T);
  Haux.insertRow(3,temp);
  H = trans2.inv()*Haux*trans1;
  //std::cerr<<"H"<<H;
  std::cerr << "Rotacion:\n" << H.extract(0,0, 3,3);
  std::cerr << "Traslacion:\n" << H.extract(0,3, 3,1);

}

//---------------------------------------------------------------------------------------------//
//  void EstimateHomography(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> &H) {
//  Estimates the homography of Points in 3D
//  Point3D *firstPoints -> original points
//  Point3D *lastPoints -> transformed points
//  int numPoints -> number of points
//  Matrix<double> &H -> a 4x4 homography representing the transformation
//---------------------------------------------------------------------------------------------//
void EstimateHomography(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> &H) {
  int m = 6 * numPoints;
  int n = 16;// m = 6 * # of points, n = # of elements of homography 
  Matrix<double> points(4,numPoints), pointsp(4,numPoints), trans1(4,4), trans2(4,4);
  Matrix<double> a(m,n), h(n,1);
  
  trans1 = trans1.Id(4,4);
  trans2 = trans2.Id(4,4);

  register int i,j;
  for (j = 0; j < numPoints; j++) {
    points[0][j] = (double) firstPoints[j].x; pointsp[0][j] = (double) lastPoints[j].x;
    points[1][j] = (double) firstPoints[j].y; pointsp[1][j] = (double) lastPoints[j].y;
    points[2][j] = (double) firstPoints[j].z; pointsp[2][j] = (double) lastPoints[j].z;
    points[3][j] = (double)1.0f;              pointsp[3][j] = (double) 1.0f;
  }


  //translate centroid to origin  
  for (i = 0; i < 3; i++)
    for (j = 0; j < numPoints; j++) {
	  trans1[i][3] += points[i][j];
	  trans2[i][3] += pointsp[i][j];
	  }
  for (i = 0; i < 3; i++) {
	trans1[i][3] = -1*trans1[i][3]/numPoints;
	trans2[i][3] = -1*trans2[i][3]/numPoints;
	}
  points = trans1 * points;
  pointsp = trans2 * pointsp;
  //scale so that average distance equals sqrt(2)
  double dist = 0, dist2 = 0;
  for (j = 0; j < numPoints; j++) {
    dist += (points.extract(0,j,3,1)).norm();
    dist2 += (pointsp.extract(0,j,3,1)).norm();
    }
  dist /= numPoints;
  dist /= sqrt(2);
  dist2 /= numPoints;
  dist2 /= sqrt(2);
  Matrix<double> Scale(4,4), Scale2(4,4);
  Scale[0][0] = 1.0f/dist; Scale2[0][0] = 1.0f/dist2;
  Scale[1][1] = 1.0f/dist; Scale2[1][1] = 1.0f/dist2;
  Scale[2][2] = 1.0f/dist; Scale2[2][2] = 1.0f/dist2;
  Scale[3][3] = 1; Scale2[3][3] = 1;
  points = Scale * points;
  pointsp = Scale2 * pointsp;
  
  trans1 = Scale * trans1;
  trans2 = Scale2 * trans2;
  
  //Stack the equations to find the homography
  a.setZero();

  for(i = 0; i < numPoints; i++){
    a[i*6+0][0]=pointsp[1][i]*points[0][i]; a[i*6+0][1]=pointsp[1][i]*points[1][i]; a[i*6+0][2]=pointsp[1][i]*points[2][i]; a[i*6+0][3]=pointsp[1][i]*points[3][i]; a[i*6+0][4]=-1.0f*pointsp[0][i]*points[0][i]; a[i*6+0][5]=-1*pointsp[0][i]*points[1][i]; a[i*6+0][6]=-1*pointsp[0][i]*points[2][i]; a[i*6+0][7]=-1*pointsp[0][i]*points[3][i];
    a[i*6+1][0]=pointsp[2][i]*points[0][i]; a[i*6+1][1]=pointsp[2][i]*points[1][i]; a[i*6+1][2]=pointsp[2][i]*points[2][i]; a[i*6+1][3]=pointsp[2][i]*points[3][i]; a[i*6+1][8]=-1.0f*pointsp[0][i]*points[0][i]; a[i*6+1][9]=-1*pointsp[0][i]*points[1][i]; a[i*6+1][10]=-1*pointsp[0][i]*points[2][i]; a[i*6+1][11]=-1*pointsp[0][i]*points[3][i];
    a[i*6+2][0]=pointsp[3][i]*points[0][i]; a[i*6+2][1]=pointsp[3][i]*points[1][i]; a[i*6+2][2]=pointsp[3][i]*points[2][i]; a[i*6+2][3]=pointsp[3][i]*points[3][i]; a[i*6+2][12]=-1.0f*pointsp[0][i]*points[0][i]; a[i*6+2][13]=-1*pointsp[0][i]*points[1][i]; a[i*6+2][14]=-1*pointsp[0][i]*points[2][i]; a[i*6+2][15]=-1*pointsp[0][i]*points[3][i];
    a[i*6+3][4]=pointsp[2][i]*points[0][i]; a[i*6+3][5]=pointsp[2][i]*points[1][i]; a[i*6+3][6]=pointsp[2][i]*points[2][i]; a[i*6+3][7]=pointsp[2][i]*points[3][i]; a[i*6+3][8]=-1.0f*pointsp[1][i]*points[0][i]; a[i*6+3][9]=-1*pointsp[1][i]*points[1][i]; a[i*6+3][10]=-1*pointsp[1][i]*points[2][i]; a[i*6+3][11]=-1*pointsp[1][i]*points[3][i];
    a[i*6+4][4]=pointsp[3][i]*points[0][i]; a[i*6+4][5]=pointsp[3][i]*points[1][i]; a[i*6+4][6]=pointsp[3][i]*points[2][i]; a[i*6+4][7]=pointsp[3][i]*points[3][i]; a[i*6+4][12]=-1.0f*pointsp[1][i]*points[0][i]; a[i*6+4][13]=-1*pointsp[1][i]*points[1][i]; a[i*6+4][14]=-1*pointsp[1][i]*points[2][i]; a[i*6+4][15]=-1*pointsp[1][i]*points[3][i];
    a[i*6+5][8]=pointsp[3][i]*points[0][i]; a[i*6+5][9]=pointsp[3][i]*points[1][i]; a[i*6+5][10]=pointsp[3][i]*points[2][i]; a[i*6+5][11]=pointsp[3][i]*points[3][i]; a[i*6+5][12]=-1.0f*pointsp[2][i]*points[0][i]; a[i*6+5][13]=-1*pointsp[2][i]*points[1][i]; a[i*6+5][14]=-1*pointsp[2][i]*points[2][i]; a[i*6+5][15]=-1*pointsp[2][i]*points[3][i];
  }
  //std::cerr<<"Matriz A:\n"<<a<<"\n";

  h = MatrixSolveSVDZero(a);

  //Form the Homography
  Matrix<double> Haux(h.extract(0,0,4,1));
  Haux.insertCol(1,h.extract(4,0,4,1));
  Haux.insertCol(2,h.extract(8,0,4,1));
  Haux.insertCol(3,h.extract(12,0,4,1));
  H = Haux.T();
  //Transform the Homography
  H = trans2.inv()*H*trans1;
  H = H / H[3][3];
  std::cerr<<"Homography:\n"<<H;
}

//---------------------------------------------------------------------------------------------//
//  void ApplyMotion(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> H)
//  Applies the Rigid Motion of Points in 3D represented by Points3D
//  Point3D *firstPoints -> original points
//  Point3D *lastPoints -> transformed points
//  int numPoints -> number of points
//  Matrix<Tcomp> &H -> Homography matrix
//---------------------------------------------------------------------------------------------//

void ApplyMotion(Point3D *firstPoints, Point3D *lastPoints, int numPoints, Matrix<double> H){
  Matrix<double> points(4,numPoints), pointsp(4,numPoints);
  
  for (register int j = 0; j < numPoints; j++) {
    points[0][j] = (double) firstPoints[j].x; 
    points[1][j] = (double) firstPoints[j].y; 
    points[2][j] = (double) firstPoints[j].z; 
    points[3][j] = (double)1.0f;              
  }
  
  pointsp = H * points;

  for (register int j = 0; j < numPoints; j++) {
    lastPoints[j].x = (float) (pointsp[0][j] / pointsp[3][j]);
    lastPoints[j].y = (float) (pointsp[1][j] / pointsp[3][j]);
    lastPoints[j].z = (float) (pointsp[2][j] / pointsp[3][j]);
  }

}


//---------------------------------------------------------------------------------------------//
//  void EstimateRotTrans(clifford *firstPoints, clifford *lastPoints, int numPoints, Matrix<Tcomp> &R, Matrix<Tcomp> &T)
//  Calculates the Rigid Motion of Points in 3D represented by clifford numbers
//  clifford *firstPoints -> original points
//  clifford *lastPoints -> transformed points
//  int numPoints -> number of points
//  Matrix<Tcomp> &R, Matrix<Tcomp> &T -> rotation and traslation matrices
//---------------------------------------------------------------------------------------------//

void EstimateRotTrans(clifford *firstPoints, clifford *lastPoints, int numPoints, Matrix<Tcomp> &R, Matrix<Tcomp> &T) {

  Matrix<double> points(4,numPoints), pointsp(4,numPoints), trans1(4,4), trans2(4,4);
  
  trans1 = trans1.Id(4,4);
  trans2 = trans2.Id(4,4);

  register int i,j,k;
  for (j = 0; j < numPoints; j++) {
    points[0][j] = (double) firstPoints[j].get(1); pointsp[0][j] = (double) lastPoints[j].get(1);
    points[1][j] = (double) firstPoints[j].get(2); pointsp[1][j] = (double) lastPoints[j].get(2);
    points[2][j] = (double) firstPoints[j].get(3); pointsp[2][j] = (double) lastPoints[j].get(3);
    points[3][j] = (double)1.0f;                   pointsp[3][j] = (double) 1.0f;
  }

  //Translate centroid to origin
  for (i = 0; i < 3; i++)
    for (j = 0; j < numPoints; j++) {
	  trans1[i][3] += points[i][j];
	  trans2[i][3] += pointsp[i][j];
	  }
  for (i = 0; i < 3; i++) {
	trans1[i][3] = -1*trans1[i][3]/numPoints;
	trans2[i][3] = -1*trans2[i][3]/numPoints;
	}
  points = trans1 * points;
  pointsp = trans2 * pointsp;
  
  //Scale so that average distance equals sqrt(2)
  double dist = 0, dist2 = 0;
  for (j = 0; j < numPoints; j++) {
    dist += (points.extract(0,j,3,1)).norm();
    dist2 += (pointsp.extract(0,j,3,1)).norm();
    }
  dist /= numPoints;
  dist /= sqrt(2);
  dist2 /= numPoints;
  dist2 /= sqrt(2);
  Matrix<double> Scale(4,4), Scale2(4,4);
  Scale[0][0] = 1.0f/dist; Scale2[0][0] = 1.0f/dist2;
  Scale[1][1] = 1.0f/dist; Scale2[1][1] = 1.0f/dist2;
  Scale[2][2] = 1.0f/dist; Scale2[2][2] = 1.0f/dist2;
  Scale[3][3] = 1; Scale2[3][3] = 1;
  points = Scale * points;
  pointsp = Scale2 * pointsp;
  
  trans1 = Scale * trans1;
  trans2 = Scale2 * trans2;


  Matrix<double> F(3,3);
  F.setZero();
  for (i = 0; i < 3; i++)
    for (j = 0; j < 3; j++)
      for (k = 0; k < numPoints; k++) {        
        F[i][j] += points[i][k] * pointsp[j][k];
        //F[i][j] += points[i][k] * pointsp[j][k];        
      }

  Matrix<double> w(3,1), v(3,3);
  Matrix<double> xb(3,1), xpb(3,1);
  
  for (i = 0; i < 3; i++)
    for (j = 0; j < numPoints; j++) {
      xb[i][0] += points[i][j];
	  //xb[i][0] += points[i][j];
	  xpb[i][0] += pointsp[i][j];
	  //xpb[i][0] += pointsp[i][j];
	}
	
  for (i = 0; i < 3; i++) {
	xb[i][0] = xb[i][0] / numPoints;
	xpb[i][0] = xpb[i][0] / numPoints;
  }

  //SVDcmp(F, w, v);
  Matrix<double> A(F);
  SVDcmp(A, F, w, v);

  R = v*F.T();
  T = xpb - R*xb;
//  std::cerr << "Rotation:\n" << R;
//  std::cerr << "Traslation:\n" << T;

  Matrix<double> H(R);
  Matrix<double> temp(1,4);
  temp.setZero();
  temp[0][3] = 1;
  H.insertCol(3,T);
  H.insertRow(3,temp);
  H = trans2.inv()*H*trans1;
//  std::cerr<<"H:\n"<<H;
  R = H.extract(0,0,3,3);
  T = H.extract(0,3,3,1);
//  std::cerr << "Rotation:\n" << R;
//  std::cerr << "Traslation:\n" << T;
}

//---------------------------------------------------------------------------------------------//
//  void EstimateHomography(clifford *points, clifford *pointsp, int numPoints, Matrix<Tcomp> &H)
//  Estimates the homography of Points in 3D
//  clifford *firstPoints -> original points
//  clifford *lastPoints -> transformed points
//  int numPoints -> number of points
//  Matrix<Tcomp> &H -> a 4x4 homography representing the transformation
//---------------------------------------------------------------------------------------------//
void EstimateHomography(clifford *firstPoints, clifford *lastPoints, int numPoints, Matrix<Tcomp> &H) {
  int m = 6 * numPoints;
  int n = 16;// m = 6 * # of points, n = # of elements of homography 
  Matrix<double> points(4,numPoints), pointsp(4,numPoints), trans1(4,4), trans2(4,4);
  Matrix<double> a(m,n), h(n,1);
  
  trans1 = trans1.Id(4,4);
  trans2 = trans2.Id(4,4);

  register int i,j;
  for (j = 0; j < numPoints; j++) {
    points[0][j] = (double) firstPoints[j].get(1); pointsp[0][j] = (double) lastPoints[j].get(1);
    points[1][j] = (double) firstPoints[j].get(2); pointsp[1][j] = (double) lastPoints[j].get(2);
    points[2][j] = (double) firstPoints[j].get(3); pointsp[2][j] = (double) lastPoints[j].get(3);
    points[3][j] = (double)1.0f;                   pointsp[3][j] = (double) 1.0f;
  }


  //translate centroid to origin
  for (i = 0; i < 3; i++)
    for (j = 0; j < numPoints; j++) {
	  trans1[i][3] += points[i][j];
	  trans2[i][3] += pointsp[i][j];
	  }
  for (i = 0; i < 3; i++) {
	trans1[i][3] = -1*trans1[i][3]/numPoints;
	trans2[i][3] = -1*trans2[i][3]/numPoints;
	}
  points = trans1 * points;
  pointsp = trans2 * pointsp;
  //scale so that average distance equals sqrt(2)
  double dist = 0, dist2 = 0;
  for (j = 0; j < numPoints; j++) {
    dist += (points.extract(0,j,3,1)).norm();
    dist2 += (pointsp.extract(0,j,3,1)).norm();
    }
  dist /= numPoints;
  dist /= sqrt(2);
  dist2 /= numPoints;
  dist2 /= sqrt(2);
  Matrix<double> Scale(4,4), Scale2(4,4);
  Scale[0][0] = 1.0f/dist; Scale2[0][0] = 1.0f/dist2;
  Scale[1][1] = 1.0f/dist; Scale2[1][1] = 1.0f/dist2;
  Scale[2][2] = 1.0f/dist; Scale2[2][2] = 1.0f/dist2;
  Scale[3][3] = 1; Scale2[3][3] = 1;
  points = Scale * points;
  pointsp = Scale2 * pointsp;
  
  trans1 = Scale * trans1;
  trans2 = Scale2 * trans2;
  
  //Stack the equations to find the homography
  a.setZero();

  for(i = 0; i < numPoints; i++){
    a[i*6+0][0]=pointsp[1][i]*points[0][i]; a[i*6+0][1]=pointsp[1][i]*points[1][i]; a[i*6+0][2]=pointsp[1][i]*points[2][i]; a[i*6+0][3]=pointsp[1][i]*points[3][i]; a[i*6+0][4]=-1.0f*pointsp[0][i]*points[0][i]; a[i*6+0][5]=-1*pointsp[0][i]*points[1][i]; a[i*6+0][6]=-1*pointsp[0][i]*points[2][i]; a[i*6+0][7]=-1*pointsp[0][i]*points[3][i];
    a[i*6+1][0]=pointsp[2][i]*points[0][i]; a[i*6+1][1]=pointsp[2][i]*points[1][i]; a[i*6+1][2]=pointsp[2][i]*points[2][i]; a[i*6+1][3]=pointsp[2][i]*points[3][i]; a[i*6+1][8]=-1.0f*pointsp[0][i]*points[0][i]; a[i*6+1][9]=-1*pointsp[0][i]*points[1][i]; a[i*6+1][10]=-1*pointsp[0][i]*points[2][i]; a[i*6+1][11]=-1*pointsp[0][i]*points[3][i];
    a[i*6+2][0]=pointsp[3][i]*points[0][i]; a[i*6+2][1]=pointsp[3][i]*points[1][i]; a[i*6+2][2]=pointsp[3][i]*points[2][i]; a[i*6+2][3]=pointsp[3][i]*points[3][i]; a[i*6+2][12]=-1.0f*pointsp[0][i]*points[0][i]; a[i*6+2][13]=-1*pointsp[0][i]*points[1][i]; a[i*6+2][14]=-1*pointsp[0][i]*points[2][i]; a[i*6+2][15]=-1*pointsp[0][i]*points[3][i];
    a[i*6+3][4]=pointsp[2][i]*points[0][i]; a[i*6+3][5]=pointsp[2][i]*points[1][i]; a[i*6+3][6]=pointsp[2][i]*points[2][i]; a[i*6+3][7]=pointsp[2][i]*points[3][i]; a[i*6+3][8]=-1.0f*pointsp[1][i]*points[0][i]; a[i*6+3][9]=-1*pointsp[1][i]*points[1][i]; a[i*6+3][10]=-1*pointsp[1][i]*points[2][i]; a[i*6+3][11]=-1*pointsp[1][i]*points[3][i];
    a[i*6+4][4]=pointsp[3][i]*points[0][i]; a[i*6+4][5]=pointsp[3][i]*points[1][i]; a[i*6+4][6]=pointsp[3][i]*points[2][i]; a[i*6+4][7]=pointsp[3][i]*points[3][i]; a[i*6+4][12]=-1.0f*pointsp[1][i]*points[0][i]; a[i*6+4][13]=-1*pointsp[1][i]*points[1][i]; a[i*6+4][14]=-1*pointsp[1][i]*points[2][i]; a[i*6+4][15]=-1*pointsp[1][i]*points[3][i];
    a[i*6+5][8]=pointsp[3][i]*points[0][i]; a[i*6+5][9]=pointsp[3][i]*points[1][i]; a[i*6+5][10]=pointsp[3][i]*points[2][i]; a[i*6+5][11]=pointsp[3][i]*points[3][i]; a[i*6+5][12]=-1.0f*pointsp[2][i]*points[0][i]; a[i*6+5][13]=-1*pointsp[2][i]*points[1][i]; a[i*6+5][14]=-1*pointsp[2][i]*points[2][i]; a[i*6+5][15]=-1*pointsp[2][i]*points[3][i];
  }
  //std::cerr<<"Matriz A:\n"<<a<<"\n";

  h = MatrixSolveSVDZero(a);

  //Form the Homography
  Matrix<double> Haux(h.extract(0,0,4,1));
  Haux.insertCol(1,h.extract(4,0,4,1));
  Haux.insertCol(2,h.extract(8,0,4,1));
  Haux.insertCol(3,h.extract(12,0,4,1));
  H = Haux.T();
  //Transform the Homography
  H = trans2.inv()*H*trans1;
  H = H / H[3][3];
  std::cerr<<"Homography:\n"<<H;
}

//---------------------------------------------------------------------------------------------//
//  void ApplyMotion(clifford *points, clifford *pointsp, int numPoints, Matrix<Tcomp> R, Matrix<Tcomp> T)
//  Applies the Rigid Motion of Points in 3D represented by clifford numbers
//  clifford *firstPoints -> original points
//  clifford *lastPoints -> transformed points
//  int numPoints -> number of points
//  Matrix<Tcomp> &R, Matrix<Tcomp> &T -> rotation and traslation matrices
//---------------------------------------------------------------------------------------------//

void ApplyMotion(clifford *firstPoints, clifford *lastPoints, int numPoints, Matrix<Tcomp> R, Matrix<Tcomp> T){
  Matrix<double> points(4,numPoints), pointsp(4,numPoints);
  
  for (register int j = 0; j < numPoints; j++) {
    points[0][j] = (double) firstPoints[j].get(1);
    points[1][j] = (double) firstPoints[j].get(2);
    points[2][j] = (double) firstPoints[j].get(3);
    points[3][j] = (double)1.0f;                  
  }

  Matrix<double> H(R);
  Matrix<double> temp(1,4);
  temp.setZero();
  temp[0][3] = 1;
  H.insertCol(3,T);
  H.insertRow(3,temp);

  pointsp = H * points;  

  for (register int j = 0; j < numPoints; j++) {
    lastPoints[j].set(pointsp[0][j] / pointsp[3][j],1);
    lastPoints[j].set(pointsp[1][j] / pointsp[3][j],2);
    lastPoints[j].set(pointsp[2][j] / pointsp[3][j],3);
  }

}

// ********************************************************************************************************************************* //
// Daniliidis-Bayro motion estimation algorithm

// Builds a simple measurement matrix from two corresponding lines.
// a and b must be 6-vectors of the form:
// a = [a0 a1 a2 a'0 a'1 a'2]'
Matrix<Tcomp> BuildMeasurementMatrix(Matrix<Tcomp> &la, Matrix<Tcomp> &lb) {
//Matrix<Tcomp> &BuildMeasurementMatrix(Matrix<Tcomp> &la, Matrix<Tcomp> &lb) {
  Matrix<Tcomp> a = la.extract(3,0, 3,1), ap = la.extract(0,0, 3,1);
  Matrix<Tcomp> b = lb.extract(3,0, 3,1), bp = lb.extract(0,0, 3,1);
  Matrix<Tcomp> zeros(3,4);  
	
  Matrix<Tcomp> result(6,8);
//  Matrix<Tcomp> *result = new Matrix<Tcomp>(6,8);
  Matrix<Tcomp> row1 = a - b;
  row1.insertCol(1, (a + b).x());
  row1.insertCol(4, zeros);
  
  Matrix<Tcomp> row2 = ap - bp;
  row2.insertCol(1, (ap + bp).x());
  row2.insertCol(4, (a - b));
  row2.insertCol(5, (a + b).x());
  
  row1.insertRow(3, row2);
  
  for (register int i = 0; i < 6; i++)
    for (register int j = 0; j < 8; j++)
      result.data[i][j] = row1[i][j];
//      result->data[i][j] = row1[i][j];
      
  return result;
//  return *result;
}

// Takes each row of M (An n x 8 matrix) as an 8-vector and calculates a translation
// so that the centroid of all the 8-vectors lies at the origin and a scale so that their
// average values are: [1 1 1 1  1 1 1 1], that is, the scale makes the average distance to
// the origin become sqrt(8)
Matrix<Tcomp> &NormalizeMeasurementMatrix(Matrix<Tcomp> &M) {
  register int i,j;
  int n = M.getNumOfRows();

  // Find the centroid of the points
  Matrix<Tcomp> Centroid(1,8);
  //std::cerr << "Centroid:\n" << Centroid << std::endl;
  for (i = 0; i < n; i++) 
    for (j = 0; j < 8; j++) 
      Centroid[0][j] += M[i][j];
  Centroid = Centroid / (double )n;
  std::cerr << "Centroid:\n" << Centroid << std::endl;
  
  Matrix<Tcomp> *T = new Matrix<Tcomp>(7,8);
  for (i = 0; i < 7; i++)
    T->data[i][i] = 1;
  T->insertRow(7, -Centroid);
  std::cerr << "T:\n" << (*T) << std::endl;
  
  // Transform the matrix
  std::cerr << "M:\n" << M << std::endl;  
  M = M * (*T);
  std::cerr << "M':\n" << M << std::endl;
  
  
  // Find the centroid of the points
  Matrix<Tcomp> C(8,1);
  //std::cerr << "Centroid:\n" << Centroid << std::endl;
  for (i = 0; i < n; i++) 
    for (j = 0; j < 8; j++) 
      C[j][0] += M[i][j];
  C = C / (double )n;
  std::cerr << "NEW Centroid:\n" << C << std::endl;
  
  // Return the transformation
  return *T;
}

// Estimates a motor using line observations with the Daniliidis-Bayro algorithm
clifford EstimateMotor(clifford *firstLines, clifford *lastLines, int numLines) {
  // Initialization of the measurement matrix
  Matrix<Tcomp> la(6,1), lb(6,1);
  LineToMatrix6(la, firstLines[0]);
  LineToMatrix6(lb, lastLines[0]);  
  Matrix<Tcomp> EDBCMatrix = BuildMeasurementMatrix(la, lb);  
  //std::cerr << "(EstimateMotor) EDBCMatrix(1):\n" << EDBCMatrix << std::endl;  

  /* Matrix<double> M(8,1);
  LineToMatrix(M, firstLines[2]);
  std::cerr << "(EstimateMotor) firstLines[2]:\n" << M << std::endl; */

  // Add the remaining line pairs
  Matrix<Tcomp> B;
  for (register int i = 1; i < numLines; i++) {  
    LineToMatrix6(la, firstLines[i]);
    LineToMatrix6(lb, lastLines[i]);
    B = BuildMeasurementMatrix(la, lb);	
    EDBCMatrix.insertRow(6*i, B);
	//if (i == 2)
	  //std::cerr << "(EstimateMotor) EDBCMatrix(i):\n" << EDBCMatrix << std::endl;
  }  
  //std::cerr << "EDBCMatrix done" << std::endl;
  //std::cerr << "(EstimateMotor) EDBCMatrix(2):\n" << EDBCMatrix << std::endl;
  
  // Perform the SVD
  Matrix<double> v7(8,1), v8(8,1);
  //LastEDBCMatrix = EDBCMatrix;
  //std::cerr << "Making the SVD" << std::endl;
  SmallestRightSV( EDBCMatrix, v8, v7 );
  //v7 = -1.0 * v7;
  //std::cerr << "Finished SVD" << std::endl;
  
  // Solve the quadratic equation
  Matrix<Tcomp> u1 = v7.extract(0,0, 4,1), v1 = v7.extract(4,0, 4,1);
  Matrix<Tcomp> u2 = v8.extract(0,0, 4,1), v2 = v8.extract(4,0, 4,1);
  //std::cerr << "u1:\n" << u1 << std::endl;
  //std::cerr << "v1:\n" << v1 << std::endl;
  //std::cerr << "u2:\n" << u2 << std::endl;
  //std::cerr << "v2:\n" << v2 << std::endl;

  double k1 = (u1.T()*v1)[0][0];
  double k2 = (u1.T()*v2 + u2.T()*v1)[0][0];
  double k3 = (u2.T()*v2)[0][0];
  //std::cerr << "k1: " << k1 << ", k2: " << k2 << ", k3: " << k3 << std::endl;
  // Find the values of s
  double disc = k2*k2 - 4.0*k1*k3;
  if (disc < 0) {
    std::cerr << "ERROR, unable to solve quadratic equation; discriminant is lower than 0" << std::endl;
    return clifford(dim_of_algebra);
  }
  disc = sqrt( disc  );
  //std::cerr << "disc: " << disc << std::endl;
  double s1 = (- k2 + disc) / (2.0*k1);
  double s2 = (- k2 - disc) / (2.0*k1);
  // Compute the values of:
  double val1 = s1*s1*(u1.T()*u1)[0][0] + 
  			  2*s1*(u1.T()*u2)[0][0] +
  			  (u2.T()*u2)[0][0];
  double val2 = s2*s2*(u1.T()*u1)[0][0] + 
  			  2*s2*(u1.T()*u2)[0][0] +
  			  (u2.T()*u2)[0][0];  
  // Choose the largest value
  double largest, s;
  if (val1 > val2) {
    largest = val1; s = s1;
  } else {
    largest = val2; s = s2;
  }
  if (largest == 0) std::cerr << "LARGEST == 0!!!" << std::endl;
  // Solve for l2 (eq 36):
  double l2 = sqrt( 1 / largest );  
  double l1 = l2 * s;  
  //std::cerr << "l2: " << l2 << ", l1: " << l1 << std::endl;  
  Matrix<double> EstMotorM = l1 * v7 + l2 * v8;
  //std::cerr << "EstMotorM:\n" << EstMotorM << std::endl;
  
  // Check
  /*
  std::cerr << "v7:\n" << v7 << std::endl;
  std::cerr << "v8:\n" << v8 << std::endl;
  std::cerr << "k1: " << k1 << ", k2: " << k2 << ", k3: " << k3 << std::endl;
  std::cerr << "disc: " << disc << std::endl;
  std::cerr << "k2*k2: " << k2*k2 << std::endl;
  std::cerr << "-4.0*k1*k3: " << -4.0*k1*k3 << std::endl;
  std::cerr << "k2*k2 - 4.0*k1*k3: " << k2*k2 - 4.0*k1*k3 << std::endl;
  std::cerr << "sqrt( k2*k2 - 4.0*k1*k3 ): " << sqrt( k2*k2 - 4.0*k1*k3 ) << std::endl;;
  
  //std::cerr << "s1: " << s1 << ", s2: " << s2 << std::endl;
  //std::cerr << "(- k2 + disc): " << (- k2 + disc) << std::endl;
  std::cerr << "2.0*k1: " << 2.0*k1 << std::endl;
  std::cerr << "val1: " << val1 << ", val2: " << val2 << std::endl;
  //std::cerr << "l1: " << l1 << ", l2: " << l2 << std::endl;
  //std::cerr << "EstMotorM:\n" << EstMotorM << std::endl;
  std::cerr << "EDBCMatrix * EstMotorM:\n" << EDBCMatrix * EstMotorM << std::endl;
  */
  
  // Convert the vector to a real motor and return it			  
  return MotorToClifford( EstMotorM );
}

// Estimates a motor using line observations with the Daniliidis-Bayro algorithm
clifford EstimateMotor(clifford *firstLines, clifford *lastLines, int numLines, double threshold) {
  // Initialization of the measurement matrix
  Matrix<Tcomp> la(6,1), lb(6,1);
  LineToMatrix6(la, firstLines[0]);
  LineToMatrix6(lb, lastLines[0]);  
  Matrix<Tcomp> EDBCMatrix = BuildMeasurementMatrix(la, lb);
  //std::cerr << "(EstimateMotor) EDBCMatrix(1):\n" << EDBCMatrix << std::endl;  

  // Add the remaining line pairs
  Matrix<Tcomp> B;
  for (register int i = 1; i < numLines; i++) {  
    LineToMatrix6(la, firstLines[i]);
    LineToMatrix6(lb, lastLines[i]);
    B = BuildMeasurementMatrix(la, lb);
    EDBCMatrix.insertRow(6, B);
  }  
  std::cerr << "EDBCMatrix done" << std::endl;
  //std::cerr << "(EstimateMotor) EDBCMatrix(2):\n" << EDBCMatrix << std::endl;
  
  // Perform the SVD
  Matrix<double> v7(8,1), v8(8,1);
  LastEDBCMatrix = EDBCMatrix;
  std::cerr << "Making the SVD" << std::endl;
  int nValues = SmallerThanRightSV( EDBCMatrix, v7, v8, threshold );
  std::cerr << "Finished SVD" << std::endl;
  
  Matrix<double> EstMotorM(8,1);
  if (nValues == 0) {
    std::cerr << "ERROR: Estimation impossible, no singular values lower than threshold" << std::endl;
  } else if (nValues == 1) {
    std::cerr << "WARNING: Estimation based only on one singular value" << std::endl;
    EstMotorM = v7;
  } else if (nValues == 2) {
    // Solve the quadratic equation
    Matrix<Tcomp> u1 = v7.extract(0,0, 4,1), v1 = v7.extract(4,0, 4,1);
    Matrix<Tcomp> u2 = v8.extract(0,0, 4,1), v2 = v8.extract(4,0, 4,1);
    double k1 = (u1.T()*v1)[0][0];
    double k2 = (u1.T()*v2 + u2.T()*v1)[0][0];
    double k3 = (u2.T()*v2)[0][0];
    // Find the values of s
    double disc = sqrt( k2*k2 - 4.0*k1*k3 );
    double s1 = (- k2 + disc) / 2.0*k1;
    double s2 = (- k2 - disc) / 2.0*k1;
    // Compute the values of:
    double val1 = s1*s1*(u1.T()*u1)[0][0] + 
    			  2*s1*(u1.T()*u2)[0][0] +
    			  (u2.T()*u2)[0][0];
    double val2 = s2*s2*(u1.T()*u1)[0][0] + 
    			  2*s2*(u1.T()*u2)[0][0] +
    			  (u2.T()*u2)[0][0];  
    // Choose the largest value
    double largest, s;
    if (val1 > val2) {
      largest = val1; s = s1;
    } else {
      largest = val2; s = s2;
    }
    if (largest == 0) std::cerr << "LARGEST == 0!!!" << std::endl;
    // Solve for l2 (eq 36):
    double l2 = sqrt( 1 / largest );
    double l1 = l2 * s;  
    EstMotorM = l1 * v7 + l2 * v8;
  }
  
  // Check
  /*
  std::cerr << "v7:\n" << v7 << std::endl;
  std::cerr << "v8:\n" << v8 << std::endl;
  std::cerr << "k1: " << k1 << ", k2: " << k2 << ", k3: " << k3 << std::endl;
  std::cerr << "disc: " << disc << std::endl;
  std::cerr << "k2*k2: " << k2*k2 << std::endl;
  std::cerr << "-4.0*k1*k3: " << -4.0*k1*k3 << std::endl;
  std::cerr << "k2*k2 - 4.0*k1*k3: " << k2*k2 - 4.0*k1*k3 << std::endl;
  std::cerr << "sqrt( k2*k2 - 4.0*k1*k3 ): " << sqrt( k2*k2 - 4.0*k1*k3 ) << std::endl;;
  
  //std::cerr << "s1: " << s1 << ", s2: " << s2 << std::endl;
  //std::cerr << "(- k2 + disc): " << (- k2 + disc) << std::endl;
  std::cerr << "2.0*k1: " << 2.0*k1 << std::endl;
  std::cerr << "val1: " << val1 << ", val2: " << val2 << std::endl;
  //std::cerr << "l1: " << l1 << ", l2: " << l2 << std::endl;
  //std::cerr << "EstMotorM:\n" << EstMotorM << std::endl;
  std::cerr << "EDBCMatrix * EstMotorM:\n" << EDBCMatrix * EstMotorM << std::endl;
  */
  
  // Convert the vector to a real motor and return it			  
  return MotorToClifford( EstMotorM );
}

// Estimates a motor using line observations with the Daniliidis-Bayro algorithm
clifford EstimateMotor2(clifford *firstLines, clifford *lastLines, int numLines) {
  // Initialization of the measurement matrix
  Matrix<Tcomp> la(6,1), lb(6,1);
  LineToMatrix6(la, firstLines[0]);
  LineToMatrix6(lb, lastLines[0]);  
  Matrix<Tcomp> EDBCMatrix = BuildMeasurementMatrix(la, lb);
  //std::cerr << "(EstimateMotor) EDBCMatrix:\n" << EDBCMatrix << std::endl;    

  // Add the remaining line pairs
  Matrix<Tcomp> B;
  for (register int i = 1; i < numLines; i++) {  
    LineToMatrix6(la, firstLines[i]);
    LineToMatrix6(lb, lastLines[i]);
    B = BuildMeasurementMatrix(la, lb);
    EDBCMatrix.insertRow(6, B);
  }  
  //std::cerr << "(EstimateMotor) EDBCMatrix:\n" << EDBCMatrix << std::endl;
  
  // Perform the SVD
  Matrix<double> v7(8,1), v8(8,1);
  Matrix<Tcomp> T = NormalizeMeasurementMatrix( EDBCMatrix );
  SmallestRightSV( EDBCMatrix, v7, v8 );
  
  // Solve the quadratic equation
  Matrix<Tcomp> u1 = v7.extract(0,0, 4,1), v1 = v7.extract(4,0, 4,1);
  Matrix<Tcomp> u2 = v8.extract(0,0, 4,1), v2 = v8.extract(4,0, 4,1);
  double k1 = (u1.T()*v1)[0][0];
  double k2 = (u1.T()*v2 + u2.T()*v1)[0][0];
  double k3 = (u2.T()*v2)[0][0];
  // Find the values of s
  double disc = sqrt( k2*k2 - 4*k1*k3 );
  double s1 = (- k2 + disc) / 2*k1;
  double s2 = (- k2 - disc) / 2*k1;
  // Compute the values of:
  double val1 = s1*s1*(u1.T()*u1)[0][0] + 
  			  2*s1*(u1.T()*u2)[0][0] +
  			  (u2.T()*u2)[0][0];
  double val2 = s2*s2*(u1.T()*u1)[0][0] + 
  			  2*s2*(u1.T()*u2)[0][0] +
  			  (u2.T()*u2)[0][0];  
  // Choose the largest value
  double largest, s;
  if (val1 > val2) {
    largest = val1; s = s1;
  } else {
    largest = val2; s = s2;
  }
  // Solve for l2 (eq 36):
  double l2 = sqrt( 1 / largest );
  double l1 = l2 * s;  
  Matrix<double> EstMotorM = l1 * v7 + l2 * v8;
  // De-normalize result
  EstMotorM = T * EstMotorM;
  
  // Convert the vector to a real motor and return it			  
  return MotorToClifford( EstMotorM );
}

/*
Matrix<Tcomp> &EstimateH2DFromLines(Matrix<Tcomp> *pBefore, Matrix<Tcomp> *pAfter, int nLines) {
  Matrix<Tcomp> c1, c2
  // Calc the centroid of the lines
}
*/

// ********************* Faugeras and Zhang's analytical method for motion estimation using lines ********************* //
Matrix<Tcomp> MakeAi(Matrix<Tcomp> la, Matrix<Tcomp> lb) {
//Matrix<Tcomp> &MakeAi(Matrix<Tcomp> la, Matrix<Tcomp> lb) {
  Matrix<Tcomp> ui = la.extract(3,0, 3,1), uip = lb.extract(3,0, 3,1);
  Matrix<Tcomp> zeros(1,1);
  zeros.insertCol( 1, (ui - uip).T() );
  
  Matrix<Tcomp> row2 = ui.x() + uip.x();
  row2.insertCol( 0, ui - uip ); // In the original this was uip - ui, but since we are not using quaternions but bivectors the sign changes  
  zeros.insertRow( 1, row2 );
  
  Matrix<Tcomp> result(4,4);
//  Matrix<Tcomp> *result = new Matrix<Tcomp>(4,4);
  for (register int i = 0; i < 4; i++)
    for (register int j = 0; j < 4; j++)
      result.data[i][j] = zeros[i][j];
//      result->data[i][j] = zeros[i][j];
      
  return result;
//  return *result;
}

clifford AnalyticalEstimateRotor(clifford *firstLines, clifford *lastLines, int nLines) {
  Matrix<Tcomp> Ai(4,4), A(4,4), la(6,1), lb(6,1);
  register int i;
  for (i = 0; i < nLines; i++) {
    LineToMatrix6( la, firstLines[i] );
    LineToMatrix6( lb, lastLines[i] );
    
    Ai = MakeAi( la, lb );
    A = A + (Ai.T()*Ai);
  }
  // Calc rotation
  Matrix<Tcomp> R = MatrixSolveSVDZero(A);
  return R[0][0]*e0 + R[1][0]*e23 - R[2][0]*e13 + R[3][0]*e12;  
}

clifford AnalyticalEstimatePureTrans(clifford *firstLines, clifford *lastLines, int nLines) {
  // Determine the translation, assume rotation is identity
  Matrix<Tcomp> la(6,1), lb(6,1);
  Matrix<Tcomp> uip(3,1), di(3,1), dip(3,1);
  Matrix<Tcomp> M1(3,3), M2(3,1), Temp(3,3), TempT(3,3);  
  clifford dc(dim_of_algebra);
  for (register int i = 0; i < nLines; i++) {
    LineToMatrix6( la, firstLines[i] );
    LineToMatrix6( lb, lastLines[i] );
    //ui = la.extract(3,0, 3,1); 
    di = la.extract(0,0, 3,1);
    uip = lb.extract(3,0, 3,1); dip = lb.extract(0,0, 3,1);
    Temp = uip.x(); TempT = Temp.T();
    M1 = M1 + (Temp*TempT);
    M2 = M2 + TempT*(dip - di);
  }
  Matrix<Tcomp> T = M1.inv() * M2;
  //std::cerr << "Translation:\n" << T << std::endl;  
  return makeTranslator(T);
}

clifford AnalyticalEstimateMotor(clifford *firstLines, clifford *lastLines, int nLines) {
  Matrix<Tcomp> Ai(4,4), A(4,4), la(6,1), lb(6,1);
  register int i;
  for (i = 0; i < nLines; i++) {
    LineToMatrix6( la, firstLines[i] );
    LineToMatrix6( lb, lastLines[i] );
    
    Ai = MakeAi( la, lb );
    A = A + (Ai.T()*Ai);
  }
  // Calc rotation
  Matrix<Tcomp> R = MatrixSolveSVDZero(A);
  clifford Rotor = R[0][0]*e0 + R[1][0]*e23 - R[2][0]*e13 + R[3][0]*e12;
  clifford invRotor = inverse(Rotor);
  
  // Determine the translation
  Matrix<Tcomp> ui(3,1), uip(3,1), di(3,1), dip(3,1), Rdi(3,1);
  Matrix<Tcomp> M1(3,3), M2(3,1), Temp(3,3), TempT(3,3);  
  clifford dc(dim_of_algebra);
  for (i = 0; i < nLines; i++) {
    LineToMatrix6( la, firstLines[i] );
    LineToMatrix6( lb, lastLines[i] );
    ui = la.extract(3,0, 3,1); di = la.extract(0,0, 3,1);
    uip = lb.extract(3,0, 3,1); dip = lb.extract(0,0, 3,1);
    Temp = uip.x(); TempT = Temp.T();
    M1 = M1 + (Temp*TempT);        

    dc.init(0);
    dc.v[1] = di[0][0];
    dc.v[2] = di[1][0];
    dc.v[3] = di[2][0];   
    dc = Rotor * dc * invRotor;
    Rdi[0][0] = dc.v[1];
    Rdi[1][0] = dc.v[2];
    Rdi[2][0] = dc.v[3];   
    M2 = M2 + TempT*(dip - Rdi);
  }
  Matrix<Tcomp> T = M1.inv() * M2;
  //std::cerr << "Rotation:\n" << R << std::endl;
  //std::cerr << "Translation:\n" << T << std::endl;
  
  return makeTranslator(T) * Rotor;
}

// Miguel Bernal
// Devuelve en versor[] un vector con los posibles versores que hacen 
// la ecuancion     despues = V * antes * ~V
// tipoVersor -> el tipo de versor buscado
// y normaliza = true -> normalisa el versor a   V * ~V = 1
// el versor[0] casi siempre es el mejor.
char getVersor(const clifford &antes, const clifford &despues, clifford *versor,
		int tipoVersor, bool normaliza ) {
  Matrix<Tcomp> Ma, dM, M, A;
  //clifford versor[8];
  clifford verTmp;
  double escalar=1.0;
  /* despues = V * antes * ~V;  
   * V * antes - despues *V = 0 
   * Ma * VERSOR[i] - dM * VERSOR[i] = 0
   * (MA - dM) * VERSOR[i] = 0     */
  dM = getMVMatrix(despues);
  Ma = getMVMatrix(antes,false);
  M  = Ma-dM;

  A = M.subMatrix(MASK_ALL_G410, tipoVersor);
  //A = despreciaM(A);
  
  unsigned short sv;
  short mFil = A.getNumOfRows(); 
  short mCol = A.getNumOfCols();
  char nVersor=0;
  Matrix<Tcomp> U(mFil,mCol), D(mCol,1), V(mCol,mCol);

  SVDcmp(A,U,D,V);

  D=despreciaM(D);
  V=despreciaM(V);

  for(sv=0;sv<mCol;sv++){
    if ( 0 == D.data[sv][0] ){
      versor[nVersor].setM( V.subCol( sv ), tipoVersor);
      if (normaliza) {
        verTmp = versor[nVersor] * reverseConj( versor[nVersor] );
	escalar=verTmp.v[0];
	escalar=sqrt(escalar);
	//if (escalar != nan )
	  versor[nVersor]=versor[nVersor] / escalar;
      }
      nVersor++;
    }
  }
  return (nVersor);
}


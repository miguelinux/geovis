#include "MeschachIntf.h"

//using namespace MeschachIntf;

// Ur must have rows x rows space
// Vr must have cols x cols space
// Dr must have max(rows,cols) rows

void MeschachIntf::SVD(Matrix<double> &M, Matrix<double> &Ur, Matrix<double> &Dr, Matrix<double> &Vr) {
  int rows = M.getNumOfRows(), cols = M.getNumOfCols();
  double **x = new (double *)[rows];
  register int i,j;
  
  for (i = 0; i < rows; i++) {
    x[i] = new double[cols];
  }
  
  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      x[i][j] = M[i][j];
//      std::cerr << x[i][j] << " ";
    }
//    std::cerr << std::endl;
  }
   
  
  double **U = new (double *)[rows];
  for (i = 0; i < rows; i++) U[i] = new double[rows];
  
  double **V = new (double *)[cols];
  for (i = 0; i < cols; i++) V[i] = new double[cols];
  
  int dsize = rows > cols ? rows : cols;
  int dsizemin = rows < cols ? rows : cols;
  double *D = new double[ dsize ];
  
  Meschach::svd3(x, rows,cols, U,D,V);
  
  //std::cerr << "U:\n" << std::endl;
  for (i = 0; i < rows; i++) {
    for (j = 0; j < rows; j++) {      
      Ur[j][i] = U[i][j];
      //std::cerr << U[i][j] << " ";
    }
    //std::cerr << std::endl;
  }

  //std::cerr << "V:\n" << std::endl;
  for (i = 0; i < cols; i++) {
    for (j = 0; j < cols; j++) {      
      Vr[j][i] = V[i][j];
      //std::cerr << V[i][j] << " ";
    }
    //std::cerr << std::endl;
  }
  
  //std::cerr << "D:\n" << std::endl;
  for (i = 0; i < dsizemin; i++) {
    //std::cerr << D[i] << " ";
    Dr[i][i] = D[i];
  }
 

  for (i = 0; i < cols; i++) delete[] V[i];
  delete []V;
  
  for (i = 0; i < rows; i++) {
    delete[] x[i];
    delete[] U[i];
  }
  delete[] x;
  delete[] D;
  delete[] U;
}

void MeschachIntf::QRF(Matrix<double> &M, Matrix<double> &Qr, Matrix<double> &Rr) {
  int rows = M.getNumOfRows(), cols = M.getNumOfCols();
  double **x = new (double *)[rows];
  register int i,j;
  
  for (i = 0; i < rows; i++) {
    x[i] = new double[cols];
  }
  
  //std::cerr << "x:\n" << std::endl;
  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      x[i][j] = M[i][j];
      //std::cerr << x[i][j] << " ";
    }
    //std::cerr << std::endl;
  }
   
  
  double **Q = new (double *)[rows];
  for (i = 0; i < rows; i++) Q[i] = new double[rows];
  
  double **R = new (double *)[rows];
  for (i = 0; i < rows; i++) R[i] = new double[cols];
  
  Meschach::qrf(x, rows,cols, Q,R);
  
//  std::cerr << "Q:\n" << std::endl;
  for (i = 0; i < rows; i++) {
    for (j = 0; j < rows; j++) {      
      Qr[i][j] = Q[i][j];
      //std::cerr << Q[i][j] << " ";
    }
    //std::cerr << std::endl;
  }

  //std::cerr << "R:\n" << std::endl;
  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {      
      Rr[i][j] = R[i][j];
      //std::cerr << R[i][j] << " ";
    }
    //std::cerr << std::endl;
  }
  
  for (i = 0; i < rows; i++) {
    delete[] x[i];
    delete[] Q[i];
    delete[] R[i];
  }
  delete[] x;
  delete[] Q;
  delete []R;
}

double MeschachIntf::Max(Matrix<double> &M, int *index) {
	//std::cerr<<"Entrando a Max... recibo M:\n"<<M<<std::endl;
  int rows = M.getNumOfRows(), cols = M.getNumOfCols();
  if(cols!=1) {
	  std::cerr<<"Wrong input. Max function only accepts vectors"<<std::endl;
	  return -100000;
  }
  double *x = new double[rows];
 
  //std::cerr << "x:\n" << std::endl;
  for (int i = 0; i < rows; i++) {
      x[i] = M[i][0];
      //std::cerr << x[i] << " ";
      //std::cerr << std::endl;
  }
  
  //std::cerr<<"Llamando a Meschach::MAxE()....\t";
  //double maximum = Meschach::MaxE(x, rows, index);
  //std::cerr<<"Regresé del MaxE()"<<std::endl;
  //delete[] x;
  //return maximum;
  return Meschach::MaxE(x, rows, index);  
  
}

double MeschachIntf::Min(Matrix<double> &M, int *index) {
	//std::cerr<<"Entrando a Max... recibo M:\n"<<M<<std::endl;
  int rows = M.getNumOfRows(), cols = M.getNumOfCols();
  if(cols!=1) {
	  std::cerr<<"Wrong input. Min function only accepts vectors"<<std::endl;
	  return -100000;
  }
  double *x = new double[rows];
 
  //std::cerr << "x:\n" << std::endl;
  for (int i = 0; i < rows; i++) {
      x[i] = M[i][0];
      //std::cerr << x[i] << " ";
      //std::cerr << std::endl;
  }
  
  //std::cerr<<"Llamando a Meschach::MAxE()....\t";
  //double maximum = Meschach::MaxE(x, rows, index);
  //std::cerr<<"Regresé del MaxE()"<<std::endl;
  //delete[] x;
  //return maximum;
  return Meschach::MinE(x, rows, index);  
  
}

Matrix<double> MeschachIntf::MatrixSolveSVDZero(Matrix<double> A) {
  int n = A.getNumOfCols(), m = A.getNumOfRows();
  Matrix<double> x(n,1);
  Matrix<double> u(m,m), w(m,n), v(n,n);
  MeschachIntf::SVD(A, u, w, v);

  int minpos = 0;
  int minsize = m < n ? m : n;
  double min = w[0][0];
  for(int i = 1; i < minsize; i++)
    if(w[i][i] < min) {
      min = w[i][i];
      minpos = i;
	}
  x = v.extract(0, minpos, n, 1);	

  bool trivial = true;
  double ROUNDOFF_ERR = 0.00000000000001f;
  for (register int i = 0; i < n; i++) 
    if (fabs(x[i][0]) > ROUNDOFF_ERR) {trivial = false; break;}
  if (!trivial)
    return x;

  std::cerr << "Trivial solution for system AX=0, returning the second smallest singular value \n";
  std::cerr << x;
  
  double min2 = w[0][0];
  for(int i = 1; i < minsize; i++)
    if(w[i][i] < min2) {
      if(w[i][i] != min) {
        min = w[i][i];
        minpos = i;
  	}
	}
  x = v.extract(0, minpos, n, 1);	
  return x;
}

Matrix<double> MeschachIntf::MatrixSolveSVDZero(Matrix<double> A, int Pos) {
  int n = A.getNumOfCols(), m = A.getNumOfRows();
  Matrix<double> x(n,1);
  Matrix<double> u(m,m), w(m,n), v(n,n);
  MeschachIntf::SVD(A, u, w, v);

  int minsize = m < n ? m : n;
  int minpos = minsize - Pos;
  x = v.extract(0, minpos, n, 1);	

  return x;
}

void MeschachIntf::MatrixSolveSVD(Matrix<double> A, Matrix<double> b, Matrix<double> &x) {
  int n = A.getNumOfCols(), m = A.getNumOfRows();
  Matrix<double> u(m,m), w(m,n), v(n,n);
  MeschachIntf::SVD(A, u, w, v);

  //To find the maximun singular value of D
  int maxpos = 0;
  int minsize = m < n ? m : n;
  int maxsize = m > n ? m : n;
  double max = w[0][0];
  for(int i = 1; i < minsize; i++)
    if(w[i][i] > max) {
      max = w[i][i];
      maxpos = i;
	}
  double tolerance = maxsize * max * EPS;

  x = v * w.dinv(tolerance) * u.T() * b;  //The solution for AX = B is X = A.pinv() * B. If A = U D V.T(), A.pinv() = V * D.dinv() * U.T()
}


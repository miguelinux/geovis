#ifndef MATRIX_H
#define MATRIX_H
#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

//#include <conio.h>
//#include "G410.h"

#define ROUNDOFF_ERROR 0.00000000000001
#define EPS 2.22044604925031e-16

/********** Cuenta los bits **********/
#define BITCOUNT(x)     (((BX_(x)+(BX_(x)>>4)) & 0x0F0F0F0F) % 255)
#define BX_(x)          ((x) - (((x)>>1)&0x77777777) \
                             - (((x)>>2)&0x33333333) \
                             - (((x)>>3)&0x11111111))

#define MASK_1		0x80000000

template <class Type>
class Matrix {
  private:
    int rows, cols;

  public:
    Type **data;

  // ************** CONSTRUCTORS ************** //
  // WARNING, this constructor is only for uninitalized matrices, it does not allocate any memory.
  Matrix() {
    rows = cols = 0;
  }
  
  Matrix(int r, int c) {
    int i,j;
    data = new Type *[r];
    rows = r; cols = c;
    for (i = 0; i < rows; i++) {
      data[i] = new Type[c];
      for (j = 0; j < cols; j++)
        data[i][j] = 0;
    }
  }
  
  Matrix(const Matrix &x) {
    int r = x.getNumOfRows(), c = x.getNumOfCols();
    int i, j;
    data = new Type *[r];
    rows = r; cols = c;
    for (i = 0; i < rows; i++) {
      data[i] = new Type[c];
      for (j = 0; j < cols; j++)
        data[i][j] = x.data[i][j];
    }
  }

  Matrix( int r,  int c,  Type** Data) {
    rows = r; cols = c;
    int i, j;
    data = new Type *[rows];
    for (i = 0; i < rows; i++) {
      data[i] = new Type[cols];
      for (j = 0; j < cols; j++)
        data[i][j] = Data[i][j];
    }
  }
  
  // ************** DESTRUCTOR ************** //
  ~Matrix() {
    int i;

    for (i = 0; i < rows; i++) {
      delete [] data[i];
      data[i] = NULL;
    }

    if(rows != 0)
      delete []data;
    data = NULL;
  }

  int getNumOfRows() const { return rows; }
  int getNumOfCols() const { return cols; }

  void interchangeRows(int i, int j) {
    Type temp;
    for (register int k = 0; k < cols; k++) {
      temp = data[i][k]; data[i][k] = data[j][k]; data[j][k] = temp;
    }
  }

  double norm() {
    double temp = 0;
    for (register int i = 0; i < rows; i++) 
      for (register int j = 0; j < cols; j++) {
        temp += data[i][j] * data[i][j]; 
      }
    temp = sqrt(temp);
    return temp;
  }
    
  //norm_inf(X) is the infinity norm of X, the largest row sum.
  double norm_inf() {
    double temp = 0, sum_row = 0;
    for (register int i = 0; i < rows; i++) {
      sum_row = 0;
      for (register int j = 0; j < cols; j++) {
        sum_row += data[i][j]; 
      }
      if (sum_row > temp) temp = sum_row;
    }
    return temp;
  }

  // ************** DOT ************** //
  Type dot(const Matrix X) {
    Type result;
    int i;
    result = 0.0;
    if (rows != 1) {
  	for (i = 0; i < rows; i++)
        result = result + X.data[i][0]*data[i][0];    
    } else {
      for (i = 1; i <= cols; i++)
        result = result + X.data[0][i]*data[0][i];    
    }
    return result;
  }
  
  // ************** CROSS ************** //
  Matrix cross(const Matrix X) {
    Matrix result;
    
    if (cols == 3) {
      result = Matrix(1,3);
      result.data[0][0] =   data[0][1]*X.data[0][2] - data[0][2]*X.data[0][1];    
      result.data[0][1] = -(data[0][0]*X.data[0][2] - data[0][2]*X.data[0][0]);    
      result.data[0][2] =   data[0][0]*X.data[0][1] - data[0][1]*X.data[0][0];    
    } else {
      result = Matrix(3,1);
      result.data[0][0] =   data[1][0]*X.data[2][0] - data[2][0]*X.data[1][0];    
      result.data[1][0] = -(data[0][0]*X.data[2][0] - data[2][0]*X.data[0][0]);    
      result.data[2][0] =   data[0][0]*X.data[1][0] - data[1][0]*X.data[0][0];    
    }	
    
    return result;
  }  
  
  Matrix T() {
    Matrix result(cols, rows);
    for (register int i = 0; i < rows; i++)
      for (register int j = 0; j < cols; j++)
        result.data[j][i] = data[i][j];
    return result;
  }
  
  Matrix x() {
    if (rows == 3 && cols == 1) {
      Matrix result(3,3);
      result.data[0][1] = -data[2][0];
      result.data[1][0] =  data[2][0];
      result.data[0][2] =  data[1][0];
      result.data[2][0] = -data[1][0];
      result.data[1][2] = -data[0][0];
      result.data[2][1] =  data[0][0];
      return result;
    } else if (rows == 1 && cols == 3) {
      Matrix result(3,3);
      result.data[0][1] = -data[0][2];
      result.data[1][0] =  data[0][2];
      result.data[0][2] =  data[0][1];
      result.data[2][0] = -data[0][1];
      result.data[1][2] = -data[0][0];
      result.data[2][1] =  data[0][0];
      return result;       
    } else {
      std::cerr << "This is NOT a 3-vector! The []x operator is not defined" << std::endl;
      return Matrix(3,3);
    }      
  }
     
  // ************** ROT90 ************** //
  Matrix rot90(const Matrix X) {
    int i,j;
    int XCols = X.getNumOfCols();
    int XRows = X.getNumOfRows();
     
    Matrix result(XRows, XCols);
    
    for (i = 0; i < XRows; i++) 
      for (j = 0; j < XCols; j++) { 
        result.data[i][j] = X.data[j][i];
      }
    return result;
  }
  
  void setZero() { 
    for (register int i = 0; i < rows; i++)
      for (register int j = 0; j < cols; j++)
        data[i][j] = 0;
  }

  // added by Jorge Rivera on april 10th 2003  
  void setOnes() 
  { 
    for (register int i = 0; i < rows; i++)
      for (register int j = 0; j < cols; j++)
        data[i][j] = 1;
  } 

  // added by Miguel Bernal on march 30th 2005
  void setMinusOne() 
  { 
    for (register int i = 0; i < rows; i++)
      for (register int j = 0; j < cols; j++)
        data[i][j] = -1;
  } 

/**********************************************************************/
// ************** UNIFORM RANDOM NUMBER GENERATOR ************** //
void InitRand() {
	srand( (unsigned )time(NULL) );
}

double Random() {
	return rand() / (RAND_MAX + 1.0);
}

// ************** GAUSSIAN RANDOM NUMBER GENERATOR ************** //
double RandomN(double eta, double sigma) {
	double s = 0;
	for (register int i = 0; i < 12; i++)
		s += ((rand() / (1.0 + RAND_MAX)) - 0.5);
	return s*sigma + eta;
}
/**********************************************************************/

void setRandN() {
	InitRand();
	for (register int i = 0; i < rows; i++)
		for (register int j = 0; j < cols; j++)
			data[i][j] = RandomN(0,1);
}
  
  //end added by Jorge Rivera 

  static Matrix Id(int rows, int cols) {
    Matrix x(rows, cols);
    int j = rows < cols ? rows : cols;    
    for (register int i = 0; i < j; i++)
      x.data[i][i] = 1;
    return x;
  } 

  // ************** INVERSE ************** //
  Matrix dinv(double roundoff_error = ROUNDOFF_ERROR) {
	Matrix result = Matrix::Id(cols, rows);
    int i = rows < cols ? rows:cols;
    for (register int j = 0; j < i; j++)
      if (data[j][j] > roundoff_error)
        result.data[j][j] = 1.0f / data[j][j];
      else {
        result.data[j][j] = 0.0f;
      }
    return result; 
  }
  
  Matrix inv() {
	Matrix temp( *this );
	Matrix result = Matrix::Id(rows, cols);
	register int i,j,k;
	int RowWithLargest;
	Type Temp, Largest, pivot;

	// Fist step, make temp into the row-echelon form
	for (i = 0; i < rows; i++) {
	  // Select the largest non-zero element on column i
	  Largest = fabs(temp[i][i]); RowWithLargest = i;
	  for (j = i + 1; j < rows; j++) {
		Temp = fabs(temp[j][i]);
		if (Temp > Largest) {
		  Largest = Temp; RowWithLargest = j;
		}
	  }

	  // Proceed only if the largest is bigger than 0
	  if (Largest <= ROUNDOFF_ERROR) continue;
	  // Exchange rows if necessary
	  if (RowWithLargest != i) {
		temp.interchangeRows(i, RowWithLargest);
		result.interchangeRows(i, RowWithLargest);
	  }
	  
	  //std::cerr << temp << std::endl; 
	  //while(!kbhit()); getch();
	  pivot = temp[i][i];
	  // Make the i-th row 'unitary'
	  for (k = 0; k < cols; k++) {
		temp[i][k] /= pivot; 
		result.data[i][k] /= pivot;
	  }

	  // Substract all other rows	  
	  for (j = i + 1; j < rows; j++) {
		pivot = temp[j][i];
		for (k = 0; k < cols; k++) {
		  temp[j][k] -= pivot * temp[i][k];
		  result.data[j][k] -= pivot * result.data[i][k];
		}
	  } 

	} // for i

	//std::cerr << "Temp:\n" << temp << std::endl;
	//std::cerr << "Result:\n" << *result << std::endl;
	//while(!kbhit()); getch();

	// Look for a zero row... If there's any such row, it must be the last (because the
	// matrix is in row-echelon form...
	bool flag = true;
	j = rows - 1;
	for (k = 0; k < cols; k++)
	  if (fabs(temp[j][k]) > ROUNDOFF_ERROR) { flag = false; break; }
	  
	if (flag) { 
	  std::cerr << "No inverse, this is a singular matrix" << std::endl;
	  // Return zero matrix.
	  return Matrix(rows, cols);
	}

	// Now, apply the inverse of the row-echelon format to make temp unitary.
	for (i = rows - 1; i >= 0; i--) {
	  for (j = i - 1; j >= 0; j--) {
		pivot = temp[j][i];
		for (k = 0; k < cols; k++) {
		  temp[j][k] -= pivot * temp[i][k];
		  result.data[j][k] -= pivot * result.data[i][k];
		}
	  }
	}

	//std::cerr << "Temp:\n" << temp << std::endl;

	return result;
  }
  
  // ************** EXTRACT & INSERT ************** //
  Matrix extract(int firstrow, int firstcol, int rows, int cols) {
	Matrix result(rows, cols);
	for (register int i = firstrow; i < firstrow + rows; i++)
  	for (register int j = firstcol; j < firstcol + cols; j++)
  	  result.data[i-firstrow][j-firstcol] = data[i][j];
	return result;
  }

  void insertRow(int atRow, const Matrix X) {
	Type **temp = data;
    int i, j;
	int r, c, xrows = X.getNumOfRows(); // , xcols = X.getNumOfCols();
    r = rows + xrows; c = cols;
    data = new Type *[r];
    for (i = 0; i < r; i++) {
      data[i] = new Type[c];
      for (j = 0; j < cols; j++){
		if ( i < atRow )
          data[i][j] = temp[i][j];
		else if ( i >= atRow && i < atRow+xrows )
          data[i][j] = X.data[i-atRow][j];
		else 
  	    data[i][j] = temp[i-xrows][j];
  	}
    }

    for (i = 0; i < rows; i++) {
      delete [] temp[i];
      temp[i] = NULL;
    }
    
    delete []temp;
    temp = NULL;  

    rows = r; cols = c;
    
  }

  void insertCol(int atCol, const Matrix X) {
	Type **temp = data;
    int i, j;
	int r, c, xcols = X.getNumOfCols(); // xrows = X.getNumOfRows()
    r = rows; c = cols+xcols;
    rows = r; cols = c;
    data = new Type *[r];
    for (i = 0; i < rows; i++) {
      data[i] = new Type[c];
      for (j = 0; j < c; j++){
		if ( j < atCol )
          data[i][j] = temp[i][j];
		else if ( j >= atCol && j < atCol+xcols )
          data[i][j] = X.data[i][j-atCol];
		else 
  	    data[i][j] = temp[i][j-xcols];
  	}
    }

    for (i = 0; i < rows; i++) {
      delete [] temp[i];
      temp[i] = NULL;
    }
    
    delete []temp;
    temp = NULL;  
  }


  // ************** OPERATORS ****************** //   
  Matrix operator-() {
    Matrix result(rows, cols);
    
    for (register int i = 0; i < rows; i++) 
      for (register int j = 0; j < cols; j++) 
        result.data[i][j] = - data[i][j];
    return result;    
  }
  
  Matrix operator-(const Matrix X) {
    if (cols != X.getNumOfCols() && rows != X.getNumOfRows()) std::cerr << "Matrix dimensions must agree" << std::endl;

    Matrix result(rows, cols);
    
    for (register int i = 0; i < rows; i++)
      for (register int j = 0; j < cols; j++)
        result.data[i][j] = data[i][j] - X.data[i][j];
    return result;
  }
  
  Matrix operator+(const Matrix X) {
    if (cols != X.getNumOfCols() && rows != X.getNumOfRows()) std::cerr << "Matrix dimensions must agree" << std::endl;

    Matrix result(rows, cols);
    
    for (register int i = 0; i < rows; i++)
      for (register int j = 0; j < cols; j++)
        result.data[i][j] = X.data[i][j] + data[i][j];  
    
    return result;
  }
  
  Matrix operator*(const Matrix X) {
    int XCols = X.getNumOfCols();
    
    if (cols != X.getNumOfRows()) std::cerr << "Matrix multiplication size mismatch" << std::endl;
    
    Matrix result(rows, XCols);
    
    for (register int i = 0; i < rows; i++) // Select this' row
      for (register int k = 0; k < XCols; k++) { // Select X's col
        result.data[i][k] = 0;
        for (register int j = 0; j < cols; j++) // Iterate over row/col
          result.data[i][k] += data[i][j] * X.data[j][k];      
      }
    return result;
  }
  
  Matrix operator*(Type x) {
    Matrix result(rows, cols);
    
    for (register int i = 0; i < rows; i++) 
      for (register int j = 0; j < cols; j++)
        result.data[i][j] = data[i][j] * x;
        
    return result;
  }
  
  // Matrix / Scalar
  Matrix operator/(Type x) {
    Matrix result(rows, cols);
    
    for (register int i = 0; i < rows; i++) 
      for (register int j = 0; j < cols; j++) 
        result.data[i][j] = data[i][j] / x;
    return result;
  }
  
  // Matrix / Matrix
  Matrix operator/( Matrix x) {
    return (*this) * x.inv();
  }
     
  Matrix &operator=(const Matrix &x) {

	//	ADDED
	if ( this == &x ) 	//	the same class object
		return *this;

    // Allocate memory on destination if necessary...      
    if (rows == cols && rows == 0) {
  	rows = x.getNumOfRows(); cols = x.getNumOfCols();
      data = new Type *[rows];      
      for (register int i = 0; i < rows; i++) {
        data[i] = new Type[cols];
        for (register int j = 0; j < cols; j++)
          data[i][j] = x.data[i][j];
      }
      return *this;
    }
    
	//	ADDED IN CASE OF NEW DIMENSIONS
    if (rows != x.getNumOfRows()){
      //release memory
      for (register int i = 0; i < rows; i++)
        delete[] data[i];
      delete[] data;
      //allocate new memory and assing data
  	rows = x.getNumOfRows(); cols = x.getNumOfCols();
      data = new Type *[rows];      
      for (register int i = 0; i < rows; i++) {
        data[i] = new Type[cols];
        for (register int j = 0; j < cols; j++)
          data[i][j] = x.data[i][j];
      }
      return *this;
    }
    else {
      //release memory
      for (register int i = 0; i < rows; i++)
        delete[] data[i];
      //allocate new memory and assing data
  	rows = x.getNumOfRows(); cols = x.getNumOfCols();
      for (register int i = 0; i < rows; i++) {
        data[i] = new Type[cols];
        for (register int j = 0; j < cols; j++)
          data[i][j] = x.data[i][j];
      }
      return *this;
    }

    for (register int i = 0; i < rows; i++)
      for (register int j = 0; j < cols; j++)
        data[i][j] = x.data[i][j];
    
    return *this;    
  }
  
  Type *operator[](const int i) { return data[i]; }  

//added by Jorge Rivera on april 10th 2003
	//performs division element wise a.DivElemWise(b) -> r[i][j]= a[i][j]/b[i][j]
Matrix<Type> DivElemWise(const Matrix<Type> x) {
	int r = x.getNumOfRows(), c = x.getNumOfCols();		
	if(r!=getNumOfRows() || c!=getNumOfCols()) {
		std::cerr<<"Division element wise isn't posible... Matrices of diferent size"<<std::endl;
		return x;
	}
	Matrix<Type> result(r,c);
	for(int i=0; i<r; i++) {
		for(int j=0; j<c; j++) {
			result[i][j] = data[i][j] / x.data[i][j];
		}
	}
	return result;
}

 //sum elements of colums
Matrix<Type> sum() {
	int rows=getNumOfRows(), cols=getNumOfCols();
	Matrix<Type> sums(1,cols);
	for(int j=0; j<cols; j++) {
		Type tmp=0;
		for(int i=0; i<rows; i++) {
			tmp+=data[i][j];
		}
		sums[0][j]=tmp;
	}
	return sums;
}

int length() {
	if(getNumOfRows()>getNumOfCols())
		return getNumOfRows();
	else
		return getNumOfCols();
}

 //compute the square of each element.
Matrix<Type> Pow2ElemWise() {
	int rows = getNumOfRows(), cols = getNumOfCols();
	Matrix<Type> sqrmatrix(rows,cols);
	for(int i=0; i<rows; i++) 
		for(int j=0; j<cols; j++) {
			sqrmatrix[i][j] = data[i][j]*data[i][j];
		}
	return sqrmatrix;
}

 //compute the square root of each element.
Matrix<Type> sqrtElemWise() {
	int rows = getNumOfRows(), cols = getNumOfCols();
	Matrix<Type> sqrtm(rows,cols);
	for(int i=0; i<rows; i++) 
		for(int j=0; j<cols; j++) {
			sqrtm[i][j] = sqrt(data[i][j]);
		}
	return sqrtm;
}

 //compute the exponential of each element.
Matrix<Type> ExpElemWise() {
	int rows = getNumOfRows(), cols = getNumOfCols();
	Matrix<Type> expmatrix(rows,cols);
	for(int i=0; i<rows; i++) 
		for(int j=0; j<cols; j++) {
			expmatrix[i][j] = exp(data[i][j]);
		}
	return expmatrix;
}

Matrix<Type> AbsElemWise() {
	int rows = getNumOfRows(), cols = getNumOfCols();
	Matrix<Type> absmatrix(rows,cols);
	for(int i=0; i<rows; i++) 
		for(int j=0; j<cols; j++) {
			absmatrix[i][j] = abs(data[i][j]);
		}
	return absmatrix;	
}

//computes the standard deviation for each column of src
Matrix<Type> stdev() {
	int r,c;
	r = getNumOfRows(); c = getNumOfCols();
	Matrix<Type> medias(1,c), std_devs(1,c);
	medias = sum() / r;
	for(int i=0; i<r; i++) {
		for(int j=0; j<c; j++) {
			std_devs[0][j] += (data[i][j] - medias[0][j])*(data[i][j] - medias[0][j]) / r;
		}
	}
	std_devs = std_devs.sqrtElemWise();
	
	return std_devs;
	
}

//Matrix + Scalar --> result[i][j] = m[i][j] + scalar;
  Matrix operator+(Type s) {
    Matrix result(rows, cols);
    
    for (register int i = 0; i < rows; i++) 
      for (register int j = 0; j < cols; j++)
        result.data[i][j] = data[i][j] + s;
        
    return result;
  }


//end added by Jorge Rivera

//@ miguel
//Regresa una submatriz de acuerdo a la mascara en bits
//limitada a matrices de 32x32 -> Se puede generalizar 
//a mas grandes con varias mascaras
  Matrix<Type> subMatrix(int mascaraFil, int mascaraCol){
    short i, j, iFil=0, jCol=0;
    int mFil=mascaraFil, mCol=mascaraCol;
    i=BITCOUNT(mFil);
    j=BITCOUNT(mCol);
    if (i > rows) i=rows;
    if (j > cols) j=cols;
    Matrix<Type> mRes(i, j);
    for(i=0;i<rows;i++){
      if(mFil & MASK_1){
        mCol=mascaraCol;
        jCol=0;
        for(j=0;j<cols;j++){
          if(mCol & MASK_1){
	    mRes[iFil][jCol]=data[i][j];
	    jCol++;
	  }
	  mCol<<=1;
        }
        iFil++;
      }
      mFil<<=1;
    }
    return mRes;
  }

  //@ miguel
  // Regresa la columna de numero nCol
  Matrix<Type> subCol(unsigned short nCol){
    Matrix<Type> mRes(rows, 1);
    for(short i=0;i<rows;i++){
      mRes.data[i][0]=data[i][nCol];
    }
    return mRes;
  }

  //Sirve para devolver la diagonal de una matriz
  //Jaime Ortegon
  Matrix diag() {
     int nrows = cols < rows ? cols : rows;
     Matrix result(nrows,1);
     for (register int i = 0; i < nrows; i++)
	result.data[i][0] = data[i][i];
     return result;
  }

};  //End of Class Matrix<Type>

// compare two matrix for equal
template <class Type>
bool operator==(const Matrix<Type> y, const Matrix<Type> x) {
  int r = y.getNumOfRows(), c = y.getNumOfCols();
  int r1 = x.getNumOfRows(), c1 = x.getNumOfCols();
  
  if ( r != r1 || c != c1) return false; //not the same dimension
  
  for (register int i = 0; i < r; i++)
    for (register int j = 0; j < c; j++)
      if (y.data[i][j] != x.data[i][j]) return false;
  
  return true;
};

// Scalar * Matrix
template <class Type>
Matrix<Type> operator*(Type s, const Matrix<Type> x) {
  int r = x.getNumOfRows(), c = x.getNumOfCols();
  Matrix<Type> result(r,c);
  
  for (register int i = 0; i < r; i++)
    for (register int j = 0; j < c; j++)
      result.data[i][j] = s * x.data[i][j];
  
  return result;
};

// Scalar / Matrix = Scalar * inv(Matrix)
template <class Type>
Matrix<Type> operator/(int s, Matrix<Type> x) {
  if (s == 1)
    return x.inv();
  else
    return (Type)s * x.inv();
};

// Scalar / Matrix = Scalar * inv(Matrix)
template <class Type>
Matrix<Type> operator/(Type s, Matrix<Type> x) {
  return s * x.inv();
};

template <class Type>
std::ostream &operator<<(std::ostream &s, const Matrix<Type> x) {
  int i,j;
  
  for (i = 0; i < x.getNumOfRows(); i++) {
    s << "[ ";
    for (j = 0; j < x.getNumOfCols(); j++)
        s << x.data[i][j] << " ";
     s << "]\n";
   }
   return s;
};

/// Exponential of Matrix
template <class Type>
Matrix<Type> exp(const Matrix<Type> x) {
    // Scaling and squaring Pade' approximation of matrix exponential
    // Reference: See Golub and Van Loan, Matrix Computations, Section 11.3 (Algorithm 11.3-1.), p572-576.
  Matrix<Type> A = x;
  // Scale A by power of 2 so that its norm is < 1/2 .
  int exponent;
  frexp(A.norm_inf(),&exponent);
  int s = 0 > exponent+1 ? 0 : exponent+1;  
  A = A / pow(2,s);
  Matrix<Type> result;
  Matrix<Type> Id = Matrix<Type>::Id(A.getNumOfRows(), A.getNumOfCols());
  {
    const int q = 8;
    static Type c[q+1];
    if (c[0] != (Type)1.0 )
    {
      c[0] = (Type)1.0;
      for (register int k = 0; k != q; ++k)
        c[k+1] = c[k]*(q-k) / ((2*q-k)*(k+1));
    }
    Matrix<Type> A2 = A * A;
    Matrix<Type> A4 = A2 * A2;
    Matrix<Type> U  = c[0] * Id + A2 * c[2] + (c[4] * Id + A2 * c[6] + A4 * c[8]) *A4;
    Matrix<Type> AV = A * (c[1] * Id + A2 * c[3] + (c[5] * Id + A2 * c[7]) * A4);
    A2 = U + AV;
    A4 = U - AV;
    result = ( A2 ) / ( A4 );
  }
  for (register int k = 0; k != s; ++k)
    result = result * result;
  return result;
};

  /// Natural logarithm of Matrix
template <class Type>
Matrix<Type> log(const Matrix<Type> x) {
    // Scaled incomplete square root cascade and scaled Pade' approximation of log
    // Reference: S.H. Cheng, N.J. Higham, C.S. Kenney, & A.J. Laub, Approximating
    // the logarithm of a matrix to specified accuracy, SIAM Journal of Matrix Analysis
    // and Applications, 22, 2001, 1112--1125.
  int rows = x.getNumOfRows();
  int cols = x.getNumOfCols();
  Matrix<Type> A = x;
  Matrix<Type> result(rows,cols);
  Matrix<Type> Id = Matrix<Type>::Id(rows,cols);
  if ( x == result) { //In case of Zero Matrix.
    return result;
  }
  // Scale matrix towards norm(x) == 1
  const double scale = A.norm();
  const double logscale = log(scale);
//  return cascade_log(A / scale) * logscale;
  return cascade_log(A / scale) + Id*logscale;
};

  /// Incomplete square root cascade and scaled Pade' approximation of log
template<class Type>
Matrix<Type> cascade_log(const Matrix<Type> x) {
  int rows = x.getNumOfRows();
  int cols = x.getNumOfCols();
  Matrix<Type> Id = Matrix<Type>::Id(rows,cols);
  Matrix<Type> result(rows,cols);
  if ( x == result) { //In case of Zero Matrix.
    std::cerr << "The is a Zero Matrix its log is not Defined!!!!";
    return result;
  }
  Matrix<Type> Y = x;
  Matrix<Type> Em(rows,cols);
  //Matrix<Type> E(rows,cols);
  int outer_step, log_max_outer_steps = 256, log_max_inner_steps = 16;
  for (outer_step = 0; outer_step != log_max_outer_steps && (Id - Y).norm() > 0.5f; ++outer_step) {
    if (Y == result) {
      std::cerr << "The is a Zero Matrix its log is not Defined!!!!";
      return result;
    }
    // Incomplete product form of Denman-Beavers square root iteration
    Matrix<Type> M = Y;
    for (int inner_step = 0; inner_step != log_max_inner_steps && (Id - M).norm() > 0; ++inner_step)
      db_step(M, Y);
    Em = Em + Em + Id - M;
  }
  if (outer_step == log_max_outer_steps && (Id - Y).norm() > 0.5f)
    std::cerr << "Warning: log iteration did not converge. norm = " << (Id - Y).norm() << std::endl;
  return pade_log(Y) * pow(2, outer_step) + Em;
}


  /// Scaled Pade' approximation of log
template<class Type>
Matrix<Type> pade_log(const Matrix<Type> x) {
  static const double a[] =
  {
      0.0,        -1.0,          7.0/2.0,
    -73.0/15.0,   41.0/12.0,  -743.0/585.0,
     31.0/130.0, -37.0/1925.0,  43.0/101810.0
  };
  static const double b[] =
  {
      1.0,        -4.0,        98.0/15.0,
    -28.0/5.0,    35.0/13.0,  -28.0/39.0,
     14.0/143.0, -4.0/715.0,    1.0/12870.0
  };

  int rows = x.getNumOfRows();
  int cols = x.getNumOfCols();
  Matrix<Type> A = x;
  Matrix<Type> Id = Matrix<Type>::Id(rows,cols);
  Matrix<Type> result(rows,cols);
  if ( A == result) { //In case of Zero Matrix.
    std::cerr << "The is a Zero Matrix its log is not Defined!!!!";
    return result;
  }
  // Scale x towards circle norm(x) == 1
  double scale = A.norm();
//  return pade_approx(a, b, Id - A / scale) * log(scale) ;
  return pade_approx(a, b, Id - A / scale) + Id * log(scale) ;
}

  /// Pade' approximation
template<class Type>
Matrix<Type> pade_approx(const double a[], const double b[], const Matrix<Type> x)
{

  Matrix<Type> A = x;
  Matrix<Type> Id = Matrix<Type>::Id(A.getNumOfRows(), A.getNumOfCols());
  Matrix<Type> A_2 = A*A;
  Matrix<Type> A_4 = A_2*A_2;
  Matrix<Type> N = Id * a[0] + A_2 * a[2] + (Id * a[4] + A_2 * a[6] + A_4 * a[8]) * A_4 +
                        A * (Id * a[1] + A_2 * a[3] + (Id * a[5] + A_2 * a[7]) * A_4);
  Matrix<Type> D = Id * b[0] + A_2 * b[2] + (Id * b[4] + A_2 * b[6] + A_4 * b[8]) * A_4 +
                        A * (Id * b[1] + A_2 * b[3] + (Id * b[5] + A_2 * b[7]) * A_4);
  return N / D;
}

  /// Single step of product form of Denman-Beavers square root iteration
template<class Type>
void db_step(Matrix<Type> &M, Matrix<Type> &Y)
{
  Matrix<Type> Id = Matrix<Type>::Id(M.getNumOfRows(),M.getNumOfCols());
  Matrix<Type> iM = M.inv();
  M = (Id + (M + iM)/2) / 2;
  Y = Y * (Id + iM) / 2;
}

// @ miguel
// Desprecia los valores menores a 2^(-16)=1.5259e-05
template<class Type>
Matrix<Type> despreciaM(const Matrix<Type> mM, double valor = 1.5259e-05) {
    int rows = mM.getNumOfRows(), cols= mM.getNumOfCols();
    Matrix<Type> result(rows, cols);
    for (register int i = 0; i < rows; i++) {
      for (register int j = 0; j < cols; j++) {
        if (fabs (mM.data[i][j]) > valor) {
          result.data[i][j] = mM.data[i][j];
	}
	else {
          result.data[i][j] = 0;
	}
      }
    }
    return result;
}

#endif


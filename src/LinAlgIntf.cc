#include "LinAlgIntf.h"

#include <LinAlg/svd.h>

#include <iostream>

// Calculates the SVD of A[m][n]. Matrices must be:
// A[m][n], U[m][n], D[n][n], V[n][n]
void Svd(int rows, int cols, double **A, double **U, double **D, double **V) {
  register int i,j;
  
  //std::cerr << "Converting to LinAlg format" << std::endl;
  // Convert to LinAlg's format
  Matrix m(rows,cols);
  for (j = 0; j < cols; j++)
    for (i = 0; i < rows; i++)
      MatrixColumn(m,j+1)(i+1) = A[i][j];
  
  // Do the SVD    
  //std::cerr << "Calculating SVD" << std::endl;
  SVD svdobj(m);
  
  // Copy the matrices into Common::Matrices
  //std::cerr << "Returning to TMatrix format" << std::endl;
  Matrix UM = svdobj.q_U(), DM = svdobj.q_sig(), VM = svdobj.q_V();
  MatrixDA UDA( UM ), DDA( DM ), VDA( VM );
  for (i = 0; i < rows; i++)
    for (j = 0; j < cols; j++) 
      U[i][j] = UDA(i+1,j+1);
  
  for (i = 0; i < cols; i++)
      D[i][i] = DDA(i+1,1);
      
  for (i = 0; i < cols; i++)
    for (j = 0; j < cols; j++) 
      V[i][j] = VDA(i+1,j+1);
  //std::cerr << "Done!" << std::endl;
}

// Calculates the SVD of A[m][n]. Matrices must be:
// A[m][n], U[m][n], D[n][1], V[n][n]
void Svdcmp(int rows, int cols, double **A, double **U, double **D, double **V) {
    register int i,j;
  
  //std::cerr << "Converting to LinAlg format" << std::endl;
  // Convert to LinAlg's format
  Matrix m(rows,cols);
  for (j = 0; j < cols; j++)
    for (i = 0; i < rows; i++)
      MatrixColumn(m,j+1)(i+1) = A[i][j];
  
  // Do the SVD    
  //std::cerr << "Calculating SVD" << std::endl;
  SVD svdobj(m);
  
  // Copy the matrices into Common::Matrices
  //std::cerr << "Returning to TMatrix format" << std::endl;
  Matrix UM = svdobj.q_U(), DM = svdobj.q_sig(), VM = svdobj.q_V();
  MatrixDA UDA( UM ), DDA( DM ), VDA( VM );
  for (i = 0; i < rows; i++)
    for (j = 0; j < cols; j++) 
      U[i][j] = UDA(i+1,j+1);
  
  for (i = 0; i < cols; i++)
      D[i][0] = DDA(i+1,1);
      
  for (i = 0; i < cols; i++)
    for (j = 0; j < cols; j++) 
      V[i][j] = VDA(i+1,j+1);
  //std::cerr << "Done!" << std::endl;  
}

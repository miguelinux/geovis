#include "MeschachIntfC.h"

#include "../meschach/matrix.h"
//#include "../meschach/matrix2.h"

void svd3(double **x, int rows, int cols, double **Ur, double *Dr, double **Vr) {	
  MAT *A = m_get(rows,cols);
  MAT *V = m_get(A->n,A->n);
  MAT *U = m_get(A->m,A->m);  
  int dsize = max(A->m,A->n);  
  VEC *d = v_get(dsize);
  register int i,j;
  
  //printf("(svd3) 1\n");
  
  // Copy the damn matrix
  for (i = 0; i < rows; i++)
    for (j = 0; j < cols; j++)
      m_set_val(A, i,j, x[i][j]);
  
  //printf("(svd3) 2\n");
  
  // Get the holly damn fucking cocksucking SVD...  
  //A = m_resize(A,11,7);
  svd(A,U,V,d);
  
  for (i = 0; i < rows; i++)
    for (j = 0; j < rows; j++)
      Ur[i][j] = m_entry( U, i,j );


  for (i = 0; i < cols; i++)
    for (j = 0; j < cols; j++)
      Vr[i][j] = m_entry( V, i,j );
      
  for (i = 0; i < dsize; i++)
    Dr[i] = v_entry( d, i );
        
  // Show the fucking shit
  //printf("U:\n");
  //m_output(U);
  //printf("V:\n");
  //m_output(V);
  //printf("d:\n");
  //v_output(d);
      
  m_free(A);
  m_free(U);
  m_free(V);
  v_free(d);
}

void qrf(double **x, int rows, int cols, double **Qr, double **Rr) {	
  MAT *A = m_get(rows,cols);
  MAT *Q = m_get(rows,rows);
  MAT *R = m_get(rows,cols);
  int dsize = A->m;  
  VEC *diag = v_get(dsize);
  register int i,j;
  
  //printf("(svd3) 1\n");
  
  // Copy the damn matrix
  for (i = 0; i < rows; i++)
    for (j = 0; j < cols; j++)
      m_set_val(A, i,j, x[i][j]);
  
  //printf("(svd3) 2\n");
  
  // Get the holly damn fucking cocksucking QRfactor...  
  QRfactor(A,diag);
  makeQ(A,diag,Q);
  makeR(A,R);
  
  for (i = 0; i < rows; i++)
    for (j = 0; j < rows; j++)
      Qr[i][j] = m_entry( Q, i,j );


  for (i = 0; i < rows; i++)
    for (j = 0; j < cols; j++)
      Rr[i][j] = m_entry( R, i,j );
      
  // Show the fucking shit
  //printf("A:\n");
  //m_output(A);
  //printf("Q:\n");
  //m_output(Q);
  //printf("R:\n");
  //m_output(R);
      
  m_free(A);
  m_free(Q);
  m_free(R);
  v_free(diag);
}

double MaxE(double *x, int rows, int *indx) {
	//printf("MESSAGE FROM MaxE function");
	register int i;
	//double maximum;
	VEC *vector = v_get(rows);
	//printf("memory allocated for vector...");
	//printf("copying x to vector...");
	for(i=0; i<rows; i++) {
		vector->ve[i] = x[i];
		//printf("[%f]",vector->ve[i]);
	}
	//printf("MESSAGE FROM MaxE function");
	//maximum = v_max(vector,indx);
	return v_max(vector,indx);
}

double MinE(double *x, int rows, int *indx) {
	//printf("MESSAGE FROM MinE function");
	register int i;
	//double maximum;
	VEC *vector = v_get(rows);
	//printf("memory allocated for vector...");
	//printf("copying x to vector...");
	for(i=0; i<rows; i++) {
		vector->ve[i] = x[i];
		//printf("[%f]",vector->ve[i]);
	}
	//printf("MESSAGE FROM MinE function");
	//minimum = v_min(vector,indx);
	return v_min(vector,indx);
}


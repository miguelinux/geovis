#include <math.h>
#include "fft.h"
#include <stdlib.h>
//#include <iostream.h>
 
/*-------------------------------------------------------------------------
   This computes an in-place complex-to-complex FFT
   x and y are the real and imaginary arrays of 2^m points.
   direct =  1 gives forward transform
   direct = -1 gives reverse transform

     Formula: forward
                  N-1
                  ---
              1   \          - j k 2 pi n / N
      X(n) = ---   > x(k) e                    = forward transform
              N   /                                n=0..N-1
                  ---
                  k=0

      Formula: reverse
                  N-1
                  ---
                  \          j k 2 pi n / N
      X(n) =       > x(k) e                    = forward transform
                  /                                n=0..N-1
                  ---
                  k=0
*/

int FFT(int m,double *x,double *y,int direct)
{
   long nn,i,i1,j,k,i2,l,l1,l2;
   double c1,c2,tx,ty,t1,t2,u1,u2,z;
   //* Calculate the number of points 
   nn = 1;
   for (i=0;i<m;i++)
      nn *= 2;
   //* Do the bit reversal 
   i2 = nn >> 1;
   j = 0;
   for (i=0;i<nn-1;i++) {
      if (i < j) {
         tx = x[i];
         ty = y[i];
         x[i] = x[j];
         y[i] = y[j];
         x[j] = tx;
         y[j] = ty;
      }
      k = i2;
      while (k <= j) {
         j -= k;
         k >>= 1;
      }
      j += k;
   }
   //* Compute the FFT 
   c1 = -1.0;
   c2 = 0.0;
   l2 = 1;
   for (l=0;l<m;l++) {
      l1 = l2;
      l2 <<= 1;
      u1 = 1.0;
      u2 = 0.0;
      for (j=0;j<l1;j++) {
         for (i=j;i<nn;i+=l2) {
            i1 = i + l1;
            t1 = u1 * x[i1] - u2 * y[i1];
            t2 = u1 * y[i1] + u2 * x[i1];
            x[i1] = x[i] - t1;
            y[i1] = y[i] - t2;
            x[i] += t1;
            y[i] += t2;
         }
         z =  u1 * c1 - u2 * c2;
         u2 = u1 * c2 + u2 * c1;
         u1 = z;
      }
      c2 = sqrt((1.0 - c1) / 2.0);
      if (direct == 1)
         c2 = -c2;
      c1 = sqrt((1.0 + c1) / 2.0);
   }
   //* Scaling for forward transform 
   if (direct == 1) {
      for (i=0;i<nn;i++) {
         x[i] /= (double)nn;
         y[i] /= (double)nn;
      }
   }
   return(true);
}

/*-------------------------------------------------------------------------
   Perform a 2D FFT inplace given a complex 2D array
   The direction dir, 1 for forward, -1 for reverse
   The size of the array (nx,ny)
   Return false if there are memory problems or
      the dimensions are not powers of 2
*/		
		
		
int FFT2D(std::complex<double> **U,int nx,int ny,int direct)
//int FFT2D(double **Ur, double** Ui,int nx,int ny,int direct)
{
   int i,j;
   double *real2,*imag2;

   //* Transform the rows 
   real2 = (double *)malloc(nx * sizeof(double));
   imag2 = (double *)malloc(nx * sizeof(double));
   if (real2 == NULL || imag2 == NULL)
      return(false);
//  cerr << "Complejo " << Ur[30][50] << "," << Ui[30][50] << endl;
   for (j=0;j<ny;j++) {
      for (i=0;i<nx;i++) {
         real2[i] = real(U[i][j]);
         imag2[i] = imag(U[i][j]);
//         real2[i] = Ur[i][j];
//         imag2[i] = Ui[i][j];
      }
	  FFT(7,real2,imag2,direct); // send 7 because 2^7 = 128
      for (i=0;i<nx;i++) {
        U[i][j] = std::complex <double>(real2[i],imag2[i]);
//         Ur[i][j] = real2[i];
//         Ui[i][j] = imag2[i];
      }
   }
//  cerr << "Complejo " << Ur[30][50] << "," << Ui[30][50] << endl;
//  cerr << "Complejo " << real(U[30][50]) << "," << imag(U[30][50]) << endl;

   free(real2);
   free(imag2);

   //* Transform the columns 
   real2 = (double *)malloc(ny * sizeof(double));
   imag2 = (double *)malloc(ny * sizeof(double));
   if (real2 == NULL || imag2 == NULL)
      return(false);
   for (i=0;i<nx;i++) {
      for (j=0;j<ny;j++) {
         real2[j] = real(U[i][j]);
         imag2[j] = imag(U[i][j]);
//       real2[j] = Ur[i][j];
//         imag2[j] = Ui[i][j];
      }
      FFT(7,real2,imag2,direct);
      for (j=0;j<ny;j++) {
        U[i][j] = std::complex <double>(real2[j],imag2[j]);
//         Ur[i][j] = real2[j];
//         Ui[i][j] = imag2[j];
      }
   }
//  cerr << "Complejo " << Ur[30][50] << "," << Ui[30][50] << endl;
//  cerr << "Complejo " << real(U[30][50]) << "," << imag(U[30][50]) << endl;
   free(real2);
   free(imag2);

   return(true);
}		
		

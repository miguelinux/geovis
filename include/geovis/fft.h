#ifndef FFT_H
#define FFT_H

#include <complex>

int FFT2D(std::complex<double> **U, int nx,int ny,int direct = 1);
//int FFT2D(double **Ur, double** Ui, int nx,int ny,int direct = 1);
int FFT(int m,double *x,double *y, int direct = 1);	

#endif

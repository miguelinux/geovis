#ifndef MESCHACHINTFC
#define MESCHACHINTFC

// U must have rows x rows space
// V must have cols x cols space
// D must have max(rows,cols) rows
void svd3(double **x, int rows, int cols, double **Ur, double *Dr, double **Vr);
void qrf(double **x, int rows, int cols, double **Qr, double **Rr);
double MaxE(double *x, int rows, int *indx);

double MinE(double *x, int rows, int *indx);

#endif

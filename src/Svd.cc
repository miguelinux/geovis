#include "Svd.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double  Au, Av, Aw;
#define Abs(x)                  ( (x)>0.0?  (x) : (-(x)) )
#define Radius(u,v)          ( (Au=Abs((u))) > (Av=Abs((v))) ? \
                               (Aw=Av/Au, Au*sqrt(1.+Aw*Aw)) : \
                               (Av ? (Aw=Au/Av, Av*sqrt(1.+Aw*Aw)) : 0.0) )

#define Print(x)             ( fprintf(stderr, (x)) )
#define Max(u,v)                ( (u)>(v)?  (u) : (v) )
#define Sign(u,v)               ( (v)>=0.0 ? Abs(u) : -Abs(u) )

/*************************** SVDcmp *****************************************
* Given matrix A[m][n], m>=n, using svd decomposition A = U W V' to get     *
* U[m][n], W[n][n] and V[n][n], where U occupies the position of A.         *
* NOTE: if m<n, A should be filled up to square with zero rows.             *
*       A[m][n] has been destroyed by U[m][n] after the decomposition.      *
****************************************************************************/
void            SVDcmp(Matrix<double> &a, Matrix<double> &w, Matrix<double> &v) {
	int				m = a.getNumOfRows(), n = a.getNumOfCols();
    int             flag, i, its, j, jj, k, l, nm, nm1 = n - 1, mm1 = m - 1;
    double          c, f, h, s, x, y, z;
    double          anorm = 0.0, g = 0.0, scale = 0.0;
    Matrix<double>  rv1(n,1);

    if (m < n)
	Print("SVDCMP: You must augment A with extra zero rows");

    /* Householder reduction to bidigonal form */
    for (i = 0; i < n; i++)
    {
	l = i + 1;
	rv1[i][0] = scale * g;
	g = s = scale = 0.0;
	if (i < m)
	{
	    for (k = i; k < m; k++)
		scale += Abs(a[k][i]);
	    if (scale)
	    {
		for (k = i; k < m; k++)
		{
		    a[k][i] /= scale;
		    s += a[k][i] * a[k][i];
		}
		f = a[i][i];
		g = -Sign(sqrt(s), f);
		h = f * g - s;
		a[i][i] = f - g;
		if (i != nm1)
		{
		    for (j = l; j < n; j++)
		    {
			for (s = 0.0, k = i; k < m; k++)
			    s += a[k][i] * a[k][j];
			f = s / h;
			for (k = i; k < m; k++)
			    a[k][j] += f * a[k][i];
		    }
		}
		for (k = i; k < m; k++)
		    a[k][i] *= scale;
	    }
	}
	w[i][0] = scale * g;
	g = s = scale = 0.0;
	if (i < m && i != nm1)
	{
	    for (k = l; k < n; k++)
		scale += Abs(a[i][k]);
	    if (scale)
	    {
		for (k = l; k < n; k++)
		{
		    a[i][k] /= scale;
		    s += a[i][k] * a[i][k];
		}
		f = a[i][l];
		g = -Sign(sqrt(s), f);
		h = f * g - s;
		a[i][l] = f - g;
		for (k = l; k < n; k++)
		    rv1[k][0] = a[i][k] / h;
		if (i != mm1)
		{
		    for (j = l; j < m; j++)
		    {
			for (s = 0.0, k = l; k < n; k++)
			    s += a[j][k] * a[i][k];
			for (k = l; k < n; k++)
			    a[j][k] += s * rv1[k][0];
		    }
		}
		for (k = l; k < n; k++)
		    a[i][k] *= scale;
	    }
	}
	anorm = Max(anorm, (Abs(w[i][0]) + Abs(rv1[i][0])));
    }

    /* Accumulation of right-hand transformations */
    for (i = n - 1; i >= 0; i--)
    {
	if (i < nm1)
	{
	    if (g)
	    {
		/* double division to avoid possible underflow */
		for (j = l; j < n; j++)
		    v[j][i] = (a[i][j] / a[i][l]) / g;
		for (j = l; j < n; j++)
		{
		    for (s = 0.0, k = l; k < n; k++)
			s += a[i][k] * v[k][j];
		    for (k = l; k < n; k++)
			v[k][j] += s * v[k][i];
		}
	    }
	    for (j = l; j < n; j++)
		v[i][j] = v[j][i] = 0.0;
	}
	v[i][i] = 1.0;
	g = rv1[i][0];
	l = i;
    }
    /* Accumulation of left-hand transformations */
    for (i = n - 1; i >= 0; i--)
    {
	l = i + 1;
	g = w[i][0];
	if (i < nm1)
	    for (j = l; j < n; j++)
		a[i][j] = 0.0;
	if (g)
	{
	    g = 1.0 / g;
	    if (i != nm1)
	    {
		for (j = l; j < n; j++)
		{
		    for (s = 0.0, k = l; k < m; k++)
			s += a[k][i] * a[k][j];
		    f = (s / a[i][i]) * g;
		    for (k = i; k < m; k++)
			a[k][j] += f * a[k][i];
		}
	    }
	    for (j = i; j < m; j++)
		a[j][i] *= g;
	}
	else
	    for (j = i; j < m; j++)
		a[j][i] = 0.0;
	++a[i][i];
    }
    
    //cerr << "Diagonalization" << endl;
    /* diagonalization of the bidigonal form */
    for (k = n - 1; k >= 0; k--)/* loop over singular values */
    {
	for (its = 0; its < 30; its++)	/* loop over allowed iterations */
	{
	    flag = 1;
	    for (l = k; l >= 0; l--)	/* test for splitting */
	    // Patch
	    //for (l = k; l > 0; l--)	/* test for splitting */
	    {
		nm = l - 1;	/* note that rv1[l] is always zero */
		// Patch
		//if (nm == -1) nm = k;
		if (Abs(rv1[l][0]) + anorm == anorm)
		{
		    flag = 0;
		    break;
		}
		// Patch
		//if (nm < 0) { flag = 0; break; }
		if (Abs(w[nm][0]) + anorm == anorm)		    
		    break;		
	    } // for
	    
	    if (flag)
	    {
		c = 0.0;	/* cancellation of rv1[l], if l>1 */
		s = 1.0;
		for (i = l; i <= k; i++)
		{
		    f = s * rv1[i][0];
		    if (Abs(f) + anorm != anorm)
		    {
			g = w[i][0];
			h = Radius(f, g);
			w[i][0] = h;
			h = 1.0 / h;
			c = g * h;
			s = (-f * h);
			for (j = 0; j < m; j++)
			{
			    y = a[j][nm];
			    z = a[j][i];
			    a[j][nm] = y * c + z * s;
			    a[j][i] = z * c - y * s;
			}
		    }
		}
	    }
	    z = w[k][0];
	    if (l == k)		/* convergence */
	    {
		if (z < 0.0)
		{
		    w[k][0] = -z;
		    for (j = 0; j < n; j++)
			v[j][k] = (-v[j][k]);
		}
		break;
	    }
	    if (its == 30)
		Print("No convergence in 30 SVDCMP iterations");
	    x = w[l][0];		/* shift from bottom 2-by-2 minor */
	    nm = k - 1;
	    y = w[nm][0];
	    g = rv1[nm][0];
	    h = rv1[k][0];
	    f = ((y - z) * (y + z) + (g - h) * (g + h)) / (2.0 * h * y);
	    g = Radius(f, 1.0);
	    /* next QR transformation */
	    f = ((x - z) * (x + z) + h * ((y / (f + Sign(g, f))) - h)) / x;
	    c = s = 1.0;
	    for (j = l; j <= nm; j++)
	    {
		i = j + 1;
		g = rv1[i][0];
		y = w[i][0];
		h = s * g;
		g = c * g;
		z = Radius(f, h);
		rv1[j][0] = z;
		c = f / z;
		s = h / z;
		f = x * c + g * s;
		g = g * c - x * s;
		h = y * s;
		y = y * c;
		for (jj = 0; jj < n; jj++)
		{
		    x = v[jj][j];
		    z = v[jj][i];
		    v[jj][j] = x * c + z * s;
		    v[jj][i] = z * c - x * s;
		}
		z = Radius(f, h);
		w[j][0] = z;	/* rotation can be arbitrary id z=0 */
		if (z)
		{
		    z = 1.0 / z;
		    c = f * z;
		    s = h * z;
		}
		f = (c * g) + (s * y);
		x = (c * y) - (s * g);
		for (jj = 0; jj < m; jj++)
		{
		    y = a[jj][j];
		    z = a[jj][i];
		    a[jj][j] = y * c + z * s;
		    a[jj][i] = z * c - y * s;
		}
	    }
	    rv1[l][0] = 0.0;
	    rv1[k][0] = f;
	    w[k][0] = x;
	}
    }
}

/*
Matrix<double> *SVD(Matrix<double> &A) {
  int m = A.getNumOfRows(), n = A.getNumOfCols();
  Matrix<double> U = A, W(n,n), V(n,n);  
  SVDcmp(U, W, V);
  Matrix<double> result[] = {U, W, V};
  return result;
} */

/******************************* SVDbksb ****************************
* Given A[m][n], b[m], solves A x = b in the svd form U W V'x = b   *
* so x = V U'b/W                                                    *
* No input quantities are destroyed, so sequential calling is OK    *
********************************************************************/
void SVDbksb(Matrix<double> u, Matrix<double> w, Matrix<double> v, Matrix<double> b, Matrix<double> &x) {
	int				m = u.getNumOfRows(), n = u.getNumOfCols();
    int             jj, j, i;
    double          s;
    Matrix<double> tmp(n,1);

    for (j = 0; j < n; j++)	/* calculate <U,b> */
    {
	s = 0.0;
	if (w[j][0])		/* nonzero result only if nonzero w[j] */
	{
	    for (i = 0; i < m; i++)
		s += u[i][j] * b[i][0];
	    s /= w[j][0];		/* premultiplied by inverse W */
	}
	tmp[j][0] = s;
    }
    for (j = 0; j < n; j++)	/* V(U'b/W) */
    {
	s = 0.0;
	for (jj = 0; jj < n; jj++)
	    s += v[j][jj] * tmp[jj][0];
	x[j][0] = s;
    }
}

Matrix<double> &MatrixSolveSVDZero(Matrix<double> A) {
  int n = A.getNumOfCols();
  Matrix<double> *x = new Matrix<double>(n,1);
  Matrix<double> w(n,1), v(n,n);
  SVDcmp(A, w, v);

  int minpos = 0;
  double min = w[0][0];
  for(int i = 1; i < n; i++)
    if(w[i][0] < min) {
      min = w[i][0];
      minpos = i;
	}

  *x = v.extract(0, minpos, n, 1);	
  return *x;
}

void MatrixSolveSVD(Matrix<double> A, Matrix<double> b, Matrix<double> &x) {
  int n = A.getNumOfCols();
  Matrix<double> w(n,1), v(n,n);
  SVDcmp(A, w, v);
  SVDbksb(A, w, v, b, x);
}

// The method below does not seem to return anything... So it is not published for use by others
/*
void Homography(Point3D **firstPoints, Point3D **lastPoints){  
  int numPoints = 5; 
  int m = 6 * numPoints, n = 16;// m = 6 * # of points, n = # of elements of homography 
  Matrix<double> points(4,numPoints), pointsp(4,numPoints), trans1(4,4), trans2(4,4);
  Matrix<double> a(m,n), h(n,1);
  
  trans1 = trans1.Id(4,4);
  trans2 = trans2.Id(4,4);

  //translate centroid to origin
  for (register int i = 0; i < 4; i++)
    for (register int j = 0; j < numPoints; j++) {
	  trans1[i][3] += points[i][j];
	  trans2[i][3] += pointsp[i][j];
	  }
  for (register int i = 0; i < 4; i++) {
	trans1[i][3] = -1*trans1[i][3]/numPoints;
	trans2[i][3] = -1*trans2[i][3]/numPoints;
	}
  points = trans1 * points;
  pointsp = trans2 * pointsp;
  //scale so that average distance equals sqrt(2)
  double dist = 0, dist2 = 0;
  for (register int j = 0; j < numPoints; j++) {
    dist += (points.extract(0,j,4,1)).norm();
    dist2 += (pointsp.extract(0,j,4,1)).norm();
    }
  dist /= numPoints;
  dist /= sqrt(2);
  dist2 /= numPoints;
  dist2 /= sqrt(2);
  points = points / dist;
  pointsp = pointsp / dist2;
  
  //transformations for points x and x'
  trans1 = trans1 / dist;
  trans2 = trans2 / dist2;
  
  //Stack the equations to find the homography
  a.setZero();

  for(register int i = 0; i < numPoints; i++){
    a[i*6+0][0]=pointsp[1][i]*points[0][i]; a[i*6+0][1]=pointsp[1][i]*points[1][i]; a[i*6+0][2]=pointsp[1][i]*points[2][i]; a[i*6+0][3]=pointsp[1][i]*points[3][i]; a[i*6+0][4]=-1.0f*pointsp[0][i]*points[0][i]; a[i*6+0][5]=-1*pointsp[0][i]*points[1][i]; a[i*6+0][6]=-1*pointsp[0][i]*points[2][i]; a[i*6+0][7]=-1*pointsp[0][i]*points[3][i];
    a[i*6+1][0]=pointsp[2][i]*points[0][i]; a[i*6+1][1]=pointsp[2][i]*points[1][i]; a[i*6+1][2]=pointsp[2][i]*points[2][i]; a[i*6+1][3]=pointsp[2][i]*points[3][i]; a[i*6+1][8]=-1.0f*pointsp[0][i]*points[0][i]; a[i*6+1][9]=-1*pointsp[0][i]*points[1][i]; a[i*6+1][10]=-1*pointsp[0][i]*points[2][i]; a[i*6+1][11]=-1*pointsp[0][i]*points[3][i];
    a[i*6+2][0]=pointsp[3][i]*points[0][i]; a[i*6+2][1]=pointsp[3][i]*points[1][i]; a[i*6+2][2]=pointsp[3][i]*points[2][i]; a[i*6+2][3]=pointsp[3][i]*points[3][i]; a[i*6+2][12]=-1.0f*pointsp[0][i]*points[0][i]; a[i*6+2][13]=-1*pointsp[0][i]*points[1][i]; a[i*6+2][14]=-1*pointsp[0][i]*points[2][i]; a[i*6+2][15]=-1*pointsp[0][i]*points[3][i];
    a[i*6+3][4]=pointsp[2][i]*points[0][i]; a[i*6+3][5]=pointsp[2][i]*points[1][i]; a[i*6+3][6]=pointsp[2][i]*points[2][i]; a[i*6+3][7]=pointsp[2][i]*points[3][i]; a[i*6+3][8]=-1.0f*pointsp[1][i]*points[0][i]; a[i*6+3][9]=-1*pointsp[1][i]*points[1][i]; a[i*6+3][10]=-1*pointsp[1][i]*points[2][i]; a[i*6+3][11]=-1*pointsp[1][i]*points[3][i];
    a[i*6+4][4]=pointsp[3][i]*points[0][i]; a[i*6+4][5]=pointsp[3][i]*points[1][i]; a[i*6+4][6]=pointsp[3][i]*points[2][i]; a[i*6+4][7]=pointsp[3][i]*points[3][i]; a[i*6+4][12]=-1.0f*pointsp[1][i]*points[0][i]; a[i*6+4][13]=-1*pointsp[1][i]*points[1][i]; a[i*6+4][14]=-1*pointsp[1][i]*points[2][i]; a[i*6+4][15]=-1*pointsp[1][i]*points[3][i];
    a[i*6+5][8]=pointsp[3][i]*points[0][i]; a[i*6+5][9]=pointsp[3][i]*points[1][i]; a[i*6+5][10]=pointsp[3][i]*points[2][i]; a[i*6+5][11]=pointsp[3][i]*points[3][i]; a[i*6+5][12]=-1.0f*pointsp[2][i]*points[0][i]; a[i*6+5][13]=-1*pointsp[2][i]*points[1][i]; a[i*6+5][14]=-1*pointsp[2][i]*points[2][i]; a[i*6+5][15]=-1*pointsp[2][i]*points[3][i];
  }

  MatrixSolveSVDZero(a,h,m,n);

  //Form the Homography
  Matrix<double> H(h.extract(0,0,4,1));
  H.insertCol(1,h.extract(4,0,4,1));
  H.insertCol(2,h.extract(8,0,4,1));
  H.insertCol(3,h.extract(12,0,4,1));
  H = H.T();
  //Transform the Homography
  H = trans2.inv()*H*trans1;
  H = H / H[3][3];
  cerr<<"Homography:\n"<<H;
}
*/

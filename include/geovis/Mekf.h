#ifndef MEKF_H
#define MEKF_H
/*
// ********************************************************************************************************************************** //
Motors are represented as column vectors here. For example, the motor:

m = a + b e12 + c e23 + d e31 + I * (k + f e12 + g e23 + h e31)

is represented as:

Matrix<float> M(8,1)
M[0][0] = a; M[1][0] = c; M[2][0] = -d; M[3][0] = b;
M[4][0] = k; M[5][0] = f; M[6][0] = g; M[7][0] = h;

Lines are represented as motors with zero scalars and pseudo scalars.
To get the bivector multiplying I, one simply does:

(eb . X) * e123

And ignores the pseudoscalar that results.
// ********************************************************************************************************************************** //
*/

#include <math.h>
#include "TMatrix.h"

template <class T>
class Mekf {
  private:
    //Matrix<float> mpre(8,1), mest(8,1), P(8,8), Ppre(8,8), K(8,8), Qi(8,8), Cov(8,8);
    Matrix<T> mpre, mest, P, Ppre, Qi, Cov;
    T cov, alpha;
  
  public:  
    Mekf(T covariance, T dalpha) {     
      // alpha = 19999999;
	  cov = covariance; alpha = dalpha;
      mpre = Matrix<T>(8,1);
      mest = Matrix<T>(8,1);      
      P = Matrix<T>::Id(8,8);
      Ppre = Matrix<T>(8,8);
      Qi = cov * Matrix<T>::Id(8,8);
      Cov = Matrix<T>(8,8);      

      mest[0][0] = 1;      
    }

	T getAlpha() { return alpha; }
	void setAlpha(T dalpha) { if (dalpha < 1) alpha = 1; else alpha = dalpha; }

	// Returns the rotor part of the argument in a matrix suited to transform points.
	static Matrix<T> &RotorMatrix(Matrix<T> motor) {
	  Matrix<T> *r = new Matrix<T>(3,3);
	  T motor1 = motor[0][0], motor2 = motor[1][0], motor3 = motor[2][0], motor4 = motor[3][0];
	  T motor5 = motor[4][0], motor6 = motor[5][0], motor7 = motor[6][0], motor8 = motor[7][0];
	  r->data[0][0] = motor1*motor1 + motor2*motor2 - motor3*motor3 - motor4*motor4;
	  r->data[1][1] = motor1*motor1 - motor2*motor2 + motor3*motor3 - motor4*motor4;
	  r->data[2][2] = motor1*motor1 - motor2*motor2 - motor3*motor3 + motor4*motor4;
	  r->data[0][1] = 2*(motor2*motor3 + motor1*motor4);
	  r->data[1][0] = 2*(motor2*motor3 - motor1*motor4);
	  r->data[2][0] = 2*(motor2*motor4 + motor1*motor3);
	  r->data[0][2] = 2*(motor2*motor4 - motor1*motor3);
	  r->data[1][2] = 2*(motor3*motor4 + motor1*motor2);
	  r->data[2][1] = 2*(motor3*motor4 - motor1*motor2);
	  
	  return *r;
	}

	// Returns the translational part of the argument as a vector
	static Matrix<T> &TransVector(Matrix<T> motor) {
	  Matrix<T> *r = new Matrix<T>(3,1);
	  T rrealn1 = motor[1][0], rrealn2 = motor[2][0], rrealn3 = motor[3][0];
	  T trrealn1 = motor[5][0], trrealn2 = motor[6][0], trrealn3 = motor[7][0];
	  T motor5 = motor[4][0], motor1 = motor[0][0];

	  // trrealn1 trrealn2 trrealn3
	  //  rrealn1  rrealn2  rrealn3
	  r->data[0][0] = 2 * ((trrealn2*rrealn3 - trrealn3*rrealn2) - motor5*rrealn1 + motor1*trrealn1);
	  r->data[1][0] = 2 * ((trrealn3*rrealn1 - trrealn1*rrealn3) - motor5*rrealn2 + motor1*trrealn2);
	  r->data[2][0] = 2 * ((trrealn1*rrealn2 - trrealn2*rrealn1) - motor5*rrealn3 + motor1*trrealn3);	  

	  return *r;
	}
  
    // motor must be a column vector on the format:
    // [u0 u1 u2 u3 u'0 u'1 u'2 u'3] where motor = U + IU'
    // To multiply motors m1 * m2 use MlMatrix(m1) * m2  
    static Matrix<T> &MlMatrix(Matrix<T> motor) {
      Matrix<T> *r = new Matrix<T>(8, 8);
      T u0 = motor[0][0], u1 = motor[1][0], u2 = motor[2][0], u3 = motor[3][0];
      T up0 = motor[4][0], up1 = motor[5][0], up2 = motor[6][0], up3 = motor[7][0];
      
      r->data[0][0] = u0; r->data[0][1] = -u1; r->data[0][2] = -u2; r->data[0][3] = -u3;
      r->data[1][0] = u1; r->data[1][1] =  u0; r->data[1][2] =  u3; r->data[1][3] = -u2;
      r->data[2][0] = u2; r->data[2][1] = -u3; r->data[2][2] =  u0; r->data[2][3] =  u1;
      r->data[3][0] = u3; r->data[3][1] =  u2; r->data[3][2] = -u1; r->data[3][3] =  u0;
    
      r->data[4][0] = up0; r->data[4][1] = -up1; r->data[4][2] = -up2; r->data[4][3] = -up3;
      r->data[5][0] = up1; r->data[5][1] =  up0; r->data[5][2] =  up3; r->data[5][3] = -up2;
      r->data[6][0] = up2; r->data[6][1] = -up3; r->data[6][2] =  up0; r->data[6][3] =  up1;
      r->data[7][0] = up3; r->data[7][1] =  up2; r->data[7][2] = -up1; r->data[7][3] =  up0;  
      
      r->data[4][4] = u0; r->data[4][5] = -u1; r->data[4][6] = -u2; r->data[4][7] = -u3;
      r->data[5][4] = u1; r->data[5][5] =  u0; r->data[5][6] =  u3; r->data[5][7] = -u2;
      r->data[6][4] = u2; r->data[6][5] = -u3; r->data[6][6] =  u0; r->data[6][7] =  u1;
      r->data[7][4] = u3; r->data[7][5] =  u2; r->data[7][6] = -u1; r->data[7][7] =  u0;
      
      return *r;
    }

    // motor must be a column vector on the format:
    // [u0 u1 u2 u3 u'0 u'1 u'2 u'3] where motor = U + IU'
    // To multiply motors m1 * m2 use MrMatrix(m2) * m1    
    static Matrix<T> &MrMatrix(Matrix<T> motor) {
      Matrix<T> *r = new Matrix<T>(8, 8);
      T u0 = motor[0][0], u1 = motor[1][0], u2 = motor[2][0], u3 = motor[3][0];
      T up0 = motor[4][0], up1 = motor[5][0], up2 = motor[6][0], up3 = motor[7][0];
      
      r->data[0][0] = u0; r->data[0][1] = -u1; r->data[0][2] = -u2; r->data[0][3] = -u3;
      r->data[1][0] = u1; r->data[1][1] =  u0; r->data[1][2] = -u3; r->data[1][3] =  u2;
      r->data[2][0] = u2; r->data[2][1] =  u3; r->data[2][2] =  u0; r->data[2][3] = -u1;
      r->data[3][0] = u3; r->data[3][1] = -u2; r->data[3][2] =  u1; r->data[3][3] =  u0;
    
      r->data[4][0] = up0; r->data[4][1] = -up1; r->data[4][2] = -up2; r->data[4][3] = -up3;
      r->data[5][0] = up1; r->data[5][1] =  up0; r->data[5][2] = -up3; r->data[5][3] =  up2;
      r->data[6][0] = up2; r->data[6][1] =  up3; r->data[6][2] =  up0; r->data[6][3] = -up1;
      r->data[7][0] = up3; r->data[7][1] = -up2; r->data[7][2] =  up1; r->data[7][3] =  up0;
      
      r->data[4][4] = u0; r->data[4][5] = -u1; r->data[4][6] = -u2; r->data[4][7] = -u3;
      r->data[5][4] = u1; r->data[5][5] =  u0; r->data[5][6] = -u3; r->data[5][7] =  u2;
      r->data[6][4] = u2; r->data[6][5] =  u3; r->data[6][6] =  u0; r->data[6][7] = -u1;
      r->data[7][4] = u3; r->data[7][5] = -u2; r->data[7][6] =  u1; r->data[7][7] =  u0;
      
      return *r;
    }
    
    // motor must be a column vector on the format:
    // [u0 u1 u2 u3 u'0 u'1 u'2 u'3] where motor = U + IU'
    static Matrix<T> &OrthogonalizeMotor(Matrix<T> motor) {
      Matrix<T> *r = new Matrix<T>(8,1);
      // Copy data.
      *r = motor;
      
      T u0 = motor[0][0], u1 = motor[1][0], u2 = motor[2][0], u3 = motor[3][0];
      T up0 = motor[4][0], up1 = motor[5][0], up2 = motor[6][0], up3 = motor[7][0];
      
      // Normalize rotor part
      T qestnorm = sqrt( u0*u0 + u1*u1 + u2*u2 + u3*u3 );
      (*r) = (*r) / qestnorm;
      
      // Make orthogonal part.
      u0 = r->data[0][0], u1 = r->data[1][0], u2 = r->data[2][0], u3 = r->data[3][0];    
	  up0 = r->data[4][0], up1 = r->data[5][0], up2 = r->data[6][0], up3 = r->data[7][0];
      T dot = up0 * u0 + up1 * u1 + up2 * u2 + up3 * u3;
      r->data[4][0] = up0 - dot * u0;
      r->data[5][0] = up1 - dot * u1;
      r->data[6][0] = up2 - dot * u2;
      r->data[7][0] = up3 - dot * u3;
    
      return *r;
    } 
    
    // Since I believe motors to be equal up to a scale factor, I guess the only really necessary thing
    // to do is to orthogonalize R and R' but not make |R| = 1, however, the numbers may become too small or too large
    // thus, normalization is needed to keep the magnitude of the motor within an acceptable range.
    /*
    static Matrix<T> OrthogonalizeMotor(Matrix<T> motor) {
      Matrix<T> *r = new Matrix<T>(8,1);
      // Copy data.
      *r = motor;
      
      T u0 = motor[0][0], u1 = motor[1][0], u2 = motor[2][0], u3 = motor[3][0];
      T up0 = motor[4][0], up1 = motor[5][0], up2 = motor[6][0], up3 = motor[7][0];

      // Make orthogonal part.
      T dot = up0 * u0 + up1 * u1 + up2 * u2 + up3 * u3;
      r->data[4][0] = up0 - dot * u0;
      r->data[5][0] = up1 - dot * u1;
      r->data[6][0] = up2 - dot * u2;
      r->data[7][0] = up3 - dot * u3;
    
      return *r;
    } */

    void UpdateCovariance() {
      T covn0 = 2 * cov*cov;
      T covm0 = 2 * (covn0 + covn0*covn0);  
      T u0 = mpre[0][0], u1 = mpre[1][0], u2 = mpre[2][0], u3 = mpre[3][0];
      T u4 = mpre[4][0], u5 = mpre[5][0], u6 = mpre[6][0], u7 = mpre[7][0];  
      
      u0 = u0*u0; u1 = u1*u1; u2 = u2*u2; u3 = u3*u3;
      u4 = u4*u4; u5 = u5*u5; u6 = u6*u6; u7 = u7*u7;
      
      Cov[0][0] = covn0 * (u1 + u2 + u3);
      Cov[1][1] = covn0 * (u0 + u3 + u3);
      Cov[2][2] = covn0 * (u0 + u1 + u3);
      Cov[3][3] = covn0 * (u0 + u1 + u2);
      Cov[4][4] = covm0 * (u1 + u2 + u3) + covn0*(u5 + u6 + u7);
      Cov[5][5] = covm0 * (u0 + u2 + u3) + covn0*(u4 + u6 + u7);
      Cov[6][6] = covm0 * (u0 + u1 + u3) + covn0*(u4 + u5 + u7);
      Cov[7][7] = covm0 * (u0 + u1 + u2) + covn0*(u4 + u5 + u6);
      Cov = Cov * alpha;
    }
    
    Matrix<T> &CalcA(Matrix<T> L1, Matrix<T> L2) {
      Matrix<T> *r = new Matrix<T>(8,8);
      T mi0x = L1[1][0], mi0y = L1[2][0], mi0z = L1[3][0];
      T miix = L2[1][0], miiy = L2[2][0], miiz = L2[3][0];
      
      T ni0x = L1[5][0], ni0y = L1[6][0], ni0z = L1[7][0];
      T niix = L2[5][0], niiy = L2[6][0], niiz = L2[7][0];
 
      /*
	  crosn = [	0 	ni0(3)+nii(3) 	 -ni0(2)-nii(2);
		       	-ni0(3)-nii(3) 	0 	 ni0(1)+nii(1);
		       	ni0(2)+nii(2) 	-ni0(1)-nii(1) 	0 ]; 		       
 	 crosm = [  0 	mi0(3)+mii(3) 	-mi0(2)-mii(2);
				-mi0(3)-mii(3) 	0 	 mi0(1)+mii(1);
				mi0(2)+mii(2) 	-mi0(1)-mii(1) 	0 ]; */				
	  // An = [0 [ni0-nii]';[nii-ni0] crosn];	  
	  //Am = [0 [mi0-mii]';[mii-mi0] crosm];
	  // A = [An 0*eye(4);Am An];	
	  r->data[0][0] = 		0; r->data[0][1] =  ni0x-niix; r->data[0][2] =  ni0y-niiy; r->data[0][3] =  ni0z-niiz;
	  r->data[1][0] = niix-ni0x; r->data[1][1] =	 	 0; r->data[1][2] =  ni0z+niiz; r->data[1][3] = -ni0y-niiy;
	  r->data[2][0] = niiy-ni0y; r->data[2][1] = -ni0z-niiz; r->data[2][2] = 		 0; r->data[2][3] =  ni0x+niix;
	  r->data[3][0] = niiz-ni0z; r->data[3][1] =  ni0y+niiy; r->data[3][2] = -ni0x-niix; r->data[3][3] = 		 0;
	  
	  r->data[4][0] = 		0; r->data[4][1] =  mi0x-miix; r->data[4][2] =  mi0y-miiy; r->data[4][3] =  mi0z-niiz;
	  r->data[5][0] = miix-mi0x; r->data[5][1] =	 	 0; r->data[5][2] =  mi0z+miiz; r->data[5][3] = -mi0y-miiy;
	  r->data[6][0] = miiy-mi0y; r->data[6][1] = -mi0z-miiz; r->data[6][2] = 		 0; r->data[6][3] =  mi0x+miix;
	  r->data[7][0] = miiz-mi0z; r->data[7][1] =  mi0y+miiy; r->data[7][2] = -mi0x-miix; r->data[7][3] = 		 0;
	  
	  for (register int i = 4; i < 8; i++)
	    for (register int j = 4; j < 8; j++)
	      r->data[i][j] = r->data[i-4][j-4];  
	  
      return *r;
    }
    
    Matrix<T> &EstimateMotor(Matrix<T> F, Matrix<T> LBefore, Matrix<T> LAfter) {
      // Update vars for next step...
      mpre = F * mest;      
      Ppre = F * P * F.T() + Qi; // Ppre = F*P*F' + 0.01*eye(8)
    
      // Calculate A
      //Matrix<T> A = MlMatrix( LAfter ) - MrMatrix( LBefore );
      Matrix<T> A = CalcA( LBefore, LAfter );
      Matrix<T> H = - A, HT = H.T();    
      // compute error measurement
      Matrix<T> e = A * mpre;	  
	  //cerr << "A:\n" << A << endl;
    
      // compute the measurement error covariance
      UpdateCovariance();
	  //cerr << "Cov:\n" << Cov << endl;
      
      //Matrix<T> K = (Ppre * HT) / ( H * Ppre * HT + Cov );    
      Matrix<T> den = ( H * Ppre * HT + Cov ).T();
	  //cerr << "den:\n" << den << endl;
      Matrix<T> K = ( den.inv() * (H * Ppre.T()) ).T();
	  //cerr << "K:\n" << K << endl;
      
	  mest = mpre + K * e;      
	  //cerr << "K * e:\n" << K*e << endl;
	  //cerr << "mest (unnorm):\n" << mest << endl;
      // Orthogonalize Mest
      mest = OrthogonalizeMotor( mest );
	  // cerr << "mest (ortho):\n" << mest << endl;
      
      // Last steps...
      P = (Matrix<T>::Id(8,8) - K * H) * Ppre;
      
      // Return Mest orthogonalized...
      return *(new Matrix<T>( mest ));
    }
    
    Matrix<T> &getLastEstimation() {
      return *(new Matrix<T>( mest ));
    }
    
};

#endif

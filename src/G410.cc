//VERSION ORIGINAL POR LEO REYES
//JULIO ZAMORA				|NOVIEMBRE 2003                   @1|AtoC  CONVIERTE DE AFINO A CONFORMAL.
//                                                              |CtoA  CONVIERTE DE CONFORMAL A AFINO.
//                                                              |Cmeet INTERSECCION DE DOS ENTIDADES CONFORMALES
//                                                              |Cdist DISTANCIA DIRIGIDA ENTRE DOS ENTIDADES CONFORMALES
//                                                              |PPcomp DESCOMPONE UN PAR DE PUNTOS EN SUS COMPONENTES
//                                                              |       0 PUNTO 1,1 PUNTO 2,2 DIRECCION,3 DISTANCIA. 
//                                                              |Whatis INDICA QUE ENTIDAD ES CON UN ENTERO 
//----------------------------------------------------------------------------------------------------------------
//JAIME ORTEGON                                               @2|SALIDA EN EL OUT STRING Y NO EN COUT  
//----------------------------------------------------------------------------------------------------------------
//MIGUEL BERNAL						      @3| Constructor con coordenadas Euclidianas estilo Julio
//								| makeTranslatorC=Hace un translador en Conformal 
//								| makeRotorC=Hace un rotor con angulo en grados
//								| desprecia=Da el valor = 0 a los valores pequeños
//----------------------------------------------------------------------------------------------------------------

#include "G410.h"

//void cError(char *m) {
//  std::cerr << m << std::endl;
//}

clifford::clifford() {
  v = new Tcomp[dim_of_algebra];
  dimension = dim_of_algebra;
  for (register int i = 0; i < dim_of_algebra; i++) v[i] = 0;
};

clifford::clifford(int d) {
  if (d < 0) cError("clifford: bad dimension");
  v = new Tcomp[d];
  dimension = d;
  for (register int i = 0; i < dim_of_algebra; i++) v[i] = 0;
};

// copy
clifford::clifford(const clifford& w) {
  dimension = w.dimension;
  if (dimension != -1) v = new Tcomp[dimension];
    else v = 0;
  for (int i = 0; i < dimension; i++) v[i] = w.v[i];
};

// @3
clifford::clifford(Tcomp x, Tcomp y, Tcomp z, int d){
  Tcomp tmp;
  if (d < 0) cError("clifford: bad dimension");
  v = new Tcomp[d];
  dimension = d;
  for (register int i = 0; i < dimension; i++) v[i] = 0;
  tmp = (x*x) + (y*y) + (z*z);
  v[1]=x;		// e1
  v[2]=y;		// e2
  v[3]=z;		// e3
  v[4]=tmp/2.0f - 0.5;  // e+
  v[5]=tmp/2.0f + 0.5;  // e_
};

clifford::~clifford() {
 delete[] v;
};
 
//  []  subscripting  
Tcomp& clifford::operator[](int i) {
  if ((i < 0) || (i >= dimension)) cError("clifford: index out of range");
  return(v[i]);
};
// matrix() value construction
Tcomp clifford::operator[](int i) const {
  if ((i < 0) || (i >= dimension)) cError("clifford: index out of range");
  return(v[i]);
};

/*
// convert a clifford number to a Matrix dim x 1
template<class Tcomp, class Tscalar>
 clifford::operator matrix<Tcomp, Tscalar>() {
  matrix<Tcomp, Tscalar> M(dimension, 1);
  for (int i = 0; i < dimension; i++)
    M(i, 0) = v[i];
  return(M);
};
*/

//  =   simple assignment
clifford clifford::operator=(const clifford& w) {
  if (dimension  == -1) {
    dimension = w.dimension;
    if (dimension != -1) v = new Tcomp[dimension];
      else v = 0;
    }
  else
    if (dimension != w.dimension) cError("clifford:bad clifford size for =");
  for (int i = 0; i < dimension; i++) v[i] = w.v[i];
  return(*this);
};

// =  assignment componentwise with fix value
clifford clifford::operator=(const Tcomp& value) {
  if (dimension == -1) cError("vector: vector not initialized for =");
  for (int i = 0; i < dimension; i++) v[i] = value;
  return(*this);
};

//  +=  add and assign
clifford clifford::operator+=(const clifford& w) {
  if (dimension != w.dimension) cError("clifford: bad size for +=");
  clifford result(dimension);
  for (int i = 0; i < dimension; i++) v[i] += w.v[i];
  return(*this);
};

//  -=  subtract and assign
clifford clifford::operator-=(const clifford& w) {

  if (dimension != w.dimension) cError("bad clifford size for -");
  clifford result(dimension);
  for (int i = 0; i < dimension; i++) v[i] -= w.v[i];
  return(*this);
};

// conjugate
clifford operator!(const clifford& w) {
  int i; 
  clifford result(w.dimension);
//For G(2,0)
  if(p_basis==2 && q_basis==0){
   for (i = 0; i < w.dimension-1; i++) result.v[i] =w.v[i];
   result.v[3] = -w.v[3];
  }
//For G(0,2)
  if(p_basis==0 && q_basis==2){
  result.v[0] =w.v[0];
  for (i = 1; i < w.dimension; i++) result.v[i] =-w.v[i];
  }
//For G(3,0) 
  if(p_basis==3 && q_basis==0){
   for (i = 0; i < 4; i++) result.v[i] = w.v[i];
   for (i = 4; i < 8; i++) result.v[i] = -w.v[i];
  }
//For G(0,3)
  if(p_basis==0 && q_basis==3){
   result.v[0] = w.v[0]; 
   for (i = 1; i < 7; i++) result.v[i] =- w.v[i];
   result.v[7] = w.v[7]; 
  }
  return(result); 
};

//  *   multiply  clifford numbers
clifford operator*(const clifford& v, const clifford& w) {
 if (v.dimension != w.dimension) cError("clifford: bad size for *");
 int i;
 clifford product(v.dimension);
 for(i = 0; i < v.dimension; i++ ) product.v[i] = 0;
 for(i = 0; i < dim_of_algebra; i++)
   for(int j = 0; j < dim_of_algebra; ++j)
     if (basis_mult_sign[i][j] != 0) // Don't multiply zeros
       product.v[i] += basis_mult_sign[i][j] * v.v[j] * w.v[ (int)basis_mult[i][j] ];

 return (product);
};

//  *   The wedge product
/*
clifford operator^(const clifford& v, const clifford& w) {
 if (v.dimension != w.dimension) cError("clifford: bad size for *");
 int i;
 clifford product(v.dimension);
 for(i = 0; i < v.dimension; i++ ) product.v[i] = 0;
 for(i = 0; i < dim_of_algebra; i++)
   for(int j = 0; j < dim_of_algebra; ++j)
     if (basis_wedge_sign[i][j] != 0) // Don't multiply zeros
       product.v[i] += basis_wedge_sign[i][j] * v.v[j] * w.v[basis_wedge[i][j]];
 return (product);
};
*/

// The wedge product
clifford operator^(const clifford& v, const clifford& w) {
  if (v.dimension != w.dimension) cError("clifford (wedge): bad size for *");
  int i, k;
  clifford product(v.dimension);
  for(i = 0; i < v.dimension; i++ ) product.v[i] = 0;
  for(i = 0; i < dim_of_algebra; i++)
    for(int j = 0; j < dim_of_algebra; ++j)
	  if (basis_mult_sign[i][j] != 0) {// Don't multiply zeros
		k = basis_mult[i][j];
		if (bladeGrade[i] == bladeGrade[j] + bladeGrade[k])
          product.v[i] += basis_mult_sign[i][j] * v.v[j] * w.v[k];
	  }

  return (product);
}

// Main anti-automorphism, also called REVERSION
clifford operator~(const clifford r) {
  for (char i = 0; i < r.dimension; i++) r.v[i] = reverseIdx[(int)i]*r.v[i];
  return r;
}

clifford dot(const clifford &v, const clifford &w) {
  if (v.dimension != w.dimension) cError("clifford: bad size for *");
  int i, k;

  clifford product(v.dimension);
  for(i = 0; i < v.dimension; i++ ) product.v[i] = 0;
  for(i = 0; i < dim_of_algebra; i++)
    for(int j = 1; j < dim_of_algebra; ++j)
	  if (basis_mult_sign[i][j] != 0) {// Don't multiply zeros
	    k = basis_mult[i][j];
	    if(k>0)
	     if (bladeGrade[i] == abs(bladeGrade[j] - bladeGrade[k]))
              product.v[i] += basis_mult_sign[i][j] * v.v[j] * w.v[k];
	  }

  return product;
}

/*
clifford operator^(const clifford &v, const clifford &w) {
 if (v.dimension != w.dimension) cError("clifford: bad size for *");
 int i;
 clifford product(v.dimension);
 for(i = 0; i < v.dimension; i++ ) product.v[i] = 0;
 for(i = 0; i < dim_of_algebra; i++)
   for(int j = 0; j < dim_of_algebra; ++j)
     //if (basis_wedge_sign[i][j] != 0) // Don't multiply zeros
     if (j != basis_mult[i][j])
       product.v[i] += basis_mult_sign[i][j] * v.v[j] * w.v[basis_mult[i][j]];
 return (product);
};
*/
//  *   scalar product
clifford operator*(Tscalar r, const clifford& v) {
  clifford result(v.dimension);
  for (int i = 0; i < v.dimension; i++) result.v[i] = r * v.v[i];
  return(result); 
};

/*//  /   scalar division
 clifford clifford::operator/(Tscalar r) {
  clifford result(dimension);
  for (int i = 0; i < dimension; i++) result.v[i] = v[i] / r;  
  return(result); 
};*/

//  /   scalar division
clifford operator/(const clifford& v, Tscalar r) {
  clifford result(v.dimension);
  for (int i = 0; i < v.dimension; i++) result.v[i] = v.v[i] / r;  
  return(result); 
};

//  /   division clifford 
clifford operator/(const clifford& v, const clifford& w) {
 if (v.dimension != w.dimension) cError("clifford: bad size for /");
 clifford product(v.dimension);
 Tcomp fDivision;
 product = w * w;
 fDivision = product.v[0];
 if (fDivision != 0.0) {
   for (char i = 0; i < w.dimension; i++) product.v[i] = w[i] / fDivision;
   product = v * product;
 }
 else
   product = 0;
 return (product);
};

// + add (plus)
 clifford operator+(const clifford& v, const clifford& w) {
  if (v.dimension != w.dimension) cError("bad clifford size for +");
  clifford result(v.dimension);
  for (int i = 0; i < v.dimension; i++) result.v[i] = v.v[i] + w.v[i];
  return(result);
};
// + add (plus) scalar
 clifford operator+(Tscalar r, const clifford& w) {
  clifford result(w);
  result.v[0] = result.v[0] + r;
  return(result);
};
// - substract
 clifford operator-(const clifford& v,const clifford& w) {
  if (v.dimension != w.dimension) cError("clifford: bad size for -");
  clifford result(v.dimension);
  for (int i = 0; i < v.dimension; i++) result.v[i] = v.v[i] - w.v[i];
  return(result);
};

// >> input
std::istream& operator>>(std::istream& in, clifford& w) {
  int i = 0;
  while (i < w.dim() && in >> w[i++]);
  return(in);
};

// << output
/* Colores de los Blades
 * 0 blade = Blanco
 * 1 blade = Rojo
 * 2 blade = Verde
 * 3 blade = Azul
 * 4 blade = Cyan
 * 5 blade = Magenta
 */
std::ostream& operator<<(std::ostream& out, clifford const &w) {
  bool flag = false, first = true;
  if (w.dimension >= 0)
    /*for (int i = 0; i < w.dimension; i++) {
      out << w[i] << ' ';
    }*/
    for (int i = 0; i < w.dimension; i++) 
      if (w[i] != 0) {
        flag = true;
#       ifdef linux
	if(basis_elements[i]==0) out << S_WHITE;
#       endif
        if (!first && w[i] > 0) out << "+ ";
        out << w[i];
#       ifdef linux
	if(basis_elements[i]==12345) out << S_MAGENTA; else
	 if(basis_elements[i] > 0 && basis_elements[i] < 6) out << S_RED; else
	  if(basis_elements[i] > 11 && basis_elements[i] < 46) out << S_GREEN; else
	   if(basis_elements[i] > 111 && basis_elements[i] < 346) out << S_BLUE; else
	    if(basis_elements[i] > 1111 && basis_elements[i] < 2346) out << S_CYAN;
#       endif
        if (i > 0)
         out << 'e' << basis_elements_str[i];
#       ifdef linux
         out << S_RESET_TEXT;
#       endif
        out << ' ';
        first = false;
      }
    if (!flag) {
#   ifdef linux
      out << S_WHITE;
#   endif
      out << "0";
#   ifdef linux
      out << S_RESET_TEXT;
#   endif
    }
    out << ' ';
  return out;
};

// == equal
int operator==(const clifford& v, const clifford& w) {
  if (v.dimension != w.dimension) return 0;
  int i = 0;
  while (i < v.dimension && v.v[i] == w.v[i]) i++;
  return (i == v.dimension);
};

// != not equal 
int operator!=(const clifford& v, const clifford& w) {
  return(!(v == w));
};

// dim()   returns the dimension
int clifford::dim() const {
  return(dimension);
};

// Componentweise scalar multiplication
clifford Comp_by_Comp(clifford x, clifford y){
  int i;
  clifford result(x.dim());
  for (i = 0; i < x.dim(); i++) result[i] =x[i]*y[i];
  return(result);
};

// init(v) initializes the clifford with value v
void clifford::init(Tcomp value) {
  int i;
  if (dimension != -1) for (i = 0; i < dimension; i++) v[i] = value;
  else cError("clifford ist undefined");
};

Tscalar clifford::magnitude() const {
  Tcomp sum = 0;
  for (int i = 0; i < dimension; i++) sum += v[i] * v[i];
  return (Tscalar )sqrt( sum );
}

void clifford::norm() {
  Tscalar mag = magnitude();
  for (int i = 0; i < dimension; i++) v[i] /= mag;
}

// normalise()  normalises a Clifford number   
/*
void clifford::norm(){
  //clifford result(dimension);
  double sum=0;
  int i;
  for (i = 0; i < dimension; i++) sum += v[i]* v[i];
  for (i = 0; i < dimension; i++) v[i] = v[i]/sum;
};
*/

// undef() undefines the clifford
void clifford::undef() {
 dimension = -1;
 if (v != 0) delete[] v;
};

void clifford::set(Tcomp x, int Name) {
  for (int i = 0; i < dimension; i++)
    if (basis_elements[i] == Name) {
      v[i] = x;
      break;
    }
};

// @3
void clifford::setC(Tcomp x, Tcomp y, Tcomp z) {
  Tcomp tmp;
  for (register int i = 0; i < dimension; i++) v[i] = 0.0;
  tmp = (x*x) + (y*y) + (z*z);
  v[1]=x;		// e1
  v[2]=y;		// e2
  v[3]=z;		// e3
  v[4]=tmp/2.0f - 0.5;  // e+
  v[5]=tmp/2.0f + 0.5;  // e_
}

// @3
void clifford::setC(Point3D po3D){
  Tcomp tmp;
  for (register int i = 0; i < dimension; i++) v[i] = 0.0;
  tmp = (po3D.x*po3D.x) + (po3D.y*po3D.y) + (po3D.z*po3D.z);
  v[1]=po3D.x;		// e1
  v[2]=po3D.y;		// e2
  v[3]=po3D.z;		// e3
  v[4]=tmp/2.0f - 0.5;  // e+
  v[5]=tmp/2.0f + 0.5;  // e_
}

// @3
void clifford::setM( Matrix<Tcomp> mMV, int masc ) {
  char fila=0;
  for(char i=0;i<dimension;i++) {
    if(masc & MASK_1){
      v[i] = mMV[fila][0];
      fila++;
    }
    else {
      v[i] = 0;
    }
    masc<<=1;
  }
}

Tcomp clifford::get(int Name) const {
  for (int i = 0; i < dimension; i++)
    if (basis_elements[i] == Name) {
      return v[i];
    }
  return 0;
};

bool clifford::isScalar() const {
  for (int i = 1; i < dimension; i++)
    if (fabs(v[i]) > 0.00001) return false;
  return true;
}

// ************************** G410 SPECIFIC METHODS ************************** //
void clifford::normalizeE() {
  Tcomp coef = v[4] / 0.5;
  if (coef == 0) return;
  for (register int i = 0; i < dim_of_algebra; i++)
    v[i] /= coef;
}

void clifford::setE() {
  v[4] = v[5] = 0.5;
}

Point3D clifford::toP3D(){
  return( Point3D(v[1], v[2], v[3]) );
}

Matrix<Tcomp> clifford::toMatrix(){
  Matrix<Tcomp> mRes(dimension, 1);
  for(unsigned char i=0;i<dimension;i++)
    mRes[i][0]=v[i];
  return mRes;
}

void clifford::dump(char *msg) {
  cError( msg << " = " << *this );
}

// Input: a conformal point: xc,
// Output: an affine point.
/*
void clifford::toAffine() { 
  Tcomp x = v[1], y = v[2], z = v[3];
  init(0);
  v[1] = x;
  v[2] = y;
  v[3] = z;
  setE();
} */
// ************************** EOF G410 SPECIFIC METHODS ************************** //

// Square Root!
clifford sqrt(const clifford &x) {
  clifford temp(x);
  clifford result(dim_of_algebra);
  double k, four = 4, fact = 1, p;
  int n;
  temp[0] = temp[0] - 4; // temp is now x - 4
  clifford aux(temp);

  // Place the first three elements of the series
  //result.init(0);
  result.set(2, 0);
  result = result + (0.25 * temp);  
  k = 0.5;
  for (n = 2; n <= 100; n++) {
    k = k * (0.5 - (n-1));	
	fact = fact * n;	
	temp = aux * temp;
	p = k / (2*four*fact);
	//std::cerr << "p: " << p << "\n";
	//std::cerr << "temp: " << temp << "\n";
	//std::cerr << "Term: " << (p * temp) << "\n";
	//if (p > 0.000001) 
	  result = result + (p * temp);
	four = four * 4;
	//std::cerr << result << "\n";
  }
  return result;
}

clifford exp(const clifford &x) {
  clifford temp(x);
  clifford result(x);
  double fact = 1, k;
  result[0] += 1;  
  
  for (int n = 2; n <= 50; n++) {
    fact = fact * n;	
	temp = x * temp;
	k = 1 / fact;	
	result += (k * temp);		
  }
  return result;
}

clifford pow(const clifford &x, int power) {
  clifford result(dim_of_algebra);
  //result.init(0);
  result[0] = 1;
  for (int n = 1; n < power; n++)
	result = result * x;
  return result;
}

// Quaternion's square root:
// if Q = ab then 
// let R = Qsqrt( Q )
// R * b * (1 / R) will rotate b into a
clifford Qsqrt(const clifford &q) {
  Tscalar mag = q.magnitude();
  // Magnitude of the vectorial part
  Tcomp qx = q.get(23), qy = q.get(31), qz = q.get(12);
  Tcomp vmag = sqrt(qx*qx + qy*qy + qz*qz);
  Tscalar temp;

  clifford result(dim_of_algebra);
  //result.init(0);
  result[0] = sqrt( (mag + q[0]) / 2.0 );
  temp = sqrt((mag - q[0]) / 2.0) / vmag;

  result.set(qx * temp, 23);
  result.set(qy * temp, 31);
  result.set(qz * temp, 12);

  return result;
}

clifford cliffordConj(const clifford &x) {
  clifford result(dim_of_algebra);
  for (int i = 0; i < dim_of_algebra; i++) 
	result[i] = x[i] * gradeIdx[i] * reverseIdx[i];
  return result;
}

clifford gradeConj(const clifford &x) {
  clifford result(dim_of_algebra);
  for (int i = 0; i < dim_of_algebra; i++) 
	result[i] = x[i] * gradeIdx[i];
  return result;
}

clifford reverseConj(const clifford &x) {
  clifford result(dim_of_algebra);
  for (int i = 0; i < dim_of_algebra; i++) 
	result[i] = x[i] * reverseIdx[i];
  return result;
}

clifford inverse(const clifford &x) {
	
  int lastidx = dim_of_algebra - 1;
  clifford xb(dim_of_algebra), inv(dim_of_algebra), temp(dim_of_algebra);
  xb = cliffordConj( x );  
  //temp.init(0);
  temp = x * xb;
  // See if there is a pseudoscalar
  if (temp[7]) {
	Tscalar t = 1.0 / (temp[0]*temp[0] + temp[lastidx]*temp[lastidx]);
	temp[lastidx] = -temp[lastidx];
	temp = t * temp;
	return xb * temp;
  } else
    return (1.0 / temp[0]) * xb;
}

/*
clifford inverse(const clifford &x) {
  if (x.isScalar()) {
	clifford result(dim_of_algebra);
	result.init(0);
	result[0] = 1.0 / x[0];
	return result;
  }	

  int lastidx = dim_of_algebra - 1;
  clifford xb(dim_of_algebra), inv(dim_of_algebra), temp(dim_of_algebra);
  xb = cliffordConj( x );  
  temp.init(0);
  temp = x * xb;
  inv = inverse( temp );  
  return (xb * inv);
}
*/

// ********************************** G410 SPECIFIC FUNCTIONS ********************************** //
clifford ee(dim_of_algebra), eb(dim_of_algebra), ib3(dim_of_algebra), ib12(dim_of_algebra), ib23(dim_of_algebra), ib31(dim_of_algebra);
clifford einf(dim_of_algebra), ezero(dim_of_algebra);
clifford e0(dim_of_algebra), e1(dim_of_algebra), e2(dim_of_algebra), e3(dim_of_algebra), e4(dim_of_algebra), e5(dim_of_algebra);
clifford e12(dim_of_algebra), e13(dim_of_algebra), e14(dim_of_algebra), e15(dim_of_algebra), e23(dim_of_algebra), e24(dim_of_algebra);
clifford e25(dim_of_algebra), e34(dim_of_algebra), e35(dim_of_algebra), e45(dim_of_algebra), e123(dim_of_algebra), e124(dim_of_algebra);
clifford e125(dim_of_algebra), e134(dim_of_algebra), e135(dim_of_algebra), e145(dim_of_algebra), e234(dim_of_algebra), e235(dim_of_algebra);
clifford e245(dim_of_algebra), e345(dim_of_algebra), e1234(dim_of_algebra), e1235(dim_of_algebra), e1245(dim_of_algebra);
clifford e1345(dim_of_algebra), e2345(dim_of_algebra), e12345(dim_of_algebra);

void InitG410() {
  // e infinito Conformal = e5 + e4
  einf.v[4]=1;
  einf.v[5]=1;

  // e cero Conformal = 0.5*(e5 - e4)
  ezero.v[4]=-0.5;
  ezero.v[5]=0.5;

  //ee.init(0);
  ee.set(0.5, 4);
  ee.set(0.5, 5);
  
  //eb.init(0);
  eb.set(1, 4);
  eb.set(-1, 5);
  
  // ib3 = e123 * eb = +e1234 -e1235
  //ib3.init(0);
  ib3.set(1, 1234);
  ib3.set(-1, 1235);
  
  // ib12 = e12 * eb = +e124 -e125
  //ib12.init(0);
  ib12.set(1, 124);
  ib12.set(-1, 125);
  
  // ib23 = e23 * eb = +e234 -e235
  //ib23.init(0);
  ib23.set(1, 234);
  ib23.set(-1, 235);
  
  // ib31 = e31 * eb = -e134 +e135
  //ib31.init(0);
  ib31.set(-1, 134);
  ib31.set(1, 135);
  
  // Initialize the base vectors...
  e0.v[0] = 1;
  e1.v[1] = 1; e2.v[2] = 1; e3.v[3] = 1; e4.v[4] = 1; e5.v[5] = 1,  	     

  e12.v[6] = 1; e13.v[7] = 1; e14.v[8] = 1; e15.v[9] = 1;
  e23.v[10] = 1; e24.v[11] = 1; e25.v[12] = 1;
  e34.v[13] = 1; e35.v[14] = 1; e45.v[15] = 1;

  e123.v[16] = 1; e124.v[17] = 1; e125.v[18] = 1; e134.v[19] = 1; e135.v[20] = 1; e145.v[21] = 1;
  e234.v[22] = 1; e235.v[23] = 1; e245.v[24] = 1; e345.v[25] = 1;

  e1234.v[26] = 1; e1235.v[27] = 1; e1245.v[28] = 1; e1345.v[29] = 1; e2345.v[30] = 1; 
  
  e12345.v[31] = 1;
}

bool projectEq(const clifford &x, const clifford &y) {
  Tcomp c1 = 0, c2 = 0;
  register int i;

  for (i = 0; i < dim_of_algebra; i++) {
    if (x.v[i] != 0) c1 = x.v[i];
    if (y.v[i] != 0) c2 = y.v[i];
    if (c1 != 0 && c2 != 0) break;
  }    
  
  for (i = 0; i < dim_of_algebra; i++)
    if (c2 * x.v[i] != c1 * y.v[i]) return false;
    
  return true;
}

void setE(clifford &x) {
  x.v[4] = x.v[5] = 0.5;
}

clifford normalizeE(const clifford &x) {
  clifford result(dim_of_algebra);
  Tcomp coef = x.v[4] / 0.5;
  
  if (coef == 0) {
    result = x;
    return result;
  }
  
  for (register int i = 0; i < dim_of_algebra; i++)
    result.v[i] = x.v[i] / coef;
  return result;
}

bool isZero(const clifford &x) {
  for (register int i = 0; i < dim_of_algebra; i++)
    if (x.v[i] != 0) return false;
  return true;
}

bool hasBlade1(const clifford &x) {
  for (register int i = 1; i <= 5; i++)
    if (x.v[i] != 0) return true;
  return false;
}

bool hasBlade2(const clifford &x) {
  for (register int i = 6; i <= 15; i++)
    if (x.v[i] != 0) return true;
  return false;
}

bool hasBlade3(const clifford &x) {
  for (register int i = 16; i <= 25; i++)
    if (x.v[i] != 0) return true;
  return false;
}

// Does a partial dot with eb, only works for homogeneous x's
clifford pdotEB(const clifford &x) {
  clifford result(dim_of_algebra);
  //result.init(0);
  
  // e0 = e4 + e5
  result.v[0] = x.v[4] + x.v[5];
  
  // e1 = e14 + e15
  result.v[1] = x.v[8] + x.v[9];
  
  // e2 = e24 + e25
  result.v[2] = x.v[11] + x.v[12];
  
  // e3 = e34 + e35
  result.v[3] = x.v[13] + x.v[14];
  
  // e4 = e0 + e45
  //result.v[4] = x.v[0] + x.v[15];
  
  // e5 = -e0 - e45
  //result.v[5] = - result.v[4];
  
  // e12 = e124 + e125
  result.v[6] = x.v[17] + x.v[18];  
  
  // e23 = e234 + e235
  result.v[10] = x.v[22] + x.v[23];
  
  // e13 = e134 + e135
  result.v[7] = x.v[19] + x.v[20];
  
  return result;
}

clifford meetPlanePlane(const clifford &x, const clifford &y) {
  //meet3(x, y) = (x . ib3) . y
  return dot(dot(x, ib3), y);
}

clifford meetPlaneLine(const clifford &x, const clifford &y) {
  //meet3(x, y) = (x . ib3) . y
  return dot(dot(x, ib3), y);
}

clifford meetLineLine(const clifford &x, const clifford &y) {
  clifford zero(dim_of_algebra);
  if (!isZero(x ^ y)) return zero; // Lines are skew
  
  clifford xeb = pdotEB(x), yeb = pdotEB(y);
  clifford temp = xeb ^ yeb;
  
  if (isZero(temp)) return xeb; 
  
  // meet(x, y) = (x . (((x . eb) ^ (y . eb)) * eb) ) . y
  return dot( dot(x, temp * eb), y );
}

clifford meet(const clifford &a, const clifford &b) {
  if (hasBlade3(a) || hasBlade3(b)) return meetPlanePlane(a, b);
  return meetLineLine(a, b);
}

// Directed Distance between parallel entities
clifford ddistpp(const clifford &x, const clifford &y) {
  if (hasBlade2(x)) 
    // ddistlp( L, P ) = ddist( (eb . L) . L, P )
    return ddist( dot(pdotEB(x), x), y );
  else
  if (hasBlade2(y))
    return ddist( dot(pdotEB(y), y), x );
  else {
    // Both x & y have grade 3, check to see if they are parallel planes, otherwise return 0
    if (projectEq( pdotEB(x), pdotEB(y) ))
      return ddist( dot(pdotEB(x), x), y );
    else
      return clifford(dim_of_algebra);
  }
}

// The Directed Distance
clifford ddist(const clifford &x, const clifford &y) {
  clifford divisor = pdotEB(x) ^ pdotEB(y);
  // If the divisor is 0, then entities are parallel...
  // Note arguments are inverted, this is to simplify the routine ddistLineLineNPoints
  if (isZero(divisor)) return ddistpp(y, x);

  divisor = inverse(divisor);
  /* std::cerr << "**************" << std::endl;
  std::cerr << "DIVISOR: " << divisor << std::endl;
  std::cerr << "(x ^ y) . eb: " << dot(x ^ y, eb) << std::endl;
  std::cerr << "**************" << std::endl; */
  // ddist(x, y) = (eb . (x ^ y)) / ( (eb . x) ^ (eb . y) )
  return dot(x ^ y, eb) * divisor;
}

// Calculates the directed distance from line l1 to l2 and returns the closest points on
// each line.
clifford ddistLineLineNPoints(const clifford &l1, const clifford &l2,
							  clifford &p1, clifford &p2) {
  // Calculate the directed distance from l1 to l2
  clifford dist = ddist(l1, l2);  
  // Calculate a plane containing l1 and the directed distance
  clifford phi = l1 ^ dist;
  // Get the meet between the plane and l2
  p2 = meet(phi, l2);    
  // Point at infinity?
  if (fabs(p2.v[4]) < ROUNDOFFERROR)
	// Yes: chose any point
	p2 = dot(pdotEB(l2),l2);	
	
  p2.normalizeE();  
  // Caculate the other point
  p1 = dist - p2;
  return dist;
}

// Input: an affine point: xh,
// Output: a conformal point.
clifford toConformal(const clifford &xh) { return xh * eb * xh; }
// Input: a conformal point: xc,
// Output: an affine point.
clifford toAffine(const clifford &xc) { return dot((xc ^ eb), ee); }

clifford makeRotor(Tcomp vx, Tcomp vy, Tcomp vz, Tcomp ang) {
  clifford rotor(dim_of_algebra);
  Tcomp mag = sqrt(vx*vx + vy*vy + vz*vz);
  if (fabs(mag) < ROUNDOFFERROR) {
	rotor.v[0] = 1;
	return rotor;
  }
  
  vx /= mag; vy /= mag; vz /= mag;
  Tcomp s = sin(-ang);
  
  rotor.v[0] = cos(-ang);
  //e23.v[10], e13.v[7], e12.v[6]
  rotor.v[10] = s * vx;
  rotor.v[7] = -s * vy;
  rotor.v[6] =  s * vz;
  
  return rotor;
}

clifford makeRotor(const clifford &p0, const clifford &p1, Tcomp ang) {
  Tcomp coef0 = p0.v[4] * 2;
  Tcomp coef1 = p1.v[4] * 2;
  return makeRotor(p0.v[1] / coef0 - p1.v[1] / coef1, 
  				 p0.v[2] / coef0 - p1.v[2] / coef1, 
  				 p0.v[3] / coef0 - p1.v[3] / coef1, ang);
}

clifford makeRotor(const clifford &vector, Tscalar ang) {
  return makeRotor(vector.v[1], vector.v[2], vector.v[3], ang);
}

// Rm should be a 3x3 rotation matrix or a 4x4 matrix with Rm[3][3] == 1
clifford makeRotor(Matrix<Tcomp> Rm) {
  // Q = zeros(1,4);
  Tcomp S,x,y,z,w;
  Tcomp T = Rm[0][0] + Rm[1][1] + Rm[2][2] + 1.0;
  if (T > 0) {
    S = 0.5 / sqrt(T);
    x = (Rm[2][1] - Rm[1][2]) * S;
    y = (Rm[0][2] - Rm[2][0]) * S;
    z = (Rm[1][0] - Rm[0][1]) * S;
    w = 0.25 / S;
  } else if (Rm[0][0] >= Rm[1][1] && Rm[0][0] >= Rm[2][2]) {
    S = sqrt(1.0 + Rm[0][0] - Rm[1][1] - Rm[2][2]) * 2;
    x = 0.5 / S;
    y = (Rm[0][1] + Rm[1][0]) / S;
    z = (Rm[0][2] + Rm[2][0]) / S;
    w = (Rm[1][2] + Rm[2][1]) / S;
  } else if (Rm[1][1] > Rm[0][0] && Rm[1][1] >= Rm[2][2]) {
    S = sqrt(1.0+Rm[1][1] - Rm[0][0] - Rm[2][2]) * 2;
    x = (Rm[0][1] + Rm[1][0]) / S;
    y = 0.5 / S;
    z = (Rm[1][2] + Rm[2][1]) / S;
    w = (Rm[0][2] + Rm[2][0]) / S;
  } else if (Rm[2][2] > Rm[0][0] && Rm[2][2] > Rm[1][1]) {
    S = sqrt(1.0 + Rm[2][2] - Rm[0][0] - Rm[1][1]) * 2;
    x = (Rm[0][2] + Rm[2][0]) / S;
    y = (Rm[1][2] + Rm[2][1]) / S;
    z = 0.5 / S;
    w = (Rm[0][1] + Rm[1][0]) / S;
  } else  
    std::cerr << "Error in diagonal of Rotation matrix:\n" << Rm << std::endl;
  //return w*e0 + x*e23 - y*e13 + z*e12; // This is a quaternion, remember clifford numbers are conjugated quaternions...
  return w*e0 - x*e23 + y*e13 - z*e12;
}
// @3
clifford makeRotorC(Tcomp ang, Tcomp vx, Tcomp vy, Tcomp vz) {
  clifford rotor(dim_of_algebra);
  Tcomp mag = sqrt(vx*vx + vy*vy + vz*vz);
  if (fabs(mag) < ROUNDOFFERROR) {
	rotor.v[0] = 1;
	return rotor;
  }
  
  vx /= mag; vy /= mag; vz /= mag;
  //  -(ang*M_PI/180)/2;
  ang=-(ang/360)*M_PI;
  Tcomp s = sin(ang);
  
  rotor.v[0] = cos(ang);
  //e23.v[10], e13.v[7], e12.v[6]
  rotor.v[10] = s * vx;
  rotor.v[7] = -s * vy;
  rotor.v[6] =  s * vz;
  
  return rotor;
}

// @3
clifford invRotor(const clifford &rotor) {
  clifford invrotor(dim_of_algebra);
  invrotor.v[0] = rotor.v[0];
  //e23.v[10], e13.v[7], e12.v[6]
/*invrotor.v[10] = -rotor.v[10];
  invrotor.v[7]  = -rotor.v[7];
  invrotor.v[6]  = -rotor.v[6]; */
  for (register int i = 6; i <= 15; i++)
    invrotor.v[i] = -rotor.v[i];
  return invrotor;
}

clifford makeTranslator(Tcomp vx, Tcomp vy, Tcomp vz) {
  clifford trans(dim_of_algebra);
  trans.v[0] = 1;
  // e14.v[8]; e15.v[9];  
  trans.v[8] = vx; trans.v[9] = -vx;
  
  //e24.v[11]; e25.v[12];  
  trans.v[11] = vy; trans.v[12] = -vy;
  
  // e34.v[13]; e35.v[14];
  trans.v[13] = vz; trans.v[14] = -vz;
  
  return trans;
}

clifford makeTranslator(const clifford &p0, const clifford &p1) {
  Tcomp coef0 = p0.v[4] * 4; // Multiplied by 4 to halve the coefficients...
  Tcomp coef1 = p1.v[4] * 4;
  return makeTranslator(p0.v[1] / coef0 - p1.v[1] / coef1,
  					  p0.v[2] / coef0 - p1.v[2] / coef1,
  					  p0.v[3] / coef0 - p1.v[3] / coef1);
}

clifford makeTranslator(const clifford &vector) {
  return makeTranslator(vector.v[1], vector.v[2], vector.v[3]);
}

// @3
clifford makeTranslatorC(Tcomp vx, Tcomp vy, Tcomp vz) {
  clifford trans(dim_of_algebra);
  trans.v[0] = 1;
  // e14.v[8]; e15.v[9];  
  trans.v[8]  = -vx/2; trans.v[9]  = -vx/2;
  
  //e24.v[11]; e25.v[12];  
  trans.v[11] = -vy/2; trans.v[12] = -vy/2;
  
  // e34.v[13]; e35.v[14];
  trans.v[13] = -vz/2; trans.v[14] = -vz/2;
  
  return trans;
}

// Rm should be a 3x1 matrix representing a translation
clifford makeTranslator(Matrix<Tcomp> T) {
  return makeTranslator(T[0][0]/2, T[1][0]/2, T[2][0]/2);
}

clifford invTranslator(const clifford &trans) {
  clifford invtrans(dim_of_algebra);
  
  invtrans.v[0]  =  trans.v[0];
  invtrans.v[8]  = -trans.v[8]; 
  invtrans.v[9]  = -trans.v[9];
  invtrans.v[11] = -trans.v[11];
  invtrans.v[12] = -trans.v[12];
  invtrans.v[13] = -trans.v[13];
  invtrans.v[14] = -trans.v[14];
  
  return invtrans;
}

/* // Won't work because inverse motors also are composed in a different order, e.g.:
// if motor = t * r, then invmotor = invr * invt
clifford invMotor(const clifford &motor) {
  clifford invmotor = motor;
  for (register int i = 6; i <= 15; i++)
    invmotor.v[i] = -invmotor.v[i];
  return invmotor;
} */

// Makes an isotropic dilator that dilates scale*scale
clifford makeDilator(double scale) {
  double S = log(scale);
  return cosh(S)*e0 + sinh(S)*e45;
}
// Returns the inverse of the given Dilator
clifford invDilator(clifford Dilator) {
  clifford R = Dilator;  
  R.v[15] = -R.v[15];
  return R;
}
// **************************** RENDERNIG FUNCTIONS **************************** //

bool lineEqToPoly(const clifford &x, Point3D *p, Tcomp distance) {
  // Get the direction
  clifford dir = pdotEB(x);
  // Check for lines at infinity
  if (isZero(dir)) return false;

  // Find a point in the line
  clifford p0 = dot(dir, x);
  // Normalize
  dir.norm();
  p0.normalizeE();
  
  p[0].x = p0.v[1] + dir[1] * distance;
  p[0].y = p0.v[2] + dir[2] * distance;
  p[0].z = p0.v[3] + dir[3] * distance;
  
  p[1].x = p0.v[1] - dir[1] * distance;
  p[1].y = p0.v[2] - dir[2] * distance;
  p[1].z = p0.v[3] - dir[3] * distance;
  return true;
}

bool lineEqToPoly(const clifford &x, Point3D *p) {
  return lineEqToPoly(x, p, 100);  
}

bool planeEqToPoly(const clifford &x, Point3D *p, Point3D *PlaneNormal, Tcomp distance) {
  Tcomp vx, vy, vz, nx, ny, nz;
  // Get the plane's normal
  clifford dir = pdotEB(x);
  PlaneNormal->x = nx = dir.v[10];   //e23.v[10]
  PlaneNormal->y = ny = -dir.v[7];   //e13.v[7]
  PlaneNormal->z = nz =  dir.v[6];    //e12.v[6]
  
  if (nx == 0 && ny == 0 && nz == 0) return false; // Handle planes at infinity
  
  // Get a point on the plane
  clifford p0 = dot(dir, x);
  // Project unto the affine plane
  p0.normalizeE();  
  Tcomp x0 = p0.v[1], y0 = p0.v[2], z0 = p0.v[3];

  // We translate the origin to a place outside the line o-p0.
  // The translation will be the normal with permuted elements.
  vx = ny;
  vy = -nz;
  vz = nx;

  clifford neworigin(dim_of_algebra);
  neworigin.v[1] = vx;
  neworigin.v[2] = vy;
  neworigin.v[3] = vz;
  neworigin.setE();
  
  // Now we build a new line with neworigin and the normal vector.
  clifford normal(dim_of_algebra);
  normal.v[1] = nx;
  normal.v[2] = ny;
  normal.v[3] = nz;
  clifford newline = neworigin ^ normal;
  
  // Now we find the intersection of this new line with the original plane
  clifford p1 = meetPlaneLine(newline, x);
  p1.normalizeE();  
  // Find the vector joining both points
  Tcomp ax = p1.v[1] - p0.v[1];
  Tcomp ay = p1.v[2] - p0.v[2];
  Tcomp az = p1.v[3] - p0.v[3];
  
  // Do the cross product of the normal and the vector p1-p0
  // nx ny nz
  // ax ay az
  Tcomp bx = ny*az - nz*ay;
  Tcomp by = nz*ax - nx*az;
  Tcomp bz = nx*ay - ny*ax;  
  
  // Now we normalize both vectors and halve them
  Tcomp a = distance / (sqrt( ax*ax + ay*ay + az*az ) * 2);
  ax *= a; ay *= a; az *= a;
  
  Tcomp b = distance / (sqrt( bx*bx + by*by + bz*bz ) * 2);
  bx *= b; by *= b; bz *= b;
  
  Tcomp addx = ax + bx;
  Tcomp addy = ay + by;
  Tcomp addz = az + bz;
  
  Tcomp subx = ax - bx;
  Tcomp suby = ay - by;
  Tcomp subz = az - bz;
  
  // a and b are perpendicular, so we can make a square centered on p0
  // a + b
  p[0].x = x0 + addx;
  p[0].y = y0 + addy;
  p[0].z = z0 + addz;
  
  // -a + b
  p[1].x = x0 - subx;
  p[1].y = y0 - suby;
  p[1].z = z0 - subz;  
  
  // -a - b
  p[2].x = x0 - addx;
  p[2].y = y0 - addy;
  p[2].z = z0 - addz;
  
  // a - b
  p[3].x = x0 + subx;
  p[3].y = y0 + suby;
  p[3].z = z0 + subz;
  return true;
}

bool planeEqToPoly(const clifford &x, Point3D *p, Point3D *PlaneNormal) {
  return planeEqToPoly(x, p, PlaneNormal, 100);
}

bool planeEqToPoly(const clifford &x, Point3D center, Point3D *p, Point3D *PlaneNormal, Tcomp distance) {
  Tcomp vx, vy, vz, nx, ny, nz;
  // Get the plane's normal
  clifford dir = pdotEB(x);
  PlaneNormal->x = nx = dir.v[10];   //e23.v[10]
  PlaneNormal->y = ny = -dir.v[7];   //e13.v[7]
  PlaneNormal->z = nz =  dir.v[6];    //e12.v[6]
  
  if (nx == 0 && ny == 0 && nz == 0) return false; // Handle planes at infinity
  
  // Get a point on the plane
  // Find the point on the plane nearest to center:
  clifford centerC(dim_of_algebra);  
  centerC.v[1] = center.x;
  centerC.v[2] = center.y;
  centerC.v[3] = center.z;
  centerC.setE();
  // Find the directed distance between the center and the real point on the plane:
  clifford d = ddist( x, centerC );
  // Move centerC so that it lies on the plane:
  clifford p0(dim_of_algebra);
  p0.v[1] = centerC.v[1] + d.v[1];
  p0.v[2] = centerC.v[2] + d.v[2];
  p0.v[3] = centerC.v[3] + d.v[3];
  //clifford p0 = dot(dir, x);
  // Project unto the affine plane
  //p0.normalizeE();  
  Tcomp x0 = p0.v[1], y0 = p0.v[2], z0 = p0.v[3];

  // We translate the origin to a place outside the line o-p0.
  // The translation will be the normal with permuted elements.
  vx = ny;
  vy = -nz;
  vz = nx;

  clifford neworigin(dim_of_algebra);
  neworigin.v[1] = vx;
  neworigin.v[2] = vy;
  neworigin.v[3] = vz;
  neworigin.setE();
  
  // Now we build a new line with neworigin and the normal vector.
  clifford normal(dim_of_algebra);
  normal.v[1] = nx;
  normal.v[2] = ny;
  normal.v[3] = nz;
  clifford newline = neworigin ^ normal;
  
  // Now we find the intersection of this new line with the original plane
  clifford p1 = meetPlaneLine(newline, x);
  p1.normalizeE();  
  // Find the vector joining both points
  Tcomp ax = p1.v[1] - p0.v[1];
  Tcomp ay = p1.v[2] - p0.v[2];
  Tcomp az = p1.v[3] - p0.v[3];
  
  // Do the cross product of the normal and the vector p1-p0
  // nx ny nz
  // ax ay az
  Tcomp bx = ny*az - nz*ay;
  Tcomp by = nz*ax - nx*az;
  Tcomp bz = nx*ay - ny*ax;  
  
  // Now we normalize both vectors and halve them
  Tcomp a = distance / (sqrt( ax*ax + ay*ay + az*az ) * 2);
  ax *= a; ay *= a; az *= a;
  
  Tcomp b = distance / (sqrt( bx*bx + by*by + bz*bz ) * 2);
  bx *= b; by *= b; bz *= b;
  
  Tcomp addx = ax + bx;
  Tcomp addy = ay + by;
  Tcomp addz = az + bz;
  
  Tcomp subx = ax - bx;
  Tcomp suby = ay - by;
  Tcomp subz = az - bz;
  
  // a and b are perpendicular, so we can make a square centered on p0
  // a + b
  p[0].x = x0 + addx;
  p[0].y = y0 + addy;
  p[0].z = z0 + addz;
  
  // -a + b
  p[1].x = x0 - subx;
  p[1].y = y0 - suby;
  p[1].z = z0 - subz;  
  
  // -a - b
  p[2].x = x0 - addx;
  p[2].y = y0 - addy;
  p[2].z = z0 - addz;
  
  // a - b
  p[3].x = x0 + subx;
  p[3].y = y0 + suby;
  p[3].z = z0 + subz;
  return true;
}

// **************************** MISC FUNCTIONS **************************** //
// Calculates and returns the motor from line l1 to l2
// Also calculates the translator moving l1 to the origin so that a full transformation
// may be calculated by first moving l1 to the origin, applying the motor returned by this
// function and inverting the translation to the origin. 
clifford calcMotorLineLine(const clifford &l1, const clifford &l2, clifford &transOrigin) {
  clifford dist, p1, p2;
  dist = ddistLineLineNPoints(l1, l2, p1, p2);

  // Calculate the translator moving l1 into l2:
  clifford trans = makeTranslator( 0.5 * dist );
  // Calculate the translator moving p1 to the origin
  transOrigin = makeTranslator( ee, p1 );  

  // Calculate the rotor that makes both lines parallel
  clifford dir1 = pdotEB(l1);
  clifford dir2 = pdotEB(l2);
  dir1.norm(); dir2.norm();
  Tscalar cosang = dir1.v[1]*dir2.v[1] + dir1.v[2]*dir2.v[2] + dir1.v[3]*dir2.v[3];
  Tscalar ang2 = acos(cosang) / 2;
  // Calculate the axis of rotation by a cross product  
  clifford v(dim_of_algebra);
  v.v[1] = dir1.v[3]*dir2.v[2] - dir1.v[2]*dir2.v[3];
  v.v[2] = dir1.v[1]*dir2.v[3] - dir1.v[3]*dir2.v[1];
  v.v[3] = dir1.v[2]*dir2.v[1] - dir1.v[1]*dir2.v[2];
  clifford rotor = makeRotor(v, ang2);  

  // Return the motor that moves l1 to l2
  return trans * rotor;
}

// Calculates and returns the motor from line l1 to l2
// Also calculates the translator moving l1 to the origin so that a full transformation
// may be calculated by first moving l1 to the origin, applying the motor returned by this
// function and inverting the translation to the origin. 
void calcMotorLineLine(const clifford &l1, const clifford &l2, 
					   clifford &rotor, clifford &trans,
					   clifford &transOrigin) {
  clifford dist, p1, p2;
  dist = ddistLineLineNPoints(l1, l2, p1, p2);

  // Calculate the translator moving l1 into l2:
  trans = makeTranslator( 0.5 * dist );
  // Calculate the translator moving p1 to the origin
  transOrigin = makeTranslator( ee, p1 );  

  // Calculate the rotor that makes both lines parallel
  clifford dir1 = pdotEB(l1);
  clifford dir2 = pdotEB(l2);
  dir1.norm(); dir2.norm();
  Tscalar cosang = dir1.v[1]*dir2.v[1] + dir1.v[2]*dir2.v[2] + dir1.v[3]*dir2.v[3];
  Tscalar ang2 = acos(cosang) / 2;
  // Calculate the axis of rotation by a cross product  
  clifford v(dim_of_algebra);
  v.v[1] = dir1.v[3]*dir2.v[2] - dir1.v[2]*dir2.v[3];
  v.v[2] = dir1.v[1]*dir2.v[3] - dir1.v[3]*dir2.v[1];
  v.v[3] = dir1.v[2]*dir2.v[1] - dir1.v[1]*dir2.v[2];
  rotor = makeRotor(v, ang2);
}

clifford planeEqToClifford(Tcomp A, Tcomp B, Tcomp C, Tcomp D) {
  clifford x(dim_of_algebra);
  
  x.set(A / 2, 234);
  x.set(A / 2, 235);
  
  x.set(-B / 2, 134);
  x.set(-B / 2, 135);
  
  x.set(C / 2, 124);
  x.set(C / 2, 125);
  
  x.set(-D, 123);
  
  return x;
}

// Returns the total angle of rotation and distance of translation in EstMotor
void GetAngleAndDistance(clifford EstMotor, double &Ang, double &Dist) {
  // Normalize Rotor part of the motor
  double x = EstMotor.get(12), y = EstMotor.get(13), z = EstMotor.get(23), w = EstMotor.get(0);
  double M = sqrt(x*x + y*y + z*z + w*w);
  if (M == 0) {
    std::cerr << "No rotor part, this is a pure translator" << std::endl;
    Ang = 0;
    // Find out the translation
    double x = EstMotor.get(14)*2, y = EstMotor.get(24)*2, z = EstMotor.get(34)*2;
    Dist = sqrt(x*x + y*y + z*z);
    std::cerr << "[" << x << ", " << y << ", " << z << "]" << std::endl;
    //std::cerr << "Distance: " << Dist << std::endl;    
  } else {
    EstMotor = EstMotor / M;
    double ang1 = 2 * acos( EstMotor.get(0) ) / 0.01745;
    double ang2 = 2 * acos( -EstMotor.get(0) ) / 0.01745;
    Ang = ang1 < ang2 ? ang1 : ang2;
    //std::cerr << "Angle of rotation: " << Ang << std::endl;
    
    // Now find out the translation    
    clifford div = inverse( cos((Ang * 0.01745) / 2) * e0 + sin((Ang * 0.01745) / 2)*e12 );
    clifford Trans1 = div * EstMotor;
    //std::cerr << "Trans1: " << Trans1 << std::endl;    
    double x = Trans1.get(14)*2, y = Trans1.get(24)*2, z = Trans1.get(34)*2;    
    //std::cerr << "[" << x << ", " << y << ", " << z << "]" << std::endl;
    Dist = sqrt(x*x + y*y + z*z);
    //std::cerr << "Distance: " << Dist << std::endl;
  }
}

void GetRotorAndTranslator(clifford EstMotor, clifford &Rotor, clifford &Translator) {
  // Normalize Rotor part of the motor
  double x = EstMotor.get(12), y = EstMotor.get(13), z = EstMotor.get(23), w = EstMotor.get(0);
  double M = sqrt(x*x + y*y + z*z + w*w);  
  if (M == 0) {
    std::cerr << "No rotor part, this is a pure translator" << std::endl;
    Rotor = clifford(dim_of_algebra);
    Translator = EstMotor;
  } else {
    EstMotor = EstMotor / M;
    Rotor = EstMotor.get(0)*e0 + EstMotor.get(12)*e12 + EstMotor.get(23)*e23 + EstMotor.get(13)*e13;
    /*
    double ang1 = 2 * acos( EstMotor.get(0) ) / 0.01745;
    double ang2 = 2 * acos( -EstMotor.get(0) ) / 0.01745;
    double Ang = ang1 < ang2 ? ang1 : ang2;
   
    // Now find out the translation    
    double s = sin(Ang * 0.01745) / 2;
    Rotor = cos((Ang * 0.01745) / 2) * e0 + s*x*e23 - s*y*e13 + s*z*e12;
    */
    clifford div = inverse( Rotor );
    //Translator = div * EstMotor;
    Translator = EstMotor * div;
    //std::cerr << "Translator: " << Translator << std::endl;
    //double x = Translator.get(14)*2, y = Translator.get(24)*2, z = Translator.get(34)*2;    
    //std::cerr << "[" << x << ", " << y << ", " << z << "]" << std::endl;
  }
}
// **************************** INTERFACE TO TMATRIX FUNCTIONS **************************** //
/*
Matrix<float> toMatrix( const clifford &motor ) {
  Matrix<float> *r = new Matrix<float>(8,1);
  r->data[0][0] = motor.get(0);
  r->data[1][0] = motor.get(12);
  r->data[2][0] = motor.get(23);
  r->data[3][0] = - motor.get(13);
  
  r->data[4][0] = 2 * motor.get(1234);
  // e34 dots to -e3 and maps to -e12
  r->data[5][0] = - 2 * motor.get(34);
  // e14 dots to -e1 and maps to -e23
  r->data[6][0] = - 2 * motor.get(14);  
  // e24 dots to -e2 and maps to -e31
  r->data[7][0] = 2 * motor.get(24);  
  return *r;
}

Matrix<double> toMatrix( const clifford &motor ) {
  Matrix<double> *r = new Matrix<double>(8,1);
  r->data[0][0] = motor.get(0);
  r->data[1][0] = motor.get(12);
  r->data[2][0] = motor.get(23);
  r->data[3][0] = - motor.get(13);
  
  r->data[4][0] = 2 * motor.get(1234);
  // e34 dots to -e3 and maps to -e12
  r->data[5][0] = - 2 * motor.get(34);
  // e14 dots to -e1 and maps to -e23
  r->data[6][0] = - 2 * motor.get(14);  
  // e24 dots to -e2 and maps to -e31
  r->data[7][0] = 2 * motor.get(24);  
  return *r;
}
*/

clifford MotorToLine(clifford m) {
  clifford line(dim_of_algebra); 
  Tcomp x; 
  bool flag = true;
  // The components e23,e31,e12 from the motor m are placed in the 
  // components I*e23,I*e31,I*e12 respectively on the line.
  x = m.get(23) / 2; // I*e23 = -0.5*(e14 + e15)
  line.set( x, 14 ); line.set( x, 15 );
  // Check for lines at infinity...
  flag = flag & (fabs( x ) <= ROUNDOFFERROR);
  
  x = - m.get(13) / 2; // I*e13 = 0.5*(e24 + e25)
  line.set( x, 24 ); line.set( x, 25 );
  flag = flag & (fabs( x ) <= ROUNDOFFERROR);
  
  x = m.get(12) / 2; // I*e12 = -0.5*(e34 + e35)
  line.set( x, 34 ); line.set( x, 35 );
  flag = flag & (fabs( x ) <= ROUNDOFFERROR);
  
  if (flag) { // We have a line at infinity, representing a pure translation
    x = m.get(14) / 2;
    line.set(x, 14); line.set(x, 15);

    x = m.get(24) / 2;
    line.set(x, 24); line.set(x, 25);
    
    x = m.get(34) / 2;
    line.set(x, 34); line.set(x, 35);
    
    return line;
  }
  
  // Now, the other components are in e1*eb, e2*eb, e3*eb, since eb = e4 - e5, we
  // shall take the e4 component to keep the sign ok, so, the components are:
  // e23 <- e14 (from e1*eb)
  line.set(m.get(14), 23);
  
  // e31 <- e24 (from e2*eb)
  line.set(-m.get(24), 13);
  
  // e12 <- e34 (from e3*eb)
  line.set(m.get(34), 12);
  
  return line;
}

/*
clifford LineToMotor(clifford axis, Tcomp theta) {
  register int i;
  Tcomp r[8], m = 0;
  
  // e14 dots to -e1 and maps to -e23
  r[1] = 2 * axis.get(14);  
  // e24 dots to -e2 and maps to -e31
  r[2] = 2 * axis.get(24);    
  // e34 dots to -e3 and maps to -e12
  r[3] = 2 * axis.get(34);  
  r[5] = axis.get(23);
  r[6] = -axis.get(13);
  r[7] = axis.get(12);  
  for (i = 1; i <= 3; i++) m += r[i]*r[i];
  m = sqrt(m);
  for (i = 1; i <= 8; i++) r[i] /= m;
  
  // Now, add the stuff to make this a line...  
  Tcomp s = sin(theta/2), c = cos(theta/2);
  for (i = 1; i < 8; i++) r[i] *= s;
  r[0] = c;

  clifford x(dim_of_algebra);
  std::cerr << "LineToMotor1" << std::endl;
  x.set(r[0], 0);
  x.set(r[1], 23);
  x.set(-r[2], 13);
  x.set(r[3], 12);  
  std::cerr << "LineToMotor2" << std::endl;
  Tcomp t = -r[4]; x.set(t, 1234); x.set(-t, 1235);  
  t = r[5]; x.set(t, 14); x.set(-t, 15);  
  t = r[6]; x.set(t, 24); x.set(-t, 25);    
  t = r[7]; x.set(t, 34); x.set(-t, 35);  
  std::cerr << "LineToMotor3 " << x << std::endl;
  return x;
}
*/
// This version does exactly the same as the above function, but it's a little bit less obscure
clifford LineToMotor(clifford axis, Tcomp theta) {
  register int i;

  Tcomp m = 0;
  Matrix<Tcomp> a(8,1);
  LineToMatrix(a, axis);  
  // Normalize a
  for (i = 4; i < 8; i++)
	m += a[i][0]*a[i][0];
  a = a / sqrt(m);
  
  // Debug
  //std::cerr << "(LineToMotor) temp line: " << LineToClifford( a ) << std::endl;

  // Swap the rows of a (just like when we swap the rows to get the line out of a motor...
  Matrix<Tcomp> Tau(8,8);
  Tau[5][1] = Tau[6][2] = Tau[7][3] = 1;  
  Tau[1][5] = Tau[2][6] = Tau[3][7] = 1;
  a = Tau * a;
  
  // Debug
  //std::cerr << "(LineToMotor) temp motor: " << MotorToClifford( a ) << std::endl;
  
  // Now, add the stuff to make this a line...  
  Tcomp s = sin(theta/2), c = cos(theta/2);
  for (i = 1; i < 8; i++)
	a[i][0] *= s;
  a[0][0] = c;

  return MotorToClifford(a);  
}

clifford InterpolateMotor(clifford motor, double Percentage) {
  // Get components
  double R0 = motor.get(0), R1 = motor.get(23), R2 = motor.get(13), R3 = motor.get(12);
  clifford OriginalRotor = R0*e0 + R1*e23 + R2*e13 + R3*e12;    
  clifford div = inverse( OriginalRotor );
  clifford OriginalTranslator = motor * div;
  double TX = OriginalTranslator.get(14), TY = OriginalTranslator.get(24), TZ = OriginalTranslator.get(34);
  
  // Interpolate the rotor part
  double FinalAng = acos( R0 ), CurAng = Percentage * FinalAng;
  double M = sqrt(R1*R1 + R2*R2 + R3*R3);
  R1 /= M;
  R2 /= M;
  R3 /= M;
  clifford Rotor = cos( CurAng )*e0 + sin( CurAng )*( R1*e23 + R2*e13 + R3*e12 );
  
  // Interpolate the translator
  TX *= Percentage;
  TY *= Percentage;
  TZ *= Percentage;
  clifford Translator = 1*e0 + (TX*e14 - TX*e15) + (TY*e24 - TY*e25) + (TZ*e34 - TZ*e35);
 
  return Translator * Rotor;    
}

//@1-------------------------------------------------------------------------------------------------------------
int
Whatis (const clifford & Q)
{
  if (fabs (Q.get (1)) > 0.0001 || fabs (Q.get (2)) > 0.0001
      || fabs (Q.get (3)) > 0.0001)
    {
      return 1;
    }
  if (fabs (Q.get (12)) > 0.0001 || fabs (Q.get (23)) > 0.0001
      || fabs (Q.get (13)) > 0.0001 || fabs (Q.get (34)) > 0.0001
      || fabs (Q.get (14)) > 0.0001 || fabs (Q.get (24)) > 0.0001)
    {
      return 2;
    }
  if (fabs (Q.get (123)) > 0.0001)
    {
      return 4;
    }
  if (fabs (Q.get (124)) > 0.0001 || fabs (Q.get (134)) > 0.0001
      || fabs (Q.get (234)) > 0.0001 || fabs (Q.get (145)) > 0.0001
      || fabs (Q.get (245)) > 0.0001 || fabs (Q.get (345)) > 0.0001)
    {
      return 3;
    }
  if (fabs (Q.get (1234)) > 0.0001 || fabs (Q.get (1245)) > 0.0001
      || fabs (Q.get (1345)) > 0.0001 || fabs (Q.get (2345)) > 0.0001)
    {
      if (fabs (fabs (Q.get (1234)) - fabs (Q.get (1235))) > 0.01)
	{
	  return 6;
	}
      else
	{
	  return 5;
	}

    }

  return 0;
}

//@1-------------------------------------------------------------------------------------------------
clifford
AtoC (clifford & xh)
{
  clifford P1 = (xh * xh);
  xh =
    xh + (P1.get (0) / 2.0f - 0.5) * e4 + (P1.get (0) / 2.0f + 0.5) * e5 - ee;
  return 2 * xh;
}

//@1-----------------------------------------------------------------------------------------------------
clifford
CtoA (clifford & L)
{

  if (Whatis (L) == 1)
    {
      clifford Q = L;
      Q.v[4] *= -1;
      Q = toAffine (Q);
      Q.normalizeE ();
      return Q;
    }
  if (Whatis (L) == 5)
    {
      clifford s (dim_of_algebra);
      s = L.get (1234) * (e1 ^ e2 ^ e3);
      s = -(0.25) * (s + L * ee);
      return s;
    }
  return ((dot (eb, (L - ((ee * L) ^ eb)))) + 2 * ee * L) / 4.0f;

}

//@1------------------------------------------------------------------------------------------
clifford
Cmeet (clifford & Q1, clifford & Q2)
{
  //LINE
  if (Whatis (Q1) == 3)
    {

      if (Whatis (Q2) == 5)
	{
	  return dot (dot (Q1, Q2 * (e123 ^ ee ^ eb)), eb);
	}
      if (Whatis (Q2) == 6)
	{
	  return (-1 * e123 ^ ee ^ eb) *
	    ((Q2 * (e123 ^ ee ^ eb)) ^ (Q1 * (e123 ^ ee ^ eb)));
	}



    }
  //CIRCLE        
  if (Whatis (Q1) == 4)
    {

      if (Whatis (Q2) == 5)
	{
	  return (-1 * e123 ^ ee ^ eb) *
	    ((Q2 * (e123 ^ ee ^ eb)) ^ (Q1 * (e123 ^ ee ^ eb)));
	}
      if (Whatis (Q2) == 6)
	{
	  return (-1 * e123 ^ ee ^ eb) *
	    ((Q2 * (e123 ^ ee ^ eb)) ^ (Q1 * (e123 ^ ee ^ eb)));
	}

    }

  //PLANE
  if (Whatis (Q1) == 5)
    {

      if (Whatis (Q2) == 3)
	{
	  return dot (dot (Q1, Q2 * (e123 ^ ee ^ eb)), eb);
	}
      if (Whatis (Q2) == 5)
	{
	  return (-1 * e123 ^ ee ^ eb) *
	    ((Q2 * (e123 ^ ee ^ eb)) ^ (Q1 * (e123 ^ ee ^ eb)));
	}
      if (Whatis (Q2) == 6)
	{
	  return (-1 * e123 ^ ee ^ eb) *
	    ((Q2 * (e123 ^ ee ^ eb)) ^ (Q1 * (e123 ^ ee ^ eb)));
	}
      if (Whatis (Q2) == 4)
	{
	  return (-1 * e123 ^ ee ^ eb) *
	    ((Q2 * (e123 ^ ee ^ eb)) ^ (Q1 * (e123 ^ ee ^ eb)));
	}
    }
  //ESPHERE
  if (Whatis (Q1) == 6)
    {

      if (Whatis (Q2) == 6)
	{
	  return (-1 * e123 ^ ee ^ eb) *
	    ((Q2 * (e123 ^ ee ^ eb)) ^ (Q1 * (e123 ^ ee ^ eb)));
	}
      if (Whatis (Q2) == 5)
	{
	  return (-1 * e123 ^ ee ^ eb) *
	    ((Q2 * (e123 ^ ee ^ eb)) ^ (Q1 * (e123 ^ ee ^ eb)));
	}
      if (Whatis (Q2) == 3)
	{
	  return (-1 * e123 ^ ee ^ eb) *
	    ((Q2 * (e123 ^ ee ^ eb)) ^ (Q1 * (e123 ^ ee ^ eb)));
	}
      if (Whatis (Q2) == 4)
	{
	  return (-1 * e123 ^ ee ^ eb) *
	    ((Q2 * (e123 ^ ee ^ eb)) ^ (Q1 * (e123 ^ ee ^ eb)));
	}


    }





  return ee ^ (meet (dot (e4, Q1), dot (e4, Q2)));
  //return        dot(dot(Q1,Q2*(e123^ee^eb)),eb);
}

//@1----------------------------------------------------------------------------------------------------------
clifford
Cdist (clifford Q1, clifford Q2)
{
  clifford Ic = e45 ^ e123;
  //DISTANCIA DEL PUNTO A....
  if (Whatis (Q1) == 1)
    {
      //...PUNTO
      if (Whatis (Q2) == 1)
	{
	  return Q1 ^ Q2;
	}

      //...PAR DE PUNTOS      
      if (Whatis (Q2) == 2)
	{
	  clifford PP1 = Q1 ^ PPcomp (Q2, 0);
	  clifford PP2 = Q1 ^ PPcomp (Q2, 1);
	  if (fabs (PPcomp (PP1, 3).get (0)) < fabs (PPcomp (PP2, 3).get (0)))
	    {
	      return PP1;
	    }
	  else
	    {
	      return PP2;
	    }
	}
      //...LINEA
      if (Whatis (Q2) == 3)
	{
	  clifford d = ddist (CtoA (Q1), CtoA (Q2));
	  clifford x2 = CtoA (Q1) - d;
	  x2 = AtoC (x2);
	  return Q1 ^ x2;
	}
      //...CIRCULO
      if (Whatis (Q2) == 4)
	{
	  clifford base = Q2 ^ ee;
	  clifford PP1 = Cdist (Q1, base);
	  clifford x1 = PPcomp (PP1, 1);
	  clifford x2 = PPcomp (PP1, 0);
	  clifford Eje = (Q2 * Ic) ^ ee;
	  clifford c = Cmeet (base, Eje);
	  c = -1 * c / dot (c, ee).get (0);
	  c = 0.5 * (c + eb) + ee;
	  c = AtoC (c);
	  clifford L1 = c ^ x2 ^ ee;
	  double r =
	    sqrt (fabs (dot (Q2, Q2).get (0) / dot (base, base).get (0))) / 2;
	  clifford S1 = c - 2 * r * r * ee;
	  S1 = S1 * Ic;
	  clifford PP2 = Cmeet (L1, S1);
	  return Cdist (x1, PP2);

	}
      //...PLANO
      if (Whatis (Q2) == 5)
	{
	  clifford d = ddist (CtoA (Q1), CtoA (Q2));
	  clifford x2 = CtoA (Q1) - d;
	  x2 = AtoC (x2);
	  return Q1 ^ x2;

	}
      //...ESFERA
      if (Whatis (Q2) == 6)
	{

	  clifford S2 = Q2 * (e45 ^ e123);
	  double esc = S2.get (4) - S2.get (5);
	  S2 = S2 / esc;

	  //double radio=sqrt(dot(S2,S2).get(0)); // @3 inecesario
	  clifford c = S2 + 0.25 * (S2 * S2 * ee);
	  clifford line = c ^ Q1 ^ ee;
	  clifford PP1 = Cmeet (line, Q2);
	  return Cdist (Q1, PP1);

	}

    }

  //DISTANCIA DEL PAR DE PUNTOS A....
  if (Whatis (Q1) == 2)
    {
      //...PUNTO
      if (Whatis (Q2) == 1)
	{
	  return Cdist (Q2, Q1);
	}


      //...PP,LINEA,CIRCULO,PLANO y ESFERA
      else
	{
	  clifford PP1 = Cdist (PPcomp (Q1, 0), Q2);
	  clifford PP2 = Cdist (PPcomp (Q1, 1), Q2);
	  if (fabs (PPcomp (PP1, 3).get (0)) < fabs (PPcomp (PP2, 3).get (0)))
	    {
	      return PP1;
	    }
	  else
	    {
	      return PP2;
	    }
	}



    }
  //DISTANCIA DE LA LIEA A....
  if (Whatis (Q1) == 3)
    {
      //...PUNTO
      if (Whatis (Q2) == 1)
	{
	  return Cdist (Q2, Q1);
	}

      //...PAR DE PUNTOS
      if (Whatis (Q2) == 2)
	{
	  return Cdist (Q2, Q1);
	}


      //..LINEA
      if (Whatis (Q2) == 3)
	{
	  clifford x1 (dim_of_algebra);
	  clifford x2 (dim_of_algebra);

	  ddistLineLineNPoints (CtoA (Q1), CtoA (Q2), x1, x2);
	  x1.normalizeE ();
	  x2.normalizeE ();
	  x1 = AtoC (x1);
	  x2 = AtoC (x2);
	  return x1 ^ x2;
	}

      //...CIRCULO                                    
      if (Whatis (Q2) == 4)
	{

	  clifford base = Q2 ^ ee;
	  clifford Eje = (Q2 * Ic) ^ ee;
	  clifford c = Cmeet (base, Eje);
	  c = -1 * c / dot (c, ee).get (0);
	  c = 0.5 * (c + eb) + ee;
	  c = AtoC (c);
	  clifford L1 = Cdist (c, Q1) ^ ee;
	  clifford Pi1 = L1 ^ (Q1 * e45);
	  clifford PP1 = Cmeet (Pi1, Q2);
	  //cDraw(PP1);
	  return Cdist (PP1, Q1);
	}


      //..PLANO
      if (Whatis (Q2) == 5)
	{

	  return Q1 ^ Q2;

	}
      //..ESFERA
      if (Whatis (Q2) == 6)
	{


	  clifford S2 = Q2 * (e45 ^ e123);
	  double esc = S2.get (4) - S2.get (5);
	  S2 = S2 / esc;
	  double radio = sqrt (dot (S2, S2).get (0));
	  clifford c = S2 + 0.25 * (S2 * S2 * ee);
	  clifford ac = CtoA (c);
	  ac.normalizeE ();
	  clifford d = ddist (ac, CtoA (Q1));
	  clifford x2 = ac - d;
	  double mag = sqrt (dot (d, d).get (0));
	  d = d / mag;
	  if (mag > radio)
	    {
	      clifford x1 = ac - radio * d;
	      return AtoC (x1) ^ AtoC (x2);
	    }
	  else
	    {
	      return Cmeet (Q1, Q2);
	    }
	}




    }

  //DISTANCIA DEL CIRCULO A....
  if (Whatis (Q1) == 4)
    {
      //...PUNTO
      if (Whatis (Q2) == 1)
	{
	  return Cdist (Q2, Q1);
	}
      //...PP
      if (Whatis (Q2) == 2)
	{
	  return Cdist (Q2, Q1);
	}
      //..LINEA
      if (Whatis (Q2) == 3)
	{
	  return Cdist (Q2, Q1);
	}
      //..CIRCULO
      if (Whatis (Q2) == 4)
	{
	  clifford Pi1 = Q1 ^ ee;
	  //cDraw(Pi1);
	  clifford PP1 = Cdist (Pi1, Q2);

	  //cDraw(PPcomp(PP1,1));
	  clifford PP2 = Cdist (PPcomp (PP1, 1), Q1);
	  //cDraw(PP2);

	  return PP2;

	}
      //..PLANO
      if (Whatis (Q2) == 5)
	{
	  clifford base1 = Q1 ^ ee;
	  clifford Eje1 = (Q1 * Ic) ^ ee;
	  clifford c1 = Cmeet (base1, Eje1);
	  c1 = -1 * c1 / dot (c1, ee).get (0);
	  c1 = 0.5 * (c1 + eb) + ee;
	  c1 = AtoC (c1);
	  clifford N1 = Cdist (c1, Q2) ^ ee;
	  clifford Pi1 = N1 ^ (Eje1 * e45);
	  clifford PP1 = Cmeet (Pi1, Q1);
	  //cDraw(Cmeet(Q1,Q2));
	  clifford PP3 = Cmeet (Q1, Q2);
	  clifford z = PPcomp (PP3, 0) ^ Q1;
	  clifford PP2 = Cdist (PP1, Q2);
	  if (fabs (z.get (0)) < 0.00001)
	    {
	      return PP3;
	    }
	  {
	    return PP2;
	  }

	}


    }
  //DISTANCIA DEL PLANO A....
  if (Whatis (Q1) == 5)
    {
      //...PUNTO
      if (Whatis (Q2) == 1)
	{
	  return Cdist (Q2, Q1);
	}
      //...PP 
      if (Whatis (Q2) == 2)
	{
	  return Cdist (Q2, Q1);
	}
      //...LINEA
      if (Whatis (Q2) == 3)
	{
	  return Cdist (Q2, Q1);
	}
      //...CIRCULO
      if (Whatis (Q2) == 4)
	{
	  return Cdist (Q2, Q1);
	}
      //...PLANO


      //...ESFERA
      if (Whatis (Q2) == 6)
	{

	  clifford S1 = Q2 * (e45 ^ e123);
	  double esc1 = S1.get (4) - S1.get (5);
	  S1 = S1 / esc1;
	  double radio1 = sqrt (dot (S1, S1).get (0));
	  clifford c1 = S1 + 0.25 * (S1 * S1 * ee);
	  clifford ac1 = CtoA (c1);
	  ac1.normalizeE ();
	  clifford d = ddist (ac1, CtoA (Q1));
	  clifford x2 = ac1 - 1 * d;
	  double mag = sqrt (dot (d, d).get (0));
	  if (mag > radio1)
	    {
	      d = d / mag;
	      clifford x1 = ac1 - radio1 * d;
	      return AtoC (x1) ^ AtoC (x2);
	    }
	  else
	    {
	      return Cmeet (Q1, Q2);
	    }

	}
    }
  //DISTANCIA DE LA ESFERA A....
  if (Whatis (Q1) == 6)
    {

      //...ESFERA
      if (Whatis (Q2) == 6)
	{
	  clifford S1 = Q1 * (e45 ^ e123);
	  double esc1 = S1.get (4) - S1.get (5);
	  S1 = S1 / esc1;
	  double radio1 = sqrt (dot (S1, S1).get (0));
	  clifford c1 = S1 + 0.25 * (S1 * S1 * ee);

	  clifford S2 = Q2 * (e45 ^ e123);
	  double esc2 = S2.get (4) - S2.get (5);
	  S2 = S2 / esc2;
	  double radio2 = sqrt (dot (S2, S2).get (0));
	  clifford c2 = S2 + 0.25 * (S2 * S2 * ee);
	  clifford ac1 = CtoA (c1);
	  clifford ac2 = CtoA (c2);
	  clifford d = ddist (ac1, ac2);
	  double mag = sqrt (dot (d, d).get (0));
	  d = d / mag;


	  if ((radio1 + radio2) > mag)
	    {
	      if (mag < (radio1 - radio2))
		{
		  std::cerr << "Esfera dos contenida en uno" << std::endl;
		  clifford x1 = ac1 - radio1 * d;
		  clifford x2 = ac2 - radio2 * d;
		  return AtoC (x1) ^ AtoC (x2);
		}
	      if (mag < (radio2 - radio1))
		{
		  std::cerr << "Esfera uno contenida en dos" << std::endl;
		  clifford x1 = ac1 + radio1 * d;
		  clifford x2 = ac2 + radio2 * d;
		  return AtoC (x1) ^ AtoC (x2);
		}
	      return Cmeet (Q1, Q2);


	    }

	  clifford x1 = ac1 - radio1 * d;
	  clifford x2 = ac2 + radio2 * d;

	  return AtoC (x1) ^ AtoC (x2);
	}
      //PUNTO,PP,LINEA,CIRCULO,PLANO                          
      else
	{
	  return Cdist (Q2, Q1);
	}

    }

  return (1);
}

//@1----------------------------------------------------------------------------------- 
clifford
PPcomp (clifford PP, char subindice) {

  clifford D = dot (PP, einf);
  //D = D / sqrt (dot (D, D).get (0));
  //clifford L = PP ^ einf;
  //clifford S = PP * (L / dot (L, L).get (0));
  //clifford S = PP / L;

  //RADIO, CENTRO Y NORMA
  //double r = sqrt (dot (S, S).get (0)) / 2.0;
  //double n = -1.0 * dot (S, ee).get (0);
  //clifford C = S + 0.5 * r * r * n * ee;
  //C = CtoA (C);

  //clifford p1 = (C.v[1] - r * D.v[1]) * e1 + (C.v[2] - r * D.v[2]) * e2 + (C.v[3] - r * D.v[3]) * e3 + ee;
  //clifford p1((C.v[1] - r * D.v[1]), (C.v[2] - r * D.v[2]), (C.v[3] - r * D.v[3]));
  clifford p1 = -sqrt( dot(PP,PP).get(0) ) + PP;
  //clifford p2 = (C.v[1] + r * D.v[1]) * e1 + (C.v[2] + r * D.v[2]) * e2 + (C.v[3] + r * D.v[3]) * e3 + ee;
  //clifford p2((C.v[1] + r * D.v[1]), (C.v[2] + r * D.v[2]), (C.v[3] + r * D.v[3]));
  clifford p2 =  sqrt( dot(PP,PP).get(0) ) + PP;

  // Regresa el primer punto
  // a^b  -> regresa a
  if (subindice == 0)
    {
      //return AtoC (p1);
      return (p1/D);
    }
  // Regresa el segundo punto
  // a^b  -> regresa b
  if (subindice == 1)
    {
      //return AtoC (p2);
      return (p2/D);
    }
  // Regresa la dirección
  if (subindice == 2)
    {
      //return dot ((PP ^ ee) * ee, eb);
      return dot((PP^einf), e45);
    }
  // Regresa la Distancia
  if (subindice == 3)
    {
      //return 2 * r * e0;
      return (sqrt( ( (PP^einf) * (PP^einf) ).get(0) )) * e0;
    }
  return (e0);
}

// @3
// Desprecia los valores de los blades menores a 2^(-16)=1.5259e-05
clifford
desprecia (const clifford despreciado, double valor ) {
  for (int i = 0; i < despreciado.dimension; i++)
    {
      if (fabs (despreciado.v[i]) < valor)
	despreciado.v[i] = 0;
    }
  return (despreciado);
}

// @3
// Regresa el dual de una entidad en Conformal
// si esDual=true la entidad es dual y se pasa a estandar
// si es falso la entidad es estandar
clifford
dual (const clifford entidad, bool esDual){
  if (esDual) return(entidad * e12345);
  return( -1 * entidad * e12345);
}

// @3
// Regresa la distancia de un punto a una linea
// con la formula d^2=( (l* . x) / (l* . x . e))^2
Tcomp distLinPun(const clifford lineaD, const clifford punto) {
  clifford circ, plan;
  circ = dot(lineaD,punto);
  plan = dot(circ, einf);
  circ = circ/plan;
  circ = circ*circ;
  return ( sqrt( fabs(circ.v[0]) ) );
}

// @3
// Devuelve la matriz asociaada al producto clifford entre dos 
// multivectores para G410. preMult = true = que es mV * ALGO
// y preMult = false = que es ALGO * mV
Matrix<Tcomp> getMVMatrix(const clifford &mV, bool preMult){
  unsigned char i,j,k,dim = mV.dimension;
  Matrix<Tcomp> mRes(dim, dim);
  for(k=0;k<dim;k++){
    for(j=0;j<dim;j++){
      for(i=0;i<dim;i++){
	if (preMult) {
	  if( basis_mult[j][i] == k )
	    break;
	}
	else {
	  if( basis_mult[i][j] == k )
	    break;
	}
      }
      if (preMult) {
	// No borrar: La linea de abajo es para un caso genral. 
        //mRes[k][j] = basis_mult_sign[j][i] * mV[i];
        mRes[k][j] = basis_mult_sign[ (int)basis_mult[j][i] ][i] * mV[i];
      }
      else {
	// No borrar: La linea de abajo es para un caso genral. 
        //mRes[k][j] = basis_mult_sign[i][j] * mV[i];
        mRes[k][j] = basis_mult_sign[ (int)basis_mult[i][j] ][j] * mV[i];
      }
    }
  }
  return mRes;
}

// @3 
// Normaliza una entidad en conformal
clifford normC(const clifford X){
  clifford k;
  Tcomp factor;
  k = X * X;
  factor = k.v[0];
  if (factor != 0.0) {
    k = X / sqrt( fabs ( factor ) );
    return k;
  }
  // ¿es un punto?
  k = dot(einf,X);
  factor = -1 * k.v[0];
  if (factor != 0.0) {
    k = X / factor;
    return k;
  }
  return X;
}

// @3 
// Divide todos los blades entre el blade de mayor valor
// o un factor del blade mayor
clifford normD(const clifford X, float ffactor){
  clifford k(X);
  Tcomp factor=0.0;
  char c;
  for(c=0; c < X.dim(); c++){
    if ( factor < X.v[c]) factor = X.v[c];
  }
  factor*=ffactor;
  for(c=0; c < X.dim(); c++){
    k.v[c] = k.v[c]/factor;
  }
  return k;
}

// @3 
// Propiedades de una linea
clifford lineProp(clifford lnDual, char lOp ){
  /* ln = d*Ie + e*M*Ie; d= a-b vector, M=a^b bivector, m=M*Ie vector
   * lnDual = d*E + e*M
   * lOp = 0; vector Direccion; d = lnDual . E
   * lOp = 1; vector Momento;   m = e+ . ln
   * lOp = 2; vector punto mas cercano al origen en G3; p = d . (m*Ie)
   * lOp = 3; Angulo de pendiente de la linea en G2
   * lOp = 4; Distancia del segmento de la linea d=sqrt(l*l)
   */
  clifford ln, m, d = dot(lnDual,lnDual);
  lnDual = normC(lnDual);
  ln = dual(lnDual);
  switch (lOp) {
    case  1: // Momento
	     return dot(e4,ln);
	     break;
    case  2: // Punto cercano al origen
	     d = dot(lnDual,e45);
	     m = dot(e4,ln) * e123;
	     return dot(d,m);
	     break;
    case  3: // Angulo de la pendiente
	     ln=dot(lnDual,e145); // angulo entre la linea y la linea y=0
	     return ( acos(ln.v[0]) * e0 );
	     break;
    case  4: // Distancia del segmento de la linea
	     return ( sqrt(d.v[0])  * e0 );
	     break;
  }
  // Dirección
  return dot(lnDual,e45);
}

// @3
// Propiedades del Rotor
clifford rotorProp(clifford elR, char rOp) {
/* R = c + s*l
 * rOp = 0; Regresa el ángulo de rotación
 * rOp = 1; Regresa el eje (linea) de rotación
 * rOp = 2; Regresa el rotor en el origen Rs -> R
 */
  clifford regresa;
  double angulo;
  switch(rOp){
    case  0: // c = (R + ~R)/2; angulo = 2 * acos(c);
	    elR = (elR + invRotor(elR)) /2;
	    angulo  = 2 * std::acos( elR.v[0] );
	    regresa = angulo + regresa;
	   break;
    case  1: // l = R - ~R; l = normC(l);
	    elR = (elR - invRotor(elR));
	    regresa = normC(elR);
	   break;
    case  2: // Rs=TR~T; R = (Rs^E)E
	    regresa = (elR^e45)*e45;
	   break;
  }
  return regresa;
}

// @3
// Propiedades del Motor
clifford motorProp(clifford elM, char mOp) {
/* M = TR = R + eR'Ie
 * mOp = 0; Regresa el rotor
 * mOp = 1; Regresa el rotorPrimo
 * mOp = 2; Regresa el Translador
 * mOp = 3; Regresa vector de dirección del Translador
 */
  clifford regresa;
  switch(mOp){
    case  0: // R = (M^E)E
	    regresa = (elM^e45)*e45;
	   break;
    case  1: // R' = (e_ . M)Ie
	    regresa = dot(e5,elM) * e123;
	   break;
    case  2: // T=1+(e*t0)/2; t0 = 2 R' Ie ~R
	    regresa = -2* dot(e5,elM)*invRotor((elM^e45)*e45);
	    //regresa = 1 + (einf*regresa)/2;
	    regresa = makeTranslatorC(regresa.v[1], regresa.v[2], regresa.v[3]);
	   break;
    case  3: // T=1+(e*t0)/2; t0 = 2 R' Ie ~R
	    regresa = -2* dot(e5,elM)*invRotor((elM^e45)*e45);
	   break;
  }
  return regresa;
}

// @3
// Rectifica la entidad conformal.
clifford rCl(clifford elCl, int rOp ) {
  clifford regresa;
  double radio;
  switch(rOp){
    case  G410_PUNTO:
	   //regresa = dot(elCl, einf);
	   //elCl= elCl/(-regresa.v[0]);
	   //es lo mismo que arriba pero en una linea y menos operaciones
	   elCl= elCl/(elCl.v[5]-elCl.v[4]);
	   regresa.setC(elCl.v[1], elCl.v[2], elCl.v[3]);
	   break;
//    case  G410_PPUNTO:
//	   break;
//    case  G410_LINEA:
//	   break;
//    case  G410_CIRCULO:
//	   break;
//    case  G410_PLANO:
//	   break;
    case  G410_ESFERA:
	   //regresa = dot(elCl, einf);
	   //elCl= elCl/(-regresa.v[0]);
	   //es lo mismo que arriba pero en una linea y menos operaciones
	   elCl= elCl/(elCl.v[5]-elCl.v[4]);
	   regresa.setC(elCl.v[1], elCl.v[2], elCl.v[3]);
	   radio = sqrt( dot(elCl,elCl).get(0) );
	   regresa = regresa - (0.5*radio*radio)*einf;
	   break;
  };
  return (regresa);
};


// G410.h
#ifndef G410_H
#define G410_H

#include <iostream>
#include "point3d.h"
#include "TMatrix.h"

#include "textcolor.h"

#include "G410Defs.h"

#include <math.h>

//#define ROUNDOFFERROR	0.0000001
#define ROUNDOFFERROR	0.000000000000001

#define G410_PUNTO	0x01000
#define G410_PPUNTO	0x02000
#define G410_LINEA	0x04000
#define G410_CIRCULO	0x08000
#define G410_PLANO	0x10000
#define G410_ESFERA	0x20000

#define MASK_ALL_G410	0xFFFFFFFF
#define MASK_ROTOR	0x83200000
#define MASK_ROTORS	0x83FE0000
#define MASK_TRANSLATOR	0x80DE0000
#define MASK_MOTOR	0x83FE0030

typedef double Tcomp;
typedef double Tscalar;

#define cError(id) std::cerr << id << std::endl
#define cErrorR(id) std::cerr << S_RED     << id << S_RESET_TEXT << std::endl
#define cErrorG(id) std::cerr << S_GREEN   << id << S_RESET_TEXT << std::endl
#define cErrorB(id) std::cerr << S_BLUE    << id << S_RESET_TEXT << std::endl
#define cErrorC(id) std::cerr << S_CYAN    << id << S_RESET_TEXT << std::endl
#define cErrorM(id) std::cerr << S_MAGENTA << id << S_RESET_TEXT << std::endl
#define cErrorY(id) std::cerr << S_YELLOW  << id << S_RESET_TEXT << std::endl
#define cErrorW(id) std::cerr << S_WHITE   << id << S_RESET_TEXT << std::endl

#define SIGNO(num) (num < 0)?-1:1

//void cError(char *m);

//template<class Tcomp, class Tscalar> class matrix;
class matrix;

//template<class Tcomp, class Tscalar> 
class clifford {    
  public:
    int dimension;          // dimension
    Tcomp *v;               // pointer to components 
    clifford();               // clifford number with fix dimension
    clifford(int d);          // clifford number of dimension d                 
    clifford(const clifford&);
    // @3
    clifford(Tcomp x, Tcomp y, Tcomp z, int d = dim_of_algebra); // clifford number given Euclidian (x,y,z) using Julio's clifford form.
    ~clifford();

  //  []  subscripting
  Tcomp& operator[](int i);
  Tcomp operator[](int i) const;
  
  // matrix() value construction
  operator matrix();

  //  =   simple assignment
  clifford operator=(const clifford&);

  //  =  assignment componentwise with fix value
  clifford operator=(const Tcomp& value);

  //  +=  add and assign
  clifford operator+=(const clifford&);

  //  -=  subtract and assign
  clifford operator-=(const clifford&);

  //  /   scalar division
  //clifford operator/(Tscalar r);
  
  // Dot product
  //clifford operator.(Tscalar r);

  // dim()   returns the dimension
  int dim() const;

  // Componentweise scalar multiplication
  clifford
  Comp_by_Comp(clifford x, clifford y);

  // init(v) initializes the clifford with value v
  void init(Tcomp value);

  // magnitude() returns the magnitude of the vector
  Tscalar magnitude() const;

  // norm()  normalizes the vector
  void norm();

  // undef() undefines the clifford
  void undef();

  // Modifies the given component, e.g: to set the e126 part to X one would use:
  // set( X, 126 ).
  void set(Tcomp x, int Name);
  // @3 Miguel Bernal
  // Set a Conformal point from Euclidian point
  void setC(Tcomp x, Tcomp y, Tcomp z);
  // Set a Conformal point from 3D point
  void setC(Point3D po3D);
  // Set a Conformal entity from  a (n,1) matrix, con una mascara para saber si
  // esta completo el espacio o no donde sea 1 se pone el valor.
  void setM( Matrix<Tcomp> mMV, int masc = MASK_ALL_G410 );

  // Returns the named component
  Tcomp get(int Name) const;

  bool isScalar() const;
  
  // makes x = x / (x . eb)
  void normalizeE();
  // Sets x + e
  //inline void setE(); // by Mike
  void setE();
  //inline toConformal();
  //inline void toAffine();

  // @3 Miguel Bernal
  // Regresa (v[1], v[2], v[3]) como Point3D
  Point3D toP3D();
  // Regresa clifford como un vector de n,1
  Matrix<Tcomp> toMatrix();
  // Imprime el contenido del número clifford
  void dump(char *msg = "");
};

// ------------------------------------------------------------------------

//  ! conjugate
clifford operator!(const clifford &);
  
//  *   multiply matrix with clifford
clifford operator*(const matrix &, const clifford &);

//  *   product
clifford operator*(const clifford &, const clifford &);

//  /   scalar division
clifford operator/(const clifford& v, Tscalar r);
 
//  /   division clifford 
clifford operator/(const clifford& v, const clifford& w);

// The wedge product
clifford operator^(const clifford& v, const clifford& w);

// reversion
clifford operator~(const clifford r);

//  *   scalar multiplication
clifford operator*(Tscalar r, const clifford &);

//  +  add(plus)
clifford operator+(const clifford&, const clifford&);

//  +  add(plus) scalar
clifford operator+(Tscalar r, const clifford&);

//  -  subtract
clifford operator-(const clifford&, const clifford&);

// >>  input
std::istream& operator>>(std::istream&, clifford&);

// <<  output
std::ostream& operator<<(std::ostream& out, clifford const &w);

//  ==  equal
int operator==(const clifford&, const clifford&);

//  !=  not equal
int operator!=(const clifford&, const clifford&);

clifford dot(const clifford &, const clifford &);

// Square Root! Does NOT work well, the Taylor series was expanded at a = 4 and it does not
// produce good results... It does, however get the square root of a vector + scalar, which
// CLICAL does not do
//clifford sqrt(const clifford &);

// Exponential, seems to work fine for any multivector.
clifford exp(const clifford &x);  

// nth integer power
clifford pow(const clifford &x, int power);

// Square root of a Quaternion in G300
clifford Qsqrt(const clifford &q);

// Clifford conjugation
clifford cliffordConj(const clifford &x);
// Grade conjugation
clifford gradeConj(const clifford &x);
// Reverse conjugation
clifford reverseConj(const clifford &x);

// Clifford inverse
clifford inverse(const clifford &x);


// ********************************** G410 SPECIFIC FUNCTIONS ********************************** //
extern clifford ee, eb, ib3, ib12, ib23, ib31;
extern clifford einf, ezero;
extern clifford e0, e1, e2, e3, e4, e5, e12, e13, e14, e15, e23, e24, e25, e34, e35, e45, e123, e124, e125, e134, e135, e145;
extern clifford e234, e235, e245, e345, e1234, e1235, e1245, e1345, e2345, e12345;

// Initializes ee, eb, ib3, ib12, ib23, ib31
void InitG410();

// Returns true if x and y are projectively equivalent
bool projectEq(const clifford &x, const clifford &y);

// Sets (does not add) the e component on the given data.
// Example, if x = 2e1 + 3e2 is input, then the output is:
// x = 2e1 + 3e2 + 0.5e4 + 0.5e5
void setE(clifford &x);

// sets x = x / (x . eb)
void normalizeE(clifford &x);
clifford normalizeE(const clifford &x);

// Returns true if this is a zero.
bool isZero(const clifford &x);

// Return true if x has at least one blade of the specified grade.
bool hasBlade1(const clifford &x);
bool hasBlade2(const clifford &x);
bool hasBlade3(const clifford &x);

// Does a partial dot with eb, only works for homogeneous x's
// Useful to dot points, lines and planes.
clifford pdotEB(const clifford &x);

// The meet between two planes
clifford meetPlanePlane(const clifford &x, const clifford &y);

// The meet between plane-line
clifford meetPlaneLine(const clifford &x, const clifford &y);

// The meet between line-line
clifford meetLineLine(const clifford &x, const clifford &y);

// The meet operation, works with any pair of geometric entities.
clifford meet(const clifford &x, const clifford &y);

// Directed Distance between parallel entities
clifford ddistpp(const clifford &x, const clifford &y);

// The Directed distance.
clifford ddist(const clifford &x, const clifford &y);

// The Directed Distance between two lines. Also returns the points closer to each line.
clifford ddistLineLineNPoints(const clifford &l1, const clifford &l2,
							  clifford &p1, clifford &p2);

// Returns the conformal representation of the point x
clifford toConformal(const clifford &xh);
clifford toAffine(const clifford &xc);

// The input vector is normalized in each case.
// Input: the vector-axis, the angle
// A rotor that performs the desired rotation
clifford makeRotor(Tcomp vx, Tcomp vy, Tcomp vz, Tcomp ang);
clifford makeRotor(const clifford &p0, const clifford &p1, Tcomp ang);
clifford makeRotor(const clifford &vector, Tscalar ang);
// Rm should be a 3x3 rotation matrix or a 4x4 matrix with Rm[3][3] == 1
clifford makeRotor(Matrix<Tcomp> Rm);
// @3 Make a Rotor in conformal using Degrees 
clifford makeRotorC(Tcomp ang, Tcomp vx, Tcomp vy, Tcomp vz);
// @3 Returns the inverse of a rotor.
clifford invRotor(const clifford &rotor);

// Makes a translator with the given vector.
clifford makeTranslator(Tcomp vx, Tcomp vy, Tcomp vz);
clifford makeTranslator(const clifford &p0, const clifford &p1);
clifford makeTranslator(const clifford &vector);
// @3
clifford makeTranslatorC(Tcomp vx, Tcomp vy, Tcomp vz);
// Rm should be a 3x1 matrix representing a translation
clifford makeTranslator(Matrix<Tcomp> T);
// Returns the inverse of a translator.
clifford invTranslator(const clifford &trans);

// Makes an isotropic dilator that dilates scale*scale
clifford makeDilator(double scale);
// Returns the inverse of the given Dilator
clifford invDilator(clifford Dilator);
// **************************** RENDERNIG FUNCTIONS **************************** //
// Produces two endpoints to draw the given line. 
// If the line is at infinity returns false.
bool lineEqToPoly(const clifford &x, Point3D *p, Tcomp distance);
bool lineEqToPoly(const clifford &x, Point3D *p);

// Produces four points to draw the given plane, it also calculates the normal of the plane
bool planeEqToPoly(const clifford &x, Point3D *p, Point3D *PlaneNormal, Tcomp distance);
bool planeEqToPoly(const clifford &x, Point3D *p, Point3D *PlaneNormal);
// Produces a polygon centered on 'center'. If 'center' does not lie on the plane, then the nearest point is used instead.
bool planeEqToPoly(const clifford &x, Point3D center, Point3D *p, Point3D *PlaneNormal, Tcomp distance);

// **************************** MISC FUNCTIONS **************************** //
// Calculate the relative motor sending line l1 into l2, returns also the translation of l1 to the origin.
clifford calcMotorLineLine(const clifford &l1, const clifford &l2, clifford &transOrigin);
// Calculates the motor returning the rotation and translation in separate variables
void calcMotorLineLine(const clifford &l1, const clifford &l2, clifford &rotor, clifford &trans, clifford &transOrigin);
// Transforms a plane equation of the form Ax + By + Cz + D = 0 into its equivalent trivector.
clifford planeEqToClifford(Tcomp A, Tcomp B, Tcomp C, Tcomp D);
// Returns the total angle of rotation and distance of translation in EstMotor
void GetAngleAndDistance(clifford EstMotor, double &Ang, double &Dist);
void GetRotorAndTranslator(clifford EstMotor, clifford &Rotor, clifford &Translator);

// **************************** INTERFACE TO TMATRIX FUNCTIONS **************************** //
// Returns the matrix representation of the given motor/line
//Matrix<float> toMatrix( const clifford &motor );
//Matrix<double> toMatrix( const clifford &motor ); 

/*
m = a + b e12 + c e23 + d e31 + I * (k  - f e12  - g e23 - h e31)
is represented as:
Matrix<float> M(8,1)
M[0][0] = a; M[1][0] = c; M[2][0] = d; M[3][0] = b;
M[4][0] = k; M[5][0] = g; M[6][0] = h; M[7][0] = f;
*/
template <class T>
void LineToMatrix( Matrix<T> &r, const clifford &motor ) {
  r[0][0] = motor.get(0);
  r[1][0] = motor.get(23);
  r[2][0] = -motor.get(13);
  r[3][0] = motor.get(12);
  
  r[4][0] = - 2 * motor.get(1234);
  // e14 dots to -e1 and maps to -e23
  r[5][0] = 2 * motor.get(14);
  // e24 dots to -e2 and maps to -e31
  r[6][0] = 2 * motor.get(24);
  // e34 dots to -e3 and maps to -e12
  r[7][0] = 2 * motor.get(34);
}

template <class T>
void LineToMatrix6( Matrix<T> &r, const clifford &line ) {  
  r[0][0] = line.get(23);
  r[1][0] = -line.get(13);
  r[2][0] = line.get(12);

  // e14 dots to -e1 and maps to -e23
  r[3][0] = 2 * line.get(14);  
  // e24 dots to -e2 and maps to -e31
  r[4][0] = 2 * line.get(24);    
  // e34 dots to -e3 and maps to -e12
  r[5][0] = 2 * line.get(34);  
}

template <class T>
void MotorToMatrix( Matrix<T> &r, const clifford &motor ) {
  r[0][0] = motor.get(0);
  r[1][0] = motor.get(23);
  r[2][0] = -motor.get(13);
  r[3][0] = motor.get(12);
  
  r[4][0] = - motor.get(1234);
  // e14 dots to -e1 and maps to -e23
  r[5][0] = motor.get(14);
  // e24 dots to -e2 and maps to -e31
  r[6][0] = motor.get(24);
  // e34 dots to -e3 and maps to -e12
  r[7][0] = motor.get(34);
}

template <class T>
clifford LineToClifford( Matrix<T> m ) {
  clifford x(dim_of_algebra);
  T t;

  x.set(m[0][0], 0);
  x.set(m[1][0], 23);
  x.set(-m[2][0], 13);
  x.set(m[3][0], 12);
  
  t = -m[4][0] / 2;
  x.set(t, 1234); x.set(t, 1235);
  
  t = m[5][0] / 2;
  x.set(t, 14); x.set(t, 15);
  
  t = m[6][0] / 2;
  x.set(t, 24); x.set(t, 25);
  
  t = m[7][0] / 2;
  x.set(t, 34); x.set(t, 35);
  
  return x;
}

template <class T>
clifford LineToClifford6( Matrix<T> m ) {
  clifford x(dim_of_algebra);  
  T t;  

  x.set(m[0][0], 23);
  x.set(-m[1][0], 13);
  x.set(m[2][0], 12);
  
  t = m[3][0] / 2;
  x.set(t, 14); x.set(t, 15);
  
  t = m[4][0] / 2;
  x.set(t, 24); x.set(t, 25);
    
  t = m[5][0] / 2;
  x.set(t, 34); x.set(t, 35);  
  
  return x;
}

template <class T>
clifford MotorToClifford( Matrix<T> m ) {
  clifford x(dim_of_algebra);
  T t;

  x.set(m[0][0], 0);
  x.set(m[1][0], 23);
  x.set(-m[2][0], 13);
  x.set(m[3][0], 12);
  
  t = -m[4][0];
  x.set(t, 1234); x.set(-t, 1235);
  
  t = m[5][0];
  x.set(t, 14); x.set(-t, 15);
  
  t = m[6][0];
  x.set(t, 24); x.set(-t, 25);
  
  t = m[7][0];
  x.set(t, 34); x.set(-t, 35);
  
  return x;
}

/*
  Returns the screw-axis of the given motor.
  Note that the same can be accomplished with matrices by simply neglecting the scalar and pseudo scalars and swapping the
  components of the remaining elements with their dual parts. 
  For example, the screw-axis line of the motor m = [u0 u1 u2 u3 u0' u1' u2' u3'] is:
  line = [0 u1' u2' u3' 0 u1 u2 u3]
  This can be achieved with the following matrix multiplication:
  
         [ 0 0 0 0 0 0 0 0 ]
         [ 0 0 0 0 0 1 0 0 ]
         [ 0 0 0 0 0 0 1 0 ]
  line = [ 0 0 0 0 0 0 0 1 ] * motor
         [ 0 0 0 0 0 0 0 0 ]
         [ 0 1 0 0 0 0 0 0 ]
         [ 0 0 1 0 0 0 0 0 ]
         [ 0 0 0 1 0 0 0 0 ]

  In code:
  Matrix<Tcomp> Tau(8,8);
  Tau[5][1] = Tau[6][2] = Tau[7][3] = 1;  
  Tau[1][5] = Tau[2][6] = Tau[3][7] = 1;
         
  Note that in if 'motor' is a pure translation, then the result will be a line at infinity. In that case, if u1 = u2 = u3 then
  the line is simply:
  
  line = [ 0 0 0 0 0 u1' u2' u3']
  
  Which is a line that passes through the origin with the same direction as the translation. Note that this line may be anywhere just
  as long as the direction does not change, the choice of placing the line at the origin is arbitrary.
  
  3612 2914
*/
clifford MotorToLine(clifford m);
// Returns the motor which has axis as its screw axis and rotates in theta radians at each step
clifford LineToMotor(clifford axis, Tcomp theta);

// Interpolates the 'motor' producing a smooth animation between two positions. 
// 'Percentage' must be a number between 0 (original position), to 1 (returns motor, final position)
clifford InterpolateMotor(clifford motor, double Percentage);
//JULIO ZAMORA
int Whatis(const clifford &Q);
clifford AtoC(clifford &xh);
clifford Cmeet(clifford &Q1,clifford &Q2);
clifford CtoA(clifford &xh);
clifford Cdist(clifford Q1,clifford Q2);
clifford PPcomp(clifford PP, char subindice = 0);

// @3 Miguel Bernal
clifford desprecia (const clifford despreciado, double valor = 1.5259e-05 );
clifford dual (const clifford entidad, bool esDual = true);

Tcomp distLinPun(const clifford lineaD, const clifford punto);

Matrix<Tcomp> getMVMatrix(const clifford &mV, bool preMult = true);

// Implementada en MotionEst.cc
char getVersor(const clifford &antes, const clifford &despues, clifford *versor,
		int tipoVersor = MASK_MOTOR, bool normaliza = true);

clifford normC(const clifford X);
clifford normD(const clifford X, float ffactor = 1.0f);

clifford lineProp(clifford lnDual, char lOp = 0);
clifford rotorProp(clifford elR, char rOp = 0);
clifford motorProp(clifford elM, char mOp = 0);

clifford rCl(clifford elCl, int rOp = G410_ESFERA);

// @3 fin Miguel Bernal

#endif


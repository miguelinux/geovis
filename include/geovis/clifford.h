#ifndef __clifford
#define __clifford

#include <iostream.h>

void error(char *m) {
};

template<class Tcomp, class Tscalar> class clifford {
 public:
  int dimension;          // dimension
  Tcomp *v;               // pointer to components
  clifford();               // clifford number with fix dimension
  clifford(int d);          // clifford number of dimension d
  clifford(const clifford<Tcomp, Tscalar>&);
  ~clifford();

  typedef Tcomp comp;
  typedef Tscalar scalar;

  //  []  subscripting
  Tcomp& operator[](int i);
  Tcomp operator[](int i) const;

  //  =   simple assignment
  clifford operator=(const clifford &);

  //  =  assignment componentwise with fix value
  clifford operator=(const Tcomp& value);

  //  +=  add and assign
  clifford operator+=(const clifford &);

  //  -=  subtract and assign
  clifford operator-=(const clifford &);

  //  /   scalar division
  clifford operator/(Tscalar r);

  // dim()   returns the dimension
  int dim() const;

  // Componentweise scalar multiplication
  clifford Comp_by_Comp(clifford x, clifford y);

  // init(v) initializes the clifford with value v
  void init(Tcomp value);

  // norm()  normalizes the vector
  void norm();

  // undef() undefines the clifford
  void undef();
};

// ------------------------------------------------------------------------

template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>::clifford() {
  v = new Tcomp[dim_of_algebra];
  dimension = dim_of_algebra;
};

template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>::clifford(int d) {
  if (d < 0) error("clifford: bad dimension");
  v = new Tcomp[d];
  dimension = d;
// code to generate the table
};

// copy
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>::clifford(const clifford<Tcomp, Tscalar>& w) {
  dimension = w.dimension;
  if (dimension != -1) v = new Tcomp[dimension];
    else v = 0;
  for (int i = 0; i < dimension; i++) v[i] = w.v[i];
};

template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>::~clifford() {
 delete[] v;
};

//  []  subscripting
template<class Tcomp, class Tscalar>
Tcomp&
clifford<Tcomp, Tscalar>::operator[](int i) {
  if ((i < 0) || (i >= dimension)) error("clifford: index out of range");
  return(v[i]);
};

//  []  subscripting
template<class Tcomp, class Tscalar>
Tcomp
clifford<Tcomp, Tscalar>::operator[](int i) const {
  if ((i < 0) || (i >= dimension)) error("clifford: index out of range");
  return(v[i]);
};

//  =   simple assignment
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
clifford<Tcomp, Tscalar>::operator=(const clifford<Tcomp, Tscalar>& w) {
  if (dimension  == -1) {
    dimension = w.dimension;
    if (dimension != -1) v = new Tcomp[dimension];
      else v = 0;
    }
  else
    if (dimension != w.dimension) error("clifford:bad clifford size for =");
  for (int i = 0; i < dimension; i++) v[i] = w.v[i];
  return(*this);
};

// =  assignment componentwise with fix value
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
clifford<Tcomp, Tscalar>::operator=(const Tcomp& value) {
  if (dimension == -1) error("vector: vector not initialized for =");
  for (int i = 0; i < dimension; i++) v[i] = value;
  return(*this);
};

//  +=  add and assign
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
clifford<Tcomp, Tscalar>::operator+=(const clifford<Tcomp, Tscalar>& w) {
  if (dimension != w.dimension) error("clifford: bad size for +=");
  clifford<Tcomp, Tscalar> result(dimension);
  for (int i = 0; i < dimension; i++) v[i] += w.v[i];
  return(*this);
};

//  -=  subtract and assign
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
clifford<Tcomp, Tscalar>::operator-=(const clifford<Tcomp, Tscalar>& w) {

  if (dimension != w.dimension) error("bad clifford size for -");
  clifford<Tcomp, Tscalar> result(dimension);
  for (int i = 0; i < dimension; i++) v[i] -= w.v[i];
  return(*this);
};

// conjugate
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
operator!(const clifford<Tcomp, Tscalar>& w) {
  int i;
  clifford<Tcomp, Tscalar> result(w.dimension);

//For G(2,0,0)
  if(p_basis==2 && q_basis==0 && r_basis==0) {
    for(i= 0;i<w.dimension-1; i++)
      result.v[i] =w.v[i];
    result.v[3] = -w.v[3];
  }

//For G(0,2,0)
  if(p_basis==0 && q_basis==2 && r_basis==0 ) {
    result.v[0]= w.v[0];
    for(i= 1; i<w.dimension; i++)
      result.v[i]= -w.v[i];
  }

//For G(3,0,0)
  if(p_basis==3 && q_basis==0 && r_basis==0) {
   for(i= 0; i<4; i++)
     result.v[i]= w.v[i];
   for(i= 4; i<8; i++)
     result.v[i]= -w.v[i];
  }

//For G(0,3,0)
  if(p_basis==0 && q_basis==3 && r_basis==0 ) {
    result.v[0] = w.v[0];
    for(i=1; i<7; i++)
      result.v[i]= -w.v[i];
    result.v[7]= w.v[7];
  }

  //For G(3,0,1)+ Dual Quaternios
   if(p_basis==3 && q_basis==0 && r_basis==1) {
     result.v[0]= w.v[0];
     result.v[4]= w.v[4];
     for(i= 1; i<4; i++)
       result.v[i]= -w.v[i];
     for(i= 5; i<8; i++)
       result.v[i]= -w.v[i];
   }

  return(result);
};


//  *   multiply  clifford numbers
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
operator*(const clifford<Tcomp, Tscalar>& v, const clifford<Tcomp, Tscalar>& w) {
 if (v.dimension != w.dimension) error("clifford: bad size for *");
 int i;
 clifford<Tcomp, Tscalar> product(v.dimension);
 for(i = 0; i < v.dimension; i++ ) product.v[i] = 0;
 for(i=0; i < dim_of_algebra; i++)
   for(int j = 0; j < dim_of_algebra; ++j)
     product.v[i] = product.v[i] +
                     basis_mult_sign[i][j] * v.v[j] * w.v[basis_mult[i][j]];
   
 // product.norm();
 return (product);
};

//  *   scalar product
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
operator*(Tscalar r, const clifford<Tcomp, Tscalar>& v) {
  clifford<Tcomp, Tscalar> result(v.dimension);
  for (int i = 0; i < v.dimension; i++) result.v[i] = r * v.v[i];
  return(result); 
};

//  /   scalar division
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
clifford<Tcomp, Tscalar>::operator/(Tscalar r) {
  clifford<Tcomp, Tscalar> result(dimension);
  for (int i = 0; i < dimension; i++) result.v[i] = v[i] / r;
  return(result); 
};

// + add (plus)
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
operator+(const clifford<Tcomp, Tscalar>& v, const clifford<Tcomp, Tscalar>& w) {
  if (v.dimension != w.dimension) error("bad clifford size for +");
  clifford<Tcomp, Tscalar> result(v.dimension);
  for (int i = 0; i < v.dimension; i++) result.v[i] = v.v[i] + w.v[i];
  return(result);
};

// - substract
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
operator-(const clifford<Tcomp, Tscalar>& v,const clifford<Tcomp, Tscalar>& w) {
  if (v.dimension != w.dimension) error("clifford: bad size for -");
  clifford<Tcomp, Tscalar> result(v.dimension);
  for (int i = 0; i < v.dimension; i++) result.v[i] = v.v[i] - w.v[i];
  return(result);
};

// >> input
template<class Tcomp, class Tscalar>
istream&
operator>>(istream& in, clifford<Tcomp, Tscalar>& w) {
  int i = 0;
  while (i < w.dim() && in >> w[i++]);
  return(in);
};


// << output
template<class Tcomp, class Tscalar>
ostream&
operator<<(ostream& out, const clifford<Tcomp, Tscalar>& w) {
  if (w.dimension >= 0)
    for (int i = 0; i < w.dimension; i++) {
      out << w[i] << ' ';
    }
  return(out);
};

// == equal
template<class Tcomp, class Tscalar>
int
operator==(const clifford<Tcomp, Tscalar>& v, const clifford<Tcomp, Tscalar>& w) {
  if (v.dimension != w.dimension) return 0;
  int i = 0;
  while (i < v.dimension && v.v[i] == w.v[i]) i++;
  return (i == v.dimension);
};

// != not equal
template<class Tcomp, class Tscalar>
int
operator!=(const clifford<Tcomp, Tscalar>& v, const clifford<Tcomp, Tscalar>& w) {
  return(!(v == w));
};

// dim()   returns the dimension
template<class Tcomp, class Tscalar>
int
clifford<Tcomp, Tscalar>::dim() const {
  return(dimension);
};

// Componentweise scalar multiplication
template<class Tcomp, class Tscalar>
clifford<Tcomp, Tscalar>
Comp_by_Comp(clifford<Tcomp, Tscalar> x, clifford<Tcomp, Tscalar> y){
  int i;
  clifford<Tcomp, Tscalar> result(x.dim());
  for (i = 0; i < x.dim(); i++) result[i] =x[i]*y[i];
  return(result);
};

// init(v) initializes the clifford with value v
template<class Tcomp, class Tscalar>
void
clifford<Tcomp, Tscalar>::init(Tcomp value) {
  int i;
  if (dimension != -1) for (i = 0; i < dimension; i++) v[i] = value;
  else error("clifford ist undefined");
};

// normalise()  normalises a Clifford number
template<class Tcomp, class Tscalar>
void
clifford<Tcomp, Tscalar>::norm(){
  clifford<Tcomp, Tscalar> result(dimension);
  double sum=0;
  int i;
  for (i = 0; i < dimension; i++) sum += v[i]* v[i];
  for (i = 0; i < dimension; i++) v[i]=v[i]/sum;
};

// undef() undefines the clifford
template<class Tcomp, class Tscalar>
void
clifford<Tcomp, Tscalar>::undef() {
 dimension = -1;
 if (v != 0) delete[] v;
};

#endif


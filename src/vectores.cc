#include "vectores.h"
#include "math.h"

TVector::TVector()
{x=0;y=0;z=0;}
TVector::~TVector()
{}
TVector::TVector(double a,double b,double c)
{x=a;y=b;z=c;}	
	
	
double TVector::mag(){
return sqrt(x*x+y*y+z*z);}
	
//TVector::TPolvector R2P(){TPolvector c; return c;}
	
	
	
	
	
TPolvector::TPolvector(){p=0;u=0;v=0;}
TPolvector::~TPolvector(){}
//TPolvector::TVector P2R(){TVector c;return c;}	
	
	
TVector operator||(TVector a, TVector b)
	{
		TVector c;
		c.x=b.x*((a*b)/pow((b.mag()),2));
		c.y=b.y*((a*b)/pow((b.mag()),2));
		c.z=b.z*((a*b)/pow((b.mag()),2));
		return c;
		}
	
TVector operator&&(TVector a, TVector b){TVector c;c=(a||b);c.x=a.x-c.x;c.y=a.y-c.y;c.z=a.z-c.z;return c;}
TVector operator%(TVector a,TVector b){TVector c;c.z=(a.x*b.y-b.x*a.y);c.y=-(a.x*b.z-b.x*a.z);c.x=(a.y*b.z-b.y*a.z);return c;}  
TVector operator+(TVector a, TVector b){TVector c;c.x=a.x+b.x;c.y=a.y+b.y;c.z=a.z+b.z;return c;}
TVector operator-(TVector a, TVector b){TVector c;c.x=a.x-b.x;c.y=a.y-b.y;c.z=a.z-b.z;return c;}	
TVector operator*(double a, TVector b){TVector c;c.x=a*b.x;c.y=a*b.y;c.z=a*b.z;return c;}
TVector operator!(TVector b){TVector c;c=(1/b.mag())*b;return c;}
TVector operator/(TVector a, double b){TVector c;c=(1/b)*a;return c;}	
TVector operator*(TVector a,double b){TVector c;c=b*a;return c;}	
TVector P2R(TPolvector a){TVector c;c.x=a.p*sin(a.u)*cos(a.v);c.y=a.p*cos(a.u);c.z=a.p*sin(a.u)*sin(a.v);return c; }
TPolvector R2P(TVector a){TPolvector c;c.p=sqrt(a.x*a.x+a.y*a.y+a.z*a.z);c.u=acos(a.y/c.p);c.v=atan(a.z/a.x);return c;}	
double operator*(TVector a,TVector b){return a.x*b.x+a.y*b.y+a.z*b.z;}  


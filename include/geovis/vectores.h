#ifndef VECTORES
#define VECTORES


class TVector{
	
	private:
	
	
	protected:
	
	public:
	double x,y,z;
    TVector(double a,double b,double c);
	TVector();
	~TVector();
	double mag();
	
	
	}; 

class TPolvector{
	
	private:
	
	
	protected:
	
	public:
	double p,u,v;

	TPolvector();
	~TPolvector();
	
	
	
	
	}; 	
	
TVector operator||(TVector a, TVector b);
TVector operator&&(TVector a, TVector b);

double operator*(TVector a,TVector b);  
TVector operator%(TVector a,TVector b);  
TVector operator+(TVector a,TVector b); 
TVector operator*(double a,TVector b); 
 TVector operator-(TVector a,TVector b);
TVector operator!(TVector b);
TVector operator/(TVector a,double b); 	
TVector operator*(TVector a,double b); 
TVector P2R(TPolvector a);	
TPolvector R2P(TVector a);	
	
	
#endif


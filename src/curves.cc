#include <math.h>
#include "filters.h"
#include "matrix.h"
#include "curves.h"
#include "TMatrix.h"

//typedef basic_matrix<float> matrix_f;
typedef Matrix<float> matrix_f;
namespace curves {
	
smart<TDib> Draw_gradiente(smart<matrix_f> source, smart<TDib> original, bool op){
	smart<TDib> resultado = new TDib(source->getNumOfCols()*9, source->getNumOfRows()*9);
	if(op == false)
	resultado = original;
	// op = true       dibuja gradiente para visualizar
	//op = false       no dibuja gradiente, elimina marcos
	int x=0,y=0;
	float temp;
	int reng, col;
	if(op == false) {
		for(int y1=0; y1<source->getNumOfRows(); y1++){
			col = 0;
			for(int x1=0; x1<source->getNumOfCols(); x1++){
				x = x1*9;
				y = y1*9;
				temp = (*source)[y1][x1];
				if(((temp >= 168.75)&&(temp <= 179.0)) || ((temp >= 348.72)&&(temp <= 359.96))){
					col++;
      		  }
      		  if(((temp >= 0.1)   &&(temp<=11.24)) ||((temp >=180)&&(temp <= 191.24))){
					col++;
      		  }
		   }
			if (col > 10){  // valor anterior   9
				//Canvas1->Rectangle(0,y,original->Width,y+8);
				for(int cy = y; cy<=y+8; cy++){
					resultado->line(0,cy,original->get_width()-1,cy,ColorRGB(0,0,0));
				}
			}
		}

		for(int x1=0; x1<source->getNumOfCols(); x1++){
			reng = 0;
			for(int y1=0; y1<source->getNumOfRows(); y1++){
				x = x1*9;
				y = y1*9;
				temp = (*source)[y1][x1];
				if(((temp >= 78.75)&&(temp <= 89)) || ((temp >= 258.75)&&(temp <= 269))){
                	reng++;
				}
				if(((temp >= 90)&&(temp <= 101.24)) || ((temp >= 270)&&(temp <= 281.23))){
					reng++;
				}
//				if(((temp >= 101.25)&&(temp <= 112.4)) || ((temp >= 281.24)&&(temp <= 292.47))){
//					reng++;
//				}
			}
			if (reng > 5){   //valos anterior  10
				//Canvas1->Rectangle(x,0,x+8,original->Height);
				for(int cx = x; cx<=x+8; cx++){
					resultado->line(cx,0,cx, original->get_height()-1,ColorRGB(0,0,0));
				}
			}
		}
	} // fin if(op == false)
	else {
		/*
		smart<TCanvas> Canvas= new TCanvas;
		Canvas->Handle= resultado->Handle;
		Canvas->Pen->Width= 1;
		Canvas->Pen->Color= clBlack;
		Canvas->Brush->Style= bsSolid;
		*/

		for(int y1=0; y1<source->getNumOfRows(); y1++){
			for(int x1=0; x1<source->getNumOfCols(); x1++){
				x = x1*9;
				y = y1*9;
				temp = (*source)[y1][x1];

				if((((*source)[y1][x1] >= 0.1)&&((*source)[y1][x1]<=11.24)) ||(((*source)[y1][x1]>=180)&&((*source)[y1][x1] <= 191.24))){
					resultado->line(x,y+4,x+8,y+4,ColorRGB(0,0,0));
					//Canvas->MoveTo(x,y+4);
					//Canvas->LineTo(x+8,y+4);
				}
				if((((*source)[y1][x1] >= 11.25)&&((*source)[y1][x1]<=22.4)) || (((*source)[y1][x1]>=191.25)&&((*source)[y1][x1] <= 202.4))){
					resultado->line(x,y+5,x+8,y+3,ColorRGB(0,0,0));
					//Canvas->MoveTo(x,y+5);
					//Canvas->LineTo(x+8,y+3);
				}
				if((((*source)[y1][x1] >= 22.5)&&((*source)[y1][x1]<=33.74)) || (((*source)[y1][x1]>=202.5)&&((*source)[y1][x1] <= 213.74))){
					resultado->line(x,y+6,x+8,y+2,ColorRGB(0,0,0));
					//Canvas->MoveTo(x,y+6);
					//Canvas->LineTo(x+8,y+2);
				}
				if((((*source)[y1][x1] >= 33.75)&&((*source)[y1][x1]<=44)) ||(((*source)[y1][x1]>=213.75)&&((*source)[y1][x1] <= 224))){
					resultado->line(x,y+7,x+8,y+1,ColorRGB(0,0,0));
					//Canvas->MoveTo(x,y+7);
					//Canvas->LineTo(x+8,y+1);
				}
				if((((*source)[y1][x1] >= 45)&&((*source)[y1][x1]<=56.24)) || (((*source)[y1][x1]>=225)&&((*source)[y1][x1] <= 236.24))){
					resultado->line(x,y+8,x+8,y,ColorRGB(0,0,0));
					//Canvas->MoveTo(x,y+8);
					//Canvas->LineTo(x+8,y);
				}
				if((((*source)[y1][x1] >= 56.25)&&((*source)[y1][x1]<=67.4)) ||(((*source)[y1][x1]>=236.25)&&((*source)[y1][x1] <= 247.4))){
					resultado->line(x+1,y+8,x+7,y,ColorRGB(0,0,0));
					//Canvas->MoveTo(x+1,y+8);
					//Canvas->LineTo(x+7,y);
				}
				if((((*source)[y1][x1] >= 67.5)&&((*source)[y1][x1]<=78.74)) ||(((*source)[y1][x1]>=247.5)&&((*source)[y1][x1] <= 258.74))){
					resultado->line(x+2,y+8,x+6,y,ColorRGB(0,0,0));
					//Canvas->MoveTo(x+2,y+8);
					//Canvas->LineTo(x+6,y);
				}
				if((((*source)[y1][x1] >= 78.75)&&((*source)[y1][x1]<=89)) ||(((*source)[y1][x1]>=258.75)&&((*source)[y1][x1] <= 269))){
					resultado->line(x+3,y+8,x+5,y,ColorRGB(0,0,0));
					//Canvas->MoveTo(x+3,y+8);
					//Canvas->LineTo(x+5,y);
				}
				if((((*source)[y1][x1] >= 90)&&((*source)[y1][x1]<=101.24)) ||(((*source)[y1][x1]>=270)&&((*source)[y1][x1] <= 281.23))){
					resultado->line(x+4,y+8,x+4,y,ColorRGB(0,0,0));
					//Canvas->MoveTo(x+4,y+8);
					//Canvas->LineTo(x+4,y);
				}
				if((((*source)[y1][x1] >= 101.25)&&((*source)[y1][x1]<=112.4)) ||(((*source)[y1][x1]>=281.24)&&((*source)[y1][x1] <= 292.47))){
					resultado->line(x+5,y+8,x+3,y,ColorRGB(0,0,0));
					//Canvas->MoveTo(x+5,y+8);
					//Canvas->LineTo(x+3,y);
				}
				if((((*source)[y1][x1] >= 112.5)&&((*source)[y1][x1]<=123.74)) ||(((*source)[y1][x1]>=292.48)&&((*source)[y1][x1] <= 303.71))){
					resultado->line(x+6,y+8,x+2,y,ColorRGB(0,0,0));
					//Canvas->MoveTo(x+6,y+8);
					//Canvas->LineTo(x+2,y);
				}
				if((((*source)[y1][x1] >= 123.75)&&((*source)[y1][x1]<=134)) ||(((*source)[y1][x1]>=303.72)&&((*source)[y1][x1] <= 314))){
					resultado->line(x+7,y+8,x+1,y,ColorRGB(0,0,0));
					//Canvas->MoveTo(x+7,y+8);
					//Canvas->LineTo(x+1,y);
				}
				if((((*source)[y1][x1] >= 135)&&((*source)[y1][x1]<=146.24)) ||(((*source)[y1][x1]>=315)&&((*source)[y1][x1] <= 326.23))){
					resultado->line(x+8,y+8,x,y,ColorRGB(0,0,0));
					//Canvas->MoveTo(x+8,y+8);
					//Canvas->LineTo(x,y);
				}
				if((((*source)[y1][x1] >= 146.25)&&((*source)[y1][x1]<=157.4)) ||(((*source)[y1][x1]>=326.24)&&((*source)[y1][x1] <= 337.47))){
					resultado->line(x+8,y+7,x,y+1,ColorRGB(0,0,0));
					//Canvas->MoveTo(x+8,y+7);
					//Canvas->LineTo(x,y+1);
				}
				if((((*source)[y1][x1] >= 157.5)&&((*source)[y1][x1]<=168.74)) ||(((*source)[y1][x1]>=337.48)&&((*source)[y1][x1] <= 348.71))){
					resultado->line(x+8,y+6,x,y+2,ColorRGB(0,0,0));
					//Canvas->MoveTo(x+8,y+6);
					//Canvas->LineTo(x,y+2);
				}
				if((((*source)[y1][x1] >= 168.75)&&((*source)[y1][x1]<=179)) ||(((*source)[y1][x1]>=348.72)&&((*source)[y1][x1] <= 359.96))){
					resultado->line(x+8,y+5,x,y+3,ColorRGB(0,0,0));
					//Canvas->Pen->Color= clYellow;
					//Canvas->MoveTo(x+8,y+5);
					//Canvas->LineTo(x,y+3);
				}

//				Canvas->Pen->Color= clWhite;
			}

		}
	}
	return resultado;
}
	
double get_A(smart<matrix_f> V){
  double A=0.0;
  for(int x=0; x<V->getNumOfRows(); x++)
    A += (*V)[x][0]*(*V)[x][0];
  return A;
}

double get_B(smart<matrix_f> V){
  double B=0.0;
  for(int x=0; x < V->getNumOfRows(); x++)
    B += (*V)[x][1]*(*V)[x][1];
  return B;
}

double get_C(smart<matrix_f> V){
  double C=0.0;
  for(int x=0; x < V->getNumOfRows(); x++)
    C += (*V)[x][0]*(*V)[x][1];
  return C;
}

smart<TDib> gradiente2(smart<TDib> original,bool op){
    smart<TDib> source = Filter::Norm(original);
    smart<matrix_f> V = new matrix_f(2,64);
    smart<matrix_f> resultado = new matrix_f(source->get_width()/9, source->get_height()/9);
    smart<TDib> result = new TDib(source->get_width()/9,source->get_height()/9);
    TDib::TPixels pix = source->get_pixels();
    //TDib::TPixels pix2 = result->get_pixels();
    double n1,n2;
    int contv=0;
    double A,B,C;
    double L1,L2;
    double u1=0,u2=0,theta;
    //double M_PI;  = 3.141592654;
    for(int y1=0; y1<source->get_height()-9; y1+=9){
       for(int x1=0; x1<source->get_width()-9; x1+=9){
          contv = 0;
          for(int y=y1; y<(y1+8);y++){
             for(int x=x1; x<(x1+8);x++){
                n1 = pix[y][x].red - pix[y][x+1].red - pix[y+1][x+1].red + pix[y+1][x].red;
    	        n2 = pix[y+1][x].red + pix[y+1][x+1].red - pix[y][x+1].red - pix[y][x].red;
       	     (*V)[contv][0] = (n1)/4;
       	     (*V)[contv][1] = (n2)/4;
	            contv++;
             }
          }
          A = get_A(V);
          B = get_B(V);
          C = get_C(V);
          if((A==0) && (B==0)){
             u1 = 0;
             u2 = 0;
          }
          if(C==0){
             if(A<B){
                u1 = 1;
                u2 = 0;
             }
             if(B<A){
                u1 = 0;
                u2 = 1;
             }
          }
          else{
             L1 = ((A+B) + sqrt(((A-B)*(A-B))+ 4*(C*C)))/2;
             L2 = ((A+B) - sqrt(((A-B)*(A-B))+ 4*(C*C)))/2;
             u1 = sqrt((C*C)/(1+((L2-A)*(L2-A)))); //Implementacion 2
             u2 = u1*((L2-A)/C);                 //Implementacion 2
//             u1 = -L2;        //Implementacion 1
//             u2 = (C*L2)/B;   //Implementacion 1
          }

          if((u1==0)||(u2==0))
             theta = 0;
          else
             theta = atan(u2/u1);
          theta = theta * (180/M_PI);
          if(theta<0)
             //(*resultado)[y1+4][x1+4] = 360-fabs(theta);
             (*resultado)[y1/9][x1/9] = 360-fabs(theta);

          else
             //(*resultado)[y1+4][x1+4] = theta;
             (*resultado)[y1/9][x1/9] = theta;
       }
    }

result = Draw_gradiente(resultado,original,op);
return result;
   }

smart<TDib> DrawGradient(smart<matrix_f> source, smart<TDib> original){
  smart<TDib> resultado = new TDib(original->get_width(), original->get_height());
  int x = 0, y = 0;
  float gradient;
  ColorRGB Black(0,0,0);
  TDib::TPixels pix = original->get_pixels();

  for (int y1 = 0; y1 < source->getNumOfRows(); y1 += 2)
    for (int x1 = 0; x1 < source->getNumOfCols(); x1 += 2) 
      if (pix[y1][x1].red != 0) {
  	  gradient = (*source)[y1][x1];
	  
	    x = (int )(x1 + 5.0 * cos( gradient ));
  	  y = (int )(y1 + 5.0 * sin( gradient ));
	    resultado->line(x1,y1, x,y, Black);
  	}  	
  return resultado;
}

smart<TDib> Gradient(smart<TDib> original) {
    //smart<TDib> source = Filter::Norm(original);
    smart<TDib> source = original;
    smart<matrix_f> V = new matrix_f(2,64);
    smart<matrix_f> resultado = new matrix_f(source->get_width(), source->get_height());
    TDib::TPixels pix = source->get_pixels();
    double n1,n2;
    int contv = 0;
    double A,B,C;
    double L1,L2;
    double u1=0,u2=0,theta;
    
    for (int y1 = 0; y1 < source->get_height() - 9; y1++) {
       for (int x1 = 0; x1 < source->get_width() - 9; x1++) {
          contv = 0;
          for (int y = y1; y < (y1 + 8); y++) {
             for (int x = x1; x < (x1 + 8); x++) {
                n1 = pix[y][x].red - pix[y][x+1].red - pix[y+1][x+1].red + pix[y+1][x].red;
    	        n2 = pix[y+1][x].red + pix[y+1][x+1].red - pix[y][x+1].red - pix[y][x].red;
       	     (*V)[contv][0] = (n1)/4;
       	     (*V)[contv][1] = (n2)/4;
	            contv++;
             }
          }
          
          A = get_A(V);
          B = get_B(V);
          C = get_C(V);
          
          if ((A==0) && (B==0)) {
             u1 = 0; u2 = 0;
          }
          
          if (C == 0) {
             if (A < B) { 
               u1 = 1; 
               u2 = 0;
             }             
             if (B < A) {
                u1 = 0;
                u2 = 1;
             }
          } else {
             L1 = ((A+B) + sqrt(((A-B)*(A-B))+ 4*(C*C))) / 2;
             L2 = ((A+B) - sqrt(((A-B)*(A-B))+ 4*(C*C))) / 2;
             u1 = sqrt((C*C)/(1+((L2-A)*(L2-A)))); // Implementacion 2
             u2 = u1*((L2-A)/C);                   // Implementacion 2
          }

          if ((u1 == 0) || (u2 == 0))
             theta = 0;
          else
             theta = atan(u2/u1);
          (*resultado)[y1][x1] = theta;
          // theta = theta * (180/M_PI);          
          /*
          if (theta < 0)
             (*resultado)[y1][x1] = 360-fabs(theta);
          else
             (*resultado)[y1][x1] = theta;
          */   
       }
    }

  return DrawGradient(resultado, original);
}
 
  
} //end namespace curves

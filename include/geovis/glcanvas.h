#ifndef GLCANVAS_H
#define GLCANVAS_H

#include <gtkgl--/gdkgl.h>
#include <gtkgl--/glarea.h>

#include <GL/glut.h>
#include <GL/gl.h>
#include <GL/glu.h>

#include "Constants.h"
#include "StereoCam.h"
//#include "../common/point3d.h"
#include "point3d.h"
#include "FloodFill3D.h"
//#include "../common/G410.h"
#include "G410.h"
#define MAX_LINES 10000
//Agregadas por julio zamora
#include "smart.h"

//*********************************


class GLCanvas : public Gtk::GLArea {	
     //gint expose(GdkEventExpose* expose);
     //gint resize(GdkEventConfigure *event);
     //virtual gint motion_notify_event_impl(GdkEventMotion *event);
     //virtual gint button_press_event_impl(GdkEventButton*);     
   private:
     int Width, Height;
	 float AngX, AngY, AngZ;
	 float TransX, TransY, TransZ;	 
	 bool ShowPoints, ShowFlood;
	 FloodFill3D *floodfill;
     
   public:   
    
	// Agregadas por julio zamora
	// This flag is used to avoid redrawing when the glcanvas isn't realized
     bool realized,laser;
     double j1,j2,j3,j4,j5,pin1,tet;
	 double realj1,realj2,realj3,realj4,realj5,realpin1;
	 double tilt,pan;	
	 double d1,d2,d3,d4,d5;
	 double cox,coy,coz;
	 double coxb,coyb,cozb;
	
	
	
	//Agregadas para representar en pantalla al robot y su brazo
	 void drawArm();
	 void drawRobot();
	 void CinDir();
	 void drawRoom();
	 void ShowText(int x, int y, char *string);
	 void ShowText(int x, int y, std::string msg);
	 void drawEyes();
	 //Agregadas para imprimir directamente con las algebras de clifford 
	 void DrawLine(const clifford &x, float dist);
	 void DrawPlane(const clifford &x, float area);
	 void DrawVector(const clifford &vector, const clifford &origin);
	 void DrawPoint(const clifford &x);
	
	void draw(StereoCam *stereocam);
	void draw();
	void drawItems();
     void drawPincers();
	 
	 void setTranslation(float x, float y, float z);
	 void setXRotation(float rx);
	 void setYRotation(float ry);
	 void setZRotation(float rz);
	 
	 void addTranslation(float vx, float vy, float vz);
	 void addRotation(float rx, float ry, float rz);
		
	
	//*************************************************************
	
     GLCanvas(int w, int h);  // Width and Height of the viewport.
     ~GLCanvas();

	 virtual void realize_impl();
	 void Init();
	 void SetFloodFill3D(FloodFill3D *f);
	 
	 void SetDefaultPosition();
	 void TransRel(float, float, float);	 
	 void RotRel(float, float, float);
	 void SetXAngle(float);
	 void SetYAngle(float);
	 void SetZAngle(float);
	 	 
	 void SetXTrans(float);
	 void SetYTrans(float);
	 void SetZTrans(float);
	 
	 void RecalcView(); // Recalculates the 3D view transform    
	 void ToggleShowPoints();
	 bool ToggleShowFlood();
	 
	 void RedrawAsList(StereoCam *stereocam); // Recalculates view transform and draws
	 void DrawAsList(StereoCam *stereocam); // Draws current image using the current view transform
	 void DrawAsMatrix(StereoCam *stereocam);
	 void DrawCube(); // Draw a simple cube.
	 void DrawHPoint(clifford P);
	 void DrawHLine(clifford L); 
	 void DrawHCircle(clifford Z);
	 void DrawHSphere(clifford S);
	 void DrawHPlane(clifford P);
	 void DrawHPP(clifford PP);
	 void DrawHSeg(const clifford &vector, const clifford &origin);
	 void cDraw(const clifford Q);
	 
};

#endif

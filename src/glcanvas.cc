//VERSION ORIGINAL POR LEO REYES
//JULIO ZAMORA                 |NOVIEMBRE 2002       @1 |drawEyes 
//                                                   ------------
//                                                   @2 |drawRobot 
//                                                   -------------
//                                                   @3 |drawitems
//                                                   --------------
//                                                   @4 |drawpincers
//__________________________________________________________________________________________________
//JULIO ZAMORA                 |ENERO 2003           @5|DrawHLine 
//                                                   -------------
//                                                   @6|DrawHPP 
//                                                   ------------
//                                                   @7|DrawHSeg  
//                                                   --------------
//                                                   @8|DrawHCircle  
//                                                   --------------
//                                                   @9|DrawHPlane 
//                                                   --------------
//                                                  @10|DrawHSphere 
//                                                   --------------
//                                                  @11|DrawHPoint 
//                                                   --------------
//                                                  @12|cDraw
//                                                  --------------
//Permiten dibujar entidades geometricas utilizando geometria conformal
//---------------------------------------------------------------------------------------------------
//
#include <gtkgl--/gdkgl.h>
#include <gtkgl--/glarea.h>

#include <string.h>
#include <stdio.h>
#include <math.h>
#include "glcanvas.h"
#include "vectores.h"

//#include "../common/G410.h"
#include "G410.h"


#include "dib.h"
//#include "ArmControl.h"

//AGRAGADAS PARA DAR SOPORTE A BRAZO
std::string FloatToString(float x) {
  char buf[20];
  sprintf( buf, "%f", x );
  return std::string( buf );
}
//extern StereoCam *stereocam;

clifford clpo(dim_of_algebra),clp1(dim_of_algebra),clp2(dim_of_algebra),clp3(dim_of_algebra),clp4(dim_of_algebra);

// Quadrics are used to draw many different shapes.
GLUquadricObj *GeneralQuadric;
//*****************************************************

Point3D Target(0,0,0);
float Puntos_Col[10][3];
float Lineas_Col[5][2][3];
float Planos_Col[5][3][3];
float Esferas_Col[5][4][3];
float Pincers_Col[8][3];
int NoP=0;
int cant[4];
clifford L_Target(dim_of_algebra);




float whiteLight2[] = { 1.0, 1.0, 1.0 };
float lightPos2[2][4] = { 
	{ 0, 0, 0, 1 },
	{ -100, -300, -300, 1 }
	
};

//extern float whiteLight[];
//extern float lightPos[][];

GLCanvas::GLCanvas(int w, int h) : Gtk::GLArea() {
  Width = w; Height = h;
  set_events(GDK_EXPOSURE_MASK|
             GDK_BUTTON_PRESS_MASK|
             GDK_BUTTON_MOTION_MASK|
             GDK_POINTER_MOTION_HINT_MASK|
             GDK_BUTTON_PRESS_MASK|
             GDK_BUTTON_RELEASE_MASK);
  SetDefaultPosition();
  realized = false;
  ShowPoints = true; ShowFlood = false;
  floodfill = 0;
	
	//AGREGADAS PARA DAR SOPORTE A BRAZO.
	AngX = 0; AngY = 0; AngZ = 0;
  TransX = -130; TransY = -130; TransZ = -130;
	//AGREGADAS PARA EL CABEZAL
	tilt=0;pan=0;
	
	float mag=sqrt(TransX*TransX+TransZ*TransZ);
	AngY=acos(-TransZ/(mag+0.0001));
	AngY=AngY*180/3.141592;
	if(TransX<0){AngY*=-1;}
	
	AngX=acos(mag/(sqrt(mag*mag+TransY*TransY)+0.0001));
	AngX=AngX*180/3.141592;
    if(TransY>0){AngX*=-1;}
	cox=60;coy=40;coz=10;
	coxb=40;coyb=30;cozb=40;
	j1=0;j2=0.6;j3=-3.14159265/2;j4=0;j5=-1.494;pin1=1.2;tet=0.927295;
	//realj1=0;realj2=0.6;realj3=-3.14159265/2;realj4=0;j5=-1.494;realpin1=1.2;
	
    d1=20.6;d2=32;d3=28;d4=18.5;d5=30;
	laser=false;
	GeneralQuadric = gluNewQuadric();
	
	
}

GLCanvas::~GLCanvas() { }

void GLCanvas::realize_impl() {
   std::cout << "Realizing GLCanvas" << std::endl;
   // We must call the real realize_impl so the object is marked realized
   Gtk::GLArea::realize_impl();
   realized = true;
   // We can initialize the coordinate system now
   Init();
}

void GLCanvas::Init() {
  if (make_current()) {
    // GL Viewport and Perspective Transform inits    
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
     InitG410();
	// Set the viewport.
	glViewport(0,0, Width,Height);

	// Reset transform
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	float Aspect = (float )Width/(float )Height;
	gluPerspective(30.0f, Aspect, 1.0f, 20000.0f);
	glMatrixMode(GL_MODELVIEW);	
	RecalcView();	
	std::cout << "GLCanvas initialized" << std::endl;
	  
	  
	  
	  
  }
}

void GLCanvas::SetFloodFill3D(FloodFill3D *f) {
  floodfill = f;
}

void GLCanvas::SetDefaultPosition() {
  AngX = 180; AngY = 0; AngZ = 0;
  TransX = 0; TransY = 0; TransZ = -10000;
}

void GLCanvas::SetXAngle(float a) {
  AngX = a;
}

void GLCanvas::SetYAngle(float a) {
  AngY = a;
}

void GLCanvas::SetZAngle(float a) {
  AngZ = a;
}

void GLCanvas::SetXTrans(float s) {
  TransX = s;
}

void GLCanvas::SetYTrans(float s) {
  TransY = s;
}

void GLCanvas::SetZTrans(float s) {
  TransZ = s;
}

void GLCanvas::TransRel(float vx, float vy, float vz) {
  TransX += vx;
  TransY += vy;
  TransZ += vz;
}

void GLCanvas::RotRel(float ax, float ay, float az) {
  AngX += ax;
  AngY += ay;
  AngZ += az;
  
  if (AngX > 360) AngX -= 360;
  else if (AngX < 0) AngX += 360;
  
  if (AngY > 360) AngY -= 360;
  else if (AngY < 0) AngY += 360;
  
  if (AngZ > 360) AngZ -= 360;
  else if (AngZ < 0) AngZ += 360;
}

void GLCanvas::RecalcView() {
  if (make_current()) {
    // Enable light 0
	glLightfv(GL_LIGHT0, GL_AMBIENT_AND_DIFFUSE, whiteLight2);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos2[0]);
	glEnable(GL_LIGHT0);
	
	// Enable light 1
	glLightfv(GL_LIGHT1, GL_AMBIENT_AND_DIFFUSE, whiteLight2);
	glLightfv(GL_LIGHT1, GL_POSITION, lightPos2[1]);
	glEnable(GL_LIGHT1);
	
    // Load identity matrix.
	glLoadIdentity();
	
	// Local transformations
	glTranslatef(TransX, TransY, TransZ);
	glRotatef(AngX, 1, 0, 0);
	glRotatef(AngY, 0, 1, 0);
    glRotatef(AngZ, 0, 0, 1);
  }
}

void GLCanvas::ToggleShowPoints() {
  ShowPoints = !ShowPoints;
}

bool GLCanvas::ToggleShowFlood() {
  ShowFlood = !ShowFlood;
  // Run the marching cubes algorithm if necessary
  if (ShowFlood && floodfill) {    
    floodfill->CalcNormals(50,50, 269,189);
    std::cerr << "Running marching cubes" << std::endl;
    floodfill->MarchingCubes(50,50, 10,10, 15,10);
    std::cerr << floodfill->TotalPolygons << " Polygons Found" << std::endl;
  }
  return ShowFlood;
}

void GLCanvas::RedrawAsList(StereoCam *stereocam) { 
  RecalcView(); 
  DrawAsList(stereocam); 
}

void GLCanvas::DrawCube() {
  if (make_current()) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    
    // Draw Cube
    glBegin(GL_QUADS);
      glColor3f(1,0,0);      
      glNormal3f(0,0,1);
      glVertex3f(-100, -100, -700);
      glVertex3f(100, -100, -700);
      glVertex3f(100, 100, -700);
      glVertex3f(-100, 100, -700);
      
      glColor3f(0,1,0);
      glNormal3f(0,0,-1);
      glVertex3f(-100, -100, -800);
      glVertex3f(100, -100, -800);
      glVertex3f(100, 100, -800);
      glVertex3f(-100, 100, -800);
    glEnd();
  }
  swap_buffers();
}

void GLCanvas::DrawAsList(StereoCam *stereocam) {
  int i;
  Point3D *PointList;
  // unsigned char *ColorList;
  if (!realized) return;
  
  if (make_current()) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);
    
	// Draw axes
    glBegin(GL_LINES);
      glColor3f(1, 0, 0);
      glVertex3f(0, 0, 0);
      glVertex3f(20000, 0, 0);
 
      glColor3f(0, 1, 0);
      glVertex3f(0, 0, 0);
      glVertex3f(0, 20000, 0);
 
      glColor3f(0, 0, 1);
      glVertex3f(0, 0, 0);
      glVertex3f(0, 0, 20000);
    glEnd();
 
    PointList = stereocam->PointList;
    // List = stereocam->ColorList;
    glColor3f(1,1,1);
    glPointSize(2);
    glBegin(GL_POINTS);
      for (i = 0; i < stereocam->TotalPoints3D; i++) {
        // glColor3f(ColorList[i], ColorList[i], ColorList[i]);
        glVertex3f(PointList[i].x, PointList[i].y, PointList[i].z);
      }
    glEnd();
    glPointSize(1);
  }
  swap_buffers();
}

void GLCanvas::DrawAsMatrix(StereoCam *stereocam) {
  if (!realized) return;
  
  if (make_current()) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    
	// Draw axes
    glBegin(GL_LINES);
      glColor3f(1, 0, 0);
      glVertex3f(0, 0, 0);
      glVertex3f(20000, 0, 0);
 
      glColor3f(0, 1, 0);
      glVertex3f(0, 0, 0);
      glVertex3f(0, 20000, 0);
 
      glColor3f(0, 0, 1);
      glVertex3f(0, 0, 0);
      glVertex3f(0, 0, 20000);
    glEnd();

    if (ShowPoints) { 
      TDib::TPixels pix = stereocam->leftdib->get_pixels();
      int x,y, Height = stereocam->GetHeight(), Width = stereocam->GetWidth();
      ColorRGB color(0,0,0);
      Point3D p(0,0,0);

      glPointSize(2);
      glBegin(GL_POINTS);
        for (y = 0; y < Height; y++)
          for (x = 0; x < Width; x++) {
            p = stereocam->PointMatrix[y][x];
            if (p.z >= 0) { // Don't draw invalid points
              color = pix[y][x];
              glColor3ub(color.red, color.green, color.blue);
              glVertex3f(p.x, p.y, p.z);
            }
          }
      glEnd();
      glPointSize(1);
    } // if ShowPoints
    
    if (ShowFlood && floodfill) {
      int i,j, TotalPts;
      float *Equation;
      Point3D *Polygon, p;
  
      glEnable(GL_LIGHTING);
      glColor3f(0.5, 0.5, 1.0);
      for (i = 0; i < floodfill->TotalPolygons; i++) {    
        // Draw the polygon generated by the marching cubes    
        Equation = floodfill->Equations[i];
        Polygon = floodfill->Polygons[i];
        TotalPts = floodfill->TotalPoints[i];
    
        glNormal3f(Equation[0], Equation[1], Equation[2]);
        glBegin(GL_TRIANGLE_FAN);
          for (j = 0; j < TotalPts; j++) {
            p = Polygon[j];
            glVertex3f( p.x, p.y, p.z );
          }
        glEnd();
      } // for i
    } // if ShowFlood
  }
  swap_buffers();
}

//................AGREGADAS PARA DAR SOPORTE ABRAZO MECANICO.........................................
void GLCanvas::draw(StereoCam *stereocam) {
  if (!realized) return;
  if (make_current()) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
	//glEnable(GL_LIGHTING);
	
	glLoadIdentity();

	glRotatef(AngX, 1,0,0);
	glRotatef(AngY, 0,1,0);
	glRotatef(AngZ, 0,0,1);
	
	glTranslatef(TransX, TransY, TransZ);
	   
    
    // Enable light 0
	glLightfv(GL_LIGHT0, GL_AMBIENT_AND_DIFFUSE, whiteLight2);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos2[0]);
	glEnable(GL_LIGHT0);
	
	// Enable light 1
	glLightfv(GL_LIGHT1, GL_AMBIENT_AND_DIFFUSE, whiteLight2);
	glLightfv(GL_LIGHT1, GL_POSITION, lightPos2[1]);
	glEnable(GL_LIGHT1);
    

	glColor3f(1,1,1);
	glBegin(GL_LINES);
	  glVertex3f(0,0,-1000);
	  glVertex3f(0,0,1000);
	  
	  glVertex3f(0,-1000, 0);
	  glVertex3f(0,1000, 0);
	  
	  glVertex3f(-1000,0,0);
	  glVertex3f(1000,0,0);
	
	glEnd();

	glColor3f(1,0,0);
	glPointSize(3);
    glBegin(GL_POINTS);
      
	  //char *str3;
	  //sprintf(str3,"(%d,%d,%d)",cox,coy,coz);
     // ShowText(0,0, str3);
	  glVertex3f(cox,coy,coz);
	  glVertex3f(coxb,coyb,cozb);
    glEnd();    
	
	//DrawAsMatrix(stereocam);
	drawArm();
	drawRobot();
	drawEyes();
	CinDir();
	
	
	
	
	
	
	//*********************************************************
	
	if (ShowPoints) { 
      TDib::TPixels pix = stereocam->leftdib->get_pixels();
      int x,y, Height = stereocam->GetHeight(), Width = stereocam->GetWidth();
      ColorRGB color(0,0,0);
      Point3D p(0,0,0);

      glPointSize(2);
      glBegin(GL_POINTS);
        for (y = 0; y < Height; y++)
          for (x = 0; x < Width; x++) {
            p = stereocam->PointMatrix[y][x];
            if (p.z >= 0) { // Don't draw invalid points
              color = pix[y][x];
              glColor3ub(color.red, color.green, color.blue);
              glVertex3f(p.x, p.y, p.z);
            }
          }
      glEnd();
      glPointSize(1);
    } // if ShowPoints
    
    if (ShowFlood && floodfill) {
      int i,j, TotalPts;
      float *Equation;
      Point3D *Polygon, p;
  
      glEnable(GL_LIGHTING);
      glColor3f(0.5, 0.5, 1.0);
      for (i = 0; i < floodfill->TotalPolygons; i++) {    
        // Draw the polygon generated by the marching cubes    
        Equation = floodfill->Equations[i];
        Polygon = floodfill->Polygons[i];
        TotalPts = floodfill->TotalPoints[i];
    
        glNormal3f(Equation[0], Equation[1], Equation[2]);
        glBegin(GL_TRIANGLE_FAN);
          for (j = 0; j < TotalPts; j++) {
            p = Polygon[j];
            glVertex3f( p.x, p.y, p.z );
          }
        glEnd();
      } // for i
    } // if ShowFlood
	
	
	
	
	
	
	
	
	
	//****************************************************
	
	
	
    // Draw labels
    glColor3f(1,1,1);
    //glPushMatrix();    
    //  glTranslatef(-200, 100, -1000);
    //  ShowText(0,0, "Brazo");
    //glPopMatrix();
    //drawRoom();
    
    
  }
  // swap_buffers is used to display the scene just rendered
  swap_buffers();
}

void GLCanvas::ShowText(int x, int y, char *string) {
/*
    int i = 0;
	glPushMatrix();
	glPushAttrib(GL_LIGHTING);

	glDisable(GL_LIGHTING);
    glRasterPos3f(x, y,0);
    while (string[i])
      // GLUT_BITMAP_HELVETICA_12
      // GLUT_BITMAP_HELVETICA_18
     // glutBitmapCharacter(GLUT_BITMAP_HELVETICA_10, string[i++]);    

	glPopAttrib();
	glPopMatrix();
	*/
}

void GLCanvas::ShowText(int x, int y, std::string msg) {
  ShowText(x,y, msg.c_str());
}

void GLCanvas::drawRoom() {
  if (make_current()) {
    // Draw the robot's eyes
    glColor3f(0.5, 0.5, 1);
    glPushMatrix();      
      glTranslatef(-70, 0, 0);
      //glScalef(1.5,1.5,2);
      glRotatef(90,0 , 1, 0);
      gluCylinder(GeneralQuadric, 30, 30, 60, 12, 1); 
    glPopMatrix();
   
  }  
}
 
void GLCanvas::setTranslation(float x, float y, float z) {
  TransX = x;
  TransY = y;
  TransZ = z;
	//float mag=sqrt(TransX*TransX+TransY*TransY+TransZ*TransZ); // by Mike
	
	//AngY=asin(-TransZ/(mag+0.0001));
	//AngX=acos(TransX/(mag*cos(AngY)+0.0001));
}

void GLCanvas::setXRotation(float rx) {
  AngX = rx;
}

void GLCanvas::setYRotation(float ry) {
  AngY = ry;
}

void GLCanvas::setZRotation(float rz) {
  AngZ = rz;
}

void GLCanvas::addTranslation(float vx, float vy, float vz) {
  TransX += vx;
  TransY += vy;
  TransZ += vz;
	
	float mag=sqrt(TransX*TransX+TransZ*TransZ);
	AngY=acos(-TransZ/(mag+0.0001));
	AngY=AngY*180/3.141592;
	if(TransX<0){AngY*=-1;}
	
	AngX=acos(mag/(sqrt(mag*mag+TransY*TransY)+0.0001));
	AngX=AngX*180/3.141592;
    if(TransY>0){AngX*=-1;}
	
	}

void GLCanvas::addRotation(float rx, float ry, float rz) {
  AngX += rx;
  AngY += ry;
  AngZ += rz;
}
void GLCanvas::drawEyes()
{

	if (make_current()) 
		{// tilt=j1; pan=j3;
			glPushMatrix();
			glTranslatef(-44,40,16);	
			 glRotatef(90, -1.0, 0.0, 0.0);
			 glRotatef(180*pan/3.14159285, 0, 0, -1);
			  glBegin(GL_QUADS);
			
			
			  glColor3f(0.2, 0.7, 0.2);
			  glVertex3f(-4.5,0, 19);
			  glVertex3f(-4.5,0, 0);
			  glVertex3f(4.5,0,0);
			  glVertex3f(4.5,0,19);
			
		  glEnd(); 
				
			glPopMatrix();
			
			glPushMatrix();
			glTranslatef(-44,59,16);	
			 glRotatef(90, -1.0, 0.0, 0.0);
			  glRotatef(180*tilt/3.141592, -cos(pan),sin(pan),0);
			 glRotatef(180*pan/3.14159285, 0, 0, -1);
			   
			   glBegin(GL_QUADS);
			
			
				  glColor3f(0.2, 0.9, 0.2);
				  glVertex3f(-13,0,18);
				  glVertex3f(-13,0, 8);
				  glVertex3f(13,0,8);
				  glVertex3f(13,0,18);
			
			  glEnd(); 
			glPopMatrix();	
			
			glPushMatrix();
			glTranslatef(-44,59,16);	
			 glRotatef(90, -1.0, 0.0, 0.0);
			 glRotatef(180*tilt/3.141592, -cos(pan), sin(pan),0);
			 glRotatef(180*pan/3.14159285, 0, 0, -1);
			  glBegin(GL_QUADS);
			
			
			  glColor3f(0.2, 0.9, 0.2);
			  glVertex3f(-4.5,0, 26);
			  glVertex3f(-4.5,0, 0);
			  glVertex3f(4.5,0,0);
			  glVertex3f(4.5,0,26);
			
		  glEnd(); 
				
			glPopMatrix();
			
			
			clifford Rpan(dim_of_algebra);
			clifford iRpan(dim_of_algebra);
			clifford Rtilt(dim_of_algebra);
			clifford iRtilt(dim_of_algebra);
			clifford Tp1(dim_of_algebra);
			clifford iTp1(dim_of_algebra);
			clifford clpcam(dim_of_algebra);
			clifford clpcam2(dim_of_algebra);
			
			//clpcam2=10*e1+12*e2+4*e3+ee;		//creacion del punto 
			//clpcam=10*e1+12*e2+ee;
			
			clpcam2=12*e2+140*e3+ee;		//creacion del punto 
			clpcam=12*e2+ee;
			
			Rpan=makeRotor(0,1,0,pan/2);iRpan=invRotor(Rpan);		 					//creacion del rotor pan
			Rtilt=makeRotor(cos(pan),0,sin(pan),tilt/2);iRtilt=invRotor(Rtilt);		    //creacion del rotor tilt
			Tp1=makeTranslator(-44/2,59/2,16/2);iTp1 = invTranslator(Tp1);     			//creacion translador
	        clpcam=toAffine(Tp1*Rtilt*Rpan*clpcam*iRpan*iRtilt*iTp1);					//rotacion del tercer punto 
			DrawPoint(clpcam);
			clpcam2=toAffine(Tp1*Rtilt*Rpan*clpcam2*iRpan*iRtilt*iTp1);					//rotacion del tercer punto 
			DrawPoint(clpcam2);
				
			DrawVector(clpcam2-clpcam,clpcam);
			
		
			
		}
	
	
	
	
	}
void GLCanvas::drawRobot()
{
	if (make_current()) {
	//inicia el dibujo del piso	con solo un plano
		glBegin(GL_QUADS); 
			  glColor3f(0.8, 0.8, 0.9);
			  glVertex3f(-100,-49, 100);
			  glVertex3f(-100,-49, -100);
			  glVertex3f(100,-49,-100);
			  glVertex3f(100,-49, 100);
		  glEnd();
		  
		//cabezal y sensores  
		  /*
		 glBegin(GL_QUADS); 
			  glColor3f(0.9, 0.9, 1);
			 
			  glVertex3f(-28,0, 28);
			  glVertex3f(-28,0, -8);
			  glVertex3f(-28,40,-8);
			  glVertex3f(-28,40, 28);
			 
		  glEnd(); 
		  */
		 //base del robot  circular
		 glPushMatrix();
			
			glColor3f(0, 0, 1);
            glRotatef(90, -1.0, 0.0, 0.0);
			glTranslatef(-26,8,0);
            gluDisk(GeneralQuadric, 0, 39, 24, 4); 
			glColor3f(0.6, 0, 0);
            gluCylinder(GeneralQuadric, 37, 37, -35, 6, 1);
			
		glPopMatrix(); 

		//ruedas del robot  
		  glPushMatrix();
			  glColor3f(0, 0, 0);
			  glTranslatef(7,-31,0);
			  glRotatef(90, 0, -1, 0.0);
			  gluDisk(GeneralQuadric, 10, 18, 24, 4);
		      
		  glPopMatrix(); 
		  //ruedas del robot  
		  glPushMatrix();
			  glColor3f(0, 0, 0);
			  glTranslatef(-60,-31,0);
			  glRotatef(90, 0, -1, 0.0);
			  gluDisk(GeneralQuadric, 10, 18, 24, 4);
		      
		  glPopMatrix(); 
		//mastil de omnidireccional
		glPushMatrix();
			glTranslatef(-24,0,-44);
			glColor3f(0.4, 0.4, 0.4);
            glRotatef(90, -1.0, 0.0, 0.0);
			
            gluCylinder(GeneralQuadric, 3, 3, 145, 6, 1);
		glPopMatrix(); 
		
		//sensores laser
		glPushMatrix();
			glTranslatef(-40,0,0);
			glColor3f(0.1, 0.1, 0.4);glRotatef(45, 0.0, -1.0, 0.0);
            glRotatef(90, -1.0, 0.0, 0.0);
			
            gluCylinder(GeneralQuadric, 20, 20, 40, 4, 1);
		glPopMatrix(); 

		//sensores laser ll
		glPushMatrix();
			glTranslatef(-40,0,13);
			glColor3f(0.6, 0.6, 0.9);
			glRotatef(45, 0.0, -1.0, 0.0);
            glRotatef(90, -1.0, 0.0, 0.0);
			
            gluCylinder(GeneralQuadric, 13, 13, 40, 10, 1);
		glPopMatrix(); 
		
		glPushMatrix();
			glTranslatef(-43,40,0);	
			  glBegin(GL_QUADS);
			  glColor3f(0.9, 0.9, 1);
			  glVertex3f(-16,0, 16);
			  glVertex3f(-16,0, -16);
			  glVertex3f(16,0,-16);
			  glVertex3f(16,0,16);
			  glEnd(); 
			
		glPopMatrix(); 
	}
}


//ALGEBRA GEOMETRICA (CLIFFORD).		
//Implementacion de la cinematica con algebra Geometrica,simulacion....
//Utilizacion de los Rotores,Motores con puntos lines y planos  


void GLCanvas::CinDir() 
{
	//declaracion de variables	
	clifford Rj1(dim_of_algebra);
	clifford iRj1(dim_of_algebra);
	
		
			
			clpo=d1*sin(tet)*e2+d1*cos(tet)*e3+ee;                     //declaramos el primer punto de el brazo.
			Rj1 = makeRotor(0,1,0,j1/2);iRj1 = invRotor( Rj1 );        //creacion del primer rotor
			clpo=Rj1*clpo*iRj1;                                        //rotando el primer punto con el primer grado de libertad
	
			DrawPoint(clpo);                                           //dibujando el punto   
			DrawVector(clpo-ee,ee);
	//-----------------------paso dos segundo punto---------------------------------------------------------------
	
	//declaracion de variables
	clifford Rj2(dim_of_algebra);
	clifford iRj2(dim_of_algebra);
	clifford Tpo(dim_of_algebra);
	clifford iTpo(dim_of_algebra);
	
	        clp1=-d2*e3+ee;                                           //declaramos el punto
			Rj2=makeRotor(1,0,0,-j2/2);iRj2=invRotor(Rj2);            //creacion del segundo motor 
			
			Tpo=makeTranslator(clpo/2);iTpo = invTranslator(Tpo);     //creacion del segundo translador 
			clp1=toAffine(Tpo*Rj1*Rj2*clp1*iRj2*iRj1*iTpo);			  //rotacion del segundo punto 
			
			DrawPoint(clp1);										  //dibuja el punto	
			DrawVector(clp1-clpo,clpo);
	//---------------------Paso tres tercer punto---------------------------------------------------------------
	
	//declaracion de variables
	clifford Rj3(dim_of_algebra);
	clifford iRj3(dim_of_algebra);
	clifford Tp1(dim_of_algebra);
	clifford iTp1(dim_of_algebra);
	
			clp2=-d3*e3+ee;											  //creacion del punto 3
			Rj3=makeRotor(1,0,0,-j2/2-j3/2);iRj3=invRotor(Rj3);		  //creacion del rotor 3
			Tp1=makeTranslator(clp1/2);iTp1 = invTranslator(Tp1);     //creacion del tercer translador
	        clp2=toAffine(Tp1*Rj1*Rj3*clp2*iRj3*iRj1*iTp1);			  //rotacion del tercer punto 
	
			DrawPoint(clp2);										  //dibuja el punto	3
			DrawVector(clp2-clp1,clp1);
	//--------------------Paso cuatro cuarto punto---------------------------------------------------------------
	
	//declaracion de variables
	clifford  Mj4 (dim_of_algebra);
	clifford  Rj5 (dim_of_algebra);
	clifford  Tp2 (dim_of_algebra);
	
	clifford iMj4 (dim_of_algebra);
	clifford iRj5 (dim_of_algebra);
	clifford iTp2 (dim_of_algebra);
	
	
			clp3=-d4*e3+ee;
			Rj5=makeRotor(1,0,0,-j2/2-j3/2-j5/2);iRj5=invRotor(Rj5);  //creacion del rotor 3
			
			Tp2=makeTranslator(clp2/2);iTp2 = invTranslator(Tp2);     //creacion del tercer translador
			
			clp3=toAffine(Tp2*Rj1*Rj5*clp3*iRj5*iRj1*iTp2);			  //rotacion del tercer punto 		
			
			Mj4=LineToMotor(clp1^clp2,j4);iMj4=inverse(Mj4);		  //creacion del de rotacion			  
			clp3=toAffine(Mj4*clp3*iMj4);
			DrawPoint(clp3);
			DrawVector(clp3-clp2,clp2);
			if(laser){
			glColor3f(1,0,0);
			DrawLine(clp2 ^ clp3,40);
			}
}

void GLCanvas::drawArm() 
	{
		float pox,poy,poz;
		float tmpj1=j1,tmpj2=j2,tmpj3=j3,tmpj4=j4,tmpj5=j5;
		j1=j1;j2=j2;j3=j3;j4=j4;j5=j5;
    if (make_current()) 
		{
			glColor3f(1,1,1);
		glPushMatrix();    
           glTranslatef(0, 35,0);
           ShowText(0,0, "Y");			
        glPopMatrix();
			
		glPushMatrix();    
           glTranslatef(35, 0,0);
           ShowText(0,0, "X");			
        glPopMatrix();	
			
			
		glPushMatrix();    
           glTranslatef(0,0,35);
           ShowText(0,0, "Z");			
        glPopMatrix();		
			
			
			
			
			
			
	  glBegin(GL_LINES);
		   glColor3f(1,0,0);
		   
		  //for (j5=-1.6;j5<=1.6;j5+=0.2)
			  //for (j4=-1.6;j4<=1.6;j4+=0.2)
				  
			pox=0;poy=0;poz=0;
			glVertex3f(0,0,0);
			
			pox=-d1*sin(j1)*cos(tet);
			poy=d1*sin(tet);
			poz=d1*cos(j1)*cos(tet);
		    glVertex3f(pox,poy,poz);
			 
		  glColor3f(0,0,0.5);
		  
		  
			glVertex3f(pox,poy,poz);
			pox+=d2*cos(j2)*sin(j1);
			poy+=d2*sin(j2);
			poz+=-d2*cos(j2)*cos(j1);
			glVertex3f(pox,poy,poz);
			
			glColor3f(0,1,0);
			
			glVertex3f(pox,poy,poz);
			pox+=d3*cos(j3+j2)*sin(j1);
			poy+=d3*sin(j3+j2);
			poz+=-d3*cos(j3+j2)*cos(j1);
			glVertex3f(pox,poy,poz);
			
			//creare el vector V5 
			//calculo de el vector V6 vector de el plano perpendicular a la muñeca
			TVector v5(pox,poy,poz);
			
			
			float tempx=pox, tempy=poy, tempz=poz;
			glColor3f(1,1,1);
			glVertex3f(pox,poy,poz);
			
			float v6x=d4*cos(j5)*cos(j3+j2)*sin(j1);
			float v6y=d4*cos(j5)*sin(j3+j2);
			float v6z=-d4*cos(j5)*cos(j3+j2)*cos(j1);
			
			//remplazando lo anterior con un vu6 unitario y v6 
			TVector vu6(cos(j3+j2)*sin(j1),sin(j3+j2),-cos(j3+j2)*cos(j1));
			TVector v6;v6=(d4*cos(j5))*vu6;
			
			pox+=d4*cos(j5)*cos(j3+j2)*sin(j1);
			poy+=d4*cos(j5)*sin(j3+j2);
			poz+=-d4*cos(j5)*cos(j3+j2)*cos(j1);
			
			TVector vp;vp=v6+v5;
			glVertex3f(pox,poy,poz);
			glVertex3f(v5.x,v5.y,v5.z);
			glVertex3f(vp.x,vp.y,vp.z);
			
			
			
			
			glColor3f(1,1,0);
		
		
			
			//calculo de el vector V7
			//glVertex3f(tempx,tempy,tempz);
			float v7x=tempx+d4*cos(j3+j2+j5)*sin(j1);
			float v7y=tempy+d4*sin(j3+j2+j5);
			float v7z=tempz-d4*cos(j3+j2+j5)*cos(j1);
			//glVertex3f(tempx,tempy,tempz);
			TVector v7(d4*cos(j3+j2+j5)*sin(j1),d4*sin(j3+j2+j5),-d4*cos(j3+j2+j5)*cos(j1));
			v7=v7+v5;
		//inicia linea del V8	
			//calculo de el vector V8
		//este es el punto del vector po
			//glVertex3f(pox,poy,poz);
			TVector v8;v8=v7-vp;
			float v8x=v7x-pox;
			float v8y=v7y-poy;
			float v8z=v7z-poz;
		
			//accion del angulo j4 en el sistema
			//calculo de el vector 10;
			TVector v10;v10=cos(j4)*v8;
			
			float v10x=v8x*cos(j4);
			float v10y=v8y*cos(j4);
			float v10z=v8z*cos(j4);
			//glVertex3f(pox+v10x,poy+v10y,poz+v10z);
		
		//calculo de el v9 haciendo v6 x v8 obtenemos v9
		//borrrar
		
			float v9x=v6y*v8z-v8y*v6z;
			float v9y=-(v6x*v8z-v8x*v6z);
			float v9z=v6x*v8y-v8x*v6y;
			TVector v9;v9=vu6%v8;
			v9x/=(d4*cos(j5));
			v9y/=(d4*cos(j5));
			v9z/=(d4*cos(j5));
			v9x*=sin(j4);
			v9y*=sin(j4);
			v9z*=sin(j4);
		     v9=sin(j4)*v9;
		    //glVertex3f(pox,poy,poz);
			 //pox+=(sin(j3+j2)*cos(j3+j5+j2)*cos(j1)-cos(j3+j2)*sin(j3+j2+j5)*cos(j1))*sin(j4)*d4*sin(j5);
			 //poy+=(2*cos(j3+j2+j5)*cos(j1)*cos(j2+j3)*sin(j1))*sin(j4)*d4*sin(j5);
			
			 //poz+=(-cos(j3+j2)*sin(j1)*sin(j3+j2+j5)-sin(j1)*sin(j3+j2)*cos(j3+j2+j5))*sin(j4)*d4*sin(j5);
			//glVertex3f(pox+v9x,poy+v9y,poz+v9z);

			 //glVertex3f(pox,poy,poz);
			 //glVertex3f(pox+v9x+v10x,poy+v9y+v10y,poz+v9z+v10z);
             
			 glVertex3f(v5.x,v5.y,v5.z);
			 glVertex3f(vp.x+v9.x+v10.x,poy+v9y+v10y,poz+v9z+v10z);
             TVector V13(vp.x+v9.x+v10.x,poy+v9y+v10y,poz+v9z+v10z);
			float v12x=v6y*(v9z+v10z)-(v10y+v9y)*v6z;
			float v12y=-(v6x*(v9z+v10z)-(v9x+v10x)*v6z);
			float v12z=v6x*(v9y+v10y)-(v9x+v10x)*v6y;  
			   
			    
				
				if(j5!=0){
				v12x/=(d4*d4*sin(j5)*cos(j5));
				v12y/=(d4*d4*sin(j5)*cos(j5));
				v12z/=(d4*d4*sin(j5)*cos(j5));
				
				TVector v12(v12x,v12y,v12z);
				
			  glVertex3f(pox+v9x+v10x,poy+v9y+v10y,poz+v9z+v10z); 
			  glVertex3f(pox+v9x+v10x+pin1*v12.x,poy+v9y+v10y+pin1*v12.y,poz+v9z+v10z+pin1*v12.z); 
			  glVertex3f(pox+v9x+v10x,poy+v9y+v10y,poz+v9z+v10z); 
			  glVertex3f(pox+v9x+v10x-pin1*v12.x,poy+v9y+v10y-pin1*v12.y,poz+v9z+v10z-pin1*v12.z); 
				
					
			  
			  glVertex3f(pox+v9x+v10x+pin1*v12.x,poy+v9y+v10y+pin1*v12.y,poz+v9z+v10z+pin1*v12.z);
			  glVertex3f(pox+(v9x+v10x)+1/(1+2*pin1)*(v9x+v10x+v6.x)+pin1*v12.x,poy+(v9y+v10y)+1/(1+2*pin1)*(v9y+v10y+v6.y)+pin1*v12.y,poz+1/(1+2*pin1)*(v6.z+v9z+v10z)+(v9z+v10z)+pin1*v12.z);
				
			  glVertex3f(pox+v9x+v10x-pin1*v12.x,poy+v9y+v10y-pin1*v12.y,poz+v9z+v10z-pin1*v12.z);
			  glVertex3f(pox+(v9x+v10x)+1/(1+2*pin1)*(v9x+v10x+v6.x)-pin1*v12.x,poy+(v9y+v10y)+1/(1+2*pin1)*(v9y+v10y+v6.y)-pin1*v12.y,poz+1/(1+2*pin1)*(v6.z+v9z+v10z)+(v9z+v10z)-pin1*v12.z);
					
					
					
					}
			  
			   
				//float anglef1;
				
				//anglef1=atan(sqrt(v10y*v10y+v10x*v10x+v10z*v10z)/(d4*cos(j5)));
				//float anglef2=atan(sqrt(v9y*v9y+v9x*v9x+v9z*v9z)/(d4*cos(j5)));

          
			
		glEnd();
					
		
		
		
		
//SIMULACION DEL BRAZO USANDO CILINDROS PARA RECREARLO
		  		  
		  //base del brazo circular
		  glColor3f(0.2,0.3,0.2);  
		glPushMatrix();      
            glRotatef(90, -1.0, 0.0, 0.0);
            gluCylinder(GeneralQuadric, 10, 10, 6, 20, 1); 
        glPopMatrix();    
		
		//--------------------------------cilindor del la d2;-------------------------------------------------------------
		  
		  glColor3f(0.2,0.3,0.7);  
		glPushMatrix();
		    glTranslatef(-d1*sin(j1)*cos(tet),d1*sin(tet) ,d1*cos(j1)*cos(tet) );
			
			//glRotatef(180*j2/3.141592+180, 0, 0, -1);
		    glRotatef(180*j1/3.141592, 0, -1,0);
			
            glRotatef(180*(j2)/3.141592, 1.0, 0.0, 0.0);
			glRotatef(180*(j2)/3.141592, 0.0, 0.0, 1.0);
            gluCylinder(GeneralQuadric, 3.4, 3.4,-d2, 20, 1); 
        glPopMatrix();    
		
		//--------------------------------cilindor del la d3;-------------------------------------------------------------
		  
		  glColor3f(0.2,0.8,0.2);  
		glPushMatrix();
		    glTranslatef(d2*cos(j2)*sin(j1)-d1*sin(j1)*cos(tet),d2*sin(j2)+d1*sin(tet),d1*cos(j1)*cos(tet)-d2*cos(j2)*cos(j1) );
			
			//glRotatef(180*j2/3.141592+180, 0, 0, -1);
		    glRotatef(180*(j1)/3.141592, 0, -1,0);
			
            glRotatef(180*(j3+j2)/3.141592, 1.0, 0.0, 0.0);
			glRotatef(180*(j3+j2)/3.141592, 0.0, 0.0, 1.0);
            gluCylinder(GeneralQuadric, 3, 3,-d3, 20, 1); 
        glPopMatrix();    
		
		
		//----------------------cilindro de la d4------------------------------------------------------------
		
		/*
		glColor3f(0.4, 0.6, 0.9); 
		glPushMatrix();
		    glTranslatef(v5.x,v5.y,v5.z );
			
			//glRotatef(180*j2/3.141592+180, 0, 0, -1);
		    //glRotatef(180*(anglef2+j1)/3.141592, 0, -1,0);
			
            
			TVector eje=v6;
			eje=v6/v6.mag();
			glRotatef(180*(j4)/3.141592,eje.x,eje.y,eje.z);
			glRotatef(180*(j1)/3.141592, 0, -1, 0);
			glRotatef(180*(j3+j2+j5)/3.141592, 1.0, 0.0, 0.0);
			glRotatef(180*(j3+j2+j5)/3.141592, 0.0, 0.0, 1.0);

            gluCylinder(GeneralQuadric, 2, 2,-d4, 20, 1); 
        glPopMatrix();   
		*/
		//VECTOR NORMAL
		//TVector v6(clp3.v[1]-clp2.v[1],clp3.v[2]-clp2.v[2],clp3.v[3]-clp2.v[3]);
		TVector eje=V13-v5;
		eje=eje/eje.mag();
		TVector V0=v5;//(clp3.v[1],clp3.v[2],clp3.v[3]);
		TVector V4=V13;//(clp2.v[1],clp2.v[2],clp2.v[3]);
		TVector Vx(eje.x,-eje.y,eje.z);
  
		  //VECTOR QUE VIVE EN EL PANO
		 TVector V1=Vx%eje;
		 V1=V1/V1.mag();
		 TVector V2=V1%eje;
 
 
		  //PUNTOS EN EL PLANO
		 TVector P0,P1,P2,P3;  
		  P0=V0+V1+V2;
		  P1=V0+V1-V2;
		  P2=V0-V1-V2;
		  P3=V0-V1+V2;
		  //PUNTOS EN EL PRIMER PLANO
		  TVector P4,P5,P6,P7;  
		  P4=V4+V1+V2;
		  P5=V4+V1-V2;
		  P6=V4-V1-V2;
		  P7=V4-V1+V2;
		  
		  
		  glColor3f(0.4, 0.6, 0.9); 
		  glBegin(GL_QUADS);
		  //  planeEqToPoly(x, p, &normal, area);
			glNormal3f(eje.x, eje.y, eje.z);
			glVertex3f(P0.x,P0.y,P0.z);
			glVertex3f(P1.x,P1.y,P1.z);
			glVertex3f(P2.x,P2.y,P2.z);
			glVertex3f(P3.x,P3.y,P3.z);
			
			glVertex3f(P4.x,P4.y,P4.z);
			glVertex3f(P5.x,P5.y,P5.z);
			glVertex3f(P6.x,P6.y,P6.z);
			glVertex3f(P7.x,P7.y,P7.z);
			
			
		  glEnd();

		glBegin(GL_QUADS);
		 
			glVertex3f(P0.x,P0.y,P0.z);
			glVertex3f(P1.x,P1.y,P1.z);
			glVertex3f(P5.x,P5.y,P5.z);
			glVertex3f(P4.x,P4.y,P4.z);
			
			glVertex3f(P2.x,P2.y,P2.z);
			glVertex3f(P3.x,P3.y,P3.z);
			glVertex3f(P7.x,P7.y,P7.z);
			glVertex3f(P6.x,P6.y,P6.z);
			
			glVertex3f(P0.x,P0.y,P0.z);
			glVertex3f(P3.x,P3.y,P3.z);
			glVertex3f(P7.x,P7.y,P7.z);
			glVertex3f(P4.x,P4.y,P4.z);
			
			glVertex3f(P1.x,P1.y,P1.z);
			glVertex3f(P2.x,P2.y,P2.z);
			glVertex3f(P6.x,P6.y,P6.z);
			glVertex3f(P5.x,P5.y,P5.z);
			
			
			
		  glEnd();
	
		
		
		
		
		
//ESTRUCTURA DE SOPORTE DEL BRAZO.		
		  //primer base del brazo
		glPushMatrix();   
		
		glRotatef(-90, 0, 1, 0.0);
		glRotatef(-180*j1/3.141592, 0, 1, 0.0);
           
		   glBegin(GL_QUADS); 
			  glColor3f(0.4, 0.6, 0.4);
			  glVertex3f(-10,6, 10);
			  glVertex3f(-10,6, -10);
			  glVertex3f(d1*cos(tet),6,- 10);
			  glVertex3f(d1*cos(tet),6, 10);
		  glEnd();
		  
		  //primera diagonal
		   //glTranslatef(20, -10, 10);
		  glRotatef(90, 1, 0, 0);
		  glTranslatef(d1*cos(tet)-10, 0, -6);
		  glBegin(GL_QUADS); 
			  glColor3f(0.4, 0.6, 0.9);
			  glVertex3f(-10,10, 0);
			  glVertex3f(-10,10, -6);
			  glVertex3f(10,10,-6);
			  glVertex3f(10,10, 0);
		  glEnd();
		  
		  //segunda diagonal
		  
		  glTranslatef(0, -20, 0);
		  glBegin(GL_QUADS); 
			  glColor3f(0.4, 0.6, 0.9);
			  glVertex3f(-10,10, 0);
			  glVertex3f(-10,10, -6);
			  glVertex3f(10,10,-6);
			  glVertex3f(10,10, 0);
		  glEnd();
        glPopMatrix();   	
		
		//eje de rotacion del j2	
		glColor3f(0.2,0.3,0.2);  
		glPushMatrix();      
		    glRotatef(-90, 0, 1, 0.0);
            glRotatef(-180*j1/3.141592, 0, 1, 0.0);
			glTranslatef(d1*cos(tet), 12,-10);
            gluCylinder(GeneralQuadric, 2, 2, 20, 20, 1); 
        glPopMatrix();    	
			
			
		
		
			}

		j1=tmpj1;j2=tmpj2;j3=tmpj3;j4=tmpj4;j5=tmpj5;
	  }
	  
	  
	  
void GLCanvas::DrawPoint(const clifford &x) {
  clifford p = x;
  p.normalizeE();
  
  glColor3f(1,0,1);
 // glPointSize(4);
  glBegin(GL_POINTS);
    glVertex3f(p.v[1], p.v[2], p.v[3]);
  glEnd();
}

void GLCanvas::DrawVector(const clifford &vector, const clifford &origin) {
  clifford p = origin;
  p.normalizeE();
  
  glColor3f(1,0,1);
  glLineWidth(3);
  glBegin(GL_LINES);
    glVertex3f(p.v[1], p.v[2], p.v[3]);
    glVertex3f(p.v[1] + vector.v[1],  
    		   p.v[2] + vector.v[2],
    		   p.v[3] + vector.v[3]);
	
	
	glColor3f(0,1,1);	
  glEnd();
}

void GLCanvas::DrawLine(const clifford &x, float dist) {
  Point3D p[2];
  
  glColor3f(1, 0, 0);
  glLineWidth(2);
  glBegin(GL_LINES);
    lineEqToPoly(x, p, dist);
    glVertex3f(p[0].x, p[0].y, p[0].z);
    glVertex3f(p[1].x, p[1].y, p[1].z);
  glEnd();
}

void GLCanvas::DrawPlane(const clifford &x, float area) {
  Point3D p[4], normal;
  
  glColor3f(0.5,0.5,1);
  glBegin(GL_QUADS);
    planeEqToPoly(x, p, &normal, area);
    glNormal3f(normal.x, normal.y, normal.z);
    glVertex3f(p[0].x, p[0].y, p[0].z);
    glVertex3f(p[1].x, p[1].y, p[1].z);
    glVertex3f(p[2].x, p[2].y, p[2].z);
    glVertex3f(p[3].x, p[3].y, p[3].z);
  glEnd();
}	  
	  


void GLCanvas::draw() {
  if (!realized) return;
  if (make_current()) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
	//glEnable(GL_LIGHTING);
	
	glLoadIdentity();

	glRotatef(AngX, 1,0,0);
	glRotatef(AngY, 0,1,0);
	glRotatef(AngZ, 0,0,1);
	
	glTranslatef(TransX, TransY, TransZ);
	  
	  // ESTAS PARTES LAS REMOVI
    
    // Enable light 0
	glLightfv(GL_LIGHT0, GL_AMBIENT_AND_DIFFUSE, whiteLight2);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos2[0]);
	glEnable(GL_LIGHT0);
	
	// Enable light 1
	glLightfv(GL_LIGHT1, GL_AMBIENT_AND_DIFFUSE, whiteLight2);
	glLightfv(GL_LIGHT1, GL_POSITION, lightPos2[1]);
	glEnable(GL_LIGHT1);
    

	glColor3f(1,1,1);
	glBegin(GL_LINES);
	  glVertex3f(0,0,-1000);
	  glVertex3f(0,0,1000);
	  
	  glVertex3f(0,-1000, 0);
	  glVertex3f(0,1000, 0);
	  
	  glVertex3f(-1000,0,0);
	  glVertex3f(1000,0,0);
	
	glEnd();

	glColor3f(1,0,0);
	glPointSize(3);
    glBegin(GL_POINTS);
      
	  //char *str3;
	  //sprintf(str3,"(%d,%d,%d)",cox,coy,coz);
     // ShowText(0,0, str3);
  glVertex3f(cox,coy,coz);
	  glVertex3f(coxb,coyb,cozb);
    glEnd();    
	
	//DrawAsMatrix(stereocam);
	drawArm();
	drawRobot();
	drawEyes();
	CinDir();
	drawItems();
	drawPincers();
	
    // Draw labels
    glColor3f(1,1,1);
    glPushMatrix();    
      glTranslatef(-200, 100, -1000);
      ShowText(0,0, "Brazo");
    glPopMatrix();
    //drawRoom();
    
    
  }
  // swap_buffers is used to display the scene just rendered
  swap_buffers();
}
void GLCanvas::drawPincers() {
for(float i=0;i<7;i++){
      glBegin(GL_POINTS);
		   glColor3f(0.5, i/10.0, 1);
		  glVertex3f(Pincers_Col[(int)i][0],Pincers_Col[(int)i][1] ,Pincers_Col[(int)i][2] );  
	  glEnd();    
	  }	
}

void GLCanvas::drawItems() {
  
	if (make_current()) {
     clifford x1(dim_of_algebra);
	 clifford x2(dim_of_algebra);
	 clifford x3(dim_of_algebra);
	 clifford x4(dim_of_algebra);
	 clifford y1(dim_of_algebra);
	 clifford y2(dim_of_algebra);
	 clifford y3(dim_of_algebra);
	 clifford y4(dim_of_algebra);	
	 clifford Esfera1(dim_of_algebra);
	 clifford S2(dim_of_algebra);	
	 clifford c(dim_of_algebra);	
    glColor3f(0.5, 0.5, 1);
    glPushMatrix();      
      
		//DIBUJAR PUNTOS 
      for(float i=0;i<cant[0];i++){
      glBegin(GL_POINTS);
		   glColor3f(0.5, i/10.0, 1);
		  glVertex3f(Puntos_Col[(int)i][0],Puntos_Col[(int)i][1] ,Puntos_Col[(int)i][2] );  
	  glEnd();    
	  }
	  
	  //DIBUJAR LINEAS
	  for(float i=0;i<cant[1];i++){
      glBegin(GL_LINES);
		  glColor3f(1, 0.0, i/10.0);
		  glVertex3f(Lineas_Col[(int)i][0][0],Lineas_Col[(int)i][0][1] ,Lineas_Col[(int)i][0][2] );  
		  glVertex3f(Lineas_Col[(int)i][1][0],Lineas_Col[(int)i][1][1] ,Lineas_Col[(int)i][1][2] ); 
		  glEnd();    
	  }
	  //DIBUJAR PLANOS
	  for(float i=0;i<cant[2];i++){
      glBegin(GL_TRIANGLES);
		   glColor3f(i/10.0, 1, 0.5);
		  glVertex3f(Planos_Col[(int)i][0][0],Planos_Col[(int)i][0][1] ,Planos_Col[(int)i][0][2] );  
		  glVertex3f(Planos_Col[(int)i][1][0],Planos_Col[(int)i][1][1] ,Planos_Col[(int)i][1][2] ); 
		  glVertex3f(Planos_Col[(int)i][2][0],Planos_Col[(int)i][2][1] ,Planos_Col[(int)i][2][2] ); 
		  glEnd();    
	  }
	  //DIBJAR ESFERAS
	  for(float i=0;i<cant[3];i++){
		 
		 x1=Esferas_Col[(int)i][0][0]*e1+Esferas_Col[(int)i][0][1]*e2+Esferas_Col[(int)i][0][2]*e3+ee;	 
	     x2=Esferas_Col[(int)i][1][0]*e1+Esferas_Col[(int)i][1][1]*e2+Esferas_Col[(int)i][1][2]*e3+ee;
	     x3=Esferas_Col[(int)i][2][0]*e1+Esferas_Col[(int)i][2][1]*e2+Esferas_Col[(int)i][2][2]*e3+ee;
	     x4=Esferas_Col[(int)i][3][0]*e1+Esferas_Col[(int)i][3][1]*e2+Esferas_Col[(int)i][3][2]*e3+ee;
	     x1=AtoC(x1);x2=AtoC(x2);x3=AtoC(x3);x4=AtoC(x4);	
		 
		 Esfera1=x1^x2^x3^x4;
		 cDraw(Esfera1);
		  
		 S2=Esfera1*(e45^e123);
		double esc=S2.get(4)-S2.get(5);
		S2=S2/esc;
		//radio y centro
		//double radio=sqrt(dot(S2,S2).get(0)); // by Mike
		c=S2+0.25*(S2*S2*ee);
		 
		  Target.x=-1*c.v[1];
		  Target.y=-1*c.v[2];
		  Target.z=-1*c.v[3];
		  
		  
		  }
	  
	  
	  
	  //MEET DE LOS DOS PRIMEROS PLANOS
	  
	  
	 if(cant[2]>1){ 
	  clifford Plano1(dim_of_algebra);
	  clifford Plano2(dim_of_algebra);
		 
	 x1=Planos_Col[0][0][0]*e1+Planos_Col[0][0][1]*e2+Planos_Col[0][0][2]*e3+ee;
	 x2=Planos_Col[0][1][0]*e1+Planos_Col[0][1][1]*e2+Planos_Col[0][1][2]*e3+ee;
	 x3=Planos_Col[0][2][0]*e1+Planos_Col[0][2][1]*e2+Planos_Col[0][2][2]*e3+ee;
	 
	 y1=Planos_Col[1][0][0]*e1+Planos_Col[1][0][1]*e2+Planos_Col[1][0][2]*e3+ee;
	 y2=Planos_Col[1][1][0]*e1+Planos_Col[1][1][1]*e2+Planos_Col[1][1][2]*e3+ee; 
	 y3=Planos_Col[1][2][0]*e1+Planos_Col[1][2][1]*e2+Planos_Col[1][2][2]*e3+ee; 
		 
		 Plano1=x1^x2^x3; 
	     Plano2=y1^y2^y3;
		 
	  L_Target=meet(Plano1,Plano2);
	  DrawLine(L_Target,100);
	 }
	 
	 
	 
    glPopMatrix();
   
  }  
}

//SECCION DE DIBUJADO PARA CONFORMAL
void GLCanvas::DrawHPoint(clifford P) {
 Point3D p;
 clifford Q = P;
	  glPointSize(4);
	Q.v[4]*=-1;
	
 Q=toAffine(Q);
	
 Q.normalizeE();
	
  
 
  glBegin(GL_POINTS);
  
  glVertex3f(Q.v[1], Q.v[2], Q.v[3]);
    
  glEnd();
}





void GLCanvas::DrawHLine(clifford L) {
   	DrawLine(CtoA(L),15); 
	}

void GLCanvas::DrawHSeg(const clifford &vector, const clifford &origin) {
  clifford Q(dim_of_algebra);
  clifford Q2(dim_of_algebra);	
  glPointSize(4);	
	Q =origin;
	Q2 =vector;
	
	  Q.v[4]*=-1;
      Q=toAffine(Q);
      Q.normalizeE();
	
	  Q2.v[4]*=-1;
	  Q2=toAffine(Q2);
      Q2.normalizeE();

  glBegin(GL_LINES);
    glVertex3f(Q.v[1], Q.v[2], Q.v[3]);
    glVertex3f(Q2.v[1],Q2.v[2],Q2.v[3]);
  glEnd();
	
		
	
}

void GLCanvas::DrawHCircle(clifford Z) {
    Point3D m,l,f,k,g,P0,P1;  // p[2]
  	double radio;
	//-------------------------------------------------------
	
	clifford linea2(dim_of_algebra);
	clifford Plano1(dim_of_algebra);
	clifford Plano2(dim_of_algebra);

	clifford punto(dim_of_algebra);
	clifford punto2(dim_of_algebra);
	
	//std::cerr<< "linea Eje2__"<<((Z*(e123^ee^eb))^ee)<< std::endl;
	linea2=(Z*(e123^ee^eb))^ee;
		
	//std::cerr<< "linea Eje2__"<<linea2<< std::endl;
	double norm=sqrt(linea2.get(145)*linea2.get(145)+linea2.get(245)*linea2.get(245)+linea2.get(345)*linea2.get(345));
	linea2=linea2/norm;
	//DrawHLine(linea2);
	Plano1=Z^ee;
	
	Plano2=(Plano1*(e123^ee^eb));

	DrawHPoint(dot(dot(linea2,Plano2),eb));
		
	clifford Centro2=dot(dot(linea2,Plano2),eb);
    radio=sqrt(fabs(dot(Z,Z).get(0)/dot(Plano1,Plano1).get(0)))/2;
	
		
	//-------------------------------------------------------
	 Centro2.normalizeE();
	m.x=linea2.get(234);
	m.y=-linea2.get(134);
	m.z=linea2.get(124);
	
    TVector rc(-1*Centro2.v[1],-1*Centro2.v[2],-1*Centro2.v[3]);
    TVector pc(m.x,m.y,m.z);
    
	pc=pc/pc.mag();
	pc=radio*pc;
	
	clifford ext=(rc.x+pc.x)*e1+(pc.y+rc.y)*e2+(pc.z+rc.z)*e3+ee;
	clifford ext2(dim_of_algebra);
	ext=AtoC(ext);
	//DrawHPoint(ext);
  
  glBegin(GL_POINTS);
   
    glVertex3f(-1*Centro2.v[1],-1*Centro2.v[2],-1*Centro2.v[3]);
  glEnd();
  
  
  glLineWidth(3);
  for(int i=0;i<=15;i++){
	     ext2=ext;
         ext=exp(0.2*e45*e123*linea2)*ext2*exp(-0.2*e45*e123*linea2);
         DrawHSeg(ext,ext2);
	  }
  
  
  
}
void GLCanvas::DrawHSphere(clifford S) {
   // Point3D p[2],m,l,f,k,g;
    clifford S2(dim_of_algebra);
	clifford c(dim_of_algebra);
	/*
	f.x=S.get(2345);
	f.y=-S.get(1345);
	f.z=S.get(1245);
	m.x=S.get(1234);
	l.x=S.get(1235);
	k.x=m.x-l.x;
	g.x=m.x+l.x;
	*/
	//dual de la esfera
	S2=S*(e45^e123);
	double esc=S2.get(4)-S2.get(5);
	S2=S2/esc;
	//radio y centro
	//double radio=sqrt(dot(S2,S2).get(0));  // by Mike
	c=S2+0.25*(S2*S2*ee);
	glLineWidth(1);
	
	 glPushMatrix();
		 //glTranslatef(-f.x/k.x,-f.y/k.x,-f.z/k.x);
		 glTranslatef(-1*c.v[1],-1*c.v[2],-1*c.v[3]);	
		// glutWireSphere(radio,12,8);												//poner de nuevo
	 glPopMatrix();
		
		glColor3f(1, 0, 0.0);
		glBegin(GL_POINTS);
			glVertex3f(-1*c.v[1],-1*c.v[2],-1*c.v[3]);
			//glVertex3f(-f.x/k.x,-f.y/k.x,-f.z/k.x);
        glEnd();
}


void GLCanvas::DrawHPlane(clifford P) {
 
	DrawPlane(CtoA(P),20);
		
}
void GLCanvas::DrawHPP(clifford PP) {
    clifford D(dim_of_algebra);
	clifford L(dim_of_algebra);
	clifford C(dim_of_algebra);
	clifford S(dim_of_algebra);
	D=dot(PP,ee);
    D=D/sqrt(dot(D,D).get(0));  
    L=PP^ee;
	S=PP*(L/dot(L,L).get(0));
	//DrawHLine(L);
	//radio de la esfera
	double r=sqrt(dot(S,S).get(0))/2.0;
	
	//norma de la esfera
	double n=-1.0*dot(S,ee).get(0); 
	
	C=S+0.5*r*r*n*ee;
	
  glColor3f(1, 0, 0.0);
	
	C=CtoA(C);
	//DrawPoint(C);
	 glPointSize(4);
  glBegin(GL_POINTS);

    glVertex3f(C.v[1]+r*D.v[1],C.v[2]+r*D.v[2],C.v[3]+r*D.v[3]);
	glVertex3f(C.v[1]-r*D.v[1],C.v[2]-r*D.v[2],C.v[3]-r*D.v[3]);
  glEnd();
  //std::cerr<<"dibujar par de puntos" <<std::endl;
}

void GLCanvas::cDraw(const clifford Q){
	
	  if(Whatis(Q)==1){DrawHPoint(Q);}	
	  if(Whatis(Q)==2){DrawHPP(Q);}
	  if(Whatis(Q)==3){DrawHLine(Q);}
	  if(Whatis(Q)==4){DrawHCircle(Q);}
	  if(Whatis(Q)==5){DrawHPlane(Q);}
	  if(Whatis(Q)==6){DrawHSphere(Q);}
		
	}




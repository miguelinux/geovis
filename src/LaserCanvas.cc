#include <gtk--/window.h>

#include <vector>

#include "LaserCanvas.h"
#include "color.h"
// #include "geometer.h"

// extern Geometer geometer;

// ******************** Init ******************** //
LaserCanvas::LaserCanvas(int Width, int Height) {
	dib = new TDib(Width, Height);
	size( dib->get_width(), dib->get_height() );
	set_events(GDK_EXPOSURE_MASK|
			   GDK_BUTTON_PRESS_MASK|
			   GDK_BUTTON_MOTION_MASK|
			   GDK_POINTER_MOTION_HINT_MASK|
			   GDK_BUTTON_PRESS_MASK|
			   GDK_BUTTON_RELEASE_MASK);
	xmin = -3000; ymin = -3000;
	xmax =  3000; ymax =  3000;
	width = dib->get_width();
	height = dib->get_height();
	xo = width/2;
	yo = height/2;	
}

gint LaserCanvas::expose_event_impl(GdkEventExpose *event)
  {
   // we are CPU intensive so we should wait for the last event
   if (event->count>0) return 0;
   Redraw();
   return true;
  }

// ******************** Setup ******************** //
void LaserCanvas::set_world_size( int minx, int miny, int maxx, int maxy ) {
  xmin = minx;
  ymin = miny;
  xmax = maxx;
  ymax = maxy;
}

void LaserCanvas::scale_world_size( double scale ) {
  xmin = (int )(xmin*scale);
  xmax = (int )(xmax*scale);
  
  ymin = (int )(ymin*scale);
  ymax = (int )(ymax*scale);
  std::cerr << "[xmin,xmax]: [" << xmin << ", " << xmax << "]" << std::endl;
  std::cerr << "[ymin,ymax]: [" << ymin << ", " << ymax << "]" << std::endl;
}

bool LaserCanvas::world2dib(double wx, double wy, int& x, int& y ) {
	x = xo + (int)(wx/(xmax - xmin) * width);
	y = yo - (int)(wy/(ymax - ymin) * height);
	if ( x >= 0 && x < width && y >= 0 && y < height )
		return true;
	return false;
}

// ******************** Basic drawing functions ******************** //
// Clears the canvas with white color
void LaserCanvas::blank() {
	dib->FillRect(0,0, width, height, ColorRGB(255,255,255));	
}

// Draws a the point (x,y) given in world coords
void LaserCanvas::drawPoint( double x, double y, int color ) {
	int xd, yd;
	ColorRGB black(0,0,0), red(255,0,0), colorPaint;
	
	if ( color == 0 )
		colorPaint = black;		
	else if ( color == 1 )
		colorPaint = red;
    else if ( color == 2 )
        colorPaint = ColorRGB(0,0,255);
	
	world2dib(x, y, xd, yd);
	dib->FillRect(xd-1, yd-1, xd+1, yd+1, colorPaint );
}

// Draws a line between the points c1 and c2 given in world coords
void LaserCanvas::drawLine( Corner c1, Corner c2, ColorRGB color ) {
    int x1,y1, x2,y2;
    world2dib(c1.x,c1.y, x1,y1);
    world2dib(c2.x,c2.y, x2,y2);
	dib->line( x1,y1, x2,y2, color );
}

void LaserCanvas::Redraw() {
	Gdk_Window window = get_window();	
	dib->draw(window, 0,0, 0,0, dib->get_width(), dib->get_height());
	show_now();
}

// ******************** Robot and laser drawing functions ******************** //
void LaserCanvas::drawRobot(ArRobotParams *robotParams, ArPose curRobotPose) {
	int xr, yr, xf, yf;
	static ArPose robotPose;
	ArPose pose;	
	
	int radio;	
	//ArRobotParams *robotParams = geometer.robot.getRobotParams();
	double robotRadius = robotParams->getRobotRadius();

	//	calculate the radius in pixels, it maybe calculated only once at startup
	int xi1, yi1, xi2, yi2;
	world2dib(0, 0, xi1, yi1);
	world2dib(robotRadius, 0, xi2, yi2);
	radio = xi2 - xi1;
	
	//	first draw the previous robot in white to erase it
	world2dib(robotPose.getX(), robotPose.getY(), xr, yr);
	xf = (int)(radio*ArMath::cos(robotPose.getTh()));
	yf = (int)(radio*ArMath::sin(robotPose.getTh()));
	dib->draw_ellipse(xr,yr,radio,radio,ColorRGB(255,255,255));
	dib->line(xr,yr,xr+xf,yr-yf,ColorRGB(255,255,255));
		
	//pose = geometer.robot.getPose();
	pose = curRobotPose;
	
	//	then draw the actual robot
	world2dib(pose.getX(), pose.getY(), xr, yr);
	xf = (int)(radio*ArMath::cos(pose.getTh()));
	yf = (int)(radio*ArMath::sin(pose.getTh()));
	dib->draw_ellipse(xr,yr,radio,radio,ColorRGB(0,0,0));
	dib->line(xr,yr,xr+xf,yr-yf,ColorRGB(0,0,0));				

	// robotPose = pose;
}

void LaserCanvas::drawRobot(ArPose robotPose) {
	int xr, yr, xf, yf;
	
	int radio;
	double robotRadius = 250;	
	
	int xi1, yi1, xi2, yi2;
	world2dib(0, 0, xi1, yi1);
	world2dib(robotRadius, 0, xi2, yi2);
	radio = xi2 - xi1;

	//	then draw the actual robot
	world2dib(robotPose.getX(), robotPose.getY(), xr, yr);
	xf = (int)(radio*ArMath::cos(robotPose.getTh()));
	yf = (int)(radio*ArMath::sin(robotPose.getTh()));
	dib->draw_ellipse(xr,yr,radio,radio,ColorRGB(0,0,0));
	dib->line(xr,yr,xr+xf,yr-yf,ColorRGB(0,0,0));				
}

void LaserCanvas::drawLaser(ArPose robotPose, ArPose laserPose) {
	int xr, yr, xf, yf, xf2, yf2;
	
	int radio;
	double laserRadius = 150;	
	
	int xi1, yi1, xi2, yi2;
	world2dib(0, 0, xi1, yi1);
	world2dib(laserRadius, 0, xi2, yi2);
	radio = xi2 - xi1;

	//	then draw the actual robot
	world2dib(robotPose.getX() + laserPose.getX(), robotPose.getY() + laserPose.getY(), xr, yr);
	xf = (int)(radio*ArMath::cos( robotPose.getTh() + laserPose.getTh() ));
	yf = (int)(radio*ArMath::sin( robotPose.getTh() + laserPose.getTh() ));
	xf2 = (int)(radio*ArMath::cos( robotPose.getTh() + laserPose.getTh() + 90 ));
	yf2 = (int)(radio*ArMath::sin( robotPose.getTh() + laserPose.getTh() + 90 ));
	dib->line(xr,yr,xr+xf,yr-yf,ColorRGB(0,0,255));		
	dib->line(xr,yr,xr+xf2,yr-yf2,ColorRGB(0,0,255));				
}

/*
void Canvas::display_laser_points() {		
	geometer.sick.lock();
	std::list<ArSensorReading *> *raw = geometer.sick.getRawReadings();
	std::cout << raw->size() << " raw readings" << std::endl;
	for ( std::list<ArSensorReading *>::iterator it = raw->begin(); it != raw->end(); it++ )	{
		double xp, yp;
		int x, y;
		ArPose poseTaken = (*it)->getPosTaken();
		//xp = (*it)->getX(); //poseTaken.getX() + (*it)->getRange()*(*it)->getSensorDX(); 
		//yp =  (*it)->getY();	//poseTaken.getY() + (*it)->getRange()*(*it)->getSensorDY(); 
		xp = poseTaken.getX() + (*it)->getRange()*(ArMath::cos( (*it)->getSensorTh() + poseTaken.getTh() )); 
		yp = poseTaken.getY() + (*it)->getRange()*(ArMath::sin( (*it)->getSensorTh() + poseTaken.getTh() ));
	
		if (world2dib(xp, yp, x, y))
			dib->FillRect(x, y, x+1, y+1, ColorRGB(0, 200, 0) );
	}
	geometer.sick.unlock();	

}
*/

void LaserCanvas::display_laser_points( vector<ArPose> points, ColorRGB col ) {	
	for ( vector<ArPose>::iterator it = points.begin(); it != points.end(); it++)	{
		double xp, yp;
		int x, y;
		xp = (*it).getX();
		yp = (*it).getY();	
		if (world2dib(xp, yp, x, y))
			dib->FillRect(x, y, x+1, y+1, col );
	}
}

void LaserCanvas::display_laser_lines( vector<LaserLines::Line> lines, ColorRGB col ) {
  LaserLines::Line line;
  double x1,y1, x2,y2;
  int ix1,iy1, ix2,iy2;
  
  for (register unsigned int i = 0; i < lines.size(); i++) {
    line = lines[i];
    x1 = line.p1.x;
    y1 = line.p1.y;
    
    x2 = line.p2.x;
    y2 = line.p2.y;
    world2dib(x1,y1, ix1,iy1);
    world2dib(x2,y2, ix2,iy2);
    dib->line(ix1,iy1, ix2,iy2, col);
  }  
}

/*
void Canvas::display_laser_lines( ArPose poseTaken, vector<ArPose> laser_vector, vector<int> vertex_vector )	
{
	double xpi, ypi, xpf, ypf;
	int x1, y1, x2, y2, xi, yi;


	// / * ArTransform transform;// = geometer.robot.getToGlobalTransform();
    // ArPose origin(0, 0, 0);
	// //origin = geometer.sick.getSensorPosition();
	//transform.setTransform(origin, poseTaken);

	//for ( vector<int>::iterator it = vertex_vector.begin(); it != vertex_vector.end(); it++ )
	//	laser_vector[*it] = transform.doTransform(laser_vector[*it]);	* /

	if ( vertex_vector.empty() )
		return;
	// / *posex = laser->fx;	//	save the robot pose where the laser reading was taken
	//posey = laser->fy;
	//posetheta = laser->fth;* /
	vector<int>::iterator i = vertex_vector.begin();
	//robot2world(posex, posey, deg2rad(posetheta), laser_vector[*i].x, laser_vector[*i].y, xpi, ypi);	//	start point
			

	xpi = laser_vector[*i].getX();
	ypi = laser_vector[*i].getY();
	
	world2dib(xpi, ypi, x1, y1);
	xi = x1;
	yi = y1;
	i++;
	while ( i != vertex_vector.end() )	{
		//robot2world(posex, posey, deg2rad(posetheta), laser_vector[*i].x, laser_vector[*i].y, xpf, ypf);	//	end point		
		xpf = laser_vector[*i].getX();
		ypf = laser_vector[*i].getY();
		world2dib(xpf, ypf, x2, y2);
		dib->line(x1,y1,x2,y2,ColorRGB(0,190,255));
		dib->FillRect(x1-2, y1-2, x1+2, y1+2, ColorRGB(0,0,0));	//	draw the ending point of the segment
		dib->FillRect(x2-2, y2-2, x2+2, y2+2, ColorRGB(0,0,0));	//	draw the ending point of the segment
		x1 = x2;
		y1 = y2;
		i++;
	}
	dib->line(x2,y2,xi,yi,ColorRGB(0,190,255));
}
*/

/*
void Canvas::display_laser_lines( vector<ArPose> laser_vector, vector<int> vertex_vector, int ncolor )	
{
	double xpi, ypi, xpf, ypf;
	int x1, y1, x2, y2, xi, yi;
	ColorRGB color0(0, 190, 255), color1(255, 190, 0), color;
	if ( ncolor == 0 )
		color = color0;
	else 
		color = color1;
	if ( vertex_vector.empty() )
		return;
	vector<int>::iterator i = vertex_vector.begin();
	xpi = laser_vector[*i].getX();
	ypi = laser_vector[*i].getY();
	world2dib(xpi, ypi, x1, y1);
	xi = x1;
	yi = y1;
	i++;
	while ( i != vertex_vector.end() )	{
		//robot2world(posex, posey, deg2rad(posetheta), laser_vector[*i].x, laser_vector[*i].y, xpf, ypf);	//	end point		
		xpf = laser_vector[*i].getX();
		ypf = laser_vector[*i].getY();
		world2dib(xpf, ypf, x2, y2);
		dib->line(x1,y1,x2,y2,color);
		dib->FillRect(x1-2, y1-2, x1+2, y1+2, ColorRGB(0,0,0));	//	draw the ending point of the segment
		dib->FillRect(x2-2, y2-2, x2+2, y2+2, ColorRGB(0,0,0));	//	draw the ending point of the segment
		x1 = x2;
		y1 = y2;
		i++;
	}
	dib->line(x2,y2,xi,yi,color);
}

void Canvas::displayLaserLines( list<Line> lines ) {
	int x1, y1, x2, y2;

	for ( list<Line>::iterator it = lines.begin(); it != lines.end(); it++ ) {
		world2dib((*it).xs, (*it).ys, x1, y1);
		world2dib((*it).xe, (*it).ye, x2, y2);
		if ( (*it).isVirtual )
			dib->line(x1,y1,x2,y2,ColorRGB(255,190,0));
		else
			dib->line(x1,y1,x2,y2,ColorRGB(0,190,255));		
		dib->FillRect(x1-2, y1-2, x1+2, y1+2, ColorRGB(0,0,0));	//	draw the ending point of the segment
		dib->FillRect(x2-2, y2-2, x2+2, y2+2, ColorRGB(0,0,0));	//	draw the ending point of the segment
	}
}

void Canvas::displayLaserLines( std::vector<LaserLines::Line> lines ) {
	int x1, y1, x2, y2;

	for ( vector<LaserLines::Line>::iterator it = lines.begin(); it != lines.end(); it++ )
	{
		world2dib((*it).p1.x, (*it).p1.y, x1, y1);
		world2dib((*it).p2.x, (*it).p2.y, x2, y2);
		//if ( (*it).isVirtual )
		//	dib->line(x1,y1,x2,y2,ColorRGB(255,190,0));
		//else
			dib->line(x1,y1,x2,y2,ColorRGB(0,190,255));		
		dib->FillRect(x1-2, y1-2, x1+2, y1+2, ColorRGB(0,0,0));	//	draw the ending point of the segment
		dib->FillRect(x2-2, y2-2, x2+2, y2+2, ColorRGB(0,0,0));	//	draw the ending point of the segment
	}
}
*/

/*
// Displays the lines disregarding the middle points: it uses the closest points to the origin
void Canvas::displayLineParams2( SVDMatch::LineParams *lines, int nLines, ColorRGB color ) {
	int x1, y1, x2, y2;
	double mx, my, dx,dy;
	double S;

	for ( register int i = 0; i < nLines; i++ ) {
		S = 1000;
		mx = lines[i].px;
		my = lines[i].py;
		dx = lines[i].dx;
		dy = lines[i].dy;
		
		world2dib((mx + dx*S), (my + dy*S), x1,y1);		
		world2dib((mx - dx*S), (my - dy*S), x2,y2);
		dib->line(x1,y1,x2,y2, color);	
		
		world2dib(mx,my, x1,y1);
		dib->FillRect(x1-2, y1-2, x1+2, y1+2, color);	//	draw the middle point of the segment
	}
}

// Displays the lines disregarding the middle points: it uses the closest points to the origin
void Canvas::displayLineParams2( SVDMatch::LineParams L, ColorRGB color ) {
	int x1, y1, x2, y2;
	double mx, my, dx,dy;
	double S;

	S = 1000;
	mx = L.px;
	my = L.py;
	dx = L.dx;
	dy = L.dy;
	
	world2dib((mx + dx*S), (my + dy*S), x1,y1);		
	world2dib((mx - dx*S), (my - dy*S), x2,y2);
	dib->line(x1,y1,x2,y2, color);	
		
	world2dib(mx,my, x1,y1);
	dib->FillRect(x1-2, y1-2, x1+2, y1+2, color);	//	draw the middle point of the segment
}

void Canvas::displayMatch( SVDMatch::MatchPair *matches, int nMatches, SVDMatch::LineParams *La, SVDMatch::LineParams *Lb ) {
  int x1,y1, x2,y2, Idx1,Idx2;
  
  SVDMatch::LineParams L1, L2;  
  for (register int i = 0; i < nMatches; i++) {
    Idx1 = matches[i].Corner1;
    Idx2 = matches[i].Corner2;
    if (Idx1 < 0 || Idx2 < 0) continue;
    L1 = La[ Idx1 ]; 
    L2 = Lb[ Idx2 ];

    world2dib( L1.mx,L1.my, x1,y1 );
    world2dib( L2.mx,L2.my, x2,y2 );
    dib->line(x1,y1, x2,y2, ColorRGB(255,0,0));
  }
}


// Disregards the middle points: it uses the closest-to-the-origin points instead
void Canvas::displayMatch2( SVDMatch::MatchPair *matches, int nMatches, SVDMatch::LineParams *La, SVDMatch::LineParams *Lb ) {
  int x1,y1, x2,y2, Idx1,Idx2;
  
  SVDMatch::LineParams L1, L2;  
  for (register int i = 0; i < nMatches; i++) {
    Idx1 = matches[i].Corner1;
    Idx2 = matches[i].Corner2;
    if (Idx1 < 0 || Idx2 < 0) continue;
    L1 = La[ Idx1 ]; 
    L2 = Lb[ Idx2 ];

    world2dib( L1.px,L1.py, x1,y1 );
    world2dib( L2.px,L2.py, x2,y2 );
    dib->line(x1,y1, x2,y2, ColorRGB(255,0,0));
    displayLineParams2( L1, ColorRGB(0,0,255) );
    displayLineParams2( L2, ColorRGB(255,0,255) );
  }
}
*/

void LaserCanvas::display_line_matches( Match::LinePair *LineMatches, int nLineMatches ) {
  int x1,y1, x2,y2;
  
  Match::LineParams L1, L2;  
  for (register int i = 0; i < nLineMatches; i++) {    
    L1 = LineMatches[ i ].First;    
    L2 = LineMatches[ i ].Current;
    if (L2.Size < 0) continue;

    world2dib( L1.mx,L1.my, x1,y1 );
    world2dib( L2.mx,L2.my, x2,y2 );
    dib->line(x1,y1, x2,y2, ColorRGB(255,0,0));
  }
}

void LaserCanvas::display_line_params( Match::LineParams *lines, int nLines, ColorRGB color ) {
	int x1, y1, x2, y2;
	double mx, my, dx,dy;
	double S;

	for ( register int i = 0; i < nLines; i++ ) {
		S = lines[i].Size / 2.0;
		mx = lines[i].mx;
		my = lines[i].my;
		dx = lines[i].dx;
		dy = lines[i].dy;
		
		world2dib((mx + dx*S), (my + dy*S), x1,y1);		
		world2dib((mx - dx*S), (my - dy*S), x2,y2);
		dib->line(x1,y1,x2,y2, color);	
		
		world2dib(mx,my, x1,y1);
		dib->FillRect(x1-2, y1-2, x1+2, y1+2, color);	//	draw the middle point of the segment
	}
}

#ifndef LASERCANVAS_H
#define LASERCANVAS_H

#include <gtk--/window.h>
#include <gtk--/drawingarea.h>
#include <vector>
#include <ArRobotParams.h>
#include <ariaUtil.h> 
#include "smart.h"
#include "dib.h"
#include "Corner.h"
//#include "line_split.h"
//#include "SVDMatch.h"
#include "Match.h"
#include "LaserLines.h"

class LaserCanvas : public Gtk::DrawingArea {
		virtual gint expose_event_impl(GdkEventExpose* expose);

	public:
	    // ******************** Init ******************** //
		LaserCanvas(int Width, int Height);		
		
		// ******************** Setup ******************** //
		void set_world_size( int minx, int miny, int maxx, int maxy );  
		bool world2dib(double wx, double wy, int& x, int& y);
		void scale_world_size( double scale );
		
		// ******************** Basic drawing functions ******************** //
		void blank();
		void drawLine( Corner c1, Corner c2, ColorRGB color );
		void drawPoint( double x, double y, int color );
		void Redraw();
		
		// ******************** Robot and laser drawing functions ******************** //
		void drawRobot(ArRobotParams *robotParams, ArPose curRobotPose);
		void drawRobot(ArPose robotPose);
		void drawLaser(ArPose robotPose, ArPose laserPose );		
		
		void display_laser_points( vector<ArPose> points, ColorRGB col );		
		void display_laser_lines( vector<LaserLines::Line> lines, ColorRGB col );
		
		//void display_laser_lines( ArPose poseTaken, vector<ArPose> laser_vector, vector<int> vertex_vector );
		//void display_laser_lines( vector<ArPose> laser_vector, vector<int> vertex_vector, int ncolor = 0 );		
	
		//void displayLaserLines( list<Line> lines );	
		//void displayLaserLines( std::vector<LaserLines::Line> lines );		
		
		//void displayLineParams( SVDMatch::LineParams *lines, int nLines, ColorRGB color );
		//void displayLineParams2( SVDMatch::LineParams *lines, int nLines, ColorRGB color );
		//void displayLineParams2( SVDMatch::LineParams L, ColorRGB color );
		//void displayMatch( SVDMatch::MatchPair *matches, int nMatches, SVDMatch::LineParams *La, SVDMatch::LineParams *Lb );
		//void displayMatch2( SVDMatch::MatchPair *matches, int nMatches, SVDMatch::LineParams *La, SVDMatch::LineParams *Lb );
		
		void display_line_params( Match::LineParams *lines, int nLines, ColorRGB color );
		void display_line_matches( Match::LinePair *LineMatches, int nLineMatches );

		smart<TDib> dib;
	private:
		int xo, yo, height, width;  	
		double xmin, ymin, xmax, ymax;
};

#endif


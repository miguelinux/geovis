#ifndef LaserLines_h
#define LaserLines_h

#include <math.h>

#include <iostream>
#include <vector>
#include "Corner.h"


using std::vector;

namespace LaserLines
{	
  struct Point
  {
    double x, y;
    Point( double xp = 0, double yp = 0 ) : x(xp), y(yp) {}
    friend std::ostream& operator << ( std::ostream& os, Point& point )	{
      os << "{" << point.x << ", " << point.y << "}";
      return os;
    }
  };
  
  struct Cluster
  {
    std::vector<Point> points;
  };	
  
  struct Line
  {
    Point p1, p2;			
    double theta;	//	angle calculated using only end points
    double rTheta;	// angle calculated using only end points in radians
    double rho;		// distancia de Hesse de la linea
    bool isVirtual;
    int nPoints;	//	number of points used in this line
    double phi;	//	angle calculated using linear regression
    Cluster cluster;
    double a,b,c;

    Line() {
      p1.x = 0; p1.y = 0; p2.x = 0; p2.y = 0; theta = 0; 
      isVirtual = false; nPoints = 0;
    }

    Line( Point pl1, Point pl2, bool isVirt = false ) : p1(pl1), p2(pl2), 
	isVirtual(isVirt), nPoints(2)
    { 
      theta = atan2(p2.y-p1.y, p2.x-p1.x)/M_PI*180.0; 
    }

    friend std::ostream& operator << ( std::ostream& os, Line& line )	{	
      os << "{" << line.p1 << ", " << line.p2 << "},  \n";
      os << "(" << line.a << ", " << line.b << ", " << line.c << ")\n";
      os << "theta= " << line.theta << ", rho= " << line.rho << ", v=" << line.isVirtual << ", #P= " << line.nPoints;
      return os;
    }
  };
	
  // Eliminates lines that whose nearest-to-the-origin point is below T (eliminates lines that are almost parallel to the scan
  // direction of the laser)
  void eliminateParallelLines( std::vector<LaserLines::Line> &lines, double T );
  //	extractLines is the main function
  std::vector<LaserLines::Line> extractLines( std::vector<Corner> laserReadings, float splitThresh , int fuseThresh = 15, double EliminateLinesCloseToOrigin = 0 );
  //std::vector<LaserLines::Line> extractLines( std::vector<Corner> laserReadings, float splitThresh , int fuseThresh , double EliminateLinesCloseToOrigin );
  // Returns true if L is closer than T to the origin.
  bool LineCloserToOriginThan(LaserLines::Line L, double T);
  // if EliminateLinesCloseToOrigin is set to a value higher than 0, then all lines closer than this value to the origin are
  // deleted. This is to prevent some spurious laser readings when the position of the line is almost parallel to the direction
  // of the laser rays
  std::vector<LaserLines::Line> extractLinesFromClusters( std::vector<LaserLines::Cluster> clusters );
  void getClusters( std::vector<Point> points, std::vector<LaserLines::Cluster>& clusters, int start, int end, float thresh );
  void calculateLineParams( LaserLines::Cluster cluster );
  vector<Line> linesFusion( vector<Line> lines, double thetaThresh );
  double LaserLines::linePhi( LaserLines::Cluster cluster );

  void LineFit( std::vector<Point> &points, double &a ,double &b, double &c, Point &p1, Point &p2 );
  void LineFit( Line &L );
  LaserLines::Point IntersectLines( Line &L1, Line &L2 );
  void CorrectCorners( vector<Line> &lines );

  // Miguel 
  // Reajusta los valores de theta, rho, a,b,c, usando los puntos finales
  void setupLines(std::vector<Line> &vLineas);
  void setupLine(Line &Linea);
  // Regresa la distancia entre un punto una linea
  double distCL(Corner c0, Line l0);

};	

#endif	//	LaserLines_h


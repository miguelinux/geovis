#include <vector>
//#include <ariaUtil.h>
#include <cmath>

#include "LaserLines.h"

using
  LaserLines::Line;

/**
 * Calculates the line slope using linear regression
 */
double
LaserLines::linePhi (LaserLines::Cluster cluster)
{
  int start = 0, end = cluster.points.size ();
  float sx = 0, sy = 0, sx2 = 0, sxy = 0, s_xx = 0, s_yy = 0, a1, a0, xm, ym;
  int n = 0;

  for (int i = start; i < end; i++)
    {
      sx += cluster.points[i].x;
      sy += cluster.points[i].y;
      sx2 += cluster.points[i].x * cluster.points[i].x;
      sxy += cluster.points[i].x * cluster.points[i].y;
      n++;
    }
  xm = sx / n;
  ym = sy / n;
  for (int i = start; i < end; i++)
    {
      s_xx += (cluster.points[i].x - xm) * (cluster.points[i].x - xm);
      s_yy += (cluster.points[i].y - ym) * (cluster.points[i].y - ym);
    }
  s_xx = std::sqrt (s_xx / (n - 1));	//      standard deviation of line.xc
  s_yy = std::sqrt (s_yy / (n - 1));	//      standard deviation of line.yc

  double a, b;
  a = (n * sxy - sx * sy);
  b = (n * sx2 - sx * sx);
  a1 = a / b;
  a0 = ym - a1 * xm;
  return atan2 (a, b) / M_PI * 180.0;
  //      ym = xm*a1 + a0
  //      a1 = (ym - a0) / xm
  /*double x1, y1, angle;
     y1 = ym - a0;
     x1 = xm;
     angle = atan2(y1, x1) / M_PI * 180.0;
     if (angle < 0)
     angle += 360;
     if ( a == 0 && b == 0 )
     angle = 90;
     double theta = angle;        */
}

/**
 * points are the data to be split
 * threshold distance to be considered to split the points
 * start, end are the indexes in points wich represent the actual cluster
 */
void
LaserLines::getClusters (std::vector < Point > points,
			 std::vector < LaserLines::Cluster > &clusters,
			 int start, int end, float thresh)
{
  float a, b;			//      direction vector
  float nx, ny;			//      normal vector
  float dmax = 0, d;		//      distance from point to line
  int imax = 0;

  a = points[end].x - points[start].x;
  b = points[end].y - points[start].y;
  nx = b;
  ny = -a;

  for (int i = start + 1; i < end; i++)
    {
      //      calculates de distance from each point to the actual line
      d = fabs ((points[end].x - points[i].x) * nx +
		(points[end].y - points[i].y) * ny) / (sqrt (nx * nx +
							     ny * ny));
      //      and choose the fartest point
      if (d >= dmax)
	{
	  dmax = d;
	  imax = i;		//      store the index for the point with the maximum distance
	}
    }
  if (dmax >= thresh)
    {				//      if distance is big then split in imax
      getClusters (points, clusters, start, imax, thresh);
      getClusters (points, clusters, imax, end, thresh);
    }
  else
    {
      Cluster cluster;
      for (int i = start; i <= end; i++)
	cluster.points.push_back (points[i]);
      clusters.push_back (cluster);
    }
}

bool
LaserLines::LineCloserToOriginThan (LaserLines::Line L, double T)
{
  // Get the line's equation
  // [ L.p1.x  L.p1.y  1 ]
  // [ L.p2.x  L.p2.y  1 ]
  double a = L.p1.y - L.p2.y;
  double b = L.p2.x - L.p1.x;
  double c = L.p1.x * L.p2.y - L.p1.y * L.p2.x;
  double Mag = sqrt (a * a + b * b);
  double Dist = fabs (c) / Mag;
  //cerr << "Dist: " << Dist << ", T: " << T << " Dist < T " << (Dist < T) << endl;
  return Dist < T;
}

std::vector < LaserLines::Line >
  LaserLines::extractLinesFromClusters (std::vector < LaserLines::Cluster >
					clusters)
{
  std::vector < Line > lines;
  Line line;

  for (std::vector < Cluster >::iterator it = clusters.begin ();
       it != clusters.end (); it++)
    {
      line.p1 = (*it).points.front ();
      line.p2 = (*it).points.back ();
      line.theta =
	atan2 (line.p2.y - line.p1.y, line.p2.x - line.p1.x) / M_PI * 180;
      line.isVirtual = ((*it).points.size () == 2) ? true : false;
      line.nPoints = (*it).points.size ();
      //line.phi = linePhi( *it );
      line.cluster = *it;
      lines.push_back (line);
    }
  return lines;
}

/**
 * Lines that have a so similar slope are fused togheter
 */
vector < Line > LaserLines::linesFusion (vector < Line > lines,
					 double fuseThresh)
{
  double
    theta1,
    theta2;
  vector < Line > newLines;
  vector < Line >::iterator it1 = lines.begin (), it2;
  Line
    L;
  vector < Point > points;

  do
    {
      theta1 = (*it1).theta;
      it2 = it1 + 1;		//      take the next one
      theta2 = (*it2).theta;
      while (fabs (theta1 - theta2) < fuseThresh && it2 != lines.end ())
	{			//      compare them and advance while they're similar
	  it2++;
	  theta2 = (*it2).theta;
	}
      if (fabs (it2 - it1) == 1)
	newLines.push_back (*it1);
      else
	{
	  points.clear ();
	  for (std::vector < Line >::iterator jt = it1; jt != it2; jt++)
	    for (std::vector < Point >::iterator pt =
		 (*jt).cluster.points.begin ();
		 pt != (*jt).cluster.points.end (); pt++)
	      points.push_back (*pt);
	  L = Line (points.front (), points.back ());
	  L.cluster.points = points;
	  L.nPoints = points.size ();
	  newLines.push_back (L);
	}
      it1 = it2;
    }
  while (it1 != lines.end ());
  return newLines;
}

void
LaserLines::eliminateParallelLines (std::vector < LaserLines::Line > &lines,
				    double T)
{
  std::vector < LaserLines::Line >::iterator it = lines.begin ();
  while (it != lines.end ())
    {
      if (LineCloserToOriginThan (*it, T))
	lines.erase (it);
      else
	it++;
    }
  // Eliminate last line if necessary
  if (LineCloserToOriginThan (*it, T))
    lines.erase (it);
}

/**
 * Extracts the lines from the laser readings first calculating the line segments 
 * using the LineSplit algorithm and then extracting the corresponding lines
 * The splitThresh is the minimum distance considered to split the readings and
 * the fuseThresh is the maximum angle (in degrees) to fuse the lines
 */

//LaserLines::extractLines( std::vector<Corner> laserReadings, float splitThresh = 30, int fuseThresh = 15, double EliminateLinesCloseToOrigin = 0 ) {
std::vector < LaserLines::Line >
  LaserLines::extractLines (std::vector < Corner > laserReadings,
			    float splitThresh, int fuseThresh,
			    double EliminateLinesCloseToOrigin)
{
  std::vector < Point > points;
  std::vector < Cluster > clusters;
  std::vector < Line > lines;

  if (laserReadings.empty ())
    return lines;
  for (std::vector < Corner >::iterator it = laserReadings.begin ();
       it != laserReadings.end (); it++)
    points.push_back (Point ((*it).x, (*it).y));
  getClusters (points, clusters, 0, points.size () - 1, splitThresh);
  lines = extractLinesFromClusters (clusters);
  lines = linesFusion (lines, fuseThresh);
  //cerr << "                     NOT USING ELIMINATION OF PARALLEL LINES" << endl;
  //if (EliminateLinesCloseToOrigin > 0)
  //  eliminateParallelLines( lines, EliminateLinesCloseToOrigin );
  return lines;
}

void
LaserLines::LineFit (std::vector < Point > &points, double &a, double &b,
		     double &c, Point & p1, Point & p2)
{
  Point pfront = points.front ();
  Point pback = points.back ();
  double dx = pfront.x - pback.x;
  double dy = pfront.y - pback.y;
  double X0, Y0, X1, Y1;
  int nPoints = points.size ();
  std::vector < Point >::iterator it = points.begin ();

  if (fabs (dy) < fabs (dx))
    {
      // Calc sums
      double SumX = 0, SumY = 0, SumXY = 0, SumX2 = 0, x, y;
      while (it != points.end ())
	{
	  x = (*it).x;
	  y = (*it).y;
	  SumX += x;
	  SumX2 += x * x;
	  SumY += y;
	  SumXY += x * y;
	  it++;
	}

      double Det = SumX * SumX - nPoints * SumX2;
      double m = (SumY * SumX - nPoints * SumXY) / Det;
      double b = (SumY - m * SumX) / nPoints;
      //b = (SumX*SumXY - SumX2*SumY) / Det

      // Gen new points on the line
      X0 = 0;
      Y0 = m * X0 + b;
      X1 = 1000;
      Y1 = m * X1 + b;
    }
  else
    {
      // Calc sums
      double SumX = 0, SumY = 0, SumXY = 0, SumY2 = 0, x, y;
      while (it != points.end ())
	{
	  x = (*it).x;
	  y = (*it).y;
	  SumX += x;
	  SumY2 += y * y;
	  SumY += y;
	  SumXY += x * y;
	  it++;
	}

      double Det = SumY * SumY - nPoints * SumY2;
      double m = (SumX * SumY - nPoints * SumXY) / Det;
      double b = (SumX - m * SumY) / nPoints;
      // b = (SumY*SumXY - SumX*SumY2) / Det

      // Gen new points
      Y0 = 0;
      X0 = m * Y0 + b;
      Y1 = 1000;
      X1 = m * Y1 + b;
    }

  // Use the points to generate the equation of the line: ax + by + c = 0
  // [ X0 Y0 1 ]
  // [ X1 Y1 1 ]
  a = Y0 - Y1;
  b = X1 - X0;
  c = X0 * Y1 - Y0 * X1;
  //cerr << "a = " << a << ", b = " << b << ", c = " << c << endl;

  // Make a line perpendicular to the new line that passes through pfront
  // [ pfront.x pfront.y 1 ]
  // [ a         b         0 ]
  double L1 = -b, L2 = a, L3 = b * pfront.x - pfront.y * a;
  // Intersect 
  // [ L1 L2 L3 ]
  // [ a  b  c ]
  double k = L1 * b - L2 * a;
  p1.x = (L2 * c - L3 * b) / k;
  p1.y = (L3 * a - L1 * c) / k;

  // Make a line perpendicular to the new line that passes through pback
  // [ pback.x pback.y 1 ]
  // [ a         b       0 ]
  L1 = -b, L2 = a, L3 = b * pback.x - pback.y * a;
  // Intersect 
  // [ L1 L2 L3 ]
  // [ a  b  c ]
  k = L1 * b - L2 * a;
  p2.x = (L2 * c - L3 * b) / k;
  p2.y = (L3 * a - L1 * c) / k;

  //cerr << "p1: " << p1 << endl;
  //cerr << "p2: " << p2 << endl;
}

void
LaserLines::LineFit (Line & L)
{
  LineFit (L.cluster.points, L.a, L.b, L.c, L.p1, L.p2);
}

// It is assumed that L2 comes immediately after L1, thus L1.back == L2.pfront...
LaserLines::Point LaserLines::IntersectLines (Line & L1, Line & L2)
{
  // [ L1.a L1.b L1.c ]
  // [ L2.a L2.b L2.c ]
  double
    k = L1.a * L2.b - L1.b * L2.a;
  if (fabs (k < 0.000001))
    return L1.cluster.points.back ();
  Point
    p;
  p.x = (L1.b * L2.c - L1.c * L2.b) / k;
  p.y = (L1.c * L2.a - L1.a * L2.c) / k;
  return p;
}

void
LaserLines::CorrectCorners (vector < Line > &lines)
{
  vector < Line >::iterator it = lines.begin ();
  vector < Line >::iterator jt = it + 1;
  LaserLines::Point p;

  // Correct the first line
  LineFit ((*it));
  if (jt == lines.end ())
    return;
  for (; jt != lines.end (); it++, jt++)
    {
      //cerr << "Fitting line" << endl;
      LineFit ((*jt));
      p = IntersectLines ((*it), (*jt));
      (*it).cluster.points.back () = p;
      (*jt).cluster.points.front () = p;
    }
}

void LaserLines::setupLines(std::vector<Line> &vLineas) {
  int cont, tam = vLineas.size();
  for ( cont = 0; cont < tam ; cont++ ) {
    setupLine( vLineas[ cont ] );
  }
}

void LaserLines::setupLine(Line &Linea) {
  // y - y1 = m (x - x1)
  if ( ( Linea.p2.x - Linea.p1.x ) != 0 ) {
    Linea.a = ( Linea.p2.y - Linea.p1.y ) /
	      ( Linea.p2.x - Linea.p1.x );
    Linea.b = -1;
    Linea.c = Linea.p1.y - (Linea.p1.x * Linea.a);
  }
  else {
    Linea.a = 1;
    Linea.b = 0;
    Linea.c = -Linea.p1.x;
  }
  Linea.theta = atan2 ( ( Linea.p2.y - Linea.p1.y ), ( Linea.p2.x - Linea.p1.x ) ) * 180 / M_PI;
  Linea.rTheta = atan2 ( ( Linea.p2.y - Linea.p1.y ), ( Linea.p2.x - Linea.p1.x ) );
  if (Linea.theta < 0.0) {
    Linea.theta += 180;
    Linea.rTheta += M_PI;
  }
  Linea.rho = distCL( Corner(0,0), Linea );
  //Result.rho = Result.px*cos((Result.rTheta - M_PI/2))  + Result.py*sin((Result.rTheta - M_PI/2));
}

double LaserLines::distCL(Corner c0, Line l0) {
  double distancia = sqrt(l0.a*l0.a + l0.b*l0.b);
  distancia = (l0.a*c0.x + l0.b*c0.y + l0.c) / distancia;
  return distancia;

}


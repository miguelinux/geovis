#include "Match.h"

namespace Match
{

  int nCornerMatches, nLineMatches;
  CornerPair CornerMatches[MAX_CORNER_MATCHES];
  LinePair LineMatches[MAX_LINE_MATCHES];
  // El usuario define estas variables de error en sus programas
  float errorRho, errorTheta;

  // Calculates the normalized correlation between images at the given corners
  // INPUT:
  // img1, img2: the images
  // c1, c2: the corners at each image
  // W: half the size of the (W+W)x(W+W) window for correlation
  double Correlation (smart < TDib > img1, smart < TDib > img2, Corner c1,
		      Corner c2, int W)
  {
    //TDib::TPixels pix1 = img1->get_pixels();
    //TDib::TPixels pix2 = img2->get_pixels();
    register int i, j;
    int x1 = (int) c1.x, y1 = (int) c1.y;
    int x2 = (int) c2.x, y2 = (int) c2.y;
    int WSize = 2 * W + 1;
    double sum1, sum2, dif, Ab, Bb, col1, col2;	// sigmaA, sigmaB, 
      WSize = WSize * WSize;

    // Calculate Ab and Bb (means)
      sum1 = 0;
      sum2 = 0;
    for (j = -W; j <= W; j++)
      for (i = -W; i <= W; i++)
	{
	  //sum1 += pix1[y1+j][x1+i].red;
	  sum1 += (img1->GetPixel (x1 + i, y1 + j)).red / 255.0;
	  //sum2 += pix2[y2+j][x2+i].red;
	  sum2 += (img2->GetPixel (x2 + i, y2 + j)).red / 255.0;
	}
    Ab = sum1 / WSize;
    Bb = sum2 / WSize;

    /*
       // Calculate sigmaA and sigmaB
       sum1 = 0; sum2 = 0;
       for (j = -W; j <= W; j++)
       for (i = -W; i <= W; i++) {
       //dif = (pix1[y1+j][x1+i].red - Ab);
       dif = ((img1->GetPixel(x1+i, y1+j)).red / 255.0) - Ab;
       sum1 += dif*dif;

       //dif = (pix2[y2+j][x2+i].red - Bb);
       dif = ((img2->GetPixel(x2+i, y2+j)).red / 255.0) - Bb;
       sum2 += dif*dif;
       }
       sigmaA = sqrt(sum1 / (WSize - 1));
       sigmaB = sqrt(sum2 / (WSize - 1));
     */

    // Finally, calculate the normalized correlation  
    sum1 = 0;
    for (i = -W; i <= W; i++)
      for (j = -W; j <= W; j++)
	{
	  //sum1 += (pix1[y1+j][x1+i].red - Ab)*(pix2[y2+j][x2+i].red - Bb);
	  //sum1 += ( (img1->GetPixel(x1+i, y1+j)).red - Ab) * 
	  //          ( (img2->GetPixel(x2+i, y2+j)).red - Bb);
	  col1 = (img1->GetPixel (x1 + i, y1 + j)).red / 255.0;
	  col2 = (img2->GetPixel (x2 + i, y2 + j)).red / 255.0;
	  dif = (col1 - Ab) - (col2 - Bb);
	  sum1 += dif * dif;
	}
    //return sum1 / (WSize*WSize * sigmaA * sigmaB);  
    return 1 - sum1;
  }

  // Implements the sum of squared differences
  double SumOfSquaredDif (smart < TDib > img1, Corner c1, smart < TDib > img2,
			  Corner c2, int W)
  {
    int x1 = (int) c1.x, y1 = (int) c1.y;
    int x2 = (int) c2.x, y2 = (int) c2.y;
    double RIi, RIj, I, Sum = 0;
    register int i, j;
    for (i = -W; i <= W; i++)
      for (j = -W; j <= W; j++)
	{
	  RIi = (img1->GetPixel (x1 + i, y1 + j)).red / 255.0;
	  RIj = (img2->GetPixel (x2 + i, y2 + j)).red / 255.0;
	  I = RIi - RIj;
	  Sum += I * I;
	}
    return Sum;			// / (4*W*W);
  }


  double CalcIntensityDif (smart < TDib > img1, Corner c1,
			   smart < TDib > img2, Corner c2, int W)
  {
    int x1 = (int) c1.x, y1 = (int) c1.y;
    int x2 = (int) c2.x, y2 = (int) c2.y;
    //double RI1 = (img1->GetPixel(x1, y1)).red;
    //double RI2 = (img2->GetPixel(x2, y2)).red;
    double I1, I2, Dif = 0;
    register int i, j;

    // Calc the median of the windows
    double M1 = 0, M2 = 0;
    int count = 0;
    for (i = -W; i <= W; i++)
      for (j = -W; j <= W; j++)
	{
	  M1 += (img1->GetPixel (x1 + i, y1 + j)).red;
	  M2 += (img2->GetPixel (x2 + i, y2 + j)).red;
	  count++;
	}
    M1 /= count;
    M2 /= count;

    for (i = -W; i <= W; i++)
      for (j = -W; j <= W; j++)
	{
	  I1 = ((img1->GetPixel (x1 + i, y1 + j)).red - M1) / 255.0;
	  I2 = ((img2->GetPixel (x2 + i, y2 + j)).red - M2) / 255.0;
	  Dif += fabs (I1 - I2);
	}
    return Dif / count;
    //return Dif;
  }

  double CalcIntensityDot (smart < TDib > img1, Corner c1,
			   smart < TDib > img2, Corner c2, int W)
  {
    double Sum1 = 0, Sum2 = 0, Sum3 = 0;
    double R1, R2;
    int x1 = (int) c1.x, y1 = (int) c1.y;
    int x2 = (int) c2.x, y2 = (int) c2.y;
    register int i, j;

    for (i = -W; i <= W; i++)
      for (j = -W; j <= W; j++)
	{
	  R1 = (img1->GetPixel (x1 + i, y1 + j)).red;
	  R2 = (img2->GetPixel (x2 + i, y2 + j)).red;
	  // U.U
	  Sum1 += R1 * R1;
	  // V.V
	  Sum2 += R2 * R2;
	  // U.V
	  Sum3 += R1 * R2;
	}
    return (Sum3 * Sum3) / (Sum1 * Sum2);
  }

  double CalcProximity (smart < TDib > img1, Corner c1, smart < TDib > img2,
			Corner c2, int W, double sigma)
  {
    double DifInCorr = 0, DifInDist = 0, OverallDif;
    double difx = c1.x - c2.x;
    double dify = c1.y - c2.y;

    // Measure distance
    DifInDist = sqrt (difx * difx + dify * dify) / 100.0;

    // Measure correlation
    //DifInCorr = 1 - Correlation(img1,img2, c1,c2, W);
    //DifInCorr = CalcIntensityDif(img1, c1, img2, c2, W);
    //DifInCorr = 1 - CalcIntensityDot( img1, c1, img2, c2, W );
    DifInCorr = SumOfSquaredDif (img1, c1, img2, c2, W);

    //cerr << "Dif in Correlation: " << DifInCorr << endl;
    //cerr << "Dif in Distance: " << DifInDist << endl;

    // Calc overall difference
    OverallDif = DifInCorr + DifInDist;
    //cerr << "Overall difference: " << OverallDif << endl;
    //cerr << "Proximity: " << exp( -OverallDif / sigma ) << endl;
    return exp (-OverallDif / sigma);
  }

  double CalcEpipolarProximity (smart < TDib > img1, Corner c1,
				smart < TDib > img2, Corner c2, int W,
				double sigma)
  {
    double DifInCorr = 0, /*DifInDist = 0, */ OverallDif;
    double difx = c1.x - c2.x;
    //double dify = c1.y - c2.y;
    //double WSize = 4*W*W;
    double WSize = 2 * W;

    if (difx < 0 || difx > 40)
      return -100;
    //dify = fabs(dify);    
    // Measure distance
    //DifInDist = sqrt(difx*difx + dify*dify) / 100.0;
    //DifInDist = fabs(difx) / 200.0 + dify / 35.0;

    // Measure correlation
    //DifInCorr = 1 - Correlation(img1,img2, c1,c2, W);
    //DifInCorr = CalcIntensityDif(img1, c1, img2, c2, W);
    //DifInCorr = 1 - CalcIntensityDot( img1, c1, img2, c2, W );
    DifInCorr = SumOfSquaredDif (img1, c1, img2, c2, W) / WSize;
    //DifInCorr = 0;

    //cerr << "Dif in Correlation: " << DifInCorr << endl;
    //cerr << "Dif in Distance: " << DifInDist << endl;

    // Calc overall difference
    //OverallDif = DifInCorr + DifInDist; 
    OverallDif = DifInCorr;
    //cerr << "Overall difference: " << OverallDif << endl;
    //cerr << "Proximity: " << exp( -OverallDif / sigma ) << endl;
    return exp (-OverallDif / sigma);
  }

  Matrix < double >&MakeProximityMatrix (smart < TDib > img1,
					 Corner * corners1, int nc1,
					 smart < TDib > img2,
					 Corner * corners2, int nc2,
					 double sigma, double SearchWindow =
					 320.0)
  {
    Matrix < double >*G = new Matrix < double >(nc1, nc2);
    //double konst = 2.0 * sigma*sigma;
    register int i, j;
    Corner ci, cj;

    for (i = 0; i < nc1; i++)
      for (j = 0; j < nc2; j++)
	{
	  ci = corners1[i];
	  cj = corners2[j];

	  if (fabs (ci.x - cj.x) > SearchWindow ||
	      fabs (ci.y - cj.y) > SearchWindow)
	    G->data[i][j] = INFINITE_PROXIMITY;
	  else
	    G->data[i][j] = CalcProximity (img1, ci, img2, cj, 5, sigma);
	}
    return *G;
  }

  int MatchCornersWMatrix (smart < TDib > img1, Corner * corners1, int nc1,
			   smart < TDib > img2, Corner * corners2, int nc2,
			   double sigma, double threshold,
			   double SearchWindow = 320.0)
  {
    nCornerMatches = 0;
    // Calculate the proximity matrix   
    Matrix < double >G =
      MakeProximityMatrix (img1, corners1, nc1, img2, corners2, nc2, sigma,
			   SearchWindow);
    //cerr << "G:\n" << G << endl;

    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int m = G.getNumOfRows (), n = G.getNumOfCols ();
    for (register int i = 0; i < m; i++)
      for (register int j = 0; j < n; j++)
	{
	  // Is P[i][j] the greatest element in its row?
	  flag = true;
	  for (register int k = 0; k < n; k++)
	    if (G[i][k] > G[i][j])
	      {
		flag = false;
		break;
	      }
	  if (!flag)
	    continue;

	  // Is P[i][j] the greatest element in its column?
	  flag = true;
	  for (register int k = 0; k < m; k++)
	    if (G[k][j] > G[i][j])
	      {
		flag = false;
		break;
	      }
	  if (!flag)
	    continue;

	  // P[i][j] is the greatest element in its column and row, i <-> j correspond
	  if (G[i][j] > threshold)
	    {
	      CornerMatches[nCornerMatches].First = corners1[i];
	      CornerMatches[nCornerMatches].Current = corners2[j];
	      nCornerMatches++;
	    }

	  // Stop if necessary
	  if (nCornerMatches >= MAX_CORNER_MATCHES)
	    return nCornerMatches;

	}

    return nCornerMatches;
  }

  int EpipolarMatch (smart < TDib > img1, Corner * corners1, int nc1,
		     smart < TDib > img2, Corner * corners2, int nc2,
		     int W, double sigma, double threshold)
  {
    Corner c1, c2;
    double Prox, MaxProx;
    int MaxJ;
    nCornerMatches = 0;

    int *PreMatchIdx = new int[nc2];
    double *PreMatchProx = new double[nc2];
    for (register int r = 0; r < nc2; r++)
      {
	PreMatchIdx[r] = -1;
	PreMatchProx[r] = -1;
      }

    for (register int i = 0; i < nc1; i++)
      {
	c1 = corners1[i];
	MaxProx = 0;
	MaxJ = -1;
	for (register int j = 0; j < nc2; j++)
	  {
	    c2 = corners2[j];
	    // Check if the corner is within the epipolar beam
	    if (c1.x > c2.x && fabs (c2.y - c1.y) < 3.5)
	      {
		Prox = CalcEpipolarProximity (img1, c1, img2, c2, W, sigma);
		if (Prox > MaxProx)
		  {
		    MaxProx = Prox;
		    MaxJ = j;
		  }
	      }
	  }			// for j

	// Check if a good match was found for the current c1
	if (MaxJ > 0 && MaxProx > threshold)
	  {
	    // Putative match corners1[i] <-> corners2[MaxJ]
	    // Check against previous matches with this corner
	    // This has the same effect as making a full nc1 x nc2 matrix and selecting the greatest element in its row-column
	    if (PreMatchProx[MaxJ] < MaxProx)
	      {
		PreMatchIdx[MaxJ] = i;
		PreMatchProx[MaxJ] = MaxProx;
	      }
	  }
      }				// for i

    // Collect the matches
    for (register int i, j = 0; j < nc2; j++)
      {
	i = PreMatchIdx[j];
	if (i >= 0)
	  {
	    CornerMatches[nCornerMatches].First = corners1[i];
	    CornerMatches[nCornerMatches].Current = corners2[j];
	    nCornerMatches++;
	  }
	if (nCornerMatches >= MAX_CORNER_MATCHES)
	  break;
      }				// for i,j

    delete[]PreMatchProx;
    delete[]PreMatchIdx;
    return nCornerMatches;
  }

  // ***************** LINE FUNCTIONS ***************** //
  // Variables for tracking...
  /*
     LineParams PrevLines[MAX_LINE_PARAMS];
     MatchPair PrevMatches[MAX_MATCHES];
     int nPrevLines = 0, nPrevMatches = 0;  
   */

  LineParams GetLineParameters (Corner c1, Corner c2)
  {
    LineParams Result;
    // 0. Copy the endpoints
    if (c1.y < c2.y)
      {
	Result.c1 = c1;
	Result.c2 = c2;
      }
    else
      {
	Result.c1 = c2;
	Result.c2 = c1;
      }
    // 1. Calc direction
    Result.dx = c1.x - c2.x;
    Result.dy = c1.y - c2.y;
    // 2. Calc segment size
    Result.Size = sqrt (Result.dx * Result.dx + Result.dy * Result.dy);
    // Normalize direction
    Result.dx /= Result.Size;
    Result.dy /= Result.Size;
    // 3. Calc midpoint
    Result.mx = (c1.x + c2.x) / 2;
    Result.my = (c1.y + c2.y) / 2;
    // 4. Calc closest point to the origin
    clifford P = c1.x * e1 + c1.y * e2 + ee;
    clifford Q = c2.x * e1 + c2.y * e2 + ee;
    //cerr << "(GetLineParameters) P: " << P << endl;
    //cerr << "(GetLineParameters) Q: " << Q << endl;
    Result.Line = P ^ Q;
    //cerr << "(GetLineParameters) c1: (" << c1.x << ", " << c1.y << ")" << endl;
    //cerr << "(GetLineParameters) c2: (" << c2.x << ", " << c2.y << ")" << endl;
    //cerr << "(GetLineParameters) Line: " << Result.Line << endl;
    P = dot (Result.Line, pdotEB (Result.Line));
    P.normalizeE ();
    Result.px = P.get (1);
    Result.py = P.get (2);
    //cerr << "(GetLineParameters) P: " << P << endl;

    // Store the params of the line
    // [ c1.x  c1.y  1 ]
    // [ c2.x  c2.y  1 ]
    Result.a = c1.y - c2.y;
    Result.b = c2.x - c1.x;
    Result.c = c1.x * c2.y - c1.y * c2.x;

    //Result.theta = atan2 ((c2.y - c1.y), (c2.x - c1.x)) * 180 / M_PI;
    //Result.rTheta = atan2 ((c2.y - c1.y), (c2.x - c1.x));
    Result.theta = atan2 (Result.py, Result.px) * UNRADIAN;
    Result.rTheta = atan2 (Result.py, Result.px);

    if (Result.theta < 0.0) {
      Result.theta += 360.0;
      Result.rTheta += 2*M_PI;
    }
    if ( Result.theta == 360.0 ) {
      Result.theta = 0;
      Result.rTheta = 0;
    }
    Result.rho = fabs(Result.c / sqrt (Result.a * Result.a + Result.b * Result.b));
    //Result.rho = Result.px*cos( Result.rTheta )  + Result.py*sin( Result.rTheta );

    return Result;
  }

  void GetLineParameters (Corner c1, Corner c2, LineParams & Result)
  {
    // 0. Copy the endpoints
    if (c1.y < c2.y)
      {
	Result.c1 = c1;
	Result.c2 = c2;
      }
    else
      {
	Result.c1 = c2;
	Result.c2 = c1;
      }
    // 1. Calc direction
    Result.dx = c1.x - c2.x;
    Result.dy = c1.y - c2.y;
    // 2. Calc segment size
    Result.Size = sqrt (Result.dx * Result.dx + Result.dy * Result.dy);
    // Normalize direction
    Result.dx /= Result.Size;
    Result.dy /= Result.Size;
    // 3. Calc midpoint
    Result.mx = (c1.x + c2.x) / 2;
    Result.my = (c1.y + c2.y) / 2;
    // 4. Calc closest point to the origin
    clifford P = c1.x * e1 + c1.y * e2 + ee;
    clifford Q = c2.x * e1 + c2.y * e2 + ee;
    //cerr << "(GetLineParameters) P: " << P << endl;
    //cerr << "(GetLineParameters) Q: " << Q << endl;
    Result.Line = P ^ Q;
    //cerr << "(GetLineParameters) c1: (" << c1.x << ", " << c1.y << ")" << endl;
    //cerr << "(GetLineParameters) c2: (" << c2.x << ", " << c2.y << ")" << endl;
    //cerr << "(GetLineParameters) Line: " << Result.Line << endl;
    P = dot (Result.Line, pdotEB (Result.Line));
    P.normalizeE ();
    Result.px = P.get (1);
    Result.py = P.get (2);
    //cerr << "(GetLineParameters) P: " << P << endl;

    // Store the params of the line
    // [ c1.x  c1.y  1 ]
    // [ c2.x  c2.y  1 ]
    Result.a = c1.y - c2.y;
    Result.b = c2.x - c1.x;
    Result.c = c1.x * c2.y - c1.y * c2.x;
    //Result.a = 2*Result.Line.get(14);
    //Result.b = 2*Result.Line.get(24);
    //Result.c = Result.Line.get(12);       

    //Result.theta = atan2 ((c2.y - c1.y), (c2.x - c1.x)) * 180 / M_PI;
    //Result.rTheta = atan2 ((c2.y - c1.y), (c2.x - c1.x));
    Result.theta = atan2 (Result.py, Result.px) * UNRADIAN;
    Result.rTheta = atan2 (Result.py, Result.px);

    if (Result.theta < 0.0) {
      Result.theta += 360.0;
      Result.rTheta += 2*M_PI;
    }
    if ( Result.theta == 360.0 ) {
      Result.theta = 0;
      Result.rTheta = 0;
    }
    Result.rho = fabs(Result.c / sqrt (Result.a * Result.a + Result.b * Result.b));
    //Result.rho = Result.px*cos( Result.rTheta )  + Result.py*sin( Result.rTheta );

  }

  // *************** Laser-specific functions *************** //  

  double CalcProximity (LineParams li, LineParams lj, double sigma)
  {
    double DifInSizes, DifInDirection, DifInDist, DifInMidPoints, OverallDif;
    double dx, dy;
    DifInSizes = fabs (li.Size - lj.Size) / 200.0;
    DifInDirection = 1 - (li.dx * lj.dx + li.dy * lj.dy);

    dx = li.px - lj.px;
    dy = li.py - lj.py;
    DifInDist = sqrt (dx * dx + dy * dy) / 200.0;

    dx = li.mx - lj.mx;
    dy = li.my - lj.my;
    DifInMidPoints = sqrt (dx * dx + dy * dy) / 200.0;

    // Calc overall difference
    OverallDif = DifInSizes + DifInDirection + DifInDist + DifInMidPoints;
    //cerr << "DifInSizes: " << DifInSizes << endl;
    //cerr << "DifInDirection: " << DifInDirection << endl;
    //cerr << "DifInDist: " << DifInDist << endl;
    //cerr << "DifInMidPoints: " << DifInMidPoints << endl;
    //cerr << "OverallDif: " << OverallDif << endl;
    return exp (-OverallDif / sigma);
  }

  Matrix < double >&MakeProximityMatrix (LineParams * La, int nLa,
					 LineParams * Lb, int nLb,
					 double sigma)
  {
    Matrix < double >*G = new Matrix < double >(nLa, nLb);
    register int i, j;
    LineParams li, lj;
    double C;

    for (i = 0; i < nLa; i++)
      for (j = 0; j < nLb; j++)
	{
	  li = La[i];
	  lj = Lb[j];

	  // Calc correlation
	  //G->data[i][j] = 1 - CalcProximity( li, lj, sigma );
	  C = CalcProximity (li, lj, sigma);
	  //if (C < 0.5) C = 0;
	  G->data[i][j] = C;
	}
    return *G;
  }

  // Uses the data already stored in LineMatches instead of La and nLa, this function is only used during line tracking
  Matrix < double >&MakeProximityMatrix (LineParams * Lb, int nLb,
					 double sigma)
  {
    Matrix < double >*G = new Matrix < double >(nLineMatches, nLb);
    register int i, j;
    LineParams li, lj;

    for (i = 0; i < nLineMatches; i++)
      for (j = 0; j < nLb; j++)
	{
	  li = LineMatches[i].Current;
	  if (li.Size == -1)	// This line's correspondence is dead, don't go any further...
	    G->data[i][j] = INFINITE_PROXIMITY;
	  else
	    {
	      lj = Lb[j];

	      // Calc correlation
	      G->data[i][j] = CalcProximity (li, lj, sigma);
	    }
	}
    return *G;
  }

  int MatchLinesWMatrix (LineParams * La, int nLa, LineParams * Lb, int nLb,
			 double sigma)
  {
    // Calculate the proximity matrix
    Matrix < double >G = MakeProximityMatrix (La, nLa, Lb, nLb, sigma);

    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int m = G.getNumOfRows (), n = G.getNumOfCols ();
    nLineMatches = 0;
    for (register int i = 0; i < m; i++)
      for (register int j = 0; j < n; j++)
	{
	  // Is P[i][j] the greatest element in its row?
	  flag = true;
	  for (register int k = 0; k < n; k++)
	    if (G[i][k] > G[i][j])
	      {
		flag = false;
		break;
	      }
	  if (!flag)
	    continue;

	  // Is P[i][j] the greatest element in its column?
	  flag = true;
	  for (register int k = 0; k < m; k++)
	    if (G[k][j] > G[i][j])
	      {
		flag = false;
		break;
	      }
	  if (!flag)
	    continue;

	  // P[i][j] is the greatest element in its column and row, i <-> j correspond
	  if (G[i][j] > 0.5)
	    {
	      LineMatches[nLineMatches].First = La[i];
	      LineMatches[nLineMatches].Current = Lb[j];
	      nLineMatches++;
	    }

	  if (nLineMatches >= MAX_LINE_MATCHES)
	    return nLineMatches;

	}

    return nLineMatches;
  }

  // Returns the number of lines that could be tracked
  int TrackLinesWMatrix (LineParams * Lb, int nLb, double sigma)
  {
    // Calculate the proximity matrix   
    Matrix < double >G = MakeProximityMatrix (Lb, nLb, sigma);

    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int NumMatches = 0, m = G.getNumOfRows (), n = G.getNumOfCols ();
    for (register int i = 0; i < m; i++)
      {
	// Nulify the current match
	LineMatches[i].Current.Size = -1;
	for (register int j = 0; j < n; j++)
	  {
	    // Is P[i][j] the greatest element in its row?
	    flag = true;
	    for (register int k = 0; k < n; k++)
	      if (G[i][k] > G[i][j])
		{
		  flag = false;
		  break;
		}
	    if (!flag)
	      continue;

	    // Is P[i][j] the greatest element in its column?
	    flag = true;
	    for (register int k = 0; k < m; k++)
	      if (G[k][j] > G[i][j])
		{
		  flag = false;
		  break;
		}
	    if (!flag)
	      continue;

	    // P[i][j] is the greatest element in its column and row, i <-> j correspond
	    if (G[i][j] > 0.5)
	      {
		LineMatches[i].Current = Lb[j];
		NumMatches++;
	      }

	  }			// for j
      }				// for i

    return NumMatches;
  }

  // Same as MatchLinesWMatrix, but returns the correspondences in the array Matches[nLa]. If La[i] <-> Lb[j], then:
  // Matches[i] = j; If there's no correspondence for La[i] then Matches[i] = -1;
  int MatchLinesWMatrixIdx (LineParams * La, int nLa, LineParams * Lb,
			    int nLb, double sigma, int *Matches)
  {
    // Clear correspondences
    for (register int i = 0; i < nLa; i++)
      Matches[i] = -1;

    // Calculate the proximity matrix
    Matrix < double >G = MakeProximityMatrix (La, nLa, Lb, nLb, sigma);

    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int m = G.getNumOfRows (), n = G.getNumOfCols ();
    nLineMatches = 0;
    for (register int i = 0; i < m; i++)
      for (register int j = 0; j < n; j++)
	{
	  // Is P[i][j] the greatest element in its row?
	  flag = true;
	  for (register int k = 0; k < n; k++)
	    if (G[i][k] > G[i][j])
	      {
		flag = false;
		break;
	      }
	  if (!flag)
	    continue;

	  // Is P[i][j] the greatest element in its column?
	  flag = true;
	  for (register int k = 0; k < m; k++)
	    if (G[k][j] > G[i][j])
	      {
		flag = false;
		break;
	      }
	  if (!flag)
	    continue;

	  // P[i][j] is the greatest element in its column and row, i <-> j correspond
	  if (G[i][j] > 0.5)
	    {
	      Matches[i] = j;
	      nLineMatches++;
	    }

	  if (nLineMatches >= MAX_LINE_MATCHES)
	    return nLineMatches;

	}

    return nLineMatches;
  }

  int MatchLinesWMatrixIdx2 (LineParams * La, int nLa, LineParams * Lb,
			     int nLb, int *Matches, float distancia ) {
    short int contA, contB, *mat, *mat2;
    double dTheta,dRho;
    bool moM;
    Matrix < double > G(nLa,nLb);  

    mat=new short[nLa];
    mat2=new short[nLa + nLb];

    for (contA = 0; contA < nLa; contA++) {
      for (contB = 0; contB < nLb; contB++) {
	//dTheta = La[contA].theta - Lb[contB].theta;
	dTheta = diffTheta( La[contA].rTheta, Lb[contB].rTheta );
	dRho   = La[contA].rho   - Lb[contB].rho;
	G[contA][contB] = sqrt(dTheta*dTheta + dRho*dRho);
      }
    }

    //cError(G);

    for (contA = 0; contA < nLa; contA++) {
      dTheta=distancia; // dTheta usado como minimo.
      mat[contA] = -1;
      for (contB = 0; contB < nLb; contB++) {
	if ( dTheta > G[contA][contB] ){
	  dTheta = G[contA][contB];
	  mat[contA] = contB;
	}
      }
    }
    // vemos si hay alguna ambiguedad;
    for (contA = 0; contA < (nLa + nLb); contA++) {
      mat2[contA] = -1;
    }
 std::cerr << "A";
    for (contA = 0; contA < nLa; contA++) {
 std::cerr << " (" << contA << ", " << mat[contA] << ")";
      if (mat[contA] == -1) continue;
      if (mat2[ mat[contA] ] == -1) {
	mat2[ mat[contA] ] = contA;
      }
      else {  // Si hay ambigûedad
	// usamos temporalmente a dRho y a dTheta dependiendo el caso
	dRho    = fabs( diffTheta(La[contA].rTheta, Lb[ mat[contA] ].rTheta) );
	dTheta  = fabs( diffTheta(La[ mat2[ mat[contA] ] ].rTheta, Lb[ mat[contA] ].rTheta ) );
	//dRho   = fabs(La[contA].rho - Lb[ mat[contA] ].rho);
	//dTheta = fabs(La[ mat2[ mat[contA] ] ].rho - Lb[ mat[contA] ].rho);
	// Vemos cual es realmente la linea, la que tenga menor diferencia con "La"
	if ( fabs(dRho) < fabs(dTheta) ) {
	  mat[ mat2[ mat[contA] ] ] = -1;
	  mat2[ mat[contA] ] = contA;
	}
	else {
	  mat[contA] = -1;
	}

      }
    }
 std::cerr << "\nD";
     //1 2 3 4 cont     1 2 3 4 5 6 
     //3 2 1 3 val      3 2 1
    // Rectificación de lineas
    contB = nLineMatches;
    nLineMatches = 0;
    for (contA = 0; contA < nLa; contA++) {
 std::cerr << " (" << contA << ", " << mat[contA] << ")";
      moM=true; // valor de match[] o Match[]
      if ( Matches[contA] == -1 ) {
	if ( mat[contA] != -1 ) {
	  dTheta = fabs( diffTheta( La[contA].rTheta, Lb[ mat[contA] ].rTheta ) );
	  dRho = fabs(La[contA].rho - Lb[ mat[contA] ].rho);
	  // El usuario define estas variables en sus programas
	  //cError(dRho << "<" << errorRho << " *** " << dTheta << "<" << errorTheta);
	  if ((dRho < errorRho) && (dTheta < errorTheta)) {
	    Matches[contA] = mat[contA];
	    nLineMatches++;
	  }
	}
      }
      else {
	nLineMatches++;
	if ( mat[contA] != -1 ) {
	  if ( mat[contA] != Matches[contA] ) {
	    dTheta = fabs( diffTheta( La[contA].rTheta, Lb[ Matches[contA] ].rTheta ) );
	    // usamos temporalmente a dRho y a dTheta dependiendo el caso
	    dRho = fabs( diffTheta( La[contA].rTheta, Lb[ mat[contA] ].rTheta ) );
	    //std::cerr << dTheta << ", " << dRho << "-- ";
	    if ( dTheta > dRho )
	      moM=false;
	    dTheta = fabs(La[contA].rho - Lb[ Matches[contA] ].rho);
	    dRho = fabs(La[contA].rho - Lb[ mat[contA] ].rho);
	    //cError(dTheta << ", " << dRho);
	    if ( dTheta > dRho ) {
	      if (!moM)
	        Matches[contA] = mat[contA];
	    }
	  }
	}  // if ( mat[contA] != -1 )
      }
    }
 std::cerr << "\n";

    delete []mat;
    delete []mat2;
    return nLineMatches;
  }

  // *************** Image-specific functions *************** //

  double CalcProximity2D (smart < TDib > img1, LineParams li,
			  smart < TDib > img2, LineParams lj, double sigma,
			  int Window)
  {
    double DifInSizes = 0, DifInDirection = 0, DifInDist = 0, DifInMidPoints =
      0, OverallDif = 0, DifInCorr1 = 0, DifInCorr2 = 0;
    double dx, dy, WSize = 2 * Window * Window;

    // First, enforce the epipolar constraints
    dx = li.mx - lj.mx;
    dy = fabs (li.my - lj.my);
    if (dx < 0 || dy > 4)
      //DifInMidPoints = sqrt(dx*dx + dy*dy) / 50.0;
      DifInMidPoints = 100;	// Disable match, either disparity is wrong
    else
      //DifInMidPoints = (dx + dy) / 100.0;
      DifInMidPoints = fabs (dx) / 200.0 + dy / 35.0;
    //DifInMidPoints = dy / 35.0;

    if (DifInMidPoints < 100)
      {
	//DifInSizes = fabs(li.Size - lj.Size) / 80.0;
	DifInSizes = fabs (1 - lj.Size / li.Size) / 1.5;	// * 4
	//DifInDirection = 1 - (li.dx*lj.dx + li.dy*lj.dy);
	DifInDirection = (1 - (li.dx * lj.dx + li.dy * lj.dy)) / 10.0;

	//cerr << "Midpoint1: (" << li.mx << ", " << li.my << ")" << endl;
	//cerr << "Midpoint2: (" << lj.mx << ", " << lj.my << ")" << endl;

	// Correlation of both endpoints 
	//double ratio,disp1,disp2;
	double dx1 = li.c1.x - lj.c1.x;
	double dy1 = li.c1.y - lj.c1.y;
	double Dist1 = sqrt (dx1 * dx1 + dy1 * dy1);
	double dx2 = li.c1.x - lj.c2.x;
	double dy2 = li.c1.y - lj.c2.y;
	double Dist2 = sqrt (dx2 * dx2 + dy2 * dy2);
	if (Dist1 < Dist2)
	  {
	    //disp1 = li.c1.x - lj.c1.x;
	    //disp2 = li.c2.x - lj.c2.x; 
	    //ratio = disp1 / disp2;
	    //if (ratio < 0.65 || ratio > 1.3) return -100;

	    DifInCorr1 = SumOfSquaredDif (img1, li.c1,
					  img2, lj.c1, Window) / WSize;
	    DifInCorr2 = SumOfSquaredDif (img1, li.c2,
					  img2, lj.c2, Window) / WSize;
	  }
	else
	  {
	    //disp1 = li.c1.x - lj.c2.x;
	    //disp2 = li.c2.x - lj.c1.x;
	    //ratio = disp1 / disp2;
	    //if (ratio < 0.65 || ratio > 1.3) return -100;

	    DifInCorr1 = SumOfSquaredDif (img1, li.c1,
					  img2, lj.c2, Window) / WSize;
	    DifInCorr2 = SumOfSquaredDif (img1, li.c2,
					  img2, lj.c1, Window) / WSize;
	  }
	//DifInCorr1 = DifInCorr2 = 0;
      }

    // Calc overall difference
    OverallDif =
      DifInSizes + DifInDirection + DifInDist + DifInMidPoints + DifInCorr1 +
      DifInCorr2;
    //cerr << "DifInSizes: " << DifInSizes << endl;
    //cerr << "DifInDirection: " << DifInDirection << endl;
    //cerr << "DifInDist: " << DifInDist << endl;
    //cerr << "DifInMidPoints: " << DifInMidPoints << endl;
    //cerr << "DifInCorr1: " << DifInCorr1 << endl;
    //cerr << "DifInCorr2: " << DifInCorr2 << endl;
    //cerr << "OverallDif: " << OverallDif << endl;
    return exp (-OverallDif / sigma);
  }

  Matrix < double >&MakeProximityMatrix (smart < TDib > img1, LineParams * La,
					 int nLa, smart < TDib > img2,
					 LineParams * Lb, int nLb,
					 double sigma, int Window)
  {
    Matrix < double >*G = new Matrix < double >(nLa, nLb);
    register int i, j;
    LineParams li, lj;
    double C;

    for (i = 0; i < nLa; i++)
      for (j = 0; j < nLb; j++)
	{
	  li = La[i];
	  lj = Lb[j];

	  // Calc correlation
	  //G->data[i][j] = 1 - CalcProximity( li, lj, sigma );
	  C = CalcProximity2D (img1, li, img2, lj, sigma, Window);
	  //if (C < 0.5) C = 0;
	  G->data[i][j] = C;
	}
    return *G;
  }

  int MatchLines (smart < TDib > img1, LineParams * La, int nLa,
		  smart < TDib > img2, LineParams * Lb, int nLb,
		  double sigma, int Window = 5)
  {
    // Calculate the proximity matrix   
    Matrix < double >G =
      MakeProximityMatrix (img1, La, nLa, img2, Lb, nLb, sigma, Window);

    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int m = G.getNumOfRows (), n = G.getNumOfCols ();
    nLineMatches = 0;
    for (register int i = 0; i < m; i++)
      for (register int j = 0; j < n; j++)
	{
	  // Is P[i][j] the greatest element in its row?
	  flag = true;
	  for (register int k = 0; k < n; k++)
	    if (G[i][k] > G[i][j])
	      {
		flag = false;
		break;
	      }
	  if (!flag)
	    continue;

	  // Is P[i][j] the greatest element in its column?
	  flag = true;
	  for (register int k = 0; k < m; k++)
	    if (G[k][j] > G[i][j])
	      {
		flag = false;
		break;
	      }
	  if (!flag)
	    continue;

	  // P[i][j] is the greatest element in its column and row, i <-> j correspond
	  if (G[i][j] > 0.5)
	    {
	      LineMatches[nLineMatches].First = La[i];
	      LineMatches[nLineMatches].Current = Lb[j];
	      nLineMatches++;
	    }

	  if (nLineMatches >= MAX_LINE_MATCHES)
	    return nLineMatches;

	}

    return nLineMatches;
  }

  double CalcEpipolarProximity (smart < TDib > img1, LineParams L1,
				smart < TDib > img2, LineParams L2, int W,
				double sigma, double steps)
  {
    double DifInCorr = 0, OverallDif;
    //double difx = L1.mx - L2.mx;
    //double dify = L1.my - L2.my;
    //double WSize = 4*W*W;
    double WSize = W;

    double DifInDirection = (1 - (L1.dx * L2.dx + L1.dy * L2.dy)) / 7.0;

    //if (difx < 0 || difx > 40) return -100;

    // Measure correlation
    //DifInCorr = 1 - Correlation(img1,img2, c1,c2, W);
    //DifInCorr = CalcIntensityDif(img1, c1, img2, c2, W);
    //DifInCorr = 1 - CalcIntensityDot( img1, c1, img2, c2, W );

    // Take some points on the left line and find their corresponding points on the right line
    if (L1.c1.y > L1.c2.y || L2.c1.y > L2.c2.y)
      std::cerr << "Incorrect y coords on line!" << std::endl;
    Corner c1 = L1.c1, c2;
    if (c1.y < L2.c1.y)
      c1.y = L2.c1.y;

    double yDown = L1.c2.y;
    if (L2.c2.y < yDown)
      yDown = L2.c2.y;
    double incr = (yDown - c1.y) / steps;	//, C;
    while (c1.y < yDown)
      {
	c2.y = c1.y;
	c1.x = (-L1.c - L1.b * c1.y) / L1.a;
	c2.x = (-L2.c - L2.b * c1.y) / L2.a;
	//cerr << "c1.x: " << c1.x << ", c2.x: " << c2.x << endl;      

	DifInCorr += SumOfSquaredDif (img1, c1, img2, c2, W) / WSize;
	//C = Correlation( img1, img2, c1, c2, W );
	//cerr << "C: " << C << endl;
	//DifInCorr += C;
	c1.y += incr;
      }
    //DifInCorr /= steps; // This works fine for closeup things
    DifInCorr /= 1.5;		// This works fine with clustered scenes    
    //DifInCorr /= steps;
    //DifInCorr = 1 - DifInCorr;
    //cerr << "DifInCorr: " << DifInCorr << endl;

    // Calc overall difference
    OverallDif = DifInCorr + DifInDirection;
    //cerr << "OveralDif: " << OverallDif << ", Proximity: " << exp( -OverallDif / sigma ) << endl << endl;
    return exp (-OverallDif / sigma);
  }

  int EpipolarLineMatch (smart < TDib > img1, LineParams * La, int nLa,
			 smart < TDib > img2, LineParams * Lb, int nLb,
			 int W, double sigma, double threshold, double steps)
  {
    LineParams L1, L2;
    double Prox, MaxProx;
    int MaxJ;
    int /*UpperCount = 3, */ Count = -1;

    int *PreMatchIdx = new int[nLb];
    double *PreMatchProx = new double[nLb];
    for (register int r = 0; r < nLb; r++)
      {
	PreMatchIdx[r] = -1;
	PreMatchProx[r] = -1;
      }

    for (register int i = 0; i < nLa; i++)
      {
	Count++;

	L1 = La[i];
	MaxProx = 0;
	MaxJ = -1;
	for (register int j = 0; j < nLb; j++)
	  {
	    L2 = Lb[j];

	    //if (Count < UpperCount)
	    //  cerr << "\nChecking " << i << " against " << j << endl;

	    // Check if the line is within the epipolar beam
	    if (L1.mx > L2.mx && fabs (L2.my - L1.my) < 3.5 &&
		L1.c1.x > L2.c1.x && L1.c2.x > L2.c2.x)
	      {

		Prox =
		  CalcEpipolarProximity (img1, L1, img2, L2, W, sigma, steps);

		//if (Count < UpperCount)
		//  cerr << "Lines meet epipolar criteria, proximity: " << Prox << endl;

		if (Prox > MaxProx)
		  {
		    //if (Count < UpperCount)
		    //  cerr << "New best current match" << endl;
		    MaxProx = Prox;
		    MaxJ = j;
		  }
	      }
	  }			// for j

	// Check if a good match was found for the current c1        
	if (MaxJ >= 0 && MaxProx > threshold)
	  {
	    // Putative match corners1[i] <-> corners2[MaxJ]
	    // Check against previous matches with this corner
	    // This has the same effect as making a full nc1 x nc2 matrix and selecting the greatest element in its row-column
	    if (PreMatchProx[MaxJ] < MaxProx)
	      {
		PreMatchIdx[MaxJ] = i;
		PreMatchProx[MaxJ] = MaxProx;
	      }
	  }
      }				// for i

    // Collect the matches
    nLineMatches = 0;
    for (register int i, j = 0; j < nLb; j++)
      {
	i = PreMatchIdx[j];
	if (i >= 0)
	  {
	    //cerr << "Adding MATCH" << endl;
	    LineMatches[nLineMatches].First = La[i];
	    LineMatches[nLineMatches].Current = Lb[j];
	    nLineMatches++;
	  }
	if (nLineMatches >= MAX_LINE_MATCHES)
	  break;
      }

    delete[]PreMatchProx;
    delete[]PreMatchIdx;
    return nLineMatches;
  }

  /***************************************************************/
  double diffTheta(double t1, double t2, float grados) {
    double ma,mi,di;
    ma = (t1 > t2)?t1:t2;
    mi = (t1 < t2)?t1:t2;
    di=t1-t2;
    if ( (ma + grados*UNGRADO) > 2*M_PI ) {
      if ( (mi - grados*UNGRADO) < 0.0 ) {
        if ( ma == t1 ){
	  di-=2*M_PI;
	}
	else {
	  di+=2*M_PI;
	}
      }
    }
    return di;
  }

};	// namespace

std::ostream& operator<<(std::ostream& out, Match::LineParams lp){
  out << "{" << lp.c1 << ", " << lp.c2 << "}\n";
  out << "Size= " << lp.Size;
  out << "\t(" << lp.a << ", " << lp.b << ", " << lp.c << ")   ";
  out << "px= " << lp.px << ", py= " << lp.py << std::endl;
  out << "rThetha= " << lp.rTheta << " Thetha= " << lp.theta << ", Rho= " << lp.rho << std::endl;
  return out;
}


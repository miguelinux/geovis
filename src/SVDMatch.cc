#include "SVDMatch.h"
#include "Svd2.h"

namespace SVDMatch {

  int nTrackMatches, nTrackCorners;
  MatchPair TrackMatches[MAX_CORNER_TRACK];
  Corner TrackCorners[MAX_CORNER_TRACK];
  smart<TDib> TrackImg;
	
  // Calculates the normalized correlation between images at the given corners
  // INPUT:
  // img1, img2: the images
  // c1, c2: the corners at each image
  // W: half the size of the (W+W)x(W+W) window for correlation
  double Correlation(smart<TDib> img1, smart<TDib> img2, Corner c1, Corner c2, int W) {
    //TDib::TPixels pix1 = img1->get_pixels();
    //TDib::TPixels pix2 = img2->get_pixels();
    register int i,j;
    int x1 = (int )c1.x, y1 = (int )c1.y;
    int x2 = (int )c2.x, y2 = (int )c2.y;
    int WSize = 2*W + 1;
    double sum1,sum2, dif, Ab, Bb, col1,col2; // sigmaA, sigmaB, 
    WSize = WSize*WSize;
    
    // Calculate Ab and Bb (means)
    sum1 = 0; sum2 = 0;
    for (j = -W; j <= W; j++)
      for (i = -W; i <= W; i++) {
        //sum1 += pix1[y1+j][x1+i].red;
        sum1 += (img1->GetPixel(x1+i, y1+j)).red / 255.0;
        //sum2 += pix2[y2+j][x2+i].red;
        sum2 += (img2->GetPixel(x2+i, y2+j)).red / 255.0;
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
      for (j = -W; j <= W; j++) {
        //sum1 += (pix1[y1+j][x1+i].red - Ab)*(pix2[y2+j][x2+i].red - Bb);
        //sum1 += ( (img1->GetPixel(x1+i, y1+j)).red - Ab) * 
        //	    ( (img2->GetPixel(x2+i, y2+j)).red - Bb);
        col1 = (img1->GetPixel(x1+i, y1+j)).red / 255.0;
        col2 = (img2->GetPixel(x2+i, y2+j)).red / 255.0;
        dif = (col1 - Ab) - (col2 - Bb);
        sum1 += dif*dif;
      }
    //return sum1 / (WSize*WSize * sigmaA * sigmaB);  
    return 1 - sum1;
  }
  
  // Implements the sum of squared differences
  double SumOfSquaredDif(smart<TDib> img1, Corner c1, smart<TDib> img2, Corner c2, int W) {
    int x1 = (int )c1.x, y1 = (int )c1.y;
    int x2 = (int )c2.x, y2 = (int )c2.y;
    double RIi, RIj, I, Sum = 0;
    register int i,j;
    for (i = -W; i <= W; i++)
      for (j = -W; j <= W; j++) {
        RIi = (img1->GetPixel(x1+i, y1+j)).red / 255.0;
        RIj = (img2->GetPixel(x2+i, y2+j)).red / 255.0;
        I = RIi - RIj;
        Sum += I*I;
      } 
    return Sum; // / (4*W*W);
  }

  
  double CalcIntensityDif(smart<TDib> img1, Corner c1, smart<TDib> img2, Corner c2, int W) {
    int x1 = (int )c1.x, y1 = (int )c1.y;
    int x2 = (int )c2.x, y2 = (int )c2.y;
    //double RI1 = (img1->GetPixel(x1, y1)).red;
    //double RI2 = (img2->GetPixel(x2, y2)).red;
    double I1, I2, Dif = 0;
    register int i, j;
    
    // Calc the median of the windows
    double M1 = 0, M2 = 0;
    int count = 0;    
    for (i = -W; i <= W; i++)
      for (j = -W; j <= W; j++) {
        M1 += (img1->GetPixel(x1+i,y1+j)).red;
        M2 += (img2->GetPixel(x2+i,y2+j)).red;
        count++;
      }
    M1 /= count; M2 /= count;
    
    for (i = -W; i <= W; i++)
      for (j = -W; j <= W; j++) {
        I1 = ((img1->GetPixel(x1+i,y1+j)).red - M1) / 255.0;
        I2 = ((img2->GetPixel(x2+i,y2+j)).red - M2) / 255.0;
        Dif += fabs( I1 - I2 );
      }
    return Dif / count;
    //return Dif;
  }
  
  double CalcIntensityDot(smart<TDib> img1, Corner c1, smart<TDib> img2, Corner c2, int W) {
    double Sum1 = 0, Sum2 = 0, Sum3 = 0;
    double R1, R2;
    int x1 = (int )c1.x, y1 = (int )c1.y;
    int x2 = (int )c2.x, y2 = (int )c2.y;
    register int i,j;
    
    for (i = -W; i <= W; i++)
      for (j = -W; j <= W; j++) {
        R1 = (img1->GetPixel(x1+i, y1+j)).red;
        R2 = (img2->GetPixel(x2+i, y2+j)).red;
        // U.U
        Sum1 += R1*R1;
        // V.V
        Sum2 += R2*R2;
        // U.V
        Sum3 += R1*R2;
      }
    return (Sum3*Sum3) / (Sum1*Sum2);
  }
  
  double CalcProximity(smart<TDib> img1, Corner c1, smart<TDib> img2, Corner c2, int W, double sigma) {
    double DifInCorr = 0, DifInDist = 0, OverallDif;
    double difx = c1.x - c2.x;
    double dify = c1.y - c2.y;
    
    // Measure distance
    DifInDist = sqrt(difx*difx + dify*dify) / 100.0;
    
    // Measure correlation
    //DifInCorr = 1 - Correlation(img1,img2, c1,c2, W);
    //DifInCorr = CalcIntensityDif(img1, c1, img2, c2, W);
    //DifInCorr = 1 - CalcIntensityDot( img1, c1, img2, c2, W );
    DifInCorr = SumOfSquaredDif( img1, c1, img2, c2, W );

    //std::cerr << "Dif in Correlation: " << DifInCorr << std::endl;
    //std::cerr << "Dif in Distance: " << DifInDist << std::endl;

    // Calc overall difference
	OverallDif = DifInCorr + DifInDist; 
	//std::cerr << "Overall difference: " << OverallDif << std::endl;
	//std::cerr << "Proximity: " << exp( -OverallDif / sigma ) << std::endl;
	return exp( -OverallDif / sigma );
  }
  
  double CalcEpipolarProximity(smart<TDib> img1, Corner c1, smart<TDib> img2, Corner c2, int W, double sigma) {
    double DifInCorr = 0, /*DifInDist = 0,*/ OverallDif;
    double difx = c1.x - c2.x;
    //double dify = c1.y - c2.y;
    //double WSize = 4*W*W;
    double WSize = 2*W;
    
    if (difx < 0 || difx > 40) return -100;
    //dify = fabs(dify);    
    // Measure distance
    //DifInDist = sqrt(difx*difx + dify*dify) / 100.0;
    //DifInDist = fabs(difx) / 200.0 + dify / 35.0;
    
    // Measure correlation
    //DifInCorr = 1 - Correlation(img1,img2, c1,c2, W);
    //DifInCorr = CalcIntensityDif(img1, c1, img2, c2, W);
    //DifInCorr = 1 - CalcIntensityDot( img1, c1, img2, c2, W );
    DifInCorr = SumOfSquaredDif( img1, c1, img2, c2, W ) / WSize;
    //DifInCorr = 0;

    //std::cerr << "Dif in Correlation: " << DifInCorr << std::endl;
    //std::cerr << "Dif in Distance: " << DifInDist << std::endl;

    // Calc overall difference
	//OverallDif = DifInCorr + DifInDist; 
	OverallDif = DifInCorr; 
	//std::cerr << "Overall difference: " << OverallDif << std::endl;
	//std::cerr << "Proximity: " << exp( -OverallDif / sigma ) << std::endl;
	return exp( -OverallDif / sigma );
  }
  
  Matrix<double> &MakeProximityMatrix(smart<TDib> img1, Corner *corners1, int nc1,
   								   smart<TDib> img2, Corner *corners2, int nc2, double sigma, double SearchWindow = 320.0) {
    Matrix<double> *G = new Matrix<double>(nc1, nc2);  
    //double konst = 2.0 * sigma*sigma;
    register int i,j;
    Corner ci, cj;  
    
    for (i = 0; i < nc1; i++)
      for (j = 0; j < nc2; j++) {
        ci = corners1[i];
        cj = corners2[j];
        
        if (fabs(ci.x - cj.x) > SearchWindow || 
            fabs(ci.y - cj.y) > SearchWindow) 
          G->data[i][j] = INFINITE_PROXIMITY;
        else
          G->data[i][j] = CalcProximity( img1, ci, img2, cj, 5, sigma );
      }
    return *G;  
  }
  
  /*
  Matrix<double> &MakeProximityMatrix(Corner *corners1, int nc1,
  								    Corner *corners2, int nc2, double sigma) {
    Matrix<double> *G = new Matrix<double>(nc1, nc2);
    double rij, difx,dify;
    double konst = 2.0 * sigma*sigma;
    register int i,j;
    Corner ci, cj;
    
    for (i = 0; i < nc1; i++)
      for (j = 0; j < nc2; j++) {
        ci = corners1[i];
        cj = corners2[j];
    
        difx = ci.x - cj.x;
        dify = ci.y - cj.y;
        rij = difx*difx + dify*dify;
        
        G->data[i][j] = exp(-rij / konst);
        //G->data[j][i] = G->data[i][j];
      }
    return *G;
  }
  */
  
  int MatchCornersWMatrix(smart<TDib> img1, Corner *corners1, int nc1, 
  						smart<TDib> img2, Corner *corners2, int nc2,
       	   		    MatchPair *matches, int MaxMatches, double sigma, double threshold, double SearchWindow) {
    // Calculate the proximity matrix   
    Matrix<double> G = MakeProximityMatrix(img1, corners1, nc1, img2, corners2, nc2, sigma, SearchWindow);
    //std::cerr << "G:\n" << G << std::endl;
        
    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int NumMatches = 0, m = G.getNumOfRows(), n = G.getNumOfCols();
    for (register int i = 0; i < m; i++) 
      for (register int j = 0; j < n; j++) {
        // Is P[i][j] the greatest element in its row?
        flag = true;
        for (register int k = 0; k < n; k++)
          if (G[i][k] > G[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // Is P[i][j] the greatest element in its column?
        flag = true;
        for (register int k = 0; k < m; k++)
          if (G[k][j] > G[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // P[i][j] is the greatest element in its column and row, i <-> j correspond
        if (G[i][j] > threshold) {
          matches[NumMatches].Corner1 = i;
          matches[NumMatches].Corner2 = j;
          NumMatches++;        
        }

        // Stop if necessary
        if (NumMatches >= MaxMatches) {
          // Copy the corners for the next tracking
          register int k;
          for (k = 0; k < nc2; k++) 
            TrackCorners[k] = corners2[k];
          nTrackCorners = nc2;    
          // Copy the matches array
          for (k = 0; k < NumMatches; k++)
            TrackMatches[k] = matches[k];
          nTrackMatches = NumMatches;
          // Copy the image
          TrackImg = new TDib( img2->get_width(), img2->get_height() );
          TrackImg->copy_from( img2 );

          return NumMatches;
        }
      }
    
    // Copy the corners for the next tracking
    register int k;
    for (k = 0; k < nc2; k++) 
      TrackCorners[k] = corners2[k];
    nTrackCorners = nc2;    
    // Copy the matches array
    for (k = 0; k < NumMatches; k++)
      TrackMatches[k] = matches[k];
    nTrackMatches = NumMatches;
    // Copy the image
    TrackImg = new TDib( img2->get_width(), img2->get_height() );
    TrackImg->copy_from( img2 );
      
    return NumMatches;
  }

  int TrackCornersWMatrix(smart<TDib> img2, Corner *corners2, int nc2,
       	   		    MatchPair *matches, int MaxMatches, double sigma, double threshold, double SearchWindow) {
    // Calculate the proximity matrix   
    Matrix<double> G = MakeProximityMatrix(TrackImg, TrackCorners, nTrackCorners, img2, corners2, nc2, sigma, SearchWindow);
        
    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int NumMatches = 0, m = G.getNumOfRows(), n = G.getNumOfCols();
    int Corner2;
    for (register int i = 0; i < m; i++) 
      for (register int j = 0; j < n; j++) {
        // Is P[i][j] the greatest element in its row?
        flag = true;
        for (register int k = 0; k < n; k++)
          if (G[i][k] > G[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // Is P[i][j] the greatest element in its column?
        flag = true;
        for (register int k = 0; k < m; k++)
          if (G[k][j] > G[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // P[i][j] is the greatest element in its column and row, i <-> j correspond
        if (G[i][j] > threshold) {
          matches[NumMatches].Corner1 = i;
          matches[NumMatches].Corner2 = j;
          NumMatches++;        
        }

        // Stop if necessary
        if (NumMatches >= MaxMatches) {
          // Copy the corners for the next tracking
          register int k;
          for (k = 0; k < nc2; k++) 
            TrackCorners[k] = corners2[k];
          nTrackCorners = nc2;    
          // Copy the image
          TrackImg = new TDib( img2->get_width(), img2->get_height() );
          TrackImg->copy_from( img2 );
          // Update the matches array          
          for (k = 0; k < nTrackMatches; k++) {
            Corner2 = TrackMatches[k].Corner2;
            TrackMatches[k].Corner2 = -1; // Erase correspondence by default
            for (register int j = 0; j < NumMatches; j++) 
              if (Corner2 == matches[j].Corner1) {
                //std::cerr << PrevMatches[i].Corner1 << " <-> " << Corner2 << " <-> " << matches[j].Corner2 << std::endl;
                TrackMatches[k].Corner2 = matches[j].Corner2;
                break;
              }
          }

          return NumMatches;
        }
      }
    
    // Copy the corners for the next tracking
    register int k;
    for (k = 0; k < nc2; k++) 
      TrackCorners[k] = corners2[k];
    nTrackCorners = nc2;    
    // Copy the image
    TrackImg = new TDib( img2->get_width(), img2->get_height() );
    TrackImg->copy_from( img2 );
    // Update the matches array
    for (k = 0; k < nTrackMatches; k++) {
      Corner2 = TrackMatches[k].Corner2;
      TrackMatches[k].Corner2 = -1; // Erase correspondence by default
      for (register int j = 0; j < NumMatches; j++) 
        if (Corner2 == matches[j].Corner1) {
          //std::cerr << PrevMatches[i].Corner1 << " <-> " << Corner2 << " <-> " << matches[j].Corner2 << std::endl;
          TrackMatches[k].Corner2 = matches[j].Corner2;
          break;
        }
    }
      
    return NumMatches;
  }

  int Match(smart<TDib> img1, Corner *corners1, int nc1,
  		  smart<TDib> img2, Corner *corners2, int nc2, double sigma,
  		  MatchPair *matches, int MaxMatches) {
    // Calculate the proximity matrix   
    Matrix<double> G = MakeProximityMatrix(img1, corners1, nc1, 
    									   img2, corners2, nc2, sigma);    
    
    int m = nc1, n = nc2;
    Matrix<double> T;
    if (m < n) 
      // G is a nc1 X nc2 matrix, and nc1 must be >= nc2 to calculate the SVD, if this is not the case, then we must
      // pad G with extra rows and columns
      T = Matrix<double>(n,n);
    else
      T = Matrix<double>(m,n);    
    
    for (register int i = 0; i < m; i++)
      for (register int j = 0; j < n; j++)
        T[i][j] = G[i][j];
            
    // Calculate the SVD of G = TDU'    
    Matrix<double> D(n,n), U(n,n);
    std::cerr << "Calculating SVD" << std::endl;    
    //SVDcmp(T, D, U);
    Matrix<double> A(T);
    SVD(A, T, D, U);
    //std::cerr << "Replacing diagonals" << std::endl;
    // Replace every diagonal element with a 1
    for (register int i = 0; i < n; i++) {
      //  D[i][0] = 0; D[i][i] = 1;
      D[i][i] = 1;
    }
    //std::cerr << "Computing the product P = TEU'" << std::endl;
    // Compute the product P = TEU'
    Matrix<double> P = T * D * U.T();
    
    //std::cerr << "Extracting correspondences" << std::endl;
    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int NumMatches = 0;
    for (register int i = 0; i < m; i++) 
      for (register int j = 0; j < n; j++) {
        // Is P[i][j] the greatest element in its row?
        flag = true;
        for (register int k = 0; k < n; k++)
          if (P[i][k] > P[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // Is P[i][j] the greatest element in its column?
        flag = true;
        for (register int k = 0; k < m; k++)
          if (P[k][j] > P[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // P[i][j] is the greatest element in its column and row, i <-> j correspond
        matches[NumMatches].Corner1 = i;
        matches[NumMatches].Corner2 = j;
        NumMatches++;        
        //std::cerr << "NumMatches: " << NumMatches << std::endl;
        //if (NumMatches >= MaxMatches) break;
        if (NumMatches >= MaxMatches) return NumMatches;
      }
      
    return NumMatches;
  }
  
  /*
  int Match(Corner *corners1, int nc1,
  		  Corner *corners2, int nc2, double sigma,
  		  MatchPair *matches, int MaxMatches) {
    // Calculate the proximity matrix   
    Matrix<double> G = MakeProximityMatrix(corners1, nc1, 
    									   corners2, nc2, sigma);    
    
    int m = nc1, n = nc2;
    Matrix<double> T;
    if (m < n) 
      // G is a nc1 X nc2 matrix, and nc1 must be >= nc2 to calculate the SVD, if this is not the case, then we must
      // pad G with extra rows and columns
      T = Matrix<double>(n,n);
    else
      T = Matrix<double>(m,n);    
    
    for (register int i = 0; i < m; i++)
      for (register int j = 0; j < n; j++)
        T[i][j] = G[i][j];
            
    // Calculate the SVD of G = TDU'    
    Matrix<double> D(n,n), U(n,n);
    std::cerr << "Calculating SVD" << std::endl;    
    //SVDcmp(T, D, U);
    Matrix<double> A(T);
    SVD(A, T, D, U);
    //std::cerr << "Replacing diagonals" << std::endl;
    // Replace every diagonal element with a 1
    for (register int i = 0; i < n; i++) {
      //  D[i][0] = 0; D[i][i] = 1;
      D[i][i] = 1;
    }
    //std::cerr << "Computing the product P = TEU'" << std::endl;
    // Compute the product P = TEU'
    Matrix<double> P = T * D * U.T();
    
    //std::cerr << "Extracting correspondences" << std::endl;
    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int NumMatches = 0;
    for (register int i = 0; i < m; i++) 
      for (register int j = 0; j < n; j++) {
        // Is P[i][j] the greatest element in its row?
        flag = true;
        for (register int k = 0; k < n; k++)
          if (P[i][k] > P[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // Is P[i][j] the greatest element in its column?
        flag = true;
        for (register int k = 0; k < m; k++)
          if (P[k][j] > P[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // P[i][j] is the greatest element in its column and row, i <-> j correspond
        matches[NumMatches].Corner1 = i;
        matches[NumMatches].Corner2 = j;
        NumMatches++;        
        //std::cerr << "NumMatches: " << NumMatches << std::endl;
        //if (NumMatches >= MaxMatches) break;
        if (NumMatches >= MaxMatches) return NumMatches;
      }
      
    return NumMatches;
  }
  */
  
  int EpipolarMatch(smart<TDib> img1, Corner *corners1, int nc1, 
    				smart<TDib> img2, Corner *corners2, int nc2,
        		    MatchPair *matches, int MaxMatches, int W, double sigma, double threshold) {
    Corner c1,c2;
    double Prox, MaxProx;
    int MaxJ, NumMatches;
    
    int *PreMatchIdx = new int[nc2];
    double *PreMatchProx = new double[nc2];
    for (register int r = 0; r < nc2; r++) {
      PreMatchIdx[r] = -1;
      PreMatchProx[r] = -1;
    }
    
    for (register int i = 0; i < nc1; i++) {
      c1 = corners1[i];
      MaxProx = 0; MaxJ = -1;
      for (register int j = 0; j < nc2; j++) {
        c2 = corners2[j];
        // Check if the corner is within the epipolar beam
        if (c1.x > c2.x && fabs(c2.y - c1.y) < 3.5) {
          Prox = CalcEpipolarProximity( img1, c1, img2, c2, W, sigma );
          if (Prox > MaxProx) {
            MaxProx = Prox; MaxJ = j;
          }
        }
      } // for j
        
      // Check if a good match was found for the current c1
      if (MaxJ > 0 && MaxProx > threshold) {
        // Putative match corners1[i] <-> corners2[MaxJ]
        // Check against previous matches with this corner
        // This has the same effect as making a full nc1 x nc2 matrix and selecting the greatest element in its row-column
        if (PreMatchProx[MaxJ] < MaxProx) {
          PreMatchIdx[MaxJ] = i;
          PreMatchProx[MaxJ] = MaxProx;
        }    
      }
    } // for i
    
    // Collect the matches
    NumMatches = 0;
    for (register int i,j = 0; j < nc2; j++) {
      i = PreMatchIdx[j];
      if (i >= 0) {
        matches[NumMatches].Corner1 = i; 
        matches[NumMatches].Corner2 = j;
        NumMatches++;
      }
      if (NumMatches >= MaxMatches) break;
    }
    
    delete []PreMatchProx;
    delete []PreMatchIdx;
    return NumMatches;
  }  

  // Makes a match and starts tracking...  
  int LocalMatch(smart<TDib> img1, Corner *corners1, int nc1, 
    			 smart<TDib> img2, Corner *corners2, int nc2,
         	    MatchPair *matches, int MaxMatches, int W, double sigma, double threshold) {
    Corner c1,c2;
    bool *Marked = new bool[nc2];
    double Prox, MaxProx;
    int MaxJ, NumMatches = 0;
    for (register int r = 0; r < nc2; r++) Marked[r] = false;
    
    for (int i = 0; i < nc1; i++) {
      c1 = corners1[i];
      MaxProx = 0; MaxJ = -1;
      for (int j = 0; j < nc2; j++) 
        if (!Marked[j]) {
          c2 = corners2[j];
          // The vertical window for the search is 5 pixels wide
          if (fabs(c2.y - c1.y) < 10 && fabs(c2.x - c1.x) < 10) {
            Prox = CalcProximity( img1, c1, img2, c2, W, sigma );
            if (Prox > MaxProx) {
              MaxProx = Prox; MaxJ = j;
            }
          }
        }
        
      // Check if a good match was found for the current c1
      if (MaxJ > 0 && MaxProx > threshold) {
        Marked[MaxJ] = true;
        matches[ NumMatches ].Corner1 = i;
        matches[ NumMatches ].Corner2 = MaxJ;
        NumMatches++;

	    // Stop if necessary
        if (NumMatches >= MaxMatches) { 
          // Copy the corners for the next tracking
          register int k;
          for (k = 0; k < nc2; k++) 
            TrackCorners[k] = corners2[k];
          nTrackCorners = nc2;    
          // Copy the matches array
          for (k = 0; k < NumMatches; k++)
            TrackMatches[k] = matches[k];
          nTrackMatches = NumMatches;
          // Copy the image
          TrackImg = new TDib( img2->get_width(), img2->get_height() );
          TrackImg->copy_from( img2 );
          
          delete []Marked;
          return NumMatches;
        }
        
      }
    }
    
    // Copy the corners for the next tracking
    register int k;
    for (k = 0; k < nc2; k++) 
      TrackCorners[k] = corners2[k];
    nTrackCorners = nc2;    
    // Copy the matches array
    for (k = 0; k < NumMatches; k++)
      TrackMatches[k] = matches[k];
    nTrackMatches = NumMatches;
    // Copy the image
    TrackImg = new TDib( img2->get_width(), img2->get_height() );
    TrackImg->copy_from( img2 );
    
    delete []Marked;
    return NumMatches;
  }
  
  // Tracks against the previous image and corners
  int LocalTrack(smart<TDib> img2, Corner *corners2, int nc2,
         	    MatchPair *matches, int MaxMatches, int W, double sigma, double threshold) {
    Corner c1,c2;
    int Corner2;
    bool *Marked = new bool[nc2];
    double Prox, MaxProx;
    int MaxJ, NumMatches = 0;
    for (register int r = 0; r < nc2; r++) Marked[r] = false;
    
    for (int i = 0; i < nTrackCorners; i++) {
      c1 = TrackCorners[i];
      MaxProx = 0; MaxJ = -1;
      for (int j = 0; j < nc2; j++) 
        if (!Marked[j]) {
          c2 = corners2[j];
          // The vertical window for the search is 5 pixels wide
          if (fabs(c2.y - c1.y) < 10 && fabs(c2.x - c1.x) < 10) {
            Prox = CalcProximity( TrackImg, c1, img2, c2, W, sigma );
            if (Prox > MaxProx) {
              MaxProx = Prox; MaxJ = j;
            }
          }
        }
        
      // Check if a good match was found for the current c1
      if (MaxJ > 0 && MaxProx > threshold) {
        Marked[MaxJ] = true;
        matches[ NumMatches ].Corner1 = i;
        matches[ NumMatches ].Corner2 = MaxJ;
        NumMatches++;

	    // Stop if necessary
        if (NumMatches >= MaxMatches) { 
          // Copy the corners for the next tracking
          register int k;
          for (k = 0; k < nc2; k++) 
            TrackCorners[k] = corners2[k];
          nTrackCorners = nc2;    
          // Copy the image
          TrackImg = new TDib( img2->get_width(), img2->get_height() );
          TrackImg->copy_from( img2 );
          // Update the matches array
          for (k = 0; k < nTrackMatches; k++) {
            Corner2 = TrackMatches[k].Corner2;
            TrackMatches[k].Corner2 = -1; // Erase correspondence by default
            for (register int j = 0; j < NumMatches; j++) 
              if (Corner2 == matches[j].Corner1) {
                //std::cerr << PrevMatches[i].Corner1 << " <-> " << Corner2 << " <-> " << matches[j].Corner2 << std::endl;
                TrackMatches[k].Corner2 = matches[j].Corner2;
                break;
              }
          }    
          
          delete []Marked;
          return NumMatches;
        } // if NumMatches >= MaxMatches
        
      }
    }
    
    // Copy the corners for the next tracking
    register int k;
    for (k = 0; k < nc2; k++) 
      TrackCorners[k] = corners2[k];
    nTrackCorners = nc2;        
    // Copy the image
    TrackImg = new TDib( img2->get_width(), img2->get_height() );
    TrackImg->copy_from( img2 );
    // Update the matches array
    for (k = 0; k < nTrackMatches; k++) {
      Corner2 = TrackMatches[k].Corner2;
      TrackMatches[k].Corner2 = -1; // Erase correspondence by default
      for (register int j = 0; j < NumMatches; j++) 
        if (Corner2 == matches[j].Corner1) {
          //std::cerr << PrevMatches[i].Corner1 << " <-> " << Corner2 << " <-> " << matches[j].Corner2 << std::endl;
          TrackMatches[k].Corner2 = matches[j].Corner2;
          break;
        }
    }    
    
    delete []Marked;
    return NumMatches;
  }  
  
  // ***************** LINE FUNCTIONS ***************** //
  // Variables for tracking...
  LineParams PrevLines[MAX_LINE_PARAMS];
  MatchPair PrevMatches[MAX_MATCHES];
  int nPrevLines = 0, nPrevMatches = 0;  
  
  LineParams GetLineParameters(Corner c1, Corner c2) {
    LineParams Result;
    // 0. Copy the endpoints
    if (c1.y < c2.y) {
      Result.c1 = c1;
      Result.c2 = c2;      
    } else {
      Result.c1 = c2;
      Result.c2 = c1;
    }
	// 1. Calc direction
	Result.dx = c1.x - c2.x;	
	Result.dy = c1.y - c2.y;
	// 2. Calc segment size
	Result.Size = sqrt(Result.dx*Result.dx + Result.dy*Result.dy);
	// Normalize direction
	Result.dx /= Result.Size;
	Result.dy /= Result.Size;
	// 3. Calc midpoint
	Result.mx = (c1.x + c2.x) / 2;
	Result.my = (c1.y + c2.y) / 2;
	// 4. Calc closest point to the origin
	clifford P = c1.x*e1 + c1.y*e2 + ee;
	clifford Q = c2.x*e1 + c2.y*e2 + ee;
	//std::cerr << "(GetLineParameters) P: " << P << std::endl;
	//std::cerr << "(GetLineParameters) Q: " << Q << std::endl;
	Result.Line = P ^ Q;
	//std::cerr << "(GetLineParameters) c1: (" << c1.x << ", " << c1.y << ")" << std::endl;
	//std::cerr << "(GetLineParameters) c2: (" << c2.x << ", " << c2.y << ")" << std::endl;
	//std::cerr << "(GetLineParameters) Line: " << Result.Line << std::endl;
	P = dot(Result.Line, pdotEB(Result.Line));
	P.normalizeE();
	Result.px = P.get(1);
	Result.py = P.get(2);
	//std::cerr << "(GetLineParameters) P: " << P << std::endl;
	
	// Store the params of the line
	// [ c1.x  c1.y  1 ]
	// [ c2.x  c2.y  1 ]
	Result.a = c1.y-c2.y;
	Result.b = c2.x-c1.x;
	Result.c = c1.x*c2.y-c1.y*c2.x;
	/*Result.a = 2*Result.Line.get(14);
	Result.b = 2*Result.Line.get(24);
	Result.c = Result.Line.get(12);*/
	return Result;  
  }
  
  void GetLineParameters(Corner c1, Corner c2, LineParams &Result) {
    // 0. Copy the endpoints
    if (c1.y < c2.y) {
      Result.c1 = c1;
      Result.c2 = c2;      
    } else {
      Result.c1 = c2;
      Result.c2 = c1;
    }
	// 1. Calc direction
	Result.dx = c1.x - c2.x;	
	Result.dy = c1.y - c2.y;
	// 2. Calc segment size
	Result.Size = sqrt(Result.dx*Result.dx + Result.dy*Result.dy);
	// Normalize direction
	Result.dx /= Result.Size;
	Result.dy /= Result.Size;
	// 3. Calc midpoint
	Result.mx = (c1.x + c2.x) / 2;
	Result.my = (c1.y + c2.y) / 2;
	// 4. Calc closest point to the origin
	clifford P = c1.x*e1 + c1.y*e2 + ee;
	clifford Q = c2.x*e1 + c2.y*e2 + ee;
	//std::cerr << "(GetLineParameters) P: " << P << std::endl;
	//std::cerr << "(GetLineParameters) Q: " << Q << std::endl;
	Result.Line = P ^ Q;
	//std::cerr << "(GetLineParameters) c1: (" << c1.x << ", " << c1.y << ")" << std::endl;
	//std::cerr << "(GetLineParameters) c2: (" << c2.x << ", " << c2.y << ")" << std::endl;
	//std::cerr << "(GetLineParameters) Line: " << Result.Line << std::endl;
	P = dot(Result.Line, pdotEB(Result.Line));
	P.normalizeE();
	Result.px = P.get(1);
	Result.py = P.get(2);
	//std::cerr << "(GetLineParameters) P: " << P << std::endl;
	
	// Store the params of the line
    // [ c1.x  c1.y  1 ]
	// [ c2.x  c2.y  1 ]
	Result.a = c1.y-c2.y;
	Result.b = c2.x-c1.x;
	Result.c = c1.x*c2.y-c1.y*c2.x;
	//Result.a = 2*Result.Line.get(14);
	//Result.b = 2*Result.Line.get(24);
	//Result.c = Result.Line.get(12);	
  }

  double CalcProximity(LineParams li, LineParams lj, double sigma) {
    double DifInSizes, DifInDirection, DifInDist, DifInMidPoints, OverallDif;
    double dx,dy;
    DifInSizes = fabs(li.Size - lj.Size) / 200.0;
    DifInDirection = 1 - (li.dx*lj.dx + li.dy*lj.dy);
  
    dx = li.px - lj.px;
    dy = li.py - lj.py;		
	DifInDist = sqrt(dx*dx + dy*dy) / 200.0;
		
	dx = li.mx - lj.mx;
    dy = li.my - lj.my;
	DifInMidPoints = sqrt(dx*dx + dy*dy) / 200.0;
		
	// Calc overall difference
	OverallDif = DifInSizes + DifInDirection + DifInDist + DifInMidPoints; 
	//std::cerr << "DifInSizes: " << DifInSizes << std::endl;
	//std::cerr << "DifInDirection: " << DifInDirection << std::endl;
	//std::cerr << "DifInDist: " << DifInDist << std::endl;
	//std::cerr << "DifInMidPoints: " << DifInMidPoints << std::endl;
	//std::cerr << "OverallDif: " << OverallDif << std::endl;
	return exp(-OverallDif / sigma);
  }
  
  /*
  double CalcProximity2D(smart<TDib> img1, LineParams li, smart<TDib> img2, LineParams lj, double sigma, int Window) {
    double DifInSizes, DifInDirection, DifInDist, DifInMidPoints, OverallDif, DifInCorr1, DifInCorr2;
    double dx,dy, WSize = 2*Window*Window;
    //DifInSizes = fabs(li.Size - lj.Size) / 80.0;
    DifInSizes = fabs(1 - lj.Size/li.Size) / 2.0;
    //DifInDirection = 1 - (li.dx*lj.dx + li.dy*lj.dy);
    DifInDirection = (1 - (li.dx*lj.dx + li.dy*lj.dy)) / 10.0;
  
    //dx = li.px - lj.px;
    dy = li.py - lj.py;		
	//DifInDist = sqrt(dx*dx + dy*dy) / 80.0;
	DifInDist = fabs(dy) / 80.0;
		
	dx = li.mx - lj.mx;
    dy = li.my - lj.my;
    if (dx < 0)
      DifInMidPoints = sqrt(dx*dx + dy*dy) / 50.0;
    else
  	DifInMidPoints = fabs(dy) / 50.0;
	//std::cerr << "Midpoint1: (" << li.mx << ", " << li.my << ")" << std::endl;
	//std::cerr << "Midpoint2: (" << lj.mx << ", " << lj.my << ")" << std::endl;
	
	// Correlation of both endpoints 
	DifInCorr1 = SumOfSquaredDif( img1, li.c1,
								  img2, lj.c1, Window ) / WSize;
    DifInCorr2 = SumOfSquaredDif( img1, li.c2,
								  img2, lj.c2, Window ) / WSize;
		
	// Calc overall difference
	OverallDif = DifInSizes + DifInDirection + DifInDist + DifInMidPoints + DifInCorr1 + DifInCorr2; 
	//std::cerr << "DifInSizes: " << DifInSizes << std::endl;
	//std::cerr << "DifInDirection: " << DifInDirection << std::endl;
	//std::cerr << "DifInDist: " << DifInDist << std::endl;
	//std::cerr << "DifInMidPoints: " << DifInMidPoints << std::endl;
	//std::cerr << "DifInCorr1: " << DifInCorr1 << std::endl;
	//std::cerr << "DifInCorr2: " << DifInCorr2 << std::endl;
	//std::cerr << "OverallDif: " << OverallDif << std::endl;
	return exp(-OverallDif / sigma);
  }
  */

  double CalcProximity2D(smart<TDib> img1, LineParams li, smart<TDib> img2, LineParams lj, double sigma, int Window) {
    double DifInSizes = 0, DifInDirection = 0, DifInDist = 0, DifInMidPoints = 0, OverallDif = 0, DifInCorr1 = 0, DifInCorr2 = 0;
    double dx,dy, WSize = 2*Window*Window;
    
    // First, enforce the epipolar constraints
    dx = li.mx - lj.mx;
    dy = fabs(li.my - lj.my);
    if (dx < 0 || dy > 4)
      //DifInMidPoints = sqrt(dx*dx + dy*dy) / 50.0;
      DifInMidPoints = 100; // Disable match, either disparity is wrong
    else
      //DifInMidPoints = (dx + dy) / 100.0;
  	DifInMidPoints = fabs(dx) / 200.0 + dy / 35.0;
  	//DifInMidPoints = dy / 35.0;
    
    if (DifInMidPoints < 100) {
      //DifInSizes = fabs(li.Size - lj.Size) / 80.0;
      DifInSizes = fabs(1 - lj.Size/li.Size) / 1.5; // * 4
      //DifInDirection = 1 - (li.dx*lj.dx + li.dy*lj.dy);
      DifInDirection = (1 - (li.dx*lj.dx + li.dy*lj.dy)) / 10.0;		
  	
  	//std::cerr << "Midpoint1: (" << li.mx << ", " << li.my << ")" << std::endl;
  	//std::cerr << "Midpoint2: (" << lj.mx << ", " << lj.my << ")" << std::endl;
  	
  	// Correlation of both endpoints 
  	//double ratio,disp1,disp2;
  	double dx1 = li.c1.x - lj.c1.x;
  	double dy1 = li.c1.y - lj.c1.y;
  	double Dist1 = sqrt(dx1*dx1 + dy1*dy1);
  	double dx2 = li.c1.x - lj.c2.x;
  	double dy2 = li.c1.y - lj.c2.y;
  	double Dist2 = sqrt(dx2*dx2 + dy2*dy2);
  	if (Dist1 < Dist2) {
        //disp1 = li.c1.x - lj.c1.x;
        //disp2 = li.c2.x - lj.c2.x; 
        //ratio = disp1 / disp2;
		//if (ratio < 0.65 || ratio > 1.3) return -100;

  	  DifInCorr1 = SumOfSquaredDif( img1, li.c1,
  	  							  img2, lj.c1, Window ) / WSize;
        DifInCorr2 = SumOfSquaredDif( img1, li.c2,
  			  					  img2, lj.c2, Window ) / WSize;
  	} else {
  	  //disp1 = li.c1.x - lj.c2.x;
        //disp2 = li.c2.x - lj.c1.x;
        //ratio = disp1 / disp2;
        //if (ratio < 0.65 || ratio > 1.3) return -100;
      
  	  DifInCorr1 = SumOfSquaredDif( img1, li.c1,
  	  							  img2, lj.c2, Window ) / WSize;
        DifInCorr2 = SumOfSquaredDif( img1, li.c2,
  			  					  img2, lj.c1, Window ) / WSize;
  	}
  	//DifInCorr1 = DifInCorr2 = 0;
  	
  	/*
      // Check the distance between the endpoints of the line...
      double difx = li.c1.x - c1.x;
      double dify = c1.y - c2.y;    
      // Measure distance
      DifInDist = sqrt(difx*difx + dify*dify) / 100.0;    
      // Measure correlation
      DifInCorr = SumOfSquaredDif( img1, c1, img2, c2, W );
      // Calc overall difference
  	OverallDif = DifInCorr + DifInDist; 
  	// return exp( -OverallDif / sigma );
  	*/
    }
		
	// Calc overall difference
	OverallDif = DifInSizes + DifInDirection + DifInDist + DifInMidPoints + DifInCorr1 + DifInCorr2; 
	//std::cerr << "DifInSizes: " << DifInSizes << std::endl;
	//std::cerr << "DifInDirection: " << DifInDirection << std::endl;
	//std::cerr << "DifInDist: " << DifInDist << std::endl;
	//std::cerr << "DifInMidPoints: " << DifInMidPoints << std::endl;
	//std::cerr << "DifInCorr1: " << DifInCorr1 << std::endl;
	//std::cerr << "DifInCorr2: " << DifInCorr2 << std::endl;
	//std::cerr << "OverallDif: " << OverallDif << std::endl;
	return exp(-OverallDif / sigma);
  }
  
  Matrix<double> &MakeProximityMatrix(smart<TDib> img1, LineParams *La, int nLa,
  								    smart<TDib> img2, LineParams *Lb, int nLb, double sigma, int Window) {
    Matrix<double> *G = new Matrix<double>(nLa, nLb);
    register int i,j;
    LineParams li, lj;
    double C;
    
    for (i = 0; i < nLa; i++)
      for (j = 0; j < nLb; j++) {
        li = La[i];
        lj = Lb[j];
            
		// Calc correlation
        //G->data[i][j] = 1 - CalcProximity( li, lj, sigma );
        C = CalcProximity2D( img1, li, img2, lj, sigma, Window );
        //if (C < 0.5) C = 0;
        G->data[i][j] = C;
      }
    return *G;
  }

  int MatchLinesWMatrix(smart<TDib> img1, LineParams *La, int nLa, 
  					  smart<TDib> img2, LineParams *Lb, int nLb, 
	   	   		  MatchPair *matches, int MaxMatches, double sigma, int Window) {
    // Calculate the proximity matrix   
    Matrix<double> G = MakeProximityMatrix(img1, La, nLa, img2, Lb, nLb, sigma, Window);
    
    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int NumMatches = 0, m = G.getNumOfRows(), n = G.getNumOfCols();
    for (register int i = 0; i < m; i++) 
      for (register int j = 0; j < n; j++) {
        // Is P[i][j] the greatest element in its row?
        flag = true;
        for (register int k = 0; k < n; k++)
          if (G[i][k] > G[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // Is P[i][j] the greatest element in its column?
        flag = true;
        for (register int k = 0; k < m; k++)
          if (G[k][j] > G[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // P[i][j] is the greatest element in its column and row, i <-> j correspond
        if (G[i][j] > 0.5) {
          matches[NumMatches].Corner1 = i;
          matches[NumMatches].Corner2 = j;
          NumMatches++;        
        }

        if (NumMatches >= MaxMatches) {          
          // Copy the line parameters for the next tracking
          for (register int i = 0; i < nLb; i++) 
            PrevLines[i] = Lb[i];
          nPrevLines = nLb;
          // Copy the matches array
          for (register int i = 0; i < NumMatches; i++)
            PrevMatches[i] = matches[i];
          nPrevMatches = NumMatches;
          return NumMatches;
        }
      }
      
    // Copy the line parameters for the next tracking
    for (register int i = 0; i < nLb; i++) 
      PrevLines[i] = Lb[i];
    nPrevLines = nLb;
    // Copy the matches array
    for (register int i = 0; i < NumMatches; i++)
      PrevMatches[i] = matches[i];
    nPrevMatches = NumMatches;
      
    return NumMatches;
  }

/*
  int TrackLinesWMatrix(smart<TDib> img2, LineParams *Lb, int nLb, 
	   	   		  MatchPair *matches, int MaxMatches, double sigma) {
	int Corner2; //, nNewMatches;
    // Calculate the proximity matrix   
    Matrix<double> G = MakeProximityMatrix(PrevLines, nPrevLines, Lb, nLb, sigma);    
    
    // Extract correspondences from P
    // If Pij is both the greatest element in its row and the greatest element in its column, then corners i <-> j correspond
    bool flag;
    int NumMatches = 0, m = G.getNumOfRows(), n = G.getNumOfCols();
    for (register int i = 0; i < m; i++) 
      for (register int j = 0; j < n; j++) {
        // Is P[i][j] the greatest element in its row?
        flag = true;
        for (register int k = 0; k < n; k++)
          if (G[i][k] > G[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // Is P[i][j] the greatest element in its column?
        flag = true;
        for (register int k = 0; k < m; k++)
          if (G[k][j] > G[i][j]) {
            flag = false; break;
          }
        if (!flag) continue;
        
        // P[i][j] is the greatest element in its column and row, i <-> j correspond
        if (G[i][j] > 0.5) {
          matches[NumMatches].Corner1 = i;
          matches[NumMatches].Corner2 = j;
          NumMatches++;        
        }

        if (NumMatches >= MaxMatches) {
          // Copy the line parameters for the next tracking          
          for (register int i = 0; i < nLb; i++) 
            PrevLines[i] = Lb[i];
          nPrevLines = nLb;
          // Update the matches array
          for (register int i = 0; i < nPrevMatches; i++) {
            Corner2 = PrevMatches[i].Corner2;
            PrevMatches[i].Corner2 = -1;            
            for (register int j = 0; j < NumMatches; j++) 
              if (Corner2 == matches[j].Corner1) {
                // std::cerr << PrevMatches[i].Corner1 << " <-> " << Corner2 << " <-> " << matches[j].Corner2 << std::endl;
                PrevMatches[i].Corner2 = matches[j].Corner2;
                break;
              }
          }
          return NumMatches;
        }
        
      }
      
    // Copy the line parameters for the next tracking    
    for (register int i = 0; i < nLb; i++) 
      PrevLines[i] = Lb[i];    
    nPrevLines = nLb;
    
    // Update the matches array
    for (register int i = 0; i < nPrevMatches; i++) {
      Corner2 = PrevMatches[i].Corner2;
      PrevMatches[i].Corner2 = -1;
      for (register int j = 0; j < NumMatches; j++) 
        if (Corner2 == matches[j].Corner1) {
          //std::cerr << PrevMatches[i].Corner1 << " <-> " << Corner2 << " <-> " << matches[j].Corner2 << std::endl;
          PrevMatches[i].Corner2 = matches[j].Corner2;
          break;
        }
    }
      
    return NumMatches;
  }  
  */
  
  double CalcEpipolarProximity(smart<TDib> img1, LineParams L1, smart<TDib> img2, LineParams L2, int W, double sigma, double steps) {
    double DifInCorr = 0, OverallDif;
    //double difx = L1.mx - L2.mx;
    //double dify = L1.my - L2.my;
    //double WSize = 4*W*W;
    double WSize = W;
    
    double DifInDirection = (1 - (L1.dx*L2.dx + L1.dy*L2.dy)) / 7.0;
    
    //if (difx < 0 || difx > 40) return -100;
    
    // Measure correlation
    //DifInCorr = 1 - Correlation(img1,img2, c1,c2, W);
    //DifInCorr = CalcIntensityDif(img1, c1, img2, c2, W);
    //DifInCorr = 1 - CalcIntensityDot( img1, c1, img2, c2, W );
    
    // Take some points on the left line and find their corresponding points on the right line
    if (L1.c1.y > L1.c2.y || L2.c1.y > L2.c2.y)
      std::cerr << "Incorrect y coords on line!" << std::endl;
    Corner c1 = L1.c1,c2;
    if (c1.y < L2.c1.y) c1.y = L2.c1.y;	

    double yDown = L1.c2.y;    
    if (L2.c2.y < yDown) yDown = L2.c2.y;
    double incr = (yDown - c1.y) / steps; //, C;
    while (c1.y < yDown) {
      c2.y = c1.y;
      c1.x = (-L1.c - L1.b*c1.y) / L1.a;
      c2.x = (-L2.c - L2.b*c1.y) / L2.a;
      //std::cerr << "c1.x: " << c1.x << ", c2.x: " << c2.x << std::endl;      

      DifInCorr += SumOfSquaredDif( img1, c1, img2, c2, W ) / WSize;
      //C = Correlation( img1, img2, c1, c2, W );
      //std::cerr << "C: " << C << std::endl;
      //DifInCorr += C;
      c1.y += incr;
    }    
    //DifInCorr /= steps; // This works fine for closeup things
    DifInCorr /= 1.5; // This works fine with clustered scenes    
    //DifInCorr /= steps;
    //DifInCorr = 1 - DifInCorr;
    //std::cerr << "DifInCorr: " << DifInCorr << std::endl;

    // Calc overall difference
	OverallDif = DifInCorr + DifInDirection; 
	//std::cerr << "OveralDif: " << OverallDif << ", Proximity: " << exp( -OverallDif / sigma ) << std::endl << std::endl;
	return exp( -OverallDif / sigma );
  }
  
  int EpipolarLineMatch(smart<TDib> img1, LineParams *La, int nLa, 
    					smart<TDib> img2, LineParams *Lb, int nLb,
        		    	MatchPair *matches, int MaxMatches, int W, double sigma, double threshold, double steps) {
    LineParams L1,L2;
    double Prox, MaxProx;
    int MaxJ, NumMatches;
    int UpperCount = 3, Count = -1;
    
    int *PreMatchIdx = new int[nLb];
    double *PreMatchProx = new double[nLb];
    for (register int r = 0; r < nLb; r++) {
      PreMatchIdx[r] = -1;
      PreMatchProx[r] = -1;
    }
    
    for (register int i = 0; i < nLa; i++) {
      Count++;
      
      L1 = La[i];
      MaxProx = 0; MaxJ = -1;
      for (register int j = 0; j < nLb; j++) {
        L2 = Lb[j];
        
        if (Count < UpperCount)
          std::cerr << "\nChecking " << i << " against " << j << std::endl;
          
        // Check if the line is within the epipolar beam
        if (L1.mx > L2.mx && fabs(L2.my - L1.my) < 3.5 &&
            L1.c1.x > L2.c1.x && L1.c2.x > L2.c2.x) {
          
          if (i == 0 && j == 0) {
            std::cerr << "L1: (" << L1.c1.x << ", " << L1.c1.y << ")-(" << L1.c2.x << ", " << L1.c2.y << ")" << std::endl;
            std::cerr << "L2: (" << L2.c1.x << ", " << L2.c1.y << ")-(" << L2.c2.x << ", " << L2.c2.y << ")" << std::endl;
          }
          
          Prox = CalcEpipolarProximity( img1, L1, img2, L2, W, sigma, steps );
  
          if (Count < UpperCount)
            std::cerr << "Lines meet epipolar criteria, proximity: " << Prox << std::endl;
  
          if (Prox > MaxProx) {
            if (Count < UpperCount)
              std::cerr << "New best current match" << std::endl;
            MaxProx = Prox; MaxJ = j;
          }
        }
      } // for j
        
      // Check if a good match was found for the current c1
      if (Count < UpperCount)
        std::cerr << "And end of 'for j' MaxJ: " << MaxJ << ", MaxProx: " << MaxProx << ", Th: " << threshold  << std::endl;
        
      if (MaxJ >= 0 && MaxProx > threshold) {
        if (Count < UpperCount)
          std::cerr << "Putative match: " << i << " <-> " << MaxJ << std::endl;
        // Putative match corners1[i] <-> corners2[MaxJ]
        // Check against previous matches with this corner
        // This has the same effect as making a full nc1 x nc2 matrix and selecting the greatest element in its row-column
        if (PreMatchProx[MaxJ] < MaxProx) { 
          if (Count < UpperCount)
            std::cerr << "Final match: " << i << " <-> " << MaxJ << std::endl;
          std::cerr << "PreMatchIdx[0]: " << PreMatchIdx[0] << std::endl;
          PreMatchIdx[MaxJ] = i;
          PreMatchProx[MaxJ] = MaxProx;          
        }    
      }
    } // for i
    
    // Collect the matches
    NumMatches = 0;
    for (register int i,j = 0; j < nLb; j++) {
      i = PreMatchIdx[j];
      if (i >= 0) {
        //std::cerr << "Adding MATCH" << std::endl;
        matches[NumMatches].Corner1 = i; 
        matches[NumMatches].Corner2 = j;
        NumMatches++;
      }
      if (NumMatches >= MaxMatches) break;
    }
    
    delete []PreMatchProx;
    delete []PreMatchIdx;
    return NumMatches;
  }
  
} // namespace


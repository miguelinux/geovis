#ifndef STEREOCAM_H
#define STEREOCAM_H

#include <math.h>
#include "dib.h"
#include "smart.h"
#include "point3d.h"
#include "filters.h"

#include <stdio.h>
#include <iostream>

#include <svsclass.h>

//************** MODOS DE VIDEO *************//
#  define VIDEO_2XBIN		101
#  define VIDEO_2XDEC		102
#  define VIDEO_4XDECBIN	103
#  define VIDEO_4XDEC		104
#  define VIDEO_WARP		105
#  define VIDEO_COLOR		106

// Point3D UNDEF3DPOINT(-1,-1,-1);

//inline bool operator==(Point3D, Point3D);

class StereoCam {
  private:
    int Width, Height;
    bool WarpState, SwapState, Continuous, ShowDisparity, Dilation, Color;
    
  public:
    svsVideoImages *videoObject;
//    svsStereoProcess *processObject;
    svsMultiProcess *processObject;
    svsStereoImage *imageObject;
    
    Point3D *PointList, **PointMatrix;
    int TotalPoints3D;

	// Images
	smart<TDib> leftdib, rightdib;
    
    // ********************* CONSTRUCTOR, DESTRUCTOR ********************* //
    StereoCam(int w, int h);    
    ~StereoCam();
    
    // ********************* INTERNAL CONTROL ********************* //
    void InitMem();
    void FreeMem();
    int GetHeight();
    int GetWidth();
    
    // ********************* DEVICE HANDLING ********************* //
    void LoadParameterFile(char *File); // Loads a calibration file
    void OpenDevice();
    void CloseDevice();
    void StartContinuous();    
    void SetWarp(bool w);
    void ToggleWarp();
    void ToggleColor();
    /*
    void SetSwap(bool s);
    void ToggleSwap();
    */
    void GetImages();
    void WriteDisparityIntoDib( smart<TDib> dest ); // Writes the current disparity buffer into dest
    void RectifyImages();
    void StopContinuous();    
    void ToggleShowDisparity(); // Toggles whether the right dib will show the disparity map or not
    void ToggleDilation(); // Toggles whether the right dib will show the disparity map dilated or not
    bool ShowingDisparity(); // Returns true if showing disparity on right dib
    bool IsAvailable(); // Returns true if any images can be retrieved using GetImages()
    
    // ********************* VIDEO PARAMETERS ********************* //
    void LoadDefaultSVSParameters();
    void UpdateSVSParameters(); // Writes current width, height, decimation, binning, autogain, etc. etc. to the camera...
    void UpdateDigParams(); // Writes data using svsSetDigParams...
    void SetRedBlueLevel(int red, int blue);

    // Pone el video en modo 2x Binning
    void setBin2x();
    // Pone el video en modo 2x Decimation
    void setDec2x();
    // Pone el video en modo 4x Decimation + Binning (2x + 2x)
    void setDecBin4x();
    // Pone el video en modo 4x Decimation
    void setDec4x();

    // Cambia el modo de video 
    void sample(char mod);

    // ********************* STEREO PARAMETERS ********************* //
    void SetThreshold(int thresh);
    void SetXOffset(int xoffs);
    void SetNDisp(int ndisp);
    void SetDPP(int dpp);
    void SetWSize(int s);
    int GetResLeft();
    int GetResTop();
    int GetResWidth();
    int GetResHeight();
    
    // ********************* 3D RECONSTRUCTION ********************* //    
    void CalcDisparity();
    short GetDisparityAt(int x1, int y1);
    Point3D Recons3D(int x, int y);
    void Recons3DAsList(int x1, int y1, int x2, int y2);
    void ClearPointMatrix();
    void Recons3DAsMatrix(int x1, int y1, int x2, int y2);
    void Recons3DAsMatrixFromLines(void *Lines, int NumLines);
    // Lines must be an int[][2][2] array of 2D integer points.        
    // ********************* FILE IO ********************* //
    void SaveLeftImage(char *);
    void SaveRightImage(char *);
    void SaveDisparity(int x1, int y1, int x2, int y2, char *FileName);
    void SavePointMatrix(int x1, int y1, int x2, int y2, char *FileName);
    void LoadLeftImage(char *);
    void LoadRightImage(char *);
    void LoadDisparity(char *FileName);
    void LoadPointMatrix(char *FileName);
};

#endif

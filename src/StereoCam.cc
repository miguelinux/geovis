#include "StereoCam.h"

// ********************* CONSTRUCTOR, DESTRUCTOR ********************* //
StereoCam::StereoCam(int w, int h) {
  videoObject = 0;
  processObject = 0;
  imageObject = 0;

  Width = w; Height = h;
  
  PointList = 0; PointMatrix = 0;

  TotalPoints3D = 0;
  leftdib = 0; rightdib = 0;
  WarpState = false; SwapState = false; Continuous = false; ShowDisparity = false; Dilation = false;
  Color = false;
  InitMem();
  videoObject = getVideoObject();
  LoadDefaultSVSParameters();
}

StereoCam::~StereoCam() {
  FreeMem();
}

int StereoCam::GetHeight() { return Height; }
int StereoCam::GetWidth() { return Width; }

// ********************* INTERNAL CONTROL ********************* //
void StereoCam::InitMem() {
  if (!PointList) {
    PointList = new Point3D[Width * Height];
    int i = 0, x, y;
    for (y = 0; y < Height; y++)
      for (x = 0; x < Width; x++) {
        PointList[i].x = x;
        PointList[i].y = y;
        PointList[i].z = -1;
        i++;
      }
  }
  
  if (!PointMatrix) {
    int j;
    PointMatrix = new Point3D *[Height];
    for (j = 0; j < Height; j++)
      PointMatrix[j] = PointList + (j * Width);
  }
  
  leftdib = 0; leftdib = new TDib( Width, Height );
  rightdib = 0; rightdib = new TDib( Width, Height );
}

void StereoCam::FreeMem() {
  if (PointList) { delete []PointList; PointList = 0; }
  if (PointMatrix) { delete []PointMatrix; PointMatrix = 0; }
  
  leftdib = 0;
  rightdib = 0;
}

// ********************* DEVICE HANDLING ********************* //
void StereoCam::LoadParameterFile(char *File) {
  // Read parameters from file
  //int ret = svsReadParamFile(File, &svsParams);
  int ret = videoObject->ReadParams(File);
  switch (ret) {
    case -1 : std::cout <<"Couldn't read "<< std::endl; break;
    case -2 : std::cout <<"Not a parameter file: " << std::endl; break;
    case -3 : std::cout <<"Version is too old: " << std::endl; break;
    default : std::cout <<"Parameters succesfully loaded" << std::endl; break;
  }
  videoObject->SetRect(false);
}

void StereoCam::OpenDevice() {
  // Initialize camera
  //videoObject = getVideoObject();
  //processObject = new svsStereoProcess();
  processObject = new svsMultiProcess();
  processObject->doIt = false;
  
  std::cerr << "Opening video input..." << std::endl;
  int ret = videoObject->Open();
  std::cerr << "Ret: " << ret << std::endl;  
  
  videoObject->red = 10; 
  videoObject->blue = 15;
 
  /*std::cout << "autogain = " << svsParams.autogain << ", manualgain = " << svsParams.manualgain << ", autowhite = " << svsParams.autowhite << ", manualwhite = " << svsParams.manualwhite << std::endl;
  std::cout << "max_linelen = " << svsParams.max_linelen << ", max_lines = " << svsParams.max_lines << ", subwindow: " << svsParams.subwindow << std::endl;
  std::cout << "max_decimation = " << svsParams.max_decimation << ", max_binning = " << svsParams.max_binning << std::endl;*/

  UpdateSVSParameters();
  Continuous = false;
}

void StereoCam::CloseDevice() {
  //svsVideoClose();
  videoObject->Close();
  
  std::cerr << "Camera is now closed" << std::endl;
  Continuous = false;
  delete processObject;
}

void StereoCam::StartContinuous() {
  std::cerr << "Starting continous capture..." << std::endl;
  int ret = videoObject->Start();
  std::cerr << "Ret: " << ret << std::endl;  
  
  // Get first images
  //std::cerr << "Retreiving first pair..." << std::endl;
  //imageObject = videoObject->GetImage(100);
  //std::cerr << "First pair retreived" << end;
  
  if (ret < 0) {
    std::cerr << "Can't start continuous capture" << std::endl;  
    return;
  }
  Continuous = true;
}

void StereoCam::SetWarp(bool w) {
  //WarpState = w;
  videoObject->SetRect(w);
}

void StereoCam::ToggleWarp() {
  videoObject->SetRect(!videoObject->GetRect());
}

void StereoCam::ToggleColor() {
  Color = !Color;
  videoObject->SetColor(Color, Color);
}

void StereoCam::ToggleDilation() {
  Dilation = !Dilation;
}

void StereoCam::GetImages() {
//  std::cerr << "GetImage(100)!!!" << std::endl;
//  imageObject = videoObject->GetImage(400);
  imageObject = videoObject->GetImage(100);
//  std::cerr << "Imageobject!!!" << std::endl;
  if (!imageObject) std::cerr << "NULL imageObject!!!" << std::endl;
  
  // Calc disparity if told to
  if (ShowDisparity)
    CalcDisparity();
  /*if (SwapState) 
    svsVideoGetImage(&rightframe, &leftframe, &colorframe);
  else
    svsVideoGetImage(&leftframe, &rightframe, &colorframe);*/
    
  /*if (WarpState) {
    RectifyImages();
    leftdib->overwrite(svsParams.width, svsParams.height, lfp, TDib::linear_gray);
    
    if (ShowDisparity) 
      WriteDisparityIntoDib(rightdib);
    else
      rightdib->overwrite(svsParams.width, svsParams.height, rfp, TDib::linear_gray);
      
  } else {
    leftdib->overwrite(svsParams.width, svsParams.height, leftframe, TDib::linear_gray);    
    rightdib->overwrite(svsParams.width, svsParams.height, rightframe, TDib::linear_gray);
  }*/
  
//  std::cerr << "RightImage!!!" << std::endl;
  if (ShowDisparity) {
    WriteDisparityIntoDib( rightdib );
  }
  else {
    if (!Color)
      rightdib->overwrite( Width, Height, imageObject->right, TDib::linear_gray );
    else
      if (imageObject->haveColorRight)
        rightdib->overwrite( Width, Height, imageObject->color_right, TDib::linear_rgbx );
  }
  if (!Color)
    leftdib->overwrite( Width, Height, imageObject->left, TDib::linear_gray );  
  else
    leftdib->overwrite( Width, Height, imageObject->color, TDib::linear_rgbx );

//  std::cerr << "LeftImage!!!" << std::endl;
}

void StereoCam::WriteDisparityIntoDib( smart<TDib> dest ) {
  if (!imageObject->haveDisparity) {
    std::cerr << "No disparity available" << std::endl;
    return;
  }
  //int left = RESLEFT(&svsParams), top = RESTOP(&svsParams);
  //int ResWidth = RESWIDTH(&svsParams), ResHeight = RESLEN(&svsParams);
  int left = imageObject->dp.dleft, top = imageObject->dp.dtop;
  int ResWidth = imageObject->dp.dwidth, ResHeight = imageObject->dp.dheight;
  int right = left + ResWidth, bottom = top + ResHeight;  
  int x,y, MainOfs, Ofs;
  short disp;
  TDib::TPixels pix = dest->get_pixels();
  ColorRGB color(0,0,0);
   
  y = top;
  MainOfs = y * Width;
  while (y < bottom) {
    x = left; Ofs = MainOfs + x;
    while (x < right) {
      //disp = dispbuf[ Ofs ];
      disp = imageObject->disparity[ Ofs ];
      if (disp >= 0)
        color.green = (unsigned char )disp;        
      else 
        color.green = 0;
        
      pix[y][x] = color;
      x++; Ofs++;
    }
    y++; MainOfs += Width;
  }
}

/*
void StereoCam::RectifyImages() {
  lfp = leftframe;
  rfp = rightframe;
  cfp = colorframe;
    
  svsWarpImage(left, leftframe, svsLEFT, &svsParams);
  svsWarpImage(right, rightframe, svsRIGHT, &svsParams);
    
  memcpy(lfp, left, svsParams.width*svsParams.height);
  memcpy(rfp, right, svsParams.width*svsParams.height);
    
  if (cfp) {
    svsWarpImage(color, colorframe, svsLEFTCOLOR, &svsParams);
	memcpy(cfp, color, svsParams.width * svsParams.height * 4);
  }  
}
*/

void StereoCam::StopContinuous() {
  //svsVideoHaltContinuous();
  videoObject->Stop();
  Continuous = false;
}

void StereoCam::ToggleShowDisparity() {
  ShowDisparity = !ShowDisparity;
}

bool StereoCam::ShowingDisparity() {
  return ShowDisparity;
}

bool StereoCam::IsAvailable() { 
  //return Continuous; 
  if (imageObject)
    return imageObject->haveImages;
  else
    return false;
}

// ********************* VIDEO PARAMETERS ********************* //
void StereoCam::LoadDefaultSVSParameters() {
  std::cerr << "Loading old params..." << std::endl;

  setDecBin4x();

  // Decimation = 1; Binning = 1;
  //videoObject->decimation = 1; videoObject->binning = 2; // This works with Videre
  //videoObject->subwindow = 1; // This works with Videre
  //videoObject->decimation = 2; videoObject->binning = 2; // This works with Videre
  //videoObject->decimation = 4; videoObject->binning = 1; // This works with Videre

  //videoObject->subwarp = 1; // This works with Videre
  /*
  videoObject->SetOffset(160, 120,0);
  videoObject->left_ix = 160; videoObject->left_iy = 120; // This works with Videre
  videoObject->left_width = 320; videoObject->left_height = 240; // This works with Videre
  videoObject->right_ix = 160; videoObject->right_iy = 120; // This works with Videre
  videoObject->right_width = 320; videoObject->right_height = 240; // This works with Videre
  */
  /*
  //To use subwindowing
  videoObject->GetIP()->ix = 160;	videoObject->GetIP()->iy = 120; // This works with Videre
  videoObject->GetIP()->width = 320;	videoObject->GetIP()->height = 240; // This works with Videre
  videoObject->GetIP()->vergence = 0; // This works with Videre
  */
  //videoObject->saturation = 100;  
  //videoObject->Color = 1; 
  //Red = 30; Blue = 30;
  //AutoGain = 1; ManualGain = 1; ManualWhite = 1;
  
  // Parameters for the Videre
  videoObject->brightness = 50; videoObject->contrast = 100;
  videoObject->exposure = 100;    videoObject->gain = 0;// videoObject->autowhite = 0;  
  videoObject->GetIP()->gamma = 0.5;  
  //videoObject->red = -40;
  //videoObject->blue= -40;

  // Parameters for the robot's cam
  //Brightness = 100; Contrast = 100;
  //Gain = 0;
  //Exposure = -1; Gain = 0; AutoWhite = 1;
}

void StereoCam::UpdateSVSParameters() {
  if (videoObject->subwindow) {    // This works with Videre
    videoObject->GetIP()->ix = 160;
    videoObject->GetIP()->iy = 120; 
    videoObject->GetIP()->vergence = 0;
  }
  videoObject->GetIP()->width = videoObject->GetIP()->linelen = Width;
  videoObject->GetIP()->height = videoObject->GetIP()->lines = Height;
  //To use subwindowing
  //videoObject->GetIP()->width = 320; videoObject->GetIP()->height = 240; // This works with Videre

  /* warping source subwindow parameters, only used in subwindow warping */
  //videoObject->subwarp = 1;			/* 1 if we're warping subimage, 0 if not */
  //videoObject->left_ix = 160; videoObject->left_iy = 120;		/* source start column and row */
  //videoObject->left_width = Width; videoObject->left_height = Height;	/* source width and height */
  //videoObject->right_ix = 160; videoObject->right_iy = 120;		/* source start column and row */
  //videoObject->right_width = Width; videoObject->right_height = Height; /* source width and height */
  
  /*
  // This works with the videre cam
  videoObject->GetIP()->decimation = videoObject->decimation;
  videoObject->GetIP()->binning = videoObject->binning;   
  videoObject->GetIP()->brightness = videoObject->brightness;
  videoObject->GetIP()->contrast = videoObject->contrast;
  videoObject->GetIP()->exposure = videoObject->exposure;
  videoObject->GetIP()->saturation = videoObject->saturation;
  videoObject->GetIP()->gain = videoObject->gain; // Move this between 0 and 100 to increase brightness
  videoObject->GetIP()->color = videoObject->color;

  videoObject->GetIP()->autogain = videoObject->autoGain;
  videoObject->GetIP()->manualgain = videoObject->manualGain;
  videoObject->GetIP()->autowhite = videoObject->autoWhite;
  videoObject->GetIP()->manualwhite = videoObject->manualWhite;
  */
  int ret = videoObject->CheckParams();
  std::cout << "ret = " << ret << std::endl;
  videoObject->SetDigitization();
} 

void StereoCam::UpdateDigParams() {
  /*svsParams.brightness = Brightness;
  svsParams.contrast = Contrast;
  svsParams.exposure = Exposure;
  svsParams.gain = Gain;
  svsParams.gamma = Gamma;*/
  //svsVideoSetDigParams(&svsParams);
  videoObject->SetDigitization();
}

void StereoCam::SetRedBlueLevel(int red, int blue) {
  videoObject->red = red;
  videoObject->blue = blue;
  videoObject->SetDigitization();
  //UpdateSVSParameters();
}

void StereoCam::setBin2x(){
  videoObject->decimation = 1;
  videoObject->binning = 2;
  videoObject->subwindow = true;
  //To use subwindowing
  videoObject->GetIP()->ix = 160;
  videoObject->GetIP()->iy = 120;
  videoObject->GetIP()->width = 320;
  videoObject->GetIP()->height = 240;
  videoObject->GetIP()->vergence = 0;
}

void StereoCam::setDec2x(){
  videoObject->decimation = 2;
  videoObject->binning = 1;
  videoObject->subwindow = true;
  //To use subwindowing
  videoObject->GetIP()->ix = 160;
  videoObject->GetIP()->iy = 120;
  videoObject->GetIP()->width = 320;
  videoObject->GetIP()->height = 240;
  videoObject->GetIP()->vergence = 0;
}

void StereoCam::setDecBin4x(){
  videoObject->decimation = 2;
  videoObject->binning = 2;
  videoObject->subwindow = false;
}

void StereoCam::setDec4x(){
  videoObject->decimation = 4;
  videoObject->binning = 1;
  videoObject->subwindow = false;
}

void StereoCam::sample(char mod){
  StopContinuous();
  switch(mod){
    case VIDEO_2XBIN:	 setBin2x();    break;
    case VIDEO_2XDEC:	 setDec2x();    break;
    case VIDEO_4XDECBIN: setDecBin4x(); break;
    case VIDEO_4XDEC:	 setDec4x();    break;
  }
  UpdateSVSParameters();
  StartContinuous();
}

// ********************* STEREO PARAMETERS ********************* //
void StereoCam::SetThreshold(int thresh) {
  imageObject->dp.thresh = thresh;
}

void StereoCam::SetXOffset(int xoffs) {
  imageObject->dp.offx = xoffs;
}

void StereoCam::SetNDisp(int ndisp) {
  imageObject->dp.ndisp = ndisp;
}

void StereoCam::SetDPP(int dpp) {
  imageObject->dp.dpp = dpp;
}

void StereoCam::SetWSize(int s) {
  imageObject->dp.corrsize = s;
}

int StereoCam::GetResLeft() {
  //  return RESLEFT(&svsParams);
  return imageObject->dp.dleft;
}

int StereoCam::GetResTop() {
  //return RESTOP(&svsParams);
  return imageObject->dp.dtop;
}

int StereoCam::GetResWidth() {
  //return RESWIDTH(&svsParams);
  return imageObject->dp.dwidth;
}

int StereoCam::GetResHeight() {
  //return RESLEN(&svsParams);
  return imageObject->dp.dheight;
}

// ********************* 3D RECONSTRUCTION ********************* //
void StereoCam::CalcDisparity() {
  // Calc disparity image
  //svsCalcStereo(dispbuf, lfp, rfp, &svsParams);
  imageObject->haveDisparity = false;
  processObject->CalcStereo( imageObject );
  if (Dilation){
    // Dilation of Disparity
    std::cerr<<"Calculating Dilation of Disparity...";
    int masksize = 5;
    int r,c, width = RESWIDTH(&svsParams), height = RESLEN(&svsParams), masksize2 = masksize / 2;
    int left = RESLEFT(&svsParams), top = RESTOP(&svsParams), right = left + width, bottom = top + height;
    int sum, count;
    short *output; 
    if (!output) output = new short[Width * Height];  

    memset(output, -1 ,Width*Height*sizeof(short));
    for ( r = masksize2 + top; r < bottom - 2 - masksize2; r++ )
    for ( c = masksize2 + left; c < right - 2 - masksize2; c++ ) {
	 // compute convolution value for this pixel
	    sum = 0;
	  count = 0;
      if (imageObject->disparity[r*Width + c] > -1){
        output[r*Width + c] = imageObject->disparity[r*Width + c];
      }
      else {
	    for (register int rr = 0; rr < masksize; rr++ )
	         for (register int cc = 0; cc < masksize; cc++ ) {
	           if (imageObject->disparity[(r + rr - masksize2)*Width + c + cc - masksize2] > 0){
	             sum += imageObject->disparity[(r + rr - masksize2)*Width + c + cc - masksize2];
	             count++;
  	       } // if
	        } // for cc
 	   if (count != 0) sum /= count;
   	 output[r*Width + c] = sum;
      } //if else      
    } // for c
    imageObject->disparity[0] = output[0];
    memcpy(imageObject->disparity,output,Width*Height*sizeof(short) );  
    std::cerr<<"Done\n";
  } // End of Dilation
}

// Returns the disparity at the given location...
short StereoCam::GetDisparityAt(int x1, int y1) {
  //int left = RESLEFT(&svsParams), top = RESTOP(&svsParams);
  if (!imageObject->haveDisparity) {
    std::cerr << "No disparity available" << std::endl;
    return -1;
  }
  
  int left = imageObject->dp.dleft, top = imageObject->dp.dtop;
  x1 -= left; y1 -= top;
  if (x1 < 0 || y1 < 0) return -3;
  return imageObject->disparity[ y1 * Width + x1 ];
}

Point3D StereoCam::Recons3D(int x, int y) {
  double X,Y,Z;
  Point3D Result;
  processObject->CalcPoint3D(x,y, imageObject, &X, &Y, &Z);
  Result.x = X;
  Result.y = Y;
  Result.z = Z;
  return Result;
}

void StereoCam::Recons3DAsList(int x1, int y1, int x2, int y2) {
  // This reconstruction will use the current values for disparity-xoffs-threshold set using 
  // the SetThreshold(), SetNDisp, etc. methods
  /*
  int x,y;
  int left = imageObject->dp.dleft, top = imageObject->dp.dtop;
  short disp; 
  Point3D p;
  
  TotalPoints3D = 0;
  for (y = y1; y <= y2; y++)
    for (x = x1; x <= x2; x++) {
      disp = imageObject->disparity[(y - top) * Width + (x - left)];
      if (disp > 0) {
        p = Recons3D(x,y, disp);
        PointList[TotalPoints3D++] = p;
      }
    } 
  */
  
  processObject->Calc3D( imageObject );
  TotalPoints3D = imageObject->numPoints;
  Point3D p;
  for (register int i = 0; i < TotalPoints3D; i++) {
     p.x = imageObject->X[i];
     p.y = imageObject->Y[i];
     p.z = imageObject->Z[i];
     PointList[TotalPoints3D++] = p;
  }
}

void StereoCam::ClearPointMatrix() {  
  Point3D p(-1,-1,-1);
  for (register int y = 0; y < Height; y++)
    for (register int x = 0; x < Width; x++)
      PointMatrix[y][x] = p;
}

void StereoCam::Recons3DAsMatrix(int x1, int y1, int x2, int y2) {
  // This reconstruction will use the current values for disparity-xoffs-threshold set using 
  // the SetThreshold(), SetNDisp, etc. methods
  // The disparity must be calculated prior to calling this method  
  int x,y;
  int left = imageObject->dp.dleft, top = imageObject->dp.dtop;
  int right = left + imageObject->dp.dwidth, bottom = top + imageObject->dp.dheight;
  double X,Y,Z;  
  Point3D p;
  // Clip rectangle to usable coords.
  if (x1 < left) x1 = left;
  if (x2 >= right) x2 = right - 1;
  if (y1 < top) y1 = top;
  if (y2 >= bottom) y2 = bottom - 1;
  
  ClearPointMatrix();      
  
  TotalPoints3D = 0;
  for (y = y1; y <= y2; y++)
    for (x = x1; x <= x2; x++) 
      if (processObject->CalcPoint3D(x, y, imageObject, &X,&Y,&Z)) {
        p.x = X; p.y = Y; p.z = Z;        
        PointMatrix[y][x] = p;
        TotalPoints3D++;
      }

  /*
  TotalPoints3D = 0;
  yd = (y1 - top) * Width;
  for (y = y1; y <= y2; y++) {
    Ofs = yd + x1 - left;
    for (x = x1; x <= x2; x++) {    	
      disp = imageObject->disparity[ Ofs ];
      if (disp > 0) {
        //p = Recons3D(x,y, disp);        
        //svsReconstruct3D(&p.x, &p.y, &p.z, x, y, disp, &svsParams);
        processObject->CalcPoint3D(x, y, imageObject, &X,&Y,&Z);
        p.x = X; p.y = Y; p.z = Z;        
        
        PointMatrix[y][x] = p;
        TotalPoints3D++;
      } else {
        PointMatrix[y][x].x = -1;
        PointMatrix[y][x].y = -1;
        PointMatrix[y][x].z = -1;
      } // if disp > 0
      Ofs++;
    } // for x
    yd += Width;
  } // for y 
  */
}

// Lines must be an int[][2][2] array of 2D integer points.
void StereoCam::Recons3DAsMatrixFromLines(void *Lines, int NumLines) {
  // This reconstruction will use the current values for disparity-xoffs-threshold set using 
  // the SetThreshold(), SetNDisp, etc. methods
  // The disparity must be calculated prior to calling this method  
  int x1,y1, x2,y2;
  Filter::Line2DStruct *Lines2D = (Filter::Line2DStruct *)Lines;
  Point3D p;
  double X1,Y1,Z1, X2,Y2,Z2;
  bool flag1,flag2;

  ClearPointMatrix();      
  
  for (int i = 0; i < NumLines; i++) { 
    x1 = (int )Lines2D[i].x1;
    y1 = (int )Lines2D[i].y1;
    
    x2 = (int )Lines2D[i].x2;
    y2 = (int )Lines2D[i].y2;
    
    flag1 = processObject->CalcPoint3D(x1, y1, imageObject, &X1,&Y1,&Z1);
    flag2 = processObject->CalcPoint3D(x2, y2, imageObject, &X2,&Y2,&Z2);
    if (flag1 && flag2) {   
      p.x = X1; p.y = Y1; p.z = Z1;
      PointMatrix[y1][x1] = p;
      
      p.x = X2; p.y = Y2; p.z = Z2;
      PointMatrix[y2][x2] = p;
    }    
  }
}

// ********************* FILE IO ********************* //
void StereoCam::SaveLeftImage(char *FileName) {
  leftdib->save_as_bin(std::string(FileName));
}

void StereoCam::SaveRightImage(char *FileName) {
  rightdib->save_as_bin(std::string(FileName));
}

void StereoCam::SaveDisparity(int x1, int y1, int x2, int y2, char *FileName) {
  FILE *file = fopen(FileName, "wt");  
  int x,y, yd, Ofs;
  int left = imageObject->dp.dleft, top = imageObject->dp.dtop;
  short disp; 

  // Clip rectangle to usable coords.
  if (x1 < left) x1 = left;
  if (y1 < top) y1 = top;
  
  yd = (y1 - top) * Width;
  for (y = y1; y <= y2; y++) {
    Ofs = yd + x1 - left;
    for (x = x1; x <= x2; x++) {    	
      disp = imageObject->disparity[ Ofs ];
      if (disp > 0) fprintf(file, "(%d %d) [%d]\n", x, y, disp);
      Ofs++;
    } // for x
    yd += Width;
  } // for y  
  
  fclose(file);
}

void StereoCam::SavePointMatrix(int x1, int y1, int x2, int y2, char *FileName) {
  FILE *file = fopen(FileName, "wt");
  int x,y; //, yd, Ofs;
  int left = imageObject->dp.dleft, top = imageObject->dp.dtop, count;
  Point3D p;
  // Clip rectangle to usable coords.
  if (x1 < left) x1 = left;
  if (y1 < top) y1 = top;
  
  // I could write the number of points here...
  // fprintf(file, "%d\n", TotalPoints3D );
  count = 0;  
  //yd = (y1 - top) * Width;
  for (y = y1; y <= y2; y++) {
    //Ofs = yd + x1 - left;
    for (x = x1; x <= x2; x++) {    	
      p = PointMatrix[y][x];
      if (p.z >= 0) {
        fprintf(file, "(%d %d) (%f %f %f)\n", x, y,  p.x, p.y, p.z);
        count++;
      }
      //Ofs++;
    } // for x
    //yd += Width;
  } // for y  
  fclose(file);
  
  std::cout << "Saved: " << count << " points" << std::endl;  
}

void StereoCam::LoadLeftImage(char *FileName) {
  leftdib->load_from_bin(std::string(FileName));
}

void StereoCam::LoadRightImage(char *FileName) {
  rightdib->load_from_bin(std::string(FileName));
}

void StereoCam::LoadDisparity(char *FileName) {
  FILE *file = fopen(FileName, "rt");  
  int x1,y1,x2,y2;
  int x,y;
  int left = RESLEFT(&svsParams), top = RESTOP(&svsParams);
  int disp; 

  // Load the coords.
  fscanf(file, "%d %d %d %d\n", &x1, &y1, &x2, &y2);

  // Clip rectangle to usable coords.
  if (x1 < left) x1 = left;
  if (y1 < top) y1 = top;

  while(!feof(file)) {
	
    fscanf(file, "(%d %d) [%d]\n", &x, &y, &disp);
    imageObject->disparity[(y-top) * Width + x - left] = (short) disp;
  }// while  

  fclose(file);
}

void StereoCam::LoadPointMatrix(char *FileName) {
  FILE *file = fopen(FileName, "rt");
  int x1,y1,x2,y2;
  int x,y,i; 
  int left = RESLEFT(&svsParams), top = RESTOP(&svsParams);
  Point3D p;

  ClearPointMatrix();
  // Load the coords.
  fscanf(file, "%d %d %d %d\n", &x1, &y1, &x2, &y2);

  // Clip rectangle to usable coords.
  if (x1 < left) x1 = left;
  if (y1 < top) y1 = top;
  
  // I could write the number of points here...
  // fprintf(file, "%d\n", TotalPoints3D );
  i = 0;
  while(!feof(file)) {
	
    fscanf(file, "(%d %d) (%f %f %f)\n", &x, &y,  &p.x, &p.y, &p.z);
    PointMatrix[y][x] = p;
	PointList[(y*Width) + x] = p;
	i++;
  }// while  
  TotalPoints3D = i;
}

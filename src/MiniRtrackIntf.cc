#include "MiniRtrackIntf.h"

/*
  After the tracking is done, the corresponding corners are in:
  Corner c1 = MiniRtrack::FeaturePairs[i].First;
  Corner c2 = MiniRtrack::FeaturePairs[i].Current;

  The number of tracks is placed in:  
  MiniRtrack::nFeaturePairs
  
  If a corner i becomes invalid after a tracking step, the coords of MiniRtrack::FeaturePairs[i].First.x and y become -1
*/

void rtrack(double d_soglia, int d_wsize, int d_monitor,
            int d_numframes, smart<TDib> *Images) {
  int ncol = Images[0]->get_width();
  int nrow = Images[0]->get_height();
  //int size = ncol*nrow;
  unsigned char **RawImages, *ptr;
  
  RawImages = new unsigned char*[d_numframes];
  for (register int i = 0; i < d_numframes; i++) {
    //RawImages[i] = new unsigned char[size];
    ptr = Images[i]->get_grayscale_raw_data();
    //for (register int j = 0; j < size; j++)
    RawImages[i] = ptr;
  }

  MiniRtrack::nFeaturePairs = 0;
  MiniRtrack::rtrack(d_soglia, d_wsize, d_monitor, d_numframes, ncol, nrow, RawImages);
  
  for (register int i = 0; i < d_numframes; i++)
    delete[] RawImages[i];
  delete[] RawImages;
}

void StartProgressiveTrack(double d_soglia, int d_wsize, int d_monitor,
                           smart<TDib> Image1, smart<TDib> Image2) {
  int ncol = Image1->get_width();
  int nrow = Image1->get_height();
  //int size = ncol*nrow;
  unsigned char *ptr1, *ptr2;

  ptr1 = Image1->get_grayscale_raw_data();
  ptr2 = Image2->get_grayscale_raw_data();

  MiniRtrack::nFeaturePairs = 0;
  MiniRtrack::StartProgressiveTrack(d_soglia, d_wsize, d_monitor, ncol, nrow, ptr1, ptr2);
  
  delete[] ptr1;
  delete[] ptr2;
}

void ProgressiveTrack(smart<TDib> NewImage) {
  int ncol = NewImage->get_width();
  int nrow = NewImage->get_height();
  //int size = ncol*nrow;
  unsigned char *ptr = NewImage->get_grayscale_raw_data(); 
  
  MiniRtrack::ProgressiveTrack(ncol, nrow, ptr);
  
  delete[] ptr;
}

void StopProgressiveTrack() {
  MiniRtrack::StopProgressiveTrack();
}

void SetBounds(int x1, int y1, int x2, int y2){
  MiniRtrack::SetBounds(x1,y1,x2,y2);
}

/*
  After the tracking is done, the corresponding corners are in:
  Corner c1 = MiniRtrackR::FeaturePairs[i].First;
  Corner c2 = MiniRtrackR::FeaturePairs[i].Current;

  The number of tracks is placed in:  
  MiniRtrackR::nFeaturePairs
  
  If a corner i becomes invalid after a tracking step, the coords of MiniRtrackR::FeaturePairs[i].First.x and y become -1
*/

void rtrackR(double d_soglia, int d_wsize, int d_monitor,
            int d_numframes, smart<TDib> *Images) {
  int ncol = Images[0]->get_width();
  int nrow = Images[0]->get_height();
  //int size = ncol*nrow;
  unsigned char **RawImages, *ptr;
  
  RawImages = new unsigned char*[d_numframes];
  for (register int i = 0; i < d_numframes; i++) {
    //RawImages[i] = new unsigned char[size];
    ptr = Images[i]->get_grayscale_raw_data();
    //for (register int j = 0; j < size; j++)
    RawImages[i] = ptr;
  }

  MiniRtrackR::nFeaturePairsRight = 0;
  MiniRtrackR::rtrackR(d_soglia, d_wsize, d_monitor, d_numframes, ncol, nrow, RawImages);
  
  for (register int i = 0; i < d_numframes; i++)
    delete[] RawImages[i];
  delete[] RawImages;
}

void StartProgressiveTrackR(double d_soglia, int d_wsize, int d_monitor,
                           smart<TDib> Image1, smart<TDib> Image2) {
  int ncol = Image1->get_width();
  int nrow = Image1->get_height();
  //int size = ncol*nrow;
  unsigned char *ptr1, *ptr2;

  ptr1 = Image1->get_grayscale_raw_data();
  ptr2 = Image2->get_grayscale_raw_data();

  MiniRtrackR::nFeaturePairsRight = 0;
  MiniRtrackR::StartRightProgressiveTrack(d_soglia, d_wsize, d_monitor, ncol, nrow, ptr1, ptr2);
  
  delete[] ptr1;
  delete[] ptr2;
}

void ProgressiveTrackR(smart<TDib> NewImage) {
  int ncol = NewImage->get_width();
  int nrow = NewImage->get_height();
  //int size = ncol*nrow;
  unsigned char *ptr = NewImage->get_grayscale_raw_data(); 
  
  MiniRtrackR::RightProgressiveTrack(ncol, nrow, ptr);
  
  delete[] ptr;
}

void StopProgressiveTrackR() {
  MiniRtrackR::StopRightProgressiveTrack();
}

void SetBoundsR(int x1, int y1, int x2, int y2){
  MiniRtrackR::SetRightBounds(x1,y1,x2,y2);
}

#ifndef MINI_RTRACK_INTF
#define MINI_RTRACK_INTF

/*
  After the tracking is done, the corresponding corners are in:
  Corner c1 = MiniRtrack::FeaturePairs[i].First;
  Corner c2 = MiniRtrack::FeaturePairs[i].Current;

  The number of tracks is placed in:  
  MiniRtrack::nFeaturePairs
  
  If a corner i becomes invalid after a tracking step, the coords of MiniRtrack::FeaturePairs[i].First.x and y become -1
*/

namespace MiniRtrackR {
  extern "C" {
    #include "rtrack_pub/minirtrackR.h"
//    #include "/home/jortegon/RobotCamara/common/rtrack_pub/minirtrackR.h"
  }
}

namespace MiniRtrack {
  extern "C" {
    #include "rtrack_pub/minirtrack.h"
//    #include "/home/jortegon/RobotCamara/common/rtrack_pub/minirtrack.h"
  }
}


#include "smart.h"
#include "dib.h"

void rtrack(double d_soglia, int d_wsize, int d_monitor,
            int d_numframes, smart<TDib> *Images);
void StartProgressiveTrack(double d_soglia, int d_wsize, int d_monitor,
                           smart<TDib> Image1, smart<TDib> Image2);
void ProgressiveTrack(smart<TDib> NewImage);
void StopProgressiveTrack();

void SetBounds(int x1, int y1, int x2, int y2);

void rtrackR(double d_soglia, int d_wsize, int d_monitor,
            int d_numframes, smart<TDib> *Images);
void StartProgressiveTrackR(double d_soglia, int d_wsize, int d_monitor,
                           smart<TDib> Image1, smart<TDib> Image2);
void ProgressiveTrackR(smart<TDib> NewImage);
void StopProgressiveTrackR();

void SetBoundsR(int x1, int y1, int x2, int y2);
#endif


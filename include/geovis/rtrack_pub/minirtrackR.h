#ifndef MINI_RTRACKR_H
#define MINI_RTRACKR_H

#define MAXFEAT 1000
#define NOSELECTED 0
#define SELECTED 1

struct Corner {
  double x,y, dx,dy;
};

struct FeaturePair {
  struct Corner First;
  struct Corner Current;
  int selected4est3D;
};

//LEFT CAMERA

extern struct FeaturePair FeaturePairsRight[MAXFEAT];
extern int nFeaturePairsRight;
extern float Rbx1, Rby1, Rbx2, Rby2;

void rtrackR(double d_soglia, int d_wsize, int d_monitor,
            int d_numframes, int d_ncol, int d_nrow, unsigned char **Images); 

void StartRightProgressiveTrack(double d_soglia, int d_wsize, int d_monitor,
            			   int d_ncol, int d_nrow, unsigned char *Image1, unsigned char *Image2);
void RightProgressiveTrack(int ncol, int nrow, unsigned char *NewImg);
void StopRightProgressiveTrack();

void SetRightBounds(int x1, int y1, int x2, int y2);

#endif



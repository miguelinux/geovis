#ifndef MINI_RTRACK_H
#define MINI_RTRACK_H

#define MAXFEAT 1000

struct Corner {
  double x,y, dx,dy;
};

struct FeaturePair {
  struct Corner First;
  struct Corner Current;
  int selected4est3D;	  
};

extern struct FeaturePair FeaturePairs[MAXFEAT];
extern int nFeaturePairs;
extern float bx1, by1, bx2, by2;

void rtrack(double d_soglia, int d_wsize, int d_monitor,
            int d_numframes, int d_ncol, int d_nrow, unsigned char **Images); 

void StartProgressiveTrack(double d_soglia, int d_wsize, int d_monitor,
            			   int d_ncol, int d_nrow, unsigned char *Image1, unsigned char *Image2);
void ProgressiveTrack(int ncol, int nrow, unsigned char *NewImg);
void StopProgressiveTrack();

void SetBounds(int x1, int y1, int x2, int y2);
#endif

#ifndef MINI_RTRACKL_H
#define MINI_RTRACKL_H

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

extern struct FeaturePair FeaturePairsLeft[MAXFEAT];
extern int nFeaturePairsLeft;
extern float Lbx1, Lby1, Lbx2, Lby2;

void rtrack(double d_soglia, int d_wsize, int d_monitor,
            int d_numframes, int d_ncol, int d_nrow, unsigned char **Images); 

void StartLeftProgressiveTrack(double d_soglia, int d_wsize, int d_monitor,
            			   int d_ncol, int d_nrow, unsigned char *Image1, unsigned char *Image2);
void LeftProgressiveTrack(int ncol, int nrow, unsigned char *NewImg);
void StopLeftProgressiveTrack();

void SetLeftBounds(int x1, int y1, int x2, int y2);

#endif

/*
  This class is intended to provide all the services of the robot including:
  1. Laser
  2. Sonar
  3. StereoCam
  4. DPPTU
  5. Robotic Arm Control
  6. OmniCam
*/
#ifndef geometer_h
#define geometer_h

#include <vector>
#include <ArRobot.h>
#include <ArSick.h>
#include <ArP2Arm.h>    // Aria_1.3
#include "LaserLines.h"
#include "StereoCam.h"
#include "DPPTU.h"
//#include <ArDPPTU.h> // Aria_2.0
#include "ReProjector.h"
#include "BodyEye.h"
#include "line3d.h"
#include "Corner.h"
#include "Match.h"

#include <gdk/gdkkeysyms.h>
#include <geovis/GlGeometer.h>

#define TRANS_VEL_MAX 200

// The states for TrackSM
#define TRACK_NULL_ST 0
#define TRACK_START_ST 1
#define TRACK_FIRST_MATCH_ST 2
#define TRACK_N_STEP_ST 3

// The states for AutoNavFSM
#define AUTONAV_IDLE_ST 0
#define AUTONAV_ADV_ST 1
#define AUTONAV_TURN_ST 2

// The states for AutoMapFSM
#define AUTOMAP_IDLE_ST 0
#define AUTOMAP_ADV_ST 1
#define AUTOMAP_TURN_ST 2

// The states for AutoMap2FSM
#define AUTOMAP2_IDLE_ST 3
#define AUTOMAP2_START_ST 4
#define AUTOMAP2_CONT_ST 5


#define MAX_RANG_LASER 8000

class Geometer {
	public:
	    // ****************** VARS ****************** //
		ArRobot robot;
		ArP2Arm arm;  // Aria_1.3
		ArSick sick;
		DPPTU *dpptu;
		//ArDPPTU *dpptu;  // Aria_2.0
		StereoCam *stereocam;
		ReProjector reprojector;
		BodyEye bodyeye;
		double LaserLineThreshold;
		bool paused;

		GlGeometer glGeometer;
		
		// ****************** INIT ****************** //
		Geometer( bool useSimulator  );
		~Geometer();		
		
		// ****************** GENERAL PURPOSE FUNCTIONS ****************** //
		bool connect_robot();		
		void disconnect_robot();
		bool isRobotConnected()	{	return robot_connected;	}
		
		// ****************** LASER FUNCTIONS ****************** //
		bool connect_laser();
		void disconnect_laser();
		bool isLaserConnected()	{	return laser_connected;	}
		
		bool getLaserReadings(ArPose& poseTaken, vector<ArPose>& readings, vector<ArPose>& readingsGlobal);
		bool saveLaserReadings(const char *FileName);
		std::list<ArPoseWithTime *> *get_laser_readings(ArPose& poseTaken, bool local ); // Aria_1.3
		std::vector<LaserLines::Line> getLaserLines(double THRESHOLD, int MinPoints = 10, bool DoFit = true);
		//std::vector<LaserLines::Line> getLaserLines(double THRESHOLD, int MinPoints , bool DoFit );
		// Parses through the vector of points 'readings' and gets the next possible direction of travel
		//void GetTravelDirection(vector<ArPose>& readings, double &MaxX, double &MaxY);
		// Returns true if there is a nearby obstacle
		//bool IsCloseToObstacle(vector<ArPose> &readings);
		bool IsCloseToObstacle() { return CloseToObstacle; }
		// Transforms the 2D lines into 3D robot-centered lines for fusion with other 3D scenes
		std::vector<Line3D> LaserRobotTransform(std::vector<LaserLines::Line> &lines);
				
		// ****************** ARM CONTROL FUNCTIONS ****************** //
		bool connect_arm();
		void disconnect_arm();
		bool isArmConnected() { return arm_connected; }
		
		void ArmStretch();
		void ArmRetract();
		
		// ****************** DPPTU CONTROL FUNCTIONS ****************** //
		bool connect_dpptu();
		void disconnect_dpptu();
		bool isDPPTUConnected() { return dpptu_connected; }
		
		// ****************** STEREO FUNCTIONS ****************** //
		bool connect_stereo();
		void disconnect_stereo();
		bool isStereoConnected() { return stereo_connected; }
		
		// Loads the parameter file for both stereocam and the reprojector
		bool load_stereo_param_file( char *FileName );
		// Converts a point in the stereo's frame into the Robot's coord sys, it automatically reads the angles in the DPPTU
		// to perform the correction
		clifford EyeRobotTransform(clifford P);
		// Converts an array of points from the camera coord sys into the robot's sys. It automatically reads the Pan-Tilt angles
		// from the DPPTU if connected
		void EyeRobotTransform(clifford *P, int nPoints);
		
		// ****************** MOTION CONTROL FUNCTIONS ****************** //
	private:
  	  int NumberOfTrackedLines;
  	  double MinTrackedLineSize; // From the set of tracked lines, stores the smallest segment size
  	  
		// Auto-Motion estimation
		void ReadFirstLines();
    	void ReadNextLines();
    	void DoFirstTrack();
    	void DoNthTrack();    	
    	// Estimates the motion according to the current tracked lines, returns false if too few lines were tracked to perform an estimation    	
    	bool DoLaserLineMotionEstimation();
    	
    public:    
        // The lines used for tracking and motion estimation
    	Match::LineParams La[MAX_LINE_MATCHES], Lb[MAX_LINE_MATCHES];
    	// The number of lines stored
    	int nLa, nLb;
    	// The 3D Line map
    	std::vector<Line3D> Line3DVector;
    	// The path
    	std::vector<Point3D> RobotPathVector;

		// This method normalizes a line in order to improve the performance of the motion estimation algorithm
    	clifford NormalizeLine( clifford LTemp );
    	
    	clifford EstimateMotionFromOdometry( ArPose Last, ArPose Cur );
    	
    	void StartLaserLineTracking();
    	void StopLaserLineTracking();
    	// Perform a tracking step and estimate the motion
    	void TrackStep();
    	// Returns whether or not tracking is on
    	bool DoingTracking();
    	// Returns true if the first estimation is ready
    	bool IsMotionEstimationReady() { return MotionEstimationReady; }
    	// Returns the number of lines succesfully tracked until now
    	int GetNumberOfTrackedLines() { return NumberOfTrackedLines; }
    	// Returns the smallest segment from the set of tracked line segments
    	double GetMinTrackedLineSize() { return MinTrackedLineSize; }    	// Returns
    	// Returns the most recent estimated motor
    	clifford GetEstimatedMotionMotor();
    	clifford GetOdoMotionMotor();
    	clifford GetGlobalMotionMotor();
    	void SetGlobalMotionMotor( clifford x );
    	// Stops the robot, stops tracking and stops autonav
    	void AbortControl(); 

		// ************ Auto-Navigation ************ //
		void StartAutoNav();
		void AutoNavStep();
		void StopAutoNav();
		double GetNewTravelAngle();
		void CalcIntersection( Corner O1, Corner O2, double DirX, double DirY, 
							   LaserLines::Line line, Corner &corner1, Corner &corner2 );
		void CalcCollisionPoints( double DirX, double DirY, std::vector<LaserLines::Line> lines, 
								  Corner &inters1, Corner &inters2 );
		void CalcCollisionPoints( LaserLines::Line PrevLine, LaserLines::Line NextLine, double DirX, double DirY, 
								  Corner &corner1, Corner &corner2 );
		void FindGaps( std::vector<LaserLines::Line> &lines, double &TravelX, double &TravelY );
		
		// ************** Auto-Map Building ************* //
		void StartAutoMap(bool Reset = false );
		//void StartAutoMap(bool Reset );
		// Returns true if a new laser scene was added
		bool AutoMapSubStep();
		// Returns true if a new laser scene was added
		bool AutoMapStep();
		void StopAutoMap();
		
		Line3D FuseLaserLines( Line3D L1, Line3D L2 );
		void RegisterAgainstMap( std::vector<LaserLines::Line> NewLines );
		void AddLaserLineSceneToMap();
		void AddCurrentRobotPath();

		// *** Mike ***
		// Function to control robot by keyboard
		gint keyPressed(GdkEventKey* key, bool continuous=true);
		bool usaSim() { return useSim; };

		// ****************** PRIVATE SECTION ****************** //
	private:
		bool useSim, CloseToObstacle, MotionEstimationReady;
		bool laser_connected, robot_connected, arm_connected, dpptu_connected, stereo_connected;
		// The FSM for the auto-nav and its associated states		
		int AutoNavFSM, TrackSM, AutoMapFSM, AutoMap2FSM;
		// Poses for motion estimation from odometry
		ArPose LastPose, CurPose;
		clifford OdoMotion;

		// *** Mike ***
		int curVel; // current velocity of the robot
};
#endif 


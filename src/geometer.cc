#include <iostream>

#include <ArSerialConnection.h>
#include <ArTcpConnection.h>
#include <ariaUtil.h>
#include <Aria.h>
#include "geometer.h"
#include "MotionEst.h"

#include "Corner.h"

// The estimated local motion motor. Modified each time tracking is performed
clifford EstMotionMotor(dim_of_algebra);
// A motor that holds the previous motions of the robot. This motor is modified each time the robot moves.
clifford GlobalMotionMotor(dim_of_algebra);

// ****************** GENERAL PURPOSE FUNCTIONS ****************** //

Geometer::Geometer( bool useSimulator ) {
	InitG410();
	Aria::init();	
	useSim = useSimulator;
	robot.addRangeDevice(&sick);
	sick.setMaxRange(8000);	//	needed to initialize because it is known by default
	robot.setCycleTime(50);
	laser_connected = false;
	robot_connected = false;
	arm_connected = false;
	stereo_connected = false;
	dpptu_connected = false;
	CloseToObstacle = false;
	stereocam = 0;
	dpptu = 0;
	paused = true;
	
	LaserLineThreshold = 50;
	MotionEstimationReady = false;
	
	// FSMs
	TrackSM = TRACK_NULL_ST;
	AutoNavFSM = AUTONAV_IDLE_ST;	
	AutoMapFSM = AUTOMAP2_IDLE_ST;
	AutoMap2FSM = AUTOMAP2_IDLE_ST;
	
	GlobalMotionMotor = 1*e0; // Identity rotor
	std::cerr << "GlobalMotionMotor: " << GlobalMotionMotor << std::endl;
	Line3DVector.clear();
	// Initialize path to origin

	RobotPathVector.clear();
	Point3D P;	
    P.x = 0; P.y = 500; P.z = 0;
	RobotPathVector.push_back( P );

	// *** Mike ***
	curVel=0;
}

Geometer::~Geometer() {	

	if ( stereo_connected ) {
		disconnect_stereo();
	}

	if ( laser_connected )	{
		sick.stopRunning();
		disconnect_laser();
	}
	
	if ( dpptu_connected ) {
		disconnect_dpptu();
	}
	
	if ( arm_connected ) {
		disconnect_arm();
	}
	
	if ( robot_connected )	{		
		robot.stopRunning();
		disconnect_robot();	
	}
    
	Aria::shutdown();
}

bool Geometer::connect_robot() {
	ArDeviceConnection *con;

	if ( robot_connected )	{
		std::cerr << "robot already connected" << std::endl;
		return false;
	}
	if ( useSim )	{
		std::cerr << "Connecting to simulator through tcp" << std::endl;
		ArTcpConnection *tcpCon = new ArTcpConnection;		
		tcpCon->setPort();
		con = tcpCon;
	}	else	{
		std::cerr << "Could not connect to simulator, connecting to robot through serial" << std::endl;
		ArSerialConnection *serCon = new ArSerialConnection;
		serCon->setPort();
		con = serCon;
	}
	robot.setDeviceConnection(con);
	if ( !robot.blockingConnect() )	{
		//Aria::shutdown();
		return false;
	}	
	robot_connected = true;
	robot.enableMotors();
	robot.comInt(ArCommands::SONAR, 0);	

	robot.runAsync(true);
	
	std::cerr << "Setting up maximum translational and rotational speeds" << std::endl;
    robot.lock();
    robot.setTransVelMax(TRANS_VEL_MAX); // Aria_1.3
    robot.setRotVelMax(30);  // Aria_1.3
    robot.unlock();
    
	return true;
}

void Geometer::disconnect_robot() {
	if ( !robot_connected )	{
		std::cerr << "not connected to robot" << std::endl;
		return;
	}
	robot.lock();  
	robot.disconnect();  
	robot_connected = false;
	robot.unlock();
}

// ****************** LASER FUNCTIONS ****************** //
bool Geometer::connect_laser() {
    if (!robot_connected) {
	    std::cerr << "Open connection to the robot first" << std::endl;
      return false;
    }
    
	ArSerialConnection *laserCon;

	if ( laser_connected )	{
		std::cerr << "laser already connected" << std::endl;
		return false;
	}
    laserCon = new ArSerialConnection;
	if ( !useSim ) {
   	 int ret;
	    std::string str;
    	if ( (ret = laserCon->open("/dev/ttyS2")) != 0 ) {
    		str = laserCon->getOpenMessage(ret);
    		printf("Open failed: %s\n", str.c_str());
    		Aria::shutdown();
    		return 1;
    	}
	} 
		
  sick.configure(useSim);
  sick.setDeviceConnection(laserCon);

  sick.runAsync();

  ArUtil::sleep(100);
  sick.lockDevice();
  sick.asyncConnect();
  sick.unlockDevice();
  while (!sick.isConnected())
    ArUtil::sleep(100);

  std::cerr << "Connected" << std::endl;
	
  laser_connected = true;
  return true;
}

void Geometer::disconnect_laser() {
	if ( !laser_connected )	{
		std::cerr << "not connected to laser" << std::endl;
		return;
	}
	sick.lockDevice();  // Aria_1.3
	sick.disconnect();
	laser_connected = false;
	sick.unlockDevice();  // Aria_1.3
}

/**
 * gets the readings from the laser in the local/global frame
 */
// *** Mike ***
//bool Geometer::getLaserReadings( ArPose& poseTaken, vector<ArPose>& readings )
bool Geometer::getLaserReadings( ArPose& poseTaken, vector<ArPose>& readings, vector<ArPose>& readingsGlobal)
{
	ArPose reading;
	
	sick.lockDevice();	  // Aria_1.3	
	const std::list<ArSensorReading *> *raw = sick.getRawReadings();  // Aria_1.3	
	sick.unlockDevice();  // Aria_1.3

	if ( raw == NULL )	{
		readings.clear();
		readingsGlobal.clear();
		return false;
	}
	poseTaken = robot.getPose();	
	readings.clear();
	readingsGlobal.clear();
	CloseToObstacle = false;
///**/	int kk=0;
	for ( std::list<ArSensorReading *>::const_iterator it = raw->begin();
			it != raw->end(); it++ )	{ // Aria_1.3
	   // Si el laser alcanzo su maxima medida no se toma en cuenta.
	   if ((*it)->getRange() < MAX_RANG_LASER  ) {
		reading.setTh( (*it)->getSensorTh() );
		reading.setX( (*it)->getRange()*(ArMath::cos( (*it)->getSensorTh() )) ); 
		reading.setY( (*it)->getRange()*(ArMath::sin( (*it)->getSensorTh() )) );
		readings.push_back( reading );
///		if( (*it)->getSensorTh() == 0) {
///			std::cerr << "R(0)= " << (*it)->getRange() << "    \t" << reading.getX() << ", " << reading.getY() << "  \t" <<  ((*it)->getX()) << ", " << ((*it)->getY()) << "           \r";
///		}
///**/	kk++;
///**/	printf("%3.0f = %5d ", (*it)->getSensorTh(), (*it)->getRange());
///**/	if((kk % 10) == 0) printf("\n");
		if (fabs(reading.getX()) < 380 && fabs(reading.getY()) < 380) CloseToObstacle = true;
		reading.setX( (*it)->getX() );
		reading.setY( (*it)->getY() );
		readingsGlobal.push_back( reading );
	   }
	}
///**/	printf("\n");
/**/	//system("clear");
	return true;
}

bool Geometer::saveLaserReadings(const char *FileName) {
	FILE *file = fopen(FileName, "wt");
	std::cerr << "Saving readings..." << std::endl;
	
	sick.lockDevice();	  // Aria_1.3	
	const std::list<ArSensorReading *> *raw = sick.getRawReadings();  // Aria_1.3	
	sick.unlockDevice();  // Aria_1.3

	if ( raw == NULL ) {
		fclose(file);
		return false;
    }
	
	double x,y;
	int Counter = 0;
	for ( std::list<ArSensorReading *>::const_iterator it = raw->begin(); it != raw->end(); it++ )	{ // Aria_1.3
		//reading.setTh( (*it)->getSensorTh() );
		x = ( (*it)->getRange()*(ArMath::cos( (*it)->getSensorTh() )) ); 
		y = ( (*it)->getRange()*(ArMath::sin( (*it)->getSensorTh() )) );
		fprintf( file, "%f %f\n", (float )x, (float )y );
		Counter++;
	}
	
    fclose(file);
    std::cerr << "File: " << FileName << " created, " << Counter << " points written" << std::endl;
	return true;
}

std::list<ArPoseWithTime *> *Geometer::get_laser_readings( ArPose& poseTaken, bool local = false) // Aria_1.3 
{
	std::list<ArPoseWithTime *> *readings = NULL;    // Aria_1.3
	ArRangeBuffer *buffer;
	ArTransform transform;

	sick.lockDevice();  // Aria_1.3
	buffer = sick.getCurrentRangeBuffer();
	if ( buffer != NULL )	{
		poseTaken = buffer->getPoseTaken();  // Aria_1.3
		//poseTaken = geometer.robot.getPose();
		if ( local )	{
			transform = robot.getToLocalTransform();	//	apply transform to local coordinates
			buffer->applyTransform(transform);
		}
		readings = buffer->getBuffer();		
	}
	sick.unlockDevice();  // Aria_1.3
	
	return readings;
}

//std::vector<LaserLines::Line> Geometer::getLaserLines(double THRESHOLD, int MinPoints = 10, bool DoFit = true) {
std::vector<LaserLines::Line> Geometer::getLaserLines(double THRESHOLD, int MinPoints, bool DoFit) {
  // Gets the current readings as lines
  ArPose poseTaken;
  vector<ArPose> readings;
  vector<ArPose> readingsGlobal;
  vector<Corner> corners;
  corners.clear();
  Corner c1;
  ArPose pose1;

  std::vector<LaserLines::Line> lines;
  lines.clear();
  if ( getLaserReadings( poseTaken, readings, readingsGlobal ) ) {
        
    for (register unsigned int i = 0; i < readings.size(); i++) {
      pose1 = readings[i];
      //pose1 = readingsGlobal[i];
      c1.x = pose1.getX(); 
      c1.y = pose1.getY();

      corners.push_back(c1);
    }
    
    if ( !readings.empty() ) {
    //if ( !readingsGlobal.empty() ) {}
      lines = LaserLines::extractLines( corners, THRESHOLD, 15, 300 );
      
      std::vector<LaserLines::Line>::iterator it = lines.begin(); 
      while (it != lines.end()) {
        if (it->nPoints <= MinPoints)
          lines.erase(it);
        else
          it++;
      }
      
      if (DoFit) LaserLines::CorrectCorners( lines );      

    }
  }
  return lines;
}

/*
// Parses through the vector of points and gets the next possible direction of travel
void Geometer::GetTravelDirection(vector<ArPose>& readings, double &MaxX, double &MaxY) {
  ArPose point;
  double x,y, MaxMag = -1, CurMag;
  
  for (register unsigned int i = 0; i < readings.size(); i++) {
    point = readings[i];
    x = point.getX();
    y = point.getY();
    CurMag = sqrt(x*x + y*y);
    if (CurMag > MaxMag) {
      MaxMag = CurMag;
      MaxX = x; MaxY = y;
    }
  }
}
*/

/*
bool Geometer::IsCloseToObstacle(vector<ArPose> &readings) {
  ArPose point;
  double x,y;
  
  for (register unsigned int i = 0; i < readings.size(); i++) {
    point = readings[i];
    x = point.getX(); y = point.getY();
    if (fabs(x) < 600 || fabs(y) < 600) return true;
  }
  return false;
}
*/

std::vector<Line3D> Geometer::LaserRobotTransform(std::vector<LaserLines::Line> &lines) {
  LaserLines::Line L;
  Line3D L3D;
  std::vector<Line3D> result;
  result.clear();
  
  // Final Laser calibration: (-104.884, 47.153)
  // Final Laser calibration: (-90.9993, 52.8296)
  for (register unsigned int i = 0; i < lines.size(); i++) {
    L = lines[i];
    L3D.p1.z = L.p1.x + 100; // Add center of rotation displacement
    L3D.p1.x = - (L.p1.y +  50);
    L3D.p1.y = 270;
    
    L3D.p2.z = L.p2.x + 100; // Add center of rotation displacement
    L3D.p2.x = - (L.p2.y +  50);
    L3D.p2.y = 270;
    result.push_back(L3D);
  }
  return result;
}

// ****************** ARM CONTROL FUNCTIONS ****************** //
bool Geometer::connect_arm() {
  if (!robot_connected) {
	  std::cerr << "Open connection to the robot first" << std::endl;
    return false;
  }
  
  if (arm_connected) {
	  std::cerr << "Arm already open" << std::endl;
    return false;
  }
  
  std::cerr << "Opening connection to the arm" << std::endl;
  
  arm.setRobot(&robot);
  if (arm.init() != ArP2Arm::SUCCESS) {   // Aria_1.3
	  std::cerr << "Arm init failed" << std::endl;
    return false;
  }

  ArUtil::sleep(100);
  arm.powerOn();
  ArUtil::sleep(100);
  
  arm_connected = true;
  return true;
}

void Geometer::disconnect_arm() {
  if (!arm_connected) return;
  
  std::cerr << "Parking arm" << std::endl;
  arm.park();
  arm_connected = false;
}

void Geometer::ArmStretch() {
	std::cerr << "Stretching arm" << std::endl;
  arm.moveToTicks(2, 150);
  arm.moveToTicks(3, 92);
  arm.moveToTicks(4, 136);
  arm.moveToTicks(5, 130);
}

void Geometer::ArmRetract() {
	std::cerr << "Retracting arm" << std::endl;
  arm.home();
}

// ****************** DPPTU CONTROL FUNCTIONS ****************** //
bool Geometer::connect_dpptu() {
  if ( !useSim )	{
    dpptu = new DPPTU();
    //dpptu = new ArDPPTU(&robot); // Aria_2.0
    dpptu->resetCalib();
    dpptu_connected = true;
  }
  return dpptu_connected;
}

void Geometer::disconnect_dpptu() {
  if (!dpptu_connected) return;
  if (useSim) { dpptu_connected = false; return; }
  
  dpptu->tilt(0);
  dpptu->pan(0);
  dpptu_connected = false;
  delete dpptu; 
}

// ****************** STEREO FUNCTIONS ****************** //
bool Geometer::connect_stereo() {
  if (stereocam == 0) stereocam = new StereoCam(320,240);
  // Open the camera
  stereocam->OpenDevice();
  stereocam->StartContinuous();
 
  stereo_connected = true;
  return stereo_connected;
}

void Geometer::disconnect_stereo() {
  stereocam->StopContinuous();
  stereocam->CloseDevice();
  stereo_connected = false;
  delete stereocam;
  stereocam = 0;
}

// Loads the parameter file for both stereocam and the reprojector
bool Geometer::load_stereo_param_file( char *FileName ) {
  if (stereocam == 0) {
	  std::cerr << "Open camera first" << std::endl;
    return false;
  }
  
  stereocam->LoadParameterFile( FileName );
  reprojector.LoadFile( FileName );
  return true;
}

clifford Geometer::EyeRobotTransform(clifford P) {
  //clifford P = p.x*e1 + p.y*e2 + p.z*e3 + ee;  
  //P.normalizeE();
  
  double PanRadians = 0, TiltRadians = 0;
  if (!useSim && dpptu_connected) {

    PanRadians = dpptu->getPanInDegrees();
    TiltRadians = dpptu->getTiltInDegrees();    
    
    //PanRadians = dpptu->getPan() * 0.05142855555555;  // Aria_2.0
    //TiltRadians = dpptu->getTilt() * 0.05142855555555; // Aria_2.0

    std::cerr << "Pan: " << PanRadians << std::endl;
    std::cerr << "Tilt: " << TiltRadians << std::endl;
    PanRadians *= PI/180.0;
    TiltRadians *= PI/180.0;
  } else {
    // std::cerr << "WARNING: DPPTU unavailable, assuming Pan and Tilt = 0";
  }  

  //clifford Q = bodyeye.EyeBodyTransform( P, TiltRadians, PanRadians, GlobalDistance, GlobalAngle );
  clifford Q = P;
  bodyeye.EyeBodyTransform( &Q, 1, TiltRadians, PanRadians );  
  //std::cerr << "(After Body-Eye Calibration) Q = " << Q << std::endl;
  
  /*
  // Correct position in order to use the arm
  if (DoCorrection) {
    //Q = Q - 480*e1 - 150*e2;
    Q = Q - 480*e1 - 190*e2;
    // Change coords for the robot's base
    double x = Q.get(1), y = Q.get(2);
  }
  */
  return Q;
}

void Geometer::EyeRobotTransform(clifford *P, int nPoints) {
  double PanRadians = 0, TiltRadians = 0;
  if (!useSim && dpptu_connected) {

    PanRadians = dpptu->getPanInDegrees();
    TiltRadians = dpptu->getTiltInDegrees();    

    //PanRadians = dpptu->getPan() * 0.05142855555555;  // Aria_2.0
    //TiltRadians = dpptu->getTilt() * 0.05142855555555; // Aria_2.0

    std::cerr << "Pan: " << PanRadians << std::endl;
    std::cerr << "Tilt: " << TiltRadians << std::endl;
    PanRadians *= PI/180.0;
    TiltRadians *= PI/180.0;
  } else {
	  std::cerr << "WARNING: DPPTU unavailable, assuming Pan and Tilt = 0";
  }    

  bodyeye.EyeBodyTransform( P, nPoints, TiltRadians, PanRadians );  
}

// ****************** MOTION CONTROL FUNCTIONS ****************** //
// Reads the original set of lines to perform tracking and matching
void Geometer::ReadFirstLines() {
  // Read the lines from the laser
  std::vector<LaserLines::Line> lines = getLaserLines( LaserLineThreshold );
  LaserLines::Line line;
  Corner c1, c2;
  
  nLa = 0;
  for (register unsigned int i = 0; i < lines.size(); i++) {
    line = lines[i];
    c1.x = line.p1.x;
    c1.y = line.p1.y;
    
    c2.x = line.p2.x;
    c2.y = line.p2.y;
    La[nLa++] = Match::GetLineParameters( c1, c2 );
  }
}

// Reads the following set of lines to perform tracking and matching, this ranges from the
// second to the nth set of lines
void Geometer::ReadNextLines() {
  // Read the lines from the laser
  std::vector<LaserLines::Line> lines = getLaserLines( LaserLineThreshold );
  LaserLines::Line line;
  Corner c1, c2;
  
  nLb = 0;
  for (register unsigned int i = 0; i < lines.size(); i++) {
    line = lines[i];
    c1.x = line.p1.x;
    c1.y = line.p1.y;
    
    c2.x = line.p2.x;
    c2.y = line.p2.y;    
    Lb[nLb++] = Match::GetLineParameters( c1, c2 );
  }
  // Try to free up some memory.
  lines.clear();
}

void Geometer::DoFirstTrack() {
  // Use the lines already stored to perform the first track
  Match::MatchLinesWMatrix( La, nLa, Lb, nLb, 5.0 );
}

void Geometer::DoNthTrack() {
  ReadNextLines();
  // Use the lines just read to perform a tracking...
  NumberOfTrackedLines = Match::TrackLinesWMatrix( Lb, nLb, 5.0 );
}

clifford Geometer::NormalizeLine( clifford LTemp ) {
  // Get the point on the line which is closest to the origin
  clifford Dir = pdotEB( LTemp ); Dir.norm();
  clifford P = dot( Dir, LTemp ); P.normalizeE();
  // Generate the momentum of the line
  clifford M = P ^ Dir;
  // Create the new line
  return Dir + M;
}

clifford Geometer::EstimateMotionFromOdometry( ArPose Last, ArPose Cur ) {
  //std::cerr << "Last: (" << Last.getX() << ", " << Last.getY() << ") " << Last.getTh() << std::endl;
  //std::cerr << "Cur: (" << Cur.getX() << ", " << Cur.getY() << ") " << Cur.getTh() << std::endl;
  // Produce the points on the first position
  clifford P[4], Q[4];
  double X,Y;
  double LastTh = Last.getTh(), CurTh = Cur.getTh();
  double LastX = Last.getX(), LastY = Last.getY();
  double CurX = Cur.getX(), CurY = Cur.getY();
  double LastRad = LastTh * 0.01745, sinLast = sin(LastRad), cosLast = cos(LastRad);
  double CurRad = CurTh * 0.01745, sinCur = sin(CurRad), cosCur = cos(CurRad);
  
  // Generate points on the last position
  P[0] = LastX*e1 + LastY*e2 + ee;
  X = LastX + 300*cosLast;
  Y = LastY + 300*sinLast;
  P[1] = X*e1 + Y*e2 + ee;
  P[2] = (X - 300*sinLast)*e1 + (Y + 300*cosLast)*e2 + ee;
  P[3] = (X + 300*sinLast)*e1 + (Y - 300*cosLast)*e2 + ee;
  
  // Generate corresponding points in new position
  Q[0] = CurX*e1 + CurY*e2 + ee;
  X = CurX + 300*cosCur;
  Y = CurY + 300*sinCur;
  Q[1] = X*e1 + Y*e2 + ee;
  Q[2] = (X - 300*sinCur)*e1 + (Y + 300*cosCur)*e2 + ee;
  Q[3] = (X + 300*sinCur)*e1 + (Y - 300*cosCur)*e2 + ee;
  
  // Estimate the motion  
  Matrix<double> RotM(3,3), TransM(3,1);
  EstimateRotTrans(P, Q, 4, RotM, TransM);
  // Convert the matrices into motors
  clifford Rotor = makeRotor( RotM );
  clifford Trans = makeTranslator( TransM );
  
  //clifford M = inverse(Rotor*Trans);
  //clifford T = toAffine( inverse(M) * P[0] * M ); T.normalizeE();
  //std::cerr << "Q[0]: " << Q[0] << ", P'[0]: " << T << std::endl;
  
  //T = toAffine( inverse(M) * P[1] * M); T.normalizeE();
  //cerr << "Q[1]: " << Q[1] << ", P'[1]: " << T << std::endl;
  
  //T = toAffine( M * P[2] * inverse(M) ); T.normalizeE();
  //cerr << "Q[2]: " << Q[2] << ", P'[2]: " << T << std::endl;
  
  //T = toAffine( M * P[3] * inverse(M)) ; T.normalizeE();
  //cerr << "Q[3]: " << Q[3] << ", P'[3]: " << T << std::endl;
  
  return Rotor*Trans;
}

// Assumes there are meaningful lines already stored in Match::LineMatches
bool Geometer::DoLaserLineMotionEstimation() {  
  /*
    Perform Motion Estimation based on odometry data
  */
  CurPose = robot.getPose();
  OdoMotion = EstimateMotionFromOdometry( LastPose, CurPose );
  
  clifford L1[MAX_LINE_MATCHES], L2[MAX_LINE_MATCHES];
  int count = 0;
  Match::LinePair L;
  
  MinTrackedLineSize = 100000000;
  for (register int i = 0; i < Match::nLineMatches; i++) {
    L = Match::LineMatches[ i ];
    if (L.Current.Size > 0) {
	  // From the set of tracked lines, store the size of the smallest segment
      if (L.Current.Size < MinTrackedLineSize)
        L.Current.Size = MinTrackedLineSize;
        
 	 L1[count] = NormalizeLine( L.First.Line );
      L2[count] = NormalizeLine( L.Current.Line );
      count++;
    }
  }
  
  // Abort control if necessary  
  //if (ControlSM != C_INIT_ST && count < 3) {
  if (count == 0) {
	  std::cerr << "ABORTING CONTROL DUE TO LACK OF MEASURED LINES" << std::endl;
    AbortControl();
    return false;
  }

  EstMotionMotor = AnalyticalEstimateMotor(L1, L2, count);
		
  clifford EstAxis = MotorToLine( EstMotionMotor );  
  //cerr << "EstAxis direction: " << pdotEB(EstAxis) << std::endl;
  // Intersect this axis with the plane Z = 0
  clifford Phi = (ee) ^ (e1 + ee) ^ (e2 + ee);
  clifford X = meet(Phi, EstAxis); X.normalizeE();
  //cerr << "Intersection = " << X << std::endl;
  //lasercanvas->drawPoint( X.v[1], X.v[2], 1 );  
  
  /*
  if (DoingLaserCalibration) {
    RotCenterX = ((nCalibrationMeasurements * RotCenterX) + X.v[1]);
    RotCenterY = ((nCalibrationMeasurements * RotCenterY) + X.v[2]);
    nCalibrationMeasurements++;
    RotCenterX /= nCalibrationMeasurements;
    RotCenterY /= nCalibrationMeasurements;
    canvas1->drawPoint( RotCenterX, RotCenterY, 2 );
    cerr << "Avg Rot Center: (" << RotCenterX << ", " << RotCenterY << ")" << std::endl;
  }
  */
  MotionEstimationReady = true;
  return true;
}

void Geometer::StartLaserLineTracking() {
  TrackSM = TRACK_START_ST;
  nLa = nLb = NumberOfTrackedLines = 0;
  MotionEstimationReady = false;
}

void Geometer::StopLaserLineTracking() {
  TrackSM = TRACK_NULL_ST;
}

void Geometer::TrackStep() {
  //cerr << "START TrackStep" << std::endl;
  // The tracking state machine
  switch (TrackSM) {
    case TRACK_START_ST :
      ReadFirstLines();
      TrackSM = TRACK_FIRST_MATCH_ST;
      break;
    case TRACK_FIRST_MATCH_ST :
      ReadNextLines();
      DoFirstTrack();
      TrackSM = TRACK_N_STEP_ST;
      break;
    case TRACK_N_STEP_ST :
      DoNthTrack();
      DoLaserLineMotionEstimation();
      break;
  }
  //cerr << "END TrackStep" << std::endl;
}

bool Geometer::DoingTracking() {
  return (TrackSM == TRACK_N_STEP_ST);
}

clifford Geometer::GetEstimatedMotionMotor() { return EstMotionMotor; }
clifford Geometer::GetOdoMotionMotor() { return OdoMotion; }
clifford Geometer::GetGlobalMotionMotor() { return GlobalMotionMotor; }
void Geometer::SetGlobalMotionMotor( clifford x ) { GlobalMotionMotor = x; }
    	
void Geometer::AbortControl() {
  // Stop the robot
  robot.lock();
  robot.clearDirectMotion();
  robot.stop();
  robot.unlock();
  
  // Stop any autonavigation...
  StopAutoNav();    
  // Flush variables
  StopLaserLineTracking();
}
  
// ********************************************
// ************* AUTO-NAVIGATION **************
// ********************************************
void Geometer::StartAutoNav() {
  AutoNavFSM = AUTONAV_ADV_ST;
}

void Geometer::AutoNavStep() {
  switch (AutoNavFSM) {
    case AUTONAV_ADV_ST :
      if (IsCloseToObstacle()) {
        robot.lock();
        robot.clearDirectMotion();
        robot.stop();
        robot.unlock();
        // Turn into that direction
        //robot.setDeltaHeading( -25 );
        robot.setDeltaHeading( GetNewTravelAngle() );
        AutoNavFSM = AUTONAV_TURN_ST;
      } else {
        robot.move(50);
      }
      break;
    case AUTONAV_TURN_ST :
      if (robot.isHeadingDone()) {
        AutoNavFSM = AUTONAV_ADV_ST;
      }
      break;
  }
}

void Geometer::StopAutoNav() {
  AutoNavFSM = AUTONAV_IDLE_ST;
}

double Geometer::GetNewTravelAngle() {
  double TravelX, TravelY;
  std::vector<LaserLines::Line> lines = getLaserLines( LaserLineThreshold );
  FindGaps( lines, TravelX, TravelY );
  return atan2( TravelY, TravelX ) / 0.01745;
}

// Calcs the intersection of the lines parting from O1 and O2 with line
// O1 and O2 are two points at either side of the robot, these, together with [DirX,DirY] form a "tube"
void Geometer::CalcIntersection( Corner O1, Corner O2, double DirX, double DirY, 
								 LaserLines::Line line, Corner &corner1, Corner &corner2 ) {

  // Build a line passing through O1 with direction [DirX,DirY]
  // [ O1.x O1.y 1 ]
  // [ DirX DirY 0 ]
  double a1 = -DirY, b1 = DirX, c1 = O1.x*DirY-O1.y*DirX;
  
  // Build a line passing through O2 with direction [DirX,DirY]
  // [ O2.x O2.y  1 ]
  // [ DirX DirY 0 ]
  double a2 = -DirY, b2 = DirX, c2 = O2.x*DirY-O2.y*DirX;
  
  // Gen the equation for line:
  // [ line.p1.x  line.p1.y  1 ]
  // [ line.p2.x  line.p2.y  1 ]
  double a = line.p1.y - line.p2.y;
  double b = line.p2.x - line.p1.x;
  double c = line.p1.x*line.p2.y - line.p1.y*line.p2.x;  

  // Intersect the lines
  // [ a1  b1  c1 ]
  // [ a   b   c  ]
  double k = a1*b - b1*a;
  if (k == 0) {
    corner1.x = corner1.y = 0;
  } else {
    corner1.x = (b1*c - c1*b) / k;
    corner1.y = (c1*a - a1*c) / k;
  }
  
  // Intersect the lines
  // [ a2  b2  c2 ]
  // [ a   b   c  ]
  k = a2*b - b2*a;
  if (k == 0) {
    corner2.x = corner2.y = 0;
  } else {
    corner2.x = (b2*c - c2*b) / k;
    corner2.y = (c2*a - a2*c) / k;
  }
}

void Geometer::CalcCollisionPoints( double DirX, double DirY, std::vector<LaserLines::Line> lines, 
									   Corner &inters1, Corner &inters2 ) {
  LaserLines::Line line;
  
  // Using DirX and DirY as the direction of the target, find the perpendicular vector and two points at either side of the robot
  double D = sqrt(DirX*DirX + DirY*DirY);
  DirX /= D; DirY /= D;
  
  Corner O1,O2, temp1,temp2;
  double MinDist1 = 100000000, MinDist2 = 100000000, Dist;
  double x1,y1, x2,y2;
  // Perpendicular direction: [ -DirY, DirX ]
  O1.x = -DirY*350;
  O1.y =  DirX*350;
  
  O2.x =  DirY*350;
  O2.y = -DirX*350;
  
  for (register unsigned int i = 0; i < lines.size(); i++) {
    line = lines[i];
    // Calc the limits of the line
    if (line.p1.x < line.p2.x) {
      x1 = line.p1.x - 10; x2 = line.p2.x + 10; // The addition of a margin is to prevent near-zero errors
    } else {
  	x2 = line.p1.x - 10; x1 = line.p2.x + 10;
    }
    
    if (line.p1.y < line.p2.y) {
      y1 = line.p1.y - 10; y2 = line.p2.y + 10; // The addition of a margin is to prevent near-zero errors
    } else {
  	y2 = line.p1.y - 10; y1 = line.p2.y + 10;
    }
    
    CalcIntersection( O1,O2, DirX,DirY, line, temp1, temp2 );
    //lasercanvas->drawPoint( temp1.x, temp1.y, 1 );
    //lasercanvas->drawPoint( temp2.x, temp2.y, 1 );
    
    if (temp1.x > x1 && temp1.x < x2 &&
    	temp1.y > y1 && temp1.y < y2) {
    	// Calc the distance to the origin
    	Dist = sqrt(temp1.x*temp1.x + temp1.y*temp1.y);
    	if (Dist < MinDist1) {
    	  MinDist1 = Dist;
    	  inters1 = temp1;
    	}
    }
    if (temp2.x > x1 && temp2.x < x2 &&
    	temp2.y > y1 && temp2.y < y2) {
    	// Calc the distance to the origin
    	Dist = sqrt(temp2.x*temp2.x + temp2.y*temp2.y);
    	if (Dist < MinDist2) {
    	  MinDist2 = Dist;
    	  inters2 = temp2;
    	}
    }

  }  
}

void Geometer::CalcCollisionPoints( LaserLines::Line PrevLine, LaserLines::Line NextLine, double DirX, double DirY, Corner &corner1, Corner &corner2 ) {
  // Using DirX and DirY as the direction of the target, find the perpendicular vector and two points at either side of the robot
  double D = sqrt(DirX*DirX + DirY*DirY);
  DirX /= D; DirY /= D;
  // Perpendicular direction: [ -DirY, DirX ]
  double x1 = -DirY*350;
  double y1 =  DirX*350;
  
  double x2 =  DirY*350;
  double y2 = -DirX*350;
  //lasercanvas->drawPoint( x1,y1, 2 );
  //lasercanvas->drawPoint( x2,y2, 2 );
  
  // Build a line passing through (x1,y1) with direction [DirX,DirY]
  // [  x1   y1  1 ]
  // [ DirX DirY 0 ]
  double a1 = -DirY, b1 = DirX, c1 = x1*DirY-y1*DirX;
  
  // Build a line passing through (x2,y2) with direction [DirX,DirY]
  // [  x2   y2  1 ]
  // [ DirX DirY 0 ]
  double a2 = -DirY, b2 = DirX, c2 = x2*DirY-y2*DirX;
  
  // Gen the equation for PrevLine:
  // [ PrevLine.p1.x  PrevLine.p1.y  1 ]
  // [ PrevLine.p2.x  PrevLine.p2.y  1 ]
  double a = PrevLine.p1.y - PrevLine.p2.y;
  double b = PrevLine.p2.x - PrevLine.p1.x;
  double c = PrevLine.p1.x*PrevLine.p2.y - PrevLine.p1.y*PrevLine.p2.x;  
  // Intersect the lines with the previous line
  // [ a1  b1  c1 ]
  // [ a   b   c  ]
  double k = a1*b - b1*a;
  if (k == 0) {
    corner1.x = corner1.y = 0;
  } else {
    corner1.x = (b1*c - c1*b) / k;
    corner1.y = (c1*a - c*a1) / k;
  }
  
  // Gen the equation for PrevLine:
  // [ NextLine.p1.x  NextLine.p1.y  1 ]
  // [ NextLine.p2.x  NextLine.p2.y  1 ]
  a = NextLine.p1.y - NextLine.p2.y;
  b = NextLine.p2.x - NextLine.p1.x;
  c = NextLine.p1.x*NextLine.p2.y - NextLine.p1.y*NextLine.p2.x;  
  // Intersect the lines with the previous line
  // [ a2  b2  c2 ]
  // [ a   b   c  ]
  k = a2*b - b2*a;
  if (k == 0) {
    corner2.x = corner2.y = 0;
  } else {
    corner2.x = (b2*c - c2*b) / k;
    corner2.y = (c2*a - c*a2) / k;
  }
}

//std::vector<LaserLines::Line> 
void Geometer::FindGaps( std::vector<LaserLines::Line> &lines, double &TravelX, double &TravelY ) {
  //std::vector<LaserLines::Line> gaps;
  LaserLines::Line L1, L2, Lgap;
  double difx,dify, gapsize, DirX,DirY, CurMaxDist = 0, Dist,Dist1,Dist2;
  Corner corner1, corner2;
  const double MIN_RANGE = 700;
  
  L1 = lines[0];
  // Make the first gap (from the back of the robot to the first point
  Lgap.p1.x = -300; Lgap.p1.y = 0;
  Lgap.p2.x = L1.p1.x;
  Lgap.p2.y = L1.p1.y;
  //gaps.push_back( Lgap );
  
  // Calc the intersections for the first gap
  DirX = (Lgap.p1.x + Lgap.p2.x) / 2.0;
  DirY = (Lgap.p1.y + Lgap.p2.y) / 2.0;      
  CalcCollisionPoints( L1,L1, DirX,DirY, corner1, corner2 );
  //lasercanvas->drawPoint( corner1.x, corner1.y, 1 );
  //lasercanvas->drawPoint( corner2.x, corner2.y, 1 );
  // Get the distance from the origin to each corner... and choose the smallest distance
  Dist1 = sqrt(corner1.x*corner1.x + corner1.y*corner1.y);
  Dist2 = sqrt(corner2.x*corner2.x + corner2.y*corner2.y);
  Dist = Dist1 < Dist2 ? Dist1 : Dist2;
  if (Dist > MIN_RANGE && Dist > CurMaxDist) { CurMaxDist = Dist; TravelX = DirX; TravelY = DirY; }
  
  for (register unsigned int i = 1; i < lines.size(); i++) {
    L2 = lines[i];
    // Check the gap between the previous and the current line
    difx = L1.p2.x - L2.p1.x;
    dify = L1.p2.y - L2.p1.y;
    gapsize = sqrt(difx*difx + dify*dify);
    if (gapsize > 100) {
      Lgap.p1.x = L1.p2.x;
      Lgap.p1.y = L1.p2.y;
      
      Lgap.p2.x = L2.p1.x;
      Lgap.p2.y = L2.p1.y;
      //gaps.push_back( Lgap );
      
      DirX = (Lgap.p1.x + Lgap.p2.x) / 2.0;
      DirY = (Lgap.p1.y + Lgap.p2.y) / 2.0;      
      //if (gaps.size() == 2) {
        CalcCollisionPoints( DirX,DirY, lines, corner1, corner2 );
        //lasercanvas->drawPoint( corner1.x, corner1.y, 2 );
        //lasercanvas->drawPoint( corner2.x, corner2.y, 2 );
      //}
      // Get the distance from the origin to each corner... and choose the smallest distance
      Dist1 = sqrt(corner1.x*corner1.x + corner1.y*corner1.y);
      Dist2 = sqrt(corner2.x*corner2.x + corner2.y*corner2.y);
      Dist = Dist1 < Dist2 ? Dist1 : Dist2;
      if (Dist > MIN_RANGE && Dist > CurMaxDist) { CurMaxDist = Dist; TravelX = DirX; TravelY = DirY; }  
    }
    L1 = L2;
  }  
  // Make the last gap (from the back of the robot to the first point  
  Lgap.p1.x = L2.p2.x;
  Lgap.p1.y = L2.p2.y;
  Lgap.p2.x = -300; Lgap.p2.y = 0;
  //gaps.push_back( Lgap );
  
  // Calc the intersections for the last gap
  DirX = (Lgap.p1.x + Lgap.p2.x) / 2.0;
  DirY = (Lgap.p1.y + Lgap.p2.y) / 2.0;      
  CalcCollisionPoints( L2,L2, DirX, DirY, corner1, corner2 );
  //lasercanvas->drawPoint( corner1.x, corner1.y, 1 );
  //lasercanvas->drawPoint( corner2.x, corner2.y, 1 );
  // Get the distance from the origin to each corner... and choose the smallest distance
  Dist1 = sqrt(corner1.x*corner1.x + corner1.y*corner1.y);
  Dist2 = sqrt(corner2.x*corner2.x + corner2.y*corner2.y);
  Dist = Dist1 < Dist2 ? Dist1 : Dist2;
  if (Dist > MIN_RANGE && Dist > CurMaxDist) { CurMaxDist = Dist; TravelX = DirX; TravelY = DirY; }
  
  //return gaps;
}

// ********************************************** //
// ************* AUTO-MAP BUILDING ************** //
// ********************************************** //
//bool FirstTimeMap = true;
//void Geometer::StartAutoMap(bool Reset = false) {
void Geometer::StartAutoMap(bool Reset) {
  // Stop the robot, just in case
  robot.lock();
  robot.clearDirectMotion();
  robot.stop();
  robot.unlock();
  
  if (Reset) {
    GlobalMotionMotor = 1*e0;
    Line3DVector.clear();  
    
    RobotPathVector.clear();
	Point3D P;	
    P.x = 0; P.y = 500; P.z = 0;
	RobotPathVector.push_back( P );
	//FirstTimeMap = true;
  }
  
  // Add the lines to the Line3DVector    
  std::vector<LaserLines::Line> T1 = getLaserLines( 30.0 );  
  LaserLines::Line L;
  Line3D L3D;
  clifford X;
  for (register unsigned int i = 0; i < T1.size(); i++) {
    L = T1[i];
    
    L3D.p1.z = L.p1.x + 100; 
    L3D.p1.x = -(L.p1.y + 50);
    L3D.p1.y = 500; 
    
    L3D.p2.z = L.p2.x + 100; 
    L3D.p2.x = -(L.p2.y + 50);
    L3D.p2.y = 500; 
    
    Line3DVector.push_back( L3D );
  }

  // Start tracking
  StartLaserLineTracking();
  // If no tracking is possible, get the global position of the robot...
  LastPose = robot.getPose();  
  
  // Setup the FSM for auto mapping
  AutoMapFSM = AUTOMAP_ADV_ST;
  AutoMap2FSM = AUTOMAP2_START_ST;
}

bool Geometer::AutoMapSubStep() {
  //cerr << "START AutoMapSUBStep" << std::endl;
  double NewAngle;
  if (!IsMotionEstimationReady()) return false; // Wait until tracking really starts
  
  //clifford LocalMotor = EstMotionMotor;
  clifford LocalMotor = OdoMotion;
  
  double EstimatedAng, EstimatedTrans;
  GetAngleAndDistance(LocalMotor, EstimatedAng, EstimatedTrans);
  
  if (EstimatedTrans > 500 || EstimatedAng > 25) {
	  std::cerr << "Stopping robot, adding snapshot" << std::endl;
    robot.lock();
    robot.clearDirectMotion();
    robot.stop();
    robot.unlock();
    sleep(3);
    TrackStep();
    TrackStep();
    TrackStep();
    
    // Stop line tracking
    StopLaserLineTracking();    

    // Modify global motor
    GlobalMotionMotor = EstMotionMotor * GlobalMotionMotor;
    // Add scene to the map
    if (NumberOfTrackedLines < 2) 
      std::cerr << "WARNING!!! SCENE MAY BE DISPLACED!!!" << std::endl;    
    AddLaserLineSceneToMap();
    AddCurrentRobotPath();
  
    AutoMapFSM = AUTOMAP_IDLE_ST;
    //std::cerr << "END AutoMapSUBStep (1)" << std::endl;
    return true;
  }
  
  if (NumberOfTrackedLines < 3 && MinTrackedLineSize < 1000 || NumberOfTrackedLines < 2) {
    robot.lock();
    robot.clearDirectMotion();
    robot.stop();
    robot.unlock();
    sleep(3);
    // Stop the robot and add scene
    TrackStep();
    TrackStep();
    TrackStep();
    
    // Stop line tracking
    StopLaserLineTracking();
    // Modify global motor 
    GlobalMotionMotor = EstMotionMotor * GlobalMotionMotor;
    // Add scene to the map
    if (NumberOfTrackedLines < 2) 
      std::cerr << "WARNING!!! SCENE MAY BE DISPLACED!!!" << std::endl;
    AddLaserLineSceneToMap();    
    AddCurrentRobotPath();
  
    AutoMapFSM = AUTOMAP_IDLE_ST;
    //cerr << "END AutoMapSUBStep (2)" << std::endl;
    return true;
  }
  
  switch (AutoMapFSM) {
    case AUTOMAP_ADV_ST :
      if (IsCloseToObstacle()) {
        robot.lock();
  	robot.clearDirectMotion();
        robot.stop();
        robot.unlock();

        // Turn into some clear direction
        //NewAngle = geometer->GetNewTravelAngle();
        NewAngle = 15;
        //if (NewAngle > 20) NewAngle = 20; else if (NewAngle < -20) NewAngle = -20;
        robot.setDeltaHeading( NewAngle );
        AutoMapFSM = AUTOMAP_TURN_ST;
      } else {
        robot.move(50);
      }
      break;
    case AUTOMAP_TURN_ST :
      if (robot.isHeadingDone()) {
        AutoMapFSM = AUTOMAP_ADV_ST;
      }
      break;
  }
  //cerr << "END AutoMapSUBStep (3)" << std::endl;
  return false;
}

void Geometer::StopAutoMap() {
  AutoMapFSM = AUTOMAP_IDLE_ST;
  AutoMap2FSM = AUTOMAP2_IDLE_ST;
}

bool Geometer::AutoMapStep() {
  //cerr << "START AutoMapStep" << std::endl;
  TrackStep();
  bool flag = AutoMapSubStep();
  
  switch (AutoMap2FSM) {
    case AUTOMAP2_START_ST :
      AutoMapFSM = AUTOMAP_ADV_ST;
      AutoMap2FSM = AUTOMAP2_CONT_ST;
      break;
    case AUTOMAP2_CONT_ST :
      if (AutoMapFSM == AUTOMAP_IDLE_ST) {
        AutoMap2FSM = AUTOMAP2_START_ST;
        StartLaserLineTracking();
        // Update LastPose for next estimation
        LastPose = robot.getPose();
        TrackStep();
        TrackStep();
        TrackStep();
        AutoMapFSM = AUTOMAP_ADV_ST;
        AutoMap2FSM = AUTOMAP2_START_ST;
      }
      break;
  }
  
  //cerr << "END AutoMapStep" << std::endl;
  return flag;
}

double GetDistance( Point3D p1, Point3D p2 ) {
  double dx = p1.x - p2.x;
  double dy = p1.y - p2.y;
  double dz = p1.z - p2.z;
  return sqrt(dx*dx + dy*dy + dz*dz);
}

Line3D Geometer::FuseLaserLines( Line3D L1, Line3D L2 ) {
   // If two vectors are in opposite directions, then their dot product is negative.
   // Thus, to get the correspondence between the endpoints of two line segments, we find their direction vectors and dot them
   Line3D L;
   Point3D Dir1, Dir2;
   double D1, D2, D3, D4, D, Dot;
   
   Dir1.x = L1.p1.x - L1.p2.x;
   Dir1.y = L1.p1.y - L1.p2.y;
   Dir1.z = L1.p1.z - L1.p2.z;
   D1 = sqrt( Dir1.x*Dir1.x + Dir1.y*Dir1.y + Dir1.z*Dir1.z );
   Dir1.x /= D1;
   Dir1.y /= D1;
   Dir1.z /= D1;
   
   Dir2.x = L2.p1.x - L2.p2.x;
   Dir2.y = L2.p1.y - L2.p2.y;
   Dir2.z = L2.p1.z - L2.p2.z;
   D2 = sqrt( Dir2.x*Dir2.x + Dir2.y*Dir2.y + Dir2.z*Dir2.z );
   Dir2.x /= D2;
   Dir2.y /= D2;
   Dir2.z /= D2;
   
   // Find correspondence between corners
   Dot = Dir1.x*Dir2.x + Dir1.y*Dir2.y + Dir1.z*Dir2.z;
   if (Dot > 0) {
     // There are four possibilites for a direct L1.p1 <-> L2.p1 and L1.p2 <-> L2.p2 correspondence: 
     // L1.p1 <-> L1.p2 : Magnitude D1
     // L2.p1 <-> L2.p2 : Magnitude D2
     // L1.p1 <-> L2.p2 : Magnitude D3
     // L2.p1 <-> L1.p2 : Magnitude D4
     D3 = GetDistance( L1.p1, L2.p2 );
     D4 = GetDistance( L2.p1, L1.p2 );
     L.p1 = L1.p1; 
     L.p2 = L1.p2; 
     D = D1;
     if (D2 > D) {
       L.p1 = L2.p1; 
       L.p2 = L2.p2; 
       D = D2;
     }
     if (D3 > D) {
       L.p1 = L1.p1; 
       L.p2 = L2.p2; 
       D = D2;
     }
     if (D4 > D) {
       L.p1 = L2.p1;
       L.p2 = L1.p2;
       D = D4;
     }
     
   } else {
     // There are four possibilites for an inverted L1.p1 <-> L2.p2 and L1.p2 <-> L2.p1 correspondence: 
     // L1.p1 <-> L1.p2 : Magnitude D1
     // L2.p1 <-> L2.p2 : Magnitude D2
     // L1.p1 <-> L2.p1 : Magnitude D3
     // L2.p2 <-> L1.p2 : Magnitude D4
     D3 = GetDistance( L1.p1, L2.p1 );
     D4 = GetDistance( L2.p2, L1.p2 );
     L.p1 = L1.p1;
     L.p2 = L1.p2;
     D = D1;
     if (D2 > D) {
       L.p1 = L2.p1;
       L.p2 = L2.p2;
       D = D2;
     }
     if (D3 > D) {
       L.p1 = L1.p1;
       L.p2 = L2.p1;
       D = D2;
     }
     if (D4 > D) {
       L.p1 = L2.p2;
       L.p2 = L1.p2;
       D = D4;
     }
   	
   }
   
   return L;
}
  
// Takes the given lines and tries to register them with the previous known map.
// Process:
// 1. The lines are moved according to the current value in GlobalMotionMotor
// 2. The lines are matched against the known map
// 3. Matching lines are used to calculate the motion needed to register the lines with the map.
// 4. GlobalMotionMotor is modified with the motion needed to register lines.
// 5. The lines are added to the map.
void Geometer::RegisterAgainstMap( std::vector<LaserLines::Line> NewLines ) {
      // *** Save the previous matches (to prevent laser tracking from stopping)
      Match::LinePair TempLineMatches[MAX_LINE_MATCHES];
      int TempnLineMatches = Match::nLineMatches;
      for (register int i = 0; i < Match::nLineMatches; i++) 
        TempLineMatches[i] = Match::LineMatches[i];
      // *** Save the previous matches (to prevent laser tracking from stopping)
      
  std::vector<Line3D> TempLines;
  
  // ##### 1. Move the lines with GlobalMotionMotor
  LaserLines::Line L;
  Line3D L3D;
  clifford X, invMotor = inverse( GlobalMotionMotor );
  for (register unsigned int i = 0; i < NewLines.size(); i++) {
    L = NewLines[i];
    
    X = L.p1.x*e1 + L.p1.y*e2 + ee;
    X = toAffine( invMotor * X * GlobalMotionMotor ); X.normalizeE();
    // Perform laser-body calibration and swap axes to match the stereocam's coord sys
    L3D.p1.z = X.get(1) + 100; 
    L3D.p1.x = -(X.get(2) + 50);
    L3D.p1.y = 500; 
    
    X = L.p2.x*e1 + L.p2.y*e2 + ee;
    X = toAffine( invMotor * X * GlobalMotionMotor ); X.normalizeE();
    L3D.p2.z = X.get(1) + 100; 
    L3D.p2.x = -(X.get(2) + 50);
    L3D.p2.y = 500; 
    
    TempLines.push_back( L3D );
  }
  
  // ##### 2. Perform the matching between Line3DVector and TempLines
  
  // Matching
  // Copy the lines from the vectors into the arrays used by Match 
  Match::LineParams *La, *Lb;
  int nLa = 0, nLb = 0;
  Corner c1,c2;
  La = new Match::LineParams[ Line3DVector.size() ]; 
  Lb = new Match::LineParams[ TempLines.size() ];  
  std::vector<Line3D>::iterator it;  
  for (it = Line3DVector.begin(); it != Line3DVector.end(); it++) {
    c1.x = it->p1.x; c1.y = it->p1.y;   c2.x = it->p2.x; c2.y = it->p2.y;
    La[ nLa++ ] = Match::GetLineParameters(c1,c2);
  }
  
  for (it = TempLines.begin(); it != TempLines.end(); it++) {
    c1.x = it->p1.x; c1.y = it->p1.y;   c2.x = it->p2.x; c2.y = it->p2.y;
    Lb[ nLb++ ] = Match::GetLineParameters(c1,c2);
  }  
    
  // Perform the matching
  int *Matches = new int[nLa];
  int nMatches = Match::MatchLinesWMatrixIdx(La, nLa, Lb, nLb, 5.0, Matches);
  
  // RE-CHECK THIS CONDITION LATER...
  if (nMatches < 3) {
	  std::cerr << "Too few matches to register scene..." << std::endl;
    delete[] Matches;
    delete[] La; delete[] Lb;
    return;
  }
  
  // ##### 3. Motion estimation
  clifford L1[MAX_LINE_MATCHES], L2[MAX_LINE_MATCHES];
  int count = 0;
  Match::LinePair Lpair;

  for (register int i = 0; i < nLa; i++)
    if (Matches[i] >= 0) {
      L1[count] = NormalizeLine( La[i].Line );
      L2[count] = NormalizeLine( Lb[Matches[i]].Line );
      count++;
    }
  delete[] La; delete[] Lb;

  clifford RegistrationMotor = AnalyticalEstimateMotor(L1, L2, count);
 
  // ##### 4. Modify GlobalMotionMotor
  GlobalMotionMotor = GlobalMotionMotor * RegistrationMotor;

  /*  
  // ##### 5. Move the lines with the new motor and add them to the map
  invMotor = inverse( GlobalMotionMotor );
  TempLines.clear();
  bool Flag;
  for (register unsigned int i = 0; i < NewLines.size(); i++) {
    L = NewLines[i];
    
    X = L.p1.x*e1 + L.p1.y*e2 + ee;
    X = toAffine( invMotor * X * GlobalMotionMotor ); X.normalizeE();
    // Perform laser-body calibration and swap axes to match the stereocam's coord sys
    L3D.p1.z = X.get(1) + 100; 
    L3D.p1.x = -(X.get(2) + 50);
    L3D.p1.y = 500; 
    
    X = L.p2.x*e1 + L.p2.y*e2 + ee;
    X = toAffine( invMotor * X * GlobalMotionMotor ); X.normalizeE();
    L3D.p2.z = X.get(1) + 100; 
    L3D.p2.x = -(X.get(2) + 50);
    L3D.p2.y = 500; 
    
    TempLines.push_back( L3D );
    
    // If this line does not match with anyone on the previous map, then simply add it
    Flag = false;
    for (register int ii = 0; ii < nLa; ii++) 
      if (Matches[ii] == (int )i) { Flag = true; break; }
    if (!Flag) Line3DVector.push_back( L3D );
  }
  
  // Fuse maps
  for (register int i = 0; i < nLa; i++) 
    if (Matches[i] >= 0)
      Line3DVector[i] = FuseLaserLines( Line3DVector[i], TempLines[ Matches[i] ] );
  */
  // Cleanup
  delete[] Matches;
   
      // *** Restore the previous matches (to prevent laser tracking from stopping)
      Match::nLineMatches = TempnLineMatches;
      for (register int i = 0; i < Match::nLineMatches; i++) 
        Match::LineMatches[i] = TempLineMatches[i];        
      // *** Restore the previous matches (to prevent laser tracking from stopping)
}


// Takes a snapshot of the laser lines, moves this lines into position with the global map, calibrates so that the origin is at
// the center of the robot, and adds the lines. It assumes GlobalMotionMotor already has the modified motor
void Geometer::AddLaserLineSceneToMap() {
	std::cerr << "EstMotionMotor: " << EstMotionMotor << std::endl;
	std::cerr << "GlobalMotionMotor: " << GlobalMotionMotor << std::endl;
  // Take a snapshot
  std::vector<LaserLines::Line> T1 = getLaserLines( LaserLineThreshold );
  // RegisterAgainstMap( T1 );
  // Add the lines
  LaserLines::Line L;
  Line3D L3D;
  clifford X, invMotor = inverse( GlobalMotionMotor );
  for (register unsigned int i = 0; i < T1.size(); i++) {
    L = T1[i];
    
    X = L.p1.x*e1 + L.p1.y*e2 + ee;
    X = toAffine( invMotor * X * GlobalMotionMotor ); X.normalizeE();
    // Perform laser-body calibration and swap axes to match the stereocam's coord sys
    L3D.p1.z = X.get(1) + 100;
    L3D.p1.x = -(X.get(2) + 50);
    L3D.p1.y = 500;
    
    X = L.p2.x*e1 + L.p2.y*e2 + ee;
    X = toAffine( invMotor * X * GlobalMotionMotor ); X.normalizeE();
    L3D.p2.z = X.get(1) + 100;
    L3D.p2.x = -(X.get(2) + 50);
    L3D.p2.y = 500;
    
    Line3DVector.push_back( L3D );
  }
  std::cerr << "Number of lines: " << Line3DVector.size() << std::endl;
}

// Adds the current position of the robot to the global path
void Geometer::AddCurrentRobotPath() {
  // Transform current origin
  clifford X, invMotor = inverse( GlobalMotionMotor );
  X = toAffine( invMotor * ee * GlobalMotionMotor ); X.normalizeE();
  // Perform laser-body calibration and swap axes to match the stereocam's coord sys
  Point3D P;
  P.z = X.get(1) + 100; 
  P.x = -(X.get(2) + 50);
  P.y = 500; 
  // Add new path line
  RobotPathVector.push_back(P);
}

// *** Mike ***
//  Function to control the Robot by keyboard
gint Geometer::keyPressed(GdkEventKey* key, bool continuous){
  if( key && robot_connected ){
    switch(key->keyval){
	case GDK_H:
	case GDK_Left: robot.setDeltaHeading( 5 );
		      break;
	case GDK_K:
	case GDK_Up:if(continuous) {
		      if(curVel<TRANS_VEL_MAX){
			curVel+=25;
			robot.setVel( curVel );
		      }
		    }
		    else {
		      robot.lock();
		      robot.clearDirectMotion();
		      robot.stop();
		      robot.move( 50 );
		      robot.unlock();
		      curVel=0;
		    }
		    break;
	case GDK_L:
	case GDK_Right: robot.setDeltaHeading( -5 ); 
		       break;
	case GDK_J:
	case GDK_Down:if(continuous) { 
		        if(curVel>(-TRANS_VEL_MAX)){
			  curVel-=25;
			  robot.setVel( curVel );
		        }
		      }
		      else {
			robot.lock();
			robot.clearDirectMotion();
			robot.stop();
			robot.move( -50 );
			robot.unlock();
			curVel=0;
		      }
		      break;
	case GDK_Escape: robot.lock();
			 robot.clearDirectMotion();
			 robot.stop();
			 robot.unlock();
			 curVel=0;
			break;
	default :
		  return 0;
    }
  }
  return 1;
}


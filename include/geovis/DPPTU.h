/*
  To move 21.3deg we use the formula:
  Positions = Angle / 185.1428 sec = Angle (deg) / 0.051428555
  Thus:
  21.3 / 0.051428555 = 414.166 positions
  Conversely:
  Angle(deg) = Positions * 0.051428555
*/

/*
ActivMedia Robotics Interface for Applications (ARIA)
Copyright (C) 2002, ActivMedia Robotics, LLC


     This program is free software; you can redistribute it and/or modify
     it under the terms of the GNU General Public License as published by
     the Free Software Foundation; either version 2 of the License, or
     (at your option) any later version.

     This program is distributed in the hope that it will be useful,
     but WITHOUT ANY WARRANTY; without even the implied warranty of
     MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
     GNU General Public License for more details.

     You should have received a copy of the GNU General Public License
     along with this program; if not, write to the Free Software
     Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

If you wish to redistribute ARIA under different terms, contact 
ActivMedia Robotics for information about a commercial version of ARIA at 
robots@activmedia.com or 
ActivMedia Robotics, 44 Concord Street, Peterborough, NH 03458; 603-924-9100

*/

#ifndef DPPTU_H
#define DPPTU_H

#include <ariaTypedefs.h>
#include <ArRobot.h>
#include <ArSerialConnection.h>

#define DPPTU_DEG_CONSTANT 0.05142855555555
#define DPPTU_RAD_CONSTANT 0.000897597623989 // 0.05142855555555 * 0.01745329251994



/// A class with the commands for the DPPTU
class DPPTUCommands {
public:
  enum {
    DELIM = 0x20, ///<Space - Carriage return delimeter
    INIT = 0x40, ///<Init character
    PAN = 0x70, ///<Pan, Position
    TILT = 0x74, ///Tilt, Terse mode
    OFFSET = 0x6F, ///<Offset position, Off
    LIMIT = 0x6C, ///<Position limit character, Low
    MONITOR = 0x6D, ///<Monitor, In-motion power mode
    SPEED = 0x73, ///<Speed, Slave
    ACCEL = 0x61, ///<Acceleration
    CONTROL = 0x63, ///<Speed control
    ENABLE = 0x65, ///<Enable character, Echoing
    DISABLE = 0x64, ///<Disable character, Delta, Default
    IMMED = 0x69, ///<Immediate position-command execution mode, Independent control mode
    AWAIT = 0x61, ///<Await position-command completion
    HALT = 0x68, ///<Halt, Hold, High
    BASE = 0x62, ///<Base speed
    UPPER = 0x75, ///<Upper speed limit
    VELOCITY = 0x76, ///<Velocity control mode, Verbose mode
    RESET = 0x72, ///<Perform reset calibration, Restore stored defaults, Regular
    FACTORY = 0x66 ///<Restore factory defaults, Feedback
  };

};

/// A class for for making commands to send to the DPPTU
/** 
    There are only a few functioning ways to put things into this packet, you
    MUST use thse, if you use anything else your commands won't work.  You 
    must use byteToBuf and byte2ToBuf.  
*/
class DPPTUPacket: public ArBasePacket
{
public:
  /// Constructor
  DPPTUPacket(ArTypes::UByte2 bufferSize = 30);
  /// Destructor
  virtual ~DPPTUPacket(void);

  virtual void byteToBuf(ArTypes::Byte val);
   virtual void byte2ToBuf(int val);

protected:
};

/// Driver for the DPPTU
class DPPTU {
public:
  /// Constructor
  DPPTU();
  /// Destructor
  virtual ~DPPTU(void);
  /// Init the pan-tilt unit
  bool init(void);
  
  /// Converts positions into degrees
  double PositionToDegrees(int pos) { return pos * DPPTU_DEG_CONSTANT; }
  int DegreesToPosition(double deg) { return (int )(deg / DPPTU_DEG_CONSTANT); }

  /// Converts positions into radians
  double PositionToRads(int pos) { return pos * DPPTU_RAD_CONSTANT; }
  int RadsToPosition(double rad) { return (int )(rad / DPPTU_RAD_CONSTANT); }

  /// Sends a delimiter only
  bool blank(void);

  /// Perform reset calibration
  bool resetCalib(void);
  /// Disable power-on reset
  bool disableReset(void);
  /// Reset tilt axis
  bool resetTilt(void);
  /// Reset pan axis only
  bool resetPan(void);
  /// Reset pan and tilt axes on power-on
  bool resetAll(void);

  /// Save current settings as defaults
  bool saveSet(void);
  /// Restore stored defaults
  bool restoreSet(void);
  /// Restore factory defaults
  bool factorySet(void);

  /// Query the Echo state
//  bool getEcho(void);
  /// Enable Echo
  bool enEcho(void);
  /// Disable Echo
  bool disEcho(void);

  /// Query the Feedback state
//  bool getFB(void);
  /// Enable Echo
  bool verbFB(void);
  /// Disable Echo
  bool terseFB(void);

  /// Pan to absolute
  bool pan(int deg);
  /// Get absolute Pan
  int getHwPan(void);
  /// Pan relative to current heading 
  bool panRel(int deg);
  /// Tilt to absolute
  bool tilt(int deg);
  /// Get absolute Tilt
  int getHwTilt(void);
  /// Tilt relative to current heading 
  bool tiltRel(int deg);

  /// Enables or disables the position limit enforcement
  bool limitEnforce(bool val);
  /// Sets unit to immediate-execution mode for positional commands
  bool immedExec(void);
  /// Sets unit to slaved-execution mode for positional commands
  bool slaveExec(void);
  /// Instructs unit to await completion of the last issued command
  bool awaitExec(void);
  /// Halts all pan-tilt movement
  bool haltAll(void);
  /// Halts pan axis movement
  bool haltPan(void);
  /// Halts tilt axis movement
  bool haltTilt(void);

  /// Sets monitor mode - pan pos1/pos2, tilt pos1/pos2
  bool initMon(int deg1, int deg2, int deg3, int deg4);
  /// Enables monitor mode at power up
  bool enMon(void);
  /// Disables monitor mode at power up
  bool disMon(void);

  /// Sets stationary power mode to off
  bool offStatPower(void);
  /// Sets regular stationary power mode
  bool regStatPower(void);
  /// Sets low stationary power mode
  bool lowStatPower(void);
  /// Sets high in-motion power mode
  bool highMotPower(void);
  /// Sets regular in-motion power mode
  bool regMotPower(void);
  /// Sets low in-motion power mode
  bool lowMotPower(void);

  /// Sets acceleration for pan axis
  bool accelPan(int deg);
  /// Sets acceleration for tilt axis
  bool accelTilt(int tilt);

  /// Sets the base pan speed
  bool basePanSpeed(int deg);
  /// Sets the base tilt speed
  bool baseTiltSpeed(int deg);

  /// Sets the pan speed
  bool panSpeed(int deg);
  /// Gets the pan speed
  int panSpeed(void);
  /// Sets the tilt speed
  bool tiltSpeed(int deg);
  /// Gets the tilt speed
  int tiltSpeed(void);

  /// Sets the upper pan speed limit
  bool upperPan(int deg);
  /// Gets the upper pan speed limit
  int upperPan(void);
  /// Sets the lower pan speed limit
  bool lowerPan(int deg);
  /// Gets the lower pan speed limit
  int lowerPan(void);
  /// Sets the upper tilt speed limit
  bool upperTilt(int deg);
  /// Gets the upper tilt speed limit
  int upperTilt(void);
  /// Sets the lower pan speed limit
  bool lowerTilt(int deg);
  /// Gets the lower pan speed limit
  int lowerTilt(void);

  /// Sets motion to indenpendent control mode
  bool indepMove(void);
  /// Sets motion to pure velocity control mode
  bool velMove(void);

  /// Sets the rate that the unit pans at
  bool panSlew(int deg);
  /// Sets the rate the unit tilts at 
  bool tiltSlew(int deg);

  /// Sets the rate that the unit pans at, relative to current slew rate
  bool panSlewRel(int deg);
  /// Sets the rate the unit tilts at, relative to current slew rate
  bool tiltSlewRel(int deg);

  /// Sends this packet to the unit. This calll is asynchronous.
  int sendPacket(DPPTUPacket *packet);
  /// Sends this packet to the unit and wait for answer. This call is synchronous.
  int syncSendPacket(DPPTUPacket *packet);
  /// Gets the angle the unit is panned to
  int getPan(void) { return myPan; }
  // Gets the angle the unit is panned to in degrees
  double getPanInDegrees(void) { return myPan * DPPTU_DEG_CONSTANT; }
  
  /// Gets the angle the unit is tilted to
  int getTilt(void) { return myTilt; }
  // Gets the angle the unit is tilted to in degrees
  double getTiltInDegrees(void) { return myTilt * DPPTU_DEG_CONSTANT; }

  /// Gets the current pan slew rate
  int getPanSlew(void) { return myPanSlew; }
  /// Gets the current tilt slew rate
  int getTiltSlew(void) { return myTiltSlew; }
  /// Gets the base pan slew rate
  int getBasePanSlew(void) { return myBasePanSlew; }
  /// Gets the base tilt slew rate
  int getBaseTiltSlew(void) { return myBaseTiltSlew; }
  /// Gets the current pan acceleration rate
  int getPanAccel(void) { return myPanAccel; }
  /// Gets the current tilt acceleration rate
  int getTiltAccel(void) { return myTiltAccel; }


  enum {
    MAX_PAN = 3090,
    MIN_PAN = -3090,
    MAX_TILT = 600,
    MIN_TILT = -900,
    PAN_RANGE = 6180,
    TILT_RANGE = 1511,
    MAX_PAN_SLEW = 2902,
    MIN_PAN_SLEW = 31,
    MAX_TILT_SLEW = 2902,
    MIN_TILT_SLEW = 31
  };
protected:
  //ArRobot *myRobot;
  ArSerialConnection *myConnection;
  DPPTUPacket myPacket;
  int myPan;
  int myTilt;
  int myPanSlew;
  int myTiltSlew;
  int myBasePanSlew;
  int myBaseTiltSlew;
  int myPanAccel;
  int myTiltAccel;
};

#endif // DPPTU_H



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

#include "ariaOSDef.h"
#include "DPPTU.h"
#include "ArCommands.h"

#include <iostream>

DPPTUPacket::DPPTUPacket(ArTypes::UByte2 bufferSize) :
  ArBasePacket(bufferSize, 0) {
}

DPPTUPacket::~DPPTUPacket(void) {
}

void DPPTUPacket::byteToBuf(ArTypes::Byte val)
{
  if (myLength + 1 > myMaxLength)
  {
    ArLog::log(ArLog::Terse, "DPPTUPacket::uByteToBuf: Trying to add beyond length of buffer.");
    return;
  }
  myBuf[myLength] = val;
  ++myLength;
}

void DPPTUPacket::byte2ToBuf(int val)
{
  int i;
  char buf[5];
  if (myLength + 4 > myMaxLength)
  {
    ArLog::log(ArLog::Terse, "DPPTUPacket::uByte2ToBuf: Trying to add beyond length of buffer.");
    return;
  }

  sprintf(buf, "%d", val);

  for (i=0;i<(int)strlen(buf);i++)
  {
      myBuf[myLength] = buf[i];
      ++myLength;
  }
}

DPPTU::DPPTU() {
  // myRobot = robot;
  myConnection = new ArSerialConnection();

  int ret = myConnection->open("/dev/ttyS1");
  // open the connection with the defaults, exit if failed
  if (ret != 0) {
    std::string str = myConnection->getOpenMessage(ret);
    std::cerr << "Open failed!!!: " << str.c_str() << std::endl;
    delete myConnection;
    myConnection = NULL;
    return;
  }
  
  myPanSlew = 1000; //Default to 1000 positions/sec
  myTiltSlew = 1000; //Defaults to 1000 positions/sec
}

DPPTU::~DPPTU(void) {
  delete myConnection;
}

bool DPPTU::init(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::INIT);

  if (!sendPacket(&myPacket))
    return false;

  myPan = -1;  //myPan and myTilt set to -1 for initial positioning
  myTilt = -1;

  if (!(pan(0) && tilt(0)))
    return false;

  //Assuming default accel and slew rates
  myPanSlew = 1000;
  myBasePanSlew = 1000;
  myTiltSlew = 1000;
  myBaseTiltSlew = 1000;
  myPanAccel = 2000;
  myTiltAccel = 2000;

  return true;
}

bool DPPTU::blank(void)
{
  myPacket.empty();
   return sendPacket(&myPacket);
}

  /// Query the Echo state
//bool DPPTU::getEcho(void);
  /// Enable Echo
bool DPPTU::enEcho(void){
    myPacket.empty();
    myPacket.byteToBuf(DPPTUCommands::ENABLE);
    myPacket.byteToBuf(DPPTUCommands::ENABLE);

    return sendPacket(&myPacket);
}  
  /// Disable Echo
bool DPPTU::disEcho(void){
    myPacket.empty();
    myPacket.byteToBuf(DPPTUCommands::ENABLE);
    myPacket.byteToBuf(DPPTUCommands::DISABLE);

    return sendPacket(&myPacket);
}

  /// Query the Feedback state
//bool DPPTU::getFB(void);
  /// Enable Echo
bool DPPTU::verbFB(void){
    myPacket.empty();
    myPacket.byteToBuf(DPPTUCommands::FACTORY);
    myPacket.byteToBuf(DPPTUCommands::VELOCITY);

    return sendPacket(&myPacket);
}
  /// Disable Echo
bool DPPTU::terseFB(void){
    myPacket.empty();
    myPacket.byteToBuf(DPPTUCommands::FACTORY);
    myPacket.byteToBuf(DPPTUCommands::TILT);

    return sendPacket(&myPacket);
}

bool DPPTU::pan(int deg)
{
  if (deg > MAX_PAN)
    deg = MAX_PAN;
  if (deg < (MAX_PAN - PAN_RANGE))
    deg = MAX_PAN - PAN_RANGE;

  if (deg != myPan)
 {
    myPacket.empty();
    myPacket.byteToBuf(DPPTUCommands::PAN);
    myPacket.byteToBuf(DPPTUCommands::PAN);
    myPacket.byte2ToBuf(deg);

    myPan = deg;
    return sendPacket(&myPacket);
  }
  return true;
}

int DPPTU::getHwPan(void)
{
    myPacket.empty();
    myPacket.byteToBuf(DPPTUCommands::PAN);
    myPacket.byteToBuf(DPPTUCommands::PAN);

    return syncSendPacket(&myPacket);
}

bool DPPTU::panRel(int deg)
{
  if (deg + myPan > MAX_PAN)
    deg = MAX_PAN - myPan;
  if (deg + myPan < (MAX_PAN - PAN_RANGE))
    deg = (MAX_PAN - PAN_RANGE) - myPan;

  myPan += deg;
  myPacket.empty();

  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::OFFSET);
  myPacket.byte2ToBuf(deg);
  
  return sendPacket(&myPacket);
}

bool DPPTU::tilt(int deg)
{
  if (deg > MAX_TILT)
    deg = MAX_TILT;
  if (deg < (MAX_TILT - TILT_RANGE))
    deg = MAX_TILT - TILT_RANGE;

  if (deg != myTilt)
  {
    myPacket.empty();
    myPacket.byteToBuf(DPPTUCommands::TILT);
    myPacket.byteToBuf(DPPTUCommands::PAN);
    myPacket.byte2ToBuf(deg);

    myTilt = deg;
    return sendPacket(&myPacket);
  }

  return true;
}

int DPPTU::getHwTilt(void)
{
    myPacket.empty();
    myPacket.byteToBuf(DPPTUCommands::TILT);
    myPacket.byteToBuf(DPPTUCommands::PAN);

    return syncSendPacket(&myPacket);
}

bool DPPTU::tiltRel(int deg)
{
  if (deg + myTilt > MAX_TILT)
    deg = MAX_TILT - myTilt;
  if (deg + myTilt < (MAX_TILT - TILT_RANGE))
    deg = (MAX_TILT - TILT_RANGE) - myTilt;

  myTilt += deg;
  myPacket.empty();

  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::OFFSET);
  
  myPacket.byte2ToBuf(deg);
  
  return sendPacket(&myPacket);
}

bool DPPTU::panSlew(int deg)
{
  if (deg > MAX_PAN_SLEW)
    deg = MAX_PAN_SLEW;
  if (deg < MIN_PAN_SLEW)
    deg = MIN_PAN_SLEW;
  
  myPanSlew = deg;
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::SPEED);

  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

bool DPPTU::panSlewRel(int deg)
{
  if ((myPanSlew + deg) > MAX_PAN_SLEW)
    deg = MAX_PAN_SLEW - myPanSlew;
  if ((myPanSlew + deg) < MIN_PAN_SLEW)
    deg = MIN_PAN_SLEW - myPanSlew;

  myPanSlew += deg;
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::DISABLE);

  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

bool DPPTU::tiltSlew(int deg)
{
  if (deg > MAX_TILT_SLEW)
    deg = MAX_TILT_SLEW;
  if (deg < MIN_TILT_SLEW)
    deg = MIN_TILT_SLEW;
  
  myTiltSlew = deg;
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::SPEED);

  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

bool DPPTU::tiltSlewRel(int deg)
{
  if ((myTiltSlew + deg) > MAX_TILT_SLEW)
    deg = MAX_TILT_SLEW - myTiltSlew;
  if ((myTiltSlew + deg) < MIN_TILT_SLEW)
    deg = MIN_TILT_SLEW - myTiltSlew;
 
  myTiltSlew += deg;
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::DISABLE);

  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

bool DPPTU::resetCalib(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::RESET);
  return sendPacket(&myPacket);
}

bool DPPTU::disableReset(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::RESET);
  myPacket.byteToBuf(DPPTUCommands::DISABLE);

  return sendPacket(&myPacket);
}

bool DPPTU::resetTilt(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::RESET);
  myPacket.byteToBuf(DPPTUCommands::TILT);

  return sendPacket(&myPacket);
}

bool DPPTU::resetPan(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::RESET);
  myPacket.byteToBuf(DPPTUCommands::PAN);

  return sendPacket(&myPacket);
}

bool DPPTU::resetAll(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::RESET);
  myPacket.byteToBuf(DPPTUCommands::ENABLE);

  return sendPacket(&myPacket);
}

bool DPPTU::saveSet(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::DISABLE);
  myPacket.byteToBuf(DPPTUCommands::SPEED);

  return sendPacket(&myPacket);
}

bool DPPTU::restoreSet(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::DISABLE);
  myPacket.byteToBuf(DPPTUCommands::RESET);

  return sendPacket(&myPacket);
}

bool DPPTU::factorySet(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::DISABLE);
  myPacket.byteToBuf(DPPTUCommands::FACTORY);

  return sendPacket(&myPacket);
}

bool DPPTU::limitEnforce(bool val)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::LIMIT);

  if (val)
    myPacket.byteToBuf(DPPTUCommands::ENABLE);
  else
    myPacket.byteToBuf(DPPTUCommands::DISABLE);

  return sendPacket(&myPacket);
}

bool DPPTU::immedExec(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::IMMED);

  return sendPacket(&myPacket);
}

bool DPPTU::slaveExec(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::SPEED);

  return sendPacket(&myPacket);
}

bool DPPTU::awaitExec(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::AWAIT);

  return sendPacket(&myPacket);
}


bool DPPTU::haltAll(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::HALT);

  return sendPacket(&myPacket);
}

bool DPPTU::haltPan(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::HALT);
  myPacket.byteToBuf(DPPTUCommands::PAN);

  return sendPacket(&myPacket);
}

bool DPPTU::haltTilt(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::HALT);
  myPacket.byteToBuf(DPPTUCommands::TILT);

  return sendPacket(&myPacket);
}


bool DPPTU::accelPan(int deg)
{
  myPanAccel = deg;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::ACCEL);
  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

bool DPPTU::accelTilt(int deg)
{
  myTiltAccel = deg;
  
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::ACCEL);
  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

bool DPPTU::basePanSpeed(int deg)
{
  myBasePanSlew = deg;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::BASE);
  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

bool DPPTU::baseTiltSpeed(int deg)
{
  myBaseTiltSlew = deg;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::BASE);
  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

bool DPPTU::panSpeed(int deg)
{
  myPanSlew = deg;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::SPEED);
  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

int DPPTU::panSpeed(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::SPEED);

  return sendPacket(&myPacket);
}

bool DPPTU::tiltSpeed(int deg)
{
  myTiltSlew = deg;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::SPEED);
  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

int DPPTU::tiltSpeed(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::SPEED);

  return sendPacket(&myPacket);
}

bool DPPTU::upperPan(int deg)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::UPPER);
  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

int DPPTU::upperPan(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::UPPER);

  return syncSendPacket(&myPacket);
}

bool DPPTU::lowerPan(int deg)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::LIMIT);
  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

int DPPTU::lowerPan(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::LIMIT);

  return syncSendPacket(&myPacket);
}

bool DPPTU::upperTilt(int deg)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::UPPER);
  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

int DPPTU::upperTilt(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::UPPER);

  return syncSendPacket(&myPacket);
}

bool DPPTU::lowerTilt(int deg)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::LIMIT);
  myPacket.byte2ToBuf(deg);

  return sendPacket(&myPacket);
}

int DPPTU::lowerTilt(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::LIMIT);

  return syncSendPacket(&myPacket);
}

bool DPPTU::indepMove(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::CONTROL);
  myPacket.byteToBuf(DPPTUCommands::IMMED);

  return sendPacket(&myPacket);
}

bool DPPTU::velMove(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::CONTROL);
  myPacket.byteToBuf(DPPTUCommands::VELOCITY);

  return sendPacket(&myPacket);
}

bool DPPTU::enMon(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::MONITOR);
  myPacket.byteToBuf(DPPTUCommands::ENABLE);

  return sendPacket(&myPacket);
}

bool DPPTU::disMon(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::MONITOR);
  myPacket.byteToBuf(DPPTUCommands::DISABLE);

  return sendPacket(&myPacket);
}

bool DPPTU::initMon(int deg1, int deg2, int deg3, int deg4)
{

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::MONITOR);

  myPacket.byte2ToBuf(deg1);
  myPacket.byteToBuf(',');
  myPacket.byte2ToBuf(deg2);
  myPacket.byteToBuf(',');
  myPacket.byte2ToBuf(deg3);
  myPacket.byteToBuf(',');
  myPacket.byte2ToBuf(deg4);

  return sendPacket(&myPacket);
}

bool DPPTU::offStatPower(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::HALT);
  myPacket.byteToBuf(DPPTUCommands::OFFSET);

  if (!sendPacket(&myPacket))
    return false;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::HALT);
  myPacket.byteToBuf(DPPTUCommands::OFFSET);

  return sendPacket(&myPacket);
}

bool DPPTU::regStatPower(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::HALT);
  myPacket.byteToBuf(DPPTUCommands::RESET);

  if (!sendPacket(&myPacket))
    return false;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::HALT);
  myPacket.byteToBuf(DPPTUCommands::RESET);

  return sendPacket(&myPacket);
}

bool DPPTU::lowStatPower(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::HALT);
  myPacket.byteToBuf(DPPTUCommands::LIMIT);

  if (!sendPacket(&myPacket))
    return false;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::HALT);
  myPacket.byteToBuf(DPPTUCommands::LIMIT);

  return sendPacket(&myPacket);
}

bool DPPTU::lowMotPower(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::MONITOR);
  myPacket.byteToBuf(DPPTUCommands::LIMIT);

  if (!sendPacket(&myPacket))
    return false;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::MONITOR);
  myPacket.byteToBuf(DPPTUCommands::LIMIT);

  return sendPacket(&myPacket);
}

bool DPPTU::regMotPower(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::MONITOR);
  myPacket.byteToBuf(DPPTUCommands::RESET);

  if (!sendPacket(&myPacket))
    return false;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::MONITOR);
  myPacket.byteToBuf(DPPTUCommands::RESET);

  return sendPacket(&myPacket);
}

bool DPPTU::highMotPower(void)
{
  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::PAN);
  myPacket.byteToBuf(DPPTUCommands::MONITOR);
  myPacket.byteToBuf(DPPTUCommands::HALT);

  if (!sendPacket(&myPacket))
    return false;

  myPacket.empty();
  myPacket.byteToBuf(DPPTUCommands::TILT);
  myPacket.byteToBuf(DPPTUCommands::MONITOR);
  myPacket.byteToBuf(DPPTUCommands::HALT);

  return sendPacket(&myPacket);
}

int DPPTU::syncSendPacket(DPPTUPacket *packet) {
  if (myConnection == NULL || packet == NULL)
    return false;

  packet->byteToBuf(DPPTUCommands::DELIM);  //Automatically tacks on delimeter char
  //return myRobot->comStrN(ArCommands::TTY2, packet->getBuf(), packet->getLength());
// This was the last working function return
//  return myConnection->write(packet->getBuf(), packet->getLength());
  if (myConnection->write(packet->getBuf(), packet->getLength()) != -1) {
    char data[80], data1;
    int i = 0;
    bool errflag = false, wait = true, waitStar = true, exitflag = false;
    while((myConnection->read(&data1, 1,1) != -1 && data1 != 13  && i < 80) || !exitflag) {
//    while(myConnection->read(&data1, 1) != -1 && !(data1 == 13 || data1 == ' ') && i < 80) {
      if (data1 == '!') { 
        if ( myConnection->read(&data1, 1,1) != -1) {
          //if ( data1 == 'T' || data1 == 'P'); // This is Tilt Limit or Pan Limit
          if ( data1 == ' ') {errflag = true; wait = false; waitStar = true; exitflag = true;} //This is a real error
        }
      }
      if (data1 == '*') { waitStar = false; } // Reads all the past Callbacks.
      if ( !waitStar && data1 == ' ') { wait = false; } //This is the callback we are waiting
      if (!wait) { data[i++] = data1; exitflag = true;}
    } 
    data[i] = '\0';
    if (!errflag) {
//      cerr << "data " << data ;
      data[0] = ' ';
      return atoi(data);
    }
    // else there is an error
    std::cerr << "Err: " << data ;
    return false;
  }
  else 
    return false;
}

int DPPTU::sendPacket(DPPTUPacket *packet) {
  if (myConnection == NULL || packet == NULL)
    return false;

  packet->byteToBuf(DPPTUCommands::DELIM);  //Automatically tacks on delimeter char
  //return myRobot->comStrN(ArCommands::TTY2, packet->getBuf(), packet->getLength());
// This was the last working function return
//  return myConnection->write(packet->getBuf(), packet->getLength());
  if (myConnection->write(packet->getBuf(), packet->getLength()) != -1) {
    char data[80], data1;
    int i = 0;
    bool errflag = false;
    if(myConnection->read(&data1, 1,50) != -1) {
      if (data1 == '!') { 
        if ( myConnection->read(&data1, 1,1) != -1) {
          //if ( data1 == 'T' || data1 == 'P'); // This is Tilt Limit or Pan Limit
          if ( data1 == ' ') { //This is a real error
            errflag = true;
            while(myConnection->read(&data1, 1,1) != -1 && data1 != 13  && i < 80) 
              data[i++] = data1;
            data[i] = '\0';
	    std::cerr << "Err: " << data ;
            return false;
          }
        }
      }
    } 
    if (!errflag) {
      return true;
    }
    // else there is an error
    std::cerr << "Err: " << data ;
    return false;
  }
  else 
    return false;
}


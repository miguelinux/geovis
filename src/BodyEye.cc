#include <geovis/BodyEye.h>

BodyEye::BodyEye() {

  //EJES EN EL SISTEMA DE COORDENADAS DE LAS CAMARAS

  Ax[0] = (-4.66847*e1 + 60.7685*e2 + 2.16595*e3 + ee) ^ (e1);

  //Ax2 = -22.0384*e12 + 0.452788*e13 -0.182529*e14 -0.182529*e15 -16.1186*e23 -0.0141379*e24 -0.0141379*e25 + 0.00323499*e34 + 0.00323499*e35;
  
  Ax[1] = 20.0531*e12 + 2.12221*e13 + 0.00371301*e14 + 0.00371301*e15 + 2.70967*e23 -0.209611*e24 -0.209611*e25 -0.00118947*e34 -0.00118947*e35;  
  
  Ax[2] = -3.74287*e12 + 0.0715902*e13 -0.00105994*e14 -0.00105994*e15 -29.3551*e23 + 0.10719*e24 + 0.10719*e25 + 0.00117126*e34 + 0.00117126*e35;

  //EJES EN EL SISTEMA DE COORDENADAS DE EL BRAZO
  PoPTU=-44*e1+57*e2+16*e3+ee;
  PoRobot=-38.1535*e1 + 48.2871*e2 -10.582*e3+ee;
  PoCam=-34.861*e1+68.6186*e2+16.5802*e3+ee;

  PoPTU=AtoC(PoPTU);
  PoCam=AtoC(PoCam);
  PoRobot=AtoC(PoRobot);

  PoCam=-1*PoCam/(dot(PoCam,ee).get(0));

  eTilt=PoPTU^e1^ee;
  ePan=PoPTU^e2^ee;
  eRobot=PoRobot^e2^ee;

  /**********************************************************************/

  // Simplificamos las operaciones ya que en el 
  // inicio varios valores son = 1;

  tPos.v[0]=1;  // makeTranslatorC(0, 0, 0);
  rPos.v[0]=1;  // makeRotorC(0 ,0,1,0);
  rInc=makeRotorC(GEOMETER_INCLINACION,1,0,0);
  tEje=makeTranslatorC(67.5,-517.5,112.5);
  rPan.v[0]=1;  // makeRotorC(0 ,0,1,0);
  rTilt.v[0]=1; // makeRotorC(0 ,1,0,0);
  tOjo=makeTranslatorC(-45,-60,55);

  tLsr=makeTranslatorC(55,-310,130);

  rPI	 = rInc; // rPos * rInc;
  rPIPaT = rPI;  // rPI  * rPan * rTilt;
}

clifford BodyEye::RotatePoints( clifford *p, int nPoints, clifford Axis, double Ang ) {
  clifford P = dot( pdotEB( Axis ), Axis ); P.normalizeE();
  
  clifford Translator = makeTranslator( -P.v[1]/2, -P.v[2]/2, -P.v[3]/2 );
  clifford motor = Translator * LineToMotor( Axis, Ang );
  clifford invMotor = inverse(motor);
  
  for (register int i = 0; i < nPoints; i++) {
    p[i] = toAffine( motor * p[i] * invMotor );
  }
  
  return Translator;
}

void BodyEye::EyeBodyTransform( clifford *points, int nPoints, double TiltAng, double PanAng ) {
  register int i;
  for (i = 0; i < 3; i++)
    fAx[i] = Ax[i];  


  clifford Motor1 = RotatePoints( points, nPoints, fAx[0], TiltAng );
  for (i = 0; i < 3; i++)
    fAx[i] = toAffine( Motor1 * fAx[i] * inverse(Motor1) );  
  
  clifford Motor2 = RotatePoints( points, nPoints, fAx[1], -PanAng );
  for (i = 0; i < 3; i++)
    fAx[i] = toAffine( Motor2 * fAx[i] * inverse(Motor2) );

  
  clifford Motor3 = RotatePoints( points, nPoints, fAx[2], 0 );
  for (i = 0; i < 3; i++)
    fAx[i] = toAffine( Motor3 * fAx[i] * inverse(Motor3) );
    
  for (i = 0; i < nPoints; i++) points[i].normalizeE();

}

clifford BodyEye::EyeBodyTransform( clifford P, double TiltAng, double PanAng, double &dist, double &ang ) {
  clifford Q = P;
  // Transform the single point
  EyeBodyTransform( &Q, 1, TiltAng, PanAng );
  // Change coords for the robot's base
  double x = Q.get(3), y = -Q.get(1);
  dist = sqrt(x*x + y*y);
  ang = acos(fabs(x) / dist) / 0.01745;
  if (x > 0 && y < 0) ang = -ang;
  if (x < 0 && y > 0) ang = 180 - ang;
  if (x < 0 && y < 0) ang = ang - 180;
  
  Q.init(0); Q = x*e1 + y*e2;
  return Q;
}

clifford BodyEye::EyeBodyTransform( clifford P, double TiltAng, double PanAng ) {
  clifford Q = P;
  // Transform the single point
  EyeBodyTransform( &Q, 1, TiltAng, PanAng );
  Q = Q - 200*e1 + 400*e2 - 100*e3;
  // Invertir el eje Y
  Q.set( -1 * Q.get(2), 2 );

  return Q;
}


//NUEVAS FUNCIONES PARA TRANSFORMAR DATOS 
clifford BodyEye::EyeToArm( clifford P, double TiltAng, double PanAng ) {
  P=P/(5*dot(P,ee).get(0));

  clifford p2=(P.v[1]+PoCam.v[1])*e1+(P.v[2]+PoCam.v[2])*e2+(PoCam.v[3]-1.0*P.v[3])*e3+ee;
  p2=AtoC(p2);
  clifford Mp=exp(-0.5*PanAng*ePan);
  clifford iMp=exp(0.5*PanAng*ePan);
  clifford Mt=exp(0.5*TiltAng*eTilt);
  clifford iMt=exp(-0.5*TiltAng*eTilt);

  p2=Mp*(Mt*p2*iMt)*iMp; 	
		
  return p2;
}

clifford BodyEye::ArmToEye( clifford P, double TiltAng, double PanAng ) {
/********************************
 * Por causas de fuerza mayor	*
 * este código queda pendiente	*
 * ATTE.  JULIO			*
 ********************************/
  return P;
}

clifford BodyEye::GetEjeTilt( double PanAng ) {
  clifford M=exp(-0.5*PanAng*ePan);
  clifford iM=exp(0.5*PanAng*ePan);
  return (M*eTilt*iM);
}

clifford BodyEye::GetEjePan(){return ePan;}

/*****************************************************************/

void BodyEye::moveTo(float nX, float nY, float nZ, float nTh){
   tPos=makeTranslatorC(nX, nY, nZ);
   rPos=makeRotorC(nTh,0,1,0);

   rPI	  = rPos * rInc;
   rPIPaT = rPI  * rPan * rTilt;
};

void BodyEye::pan(float nP){
   rPan=makeRotorC(nP,0,1,0);

   rPIPaT = rPI  * rPan * rTilt;
};

void BodyEye::tilt(float nT){
   rTilt=makeRotorC(nT,1,0,0);

   rPIPaT = rPI  * rPan * rTilt;
};

clifford BodyEye::gotoEyeL(clifford punto){
  //	Translación al eje del Pan Tilt
  clifford tPanTilt	= rPI * tEje * invRotor(rPI);
  
  //	Tranlación al Ojo Izquierdo
  clifford tOjoL	= rPIPaT * tOjo * invRotor(rPIPaT);

  //	Motor de movimientos del Robot (con PanTilt)
  clifford mtPrPIPaT	= tPos * rPIPaT;

  //	Motor de movimiento completo de robot (Ojo Izq)
  clifford mMove	= tOjoL * tPanTilt * mtPrPIPaT;

  punto = mMove * punto * reverseConj(mMove);

  return ( desprecia(punto) );

};

clifford BodyEye::getMEyeL() {
  //	Translación al eje del Pan Tilt
  clifford tPanTilt	= rPI * tEje * invRotor(rPI);
  
  //	Tranlación al Ojo Izquierdo
  clifford tOjoL	= rPIPaT * tOjo * invRotor(rPIPaT);

  //	Motor de movimientos del Robot (con PanTilt)
  clifford mtPrPIPaT	= tPos * rPIPaT;

  //	Motor de movimiento completo de robot (Ojo Izq)
  clifford mMove	= tOjoL * tPanTilt * mtPrPIPaT;

  return ( mMove );

};

clifford BodyEye::gotoLaser(clifford punto){

  //	Translación al centro del Laser
  clifford tLaser	= rPI * tLsr * invRotor(rPI);

  //	Motor de movimientos del Robot (con Laser)
  clifford mtPrPI	= tPos * rPI;

  //	Motor de movimiento completo de robot (Laser)
  clifford mLaser	= tLaser * mtPrPI;

  punto = mLaser * punto * reverseConj(mLaser);

  return ( desprecia(punto) );
};

clifford BodyEye::getMLaser() {

  //	Translación al centro del Laser
  clifford tLaser	= rPI * tLsr * invRotor(rPI);

  //	Motor de movimientos del Robot (con Laser)
  clifford mtPrPI	= tPos * rPI;

  //	Motor de movimiento completo de robot (Laser)
  clifford mLaser	= tLaser * mtPrPI;

  return ( mLaser );
};

void BodyEye::usaSim(bool useSim){
  if (useSim)
    tLsr=makeTranslatorC(0,-310,0);
  else
    tLsr=makeTranslatorC(55,-310,130);
}


#ifndef BODY_EYE_H
#  define BODY_EYE_H

#  include <geovis/G410.h>
#  include <geovis/GlGeometer.h>

class BodyEye {
  private:
    clifford fAx[3];
    clifford ePan;
    clifford eTilt;
    clifford eRobot;

    clifford rPos;	// Rotor de Posición del robot
    clifford rInc;	// Rotor de Inclinación del robot
    clifford rPan;	// Rotor del Pan
    clifford rTilt;	// Rotor del Tilt
    clifford tPos; 	// Translador de la Posición del robot
    clifford tEje; 	// Translador hacia el eje de Pan Tilt
    clifford tOjo;	// Translador hacia el Ojo Izquierdo

    clifford tLsr; 	// Translador hacia el centro del laser

    clifford rPI;	// Rotor Posición-Inclinación
    clifford rPIPaT;	// Rotor Posición-Inclinación-Pan-Tilt

  public:
    clifford Ax[3];
    clifford PoPTU;
    clifford PoCam;
    clifford PoRobot;

    BodyEye();
    clifford RotatePoints( clifford *p, int nPoints, clifford Axis, double Ang );
    void EyeBodyTransform( clifford *points, int nPoints, double TiltAng, double PanAng );
    // Same as above, but only transforms one point and returns the angle and distance measured in the robot's base frame
    clifford EyeBodyTransform( clifford P, double TiltAng, double PanAng, double &dist, double &ang );
    clifford EyeBodyTransform( clifford P, double TiltAng, double PanAng );

    /******************************************************************/
    // TRANSFORMACIONES  JULIO
    clifford EyeToArm( clifford P, double TiltAng, double PanAng );
    clifford ArmToEye( clifford P, double TiltAng, double PanAng );
    clifford GetEjeTilt( double PanAng );
    clifford GetEjePan();

    /******************************************************************/

    // Se mueve a la posicion (nX, nY, nZ)
    void moveTo(float nX, float nY, float nZ, float nTh);

    // Pan to the given degrees.
    void pan (float nP);
    // Tilt to the given degrees.
    void tilt(float nT);

    // Translada el punto segun las coordenadas del Ojo Izquierdo
    clifford gotoEyeL(clifford punto);
    // Obtiene el motor que manda las entidades al Ojo Izquierdo
    clifford getMEyeL();
    // Translada el punto segun las coordenadas del Laser
    clifford gotoLaser(clifford punto);
    // Obtiene el motor que manda las entidades al Laser
    clifford getMLaser();
    // Ajuste de translación en el Laser
    void usaSim(bool useSim = true);

};

#endif


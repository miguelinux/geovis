#ifndef _MC_H_
#define _MC_H_

/*! \file mc.h
 * \brief header file for the user (\e public)
 *
 * This is the only source file provided to the user of the library.
 * It defines the main class MarchingCubes, and some global typedefs
 * like MC_VERTEX and MC_PRIMITIVE
 * \author Frederic Triquet
 */

/* for this poor MS Visual 4... DAMN ! */
#if (defined(WIN32) && _MSC_VER < 1200)
    typedef int bool;
    const bool true=1;
    const bool false=0;
# endif /* _MSC_VER */

struct MC_VERTEX {
  double x[3]; //!< the position of the point
  double n[3]; //!< the normal vector
};
struct MC_PRIMITIVE {
  /*! The position of the center of the primitive */
  double p[3]; //!< a 3D point
  /*! Over this distance, the primitive does not affect field values anymore */
  double r; //!< the ray of influence
  /*! This is required for some optimisations */
  double r2; //!< the square of r
};

#ifdef __cplusplus

/*! private implementation of the MarchingCubes class */
class MCP;
/*! error thrown on fatal error at initialization */
class McError {};

/*! the class given to the user */
class MarchingCubes {
public:
  MarchingCubes(int nbx,int nby,int nbz,
		double x0,double tx,
		double y0,double ty,
		double z0,double tz)
    /* For MS compiler, could you believe it ? */
#ifndef WIN32
    throw(McError)
#endif
    ;

  MarchingCubes(int nbx,int nby,int nbz,
		double x0,double tx,
		double y0,double ty,
		double z0,double tz,
		int nbvx,int nbvy,int nbvz)
    /* For MS compiler, could you believe it ? */
#ifndef WIN32
    throw(McError)
#endif
    ;

  ~MarchingCubes(void);
  /* mc.cpp  */
  int doMarchingCubes(int nb_primitives,MC_PRIMITIVE* skeleton,bool fusion);
  void printErrorCode(int error);

  MC_VERTEX* v;
  int* indices;

  int nb_vertices;
  int nb_triangles;

private:
  MCP* MC_Private;
};
#endif /* ifdef __cpluscplus */


/***************************** la passerelle pour le C */
#ifdef __cplusplus
extern "C" {
#else
  /*! Defined for C compatibility ONLY. */
  typedef char bool;
#endif /* ifdef __cplusplus */

  /*!
   * \warning Defined for C compatibility ONLY. May NOT be used from C++.
   */
  typedef void* MarchingCubesObject;

  /*! Encapsulates a call to \link MarchingCubes::MarchingCubes
   * MarchingCubes constructor\endlink.
   * \warning Defined for C compatibility ONLY. May NOT be used from C++.
   * \return an object needed as the first parameter of destroyMarchingCubes,
   * doMarchingCubes and printErrorCode
   * \sa MarchingCubes::MarchingCubes \sa destroyMarchingCubes
   * \sa doMarchingCubes \sa printErrorCode
   */
  MarchingCubesObject newMarchingCubes(int nbx,int nby,int nbz,
				       double x0,double tx,
				       double y0,double ty,
				       double z0,double tz);
  /*! Encapsulates a call to \link MarchingCubes::MarchingCubes
   * MarchingCubes constructor\endlink.
   * \warning Defined for C compatibility ONLY. May NOT be used from C++.
   * \return an object needed as the first parameter of destroyMarchingCubes,
   * doMarchingCubes and printErrorCode
   * \sa MarchingCubes::MarchingCubes \sa destroyMarchingCubes
   * \sa doMarchingCubes \sa printErrorCode
   */
  MarchingCubesObject newMarchingCubes2(int nbx,int nby,int nbz,
					double x0,double tx,
					double y0,double ty,
					double z0,double tz,
					int nbvx,int nbvy,int nbvz);
  /*! Encapsulates a call to \link MarchingCubes::~MarchingCubes
   * MarchingCubes destructor\endlink.
   * \warning Defined for C compatibility ONLY. May NOT be used from C++.
   * \sa MarchingCubes::~MarchingCubes \sa newMarchingCubes \sa doMarchingCubes
   */
  void destroyMarchingCubes(MarchingCubesObject This);
  /*! Encapsulates a call to MarchingCubes::doMarchingCubes.
   * \warning Defined for C compatibility ONLY. May NOT be used from C++.
   * \retval NO_ERROR when everything is OK
   * \retval \<NO_ERROR on error
   * \sa MarchingCubes::doMarchingCubes \sa printErrorCode \sa MarchingCubes::printErrorCode
   */
  int doMarchingCubes(MarchingCubesObject This,int nb_primitives,MC_PRIMITIVE* skeleton,bool fusion);
  /*! Encapsulates a call to MarchingCubes::printErrorCode.
   * \warning Defined for C compatibility ONLY. May NOT be used from C++.
   * \sa MarchingCubes::printErrorCode \sa doMarchingCubes \sa MarchingCubes::doMarchingCubes
   */
  void printErrorCode(MarchingCubesObject This,int error);

#ifdef __cplusplus
}
#endif /* ifdef __cplusplus -> extern "C"*/

#endif /* ifndef _MC_H_ */




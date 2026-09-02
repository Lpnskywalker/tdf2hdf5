/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfcoordinatesystem.h
 *  \brief Definition of TdfCoordinateSystem class.
 *
 *  This class stores information needed to define a unique coordinate
 *  system
 */
/*--------------------------------------------------------------------
  Copyright (C)  2004  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_COORDINATESYSTEM_H
#  define TAI_TDF_COORDINATESYSTEM_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfcoordinatesystem-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class CoordSystem;

/*!
 * \class TdfCoordinateSystem
 * \brief Data class for storing a coordinate system
 *
 *  This class contains all the information needed to describe a unique
 *  coordinate system.  A coordinate system is a set of data needed to
 *  describe a new coordinate system with respect to another (reference).
 *  Usually the reference coordinate system is the global coordinate
 *  system.
 *
 * \sa TdfAssembly
 */
class TdfCoordinateSystem : public TDF
{
public:
  TdfCoordinateSystem();
  ~TdfCoordinateSystem();
  TdfCoordinateSystem( const TdfCoordinateSystem& src );
  TdfCoordinateSystem& operator=( const TdfCoordinateSystem& src );

  friend bool operator==( const TdfCoordinateSystem& lhs, const TdfCoordinateSystem& rhs );
  friend bool operator!=( const TdfCoordinateSystem& lhs, const TdfCoordinateSystem& rhs );

  TdfStatus setXTranslation( double x );
  TdfStatus setYTranslation( double y );
  TdfStatus setZTranslation( double z );

  TdfStatus setXRotation( double x );
  TdfStatus setYRotation( double y );
  TdfStatus setZRotation( double z );

  TdfStatus xTranslation( double& x ) const;
  TdfStatus yTranslation( double& y ) const;
  TdfStatus zTranslation( double& z ) const;

  TdfStatus xRotation( double& x ) const;
  TdfStatus yRotation( double& y ) const;
  TdfStatus zRotation( double& z ) const;

private:
  TdfCoordinateSystemInternal* vData;

  friend class TdfAssembly;
  friend class TdfAssemblyInternal;
  friend class TdfPart;
  friend class TdfTest;
  friend class TdfIoData;

  void setInternalData( const CoordSystem& cs );
  const CoordSystem& internalData() const;
};


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::TdfCoordinateSystem
 */
/*!
 * \brief  Default constructor
 *
 *  Creates a TdfCoordinateSystem with the following default settings:
 *  \verbatim
      X Translation     0.0 m
      Y Translation     0.0 m
      Z Translation     0.0 m
      X Rotation        0.0 degrees
      Y Rotation        0.0 degrees
      Z Rotation        0.0 degrees
    \endverbatim
 *
 * \sa  TdfCoordinateSystem(const TdfCoordinateSystem &), ~TdfCoordinateSystem()
 */
inline TdfCoordinateSystem::TdfCoordinateSystem()
{
  vData = TdfCoordinateSystem_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::~TdfCoordinateSystem
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfCoordinateSystem(), TdfCoordinateSystem(const TdfCoordinateSystem &)
 */
inline TdfCoordinateSystem::~TdfCoordinateSystem()
{
  TdfCoordinateSystem_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::TdfCoordinateSystem
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a TdfCoordinateSystem that is a copy of another coorinate system
 *
 * \param src  TdfCoordinateSystem to copy data from
 *
 * \sa  TdfCoordinateSystem(), ~TdfCoordinateSystem(), operator=()
 */
inline TdfCoordinateSystem::TdfCoordinateSystem( const TdfCoordinateSystem& src )
{
  vData = TdfCoordinateSystem_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfCoordinateSystem to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfCoordinateSystem(const TdfCoordinateSystem &)
 */
inline TdfCoordinateSystem& TdfCoordinateSystem::operator=( const TdfCoordinateSystem& src )
{
  TdfCoordinateSystem_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfCoordinateSystem
 * \brief   Equality operator
 *
 *  Checks to see if the two specified instances of the class are identical
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the two instances are identical, false otherwise
 *
 * \sa  operator!=()
 */
inline bool operator==( const TdfCoordinateSystem& lhs, const TdfCoordinateSystem& rhs )
{
  return TaiIntToBool( TdfCoordinateSystem_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfCoordinateSystem
 * \brief   Inequality operator
 *
 *  Checks to see if the two specified instances of the class are different
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the two instances are different, false otherwise
 *
 * \sa  operator==()
 */
inline bool operator!=( const TdfCoordinateSystem& lhs, const TdfCoordinateSystem& rhs )
{
  return TaiIntToBool( TdfCoordinateSystem_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::setXTranslation
 */
/*!
 * \brief  Sets the x translation (meters)
 *
 *   This function sets the x translation for this coordinate system.  The x
 *   translation is with respect to a reference coordinate system.  The
 *   reference coordinate system is the global coordinate system.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  xTranslation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::setXTranslation( double x )
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_setXTranslation( vData, x ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::setYTranslation
 */
/*!
 * \brief  Sets the y translation (meters)
 *
 *   This function sets the y translation for this coordinate system.  The y
 *   translation is with respect to a reference coordinate system.  The
 *   reference coordinate system is the global coordinate system.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  yTranslation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::setYTranslation( double y )
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_setYTranslation( vData, y ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::setZTranslation
 */
/*!
 * \brief  Sets the z translation (meters)
 *
 *   This function sets the z translation for this coordinate system.  The z
 *   translation is with respect to a reference coordinate system.  The
 *   reference coordinate system is the global coordinate system.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  zTranslation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::setZTranslation( double z )
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_setZTranslation( vData, z ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::setXRotation
 */
/*!
 * \brief  Sets the x rotation (degree)
 *
 *   This function sets the x rotation for this coordinate system.  The x
 *   rotation is with respect to a reference coordinate system.  The rotation
 *   is about the X Axis of the reference coordinate system . The reference
 *   coordinate system is the global coordinate system.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  xRotation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::setXRotation( double x )
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_setXRotation( vData, x ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::setYRotation
 */
/*!
 * \brief  Sets the y rotation (degree)
 *
 *   This function sets the y rotation for this coordinate system.  The y
 *   rotation is with respect to a reference coordinate system.  The rotation
 *   is about the Y Axis of the reference coordinate system . The reference
 *   coordinate system is the global coordinate system.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  yRotation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::setYRotation( double y )
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_setYRotation( vData, y ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::setZRotation
 */
/*!
 * \brief  Sets the z rotation (degree)
 *
 *   This function sets the z rotation for this coordinate system.  The z
 *   rotation is with respect to a reference coordinate system.  The rotation
 *   is about the Z Axis of the reference coordinate system . The reference
 *   coordinate system is the global coordinate system.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  zRotation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::setZRotation( double z )
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_setZRotation( vData, z ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::xTranslation()
 */
/*!
 * \brief  Retrieves the x translation for the coordinate system.
 *
 * \if CppDoc
 *   \param x  Return value. The x translation is with respect to a reference
 *             coordinate system.  This reference coordinate system  is the global
 *             coordinate system.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the x translation with respect to a reference
 *           coordinate system.  This reference coordinate system  is the global
 *           coordinate system .
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setXTranslation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::xTranslation( double& x ) const
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_xTranslation( vData, &x ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::yTranslation()
 */
/*!
 * \brief  Retrieves the y translation for the coordinate system.
 *
 * \if CppDoc
 *   \param y  Return value. The y translation is with respect to a reference
 *             coordinate system.  This reference coordinate system  is the global
 *             coordinate system.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the y translation with respect to a reference
 *           coordinate system.  This reference coordinate system  is the global
 *           coordinate system .
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setYTranslation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::yTranslation( double& y ) const
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_yTranslation( vData, &y ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::zTranslation()
 */
/*!
 * \brief  Retrieves the z translation for the coordinate system
 *
 * \if CppDoc
 *   \param z  Return value. The z translation is with respect to a reference
 *             coordinate system.  This reference coordinate system  is the global
 *             coordinate system.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the z translation with respect to a reference
 *           coordinate system.  This reference coordinate system  is the global
 *           coordinate system .
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setZTranslation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::zTranslation( double& z ) const
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_zTranslation( vData, &z ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::xRotation()
 */
/*!
 * \brief  Retrieves the x rotation for the coordinate system.
 *
 * \if CppDoc
 *   \param x  Return value. The x rotation is with respect to a reference
 *             coordinate system's X Axis. This reference coordinate system  is
 *             the global coordinate system.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the x rotation with respect to a reference
 *           coordinate system's X Axis. This reference coordinate system  is
 *           the global coordinate system.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setXRotation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::xRotation( double& x ) const
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_xRotation( vData, &x ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::yRotation()
 */
/*!
 * \brief  Retrieves the y rotation for the coordinate system.
 *
 * \if CppDoc
 *   \param y  Return value. The y rotation is with respect to a reference
 *             coordinate system's Y Axis. This reference coordinate system  is
 *             the global coordinate system .
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the y rotation with respect to a reference
 *           coordinate system's Y Axis. This reference coordinate system  is
 *           the global coordinate system.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setYRotation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::yRotation( double& y ) const
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_yRotation( vData, &y ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::zRotation()
 */
/*!
 * \brief  Retrieves the z rotation for the coordinate system.
 *
 * \if CppDoc
 *   \param z  Return value. The z rotation is with respect to a reference
 *             coordinate system's Z Axis. This reference coordinate system  is
 *             the global coordinate system.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the z rotation with respect to a reference
 *           coordinate system's Z Axis. This reference coordinate system  is
 *           the global coordinate system.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setZRotation()
 */
inline TDF::TdfStatus TdfCoordinateSystem::zRotation( double& z ) const
{
  return static_cast<TDF::TdfStatus>( TdfCoordinateSystem_zRotation( vData, &z ) );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::setInternalData
 */
/*!
 * \brief  Fills the data structure using internal data structures
 *
 * \param cs  Internal data structure to copy from
 *
 * \sa  internalData()
 */
inline void TdfCoordinateSystem::setInternalData( const CoordSystem& cs )
{
  TdfCoordinateSystem_setInternalData( vData, &cs );
}

/*----------------------------------------------------------------------
 *  TdfCoordinateSystem::internalData
 */
/*!
 * \brief  Retrieves the coordinate system data using internal data structures
 *
 * \return  Returns the internal data structure containing the coordinate
 *          system.
 *
 * \sa  setInternalData()
 */
inline const CoordSystem& TdfCoordinateSystem::internalData() const
{
  return *TdfCoordinateSystem_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

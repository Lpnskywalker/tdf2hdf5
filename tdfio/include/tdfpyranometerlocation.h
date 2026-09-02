/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfpyranometerlocation.h
 *  \brief Definition of TdfPyranometerLocation class.
 *
 *  This file contains the definition of the TdfPyranometerLocation
 *  class, which is a class provided for accessing a the properties
 *  of a pyranometer location in the model.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_PYRANOMETER_LOCATION_H
#  define TAI_TDF_PYRANOMETER_LOCATION_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfproperty.h"
#  include "tdfpyranometerlocation-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfPyranometerLocationInternal;
class PyranometerLocation;

/*!
 * \class TdfPyranometerLocation
 * \brief Data class for specifying and retrieving pyranometer location
 *        properties
 */
class TdfPyranometerLocation : public TDF
{
public:
  TdfPyranometerLocation();
  ~TdfPyranometerLocation();
  TdfPyranometerLocation( const TdfPyranometerLocation& src );
  TdfPyranometerLocation& operator=( const TdfPyranometerLocation& src );

  friend bool operator==( const TdfPyranometerLocation& lhs, const TdfPyranometerLocation& rhs );
  friend bool operator!=( const TdfPyranometerLocation& lhs, const TdfPyranometerLocation& rhs );

  TdfStatus setDescription( const char* description );
  TdfStatus setElemID( int elemID );
  TdfStatus setFrontFace( bool frontFace );
  TdfStatus setDesiredIncomingFlux( const TdfProperty& property );

  const char* description() const;
  int elemID() const;
  bool frontFace() const;
  TdfProperty desiredIncomingFlux() const;

private:
  TdfPyranometerLocationInternal* vData;

  friend class TdfIO;
  friend class TdfPart;
  friend class TdfTest;

  void setInternalData( const PyranometerLocation& loc );
  const PyranometerLocation& internalData() const;
};

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::TdfPyranometerLocation
 */
/*!
 * \brief  Default constructor
 *
 * \sa  ~TdfPyranometerLocation()
 */
inline TdfPyranometerLocation::TdfPyranometerLocation()
{
  vData = TdfPyranometerLocation_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::~TdfPyranometerLocation
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfPyranometerLocation()
 */
inline TdfPyranometerLocation::~TdfPyranometerLocation()
{
  TdfPyranometerLocation_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::TdfPyranometerLocation
 */
/*!
 * \brief  Copy constructor
 *
 * Creates a TdfPyranometerLocation that is a copy of another
 * pyranometer location
 *
 * \param src   TdfPyranometerLocation to copy data from
 *
 * \sa  TdfPyranometerLocation(), ~TdfPyranometerLocation()
 */
inline TdfPyranometerLocation::TdfPyranometerLocation( const TdfPyranometerLocation& src )
{
  vData = TdfPyranometerLocation_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src   TdfPyranometerLocation to copy data from
 */
inline TdfPyranometerLocation& TdfPyranometerLocation::operator=(
  const TdfPyranometerLocation& src )
{
  TdfPyranometerLocation_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfPyranometerLocation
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
inline bool operator==( const TdfPyranometerLocation& lhs, const TdfPyranometerLocation& rhs )
{
  return TaiIntToBool( TdfPyranometerLocation_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfPyranometerLocation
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
inline bool operator!=( const TdfPyranometerLocation& lhs, const TdfPyranometerLocation& rhs )
{
  return TaiIntToBool( TdfPyranometerLocation_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::setDescription
 */
/*!
 * \brief  Sets the description of the pyranometer location.
 *
 * \param description  Description to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  description()
 */
inline TDF::TdfStatus TdfPyranometerLocation::setDescription( const char* description )
{
  return static_cast<TDF::TdfStatus>( TdfPyranometerLocation_setDescription( vData, description ) );
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::setElemID
 */
/*!
 * \brief  Sets the element ID of the pyranometer location (must be >= 0).
 *
 * \param elemID  Element id of the pyranometer location.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  elemID()
 */
inline TDF::TdfStatus TdfPyranometerLocation::setElemID( int elemID )
{
  return static_cast<TDF::TdfStatus>( TdfPyranometerLocation_setElemID( vData, elemID ) );
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::setFrontFace
 */
/*!
 * \brief  Sets the flag indicating if the pyranometer location is attached
 *         to the front or back face of the element.
 *
 * \param frontFace  True if front face, false if back.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  frontFace()
 */
inline TDF::TdfStatus TdfPyranometerLocation::setFrontFace( bool frontFace )
{
  return static_cast<TDF::TdfStatus>(
    TdfPyranometerLocation_setFrontFace( vData, TaiBoolToInt( frontFace ) ) );
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::setDesiredIncomingFlux
 */
/*!
 * \brief  Sets the desired incoming flux at the pyranometer location.
 *
 * \param property  Property containing desired incoming flux.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  desiredIncomingFlux()
 */
inline TDF::TdfStatus TdfPyranometerLocation::setDesiredIncomingFlux( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>(
    TdfPyranometerLocation_setDesiredIncomingFlux( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::description
 */
/*!
 * \brief  Retrieves the description of the pyranometer location.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the description of the pyranometer location.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setDescription()
 */
inline const char* TdfPyranometerLocation::description() const
{
  return TdfPyranometerLocation_description( vData );
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::elemID
 */
/*!
 * \brief  Retrieves the element ID of the pyranometer location.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the element ID of the pyranometer location.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setElemID()
 */
inline int TdfPyranometerLocation::elemID() const
{
  return TdfPyranometerLocation_elemID( vData );
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::frontFace
 */
/*!
 * \brief  Retrieves flag indicating if the pyranometer location is attached
 *         to the front or back face of the element.
 *
 * \return  Returns true if the pyranometer location is on the front face of the
 *          element, false otherwise.
 *
 * \sa  setFrontFace(), elemID()
 */
inline bool TdfPyranometerLocation::frontFace() const
{
  return TaiIntToBool( TdfPyranometerLocation_frontFace( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPyranometerLocation::desiredIncomingFlux
 */
/*!
 * \brief  Retrieves the desired incoming flux of the pyranometer location.
 *
 * \return  Returns TdfProperty containing the desired incoming flux of the
 *          pyranometer location.
 *
 * \sa  setDesiredIncomingFlux()
 */
inline TdfProperty TdfPyranometerLocation::desiredIncomingFlux() const
{
  TdfProperty fluxProp;
  TdfPyranometerLocation_desiredIncomingFlux( vData, fluxProp.vData );
  return fluxProp;
}

inline void TdfPyranometerLocation::setInternalData( const PyranometerLocation& loc )
{
  TdfPyranometerLocation_setInternalData( vData, &loc );
}

inline const PyranometerLocation& TdfPyranometerLocation::internalData() const
{
  return *TdfPyranometerLocation_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_PYRANOMETER_LOCATION_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

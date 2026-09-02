/** @addtogroup referencegroup
 *
 *  @{
 */

/*!
 *  \file  tdftransmission.h
 *  \brief Definition of TdfTransmission class.
 *
 *  This file contains the definition of the TdfTransmission class,
 *  which is a data class for defining a transmission.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2002  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_TRANSMISSION_H
#  define TAI_TDF_TRANSMISSION_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfglobal.h"
#  include "tdftransmission-wrapper.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TransmissionDef;
class TdfTransmissionInternal;


/*!
 * \class TdfTransmission
 * \brief Data class that stores transmission parameters
 *
 *  This data class stores the transmission parameters that are
 *  required by the engine model when a transmission model is being
 *  used.
 */
class TdfTransmission : public TDF
{
public:
  TdfTransmission();
  ~TdfTransmission();
  TdfTransmission( const TdfTransmission& src );
  TdfTransmission& operator=( const TdfTransmission& src );

  friend bool operator==( const TdfTransmission& lhs, const TdfTransmission& rhs );
  friend bool operator!=( const TdfTransmission& lhs, const TdfTransmission& rhs );

  TdfStatus setName( const char* name );
  TdfStatus setMass( float massValue );
  TdfStatus setEfficiency( float eff );
  TdfStatus setTransmissionCurve( int curve );

  const char* name() const;
  TdfStatus mass( float& massValue ) const;
  TdfStatus efficiency( float& effValue ) const;
  TdfStatus transmissionCurve( int& transCurve ) const;

private:
  TdfTransmissionInternal* vData;

  friend class TdfIO;
  friend class TdfTest;

  void setInternalData( const TransmissionDef& trans );
  const TransmissionDef& internalData() const;
};

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfTransmission::TdfTransmission
 */
/*!
 * \brief  Default constructor
 *
 *  Creates a  TdfTransmission with the following default settings:
 *  <table>
 *   <tr><td> Name               </td> <td> "Default Transmission"  </td></tr>
 *   <tr><td> Mass               </td> <td> 100.0 kg                </td></tr>
 *   <tr><td> Efficiency         </td> <td> 0.9                     </td></tr>
 *   <tr><td> Transmission curve </td> <td> 1 - "Default Trans Map" </td></tr>
 *  </table>
 *
 * \sa  TdfTransmission(const TdfTransmission &), ~TdfTransmission()
 */
inline TdfTransmission::TdfTransmission()
{
  vData = TdfTransmission_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfTransmission::~TdfTransmission
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfTransmission(), TdfTransmission(const TdfTransmission &)
 */
inline TdfTransmission::~TdfTransmission()
{
  TdfTransmission_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfTransmission::TdfTransmission
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a TdfTransmission that is a copy of the specified transmission
 *
 * \param src  Transmission to copy data from
 *
 * \sa  TdfTransmission(), ~TdfTransmission(), operator=()
 */
inline TdfTransmission::TdfTransmission( const TdfTransmission& src )
{
  vData = TdfTransmission_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfTransmission::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  Copies the transmission data from the specified transmission to the
 *  current transmission.
 *
 * \param src  Transmission to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfTransmission(const TdfTransmission &)
 */
inline TdfTransmission& TdfTransmission::operator=( const TdfTransmission& src )
{
  TdfTransmission_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \brief  Equality operator
 *
 *  Checks to see if both specified instances of TdfTransmission are
 *  identical.
 *
 * \param lhs  Instance of TdfTransmission on left hand side of operator
 * \param rhs  Instance of TdfTransmission on right hand side of operator
 *
 * \return  Returns true if the two instances are identical, false otherwise
 *
 * \sa  operator!=()
 */
inline bool operator==( const TdfTransmission& lhs, const TdfTransmission& rhs )
{
  return TaiIntToBool( TdfTransmission_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \brief  Inequality operator
 *
 *  Checks to see if both specified instances of TdfTransmission are
 *  different.
 *
 * \param lhs  Instance of TdfTransmission on left hand side of operator
 * \param rhs  Instance of TdfTransmission on right hand side of operator
 *
 * \return  Returns true if the two instances are different, false otherwise
 *
 * \sa  operator==()
 */
inline bool operator!=( const TdfTransmission& lhs, const TdfTransmission& rhs )
{
  return TaiIntToBool( TdfTransmission_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfTransmission::setName
 */
/*!
 * \brief  Sets the transmission name
 *
 *  Transmission names are limited to 1022 characters.  Names that are
 *  longer than that will have all extra characters discarded.
 *  If the specified name is a nullptr pointer, the name will be cleared.
 *
 * \param name  Name to store for the transmission
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa name(), setMass(), setEfficiency(), setTransmissionCurve()
 */
inline TDF::TdfStatus TdfTransmission::setName( const char* name )
{
  return static_cast<TDF::TdfStatus>( TdfTransmission_setName( vData, name ) );
}

/*----------------------------------------------------------------------
 *  TdfTransmission::setMass
 */
/*!
 * \brief  Sets the mass of the transmission
 *
 *  The specified mass value must be >= 0.
 *
 * \param massValue  Mass of transmission, kg
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  mass(), setName(), setEfficiency(), setTransmissionCurve()
 */
inline TDF::TdfStatus TdfTransmission::setMass( float massValue )
{
  return static_cast<TDF::TdfStatus>( TdfTransmission_setMass( vData, massValue ) );
}

/*----------------------------------------------------------------------
 *  TdfTransmission::setEfficiency
 */
/*!
 * \brief  Sets the transmission efficiency
 *
 *  The specified efficiency must be in the range [0.0 - 1.0].
 *
 * \param eff  Efficiency of the transmission
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  efficiency(), setName(), setMass(), setTransmissionCurve()
 */
inline TDF::TdfStatus TdfTransmission::setEfficiency( float eff )
{
  return static_cast<TDF::TdfStatus>( TdfTransmission_setEfficiency( vData, eff ) );
}

/*----------------------------------------------------------------------
 *  TdfTransmission::setTransmissionCurve
 */
/*!
 * \brief  Sets the transmission Power vs RPM curve
 *
 *  The transmission curve is the curve that maps the engine power to
 *  the engine speed.  This curve is a simplification of an engine map.
 *  The required power to move the vehicle at the desired speed is
 *  computed by the engine model, and the associated engine speed (RPM)
 *  is taken from this curve.
 *
 * \param curve  Transmission curve ID.  This must be a valid curve ID
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  transmissionCurve(), setName(), setMass(), setEfficiency()
 */
inline TDF::TdfStatus TdfTransmission::setTransmissionCurve( int curve )
{
  return static_cast<TDF::TdfStatus>( TdfTransmission_setTransmissionCurve( vData, curve ) );
}

/*----------------------------------------------------------------------
 *  TdfTransmission::name
 */
/*!
 * \brief  Retrieves the transmission name
 *
 * \return  Returns the name of the transmission.  This will never be
 *          a nullptr pointer
 *
 * \sa  setName(), mass(), efficiency(), transmissionCurve()
 */
inline const char* TdfTransmission::name() const
{
  return TdfTransmission_name( vData );
}

/*----------------------------------------------------------------------
 *  TdfTransmission::mass
 */
/*!
 * \brief  Retrieves the transmission mass
 *
 * \param massValue  Return value.  The transmission mass, kg
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setMass(), name(), efficiency(), transmissionCurve()
 */
inline TDF::TdfStatus TdfTransmission::mass( float& massValue ) const
{
  return static_cast<TDF::TdfStatus>( TdfTransmission_mass( vData, &massValue ) );
}

/*----------------------------------------------------------------------
 *  TdfTransmission::efficiency
 */
/*!
 * \brief  Retrieves the transmission efficiency
 *
 * \param effValue  Return value.  The transmission efficiency
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setEfficiency(), name(), mass(), transmissionCurve()
 */
inline TDF::TdfStatus TdfTransmission::efficiency( float& effValue ) const
{
  return static_cast<TDF::TdfStatus>( TdfTransmission_efficiency( vData, &effValue ) );
}

/*----------------------------------------------------------------------
 *  TdfTransmission::transmissionCurve
 */
/*!
 * \brief  Retrieves the transmission curve
 *
 *  Retrieves the engine power vs engine speed curve that is used to
 *  retrieve the engine speed from the required power output.
 *
 * \param transCurve  Return value.  Curve ID of the transmission curve
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setTransmissionCurve(), name(), mass(), efficiency()
 */
inline TDF::TdfStatus TdfTransmission::transmissionCurve( int& transCurve ) const
{
  return static_cast<TDF::TdfStatus>( TdfTransmission_transmissionCurve( vData, &transCurve ) );
}

inline void TdfTransmission::setInternalData( const TransmissionDef& trans )
{
  TdfTransmission_setInternalData( vData, &trans );
}

inline const TransmissionDef& TdfTransmission::internalData() const
{
  return *TdfTransmission_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_TRANSMISSION_H */
/** @} */  // end of reference group
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

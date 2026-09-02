/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfthermalprobe.h
 *  \brief Definition of TdfThermalProbe class.
 *
 *  This file contains the definition of the TdfThermalProbe class, which
 *  provides access to thermal probe data.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_THERMAL_PROBE_H
#  define TAI_TDF_THERMAL_PROBE_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfthermalprobe-wrapper.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class ThermalProbe;
class TdfThermalProbeInternal;

/*!
 * \class TdfThermalProbe
 * \brief Data class for retrieving thermal probe information.
 */
class TdfThermalProbe : public TDF
{
public:
  TdfThermalProbe();
  ~TdfThermalProbe();
  TdfThermalProbe( const TdfThermalProbe& src );
  TdfThermalProbe& operator=( const TdfThermalProbe& src );

  const char* name() const;
  int elemID() const;
  TdfStatus location( float& x, float& y, float& z ) const;
  float depth() const;

private:
  TdfThermalProbeInternal* vData;

  friend class TdfIO;

  void setInternalData( const ThermalProbe& probe );
};

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfThermalProbe::TdfThermalProbe
 */
/*!
 * \brief  Default constructor
 *
 * \sa  TdfThermalProbe(const TdfThermalProbe &), ~TdfThermalProbe()
 */
inline TdfThermalProbe::TdfThermalProbe()
{
  vData = TdfThermalProbe_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfThermalProbe::~TdfThermalProbe
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfThermalProbe(), TdfThermalProbe(const TdfThermalProbe &)
 */
inline TdfThermalProbe::~TdfThermalProbe()
{
  TdfThermalProbe_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfThermalProbe::TdfThermalProbe
 */
/*!
 * \brief  Copy constructor
 *
 * Creates a TdfThermalProbe that is a copy of another thermal probe
 *
 * \param src  TdfThermalProbe to copy data from
 *
 * \sa  TdfThermalProbe(), ~TdfThermalProbe(), operator=()
 */
inline TdfThermalProbe::TdfThermalProbe( const TdfThermalProbe& src )
{
  vData = TdfThermalProbe_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfThermalProbe::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfThermalProbe to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfThermalProbe(const TdfThermalProbe &)
 */
inline TdfThermalProbe& TdfThermalProbe::operator=( const TdfThermalProbe& src )
{
  TdfThermalProbe_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfThermalProbe::name
 */
/*!
 * \brief  Retrieve the name of the thermal probe
 *
 * \return  Returns the name of the thermal probe
 */
inline const char* TdfThermalProbe::name() const
{
  return TdfThermalProbe_name( vData );
}

/*----------------------------------------------------------------------
 *  TdfThermalProbe::elemID
 */
/*!
 * \brief  Retrieve the ID of the selected element that was used to define
 *         the thermal probe. The selected element and the depth are used
 *         to define the thermal probe.
 *
 * \return  Returns the ID of the element that was selected to define the
 *          thermal probe. Returns -1 if the thermal probe was defined only
 *          by an (x, y, z) location.
 */
inline int TdfThermalProbe::elemID() const
{
  return TdfThermalProbe_elemID( vData );
}

/*----------------------------------------------------------------------
 *  TdfThermalProbe::location
 */
/*!
 * \brief  Retrieve the location of the thermal probe
 *
 * \if CppDoc
 *   \param x   Return value.  X coordinate (meters)
 *   \param y   Return value.  Y coordinate (meters)
 *   \param z   Return value.  Z coordinate (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [x,y,z]
 *           - x: X coordinate (meters)
 *           - y: Y coordinate (meters)
 *           - z: Z coordinate (meters)
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfThermalProbe::location( float& x, float& y, float& z ) const
{
  return static_cast<TDF::TdfStatus>( TdfThermalProbe_location( vData, &x, &y, &z ) );
}

/*----------------------------------------------------------------------
 *  TdfThermalProbe::depth
 */
/*!
 * \brief  Retrieve the depth setting of the thermal probe
 *
 * \return  Thermal probe depth (meters)
 */
inline float TdfThermalProbe::depth() const
{
  return TdfThermalProbe_depth( vData );
}

inline void TdfThermalProbe::setInternalData( const ThermalProbe& probe )
{
  TdfThermalProbe_setInternalData( vData, &probe );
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

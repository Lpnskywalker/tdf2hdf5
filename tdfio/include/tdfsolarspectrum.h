/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfsolarspectrum.h
 *  \brief Definition of TdfSolarSpectrum class.
 *
 *  The TdfSolarSpectrum class is used in other classes (ie. TdfPart,
 *  TdfEnvironment, etc.).  The TdfSolarSpectrum stores the spectral shape
 *  of the solar energy in the model.  This spectral shape is used with
 *  spectral transparent materials to define the transparent properties
 *  used in the thermal simulation.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_SOLAR_SPECTRUM_H
#  define TAI_TDF_SOLAR_SPECTRUM_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfsolarspectrum-wrapper.h"
/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfSolarSpectrumInternal;
class SolarSpectrum;

/*!
 * \class TdfSolarSpectrum
 * \brief Data class that stores the spectral shape of solar energy
 *
 *  The spectral shape of solar energy is used in the thermal simulation
 *  with transparent materials that are defined using spectral transmittance
 *  and reflectance properties.
 */
class TdfSolarSpectrum : public TDF
{
public:
  TdfSolarSpectrum();
  ~TdfSolarSpectrum();
  TdfSolarSpectrum( const TdfSolarSpectrum& src );
  TdfSolarSpectrum& operator=( const TdfSolarSpectrum& src );

  enum TdfSpectrumType { Constant, Blackbody, Curve, StandardASTM };

  TdfStatus setType( TdfSpectrumType type );
  TdfSpectrumType type() const;

  TdfStatus setBlackbodyTemperature( float temperature );
  TdfStatus blackbodyTemperature( float& temperature ) const;

  TdfStatus setCurve( int curveID );
  TdfStatus curve( int& curveID ) const;

private:
  TdfSolarSpectrumInternal* vData;

  friend class TdfPart;
  friend class TdfEnvironment;

  void setInternalData( const SolarSpectrum& );
  const SolarSpectrum& internalData() const;
};


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*!
 * \enum TdfSolarSpectrum::TdfSpectrumType
 *
 *  Enumerated type used to indicate how the solar spectral shape is defined.
 */
/*!
 * \var TdfSolarSpectrum::TdfSpectrumType TdfSolarSpectrum::Constant
 *
 *  Indicates that there is no spectral variation in the solar energy.
 *  The same radiance value is used at each wavelength.
 */
/*!
 * \var TdfSolarSpectrum::TdfSpectrumType TdfSolarSpectrum::Blackbody
 *
 *  Indicates that the solar spectrum is defined as a Blackbody Planck
 *  curve at a specified temperature.
 */
/*!
 * \var TdfSolarSpectrum::TdfSpectrumType TdfSolarSpectrum::Curve
 *
 *  Indicates that the solar spectrum is defined using a
 *  TDF::SpectralRadianceCurve type curve.
 */
/*!
 * \var TdfSolarSpectrum::TdfSpectrumType TdfSolarSpectrum::StandardASTM
 *
 *  Indicates that the solar spectrum is defined using the ASTM
 *  (American Society for Testing and Materials) reference spectra for
 *  Air Mass 1.5.
 *
 *  http://rredc.nrel.gov/solar/spectra/am1.5/
 */


/*----------------------------------------------------------------------
 *  TdfSolarSpectrum::TdfSolarSpectrum
 */
/*!
 * \brief  Default constructor
 *
 * \sa  TdfSolarSpectrum(const TdfSolarSpectrum &), ~TdfSolarSpectrum()
 */
inline TdfSolarSpectrum::TdfSolarSpectrum()
{
  vData = TdfSolarSpectrum_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfSolarSpectrum::~TdfSolarSpectrum
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfSolarSpectrum(), TdfSolarSpectrum(const TdfSolarSpectrum &)
 */
inline TdfSolarSpectrum::~TdfSolarSpectrum()
{
  TdfSolarSpectrum_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolarSpectrum::TdfSolarSpectrum
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a TdfSolarSpectrum that is a copy of another solar spectrum
 *
 * \param src  TdfSolarSpectrum to copy data from
 *
 * \sa  TdfSolarSpectrum(), ~TdfSolarSpectrum(), operator=()
 */
inline TdfSolarSpectrum::TdfSolarSpectrum( const TdfSolarSpectrum& src )
{
  vData = TdfSolarSpectrum_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfSolarSpectrum::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfSolarSpectrum to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfSolarSpectrum(const TdfSolarSpectrum &)
 */
inline TdfSolarSpectrum& TdfSolarSpectrum::operator=( const TdfSolarSpectrum& src )
{
  TdfSolarSpectrum_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfSolarSpectrum::setType
 */
/*!
 * \brief  Sets the type that indicates how the solar spectrum is defined
 *
 * \param type  Solar spectrum type to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  type(), setBlackbodyTemperature(), setCurve()
 */
inline TDF::TdfStatus TdfSolarSpectrum::setType( TdfSpectrumType type )
{
  return static_cast<TDF::TdfStatus>( TdfSolarSpectrum_setType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfSolarSpectrum::type
 */
/*!
 * \brief  Retrieves the type that indicates how the solar spectrum is defined
 *
 * \return  Returns the solar spectrum type
 *
 * \sa  setType()
 */
inline TdfSolarSpectrum::TdfSpectrumType TdfSolarSpectrum::type() const
{
  return static_cast<TdfSolarSpectrum::TdfSpectrumType>( TdfSolarSpectrum_type( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolarSpectrum::setBlackbodyTemperature
 */
/*!
 * \brief  Sets the blackbody temperature to define the solar spectrum
 *
 *  The blackbody temperature is the temperature at which a true blackbody
 *  object is emitting.  The solar spectral shape will be defined as a
 *  Planck curve at the specified temperature.
 *
 *  Note that calling this function also sets the type to
 *  TdfSolarSpectrum::Blackbody.
 *
 * \param temperature  Blackbody temperature to use to define the spectrum,
 *                     Kelvin
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  blackbodyTemperature()
 */
inline TDF::TdfStatus TdfSolarSpectrum::setBlackbodyTemperature( float temperature )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolarSpectrum_setBlackbodyTemperature( vData, temperature ) );
}

/*----------------------------------------------------------------------
 *  TdfSolarSpectrum::blackbodyTemperature
 */
/*!
 * \brief  Retrieves the blackbody temperature used to define the solar spectrum
 *
 *  This function will fail if the spectrum type is not set to
 *  TdfSolarSpectrum::Blackbody.
 *
 * \if CppDoc
 *   \param temperature  Return value.  Blackbody temperature to use to define
 *                       the spectrum, Kelvin
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns blackbody temperature to use to define
 *           the spectrum, Kelvin.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setBlackbodyTemperature()
 */
inline TDF::TdfStatus TdfSolarSpectrum::blackbodyTemperature( float& temperature ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfSolarSpectrum_blackbodyTemperature( vData, &temperature ) );
}

/*----------------------------------------------------------------------
 *  TdfSolarSpectrum::setCurve
 */
/*!
 * \brief  Sets the curve used to define the solar spectrum
 *
 *  Note that calling this function also sets the type to
 *  TdfSolarSpectrum::Curve.
 *
 * \param curveID  ID of the TDF::SpectralRadianceCurve to use to define the
 *                 spectrum.  This must be the ID of a curve that exists
 *                 in the TdfIO object (TdfIO::validCurveID())
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  curve()
 */
inline TDF::TdfStatus TdfSolarSpectrum::setCurve( int curveID )
{
  return static_cast<TDF::TdfStatus>( TdfSolarSpectrum_setCurve( vData, curveID ) );
}

/*----------------------------------------------------------------------
 *  TdfSolarSpectrum::curve
 */
/*!
 * \brief  Retrieves the curve used to define the solar spectrum
 *
 *  This function will fail if the spectrum type is not set to
 *  TdfSolarSpectrum::Curve.
 *
 * \if CppDoc
 *   \param curveID  Return value.  ID of the TDF::SpectralRadianceCurve that
 *                   is used to define the spectrum.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return  Returns ID of the TDF::SpectralRadianceCurve that
 *            is used to define the spectrum.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setCurve()
 */
inline TDF::TdfStatus TdfSolarSpectrum::curve( int& curveID ) const
{
  return static_cast<TDF::TdfStatus>( TdfSolarSpectrum_curve( vData, &curveID ) );
}

inline void TdfSolarSpectrum::setInternalData( const SolarSpectrum& data )
{
  TdfSolarSpectrum_setInternalData( vData, &data );
}

inline const SolarSpectrum& TdfSolarSpectrum::internalData() const
{
  return *TdfSolarSpectrum_internalData( vData );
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

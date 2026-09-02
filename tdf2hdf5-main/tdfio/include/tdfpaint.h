/** @addtogroup referencegroup
 *
 *  @{
 */

/*!
 *  \file  tdfpaint.h
 *  \brief Definition of TdfPaint class.
 *
 *  This file contains the definition of the TdfPaint
 *  class, which is a data class needed for setting/retrieving paint
 *  data to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_PAINT_H
#  define TAI_TDF_PAINT_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfpaint-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfPaintInternal;
class PaintWaveBandSR;

/*!
 * \class TdfPaint
 * \brief Data class for spectral paint data
 *
 *  This data class contains all the information needed for adding
 *  or retrieving paint data to/from the Tdf file.
 *
 * \warning A \ref TdfPaint defined in a TDF file can only be used by
 *          IR applications. To define the surface properties for use
 *          in TAITherm, use \ref TdfSurfaceCondition.
 */
class TdfPaint : public TDF
{
public:
  TdfPaint();
  TdfPaint( const TdfPaint& src );
  ~TdfPaint();
  TdfPaint& operator=( const TdfPaint& src );

  friend bool operator==( const TdfPaint& lhs, const TdfPaint& rhs );
  friend bool operator!=( const TdfPaint& lhs, const TdfPaint& rhs );

  TdfStatus setName( const char* paintName );
  TdfStatus setFresnelCoefficient( float fresnel );
  TdfStatus setSpectralLobeWidth( float lobe );
  TdfStatus setSolarAbsorptivity( float absor );
  TdfStatus setThermalEmissivity( float emiss );
  TdfStatus setThermalConductance( float k );
  TdfStatus addSpectralData( float waveLen, float refl, float emiss );

  const char* name() const;
  float minWaveLength() const;
  float maxWaveLength() const;
  float fresnelCoefficient() const;
  float spectralLobeWidth() const;
  float solarAbsorptivity() const;
  float thermalEmissivity() const;
  float thermalConductance() const;

  int numberOfSpectralDataPoints() const;
  TdfStatus spectralData( int spectralIndex, float& waveLen, float& refl, float& emiss ) const;

private:
  friend class TdfIO;

  void setInternalData( const PaintWaveBandSR& paint );
  const PaintWaveBandSR& internalData() const;

private:
  TdfPaintInternal* vData;
};

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfPaint::TdfPaint
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs an empty class, with no data in it.
 *
 * \sa  TdfPaint(const TdfPaint &), ~TdfPaint()
 */
inline TdfPaint::TdfPaint()
{
  vData = TdfPaint_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfPaint::~TdfPaint
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfPaint(), TdfPaint(const TdfPaint &)
 */
inline TdfPaint::~TdfPaint()
{
  TdfPaint_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfPaint::TdfPaint
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfPaint(), ~TdfPaint(), operator=()
 */
inline TdfPaint::TdfPaint( const TdfPaint& src )
{
  vData = TdfPaint_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfPaint::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  This function overwrites the class member data with the data from
 *  the specified clas
 *
 * \param src  Instance of the class to copy from
 *
 * \return  Returns the dereferenced `this' pointer.
 *
 * \sa  TdfPaint(const TdfPaint &)
 */
inline TdfPaint& TdfPaint::operator=( const TdfPaint& src )
{
  TdfPaint_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfPaint::operator==()
 */
/*!
 * \brief  Equality operator
 *
 *  This function compares one TdfPaint to another
 *
 * \param lhs  First instance to compare
 * \param rhs  Second instance to compare
 *
 * \return  Returns true if they are equal, false otherwise.
 *
 * \sa  operator!=(const TdfPaint&, const TdfPaint&)
 */
inline bool operator==( const TdfPaint& lhs, const TdfPaint& rhs )
{
  return TaiIntToBool( TdfPaint_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPaint::operator!=()
 */
/*!
 * \brief  Inequality operator
 *
 *  This function compares one TdfPaint to another
 *
 * \param lhs  First instance to compare
 * \param rhs  Second instance to compare
 *
 * \return  Returns true if they are not equal, false otherwise.
 *
 * \sa  operator==(const TdfPaint&, const TdfPaint&)
 */
inline bool operator!=( const TdfPaint& lhs, const TdfPaint& rhs )
{
  return TaiIntToBool( TdfPaint_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPaint::setName
 */
/*!
 * \brief  Sets the name of this paint
 *
 *  The paint name is limited to 1022 characters.  Names longer than that
 *  will be truncated.
 *
 * \param paintName  New paint name to save.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  name()
 */
inline TDF::TdfStatus TdfPaint::setName( const char* paintName )
{
  return static_cast<TDF::TdfStatus>( TdfPaint_setName( vData, paintName ) );
}

/*----------------------------------------------------------------------
 *  TdfPaint::setFresnelCoefficient
 */
/*!
 * \brief  Sets the fresnel coefficient for this paint
 *
 * \param fresnel  Fresnel coefficient to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  fresnelCoefficient(), setSpectralLobeWidth(), setSolarAbsorptivity(),
 *      setThermalEmissivity(), setThermalConductance()
 */
inline TDF::TdfStatus TdfPaint::setFresnelCoefficient( float fresnel )
{
  return static_cast<TDF::TdfStatus>( TdfPaint_setFresnelCoefficient( vData, fresnel ) );
}

/*----------------------------------------------------------------------
 *  TdfPaint::setSpectralLobeWidth
 */
/*!
 * \brief  Sets the spectral lobe width for this paint
 *
 * \param lobe  Spectral lobe width to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  spectralLobeWidth(), setFresnelCoefficient(),  setSolarAbsorptivity(),
 *      setThermalEmissivity(), setThermalConductance()
 */
inline TDF::TdfStatus TdfPaint::setSpectralLobeWidth( float lobe )
{
  return static_cast<TDF::TdfStatus>( TdfPaint_setSpectralLobeWidth( vData, lobe ) );
}

/*----------------------------------------------------------------------
 *  TdfPaint::setSolarAbsorptivity
 */
/*!
 * \brief  Sets the solar absorptivity for this paint
 *
 * \param absor  Solar absorptivity to use for the paint.  This value
 *               must be in the range [0.0 - 1.0].
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  solarAbsorptivity(), setFresnelCoefficient(), setSpectralLobeWidth(),
 *      setThermalEmissivity(), setThermalConductance()
 */
inline TDF::TdfStatus TdfPaint::setSolarAbsorptivity( float absor )
{
  return static_cast<TDF::TdfStatus>( TdfPaint_setSolarAbsorptivity( vData, absor ) );
}

/*----------------------------------------------------------------------
 *  TdfPaint::setThermalEmissivity
 */
/*!
 * \brief  Sets the thermal band emissivity for this paint
 *
 * \param emiss  Thermal band emissivity to store.  This value must be
 *               in the range [0.0 - 1.0].
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  thermalEmissivity(), setFresnelCoefficient(), setSpectralLobeWidth(),
 *      setSolarAbsorptivity(), setThermalConductance()
 */
inline TDF::TdfStatus TdfPaint::setThermalEmissivity( float emiss )
{
  return static_cast<TDF::TdfStatus>( TdfPaint_setThermalEmissivity( vData, emiss ) );
}

/*----------------------------------------------------------------------
 *  TdfPaint::setThermalConductance
 */
/*!
 * \brief  Sets the thermal conductivity for this paint
 *
 * \param k  Thermal conductivity to store, in W/m-K
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  thermalConductance(), setFresnelCoefficient(), setSpectralLobeWidth(),
 *      setSolarAbsorptivity(), setThermalEmissivity()
 */
inline TDF::TdfStatus TdfPaint::setThermalConductance( float k )
{
  return static_cast<TDF::TdfStatus>( TdfPaint_setThermalConductance( vData, k ) );
}

/*----------------------------------------------------------------------
 *  TdfPaint::addSpectralData
 */
/*!
 * \brief   Adds a spectral data point to this paint
 *
 *  This function adds a spectral data point to the paint, storing the
 *  wavelength, diffuse reflectance, and spectral emissivity.  The
 *  wavelength limits for the paint are adjusted to include the newly
 *  added value.
 *
 *  The burden is left to the caller of this function to make sure that
 *  the spectral data points are added in the proper order.  There is no
 *  checking to make sure each wave length only appears once and no
 *  sorting is done.
 *
 * \param waveLen  Wave length of the spectral point, in microns.
 * \param refl     Diffuse reflectance at this wave length.
 * \param emiss    Spectral emissivity at this wave length.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  spectralData(), numberOfSpectralDataPoints()
 */
inline TDF::TdfStatus TdfPaint::addSpectralData( float waveLen, float refl, float emiss )
{
  return static_cast<TDF::TdfStatus>( TdfPaint_addSpectralData( vData, waveLen, refl, emiss ) );
}

/*----------------------------------------------------------------------
 *  TdfPaint::name
 */
/*!
 * \brief  Retrieves the name of the paint
 *
 * \return  Returns the paint name
 *
 * \sa  setName()
 */
inline const char* TdfPaint::name() const
{
  return TdfPaint_name( vData );
}

/*----------------------------------------------------------------------
 *  TdfPaint::minWaveLength
 */
/*!
 * \brief  Retrieves the lower wave length limit for this paint
 *
 * \return  Returns the smallest wave length for which there is spectral
 *          data, measured in microns
 *
 * \sa  maxWaveLength()
 */
inline float TdfPaint::minWaveLength() const
{
  return TdfPaint_minWaveLength( vData );
}

/*----------------------------------------------------------------------
 *  TdfPaint::maxWaveLength
 */
/*!
 * \brief  Retrieves the upper wave length limit for this paint
 *
 * \return  Returns the largest wave length for which there is spectral
 *          data, measured in microns
 *
 * \sa  minWaveLength()
 */
inline float TdfPaint::maxWaveLength() const
{
  return TdfPaint_maxWaveLength( vData );
}

/*----------------------------------------------------------------------
 *  TdfPaint::fresnelCoefficient
 */
/*!
 * \brief  Retrieves the fresnel coefficient for this paint
 *
 * \return  Returns the fresnel coefficient
 *
 * \sa  setFresnelCoefficient(), spectralLobeWidth(), solarAbsorptivity(),
 *      thermalEmissivity(), thermalConductance()
 */
inline float TdfPaint::fresnelCoefficient() const
{
  return TdfPaint_fresnelCoefficient( vData );
}

/*----------------------------------------------------------------------
 *  TdfPaint::spectralLobeWidth
 */
/*!
 * \brief  Retrieves the spectral lobe width for this paint
 *
 * \return  Returns the spectral lobe width
 *
 * \sa  setSpectralLobeWidth(), fresnelCoefficient(), solarAbsorptivity(),
 *      thermalEmissivity(), thermalConductance()
 */
inline float TdfPaint::spectralLobeWidth() const
{
  return TdfPaint_spectralLobeWidth( vData );
}

/*----------------------------------------------------------------------
 *  TdfPaint::solarAbsorptivity
 */
/*!
 * \brief  Retrieves the solar absorptivity for this paint
 *
 * \return  Returns the solar absorptivity
 *
 * \sa  setSolarAbsorptivity(), fresnelCoefficient(), spectralLobeWidth(),
 *      thermalEmissivity(), thermalConductance()
 */
inline float TdfPaint::solarAbsorptivity() const
{
  return TdfPaint_solarAbsorptivity( vData );
}

/*----------------------------------------------------------------------
 *  TdfPaint::thermalEmissivity
 */
/*!
 * \brief  Retrieves the thermal band emissivity for this paint
 *
 * \return  Returns the thermal emissivity
 *
 * \sa  setThermalEmissivity(), fresnelCoefficient(), spectralLobeWidth(),
 *      solarAbsorptivity(), thermalConductance()
 */
inline float TdfPaint::thermalEmissivity() const
{
  return TdfPaint_thermalEmissivity( vData );
}

/*----------------------------------------------------------------------
 *  TdfPaint::thermalConductance
 */
/*!
 * \brief  Retrieves the paint conductance
 *
 * \return  Returns the paint conductance, in W/m-K
 *
 * \sa  setThermalConductance(), fresnelCoefficient(), spectralLobeWidth(),
 *      solarAbsorptivity(), thermalEmissivity()
 */
inline float TdfPaint::thermalConductance() const
{
  return TdfPaint_thermalConductance( vData );
}

/*----------------------------------------------------------------------
 *  TdfPaint::numberOfSpectralDataPoints
 */
/*!
 * \brief  Retrieves the number of spectral data points available in
 *         this paint
 *
 * \return  Returns the number of spectral data points
 */
inline int TdfPaint::numberOfSpectralDataPoints() const
{
  return TdfPaint_numberOfSpectralDataPoints( vData );
}

/*----------------------------------------------------------------------
 *  TdfPaint::spectralData
 */
/*!
 * \brief  Retrieves the indexed spectral data point
 *
 *  The indexed spectral data point is retrieved from the paint.  If the
 *  index is out of range, the return values are not set and an error code
 *  is returned.
 *
 * \param spectralIndex  Index of data point to retrieve (0 - based index)
 *
 * \if CppDoc
 *   \param waveLen  Return value.  Wave length of this spectral data
 *                   point, in microns.
 *   \param refl     Return value.  Diffuse reflectance
 *   \param emiss    Return value.  Spectral emissivity
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [waveLen, refl, emiss]
 *           - waveLen: Wave length of this spectral data
 *                      point, in microns.
 *           - refl:    Diffuse reflectance
 *           - emiss:   Spectral emissivity
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  addSpectralData(), numberOfSpectralDataPoints()
 */
inline TDF::TdfStatus TdfPaint::spectralData( int spectralIndex,
                                              float& waveLen,
                                              float& refl,
                                              float& emiss ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfPaint_spectralData( vData, spectralIndex, &waveLen, &refl, &emiss ) );
}

inline void TdfPaint::setInternalData( const PaintWaveBandSR& paint )
{
  TdfPaint_setInternalData( vData, &paint );
}

inline const PaintWaveBandSR& TdfPaint::internalData() const
{
  return *TdfPaint_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_PAINT_H */
/** @} */  // end of referencegroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

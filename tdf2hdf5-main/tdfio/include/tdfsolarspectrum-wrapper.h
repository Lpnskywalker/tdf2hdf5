/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_SOLAR_SPECTRUM_WRAPPER
#  define TAI_TDF_SOLAR_SPECTRUM_WRAPPER

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
extern "C"
{
  class TdfSolarSpectrumInternal;
  class SolarSpectrum;

  TAI_EXPORT TdfSolarSpectrumInternal* TdfSolarSpectrum_Constructor();
  TAI_EXPORT TdfSolarSpectrumInternal* TdfSolarSpectrum_CopyConstructor(
    const TdfSolarSpectrumInternal* );
  TAI_EXPORT void TdfSolarSpectrum_Destructor( TdfSolarSpectrumInternal* );
  TAI_EXPORT void TdfSolarSpectrum_OperatorAssignment( TdfSolarSpectrumInternal*,
                                                       const TdfSolarSpectrumInternal* );

  TAI_EXPORT int TdfSolarSpectrum_setType( TdfSolarSpectrumInternal*, int );
  TAI_EXPORT int TdfSolarSpectrum_type( const TdfSolarSpectrumInternal* );

  TAI_EXPORT int TdfSolarSpectrum_setBlackbodyTemperature( TdfSolarSpectrumInternal*, float );
  TAI_EXPORT int TdfSolarSpectrum_blackbodyTemperature( const TdfSolarSpectrumInternal*, float* );

  TAI_EXPORT int TdfSolarSpectrum_setCurve( TdfSolarSpectrumInternal*, int );
  TAI_EXPORT int TdfSolarSpectrum_curve( const TdfSolarSpectrumInternal*, int* );

  TAI_EXPORT void TdfSolarSpectrum_setInternalData( TdfSolarSpectrumInternal*,
                                                    const SolarSpectrum* );
  TAI_EXPORT const SolarSpectrum* TdfSolarSpectrum_internalData( const TdfSolarSpectrumInternal* );
}

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
#endif
/*--------------------------------------------------------------------
  End of file
  --------------------------------------------------------------------*/

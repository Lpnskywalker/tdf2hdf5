/*---------------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  ---------------------------------------------------------------------------*/
#ifndef TAI_TDF_DIRECTIONALSKY_WRAPPER
#  define TAI_TDF_DIRECTIONALSKY_WRAPPER

/*---------------------------------------------------------------------------
  standard includes
  ---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------
  non-standard includes
  ---------------------------------------------------------------------------*/

#  include "tdfglobal.h"

/*---------------------------------------------------------------------------
  public #defines, enums, etc.
  ---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  ---------------------------------------------------------------------------*/
extern "C"
{
  class TdfSkyGridViewFactorsInternal;
  class TdfDirectionalSkyInternal;

  TAI_EXPORT TdfDirectionalSkyInternal* TdfDirectionalSky_Constructor();
  TAI_EXPORT void TdfDirectionalSky_Destructor( TdfDirectionalSkyInternal* );

  TAI_EXPORT int TdfDirectionalSky_initializeTdfDirectionalSky(
    TdfDirectionalSkyInternal*,
    const TdfSkyGridViewFactorsInternal*,
    const char*,
    const char*,
    unsigned int,
    unsigned int,
    unsigned int,
    float,
    float,
    float,
    float,
    float );
  TAI_EXPORT int TdfDirectionalSky_getSolarSpectralIrradiance( const TdfDirectionalSkyInternal*,
                                                               int,
                                                               float* );
  TAI_EXPORT int TdfDirectionalSky_getSkySpectralRadiance( const TdfDirectionalSkyInternal*,
                                                           int,
                                                           int,
                                                           float* );
}

/*---------------------------------------------------------------------------
  inline function implementations
  ---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------
  public global variable references
  ---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------
  public function prototypes
  ---------------------------------------------------------------------------*/

#endif
/*---------------------------------------------------------------------------
  End of file
  ---------------------------------------------------------------------------*/

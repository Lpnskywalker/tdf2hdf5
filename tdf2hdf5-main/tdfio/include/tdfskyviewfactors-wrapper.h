/*---------------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  ---------------------------------------------------------------------------*/
#ifndef TAI_TDF_SKY_VIEW_FACTORS_WRAPPER
#  define TAI_TDF_SKY_VIEW_FACTORS_WRAPPER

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
  class TdfIOPrivate;
  class GriddedDomeVf;

  TAI_EXPORT TdfSkyGridViewFactorsInternal* TdfSkyGridViewFactors_Constructor(
    const TdfIOPrivate* );
  TAI_EXPORT void TdfSkyGridViewFactors_Destructor( TdfSkyGridViewFactorsInternal* );

  TAI_EXPORT int TdfSkyGridViewFactors_readSkyGridViewFactors( TdfSkyGridViewFactorsInternal*,
                                                               const char* );
  TAI_EXPORT int TdfSkyGridViewFactors_gridCount( const TdfSkyGridViewFactorsInternal* );
  TAI_EXPORT int TdfSkyGridViewFactors_validGridIndex( const TdfSkyGridViewFactorsInternal*, int );
  TAI_EXPORT int TdfSkyGridViewFactors_azimuth( const TdfSkyGridViewFactorsInternal*, int, float* );
  TAI_EXPORT int TdfSkyGridViewFactors_zenith( const TdfSkyGridViewFactorsInternal*, int, float* );
  TAI_EXPORT int TdfSkyGridViewFactors_solidAngle( const TdfSkyGridViewFactorsInternal*,
                                                   int,
                                                   float* );
  TAI_EXPORT int TdfSkyGridViewFactors_skyGridViewFactorCount( const TdfSkyGridViewFactorsInternal*,
                                                               int,
                                                               int );
  TAI_EXPORT int TdfSkyGridViewFactors_skyGridViewFactor( const TdfSkyGridViewFactorsInternal*,
                                                          int,
                                                          int,
                                                          int,
                                                          int*,
                                                          float* );

  TAI_EXPORT GriddedDomeVf* TdfSkyGridViewFactors_griddedDome(
    const TdfSkyGridViewFactorsInternal* );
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

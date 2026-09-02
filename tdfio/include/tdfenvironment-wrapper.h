/*--------------------------------------------------------------------
  Copyright TdfEnvironment_(C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ENVIRONMENT_WRAPPER
#  define TAI_TDF_ENVIRONMENT_WRAPPER

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines,
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
extern "C"
{

  class TdfEnvironAltitudeInternal;
  class TdfEnvironmentInternal;
  class TdfSolarSpectrumInternal;
  class TdfTerrainBaseInternal;
  class EnvironmentData;
  class FileNameData;

  TAI_EXPORT TdfEnvironmentInternal* TdfEnvironment_Constructor();
  TAI_EXPORT TdfEnvironmentInternal* TdfEnvironment_CopyConstructor(
    const TdfEnvironmentInternal* );
  TAI_EXPORT void TdfEnvironment_Destructor( TdfEnvironmentInternal* );
  TAI_EXPORT void TdfEnvironment_OperatorAssignment( TdfEnvironmentInternal*,
                                                     const TdfEnvironmentInternal* );

  TAI_EXPORT int TdfEnvironment_setEnvironmentType( TdfEnvironmentInternal*, int );
  TAI_EXPORT int TdfEnvironment_environmentType( const TdfEnvironmentInternal* );

  // Bounding box environment

  TAI_EXPORT int TdfEnvironment_setOffset( TdfEnvironmentInternal*, int, float );
  TAI_EXPORT int TdfEnvironment_setAllOffsets( TdfEnvironmentInternal*, float );
  TAI_EXPORT int TdfEnvironment_setTemperature( TdfEnvironmentInternal*, int, float );
  TAI_EXPORT int TdfEnvironment_setTemperature1( TdfEnvironmentInternal*, int, int );
  TAI_EXPORT int TdfEnvironment_setAllTemperatures( TdfEnvironmentInternal*, float );
  TAI_EXPORT int TdfEnvironment_setAllTemperatures1( TdfEnvironmentInternal*, int );

  TAI_EXPORT int TdfEnvironment_offset( const TdfEnvironmentInternal*, int, float* );
  TAI_EXPORT int TdfEnvironment_boundingBoxTemperatureUsesCurves( const TdfEnvironmentInternal*,
                                                                  int );
  TAI_EXPORT int TdfEnvironment_temperatureValue( const TdfEnvironmentInternal*, int, float* );
  TAI_EXPORT int TdfEnvironment_temperatureCurve( const TdfEnvironmentInternal*, int, int* );

  // Natural environment

  TAI_EXPORT int TdfEnvironment_setLatitude( TdfEnvironmentInternal*, double );
  TAI_EXPORT int TdfEnvironment_setLongitude( TdfEnvironmentInternal*, double );
  TAI_EXPORT int TdfEnvironment_setUtmPosition( TdfEnvironmentInternal*,
                                                int,
                                                char,
                                                double,
                                                double );
  TAI_EXPORT int TdfEnvironment_setTimeZone( TdfEnvironmentInternal*, float );
  TAI_EXPORT int TdfEnvironment_setElevation( TdfEnvironmentInternal*, float );
  TAI_EXPORT int TdfEnvironment_setSolarModeled( TdfEnvironmentInternal*, int );
  TAI_EXPORT int TdfEnvironment_setSunPositionModeled( TdfEnvironmentInternal*, int );
  TAI_EXPORT int TdfEnvironment_setSkyModeled( TdfEnvironmentInternal*, int );
  TAI_EXPORT int TdfEnvironment_setWeatherType( TdfEnvironmentInternal*, int );
  TAI_EXPORT int TdfEnvironment_setWeatherFile( TdfEnvironmentInternal*, const char* );
  TAI_EXPORT int TdfEnvironment_setWeatherFile1( TdfEnvironmentInternal*,
                                                 const char*,
                                                 double,
                                                 double );
  TAI_EXPORT int TdfEnvironment_setUseWeatherFileAbsolutePath( TdfEnvironmentInternal*, int );
  TAI_EXPORT int TdfEnvironment_setDefaultTerrain( TdfEnvironmentInternal*,
                                                   const TdfTerrainBaseInternal* );
  TAI_EXPORT int TdfEnvironment_addSpatialWeatherFile( TdfEnvironmentInternal*, const char* );
  TAI_EXPORT int TdfEnvironment_clearSpatialWeatherFiles( TdfEnvironmentInternal* );
  TAI_EXPORT int TdfEnvironment_setModelWeatherType( TdfEnvironmentInternal*, int );
  TAI_EXPORT int TdfEnvironment_setEnvironAltitudeData( TdfEnvironmentInternal*,
                                                        const TdfEnvironAltitudeInternal* );
  TAI_EXPORT int TdfEnvironment_setSkyModelType( TdfEnvironmentInternal*, int );
  TAI_EXPORT int TdfEnvironment_setSolarSpectrum( TdfEnvironmentInternal*,
                                                  const TdfSolarSpectrumInternal* );

  TAI_EXPORT int TdfEnvironment_latitude( const TdfEnvironmentInternal*, double* );
  TAI_EXPORT int TdfEnvironment_longitude( const TdfEnvironmentInternal*, double* );
  TAI_EXPORT int TdfEnvironment_utmPosition( const TdfEnvironmentInternal*,
                                             int*,
                                             char*,
                                             double*,
                                             double* );
  TAI_EXPORT int TdfEnvironment_timeZone( const TdfEnvironmentInternal*, float* );
  TAI_EXPORT int TdfEnvironment_elevation( const TdfEnvironmentInternal*, float* );
  TAI_EXPORT int TdfEnvironment_solarIsModeled( const TdfEnvironmentInternal*, int* );
  TAI_EXPORT int TdfEnvironment_sunPositionIsModeled( const TdfEnvironmentInternal*, int* );
  TAI_EXPORT int TdfEnvironment_skyIsModeled( const TdfEnvironmentInternal*, int* );
  TAI_EXPORT int TdfEnvironment_weatherType( const TdfEnvironmentInternal*, int* );
  TAI_EXPORT const char* TdfEnvironment_weatherFile( const TdfEnvironmentInternal* );
  TAI_EXPORT int TdfEnvironment_useWeatherFileAbsolutePath( const TdfEnvironmentInternal* );
  TAI_EXPORT int TdfEnvironment_weatherStartTime( const TdfEnvironmentInternal*, double* );
  TAI_EXPORT int TdfEnvironment_defaultTerrain( const TdfEnvironmentInternal*,
                                                TdfTerrainBaseInternal* );
  TAI_EXPORT int TdfEnvironment_validSpatialWeatherFileIndex( const TdfEnvironmentInternal*, int );
  TAI_EXPORT int TdfEnvironment_spatialWeatherFileCount( const TdfEnvironmentInternal* );
  TAI_EXPORT const char* TdfEnvironment_spatialWeatherFile( const TdfEnvironmentInternal*, int );
  TAI_EXPORT int TdfEnvironment_modelWeatherType( const TdfEnvironmentInternal*, int* );
  TAI_EXPORT int TdfEnvironment_environAltitudeData( const TdfEnvironmentInternal*,
                                                     TdfEnvironAltitudeInternal* );
  TAI_EXPORT int TdfEnvironment_skyModelType( const TdfEnvironmentInternal*, int* );
  TAI_EXPORT int TdfEnvironment_solarSpectrum( const TdfEnvironmentInternal*,
                                               TdfSolarSpectrumInternal* );

  TAI_EXPORT void TdfEnvironment_setInternalData( TdfEnvironmentInternal*,
                                                  const EnvironmentData*,
                                                  const TdfTerrainBaseInternal*,
                                                  const FileNameData* );
  TAI_EXPORT int TdfEnvironment_internalData( const TdfEnvironmentInternal*,
                                              EnvironmentData*,
                                              TdfTerrainBaseInternal*,
                                              FileNameData* );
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

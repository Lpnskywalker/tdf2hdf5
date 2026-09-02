/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ENVIRON_ALTITUDE_WRAPPER_H
#  define TAI_TDF_ENVIRON_ALTITUDE_WRAPPER_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
extern "C"
{
  class TdfEnvironAltitudeInternal;
  class TdfAtmosphereProfileInternal;
  class EnvironAltitudeData;

  TAI_EXPORT TdfEnvironAltitudeInternal* TdfEnvironAltitude_Constructor();
  TAI_EXPORT TdfEnvironAltitudeInternal* TdfEnvironAltitude_CopyConstructor(
    const TdfEnvironAltitudeInternal* );
  TAI_EXPORT void TdfEnvironAltitude_Destructor( TdfEnvironAltitudeInternal* );
  TAI_EXPORT void TdfEnvironAltitude_OperatorAssignment( TdfEnvironAltitudeInternal*,
                                                         const TdfEnvironAltitudeInternal* );

  TAI_EXPORT int TdfEnvironAltitude_OperatorEquality( const TdfEnvironAltitudeInternal*,
                                                      const TdfEnvironAltitudeInternal* );

  TAI_EXPORT int TdfEnvironAltitude_OperatorInequality( const TdfEnvironAltitudeInternal*,
                                                        const TdfEnvironAltitudeInternal* );

  TAI_EXPORT int TdfEnvironAltitude_setAltitudeType( TdfEnvironAltitudeInternal*, int );
  TAI_EXPORT int TdfEnvironAltitude_altitudeType( const TdfEnvironAltitudeInternal*, int* );

  TAI_EXPORT int TdfEnvironAltitude_setAltitude( TdfEnvironAltitudeInternal*, float );
  TAI_EXPORT float TdfEnvironAltitude_altitude( const TdfEnvironAltitudeInternal* );

  TAI_EXPORT int TdfEnvironAltitude_setWeatherType( TdfEnvironAltitudeInternal*, int );
  TAI_EXPORT int TdfEnvironAltitude_weatherType( const TdfEnvironAltitudeInternal*, int* );

  TAI_EXPORT int TdfEnvironAltitude_setStandardAtmosphere( TdfEnvironAltitudeInternal*, int );
  TAI_EXPORT int TdfEnvironAltitude_standardAtmosphere( const TdfEnvironAltitudeInternal*, int* );

  TAI_EXPORT int TdfEnvironAltitude_setWindSpeedType( TdfEnvironAltitudeInternal*, int );
  TAI_EXPORT int TdfEnvironAltitude_windSpeedType( const TdfEnvironAltitudeInternal*, int* );

  TAI_EXPORT int TdfEnvironAltitude_setWeatherFile( TdfEnvironAltitudeInternal*, const char* );
  TAI_EXPORT const char* TdfEnvironAltitude_weatherFile( const TdfEnvironAltitudeInternal* );

  TAI_EXPORT int TdfEnvironAltitude_setAtmosphereProfile( TdfEnvironAltitudeInternal*,
                                                          const TdfAtmosphereProfileInternal* );
  TAI_EXPORT int TdfEnvironAltitude_atmosphereProfile( const TdfEnvironAltitudeInternal*,
                                                       TdfAtmosphereProfileInternal* );


  TAI_EXPORT void TdfEnvironAltitude_setInternalData( TdfEnvironAltitudeInternal*,
                                                      const EnvironAltitudeData* );
  TAI_EXPORT const EnvironAltitudeData* TdfEnvironAltitude_internalData(
    const TdfEnvironAltitudeInternal* );
}  // end extern "C"

#endif /* end #ifndef TAI_TDF_ENVIRON_ALTITUDE_WRAPPER_H */

/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

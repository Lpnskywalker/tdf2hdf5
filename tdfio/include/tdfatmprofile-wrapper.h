/*!
 *  \file    tdfatmprofile-wrapper.h
 *  \ingroup
 *  \brief   Declaration of TdfAtmosphereProfile wrapper
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ATMPROFILE_WRAPPER
#  define TAI_TDF_ATMPROFILE_WRAPPER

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
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/
extern "C"
{

  class TdfAtmosphereLayerInternal;
  class TdfAtmosphereProfileInternal;
  class AtmosphereProfile;

  TAI_EXPORT TdfAtmosphereLayerInternal* TdfAtmosphereLayer_Constructor();
  TAI_EXPORT void TdfAtmosphereLayer_Destructor( TdfAtmosphereLayerInternal* );
  TAI_EXPORT TdfAtmosphereLayerInternal* TdfAtmosphereLayer_CopyConstructor(
    TdfAtmosphereLayerInternal* );
  TAI_EXPORT void TdfAtmosphereLayer_OperatorAssignment( TdfAtmosphereLayerInternal*,
                                                         const TdfAtmosphereLayerInternal* );

  TAI_EXPORT int TdfAtmosphereLayer_setAltitude( TdfAtmosphereLayerInternal*, float );
  TAI_EXPORT float TdfAtmosphereLayer_altitude( TdfAtmosphereLayerInternal* );

  TAI_EXPORT int TdfAtmosphereLayer_setPressure( TdfAtmosphereLayerInternal*, float );
  TAI_EXPORT float TdfAtmosphereLayer_pressure( TdfAtmosphereLayerInternal* );

  TAI_EXPORT int TdfAtmosphereLayer_setTemperature( TdfAtmosphereLayerInternal*, float );
  TAI_EXPORT float TdfAtmosphereLayer_temperature( TdfAtmosphereLayerInternal* );

  TAI_EXPORT int TdfAtmosphereLayer_setRelativeHumidity( TdfAtmosphereLayerInternal*, float );
  TAI_EXPORT float TdfAtmosphereLayer_relativeHumidity( TdfAtmosphereLayerInternal* );

  TAI_EXPORT TdfAtmosphereProfileInternal* TdfAtmosphereProfile_Constructor();
  TAI_EXPORT void TdfAtmosphereProfile_Destructor( TdfAtmosphereProfileInternal* );
  TAI_EXPORT TdfAtmosphereProfileInternal* TdfAtmosphereProfile_CopyConstructor(
    TdfAtmosphereProfileInternal* );
  TAI_EXPORT void TdfAtmosphereProfile_OperatorAssignment( TdfAtmosphereProfileInternal*,
                                                           const TdfAtmosphereProfileInternal* );

  TAI_EXPORT int TdfAtmosphereProfile_addLayer( TdfAtmosphereProfileInternal*,
                                                const TdfAtmosphereLayerInternal* );
  TAI_EXPORT int TdfAtmosphereProfile_changeLayer( TdfAtmosphereProfileInternal*,
                                                   int,
                                                   const TdfAtmosphereLayerInternal* );
  TAI_EXPORT int TdfAtmosphereProfile_removeLayer( TdfAtmosphereProfileInternal*, int );
  TAI_EXPORT int TdfAtmosphereProfile_layer( const TdfAtmosphereProfileInternal*,
                                             int,
                                             TdfAtmosphereLayerInternal* );
  TAI_EXPORT int TdfAtmosphereProfile_numberOfLayers( const TdfAtmosphereProfileInternal* );
  TAI_EXPORT int TdfAtmosphereProfile_validLayerIndex( const TdfAtmosphereProfileInternal*, int );

  TAI_EXPORT void TdfAtmosphereProfile_setInternalData( TdfAtmosphereProfileInternal*,
                                                        const AtmosphereProfile* );
  TAI_EXPORT void TdfAtmosphereProfile_internalData( const TdfAtmosphereProfileInternal*,
                                                     AtmosphereProfile* );

}  // end extern "C"

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
#endif
/*--------------------------------------------------------------------
  End of file
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_DIESEL_ENGINE_WRAPPER
#  define TAI_TDF_DIESEL_ENGINE_WRAPPER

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

  class EngineDef;
  class TdfDieselEngineInternal;

  TAI_EXPORT TdfDieselEngineInternal* TdfDieselEngine_Constructor();
  TAI_EXPORT void TdfDieselEngine_Destructor( TdfDieselEngineInternal* );
  TAI_EXPORT TdfDieselEngineInternal* TdfDieselEngine_CopyConstructor(
    const TdfDieselEngineInternal* );
  TAI_EXPORT void TdfDieselEngine_OperatorAssignment( TdfDieselEngineInternal*,
                                                      const TdfDieselEngineInternal* );

  TAI_EXPORT int TdfDieselEngine_OperatorEquality( const TdfDieselEngineInternal*,
                                                   const TdfDieselEngineInternal* );

  TAI_EXPORT int TdfDieselEngine_OperatorInequality( const TdfDieselEngineInternal*,
                                                     const TdfDieselEngineInternal* );

  TAI_EXPORT int TdfDieselEngine_setSpecificationType( TdfDieselEngineInternal*, int );

  TAI_EXPORT int TdfDieselEngine_setName( TdfDieselEngineInternal*, const char* );

  TAI_EXPORT int TdfDieselEngine_setMass( TdfDieselEngineInternal*, float );

  TAI_EXPORT int TdfDieselEngine_setRatedPower( TdfDieselEngineInternal*, float );

  TAI_EXPORT int TdfDieselEngine_setRatedSpeed( TdfDieselEngineInternal*, float );

  TAI_EXPORT int TdfDieselEngine_setThermostaticTemperature( TdfDieselEngineInternal*, float );

  TAI_EXPORT int TdfDieselEngine_setBore( TdfDieselEngineInternal*, float );

  TAI_EXPORT int TdfDieselEngine_setStroke( TdfDieselEngineInternal*, float );

  TAI_EXPORT int TdfDieselEngine_setCylinderCount( TdfDieselEngineInternal*, int );

  TAI_EXPORT int TdfDieselEngine_setCompressionRatio( TdfDieselEngineInternal*, float );

  TAI_EXPORT int TdfDieselEngine_setHasTurboCharger( TdfDieselEngineInternal*, int );

  TAI_EXPORT int TdfDieselEngine_specificationType( const TdfDieselEngineInternal* );

  TAI_EXPORT const char* TdfDieselEngine_name( const TdfDieselEngineInternal* );

  TAI_EXPORT int TdfDieselEngine_mass( const TdfDieselEngineInternal*, float* );

  TAI_EXPORT int TdfDieselEngine_ratedPower( const TdfDieselEngineInternal*, float* );

  TAI_EXPORT int TdfDieselEngine_ratedSpeed( const TdfDieselEngineInternal*, float* );

  TAI_EXPORT int TdfDieselEngine_thermostaticTemperature( const TdfDieselEngineInternal*, float* );

  TAI_EXPORT int TdfDieselEngine_bore( const TdfDieselEngineInternal*, float* );

  TAI_EXPORT int TdfDieselEngine_stroke( const TdfDieselEngineInternal*, float* );

  TAI_EXPORT int TdfDieselEngine_cylinderCount( const TdfDieselEngineInternal*, int* );

  TAI_EXPORT int TdfDieselEngine_compressionRatio( const TdfDieselEngineInternal*, float* );

  TAI_EXPORT int TdfDieselEngine_hasTurboCharger( const TdfDieselEngineInternal*, int* );

  TAI_EXPORT void TdfDieselEngine_setInternalData( TdfDieselEngineInternal*, const EngineDef* );

  TAI_EXPORT const EngineDef* TdfDieselEngine_internalData( const TdfDieselEngineInternal* );

}  // end extern "C"


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif /* end #ifndef TAI_TDF_DIESEL_ENGINE_WRAPPER */
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

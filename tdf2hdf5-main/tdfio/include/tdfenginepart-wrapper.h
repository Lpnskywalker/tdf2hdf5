/*!
 *  \file    tdfenginepart-wrapper.h
 *  \ingroup
 *  \brief   Declaration of TdfEnginePart wrapper
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ENGINE_PART_WRAPPER
#  define TAI_TDF_ENGINE_PART_WRAPPER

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

  class TdfEnginePartInternal;
  class TdfPropertyInternal;
  class EnginePartData;

  TAI_EXPORT TdfEnginePartInternal* TdfEnginePart_Constructor();
  TAI_EXPORT void TdfEnginePart_Destructor( TdfEnginePartInternal* );
  TAI_EXPORT TdfEnginePartInternal* TdfEnginePart_CopyConstructor( TdfEnginePartInternal* );
  TAI_EXPORT void TdfEnginePart_OperatorAssignment( TdfEnginePartInternal*,
                                                    const TdfEnginePartInternal* );

  TAI_EXPORT int TdfEnginePart_OperatorEquality( const TdfEnginePartInternal*,
                                                 const TdfEnginePartInternal* );
  TAI_EXPORT int TdfEnginePart_OperatorInequality( const TdfEnginePartInternal*,
                                                   const TdfEnginePartInternal* );

  TAI_EXPORT int TdfEnginePart_setEngine( TdfEnginePartInternal*, int );
  TAI_EXPORT int TdfEnginePart_setInletFluidPart( TdfEnginePartInternal*, int, int );
  TAI_EXPORT int TdfEnginePart_setInletFluidPressure( TdfEnginePartInternal*, float );

  TAI_EXPORT int TdfEnginePart_setExhaustInitialTemperature( TdfEnginePartInternal*, float );
  TAI_EXPORT int TdfEnginePart_setExhaustImposedHeat( TdfEnginePartInternal*,
                                                      const TdfPropertyInternal* );

  TAI_EXPORT int TdfEnginePart_setCoolingAirFluidMaterial( TdfEnginePartInternal*, int, int );
  TAI_EXPORT int TdfEnginePart_setCoolingAirInitialTemperature( TdfEnginePartInternal*, float );
  TAI_EXPORT int TdfEnginePart_setCoolingAirEffectiveness( TdfEnginePartInternal*, float );
  TAI_EXPORT int TdfEnginePart_setCoolingAirUpstreamPart( TdfEnginePartInternal*, int, int );
  TAI_EXPORT int TdfEnginePart_setCoolingAirFlowRate( TdfEnginePartInternal*, int, float );

  TAI_EXPORT int TdfEnginePart_setTransmissionUsed( TdfEnginePartInternal*, int );
  TAI_EXPORT int TdfEnginePart_setTransmission( TdfEnginePartInternal*, int );
  TAI_EXPORT int TdfEnginePart_setEngineSpeed( TdfEnginePartInternal*, const TdfPropertyInternal* );
  TAI_EXPORT int TdfEnginePart_setEnginePower( TdfEnginePartInternal*, const TdfPropertyInternal* );

  TAI_EXPORT int TdfEnginePart_engine( const TdfEnginePartInternal*, int* );
  TAI_EXPORT int TdfEnginePart_inletFluidPart( const TdfEnginePartInternal*, int*, int* );
  TAI_EXPORT int TdfEnginePart_inletFluidPressure( const TdfEnginePartInternal*, float* );

  TAI_EXPORT int TdfEnginePart_exhaustInitialTemperature( const TdfEnginePartInternal*, float* );
  TAI_EXPORT int TdfEnginePart_exhaustImposedHeat( const TdfEnginePartInternal*,
                                                   TdfPropertyInternal* );

  TAI_EXPORT int TdfEnginePart_coolingAirFluidMaterial( const TdfEnginePartInternal*, int*, int* );
  TAI_EXPORT int TdfEnginePart_coolingAirInitialTemperature( const TdfEnginePartInternal*, float* );
  TAI_EXPORT int TdfEnginePart_coolingAirEffectiveness( const TdfEnginePartInternal*, float* );
  TAI_EXPORT int TdfEnginePart_coolingAirUpstreamPart( const TdfEnginePartInternal*, int*, int* );
  TAI_EXPORT int TdfEnginePart_coolingAirFlowRate( const TdfEnginePartInternal*, int*, float* );

  TAI_EXPORT int TdfEnginePart_transmissionUsed( const TdfEnginePartInternal* );
  TAI_EXPORT int TdfEnginePart_transmission( const TdfEnginePartInternal*, int* );
  TAI_EXPORT int TdfEnginePart_engineSpeed( const TdfEnginePartInternal*, TdfPropertyInternal* );
  TAI_EXPORT int TdfEnginePart_enginePower( const TdfEnginePartInternal*, TdfPropertyInternal* );

  TAI_EXPORT int TdfEnginePart_setExhaustImposedHeat1( TdfEnginePartInternal*, float );
  TAI_EXPORT int TdfEnginePart_setExhaustImposedHeat2( TdfEnginePartInternal*, int );
  TAI_EXPORT int TdfEnginePart_exhaustImposedHeatCurveUsed( const TdfEnginePartInternal* );
  TAI_EXPORT int TdfEnginePart_exhaustImposedHeatValue( const TdfEnginePartInternal*, float* );
  TAI_EXPORT int TdfEnginePart_exhaustImposedHeatCurve( const TdfEnginePartInternal*, int* );

  TAI_EXPORT void TdfEnginePart_setInternalData( TdfEnginePartInternal*, const EnginePartData* );
  TAI_EXPORT const EnginePartData* TdfEnginePart_internalData( const TdfEnginePartInternal* );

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

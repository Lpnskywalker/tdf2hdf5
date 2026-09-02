/*!
 *  \file    tdfscenario-wrapper.h
 *  \ingroup
 *  \brief   Declaration of C-Functions to wrap TdfScenario.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_SCENARIO_WRAPPER
#  define TAI_TDF_SCENARIO_WRAPPER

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
extern "C"
{
  class TdfScenarioInternal;
  class TdfPropertyInternal;
  class TdfScenarioInternalPrivate;

  TAI_EXPORT TdfScenarioInternal* TdfScenario_Constructor();
  TAI_EXPORT void TdfScenario_Destructor( TdfScenarioInternal* );
  TAI_EXPORT TdfScenarioInternal* TdfScenario_CopyConstructor( TdfScenarioInternal* );
  TAI_EXPORT void TdfScenario_OperatorAssignment( TdfScenarioInternal*,
                                                  const TdfScenarioInternal* );
  TAI_EXPORT int TdfScenario_setHeading( TdfScenarioInternal*, const TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_setSpeed( TdfScenarioInternal*, const TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_setVehicleMass( TdfScenarioInternal*, const TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_setRollingResistance( TdfScenarioInternal*,
                                                   const TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_setRoadGrade( TdfScenarioInternal*, const TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_setEngineState( TdfScenarioInternal*, const TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_setVehicleFrontalArea( TdfScenarioInternal*, float );
  TAI_EXPORT int TdfScenario_setVehicleDragCoefficient( TdfScenarioInternal*, float );
  TAI_EXPORT int TdfScenario_heading( TdfScenarioInternal*, TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_speed( TdfScenarioInternal*, TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_vehicleMass( TdfScenarioInternal*, TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_rollingResistance( TdfScenarioInternal*, TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_roadGrade( TdfScenarioInternal*, TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_engineState( TdfScenarioInternal*, TdfPropertyInternal* );
  TAI_EXPORT int TdfScenario_vehicleFrontalArea( TdfScenarioInternal*, float* );
  TAI_EXPORT int TdfScenario_vehicleDragCoefficient( TdfScenarioInternal*, float* );
  TAI_EXPORT int TdfScenario_isOtherType( TdfScenarioInternal* );
  TAI_EXPORT int TdfScenario_isVehicleType( TdfScenarioInternal* );
  TAI_EXPORT int TdfScenario_isVehicleWithEngineType( TdfScenarioInternal* );
  TAI_EXPORT void TdfScenario_setInternalData( TdfScenarioInternal* obj,
                                               const TdfScenarioInternalPrivate* );
  TAI_EXPORT const TdfScenarioInternalPrivate* TdfScenario_internalData( TdfScenarioInternal* );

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

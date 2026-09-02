/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_SOLN_PARAM_WRAPPER
#  define TAI_TDF_SOLN_PARAM_WRAPPER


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
/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
extern "C"
{
  class TdfPropertyInternal;
  class TdfSolutionParametersInternal;
  class TdfRoutinePropertyInternal;
  class SolnParamData;
  class ResultOutputData;

  TAI_EXPORT TdfSolutionParametersInternal* TdfSolutionParameters_Constructor();
  TAI_EXPORT TdfSolutionParametersInternal* TdfSolutionParameters_CopyConstructor(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT void TdfSolutionParameters_Destructor( TdfSolutionParametersInternal* );
  TAI_EXPORT void TdfSolutionParameters_OperatorAssignment( TdfSolutionParametersInternal*,
                                                            const TdfSolutionParametersInternal* );

  TAI_EXPORT int TdfSolutionParameters_setStartTime( TdfSolutionParametersInternal*, double );
  TAI_EXPORT int TdfSolutionParameters_setEndTime( TdfSolutionParametersInternal*, double );
  TAI_EXPORT int TdfSolutionParameters_setCurveStartTime( TdfSolutionParametersInternal*,
                                                          int,
                                                          double );
  TAI_EXPORT int TdfSolutionParameters_setIsEnforceEndTime( TdfSolutionParametersInternal*, int );

  TAI_EXPORT int TdfSolutionParameters_setStepSize( TdfSolutionParametersInternal*, float );
  TAI_EXPORT int TdfSolutionParameters_setStepSizeCurve( TdfSolutionParametersInternal*, int );
  TAI_EXPORT int TdfSolutionParameters_setInitialStepSize( TdfSolutionParametersInternal*, float );
  TAI_EXPORT int TdfSolutionParameters_setMaxTemperatureChange( TdfSolutionParametersInternal*,
                                                                float );
  TAI_EXPORT int TdfSolutionParameters_setMinimumStepSize( TdfSolutionParametersInternal*, float );
  TAI_EXPORT int TdfSolutionParameters_setMaximumStepSize( TdfSolutionParametersInternal*, float );
  TAI_EXPORT int TdfSolutionParameters_setEnforcedSolutionTimes( TdfSolutionParametersInternal*,
                                                                 const double*,
                                                                 int );

  TAI_EXPORT int TdfSolutionParameters_setConvergenceType( TdfSolutionParametersInternal*, int );
  TAI_EXPORT int TdfSolutionParameters_setTolerance( TdfSolutionParametersInternal*, double );
  TAI_EXPORT int TdfSolutionParameters_setToleranceSlope( TdfSolutionParametersInternal*, double );
  TAI_EXPORT int TdfSolutionParameters_setMaxLoops( TdfSolutionParametersInternal*, int );
  TAI_EXPORT int TdfSolutionParameters_enableAdaptiveRelaxation( TdfSolutionParametersInternal*,
                                                                 int );
  TAI_EXPORT int TdfSolutionParameters_setRelaxationFactor( TdfSolutionParametersInternal*, float );
  TAI_EXPORT int TdfSolutionParameters_setFluidRelaxationFactor( TdfSolutionParametersInternal*,
                                                                 float );
  TAI_EXPORT int TdfSolutionParameters_setSolidVolumeRelaxationFactor(
    TdfSolutionParametersInternal*,
    float );
  TAI_EXPORT int TdfSolutionParameters_setViewFactorResolution( TdfSolutionParametersInternal*,
                                                                int );
  TAI_EXPORT int TdfSolutionParameters_setViewFactorSubdivisions( TdfSolutionParametersInternal*,
                                                                  int );
  TAI_EXPORT int TdfSolutionParameters_setViewFactorRayPatternType( TdfSolutionParametersInternal*,
                                                                    int );
  TAI_EXPORT int TdfSolutionParameters_setRayTraceSearchSpace( TdfSolutionParametersInternal*,
                                                               int );
  TAI_EXPORT int TdfSolutionParameters_setSolutionMethod( TdfSolutionParametersInternal*, int );
  TAI_EXPORT int TdfSolutionParameters_setThermalSolutionOption( TdfSolutionParametersInternal*,
                                                                 int );
  TAI_EXPORT int TdfSolutionParameters_setThermalLinkAccuracyOption( TdfSolutionParametersInternal*,
                                                                     int );
  TAI_EXPORT int TdfSolutionParameters_setViewFactorFromPatchCentroid(
    TdfSolutionParametersInternal*,
    int );
  TAI_EXPORT int TdfSolutionParameters_setApparentAreaResolution( TdfSolutionParametersInternal*,
                                                                  int );
  TAI_EXPORT int TdfSolutionParameters_setApparentAreaSpecularResolution(
    TdfSolutionParametersInternal*,
    int );
  TAI_EXPORT int TdfSolutionParameters_setApparentAreaSolarLampResolution(
    TdfSolutionParametersInternal*,
    int );
  TAI_EXPORT int TdfSolutionParameters_setSolutionInitialization( TdfSolutionParametersInternal*,
                                                                  int,
                                                                  const char* );
  TAI_EXPORT int TdfSolutionParameters_setUseSolutionInitializationAbsolutePath(
    TdfSolutionParametersInternal*,
    int );
  TAI_EXPORT int TdfSolutionParameters_setSaveTransientRecord( TdfSolutionParametersInternal*,
                                                               int );
  TAI_EXPORT int TdfSolutionParameters_setResultOutputMode( TdfSolutionParametersInternal*, int );
  TAI_EXPORT int TdfSolutionParameters_addElementToOutputList( TdfSolutionParametersInternal*,
                                                               int );
  TAI_EXPORT int TdfSolutionParameters_clearElementOutputList( TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_firstHookFunctionType(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_numberOfHookFunctionTypes(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_numberOfHookFunctionsInCallList(
    const TdfSolutionParametersInternal*,
    int );
  TAI_EXPORT int TdfSolutionParameters_addHookFunctionToCallList(
    TdfSolutionParametersInternal*,
    int,
    const TdfRoutinePropertyInternal* );
  TAI_EXPORT int TdfSolutionParameters_hookFunctionInCallList( const TdfSolutionParametersInternal*,
                                                               int,
                                                               int,
                                                               TdfRoutinePropertyInternal* );
  TAI_EXPORT int
  TdfSolutionParameters_removeHookFunctionFromCallList( TdfSolutionParametersInternal*, int, int );
  TAI_EXPORT int TdfSolutionParameters_clearHookFunctionCallList( TdfSolutionParametersInternal*,
                                                                  int );
  TAI_EXPORT int TdfSolutionParameters_reduceSolarApparentAreaCalcs( TdfSolutionParametersInternal*,
                                                                     int );
  TAI_EXPORT int TdfSolutionParameters_setSolarAngleChange( TdfSolutionParametersInternal*, float );
  TAI_EXPORT int TdfSolutionParameters_setMultiGridResidual( TdfSolutionParametersInternal*,
                                                             int,
                                                             double );
  TAI_EXPORT int TdfSolutionParameters_setMultiGridInnerIterations( TdfSolutionParametersInternal*,
                                                                    int );
  TAI_EXPORT int TdfSolutionParameters_setMultiGridRelaxation( TdfSolutionParametersInternal*,
                                                               double );
  TAI_EXPORT int TdfSolutionParameters_setMultiGridUpdateFrequency( TdfSolutionParametersInternal*,
                                                                    int );
  TAI_EXPORT int TdfSolutionParameters_enableMultiGridNodeOrderOptimization(
    TdfSolutionParametersInternal*,
    int );
  TAI_EXPORT int TdfSolutionParameters_enableMultiGridMultipleRadiationSweeps(
    TdfSolutionParametersInternal*,
    int );
  TAI_EXPORT int TdfSolutionParameters_setMultiGridNumberOfRadiationSweeps(
    TdfSolutionParametersInternal*,
    int );
  TAI_EXPORT int TdfSolutionParameters_enableOptimizeVolumeElementAccuracy(
    TdfSolutionParametersInternal*,
    int );

  TAI_EXPORT double TdfSolutionParameters_startTime( const TdfSolutionParametersInternal* );
  TAI_EXPORT double TdfSolutionParameters_endTime( const TdfSolutionParametersInternal* );
  TAI_EXPORT double TdfSolutionParameters_curveStartTime( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_curveStartUsesSolnStart(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_isEnforceEndTime( const TdfSolutionParametersInternal* );

  TAI_EXPORT int TdfSolutionParameters_stepSizeType( const TdfSolutionParametersInternal* );
  TAI_EXPORT float TdfSolutionParameters_stepSize( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_stepSizeCurveIndex( const TdfSolutionParametersInternal* );
  TAI_EXPORT float TdfSolutionParameters_initialStepSize( const TdfSolutionParametersInternal* );
  TAI_EXPORT float TdfSolutionParameters_maxTemperatureChange(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT float TdfSolutionParameters_minimumStepSize( const TdfSolutionParametersInternal* );
  TAI_EXPORT float TdfSolutionParameters_maximumStepSize( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_enforcedSolutionTimesCount(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT void TdfSolutionParameters_enforcedSolutionTimes( const TdfSolutionParametersInternal*,
                                                               double* );

  TAI_EXPORT int TdfSolutionParameters_maxLoops( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_convergenceType( const TdfSolutionParametersInternal* );
  TAI_EXPORT double TdfSolutionParameters_tolerance( const TdfSolutionParametersInternal* );
  TAI_EXPORT double TdfSolutionParameters_toleranceSlope( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_adaptiveRelaxationEnabled(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_relaxationFactor( const TdfSolutionParametersInternal*,
                                                         float* );
  TAI_EXPORT float TdfSolutionParameters_fluidRelaxationFactor(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT float TdfSolutionParameters_solidVolumeRelaxationFactor(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_viewFactorResolution( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_viewFactorSubdivisions(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_viewFactorRayPatternType(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_rayTraceSearchSpace( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_solutionMethod( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_thermalSolutionOption(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_thermalLinkAccuracyOption(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_viewFactorFromPatchCentroid(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_apparentAreaResolution(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_apparentAreaSpecularResolution(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_apparentAreaSolarLampResolution(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_solutionInitializationMethod(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT const char* TdfSolutionParameters_solutionInitializationFileName(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_useSolutionInitializationAbsolutePath(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_saveTransientRecord( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_resultOutputMode( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_elementOutputListCount(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_validElementOutputListIndex(
    const TdfSolutionParametersInternal*,
    int );
  TAI_EXPORT int TdfSolutionParameters_elementFromOutputList( const TdfSolutionParametersInternal*,
                                                              int );
  TAI_EXPORT int TdfSolutionParameters_setWriteFrequency( TdfSolutionParametersInternal*,
                                                          const TdfPropertyInternal* );
  TAI_EXPORT int TdfSolutionParameters_writeFrequency( const TdfSolutionParametersInternal*,
                                                       TdfPropertyInternal* );
  TAI_EXPORT int TdfSolutionParameters_isSolarApparentAreaCalcsReduced(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT float TdfSolutionParameters_solarAngleChange( const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_multiGridResidualMethod(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT double TdfSolutionParameters_multiGridResidualValue(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_multiGridInnerIterations(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT double TdfSolutionParameters_multiGridRelaxation(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_multiGridUpdateFrequency(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_multiGridNodeOrderOptimizationEnabled(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_multiGridMultipleRadiationSweepsEnabled(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_multiGridNumberOfRadiationSweeps(
    const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfSolutionParameters_optimizeVolumeElementAccuracyEnabled(
    const TdfSolutionParametersInternal* );


  TAI_EXPORT void TdfSolutionParameters_setInternalData( TdfSolutionParametersInternal*,
                                                         const SolnParamData*,
                                                         const ResultOutputData*,
                                                         int );
  TAI_EXPORT void TdfSolutionParameters_internalData( const TdfSolutionParametersInternal*,
                                                      SolnParamData*,
                                                      ResultOutputData* );
}

#endif
/*--------------------------------------------------------------------
  End of file
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_SIG_SOLN_PARAM_WRAPPER
#  define TAI_TDF_SIG_SOLN_PARAM_WRAPPER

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
  class TdfSigSolutionParamInternal;
  class SignatureParamData;

  TAI_EXPORT TdfSigSolutionParamInternal* TdfSigSolutionParam_Constructor();
  TAI_EXPORT TdfSigSolutionParamInternal* TdfSigSolutionParam_CopyConstructor(
    const TdfSigSolutionParamInternal* );
  TAI_EXPORT void TdfSigSolutionParam_Destructor( TdfSigSolutionParamInternal* );
  TAI_EXPORT void TdfSigSolutionParam_OperatorAssignment( TdfSigSolutionParamInternal*,
                                                          const TdfSigSolutionParamInternal* );

  TAI_EXPORT int TdfSigSolutionParam_addRadianceBand( TdfSigSolutionParamInternal*,
                                                      float,
                                                      float,
                                                      unsigned int );
  TAI_EXPORT int TdfSigSolutionParam_removeRadianceBand( TdfSigSolutionParamInternal*, int );
  TAI_EXPORT int TdfSigSolutionParam_setRadianceBandIncrement( TdfSigSolutionParamInternal*,
                                                               int,
                                                               unsigned int );

  TAI_EXPORT int TdfSigSolutionParam_radianceBand( const TdfSigSolutionParamInternal*,
                                                   int,
                                                   float*,
                                                   float* );
  TAI_EXPORT int TdfSigSolutionParam_radianceBand1( const TdfSigSolutionParamInternal*,
                                                    int,
                                                    float*,
                                                    float*,
                                                    unsigned int* );
  TAI_EXPORT int TdfSigSolutionParam_numberOfRadianceBands( const TdfSigSolutionParamInternal* );
  TAI_EXPORT int TdfSigSolutionParam_validRadianceBandIndex( const TdfSigSolutionParamInternal*,
                                                             int );

  TAI_EXPORT int TdfSigSolutionParam_addSolutionTime( TdfSigSolutionParamInternal*, double );
  TAI_EXPORT int TdfSigSolutionParam_removeSolutionTime( TdfSigSolutionParamInternal*, int );
  TAI_EXPORT int TdfSigSolutionParam_solutionTime( const TdfSigSolutionParamInternal*,
                                                   int,
                                                   double* );
  TAI_EXPORT int TdfSigSolutionParam_numberOfSolutionTimes( const TdfSigSolutionParamInternal* );
  TAI_EXPORT int TdfSigSolutionParam_validSolutionTimeIndex( const TdfSigSolutionParamInternal*,
                                                             int );

  TAI_EXPORT int TdfSigSolutionParam_selectAllAvailableTimes( TdfSigSolutionParamInternal*, int );
  TAI_EXPORT int TdfSigSolutionParam_allAvailableTimesSelected(
    const TdfSigSolutionParamInternal* );

  TAI_EXPORT void TdfSigSolutionParam_setInternalData( TdfSigSolutionParamInternal*,
                                                       const SignatureParamData* );
  TAI_EXPORT const SignatureParamData* TdfSigSolutionParam_internalData(
    const TdfSigSolutionParamInternal* );
}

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

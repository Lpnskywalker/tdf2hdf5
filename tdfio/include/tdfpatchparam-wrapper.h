/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_PATCH_PARAM_WRAPPER_H
#  define TAI_TDF_PATCH_PARAM_WRAPPER_H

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
  class TdfPatchParamInternal;
  class PatchGeneratorData;

  TAI_EXPORT TdfPatchParamInternal* TdfPatchParam_Constructor();
  TAI_EXPORT TdfPatchParamInternal* TdfPatchParam_CopyConstructor( const TdfPatchParamInternal* );
  TAI_EXPORT void TdfPatchParam_Destructor( TdfPatchParamInternal* );
  TAI_EXPORT void TdfPatchParam_OperatorAssignment( TdfPatchParamInternal*,
                                                    const TdfPatchParamInternal* );

  TAI_EXPORT int TdfPatchParam_setPatchMode( TdfPatchParamInternal*, int );
  TAI_EXPORT int TdfPatchParam_setPatchElementCount( TdfPatchParamInternal*, int );
  TAI_EXPORT int TdfPatchParam_setMaximumNormalDeviation( TdfPatchParamInternal*, float );
  TAI_EXPORT int TdfPatchParam_setAspectRatio( TdfPatchParamInternal*, float );
  TAI_EXPORT int TdfPatchParam_setUsePatchSolver( TdfPatchParamInternal*, int );

  TAI_EXPORT int TdfPatchParam_patchMode( const TdfPatchParamInternal* );
  TAI_EXPORT int TdfPatchParam_elementsPerPatch( const TdfPatchParamInternal*, int* );
  TAI_EXPORT int TdfPatchParam_maximumNormalDeviation( const TdfPatchParamInternal*, float* );
  TAI_EXPORT int TdfPatchParam_aspectRatio( const TdfPatchParamInternal*, float* );
  TAI_EXPORT int TdfPatchParam_usePatchSolver( const TdfPatchParamInternal*, int* );


  TAI_EXPORT void TdfPatchParam_setInternalData( TdfPatchParamInternal*,
                                                 const PatchGeneratorData* );
  TAI_EXPORT const PatchGeneratorData* TdfPatchParam_internalData( const TdfPatchParamInternal* );

}  // end extern "C"

#endif /* end #ifndef TAI_TDF_PATCH_PARAM_WRAPPER_H */

/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

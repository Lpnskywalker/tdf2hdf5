/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_SURF_COND_WRAPPER_H
#  define TAI_TDF_SURF_COND_WRAPPER_H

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
  class TdfSurfaceConditionInternal;
  class SurfaceCondition;

  TAI_EXPORT TdfSurfaceConditionInternal* TdfSurfaceCondition_Constructor();
  TAI_EXPORT TdfSurfaceConditionInternal* TdfSurfaceCondition_CopyConstructor(
    const TdfSurfaceConditionInternal* );
  TAI_EXPORT void TdfSurfaceCondition_Destructor( TdfSurfaceConditionInternal* );
  TAI_EXPORT void TdfSurfaceCondition_OperatorAssignment( TdfSurfaceConditionInternal*,
                                                          const TdfSurfaceConditionInternal* );

  TAI_EXPORT int TdfSurfaceCondition_OperatorEquality( const TdfSurfaceConditionInternal*,
                                                       const TdfSurfaceConditionInternal* );
  TAI_EXPORT int TdfSurfaceCondition_OperatorInequality( const TdfSurfaceConditionInternal*,
                                                         const TdfSurfaceConditionInternal* );

  TAI_EXPORT int TdfSurfaceCondition_setName( TdfSurfaceConditionInternal*, const char* );
  TAI_EXPORT int TdfSurfaceCondition_setType( TdfSurfaceConditionInternal*, int );
  TAI_EXPORT int TdfSurfaceCondition_setEmissivity( TdfSurfaceConditionInternal*, float );
  TAI_EXPORT int TdfSurfaceCondition_setEmissivity1( TdfSurfaceConditionInternal*, int, int );
  TAI_EXPORT int TdfSurfaceCondition_setAbsorptivity( TdfSurfaceConditionInternal*, float );
  TAI_EXPORT int TdfSurfaceCondition_setAbsorptivity1( TdfSurfaceConditionInternal*, int, int );

  TAI_EXPORT const char* TdfSurfaceCondition_name( const TdfSurfaceConditionInternal* );
  TAI_EXPORT int TdfSurfaceCondition_type( const TdfSurfaceConditionInternal* );
  TAI_EXPORT int TdfSurfaceCondition_emissivityType( const TdfSurfaceConditionInternal* );
  TAI_EXPORT int TdfSurfaceCondition_emissivity( const TdfSurfaceConditionInternal*, float* );
  TAI_EXPORT int TdfSurfaceCondition_emissivityCurve( const TdfSurfaceConditionInternal*,
                                                      int*,
                                                      int* );
  TAI_EXPORT int TdfSurfaceCondition_absorptivityType( const TdfSurfaceConditionInternal* );
  TAI_EXPORT int TdfSurfaceCondition_absorptivity( const TdfSurfaceConditionInternal*, float* );
  TAI_EXPORT int TdfSurfaceCondition_absorptivityCurve( const TdfSurfaceConditionInternal*,
                                                        int*,
                                                        int* );


  TAI_EXPORT void TdfSurfaceCondition_setInternalData( TdfSurfaceConditionInternal*,
                                                       const SurfaceCondition* );
  TAI_EXPORT const SurfaceCondition* TdfSurfaceCondition_internalData(
    const TdfSurfaceConditionInternal* );

}  // end extern "C"

#endif /* end #ifndef TAI_TDF_SURF_COND_WRAPPER_H */

/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

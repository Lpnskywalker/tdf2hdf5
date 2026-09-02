/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ROUTINE_PROPERTY_WRAPPER
#define TAI_TDF_ROUTINE_PROPERTY_WRAPPER

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#include "tdfglobal.h"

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

  class TdfRoutinePropertyInternal;
  class Property;

  TAI_EXPORT TdfRoutinePropertyInternal* TdfRoutineProperty_Constructor();
  TAI_EXPORT void TdfRoutineProperty_Destructor( TdfRoutinePropertyInternal* );
  TAI_EXPORT TdfRoutinePropertyInternal* TdfRoutineProperty_CopyConstructor(
    const TdfRoutinePropertyInternal* );
  TAI_EXPORT void TdfRoutineProperty_OperatorAssignment( TdfRoutinePropertyInternal*,
                                                         const TdfRoutinePropertyInternal* );

  TAI_EXPORT int TdfRoutineProperty_OperatorEquality( const TdfRoutinePropertyInternal*,
                                                      const TdfRoutinePropertyInternal* );
  TAI_EXPORT int TdfRoutineProperty_OperatorInequality( const TdfRoutinePropertyInternal*,
                                                        const TdfRoutinePropertyInternal* );

  TAI_EXPORT void TdfRoutineProperty_setId( TdfRoutinePropertyInternal*, int );
  TAI_EXPORT int TdfRoutineProperty_id( const TdfRoutinePropertyInternal* );

  TAI_EXPORT void TdfRoutineProperty_setInternalData( TdfRoutinePropertyInternal*,
                                                      const Property* );
  TAI_EXPORT const Property* TdfRoutineProperty_internalData( const TdfRoutinePropertyInternal* );

  TAI_EXPORT void TdfRoutineProperty_setUserData( TdfRoutinePropertyInternal*, const char* );
  TAI_EXPORT const char* TdfRoutineProperty_userData( const TdfRoutinePropertyInternal* );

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

#endif

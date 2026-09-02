/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_EXTERNAL_ROUTINE_WRAPPER
#  define TAI_TDF_EXTERNAL_ROUTINE_WRAPPER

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
  class TdfExternalRoutineInternal;
  class ExternalLibrary;
  class ExternalRoutine;

  TAI_EXPORT TdfExternalRoutineInternal* TdfExternalRoutine_Constructor();
  TAI_EXPORT void TdfExternalRoutine_Destructor( TdfExternalRoutineInternal* );
  TAI_EXPORT TdfExternalRoutineInternal* TdfExternalRoutine_CopyConstructor(
    const TdfExternalRoutineInternal* );
  TAI_EXPORT void TdfExternalRoutine_OperatorAssignment( TdfExternalRoutineInternal*,
                                                         const TdfExternalRoutineInternal* );

  TAI_EXPORT int TdfExternalRoutine_OperatorEquality( const TdfExternalRoutineInternal*,
                                                      const TdfExternalRoutineInternal* );
  TAI_EXPORT int TdfExternalRoutine_OperatorInequality( const TdfExternalRoutineInternal*,
                                                        const TdfExternalRoutineInternal* );

  TAI_EXPORT int TdfExternalRoutine_setLibraryName( TdfExternalRoutineInternal*, const char* );
  TAI_EXPORT int TdfExternalRoutine_setRoutineName( TdfExternalRoutineInternal*, const char* );
  TAI_EXPORT int TdfExternalRoutine_setRoutineType( TdfExternalRoutineInternal*, int );
  TAI_EXPORT int TdfExternalRoutine_setRoutineDescription( TdfExternalRoutineInternal*,
                                                           const char* );
  TAI_EXPORT int TdfExternalRoutine_setTypeName( TdfExternalRoutineInternal*, const char* );

  TAI_EXPORT const char* TdfExternalRoutine_libraryName( const TdfExternalRoutineInternal* );
  TAI_EXPORT const char* TdfExternalRoutine_routineName( const TdfExternalRoutineInternal* );
  TAI_EXPORT int TdfExternalRoutine_routineType( const TdfExternalRoutineInternal* );
  TAI_EXPORT const char* TdfExternalRoutine_routineDescription( const TdfExternalRoutineInternal* );
  TAI_EXPORT const char* TdfExternalRoutine_typeName( const TdfExternalRoutineInternal* );

  TAI_EXPORT void TdfExternalRoutine_setInternalData( TdfExternalRoutineInternal*,
                                                      const ExternalLibrary*,
                                                      const ExternalRoutine* );
  TAI_EXPORT void TdfExternalRoutine_internalData( const TdfExternalRoutineInternal*,
                                                   ExternalLibrary*,
                                                   ExternalRoutine* );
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

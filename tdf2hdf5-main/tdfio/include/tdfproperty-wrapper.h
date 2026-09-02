/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_PROPERTY_WRAPPER
#  define TAI_TDF_PROPERTY_WRAPPER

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
  class Property;
  class TdfPropertyInternal;
  class TdfRoutinePropertyInternal;

  TAI_EXPORT TdfPropertyInternal* TdfProperty_Constructor();
  TAI_EXPORT void TdfProperty_Destructor( TdfPropertyInternal* );
  TAI_EXPORT TdfPropertyInternal* TdfProperty_CopyConstructor( const TdfPropertyInternal* );
  TAI_EXPORT void TdfProperty_OperatorAssignment( TdfPropertyInternal*,
                                                  const TdfPropertyInternal* );

  TAI_EXPORT int TdfProperty_OperatorEquality( const TdfPropertyInternal*,
                                               const TdfPropertyInternal* );
  TAI_EXPORT int TdfProperty_OperatorInequality( const TdfPropertyInternal*,
                                                 const TdfPropertyInternal* );
  TAI_EXPORT const char* TdfProperty_OperatorStreamInsertion( const TdfPropertyInternal* );

  TAI_EXPORT int TdfProperty_setValue( TdfPropertyInternal*, float );
  TAI_EXPORT int TdfProperty_setCurve( TdfPropertyInternal*, int, int );
  TAI_EXPORT int TdfProperty_setPart( TdfPropertyInternal*, int, int );
  TAI_EXPORT int TdfProperty_setUseImportedData( TdfPropertyInternal* );
  TAI_EXPORT int TdfProperty_setUseSpatialData( TdfPropertyInternal*, int );
  TAI_EXPORT int TdfProperty_setRoutine( TdfPropertyInternal*, const TdfRoutinePropertyInternal* );
  TAI_EXPORT int TdfProperty_setUseCalculatedData( TdfPropertyInternal* );
  TAI_EXPORT int TdfProperty_setUseWeatherData( TdfPropertyInternal* );
  TAI_EXPORT int TdfProperty_setUseInheritedData( TdfPropertyInternal* );
  TAI_EXPORT int TdfProperty_setUseNotApplicableData( TdfPropertyInternal* );

  TAI_EXPORT int TdfProperty_type( const TdfPropertyInternal* );
  TAI_EXPORT int TdfProperty_value( const TdfPropertyInternal*, float* );
  TAI_EXPORT int TdfProperty_curve( const TdfPropertyInternal*, int*, int* );
  TAI_EXPORT int TdfProperty_part( const TdfPropertyInternal*, int*, int* );
  TAI_EXPORT int TdfProperty_routine( const TdfPropertyInternal*, TdfRoutinePropertyInternal* );
  TAI_EXPORT int TdfProperty_spatialOption( const TdfPropertyInternal*, int* );

  TAI_EXPORT void TdfProperty_setInternalData( TdfPropertyInternal*, const Property* );
  TAI_EXPORT const Property* TdfProperty_internalData( const TdfPropertyInternal* );
}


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
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

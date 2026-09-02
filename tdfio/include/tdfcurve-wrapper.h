/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_CURVE_WRAPPER
#  define TAI_TDF_CURVE_WRAPPER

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
  class TdfCurveInternal;
  class Curve;

  TAI_EXPORT TdfCurveInternal* TdfCurve_Constructor();
  TAI_EXPORT TdfCurveInternal* TdfCurve_CopyConstructor( const TdfCurveInternal* );
  TAI_EXPORT void TdfCurve_Destructor( TdfCurveInternal* );
  TAI_EXPORT void TdfCurve_OperatorAssignment( TdfCurveInternal*, const TdfCurveInternal* );

  TAI_EXPORT int TdfCurve_setName( TdfCurveInternal*, const char* );
  TAI_EXPORT int TdfCurve_addPair( TdfCurveInternal*, double, double );

  TAI_EXPORT int TdfCurve_pairCount( const TdfCurveInternal* );
  TAI_EXPORT const char* TdfCurve_name( const TdfCurveInternal* );
  TAI_EXPORT int TdfCurve_validPairIndex( const TdfCurveInternal*, int );
  TAI_EXPORT int TdfCurve_y( const TdfCurveInternal*, int, double* );
  TAI_EXPORT int TdfCurve_x( const TdfCurveInternal*, int, double* );

  TAI_EXPORT void TdfCurve_setInternalData( TdfCurveInternal*, const Curve* );
  TAI_EXPORT const Curve* TdfCurve_internalData( const TdfCurveInternal* );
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

/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_TRANSMISSION_WRAPPER
#  define TAI_TDF_TRANSMISSION_WRAPPER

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
  class TransmissionDef;
  class TdfTransmissionInternal;

  TAI_EXPORT TdfTransmissionInternal* TdfTransmission_Constructor();
  TAI_EXPORT void TdfTransmission_Destructor( TdfTransmissionInternal* obj );
  TAI_EXPORT TdfTransmissionInternal* TdfTransmission_CopyConstructor(
    const TdfTransmissionInternal* src );
  TAI_EXPORT void TdfTransmission_OperatorAssignment( TdfTransmissionInternal* obj,
                                                      const TdfTransmissionInternal* src );

  TAI_EXPORT int TdfTransmission_OperatorEquality( const TdfTransmissionInternal* lhs,
                                                   const TdfTransmissionInternal* rhs );
  TAI_EXPORT int TdfTransmission_OperatorInequality( const TdfTransmissionInternal* lhs,
                                                     const TdfTransmissionInternal* rhs );

  TAI_EXPORT int TdfTransmission_setName( TdfTransmissionInternal* obj, const char* name );
  TAI_EXPORT int TdfTransmission_setMass( TdfTransmissionInternal* obj, float massValue );
  TAI_EXPORT int TdfTransmission_setEfficiency( TdfTransmissionInternal* obj, float eff );
  TAI_EXPORT int TdfTransmission_setTransmissionCurve( TdfTransmissionInternal* obj, int curve );

  TAI_EXPORT const char* TdfTransmission_name( const TdfTransmissionInternal* obj );
  TAI_EXPORT int TdfTransmission_mass( const TdfTransmissionInternal* obj, float* massValue );
  TAI_EXPORT int TdfTransmission_efficiency( const TdfTransmissionInternal* obj, float* effValue );
  TAI_EXPORT int TdfTransmission_transmissionCurve( const TdfTransmissionInternal* obj,
                                                    int* transCurve );

  TAI_EXPORT void TdfTransmission_setInternalData( TdfTransmissionInternal* obj,
                                                   const TransmissionDef* trans );
  TAI_EXPORT const TransmissionDef* TdfTransmission_internalData(
    const TdfTransmissionInternal* obj );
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

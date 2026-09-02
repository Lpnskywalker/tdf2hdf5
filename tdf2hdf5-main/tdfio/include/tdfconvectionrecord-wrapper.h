/*!
 *  \file    tdfconvectionrecord-wrapper.h
 *  \brief   Declaration of TdfConvectionRecrod wrapper
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_CONVECTIONRECORD_WRAPPER_H
#  define TAI_TDF_CONVECTIONRECORD_WRAPPER_H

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
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/
extern "C"
{

  class CfdGlobalImportData;
  class ElementBCRecord;
  class TdfConvectionRecordInternal;

  TAI_EXPORT TdfConvectionRecordInternal* TdfConvectionRecord_Constructor();
  TAI_EXPORT void TdfConvectionRecord_Destructor( TdfConvectionRecordInternal* );
  TAI_EXPORT TdfConvectionRecordInternal* TdfConvectionRecord_CopyConstructor(
    TdfConvectionRecordInternal* );
  TAI_EXPORT void TdfConvectionRecord_OperatorAssignment( TdfConvectionRecordInternal*,
                                                          const TdfConvectionRecordInternal* );

  TAI_EXPORT int TdfConvectionRecord_recordSize( const TdfConvectionRecordInternal* );

  TAI_EXPORT int TdfConvectionRecord_setHCoefficient( TdfConvectionRecordInternal*,
                                                      int,
                                                      float,
                                                      int );
  TAI_EXPORT int TdfConvectionRecord_setFluidTemperature( TdfConvectionRecordInternal*,
                                                          int,
                                                          float,
                                                          int );
  TAI_EXPORT int TdfConvectionRecord_setVelocity( TdfConvectionRecordInternal*,
                                                  int,
                                                  float,
                                                  float,
                                                  float,
                                                  int );

  TAI_EXPORT int TdfConvectionRecord_hCoefficient( const TdfConvectionRecordInternal*,
                                                   int,
                                                   int,
                                                   float* );
  TAI_EXPORT int TdfConvectionRecord_fluidTemperature( const TdfConvectionRecordInternal*,
                                                       int,
                                                       int,
                                                       float* );
  TAI_EXPORT int TdfConvectionRecord_velocity( const TdfConvectionRecordInternal*,
                                               int,
                                               int,
                                               float*,
                                               float*,
                                               float* );

  TAI_EXPORT int TdfConvectionRecord_setInputType( TdfConvectionRecordInternal*, int );
  TAI_EXPORT int TdfConvectionRecord_inputType( const TdfConvectionRecordInternal* );

  TAI_EXPORT int TdfConvectionRecord_setTime( TdfConvectionRecordInternal*, double );
  TAI_EXPORT double TdfConvectionRecord_time( const TdfConvectionRecordInternal* );

  TAI_EXPORT int TdfConvectionRecord_setSpeed( TdfConvectionRecordInternal*, double );
  TAI_EXPORT double TdfConvectionRecord_speed( const TdfConvectionRecordInternal* );

  TAI_EXPORT int TdfConvectionRecord_setMultiVariableInputValues( TdfConvectionRecordInternal*,
                                                                  const double*,
                                                                  int );
  TAI_EXPORT int TdfConvectionRecord_multiVariableInputValuesCount(
    const TdfConvectionRecordInternal* );
  TAI_EXPORT void TdfConvectionRecord_multiVariableInputValues( const TdfConvectionRecordInternal*,
                                                                double*,
                                                                int );

  // Deprecated functions
  TAI_EXPORT int TdfConvectionRecord_setInputTypeAndValue( TdfConvectionRecordInternal*,
                                                           int,
                                                           double );
  TAI_EXPORT int TdfConvectionRecord_inputTypeAndValue( const TdfConvectionRecordInternal*,
                                                        int*,
                                                        double* );
  // end deprecated functions

  TAI_EXPORT void TdfConvectionRecord_setInternalData( TdfConvectionRecordInternal*,
                                                       int,
                                                       int*,
                                                       const ElementBCRecord*,
                                                       const CfdGlobalImportData* );
  TAI_EXPORT int TdfConvectionRecord_internalData( const TdfConvectionRecordInternal*,
                                                   int,
                                                   int*,
                                                   ElementBCRecord* );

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

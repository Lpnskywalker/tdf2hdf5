/*--------------------------------------------------------------------
  Copyright (C)  2019  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_BATTERYDATA_WRAPPER_H
#define TAI_TDF_BATTERYDATA_WRAPPER_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#include "tdfglobal.h"
#include "tdfproperty.h"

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
  class TdfBatteryDataInternal;
  class TdfPropertyInternal;
  class BatteryData;

  TAI_EXPORT TdfBatteryDataInternal* TdfBatteryData_Constructor();
  TAI_EXPORT TdfBatteryDataInternal* TdfBatteryData_CopyConstructor(
    const TdfBatteryDataInternal* );
  TAI_EXPORT void TdfBatteryData_Destructor( TdfBatteryDataInternal* );
  TAI_EXPORT void TdfBatteryData_OperatorAssignment( TdfBatteryDataInternal*,
                                                     const TdfBatteryDataInternal* );

  TAI_EXPORT int TdfBatteryData_OperatorEquality( const TdfBatteryDataInternal*,
                                                  const TdfBatteryDataInternal* );
  TAI_EXPORT int TdfBatteryData_OperatorInequality( const TdfBatteryDataInternal*,
                                                    const TdfBatteryDataInternal* );

  TAI_EXPORT void TdfBatteryData_setEnabled( TdfBatteryDataInternal*, int );
  TAI_EXPORT int TdfBatteryData_isEnabled( const TdfBatteryDataInternal* );

  TAI_EXPORT int TdfBatteryData_setElectricalSourceType( TdfBatteryDataInternal* obj, int type );
  TAI_EXPORT int TdfBatteryData_electricalSourceType( const TdfBatteryDataInternal* obj );
  TAI_EXPORT int TdfBatteryData_setImposedCurrent( TdfBatteryDataInternal* obj,
                                                   const TdfPropertyInternal* prop );
  TAI_EXPORT int TdfBatteryData_imposedCurrent( TdfBatteryDataInternal* obj,
                                                TdfPropertyInternal* prop );
  TAI_EXPORT int TdfBatteryData_setImposedVoltage( TdfBatteryDataInternal* obj,
                                                   const TdfPropertyInternal* prop );
  TAI_EXPORT int TdfBatteryData_imposedVoltage( TdfBatteryDataInternal* obj,
                                                TdfPropertyInternal* prop );
  TAI_EXPORT int TdfBatteryData_setCutoffVoltage( TdfBatteryDataInternal* obj,
                                                  const TdfPropertyInternal* prop );
  TAI_EXPORT int TdfBatteryData_cutoffVoltage( TdfBatteryDataInternal* obj,
                                               TdfPropertyInternal* prop );

  TAI_EXPORT int TdfBatteryData_numberOfCells( const TdfBatteryDataInternal* );
  TAI_EXPORT int TdfBatteryData_addCell( TdfBatteryDataInternal* );
  TAI_EXPORT int TdfBatteryData_removeCell( TdfBatteryDataInternal*, int );
  TAI_EXPORT int TdfBatteryData_setCellID( TdfBatteryDataInternal*, int, int );
  TAI_EXPORT int TdfBatteryData_cellID( TdfBatteryDataInternal*, int, int* );
  TAI_EXPORT int TdfBatteryData_setCellName( TdfBatteryDataInternal*, int, const char* );
  TAI_EXPORT int TdfBatteryData_cellName( const TdfBatteryDataInternal*, int, char* );
  TAI_EXPORT int TdfBatteryData_setCellPartIDList( TdfBatteryDataInternal* obj,
                                                   int idx,
                                                   const int* partList,
                                                   int partListSize );
  TAI_EXPORT int TdfBatteryData_cellPartIDListCount( const TdfBatteryDataInternal* obj, int idx );
  TAI_EXPORT int TdfBatteryData_cellPartIDList( const TdfBatteryDataInternal* obj,
                                                int idx,
                                                int* partListPtr );
  TAI_EXPORT int TdfBatteryData_setCathodeBus( TdfBatteryDataInternal* obj, int, int );
  TAI_EXPORT int TdfBatteryData_cathodeBus( const TdfBatteryDataInternal* obj, int, int* );
  TAI_EXPORT int TdfBatteryData_setAnodeBus( TdfBatteryDataInternal* obj, int, int );
  TAI_EXPORT int TdfBatteryData_anodeBus( const TdfBatteryDataInternal* obj, int, int* );

  TAI_EXPORT int TdfBatteryData_setInitialDepthOfDischarge( TdfBatteryDataInternal* obj,
                                                            int,
                                                            double );
  TAI_EXPORT int TdfBatteryData_initialDepthOfDischarge( const TdfBatteryDataInternal* obj,
                                                         int,
                                                         double* );
  TAI_EXPORT int TdfBatteryData_setCapacity( TdfBatteryDataInternal* obj, int, double );
  TAI_EXPORT int TdfBatteryData_capacity( const TdfBatteryDataInternal* obj, int, double* );

  TAI_EXPORT int TdfBatteryData_setScaleResistance( TdfBatteryDataInternal* obj, int, double );
  TAI_EXPORT int TdfBatteryData_scaleResistance( const TdfBatteryDataInternal* obj, int, double* );
  TAI_EXPORT int TdfBatteryData_setElectrodeArea( TdfBatteryDataInternal* obj, int, double );
  TAI_EXPORT int TdfBatteryData_electrodeArea( const TdfBatteryDataInternal* obj, int, double* );

  TAI_EXPORT int TdfBatteryData_setHeatingDistributionType( TdfBatteryDataInternal* obj, int, int );
  TAI_EXPORT int TdfBatteryData_heatingDistributionType( const TdfBatteryDataInternal* obj,
                                                         int,
                                                         int* );

  TAI_EXPORT int TdfBatteryData_setCurrentLimitingResistanceEnabled( TdfBatteryDataInternal*,
                                                                     int,
                                                                     int );
  TAI_EXPORT int TdfBatteryData_currentLimitingResistanceEnabled( const TdfBatteryDataInternal*,
                                                                  int,
                                                                  int* );
  TAI_EXPORT int TdfBatteryData_setCurrentLimitingResistancePartID( TdfBatteryDataInternal* obj,
                                                                    int,
                                                                    const int* partList );
  TAI_EXPORT int TdfBatteryData_currentLimitingResistancePartID( const TdfBatteryDataInternal* obj,
                                                                 int,
                                                                 int* );

  TAI_EXPORT int TdfBatteryData_numberOfBusConnectors( const TdfBatteryDataInternal* );
  TAI_EXPORT int TdfBatteryData_addBusConnector( TdfBatteryDataInternal* );
  TAI_EXPORT int TdfBatteryData_removeBusConnector( TdfBatteryDataInternal*, int );

  TAI_EXPORT int TdfBatteryData_setBusConnectorName( TdfBatteryDataInternal*, int, const char* );
  TAI_EXPORT int TdfBatteryData_busConnectorName( const TdfBatteryDataInternal*, int, char* );

  TAI_EXPORT void TdfBatteryData_setPackPositiveTerminalName( TdfBatteryDataInternal*,
                                                              const char* );
  TAI_EXPORT void TdfBatteryData_packPositiveTerminalName( const TdfBatteryDataInternal*, char* );

  TAI_EXPORT void TdfBatteryData_setPackNegativeTerminalName( TdfBatteryDataInternal*,
                                                              const char* );
  TAI_EXPORT void TdfBatteryData_packNegativeTerminalName( const TdfBatteryDataInternal*, char* );

  TAI_EXPORT void TdfBatteryData_setInternalData( TdfBatteryDataInternal*, const BatteryData* );
  TAI_EXPORT const BatteryData* TdfBatteryData_internalData( const TdfBatteryDataInternal* );
}

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
#endif /* end #ifndef TAI_TDF_BATTERYDATA_WRAPPER_H */

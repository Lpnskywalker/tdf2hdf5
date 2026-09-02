/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_HUMAN_DATA_WRAPPER
#  define TAI_TDF_HUMAN_DATA_WRAPPER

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
  class TdfHumanDataInternal;
  class HumanData;
  class TdfPropertyInternal;

  TAI_EXPORT TdfHumanDataInternal* TdfHumanData_Constructor();
  TAI_EXPORT TdfHumanDataInternal* TdfHumanData_CopyConstructor( const TdfHumanDataInternal* );
  TAI_EXPORT void TdfHumanData_Destructor( TdfHumanDataInternal* );
  TAI_EXPORT void TdfHumanData_OperatorAssignment( TdfHumanDataInternal*,
                                                   const TdfHumanDataInternal* );

  TAI_EXPORT int TdfHumanData_OperatorEquality( const TdfHumanDataInternal*,
                                                const TdfHumanDataInternal* );
  TAI_EXPORT int TdfHumanData_OperatorInequality( const TdfHumanDataInternal*,
                                                  const TdfHumanDataInternal* );

  TAI_EXPORT int TdfHumanData_numberOfHumans( const TdfHumanDataInternal* );

  TAI_EXPORT void TdfHumanData_setHumanName( TdfHumanDataInternal*, int, const char* );
  TAI_EXPORT const char* TdfHumanData_humanName( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_addHuman( TdfHumanDataInternal*, const char* );
  TAI_EXPORT void TdfHumanData_removeHuman( TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setBaseDirectory( TdfHumanDataInternal*, int, const char* );
  TAI_EXPORT const char* TdfHumanData_baseDirectory( const TdfHumanDataInternal*, int );
  TAI_EXPORT void TdfHumanData_setBaseDirectoryRelativeToTdf( TdfHumanDataInternal*, int, int );
  TAI_EXPORT int TdfHumanData_isBaseDirectoryRelativeToTdf( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setBodyPartMapFilename( TdfHumanDataInternal*, int, const char* );
  TAI_EXPORT const char* TdfHumanData_bodyPartMapFilename( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setPhysiologyBuiltIn( TdfHumanDataInternal*, int );
  TAI_EXPORT int TdfHumanData_isPhysiologyBuiltIn( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setPhysiologyFromPhysiogenFile( TdfHumanDataInternal*,
                                                               int,
                                                               const char* );
  TAI_EXPORT int TdfHumanData_isPhysiologyFromPhysiogenFile( const TdfHumanDataInternal*, int );
  TAI_EXPORT const char* TdfHumanData_physiogenFilename( const TdfHumanDataInternal*, int );

  TAI_EXPORT const char* TdfHumanData_physiologyFilename( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setPhysiologyCustom( TdfHumanDataInternal*,
                                                    int,
                                                    const char*,
                                                    int,
                                                    const char* );
  TAI_EXPORT int TdfHumanData_isPhysiologyCustom( const TdfHumanDataInternal*, int );
  TAI_EXPORT int TdfHumanData_isPhysiologyPartialCustom( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setConfigurationFilename( TdfHumanDataInternal*, int, const char* );
  TAI_EXPORT const char* TdfHumanData_configurationFilename( const TdfHumanDataInternal*, int );
  TAI_EXPORT void TdfHumanData_setConfigurationBuiltIn( TdfHumanDataInternal*, int );
  TAI_EXPORT int TdfHumanData_configurationBuiltIn( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setReferenceVariablesFilename( TdfHumanDataInternal*,
                                                              int,
                                                              const char* );
  TAI_EXPORT const char* TdfHumanData_referenceVariablesFilename( const TdfHumanDataInternal*,
                                                                  int );
  TAI_EXPORT void TdfHumanData_setReferenceVariablesBuiltIn( TdfHumanDataInternal*, int );
  TAI_EXPORT int TdfHumanData_referenceVariablesBuiltIn( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setBoundaryConditionsFilename( TdfHumanDataInternal*,
                                                              int,
                                                              const char* );
  TAI_EXPORT const char* TdfHumanData_boundaryConditionsFilename( const TdfHumanDataInternal*,
                                                                  int );
  TAI_EXPORT void TdfHumanData_setIsActivityFromBoundaryConditionsFile( TdfHumanDataInternal*,
                                                                        int,
                                                                        int );
  TAI_EXPORT int TdfHumanData_isActivityFromBoundaryConditionsFile( const TdfHumanDataInternal*,
                                                                    int );
  TAI_EXPORT void TdfHumanData_setActivityLevel( TdfHumanDataInternal*,
                                                 int,
                                                 const TdfPropertyInternal* );
  TAI_EXPORT void TdfHumanData_activityLevel( TdfHumanDataInternal*, int, TdfPropertyInternal* );
  TAI_EXPORT void TdfHumanData_setActivityType( TdfHumanDataInternal*,
                                                int,
                                                const TdfPropertyInternal* );
  TAI_EXPORT void TdfHumanData_activityType( TdfHumanDataInternal*, int, TdfPropertyInternal* );

  TAI_EXPORT void TdfHumanData_setBerkeleySetPointsFilename( TdfHumanDataInternal*,
                                                             int,
                                                             const char* );
  TAI_EXPORT const char* TdfHumanData_berkeleySetPointsFilename( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setBerkeleySegmentsFilename( TdfHumanDataInternal*,
                                                            int,
                                                            const char* );
  TAI_EXPORT const char* TdfHumanData_berkeleySegmentsFilename( const TdfHumanDataInternal*, int );
  TAI_EXPORT void TdfHumanData_setBerkeleySegmentsBuiltIn( TdfHumanDataInternal*, int );
  TAI_EXPORT int TdfHumanData_berkeleySegmentsBuiltIn( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setIsInitializeFromModel( TdfHumanDataInternal*, int, int );
  TAI_EXPORT int TdfHumanData_isInitializeFromModel( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setIsInitializeFromInitialConditionsFile( TdfHumanDataInternal*,
                                                                         int,
                                                                         int );
  TAI_EXPORT int TdfHumanData_isInitializeFromInitialConditionsFile( const TdfHumanDataInternal*,
                                                                     int );

  TAI_EXPORT void TdfHumanData_setIsInitializeFromReferenceState( TdfHumanDataInternal*, int, int );
  TAI_EXPORT int TdfHumanData_isInitializeFromReferenceState( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setThermalInitialConditionsFilename( TdfHumanDataInternal*,
                                                                    int,
                                                                    const char* );
  TAI_EXPORT const char* TdfHumanData_thermalInitialConditionsFilename( const TdfHumanDataInternal*,
                                                                        int );

  TAI_EXPORT void TdfHumanData_setBerkeleyInitialConditionsFilename( TdfHumanDataInternal*,
                                                                     int,
                                                                     const char* );
  TAI_EXPORT const char* TdfHumanData_berkeleyInitialConditionsFilename(
    const TdfHumanDataInternal*,
    int );

  TAI_EXPORT void TdfHumanData_setBerkeleyComfortEnabled( TdfHumanDataInternal*, int, int );
  TAI_EXPORT bool TdfHumanData_berkeleyComfortEnabled( TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setPartLevelBerkeleyComfortEnabled( TdfHumanDataInternal*,
                                                                   int,
                                                                   bool );
  TAI_EXPORT bool TdfHumanData_partLevelBerkeleyComfortEnabled( const TdfHumanDataInternal*, int );

  TAI_EXPORT void TdfHumanData_setInternalData( TdfHumanDataInternal*, const HumanData* );
  TAI_EXPORT const HumanData* TdfHumanData_internalData( const TdfHumanDataInternal* );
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

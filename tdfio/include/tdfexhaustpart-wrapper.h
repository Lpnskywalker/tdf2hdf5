/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_EXHAUST_PART_WRAPPER
#  define TAI_TDF_EXHAUST_PART_WRAPPER

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  public #defines,
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/

extern "C"
{
  class ExhaustStreamPartData;
  class TdfExhaustStreamPartInternal;
  class TdfPropertyInternal;

  TAI_EXPORT TdfExhaustStreamPartInternal* TdfExhaustStreamPart_Constructor();
  TAI_EXPORT void TdfExhaustStreamPart_Destructor( TdfExhaustStreamPartInternal* );
  TAI_EXPORT TdfExhaustStreamPartInternal* TdfExhaustStreamPart_CopyConstructor(
    const TdfExhaustStreamPartInternal* );
  TAI_EXPORT void TdfExhaustStreamPart_OperatorAssignment( TdfExhaustStreamPartInternal*,
                                                           const TdfExhaustStreamPartInternal* );

  TAI_EXPORT int TdfExhaustStreamPart_OperatorEquality( const TdfExhaustStreamPartInternal*,
                                                        const TdfExhaustStreamPartInternal* );
  TAI_EXPORT int TdfExhaustStreamPart_OperatorInequality( const TdfExhaustStreamPartInternal*,
                                                          const TdfExhaustStreamPartInternal* );

  TAI_EXPORT const char* TdfExhaustStreamPart_OperatorStreamInsertion(
    const TdfExhaustStreamPartInternal* );

  TAI_EXPORT int TdfExhaustStreamPart_setEngineSpeed( TdfExhaustStreamPartInternal*,
                                                      const TdfPropertyInternal* );
  TAI_EXPORT int TdfExhaustStreamPart_engineSpeed( const TdfExhaustStreamPartInternal*,
                                                   TdfPropertyInternal* );
  TAI_EXPORT int TdfExhaustStreamPart_setExhaustGasTemperature( TdfExhaustStreamPartInternal*,
                                                                const TdfPropertyInternal* );
  TAI_EXPORT int TdfExhaustStreamPart_exhaustGasTemperature( const TdfExhaustStreamPartInternal*,
                                                             TdfPropertyInternal* );
  TAI_EXPORT int TdfExhaustStreamPart_setExhaustGasMassFlow( TdfExhaustStreamPartInternal*,
                                                             const TdfPropertyInternal* );
  TAI_EXPORT int TdfExhaustStreamPart_exhaustGasMassFlow( const TdfExhaustStreamPartInternal*,
                                                          TdfPropertyInternal* );

  TAI_EXPORT void TdfExhaustStreamPart_setInternalData( TdfExhaustStreamPartInternal*,
                                                        const ExhaustStreamPartData* );
  TAI_EXPORT const ExhaustStreamPartData* TdfExhaustStreamPart_internalData(
    const TdfExhaustStreamPartInternal* );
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

#endif /* end #ifndef TAI_TDF_EXHAUST_PART_WRAPPER */
/*--------------------------------------------------------------------
  End of file
  --------------------------------------------------------------------*/

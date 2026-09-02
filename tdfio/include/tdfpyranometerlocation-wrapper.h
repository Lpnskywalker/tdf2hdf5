/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_PYRANOMETER_LOCATION_WRAPPER
#  define TAI_TDF_PYRANOMETER_LOCATION_WRAPPER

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
  class PyranometerLocation;
  class TdfPropertyInternal;
  class TdfPyranometerLocationInternal;

  TAI_EXPORT TdfPyranometerLocationInternal* TdfPyranometerLocation_Constructor();
  TAI_EXPORT void TdfPyranometerLocation_Destructor( TdfPyranometerLocationInternal* );
  TAI_EXPORT TdfPyranometerLocationInternal* TdfPyranometerLocation_CopyConstructor(
    const TdfPyranometerLocationInternal* );
  TAI_EXPORT void TdfPyranometerLocation_OperatorAssignment(
    TdfPyranometerLocationInternal*,
    const TdfPyranometerLocationInternal* );

  TAI_EXPORT int TdfPyranometerLocation_OperatorEquality( const TdfPyranometerLocationInternal*,
                                                          const TdfPyranometerLocationInternal* );
  TAI_EXPORT int TdfPyranometerLocation_OperatorInequality( const TdfPyranometerLocationInternal*,
                                                            const TdfPyranometerLocationInternal* );

  TAI_EXPORT int TdfPyranometerLocation_setDescription( TdfPyranometerLocationInternal*,
                                                        const char* );
  TAI_EXPORT int TdfPyranometerLocation_setElemID( TdfPyranometerLocationInternal*, int );
  TAI_EXPORT int TdfPyranometerLocation_setFrontFace( TdfPyranometerLocationInternal*, int );
  TAI_EXPORT int TdfPyranometerLocation_setDesiredIncomingFlux( TdfPyranometerLocationInternal*,
                                                                const TdfPropertyInternal* );

  TAI_EXPORT const char* TdfPyranometerLocation_description(
    const TdfPyranometerLocationInternal* );
  TAI_EXPORT int TdfPyranometerLocation_elemID( const TdfPyranometerLocationInternal* );
  TAI_EXPORT int TdfPyranometerLocation_frontFace( const TdfPyranometerLocationInternal* );
  TAI_EXPORT void TdfPyranometerLocation_desiredIncomingFlux( const TdfPyranometerLocationInternal*,
                                                              TdfPropertyInternal* );

  TAI_EXPORT void TdfPyranometerLocation_setInternalData( TdfPyranometerLocationInternal*,
                                                          const PyranometerLocation* );
  TAI_EXPORT const PyranometerLocation* TdfPyranometerLocation_internalData(
    const TdfPyranometerLocationInternal* );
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

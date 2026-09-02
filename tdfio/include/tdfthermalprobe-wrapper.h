/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_THERMAL_PROBE_WRAPPER
#  define TAI_TDF_THERMAL_PROBE_WRAPPER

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
  class ThermalProbe;
  class TdfThermalProbeInternal;

  TAI_EXPORT TdfThermalProbeInternal* TdfThermalProbe_Constructor();
  TAI_EXPORT void TdfThermalProbe_Destructor( TdfThermalProbeInternal* );
  TAI_EXPORT TdfThermalProbeInternal* TdfThermalProbe_CopyConstructor(
    const TdfThermalProbeInternal* );
  TAI_EXPORT void TdfThermalProbe_OperatorAssignment( TdfThermalProbeInternal*,
                                                      const TdfThermalProbeInternal* );

  TAI_EXPORT const char* TdfThermalProbe_name( const TdfThermalProbeInternal* );
  TAI_EXPORT int TdfThermalProbe_elemID( const TdfThermalProbeInternal* );
  TAI_EXPORT int TdfThermalProbe_location( const TdfThermalProbeInternal*, float*, float*, float* );
  TAI_EXPORT float TdfThermalProbe_depth( const TdfThermalProbeInternal* );

  TAI_EXPORT void TdfThermalProbe_setInternalData( TdfThermalProbeInternal*, const ThermalProbe* );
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

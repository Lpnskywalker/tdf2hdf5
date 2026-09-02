/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_BASE_WRAPPER
#  define TAI_TDF_BASE_WRAPPER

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
  TAI_EXPORT int TDF_dataTypeFromDescription( const char* );
  TAI_EXPORT const char* TDF_dataTypeDescription( int );

  TAI_EXPORT int TDF_dataLocationFromDescription( const char* );
  TAI_EXPORT const char* TDF_dataLocationDescription( int );

  TAI_EXPORT int TDF_faceFromDescription( const char* );
  TAI_EXPORT const char* TDF_faceDescription( int );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
#endif /* end #ifndef TAI_TDF_BASE_WRAPPER */
/*--------------------------------------------------------------------
  End of file - don't put any code beyond the above #endif
  --------------------------------------------------------------------*/

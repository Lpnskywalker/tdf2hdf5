/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_THERMAL_LINK_WRAPPER
#  define TAI_TDF_THERMAL_LINK_WRAPPER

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
  class ThermalLinkItem;
  class TdfThermalLinkInternal;

  TAI_EXPORT TdfThermalLinkInternal* TdfThermalLink_Constructor();
  TAI_EXPORT void TdfThermalLink_Destructor( TdfThermalLinkInternal* );
  TAI_EXPORT TdfThermalLinkInternal* TdfThermalLink_CopyConstructor(
    const TdfThermalLinkInternal* );
  TAI_EXPORT void TdfThermalLink_OperatorAssignment( TdfThermalLinkInternal*,
                                                     const TdfThermalLinkInternal* );

  TAI_EXPORT int TdfThermalLink_OperatorEquality( const TdfThermalLinkInternal*,
                                                  const TdfThermalLinkInternal* );
  TAI_EXPORT int TdfThermalLink_OperatorInequality( const TdfThermalLinkInternal*,
                                                    const TdfThermalLinkInternal* );

  TAI_EXPORT int TdfThermalLink_setFirstLinkEnd( TdfThermalLinkInternal*, int, int, int );
  TAI_EXPORT int TdfThermalLink_setSecondLinkEnd( TdfThermalLinkInternal*, int, int, int );
  TAI_EXPORT int TdfThermalLink_setLinkValue( TdfThermalLinkInternal*, int, float );
  TAI_EXPORT int TdfThermalLink_setAreaValue( TdfThermalLinkInternal*, int, float );
  TAI_EXPORT int TdfThermalLink_setPercentContactEnabled( TdfThermalLinkInternal*, int, float );

  TAI_EXPORT int TdfThermalLink_firstLinkEnd( const TdfThermalLinkInternal*, int*, int*, int* );
  TAI_EXPORT int TdfThermalLink_secondLinkEnd( const TdfThermalLinkInternal*, int*, int*, int* );
  TAI_EXPORT int TdfThermalLink_linkValue( const TdfThermalLinkInternal*, int*, float* );
  TAI_EXPORT int TdfThermalLink_areaValue( const TdfThermalLinkInternal*, int*, float* );
  TAI_EXPORT int TdfThermalLink_percentContactEnabled( const TdfThermalLinkInternal*,
                                                       int*,
                                                       float* );

  TAI_EXPORT void TdfThermalLink_setOffsetDistance( TdfThermalLinkInternal*, float );
  TAI_EXPORT float TdfThermalLink_offsetDistance( const TdfThermalLinkInternal* );

  // Deprecated functions
  TAI_EXPORT int TdfThermalLink_setFirstElement( TdfThermalLinkInternal*, int, int );
  TAI_EXPORT int TdfThermalLink_setSecondElement( TdfThermalLinkInternal*, int, int );
  TAI_EXPORT int TdfThermalLink_firstElement( const TdfThermalLinkInternal*, int*, int* );
  TAI_EXPORT int TdfThermalLink_secondElement( const TdfThermalLinkInternal*, int*, int* );
  // End deprecated functions

  TAI_EXPORT void TdfThermalLink_setInternalData( TdfThermalLinkInternal*, const ThermalLinkItem* );
  TAI_EXPORT const ThermalLinkItem* TdfThermalLink_internalData( const TdfThermalLinkInternal* );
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

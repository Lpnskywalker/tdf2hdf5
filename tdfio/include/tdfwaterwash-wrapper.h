/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_WATER_WASH_WRAPPER
#  define TAI_TDF_WATER_WASH_WRAPPER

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
  class TdfAdvectionLinkInternal;
  class TdfWaterWashInternal;
  class WaterWashData;


  TAI_EXPORT TdfWaterWashInternal* TdfWaterWash_Constructor();
  TAI_EXPORT void TdfWaterWash_Destructor( TdfWaterWashInternal* );
  TAI_EXPORT TdfWaterWashInternal* TdfWaterWash_CopyConstructor( const TdfWaterWashInternal* );
  TAI_EXPORT void TdfWaterWash_OperatorAssignment( TdfWaterWashInternal*,
                                                   const TdfWaterWashInternal* );

  TAI_EXPORT int TdfWaterWash_OperatorEquality( const TdfWaterWashInternal*,
                                                const TdfWaterWashInternal* );
  TAI_EXPORT int TdfWaterWash_OperatorInequality( const TdfWaterWashInternal*,
                                                  const TdfWaterWashInternal* );

  TAI_EXPORT int TdfWaterWash_setFlowWidth( TdfWaterWashInternal*, float );
  TAI_EXPORT int TdfWaterWash_setMaterial( TdfWaterWashInternal*, int, int );
  TAI_EXPORT int TdfWaterWash_setSurfaceCondition( TdfWaterWashInternal*, int );
  TAI_EXPORT int TdfWaterWash_setPaint( TdfWaterWashInternal*, int );
  TAI_EXPORT int TdfWaterWash_setInitialTemperature( TdfWaterWashInternal*, int, float );
  TAI_EXPORT int TdfWaterWash_setImposedHeat( TdfWaterWashInternal*, float );
  TAI_EXPORT int TdfWaterWash_setImposedHeat1( TdfWaterWashInternal*, int );

  TAI_EXPORT int TdfWaterWash_addAdvectionLink( TdfWaterWashInternal*,
                                                const TdfAdvectionLinkInternal* );
  TAI_EXPORT int TdfWaterWash_removeAdvectionLink( TdfWaterWashInternal*, int );
  TAI_EXPORT int TdfWaterWash_changeAdvectionLink( TdfWaterWashInternal*,
                                                   int,
                                                   const TdfAdvectionLinkInternal* );

  TAI_EXPORT int TdfWaterWash_flowWidth( const TdfWaterWashInternal*, float* );
  TAI_EXPORT int TdfWaterWash_material( const TdfWaterWashInternal*, int*, int* );
  TAI_EXPORT int TdfWaterWash_paintUsed( const TdfWaterWashInternal* );
  TAI_EXPORT int TdfWaterWash_surfaceCondition( const TdfWaterWashInternal*, int* );
  TAI_EXPORT int TdfWaterWash_paint( const TdfWaterWashInternal*, int* );
  TAI_EXPORT int TdfWaterWash_bypassSteadyState( const TdfWaterWashInternal* );
  TAI_EXPORT int TdfWaterWash_initialTemperature( const TdfWaterWashInternal*, float* );
  TAI_EXPORT int TdfWaterWash_imposedHeatCurveUsed( const TdfWaterWashInternal* );
  TAI_EXPORT int TdfWaterWash_imposedHeatValue( const TdfWaterWashInternal*, float* );
  TAI_EXPORT int TdfWaterWash_imposedHeatCurve( const TdfWaterWashInternal*, int* );

  TAI_EXPORT int TdfWaterWash_advectionLinkCount( const TdfWaterWashInternal* );
  TAI_EXPORT int TdfWaterWash_advectionLink( const TdfWaterWashInternal*,
                                             int,
                                             TdfAdvectionLinkInternal* );

  TAI_EXPORT void TdfWaterWash_setInternalData( TdfWaterWashInternal*, const WaterWashData* );
  TAI_EXPORT const WaterWashData* TdfWaterWash_internalData( const TdfWaterWashInternal* );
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

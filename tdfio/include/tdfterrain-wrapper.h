/*!
 *  \file  tdfterrain-wrapper.h
 *  \brief Definition of TdfTerrain wrapper.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_TERRAIN_WRAPPER
#  define TAI_TDF_TERRAIN_WRAPPER

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public #defines,
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/

extern "C"
{

  class TdfTerrainInternal;
  TAI_EXPORT TdfTerrainInternal* TdfTerrain_Constructor();
  TAI_EXPORT TdfTerrainInternal* TdfTerrain_CopyConstructor( const TdfTerrainInternal* );
  TAI_EXPORT void TdfTerrain_Destructor( TdfTerrainInternal* );
  TAI_EXPORT void TdfTerrain_OperatorAssignment( TdfTerrainInternal*, const TdfTerrainInternal* );

  TAI_EXPORT int TdfTerrain_setType( TdfTerrainInternal*, int );
  TAI_EXPORT int TdfTerrain_setSubType( TdfTerrainInternal*, int );
  TAI_EXPORT int TdfTerrain_setAbsorptivityModeled( TdfTerrainInternal*, int );
  TAI_EXPORT int TdfTerrain_setAbsorptivity( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setSurfaceMoisture( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setBulkMoisture( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setDepth( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setWaterClearness( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setSnowCondition( TdfTerrainInternal*, int );
  TAI_EXPORT int TdfTerrain_setSnowMeltTime( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setFoliageGrowthFactor( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setFoliageCoverFactor( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setConcreteColor( TdfTerrainInternal*, int );
  TAI_EXPORT int TdfTerrain_setAsphaltCondition( TdfTerrainInternal*, int );
  TAI_EXPORT int TdfTerrain_setConcreteAsphaltWetness( TdfTerrainInternal*, int );
  TAI_EXPORT int TdfTerrain_setCoreTemperature( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setQuartzFraction( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setDewMass( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setSurfaceCondition( TdfTerrainInternal*, int );
  TAI_EXPORT int TdfTerrain_setPaint( TdfTerrainInternal*, int );
  TAI_EXPORT int TdfTerrain_setTemperatureValue( TdfTerrainInternal*, float );
  TAI_EXPORT int TdfTerrain_setTemperatureCurve( TdfTerrainInternal*, int );

  TAI_EXPORT int TdfTerrain_type( const TdfTerrainInternal* );
  TAI_EXPORT const char* TdfTerrain_name( const TdfTerrainInternal*, int );
  TAI_EXPORT int TdfTerrain_subType( const TdfTerrainInternal* );
  TAI_EXPORT int TdfTerrain_absorptivityModeled( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_absorptivity( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_surfaceMoisture( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_bulkMoisture( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_depth( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_waterClearness( const TdfTerrainInternal* );
  TAI_EXPORT int TdfTerrain_snowCondition( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_snowMeltTime( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_foliageGrowthFactor( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_foliageCoverFactor( const TdfTerrainInternal* );
  TAI_EXPORT int TdfTerrain_concreteColor( const TdfTerrainInternal* );
  TAI_EXPORT int TdfTerrain_asphaltCondition( const TdfTerrainInternal* );
  TAI_EXPORT int TdfTerrain_concreteAsphaltWetness( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_coreTemperature( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_quartzFraction( const TdfTerrainInternal* );
  TAI_EXPORT float TdfTerrain_dewMass( const TdfTerrainInternal* );

  TAI_EXPORT int TdfTerrain_paintUsed( const TdfTerrainInternal* );
  TAI_EXPORT int TdfTerrain_surfaceCondition( const TdfTerrainInternal*, int* );
  TAI_EXPORT int TdfTerrain_paint( const TdfTerrainInternal*, int* );

  TAI_EXPORT int TdfTerrain_temperatureCurveUsed( const TdfTerrainInternal* );
  TAI_EXPORT int TdfTerrain_temperatureValue( const TdfTerrainInternal*, float* );
  TAI_EXPORT int TdfTerrain_temperatureCurve( const TdfTerrainInternal*, int* );

}  // End extern "C"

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

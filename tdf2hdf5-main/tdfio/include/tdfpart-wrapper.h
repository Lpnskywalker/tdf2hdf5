/*--------------------------------------------------------------------
  Copyright TdfPart_(C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_PART_WRAPPER_H
#  define TAI_TDF_PART_WRAPPER_H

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

  class TdfAdvectionLinkInternal;
  class TdfCoordinateSystemInternal;
  class TdfEnginePartInternal;
  class TdfExhaustStreamPartInternal;
  class TdfLibraryConvectionInternal;
  class TdfPartInternal;
  class TdfPropertyInternal;
  class TdfStreamInternal;
  class TdfSolarSpectrumInternal;
  class TdfTerrainBaseInternal;
  class TdfWaterWashInternal;

  class AdvectionData;
  class CombinedTerrainData;
  class EnginePartData;
  class ExhaustStreamPartData;
  class FluidPartData;
  class FluidStreamPartData;
  class InterpPartData;
  class SolarLampPartData;
  class WaterWashData;
  class PartStruct;

  TAI_EXPORT TdfPartInternal* TdfPart_Constructor();
  TAI_EXPORT TdfPartInternal* TdfPart_CopyConstructor( const TdfPartInternal* );
  TAI_EXPORT void TdfPart_Destructor( TdfPartInternal* );
  TAI_EXPORT void TdfPart_OperatorAssignment( TdfPartInternal*, const TdfPartInternal* );

  TAI_EXPORT int TdfPart_setName( TdfPartInternal*, const char* );
  TAI_EXPORT int TdfPart_setType( TdfPartInternal*, int );

  TAI_EXPORT int TdfPart_setNumberOfLayers( TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_insertLayer( TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_duplicateLayer( TdfPartInternal*, int, int );
  TAI_EXPORT int TdfPart_copyLayer( TdfPartInternal*, int, int );
  TAI_EXPORT int TdfPart_copyLayer1( TdfPartInternal*, int, const TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_removeLayer( TdfPartInternal*, int );

  TAI_EXPORT int TdfPart_setRadialGeomType( TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_setOuterRadius( TdfPartInternal*, float );
  TAI_EXPORT int TdfPart_setSolidCenter( TdfPartInternal*, int );

  TAI_EXPORT int TdfPart_setMaterial( TdfPartInternal*, int, int );
  TAI_EXPORT int TdfPart_setMaterial1( TdfPartInternal*, int, int, int );
  TAI_EXPORT int TdfPart_setMaterialPrincipalDirection( TdfPartInternal*, float );
  TAI_EXPORT int TdfPart_setMaterialRelativeOffset( TdfPartInternal*, float );
  TAI_EXPORT int TdfPart_setMaterialRelativeOffset1( TdfPartInternal*, float, int );
  TAI_EXPORT int TdfPart_setThickness( TdfPartInternal*, float );
  TAI_EXPORT int TdfPart_setThickness1( TdfPartInternal*, float, int );
  TAI_EXPORT int TdfPart_setTransparent( TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_setSurfaceCondition( TdfPartInternal*, int, int );
  TAI_EXPORT int TdfPart_setMiddleLayerSurfaceCondition( TdfPartInternal*, int, int, int );
  TAI_EXPORT int TdfPart_setPaint( TdfPartInternal*, int, int );
  TAI_EXPORT int TdfPart_setSurfacePrincipalDirection( TdfPartInternal*, float, int );
  TAI_EXPORT int TdfPart_setTextureMap( TdfPartInternal*, int );

  TAI_EXPORT int TdfPart_setGeometrylessVolume( TdfPartInternal*, float );
  TAI_EXPORT int TdfPart_setGeometrylessMass( TdfPartInternal*, float );
  TAI_EXPORT int TdfPart_setGeometrylessArea( TdfPartInternal*, float );

  TAI_EXPORT int TdfPart_setPatchParameters( TdfPartInternal*, int, int, float, float );

  TAI_EXPORT int TdfPart_setLayerType( TdfPartInternal*, int, int );
  TAI_EXPORT int TdfPart_setMiddleLayerType( TdfPartInternal*, int, int );
  TAI_EXPORT int TdfPart_setUseMiddleLayerFillerMaterial( TdfPartInternal*, int, int );
  TAI_EXPORT int TdfPart_setPercentContactArea( TdfPartInternal*, float, int );

  TAI_EXPORT int TdfPart_setIncomingTotalSolar( TdfPartInternal*, const TdfPropertyInternal*, int );
  TAI_EXPORT int TdfPart_setMeanRadiantTemperature( TdfPartInternal*,
                                                    const TdfPropertyInternal*,
                                                    int );

  TAI_EXPORT int TdfPart_setAssignedTemperature( TdfPartInternal*,
                                                 const TdfPropertyInternal*,
                                                 int );

  TAI_EXPORT int TdfPart_setInitialTemperature( TdfPartInternal*, int, float, int );

  TAI_EXPORT int TdfPart_setMiddleLayerInitialTemperature( TdfPartInternal*, float, int, int );
  TAI_EXPORT int TdfPart_setImposedHeat( TdfPartInternal*, const TdfPropertyInternal*, int );
  TAI_EXPORT int TdfPart_setMiddleLayerImposedHeat( TdfPartInternal*,
                                                    const TdfPropertyInternal*,
                                                    int,
                                                    int );

  TAI_EXPORT int TdfPart_setInternalImposedHeat( TdfPartInternal*, const TdfPropertyInternal* );

  TAI_EXPORT int TdfPart_setMinimumDesignTemperature( TdfPartInternal*,
                                                      const TdfPropertyInternal*,
                                                      int );
  TAI_EXPORT int TdfPart_setMaximumDesignTemperature( TdfPartInternal*,
                                                      const TdfPropertyInternal*,
                                                      int );

  TAI_EXPORT int TdfPart_setLayerInitialWaterContent( TdfPartInternal*, float, int );
  TAI_EXPORT int TdfPart_setSoilRoughnessHeight( TdfPartInternal*, float );
  TAI_EXPORT int TdfPart_setSoilMinimumPrecipitationForRunoff( TdfPartInternal*, float );

  TAI_EXPORT int TdfPart_setConvectionType( TdfPartInternal*, int, int );

  TAI_EXPORT int TdfPart_setEvaporationEnabled( TdfPartInternal*, int, int );

  TAI_EXPORT int TdfPart_setRelativeHumidity( TdfPartInternal*, const TdfPropertyInternal*, int );

  TAI_EXPORT int TdfPart_setHcoefficient( TdfPartInternal*, const TdfPropertyInternal*, int );

  TAI_EXPORT int TdfPart_setFluidTemperature( TdfPartInternal*, const TdfPropertyInternal*, int );

  TAI_EXPORT int TdfPart_setLibraryConvection( TdfPartInternal*,
                                               const TdfLibraryConvectionInternal*,
                                               int );

  TAI_EXPORT int TdfPart_setWindConvectionAreaMultiplier( TdfPartInternal*, float, int );

  TAI_EXPORT int TdfPart_enableBacksideRadiationExchange( TdfPartInternal*, int );

  TAI_EXPORT int TdfPart_setTerrain( TdfPartInternal*, const TdfTerrainBaseInternal* );
  TAI_EXPORT int TdfPart_setEngine( TdfPartInternal*, const TdfEnginePartInternal* );
  TAI_EXPORT int TdfPart_setExhaustStream( TdfPartInternal*, const TdfExhaustStreamPartInternal* );

  TAI_EXPORT int TdfPart_addInterpElement( TdfPartInternal*, int, float );
  TAI_EXPORT int TdfPart_addInterpElement1( TdfPartInternal*, int, int );
  TAI_EXPORT int TdfPart_clearInterpElements( TdfPartInternal* );

  TAI_EXPORT int TdfPart_addAdvectionLink( TdfPartInternal*, const TdfAdvectionLinkInternal* );
  TAI_EXPORT int TdfPart_removeAdvectionLink( TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_changeAdvectionLink( TdfPartInternal*,
                                              int,
                                              const TdfAdvectionLinkInternal* );

  TAI_EXPORT int TdfPart_setWaterWashEnabled( TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_setWaterWashData( TdfPartInternal*, const TdfWaterWashInternal* );

  TAI_EXPORT int TdfPart_setStreamData( TdfPartInternal*, const TdfStreamInternal* );

  TAI_EXPORT int TdfPart_setFluidPositionDefined( TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_setFluidPosition( TdfPartInternal*, float, float, float );

  TAI_EXPORT int TdfPart_setSolarLampRadiance( TdfPartInternal*, const TdfPropertyInternal* );
  TAI_EXPORT int TdfPart_setSolarLampCoordinateSystem( TdfPartInternal*,
                                                       const TdfCoordinateSystemInternal* );
  TAI_EXPORT int TdfPart_setSolarLampSpectrum( TdfPartInternal*, const TdfSolarSpectrumInternal* );
  TAI_EXPORT int TdfPart_setContactResistance( TdfPartInternal*, float );

  TAI_EXPORT const char* TdfPart_name( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_assigned( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_type( const TdfPartInternal* );

  TAI_EXPORT int TdfPart_numberOfLayers( const TdfPartInternal*, int* );
  TAI_EXPORT int TdfPart_isValidLayerIndex( const TdfPartInternal*, int );

  TAI_EXPORT int TdfPart_radialGeomType( TdfPartInternal* );
  TAI_EXPORT int TdfPart_outerRadius( TdfPartInternal*, float* );
  TAI_EXPORT int TdfPart_isSolidCenter( TdfPartInternal* );

  TAI_EXPORT int TdfPart_material( const TdfPartInternal*, int*, int* );
  TAI_EXPORT int TdfPart_material1( const TdfPartInternal*, int*, int*, int );
  TAI_EXPORT int TdfPart_materialPrincipalDirection( const TdfPartInternal*, float* );
  TAI_EXPORT int TdfPart_materialRelativeOffset( const TdfPartInternal*, float* );
  TAI_EXPORT int TdfPart_materialRelativeOffset1( const TdfPartInternal*, float*, int );
  TAI_EXPORT int TdfPart_thickness( const TdfPartInternal*, float* );
  TAI_EXPORT int TdfPart_thickness1( const TdfPartInternal*, float*, int );
  TAI_EXPORT int TdfPart_isTransparent( const TdfPartInternal*, int* );

  TAI_EXPORT int TdfPart_paintUsed( const TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_textureMapUsed( const TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_surfaceCondition( const TdfPartInternal*, int*, int );
  TAI_EXPORT int TdfPart_middleLayerSurfaceCondition( const TdfPartInternal*, int*, int, int );
  TAI_EXPORT int TdfPart_paint( const TdfPartInternal*, int*, int );
  TAI_EXPORT int TdfPart_surfacePrincipalDirection( const TdfPartInternal*, float*, int );

  TAI_EXPORT int TdfPart_geometrylessUsesMass( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_geometrylessVolume( const TdfPartInternal*, float* );
  TAI_EXPORT int TdfPart_geometrylessMass( const TdfPartInternal*, float* );
  TAI_EXPORT int TdfPart_geometrylessArea( const TdfPartInternal*, float* );

  TAI_EXPORT int TdfPart_patchParameters( const TdfPartInternal*, int*, int*, float*, float* );

  TAI_EXPORT int TdfPart_layerType( const TdfPartInternal*, int*, int );
  TAI_EXPORT int TdfPart_middleLayerType( const TdfPartInternal*, int*, int );
  TAI_EXPORT int TdfPart_useMiddleLayerFillerMaterial( const TdfPartInternal*, int*, int );
  TAI_EXPORT int TdfPart_percentContactArea( const TdfPartInternal*, float*, int );

  TAI_EXPORT int TdfPart_incomingTotalSolar( const TdfPartInternal*, TdfPropertyInternal*, int );
  TAI_EXPORT int TdfPart_meanRadiantTemperature( const TdfPartInternal*,
                                                 TdfPropertyInternal*,
                                                 int );

  TAI_EXPORT int TdfPart_assignedTemperature( const TdfPartInternal*, TdfPropertyInternal*, int );

  TAI_EXPORT int TdfPart_bypassSteadyState( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_initialTemperature( const TdfPartInternal*, float*, int );
  TAI_EXPORT int TdfPart_middleLayerInitialTemperature( const TdfPartInternal*, float*, int, int );

  TAI_EXPORT int TdfPart_layerInitialWaterContent( const TdfPartInternal*, float*, int );
  TAI_EXPORT int TdfPart_soilRoughnessHeight( const TdfPartInternal*, float* );
  TAI_EXPORT int TdfPart_soilMinimumPrecipitationForRunoff( const TdfPartInternal*, float* );

  TAI_EXPORT int TdfPart_imposedHeat( const TdfPartInternal*, TdfPropertyInternal*, int );

  TAI_EXPORT int TdfPart_middleLayerImposedHeat( const TdfPartInternal*,
                                                 TdfPropertyInternal*,
                                                 int,
                                                 int );

  TAI_EXPORT int TdfPart_internalImposedHeat( const TdfPartInternal*, TdfPropertyInternal* );

  TAI_EXPORT int TdfPart_minimumDesignTemperature( const TdfPartInternal*,
                                                   TdfPropertyInternal*,
                                                   int );
  TAI_EXPORT int TdfPart_maximumDesignTemperature( const TdfPartInternal*,
                                                   TdfPropertyInternal*,
                                                   int );

  TAI_EXPORT int TdfPart_convectionType( const TdfPartInternal*, int*, int );

  TAI_EXPORT int TdfPart_evaporationEnabled( const TdfPartInternal*, int*, int );

  TAI_EXPORT int TdfPart_relativeHumidity( const TdfPartInternal*, TdfPropertyInternal*, int );

  TAI_EXPORT int TdfPart_hCoefficient( const TdfPartInternal*, TdfPropertyInternal*, int );

  TAI_EXPORT int TdfPart_fluidTemperature( const TdfPartInternal*, TdfPropertyInternal*, int );

  TAI_EXPORT int TdfPart_libraryConvection( const TdfPartInternal*,
                                            TdfLibraryConvectionInternal*,
                                            int );

  TAI_EXPORT int TdfPart_windConvectionAreaMultiplier( const TdfPartInternal*, float*, int );

  TAI_EXPORT int TdfPart_backsideRadiationExchangeEnabled( const TdfPartInternal* );

  TAI_EXPORT int TdfPart_terrain( const TdfPartInternal*, TdfTerrainBaseInternal* );
  TAI_EXPORT int TdfPart_engine( const TdfPartInternal*, TdfEnginePartInternal* );
  TAI_EXPORT int TdfPart_exhaustStream( const TdfPartInternal*, TdfExhaustStreamPartInternal* );

  TAI_EXPORT int TdfPart_interpElementCount( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_interpElementID( const TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_validInterpElementID( const TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_interpTemperatureCurveUsed( const TdfPartInternal*, int );
  TAI_EXPORT int TdfPart_interpElementTemperatureValue( const TdfPartInternal*, int, float* );
  TAI_EXPORT int TdfPart_interpElementTemperatureCurve( const TdfPartInternal*, int, int* );

  TAI_EXPORT int TdfPart_advectionLinkCount( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_advectionLink( const TdfPartInternal*, int, TdfAdvectionLinkInternal* );

  TAI_EXPORT int TdfPart_waterWashAvailable( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_waterWashEnabled( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_waterWashData( const TdfPartInternal*, TdfWaterWashInternal* );

  TAI_EXPORT int TdfPart_streamData( const TdfPartInternal*, TdfStreamInternal* );

  TAI_EXPORT int TdfPart_fluidPositionDefined( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_fluidPosition( const TdfPartInternal*, float*, float*, float* );

  TAI_EXPORT int TdfPart_solarLampRadiance( const TdfPartInternal*, TdfPropertyInternal* );
  TAI_EXPORT int TdfPart_solarLampCoordinateSystem( const TdfPartInternal*,
                                                    TdfCoordinateSystemInternal* );
  TAI_EXPORT int TdfPart_solarLampSpectrum( const TdfPartInternal*, TdfSolarSpectrumInternal* );
  TAI_EXPORT int TdfPart_contactResistance( const TdfPartInternal*, float* );

  TAI_EXPORT int TdfPart_typeFromDescription( const char* );
  TAI_EXPORT const char* TdfPart_typeDescription( int );

  TAI_EXPORT int TdfPart_middleLayerTypeFromDescription( const char* );
  TAI_EXPORT const char* TdfPart_middleLayerTypeDescription( int );

  TAI_EXPORT int TdfPart_convectionTypeFromDescription( const char* );
  TAI_EXPORT const char* TdfPart_convectionTypeDescription( int );

  TAI_EXPORT int TdfPart_containsShellElements( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_containsVolumeElements( const TdfPartInternal* );
  TAI_EXPORT int TdfPart_containsSurfaceElements( const TdfPartInternal* );

  TAI_EXPORT void TdfPart_setInternalData( TdfPartInternal*,
                                           const PartStruct*,
                                           const CombinedTerrainData*,
                                           const InterpPartData*,
                                           const AdvectionData*,
                                           const EnginePartData*,
                                           const WaterWashData*,
                                           const FluidStreamPartData*,
                                           const FluidPartData*,
                                           const SolarLampPartData*,
                                           const ExhaustStreamPartData* );

  TAI_EXPORT void TdfPart_internalData( const TdfPartInternal*,
                                        PartStruct*,
                                        CombinedTerrainData*,
                                        InterpPartData*,
                                        AdvectionData*,
                                        EnginePartData*,
                                        WaterWashData*,
                                        FluidStreamPartData*,
                                        FluidPartData*,
                                        SolarLampPartData*,
                                        ExhaustStreamPartData* );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
#endif /* end #ifndef TAI_TDF_PART_WRAPPER_H */
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDFIO_WRAPPER_H
#  define TAI_TDFIO_WRAPPER_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"

/*--------------------------------------------------------------------
  public #defines,
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
extern "C"
{

  class TdfAssemblyInternal;
  class TdfBatteryDataInternal;
  class TdfConvectionRecordInternal;
  class TdfCurveInternal;
  class TdfDieselEngineInternal;
  class TdfEnvironmentInternal;
  class TdfIoData;
  class TdfIOPrivate;
  class TdfElementInternal;
  class TdfExternalRoutineInternal;
  class TdfHumanDataInternal;
  class TdfMaterialInternal;
  class TdfPaintInternal;
  class TdfPartInternal;
  class TdfPatchParamInternal;
  class TdfPropertyInternal;
  class TdfPyranometerLocationInternal;
  class TdfScenarioInternal;
  class TdfSigSolutionParamInternal;
  class TdfSolutionParametersInternal;
  class TdfSurfaceConditionInternal;
  class TdfTextureMaterialInternal;
  class TdfThermalLinkInternal;
  class TdfThermalProbeInternal;
  class TdfTransmissionInternal;
  class TdfWindModelInternal;
  class TdfIOInternalInternal;

  TAI_EXPORT TdfIOPrivate* TdfIO_Constructor();
  TAI_EXPORT TdfIOPrivate* TdfIO_Constructor1( const char*, const char* );
  TAI_EXPORT TdfIOPrivate* TdfIO_Constructor2( int, const char* );
  TAI_EXPORT void TdfIO_Destructor( TdfIOPrivate* );

  TAI_EXPORT int TdfIO_readFile( TdfIOPrivate*, const char* );
  TAI_EXPORT int TdfIO_writeFile( TdfIOPrivate*, const char* );
  TAI_EXPORT int TdfIO_archiveFile( TdfIOPrivate*, const char*, int );

  TAI_EXPORT int TdfIO_isLockEngaged( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_isLockDisengaged( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_unlockPassword( TdfIOPrivate*, const char* );
  TAI_EXPORT int TdfIO_setPassword( TdfIOPrivate*, const char* );

  TAI_EXPORT int TdfIO_version( int*, int*, char*, int );

  TAI_EXPORT int TdfIO_modelVersion( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_modelVersion1( const char* );
  TAI_EXPORT int TdfIO_modelVersion2( const TdfIOPrivate*, int*, int*, char*, int );
  TAI_EXPORT int TdfIO_modelVersion3( const char*, int*, int*, char*, int );

  TAI_EXPORT int TdfIO_modelContainsFeaturesUnsupportedByDistributedSolver( TdfIOPrivate*,
                                                                            char*,
                                                                            int );


  // Vertex Data
  TAI_EXPORT int TdfIO_addVertex( TdfIOPrivate*, int, const float* );
  TAI_EXPORT int TdfIO_addVertex1( TdfIOPrivate*, int, float, float, float );
  TAI_EXPORT int TdfIO_vertex( const TdfIOPrivate*, int, float*, float*, float* );
  TAI_EXPORT int TdfIO_changeVertex( TdfIOPrivate*, int, float, float, float );
  TAI_EXPORT int TdfIO_vertexID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validVertexID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailableVertexID( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_numberOfVertices( const TdfIOPrivate* );

  // Element Data
  TAI_EXPORT int TdfIO_addElement( TdfIOPrivate*, int, int, int, const int*, int );
  TAI_EXPORT int TdfIO_addElement1( TdfIOPrivate*, int, int, int, int, int );
  TAI_EXPORT int TdfIO_addElement2( TdfIOPrivate*, int, int, int, int, int, int );
  TAI_EXPORT int TdfIO_addElement3( TdfIOPrivate*, int, const TdfElementInternal* );
  TAI_EXPORT int TdfIO_changeElement( TdfIOPrivate*, int, const TdfElementInternal* );
  TAI_EXPORT void TdfIO_elementChangesComplete( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_element( const TdfIOPrivate*, int, TdfElementInternal* );
  TAI_EXPORT int TdfIO_numberOfElements( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_numberOfShellElements( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_numberOfVolumeElements( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_validElementID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailableElementID( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_elementID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_elementHasBackSide( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_elementPartID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_elementUTMposition( const TdfIOPrivate*, int, double*, double* );

  // Vertex Normal Data
  TAI_EXPORT int TdfIO_addVertexNormal( TdfIOPrivate*, int, float, float, float );
  TAI_EXPORT int TdfIO_changeVertexNormal( TdfIOPrivate*, int, float, float, float );
  TAI_EXPORT int TdfIO_vertexNormal( const TdfIOPrivate*, int, float*, float*, float* );
  TAI_EXPORT int TdfIO_vertexNormalID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validVertexNormalID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailableVertexNormalID( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_numberOfVertexNormals( const TdfIOPrivate* );

  // Vertex UVW Data
  TAI_EXPORT int TdfIO_addUvwCoordinate( TdfIOPrivate*, int, float, float, float );
  TAI_EXPORT int TdfIO_changeUvwCoordinate( TdfIOPrivate*, int, float, float, float );
  TAI_EXPORT int TdfIO_uvwCoordinate( const TdfIOPrivate*, int, float*, float*, float* );
  TAI_EXPORT int TdfIO_uvwCoordinateID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validUvwCoordinateID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailableUvwCoordinateID( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_numberOfUvwCoordinates( const TdfIOPrivate* );

  // Retrieve view factor with ground and sky
  TAI_EXPORT int TdfIO_readViewFactors( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_clearViewFactors( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_skyViewFactor( const TdfIOPrivate*, int, float*, int );
  TAI_EXPORT int TdfIO_groundViewFactor( const TdfIOPrivate*, int, float*, int );
  TAI_EXPORT int TdfIO_patchSkyViewFactor( const TdfIOPrivate*, int, float*, int );
  TAI_EXPORT int TdfIO_patchGroundViewFactor( const TdfIOPrivate*, int, float*, int );

  // Patch Data
  TAI_EXPORT int TdfIO_numberOfPatches( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_validPatchID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_patchID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_patchHasBackSide( const TdfIOPrivate*, int );
  TAI_EXPORT float TdfIO_patchArea( const TdfIOPrivate*, int );

  // Retrieves geometry min & max and dimensions
  TAI_EXPORT int
  TdfIO_modelExtents( const TdfIOPrivate*, float*, float*, float*, float*, float*, float* );
  TAI_EXPORT int TdfIO_modelDimensions( const TdfIOPrivate*, float*, float*, float* );
  TAI_EXPORT int TdfIO_scaleModel( TdfIOPrivate*, float, float, float );

  TAI_EXPORT int
  TdfIO_partExtents( const TdfIOPrivate*, int, float*, float*, float*, float*, float*, float* );
  TAI_EXPORT int TdfIO_partDimensions( const TdfIOPrivate*, int, float*, float*, float* );

  // Part Data
  TAI_EXPORT int TdfIO_addPart( TdfIOPrivate*, int, const char* );
  TAI_EXPORT int TdfIO_addPart1( TdfIOPrivate*, int, const TdfPartInternal* );
  TAI_EXPORT int TdfIO_changePart( TdfIOPrivate*, int, const TdfPartInternal* );
  TAI_EXPORT int TdfIO_changePartID( TdfIOPrivate*, int, int );
  TAI_EXPORT int TdfIO_part( const TdfIOPrivate*, int, TdfPartInternal* );

  TAI_EXPORT int TdfIO_fluidStreamNodeCount( const TdfIOPrivate*, int, int* );
  TAI_EXPORT int TdfIO_fluidStreamNodeLocation( const TdfIOPrivate*,
                                                int,
                                                int,
                                                float*,
                                                float*,
                                                float* );
  TAI_EXPORT int TdfIO_exhaustStreamNodeCount( const TdfIOPrivate*, int, int* );
  TAI_EXPORT int TdfIO_exhaustStreamNodeLocation( const TdfIOPrivate*,
                                                  int,
                                                  int,
                                                  float*,
                                                  float*,
                                                  float* );

  TAI_EXPORT int TdfIO_numberOfParts( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_validPartID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailablePartID( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_partID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_partHasGeometry( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_partNumberOfElements( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_partIsFluidStream( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_partIsExhaustStream( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_removeParts( TdfIOPrivate*, const int*, int );

  // Assembly data
  TAI_EXPORT int TdfIO_addAssembly( TdfIOPrivate*, int, const TdfAssemblyInternal* );
  TAI_EXPORT int TdfIO_changeAssembly( TdfIOPrivate*, int, const TdfAssemblyInternal* );
  TAI_EXPORT int TdfIO_assembly( const TdfIOPrivate*, int, TdfAssemblyInternal* );
  TAI_EXPORT int TdfIO_numberOfAssemblies( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_assemblyID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validAssemblyID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailableAssemblyID( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_findAssembly( const TdfIOPrivate*, const char*, int );

  TAI_EXPORT int TdfIO_numberOfElementsInAssembly( const TdfIOPrivate*, int, int* );
  TAI_EXPORT int TdfIO_isElementInAssembly( const TdfIOPrivate*, int, int );

  TAI_EXPORT int TdfIO_paintAllAssemblies( TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_paintAssembly( TdfIOPrivate*, int, int );
  TAI_EXPORT int TdfIO_primaryPaint( const TdfIOPrivate*, int*, int );
  TAI_EXPORT int TdfIO_primaryPaint1( const TdfIOPrivate*, int, int* );

  // Translation, etc.
  TAI_EXPORT int TdfIO_translatePart( TdfIOPrivate*, int, float, float, float );
  TAI_EXPORT int TdfIO_translateAssembly( TdfIOPrivate*, int, float, float, float );
  TAI_EXPORT int TdfIO_scalePart( TdfIOPrivate*, int, float, float, float, float, float, float );
  TAI_EXPORT int
  TdfIO_scaleAssembly( TdfIOPrivate*, int, float, float, float, float, float, float );
  TAI_EXPORT int TdfIO_rotatePart( TdfIOPrivate*, int, float, int, float, float, float );
  TAI_EXPORT int
  TdfIO_rotatePart1( TdfIOPrivate*, int, float, float, float, float, float, float, float );
  TAI_EXPORT int TdfIO_rotateAssembly( TdfIOPrivate*, int, float, int, float, float, float );
  TAI_EXPORT int
  TdfIO_rotateAssembly1( TdfIOPrivate*, int, float, float, float, float, float, float, float );

  // Curve Data
  TAI_EXPORT int TdfIO_addCurve( TdfIOPrivate*, int, int, const TdfCurveInternal* );
  TAI_EXPORT int TdfIO_changeCurve( TdfIOPrivate*, int, int, const TdfCurveInternal* );
  TAI_EXPORT int TdfIO_curve( const TdfIOPrivate*, int, int, TdfCurveInternal* );
  TAI_EXPORT int TdfIO_curve1( const TdfIOPrivate*, const char*, int, TdfCurveInternal* );
  TAI_EXPORT int TdfIO_numberOfCurves( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_numberOfCurves1( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_curveID( const TdfIOPrivate*, int, int );
  TAI_EXPORT int TdfIO_validCurveID( const TdfIOPrivate*, int, int );
  TAI_EXPORT int TdfIO_nextAvailableCurveID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_importCurves( TdfIOPrivate*, const char*, int );

  TAI_EXPORT int TdfIO_importMaterialSurfaceData( TdfIOPrivate*, const char* );
  TAI_EXPORT int TdfIO_importMaterialSurfaceData1( TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_importMaterialSurfaceCSV( TdfIOPrivate*, const char*, int );
  TAI_EXPORT int TdfIO_saveMaterialDatabase( TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_saveMaterialDatabase1( TdfIOPrivate*, const char* );

  // Material Data
  TAI_EXPORT int TdfIO_addMaterial( TdfIOPrivate*, int, const char*, float, float, float );
  TAI_EXPORT int TdfIO_addMaterial1( TdfIOPrivate*, int, const char*, float, float, float, float );
  TAI_EXPORT int TdfIO_addMaterial2( TdfIOPrivate*, int, const TdfMaterialInternal* );
  TAI_EXPORT int TdfIO_changeMaterial( TdfIOPrivate*, int, const TdfMaterialInternal* );
  TAI_EXPORT int TdfIO_material( const TdfIOPrivate*, int, TdfMaterialInternal* );
  TAI_EXPORT int TdfIO_numberOfMaterials( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_materialID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validMaterialID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailableMaterialID( const TdfIOPrivate* );

  // Surface Condition Data
  TAI_EXPORT int TdfIO_addSurfaceCondition( TdfIOPrivate*, int, const char*, float, float );
  TAI_EXPORT int TdfIO_addSurfaceCondition1( TdfIOPrivate*,
                                             int,
                                             const TdfSurfaceConditionInternal* );
  TAI_EXPORT int TdfIO_changeSurfaceCondition( TdfIOPrivate*,
                                               int,
                                               const TdfSurfaceConditionInternal* );
  TAI_EXPORT int TdfIO_surfaceCondition( const TdfIOPrivate*, int, TdfSurfaceConditionInternal* );
  TAI_EXPORT int TdfIO_numberOfSurfaceConditions( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_surfaceConditionID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validSurfaceConditionID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailableSurfaceConditionID( const TdfIOPrivate* );

  // Transmission Data
  TAI_EXPORT int TdfIO_addTransmission( TdfIOPrivate*, int, const TdfTransmissionInternal* );
  TAI_EXPORT int TdfIO_changeTransmission( TdfIOPrivate*, int, const TdfTransmissionInternal* );
  TAI_EXPORT int TdfIO_transmission( const TdfIOPrivate*, int, TdfTransmissionInternal* );
  TAI_EXPORT int TdfIO_numberOfTransmissions( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_transmissionID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validTransmissionID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailableTransmissionID( const TdfIOPrivate* );

  // Engine Data
  TAI_EXPORT int TdfIO_addEngine( TdfIOPrivate*, int, const TdfDieselEngineInternal* );
  TAI_EXPORT int TdfIO_changeEngine( TdfIOPrivate*, int, const TdfDieselEngineInternal* );
  TAI_EXPORT int TdfIO_engine( const TdfIOPrivate*, int, TdfDieselEngineInternal* );
  TAI_EXPORT int TdfIO_numberOfEngines( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_engineID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validEngineID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailableEngineID( const TdfIOPrivate* );

  // Conduction Rules Data
  TAI_EXPORT int TdfIO_setConductionRule( TdfIOPrivate*, int, int, int );
  TAI_EXPORT int TdfIO_conductionRule( const TdfIOPrivate*, int, int );

  // Environment Data
  TAI_EXPORT int TdfIO_setEnvironment( TdfIOPrivate*, const TdfEnvironmentInternal* );
  TAI_EXPORT int TdfIO_environment( const TdfIOPrivate*, TdfEnvironmentInternal* );

  // Engineering Notes
  TAI_EXPORT int TdfIO_setEngineeringNotes( TdfIOPrivate*, const char* );
  TAI_EXPORT const char* TdfIO_engineeringNotes( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_retrieveSizeFromNotes( const TdfIOPrivate*, float*, float*, float* );

  // Patch Parameter Data
  TAI_EXPORT int TdfIO_setPatchParameters( TdfIOPrivate*, const TdfPatchParamInternal* );
  TAI_EXPORT int TdfIO_patchParameters( const TdfIOPrivate*, TdfPatchParamInternal* );

  // Solution Parameter Data
  TAI_EXPORT int TdfIO_setSolutionParameters( TdfIOPrivate*, const TdfSolutionParametersInternal* );
  TAI_EXPORT int TdfIO_solutionParameters( const TdfIOPrivate*, TdfSolutionParametersInternal* );

  // Scenario Data
  TAI_EXPORT int TdfIO_setScenario( TdfIOPrivate*, const TdfScenarioInternal* );
  TAI_EXPORT int TdfIO_scenario( const TdfIOPrivate*, TdfScenarioInternal* );

  // Wind Convection Model
  TAI_EXPORT int TdfIO_setWindConvectionModel( TdfIOPrivate*, const TdfWindModelInternal* );
  TAI_EXPORT int TdfIO_windConvectionModel( const TdfIOPrivate*, TdfWindModelInternal* );

  // Human Data
  TAI_EXPORT int TdfIO_setHumanData( TdfIOPrivate*, const TdfHumanDataInternal* );
  TAI_EXPORT int TdfIO_humanData( const TdfIOPrivate*, TdfHumanDataInternal* );

  // Battery Data
  TAI_EXPORT int TdfIO_setBatteryData( TdfIOPrivate*, const TdfBatteryDataInternal* );
  TAI_EXPORT int TdfIO_batteryData( const TdfIOPrivate*, TdfBatteryDataInternal* );

  // Thermal results - retrieve only
  TAI_EXPORT int TdfIO_readResults( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_readResults1( TdfIOPrivate*, const char* );
  TAI_EXPORT int TdfIO_clearResults( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_thermalResultsAvailable( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_timeStepCount( const TdfIOPrivate* );
  TAI_EXPORT double TdfIO_time( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validTime( const TdfIOPrivate*, double );
  TAI_EXPORT int TdfIO_validTimeStep( const TdfIOPrivate*, int );

  TAI_EXPORT int TdfIO_transientInitializationTimeCount( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_transientInitializationTime( const TdfIOPrivate*, int, double* );

  TAI_EXPORT float TdfIO_solarLoad( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT int TdfIO_solarDirection( const TdfIOPrivate*, int, float*, float*, float* );

  TAI_EXPORT int TdfIO_loadResultsForTimeStep( const TdfIOPrivate*, int );

  TAI_EXPORT float TdfIO_temperature( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_temperature1( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_temperature2( const TdfIOPrivate*, int, int, int );

  TAI_EXPORT int TdfIO_vertexTemperatures( const TdfIOPrivate*, float*, int, int, int );

  TAI_EXPORT int TdfIO_elementTemperatures( const TdfIOPrivate*, float*, int, int, int );
  TAI_EXPORT int TdfIO_elementTemperatures1( const TdfIOPrivate*, float*, int, int, int );

  TAI_EXPORT float TdfIO_humidityRatio( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_ambientHumidityRatio( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_liquidContent( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_relativeHumidity( const TdfIOPrivate*, int, int, int );

  TAI_EXPORT float TdfIO_thermalProbeTemperature( const TdfIOPrivate*, int, int );
  TAI_EXPORT int TdfIO_thermalProbeNearestElemID( const TdfIOPrivate*, int );

  TAI_EXPORT float TdfIO_fluidStreamNodeTemperature( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_exhaustStreamNodeTemperature( const TdfIOPrivate*, int, int, int );

  TAI_EXPORT float TdfIO_patchTemperature( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_patchTemperature1( const TdfIOPrivate*, int, int, int );

  TAI_EXPORT float TdfIO_moisture( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_averagePartTemperature( const TdfIOPrivate*, int, int, int );


  TAI_EXPORT float TdfIO_averagePartTemperature1( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT int
  TdfIO_thermalPartResults( const TdfIOPrivate*, int, int, float*, float*, float*, int );
  TAI_EXPORT int
  TdfIO_thermalPartResults1( const TdfIOPrivate*, int, int, float*, float*, float*, int );
  TAI_EXPORT int TdfIO_thermalPartResults2( const TdfIOPrivate*,
                                            int,
                                            int,
                                            int*,
                                            int*,
                                            float*,
                                            float*,
                                            float*,
                                            int );
  TAI_EXPORT int TdfIO_thermalPartResults3( const TdfIOPrivate*,
                                            int,
                                            int,
                                            int*,
                                            int*,
                                            float*,
                                            float*,
                                            float*,
                                            int );
  TAI_EXPORT float TdfIO_heatRate( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_heatRate1( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_heatRate2( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT int TdfIO_vertexHeatRates( const TdfIOPrivate*, float*, int, int, int, int );
  TAI_EXPORT int TdfIO_elementHeatRates( const TdfIOPrivate*, float*, int, int, int, int );
  TAI_EXPORT int TdfIO_elementHeatRates1( const TdfIOPrivate*, float*, int, int, int, int );
  TAI_EXPORT float TdfIO_patchHeatRate( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_patchHeatRate1( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_partHeatRate( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_partHeatRate1( const TdfIOPrivate*, int, int, int, int );

  TAI_EXPORT float TdfIO_fluidStreamNodeHeatRate( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_fluidStreamNodeMassFlowRate( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_exhaustStreamNodeHeatRate( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_exhaustStreamNodeMassFlowRate( const TdfIOPrivate*, int, int, int );

  TAI_EXPORT float TdfIO_heatRateFlux( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_heatRateFlux1( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_heatRateFlux2( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT int TdfIO_vertexHeatRatesFlux( const TdfIOPrivate*, float*, int, int, int, int );
  TAI_EXPORT int TdfIO_elementHeatRatesFlux( const TdfIOPrivate*, float*, int, int, int, int );
  TAI_EXPORT int TdfIO_elementHeatRatesFlux1( const TdfIOPrivate*, float*, int, int, int, int );
  TAI_EXPORT float TdfIO_patchHeatRateFlux( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_patchHeatRateFlux1( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_partHeatRateFlux( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_partHeatRateFlux1( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT int TdfIO_thermalObjectResultAvailable( const TdfIOPrivate*, int );
  TAI_EXPORT float TdfIO_thermalObjectResult( const TdfIOPrivate*, int, int, int );

  TAI_EXPORT int TdfIO_solar( const TdfIOPrivate*, int, float*, float*, float* );
  TAI_EXPORT float TdfIO_thermalEmissivity( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_thermalAbsorptivity( const TdfIOPrivate*, int, int, int );
  TAI_EXPORT float TdfIO_calculateApparentArea( TdfIOPrivate*, int, float, float, float, int, int );
  TAI_EXPORT float
  TdfIO_calculatePatchApparentArea( TdfIOPrivate*, int, float, float, float, int, int );
  TAI_EXPORT int TdfIO_calculateViewFactors( TdfIOPrivate*, int );


  //************************
  // Signature data access *
  //************************

  // Paint Data
  TAI_EXPORT int TdfIO_readPaintFile( TdfIOPrivate*, const char* );
  TAI_EXPORT int TdfIO_addPaint( TdfIOPrivate*, int, const TdfPaintInternal* );
  TAI_EXPORT int TdfIO_changePaint( TdfIOPrivate*, int, const TdfPaintInternal* );
  TAI_EXPORT int TdfIO_paint( const TdfIOPrivate*, int, TdfPaintInternal* );
  TAI_EXPORT int TdfIO_numberOfPaints( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_paintID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validPaintID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailablePaintID( const TdfIOPrivate* );
  TAI_EXPORT const char* TdfIO_paintName( const TdfIOPrivate*, int );


  // Signature solution parameters
  TAI_EXPORT int TdfIO_setSignatureSolutionParameters( TdfIOPrivate*,
                                                       const TdfSigSolutionParamInternal* );
  TAI_EXPORT int TdfIO_signatureSolutionParameters( const TdfIOPrivate*,
                                                    TdfSigSolutionParamInternal* );


  // Signature results - retrieve only
  TAI_EXPORT int TdfIO_readSignatureResults( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_clearSignatureResults( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_radianceBandCount( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_validRadianceBandIndex( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_radianceBand( const TdfIOPrivate*, int, float*, float* );

  TAI_EXPORT int TdfIO_signatureTimeStepCount( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validSignatureTimeIndex( const TdfIOPrivate*, int, int );
  TAI_EXPORT double TdfIO_signatureTime( const TdfIOPrivate*, int, int );
  TAI_EXPORT int TdfIO_validSignatureTime( const TdfIOPrivate*, int, double );

  TAI_EXPORT float TdfIO_radiance( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_radiance1( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_patchRadiance( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_averagePartRadiance( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT int
  TdfIO_radiancePartResults( const TdfIOPrivate*, int, int, int, float*, float*, float*, int );
  TAI_EXPORT float TdfIO_apparentTemperature( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_apparentTemperature1( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_patchApparentTemperature( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT float TdfIO_averagePartApparentTemperature( const TdfIOPrivate*, int, int, int, int );
  TAI_EXPORT int TdfIO_apparentTemperaturePartResults( const TdfIOPrivate*,
                                                       int,
                                                       int,
                                                       int,
                                                       float*,
                                                       float*,
                                                       float*,
                                                       int );

  TAI_EXPORT void TdfIO_setVerboseMode( int );
  TAI_EXPORT int TdfIO_verboseMode();


  // GUI display scales
  TAI_EXPORT int TdfIO_setThermalDisplayScale( TdfIOPrivate*, float, float );
  TAI_EXPORT int TdfIO_thermalDisplayScale( const TdfIOPrivate*, float*, float* );
  TAI_EXPORT int TdfIO_setRadianceDisplayScale( TdfIOPrivate*, float, float );
  TAI_EXPORT int TdfIO_radianceDisplayScale( const TdfIOPrivate*, float*, float* );
  TAI_EXPORT int TdfIO_setApparentTemperatureDisplayScale( TdfIOPrivate*, float, float );
  TAI_EXPORT int TdfIO_apparentTemperatureDisplayScale( const TdfIOPrivate*, float*, float* );

  // Thermal Link functions
  TAI_EXPORT int TdfIO_addThermalLink( TdfIOPrivate*, int, const TdfThermalLinkInternal* );
  TAI_EXPORT int TdfIO_changeThermalLink( TdfIOPrivate*, int, const TdfThermalLinkInternal* );
  TAI_EXPORT int TdfIO_clearThermalLinks( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_thermalLink( const TdfIOPrivate*, int, TdfThermalLinkInternal* );
  TAI_EXPORT int TdfIO_numberOfThermalLinks( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_thermalLinkID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validThermalLinkID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailableThermalLinkID( const TdfIOPrivate* );

  // Pyranometer Location functions
  TAI_EXPORT int TdfIO_addPyranometerLocation( TdfIOPrivate*,
                                               int,
                                               const TdfPyranometerLocationInternal* );
  TAI_EXPORT int TdfIO_changePyranometerLocation( TdfIOPrivate*,
                                                  int,
                                                  const TdfPyranometerLocationInternal* );
  TAI_EXPORT int TdfIO_clearPyranometerLocations( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_pyranometerLocation( const TdfIOPrivate*,
                                            int,
                                            TdfPyranometerLocationInternal* );
  TAI_EXPORT int TdfIO_numberOfPyranometerLocations( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_pyranometerLocationID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validPyranometerLocationID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_nextAvailablePyranometerLocationID( const TdfIOPrivate* );

  // Thermal Probe functions - retrieve only
  TAI_EXPORT int TdfIO_thermalProbe( const TdfIOPrivate*, int, TdfThermalProbeInternal* );
  TAI_EXPORT int TdfIO_numberOfThermalProbes( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_thermalProbeID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validThermalProbeID( const TdfIOPrivate*, int );


  // User Routine functions
  TAI_EXPORT int TdfIO_addUserRoutine( TdfIOPrivate*, int, const TdfExternalRoutineInternal* );
  TAI_EXPORT int TdfIO_userRoutine( TdfIOPrivate*, int, int, TdfExternalRoutineInternal* );
  TAI_EXPORT int TdfIO_numberOfUserRoutines( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_numberOfUserRoutines1( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_userRoutineID( const TdfIOPrivate*, int, int );
  TAI_EXPORT int TdfIO_validUserRoutineID( const TdfIOPrivate*, int, int );
  TAI_EXPORT int TdfIO_nextAvailableUserRoutineID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_changeUserRoutineLibraryPath( TdfIOPrivate*,
                                                     const char*,
                                                     const char*,
                                                     const char*,
                                                     int,
                                                     int* );

  // Element level boundary condition data TdfIO_(imported convection)
  TAI_EXPORT int TdfIO_addConvectionRecord( TdfIOPrivate*,
                                            const TdfConvectionRecordInternal*,
                                            int* );
  TAI_EXPORT int TdfIO_changeConvectionRecord( TdfIOPrivate*,
                                               int,
                                               const TdfConvectionRecordInternal*,
                                               int* );
  TAI_EXPORT int TdfIO_convectionRecord( TdfIOPrivate*, int, TdfConvectionRecordInternal* );

  TAI_EXPORT int TdfIO_addConvectionVariableType( TdfIOPrivate*,
                                                  int,
                                                  TDF::TdfCurveType,
                                                  const char* );
  TAI_EXPORT int TdfIO_changeConvectionVariableType( TdfIOPrivate*,
                                                     int,
                                                     int,
                                                     TDF::TdfCurveType,
                                                     const char* );
  TAI_EXPORT int TdfIO_convectionVariableType( TdfIOPrivate*,
                                               int,
                                               int&,
                                               TDF::TdfCurveType&,
                                               char* );
  TAI_EXPORT void TdfIO_clearAllConvectionVariableTypes( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_numberOfConvectionVariableTypes( TdfIOPrivate* );

  TAI_EXPORT void TdfIO_clearAllConvectionRecords( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_numberOfConvectionRecords( TdfIOPrivate* );
  TAI_EXPORT int TdfIO_validConvectionRecordIndex( TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_convectionRecordIndex( TdfIOPrivate*, double );
  TAI_EXPORT int TdfIO_convectionRecordIndexMulti( TdfIOPrivate*, const double*, int );

  TAI_EXPORT int TdfIO_setImportedHCoefficientScaling( TdfIOPrivate*,
                                                       int,
                                                       const TdfPropertyInternal* );
  TAI_EXPORT int TdfIO_importedHCoefficientScaling( const TdfIOPrivate*,
                                                    int,
                                                    TdfPropertyInternal* );
  TAI_EXPORT int TdfIO_setImportedFluidTemperatureScaling( TdfIOPrivate*,
                                                           int,
                                                           const TdfPropertyInternal* );
  TAI_EXPORT int TdfIO_importedFluidTemperatureScaling( const TdfIOPrivate*,
                                                        int,
                                                        TdfPropertyInternal* );
  TAI_EXPORT int TdfIO_setImportedConvectionScalingReference( TdfIOPrivate*, double );
  TAI_EXPORT int TdfIO_importedConvectionScalingReference( const TdfIOPrivate*, double* );

  // Element level boundary condition data TdfIO_(imported texture data)
  TAI_EXPORT int TdfIO_textureMaterial( const TdfIOPrivate*, int, TdfTextureMaterialInternal* );
  TAI_EXPORT int TdfIO_changeTextureMaterial( TdfIOPrivate*,
                                              int,
                                              const TdfTextureMaterialInternal* );
  TAI_EXPORT int TdfIO_numberOfTextureMaterials( const TdfIOPrivate* );
  TAI_EXPORT int TdfIO_textureMaterialID( const TdfIOPrivate*, int );
  TAI_EXPORT int TdfIO_validTextureMaterialID( const TdfIOPrivate*, int );

  //
  // Deprecated functions
  //
  TAI_EXPORT float TdfIO_apparentArea( TdfIOPrivate*, int, float, float, float, int );
  TAI_EXPORT TdfIoData* TdfIO_internalData( TdfIOPrivate* );
  TAI_EXPORT float
  TdfIO_apparentArea1( TdfIOPrivate*, int, float, float, float, int, int, const char* );
  TAI_EXPORT void TdfIO_apparentAreaSubdivisions( TdfIOPrivate*, int, const char*, int*, int* );
}

#endif /* end #ifndef TAI_TDFIO_WRAPPER_H */
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

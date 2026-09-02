/** @addtogroup mainentrygroup  Main Entry
 *
 * This is the main entrypoint of the tdfio library.  This class is used to
 * read a TDF file (ThermoAnalytics' geometry and results file); from there
 * parameters adjusted, boundary elements assigned, * initial solver solution
 * parameters set, version number determined, etc. Once the model conditions
 * have been adjusted to represent conditions for which you want a solution,
 * MusesPro is invoked, the thermal results are generated and written to the
 * same (or other designated) tdf file.
 *
 *  @{
 */

/*--------------------------------------------------------------------*/
/*!
 * \file tdfio.h
 * \brief Definition of TdfIO class
 *
 *  This file contains the definition of the TdfIO class, which can
 *  be used to create, modify, and access a Tdf file.
 *
 */
/*--------------------------------------------------------------------
  Copyright (C) 1999 ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDFIO_H
#  define TAI_TDFIO_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfassembly.h"
#  include "tdfbase.h"
#  include "tdfbatterydata.h"
#  include "tdfconvectionrecord.h"
#  include "tdfcurve.h"
#  include "tdfdieselengine.h"
#  include "tdfelement.h"
#  include "tdfenvironment.h"
#  include "tdfexternalroutine.h"
#  include "tdfhumandata.h"
#  include "tdfio-wrapper.h"
#  include "tdfmaterial.h"
#  include "tdfpaint.h"
#  include "tdfpart.h"
#  include "tdfpatchparam.h"
#  include "tdfproperty.h"
#  include "tdfpyranometerlocation.h"
#  include "tdfscenario.h"
#  include "tdfsigparam.h"
#  include "tdfsolnparam.h"
#  include "tdfsurfcond.h"
#  include "tdftexturematerial.h"
#  include "tdfthermallink.h"
#  include "tdfthermalprobe.h"
#  include "tdftransmission.h"
#  include "tdfwindmodel.h"

class TdfIoData;
class TdfIOPrivate;

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/

/*!
 * \class TdfIO
 * \brief <b>Main class for creating, modifying, and accessing a Tdf file.</b>
 *
 */
class TdfIO : public TDF
{
public:
  TdfIO();
  TdfIO( const char* materialDatabase, const char* centralMaterialDatabase = 0 );
  TdfIO( TdfApplication app, const char* centralMaterialDatabase = 0 );
  virtual ~TdfIO();

  TdfStatus readFile( const char* fileName );
  TdfStatus writeFile( const char* fileName );
  TdfStatus archiveFile( const char* fileName, const TdfVersionNumber& version );

  bool isLockEngaged() const;
  bool isLockDisengaged() const;
  TdfStatus unlockPassword( const char* password );
  TdfStatus setPassword( const char* password );

  static TdfStatus version( int& major, int& minor, char* mod, int modSize );

  TdfVersionNumber modelVersionNumber() const;
  TdfVersionNumber modelVersion() const;
  static TdfVersionNumber modelVersionNumberFromFile( const char* filename );
  static TdfVersionNumber modelVersion( const char* filename );

  TdfStatus modelVersionInfo( int& major, int& minor, char* mod, int modSize ) const;
  TdfStatus modelVersion( int& major, int& minor, char* mod, int modSize ) const;
  static TdfStatus modelVersionInfoFromFile( const char* fileName,
                                             int& major,
                                             int& minor,
                                             char* mod,
                                             int modSize );
  static TdfStatus modelVersion( const char* fileName,
                                 int& major,
                                 int& minor,
                                 char* mod,
                                 int modSize );

  bool modelContainsFeaturesUnsupportedByDistributedSolver( char* msg = 0, int msgSize = 0 ) const;

  // Vertex Data
  TdfStatus addVertex( int vertexID, const float* vertex );
  TdfStatus addVertex( int vertexID, float x, float y, float z );
  TdfStatus vertex( int vertexID, float& x, float& y, float& z ) const;
  TdfStatus changeVertex( int vertexID, float x, float y, float z );
  int vertexID( int index ) const;
  bool validVertexID( int vertexID ) const;
  int nextAvailableVertexID() const;
  int numberOfVertices() const;

  // Element Data
  TdfStatus addElement( int elementID,
                        int partID,
                        int nVertices,
                        const int* vertex,
                        bool isVolume = false );
  TdfStatus addElement( int elementID, int partID, int vertex1ID, int vertex2ID, int vertex3ID );
  TdfStatus addElement( int elementID,
                        int partID,
                        int vertex1ID,
                        int vertex2ID,
                        int vertex3ID,
                        int vertex4ID );
  TdfStatus addElement( int elementID, const TdfElement& elem );
  TdfStatus changeElement( int elementID, const TdfElement& elem );
  void elementChangesComplete();
  TdfStatus element( int elementID, TdfElement& elem ) const;
  int numberOfElements() const;
  int numberOfShellElements() const;
  int numberOfVolumeElements() const;
  bool validElementID( int elementID ) const;
  int nextAvailableElementID() const;
  int elementID( int index ) const;
  bool elementHasBackSide( int elementID ) const;
  int elementPartID( int elementID ) const;
  TdfStatus elementUTMposition( int elementID, double& utmEasting, double& utmNorthing ) const;

  // Vertex Normal Data
  TdfStatus addVertexNormal( int id, float x, float y, float z );
  TdfStatus changeVertexNormal( int id, float x, float y, float z );
  TdfStatus vertexNormal( int id, float& x, float& y, float& z ) const;
  int vertexNormalID( int index ) const;
  bool validVertexNormalID( int id ) const;
  int nextAvailableVertexNormalID() const;
  int numberOfVertexNormals() const;

  // Vertex UVW Data
  TdfStatus addUvwCoordinate( int id, float u, float v, float w );
  TdfStatus changeUvwCoordinate( int id, float u, float v, float w );
  TdfStatus uvwCoordinate( int id, float& u, float& v, float& w ) const;
  int uvwCoordinateID( int index ) const;
  bool validUvwCoordinateID( int id ) const;
  int nextAvailableUvwCoordinateID() const;
  int numberOfUvwCoordinates() const;

  // Retrieve view factor with ground and sky
  TdfStatus readViewFactors();
  TdfStatus clearViewFactors();
  TdfStatus skyViewFactor( int elementID, float& vf, TdfFace face = Front ) const;
  TdfStatus groundViewFactor( int elementID, float& vf, TdfFace face = Front ) const;
  TdfStatus patchSkyViewFactor( int patchID, float& vf, TdfFace face ) const;
  TdfStatus patchGroundViewFactor( int patchID, float& vf, TdfFace face ) const;

  // Patch Data
  int numberOfPatches() const;
  bool validPatchID( int patchID ) const;
  int patchID( int index ) const;
  bool patchHasBackSide( int patchID ) const;
  float patchArea( int patchID ) const;

  // Retrieves geometry min & max and dimensions
  TdfStatus modelExtents( float& xMin,
                          float& xMax,
                          float& yMin,
                          float& yMax,
                          float& zMin,
                          float& zMax ) const;
  TdfStatus modelDimensions( float& x, float& y, float& z ) const;
  TdfStatus scaleModel( float xScale, float yScale, float zScale );

  TdfStatus partExtents( int partID,
                         float& xMin,
                         float& xMax,
                         float& yMin,
                         float& yMax,
                         float& zMin,
                         float& zMax ) const;
  TdfStatus partDimensions( int partID, float& x, float& y, float& z ) const;

  // Part Data
  TdfStatus addPart( int partID, const char* name );
  TdfStatus addPart( int partID, const TdfPart& part );
  TdfStatus changePart( int partID, const TdfPart& part );
  TdfStatus changePartID( int oldPartID, int newPartID );
  TdfStatus part( int partID, TdfPart& part ) const;

  TdfStatus fluidStreamNodeCount( int partID, int& nodeCount ) const;
  TdfStatus fluidStreamNodeLocation( int partID,
                                     int nodeIndex,
                                     float& x,
                                     float& y,
                                     float& z ) const;
  TdfStatus exhaustStreamNodeCount( int partID, int& nodeCount ) const;
  TdfStatus exhaustStreamNodeLocation( int partID,
                                       int nodeIndex,
                                       float& x,
                                       float& y,
                                       float& z ) const;

  int numberOfParts() const;
  bool validPartID( int partID ) const;
  int nextAvailablePartID() const;
  int partID( int index ) const;
  bool partHasGeometry( int partID ) const;
  int partNumberOfElements( int partID ) const;
  bool partIsFluidStream( int partID ) const;
  bool partIsExhaustStream( int partID ) const;
  TdfStatus removeParts( const int* partIDs, int nParts );

  // Assembly data
  TdfStatus addAssembly( int assemblyID, const TdfAssembly& assembly );
  TdfStatus changeAssembly( int assemblyID, const TdfAssembly& assembly );
  TdfStatus assembly( int assemblyID, TdfAssembly& assmCopy ) const;
  int numberOfAssemblies() const;
  int assemblyID( int index ) const;
  bool validAssemblyID( int assemblyID ) const;
  int nextAvailableAssemblyID() const;
  int findAssembly( const char* assemblyName, int occurence = 1 ) const;

  TdfStatus numberOfElementsInAssembly( int assemblyID, int& nElement ) const;
  bool isElementInAssembly( int elementID, int assemblyID ) const;

  TdfStatus paintAllAssemblies( int paintID );
  TdfStatus paintAssembly( int assemblyID, int paintID );
  TdfStatus primaryPaint( int& paintID, bool assembliesOnly = true ) const;
  TdfStatus primaryPaint( int assemblyID, int& paintID ) const;

  // Translation, etc.
  TdfStatus translatePart( int partID, float deltaX, float deltaY, float deltaZ );
  TdfStatus translateAssembly( int assemblyID, float deltaX, float deltaY, float deltaZ );
  TdfStatus scalePart( int partID,
                       float xScale,
                       float yScale,
                       float zScale,
                       float xScalePoint,
                       float yScalePoint,
                       float zScalePoint );
  TdfStatus scaleAssembly( int assemblyID,
                           float xScale,
                           float yScale,
                           float zScale,
                           float xScalePoint,
                           float yScalePoint,
                           float zScalePoint );
  TdfStatus rotatePart( int partID,
                        float angle,
                        TdfAxis axis,
                        float xRotatePoint,
                        float yRotatePoint,
                        float zRotatePoint );
  TdfStatus rotatePart( int partID,
                        float angle,
                        float xRotatePoint,
                        float yRotatePoint,
                        float zRotatePoint,
                        float xRotateAxis,
                        float yRotateAxis,
                        float zRotateAxis );
  TdfStatus rotateAssembly( int assemblyID,
                            float angle,
                            TdfAxis axis,
                            float xRotatePoint,
                            float yRotatePoint,
                            float zRotatePoint );
  TdfStatus rotateAssembly( int assemblyID,
                            float angle,
                            float xRotatePoint,
                            float yRotatePoint,
                            float zRotatePoint,
                            float xRotateAxis,
                            float yRotateAxis,
                            float zRotateAxis );

  // Curve Data
  TdfStatus addCurve( int curveID, TdfCurveType type, const TdfCurve& curve );
  TdfStatus changeCurve( int curveID, TdfCurveType type, const TdfCurve& curve );
  TdfStatus curve( int curveID, TdfCurveType type, TdfCurve& curve ) const;
  TdfStatus curve( const char* name, TdfCurveType type, TdfCurve& curve ) const;
  int numberOfCurves() const;
  int numberOfCurves( TdfCurveType type ) const;
  int curveID( int index, TdfCurveType type ) const;
  bool validCurveID( int curveID, TdfCurveType type ) const;
  int nextAvailableCurveID( TdfCurveType type ) const;
  TdfStatus importCurves( const char* fileName, bool renameExistingCurves );


  TdfStatus importMaterialSurfaceData( const char* fileName );
  TdfStatus importMaterialSurfaceData( TdfApplication app );
  TdfStatus importMaterialSurfaceCSV( const char* fileName, TdfRegion region );
  TdfStatus saveMaterialDatabase( TdfApplication app );
  TdfStatus saveMaterialDatabase( const char* fileName );

  // Material Data
  TdfStatus addMaterial( int matlID,
                         const char* name,
                         float density,
                         float specHeat,
                         float conductivity );
  TdfStatus addMaterial( int matlID,
                         const char* name,
                         float density,
                         float specHeat,
                         float lateralCond,
                         float vertCond );
  TdfStatus addMaterial( int matlID, const TdfMaterial& material );
  TdfStatus changeMaterial( int matlID, const TdfMaterial& material );
  TdfStatus material( int matlID, TdfMaterial& material ) const;
  int numberOfMaterials() const;
  int materialID( int index ) const;
  bool validMaterialID( int matlID ) const;
  int nextAvailableMaterialID() const;

  // Surface Condition Data
  TdfStatus addSurfaceCondition( int surfID, const char* name, float emiss, float absor );
  TdfStatus addSurfaceCondition( int surfID, const TdfSurfaceCondition& surface );
  TdfStatus changeSurfaceCondition( int surfID, const TdfSurfaceCondition& surface );
  TdfStatus surfaceCondition( int surfID, TdfSurfaceCondition& surface ) const;
  int numberOfSurfaceConditions() const;
  int surfaceConditionID( int index ) const;
  bool validSurfaceConditionID( int surfID ) const;
  int nextAvailableSurfaceConditionID() const;


  // Transmission Data
  TdfStatus addTransmission( int transmissionID, const TdfTransmission& transmission );
  TdfStatus changeTransmission( int transmissionID, const TdfTransmission& transmission );
  TdfStatus transmission( int transmissionID, TdfTransmission& transmission ) const;
  int numberOfTransmissions() const;
  int transmissionID( int index ) const;
  bool validTransmissionID( int transmissionID ) const;
  int nextAvailableTransmissionID() const;


  // Engine Data
  TdfStatus addEngine( int engineID, const TdfDieselEngine& engine );
  TdfStatus changeEngine( int engineID, const TdfDieselEngine& engine );
  TdfStatus engine( int engineID, TdfDieselEngine& engine ) const;
  int numberOfEngines() const;
  int engineID( int index ) const;
  bool validEngineID( int engineID ) const;
  int nextAvailableEngineID() const;


  // Conduction Rules Data
  TdfStatus setConductionRule( int part1ID, int part2ID, TdfConductionRule rule );
  TdfConductionRule conductionRule( int part1ID, int part2ID ) const;


  // Environment Data
  TdfStatus setEnvironment( const TdfEnvironment& envData );
  TdfStatus environment( TdfEnvironment& envData ) const;


  // Engineering Notes
  TdfStatus setEngineeringNotes( const char* notes );
  const char* engineeringNotes() const;
  TdfStatus retrieveSizeFromNotes( float& len, float& wid, float& ht ) const;


  // Patch Parameter Data
  TdfStatus setPatchParameters( const TdfPatchParam& patch );
  TdfStatus patchParameters( TdfPatchParam& patch ) const;


  // Solution Parameter Data
  TdfStatus setSolutionParameters( const TdfSolutionParameters& solnParam );
  TdfStatus solutionParameters( TdfSolutionParameters& solnParam ) const;


  // Scenario Data
  TdfStatus setScenario( const TdfScenario& scenario );
  TdfStatus scenario( TdfScenario& scenario ) const;

  // Wind Convection Model
  TdfStatus setWindConvectionModel( const TdfWindModel& wind );
  TdfStatus windConvectionModel( TdfWindModel& wind ) const;

  // Human Data
  TdfStatus setHumanData( const TdfHumanData& human );
  TdfStatus humanData( TdfHumanData& human ) const;

  // Battery Data
  TdfStatus setBatteryData( const TdfBatteryData& battery );
  TdfStatus batteryData( TdfBatteryData& battery ) const;

  // Thermal results - retrieve only
  TdfStatus readResults();
  TdfStatus readResults( const std::string fileName );
  TdfStatus clearResults();
  bool thermalResultsAvailable() const;
  int timeStepCount() const;
  double time( int timeStep ) const;
  bool validTime( double time ) const;
  bool validTimeStep( int timeStep ) const;
  int transientInitializationTimeCount() const;
  TdfStatus transientInitializationTime( int index, double& time ) const;

  float solarLoad( int elementID, int timeStep, TdfFace face = Front ) const;
  TdfStatus solarDirection( int thermalTimeIdx,
                            float& sunEast,
                            float& sunNorth,
                            float& sunUp ) const;

  TdfStatus loadResultsForTimeStep( int timeStep ) const;

  float temperatureFace( int elementID, int timeStep, TdfFace face ) const;
  float temperature( int elementID, int timeStep, TdfFace face ) const;
  float temperatureLayer( int elementID, int timeStep, int layerIndex = 0 ) const;
  float temperature( int elementID, int timeStep, int layerIndex = 0 ) const;
  float temperatureNoGeom( NoGeomEntity entity, int timeStep, int partID = InvalidID ) const;
  float temperature( NoGeomEntity entity, int timeStep, int partID = InvalidID ) const;

  float humidityRatio( int elementID, int timeStep, int layerIndex = 0 ) const;
  float ambientHumidityRatio( int elementID, int timeStep, int layerIndex = 0 ) const;
  float liquidContent( int elementID, int timeStep, int layerIndex = 0 ) const;
  float relativeHumidity( int elementID, int timeStep, int layerIndex = 0 ) const;

  TdfStatus vertexTemperatures( std::vector<float>& temperatures,
                                int timeStep,
                                TdfFace face ) const;

  TdfStatus elementTemperaturesFace( std::vector<float>& temperatures,
                                     int timeStep,
                                     TdfFace face ) const;
  TdfStatus elementTemperatures( std::vector<float>& temperatures,
                                 int timeStep,
                                 TdfFace face ) const;
  TdfStatus elementTemperaturesLayer( std::vector<float>& temperatures,
                                      int timeStep,
                                      int layerIndex = 0 ) const;
  TdfStatus elementTemperatures( std::vector<float>& temperatures,
                                 int timeStep,
                                 int layerIndex = 0 ) const;

  float thermalProbeTemperature( int probeID, int timeStep ) const;
  int thermalProbeNearestElemID( int probeID ) const;

  float fluidStreamNodeTemperature( int partID, int nodeIdx, int timeStep ) const;
  float exhaustStreamNodeTemperature( int partID, int nodeIdx, int timeStep ) const;

  float patchTemperatureFace( int patchID, int timeStep, TdfFace face ) const;
  float patchTemperature( int patchID, int timeStep, TdfFace face ) const;
  float patchTemperatureLayer( int patchID, int timeStep, int layerIndex = 0 ) const;
  float patchTemperature( int patchID, int timeStep, int layerIndex = 0 ) const;

  float moisture( int elementID, int timeStep, int layerIndex = 0 ) const;

  float averagePartTemperatureFace( int partID, int timeStep, TdfFace face ) const;
  float averagePartTemperature( int partID, int timeStep, TdfFace face ) const;
  float averagePartTemperatureLayer( int partID, int timeStep, int layerIndex = 0 ) const;
  float averagePartTemperature( int partID, int timeStep, int layerIndex = 0 ) const;
  TdfStatus thermalPartResultsFace( int partID,
                                    int timeStep,
                                    float& minTemp,
                                    float& maxTemp,
                                    float& aveTemp,
                                    TdfFace face ) const;
  TdfStatus thermalPartResults( int partID,
                                int timeStep,
                                float& minTemp,
                                float& maxTemp,
                                float& aveTemp,
                                TdfFace face ) const;
  TdfStatus thermalPartResultsLayer( int partID,
                                     int timeStep,
                                     float& minTemp,
                                     float& maxTemp,
                                     float& aveTemp,
                                     int layerIndex = 0 ) const;
  TdfStatus thermalPartResults( int partID,
                                int timeStep,
                                float& minTemp,
                                float& maxTemp,
                                float& aveTemp,
                                int layerIndex = 0 ) const;
  TdfStatus thermalPartResultsElemFace( int partID,
                                        int timeStep,
                                        int& minTempElemId,
                                        int& maxTempElemId,
                                        float& minTemp,
                                        float& maxTemp,
                                        float& aveTemp,
                                        TdfFace face ) const;
  TdfStatus thermalPartResults( int partID,
                                int timeStep,
                                int& minTempElemId,
                                int& maxTempElemId,
                                float& minTemp,
                                float& maxTemp,
                                float& aveTemp,
                                TdfFace face ) const;
  TdfStatus thermalPartResultsElemLayer( int partID,
                                         int timeStep,
                                         int& minTempElemId,
                                         int& maxTempElemId,
                                         float& minTemp,
                                         float& maxTemp,
                                         float& aveTemp,
                                         int layerIndex = 0 ) const;
  TdfStatus thermalPartResults( int partID,
                                int timeStep,
                                int& minTempElemId,
                                int& maxTempElemId,
                                float& minTemp,
                                float& maxTemp,
                                float& aveTemp,
                                int layerIndex = 0 ) const;
  float heatRateFace( int elementID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float heatRate( int elementID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float heatRateLayer( int elementID,
                       int timeStep,
                       TdfHeatRate heatType,
                       int layerIndex = 0 ) const;
  float heatRate( int elementID, int timeStep, TdfHeatRate heatType, int layerIndex = 0 ) const;
  float heatRateNoGeom( NoGeomEntity entity,
                        int timeStep,
                        TdfHeatRate heatType,
                        int partID = InvalidID ) const;
  float heatRate( NoGeomEntity entity,
                  int timeStep,
                  TdfHeatRate heatType,
                  int partID = InvalidID ) const;

  float fluidStreamNodeHeatRate( int partID,
                                 int timeStep,
                                 TdfHeatRate heatType,
                                 int nodeIndex ) const;
  float fluidStreamNodeMassFlowRate( int partID, int timeStep, int nodeIndex ) const;
  float exhaustStreamNodeHeatRate( int partID,
                                   int timeStep,
                                   TdfHeatRate heatType,
                                   int nodeIndex ) const;
  float exhaustStreamNodeMassFlowRate( int partID, int timeStep, int nodeIndex ) const;

  TdfStatus vertexHeatRates( std::vector<float>& heatRates,
                             int timeStep,
                             TdfHeatRate heatType,
                             TdfFace face ) const;

  TdfStatus elementHeatRatesFace( std::vector<float>& heatRates,
                                  int timeStep,
                                  TdfHeatRate heatType,
                                  TdfFace face ) const;
  TdfStatus elementHeatRates( std::vector<float>& heatRates,
                              int timeStep,
                              TdfHeatRate heatType,
                              TdfFace face ) const;
  TdfStatus elementHeatRatesLayer( std::vector<float>& heatRates,
                                   int timeStep,
                                   TdfHeatRate heatType,
                                   int layerIndex = 0 ) const;
  TdfStatus elementHeatRates( std::vector<float>& heatRates,
                              int timeStep,
                              TdfHeatRate heatType,
                              int layerIndex = 0 ) const;

  float patchHeatRateFace( int patchID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float patchHeatRate( int patchID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float patchHeatRateLayer( int patchID,
                            int timeStep,
                            TdfHeatRate heatType,
                            int layerIndex = 0 ) const;
  float patchHeatRate( int patchID, int timeStep, TdfHeatRate heatType, int layerIndex = 0 ) const;
  float partHeatRateFace( int partID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float partHeatRate( int partID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float partHeatRateLayer( int partID,
                           int timeStep,
                           TdfHeatRate heatType,
                           int layerIndex = 0 ) const;
  float partHeatRate( int partID, int timeStep, TdfHeatRate heatType, int layerIndex = 0 ) const;
  float heatRateFluxFace( int elementID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float heatRateFlux( int elementID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float heatRateFluxLayer( int elementID,
                           int timeStep,
                           TdfHeatRate heatType,
                           int layerIndex = 0 ) const;
  float heatRateFlux( int elementID, int timeStep, TdfHeatRate heatType, int layerIndex = 0 ) const;
  float heatRateFluxNoGeom( NoGeomEntity entity,
                            int timeStep,
                            TdfHeatRate heatType,
                            int partID = InvalidID ) const;
  float heatRateFlux( NoGeomEntity entity,
                      int timeStep,
                      TdfHeatRate heatType,
                      int partID = InvalidID ) const;
  TdfStatus vertexHeatRatesFlux( std::vector<float>& heatRates,
                                 int timeStep,
                                 TdfHeatRate heatType,
                                 TdfFace face ) const;
  TdfStatus elementHeatRatesFluxFace( std::vector<float>& heatRates,
                                      int timeStep,
                                      TdfHeatRate heatType,
                                      TdfFace face ) const;
  TdfStatus elementHeatRatesFlux( std::vector<float>& heatRates,
                                  int timeStep,
                                  TdfHeatRate heatType,
                                  TdfFace face ) const;
  TdfStatus elementHeatRatesFluxLayer( std::vector<float>& heatRates,
                                       int timeStep,
                                       TdfHeatRate heatType,
                                       int layerIndex = 0 ) const;
  TdfStatus elementHeatRatesFlux( std::vector<float>& heatRates,
                                  int timeStep,
                                  TdfHeatRate heatType,
                                  int layerIndex = 0 ) const;

  float patchHeatRateFluxFace( int patchID,
                               int timeStep,
                               TdfHeatRate heatType,
                               TdfFace face ) const;
  float patchHeatRateFlux( int patchID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float patchHeatRateFluxLayer( int patchID,
                                int timeStep,
                                TdfHeatRate heatType,
                                int layerIndex = 0 ) const;
  float patchHeatRateFlux( int patchID,
                           int timeStep,
                           TdfHeatRate heatType,
                           int layerIndex = 0 ) const;
  float partHeatRateFluxFace( int partID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float partHeatRateFlux( int partID, int timeStep, TdfHeatRate heatType, TdfFace face ) const;
  float partHeatRateFluxLayer( int partID,
                               int timeStep,
                               TdfHeatRate heatType,
                               int layerIndex = 0 ) const;
  float partHeatRateFlux( int partID,
                          int timeStep,
                          TdfHeatRate heatType,
                          int layerIndex = 0 ) const;
  bool thermalObjectResultAvailable( int elementID ) const;
  float thermalObjectResult( int elementID, int timeStep, TdfThermalObjectResult result ) const;

  TdfStatus solar( int timeStep, float& diffuse, float& direct, float& total ) const;

  float thermalEmissivity( int elementID, int timeStep, TdfFace face ) const;

  float thermalAbsorptivity( int elementID, int timeStep, TdfFace face ) const;

  float calculateApparentArea( int elementID,
                               float azimuth,
                               float zenith,
                               float heading,
                               TdfFace face = Front,
                               TdfAccuracy accuracy = UseSolnParam );
  float calculatePatchApparentArea( int patchID,
                                    float azimuth,
                                    float zenith,
                                    float heading,
                                    TdfFace face = Front,
                                    TdfAccuracy accuracy = UseSolnParam );

  TdfStatus calculateViewFactors( TdfAccuracy accuracy = UseSolnParam );


  //************************
  // Signature data access *
  //************************

  // Paint Data
  TdfStatus readPaintFile( const char* paintFileName );
  TdfStatus addPaint( int paintID, const TdfPaint& paint );
  TdfStatus changePaint( int paintID, const TdfPaint& paint );
  TdfStatus paint( int paintID, TdfPaint& paint ) const;
  int numberOfPaints() const;
  int paintID( int index ) const;
  bool validPaintID( int paintID ) const;
  int nextAvailablePaintID() const;
  const char* paintName( int paintID ) const;


  // Signature solution parameters
  TdfStatus setSignatureSolutionParameters( const TdfSigSolutionParam& param );
  TdfStatus signatureSolutionParameters( TdfSigSolutionParam& param ) const;


  // Signature results - retrieve only
  TdfStatus readSignatureResults();
  TdfStatus clearSignatureResults();
  int radianceBandCount() const;
  bool validRadianceBandIndex( int radBandIndex ) const;
  TdfStatus radianceBand( int radBandIndex, float& lowerWaveLen, float& upperWaveLen ) const;

  int signatureTimeStepCount( int radBandIndex ) const;
  bool validSignatureTimeIndex( int radBandIndex, int timeStepIndex ) const;
  double signatureTime( int radBandIndex, int timeStepIndex ) const;
  bool validSignatureTime( int radBandIndex, double time ) const;

  float radianceFace( int elementID,
                      int radBandIndex,
                      int timeStepIndex,
                      TdfFace face = Front ) const;
  float radiance( int elementID, int radBandIndex, int timeStepIndex, TdfFace face = Front ) const;
  float radianceNoGeom( NoGeomEntity entity,
                        int radBandIndex,
                        int timeStepIndex,
                        int partID = InvalidID ) const;
  float radiance( NoGeomEntity entity,
                  int radBandIndex,
                  int timeStepIndex,
                  int partID = InvalidID ) const;
  float patchRadiance( int patchID,
                       int radBandIndex,
                       int timeStepIndex,
                       TdfFace face = Front ) const;
  float averagePartRadiance( int partID,
                             int radBandIndex,
                             int timeStepIndex,
                             TdfFace face = Front ) const;
  TdfStatus radiancePartResults( int partID,
                                 int radBandIndex,
                                 int timeStepIndex,
                                 float& minRad,
                                 float& maxRad,
                                 float& aveRad,
                                 TdfFace face = Front ) const;
  float apparentTemperatureFace( int elementID,
                                 int radBandIndex,
                                 int timeStepIndex,
                                 TdfFace face = Front ) const;
  float apparentTemperature( int elementID,
                             int radBandIndex,
                             int timeStepIndex,
                             TdfFace face = Front ) const;
  float apparentTemperatureNoGeom( NoGeomEntity entity,
                                   int radBandIndex,
                                   int timeStepIndex,
                                   int partID = InvalidID ) const;
  float apparentTemperature( NoGeomEntity entity,
                             int radBandIndex,
                             int timeStepIndex,
                             int partID = InvalidID ) const;
  float patchApparentTemperature( int patchID,
                                  int radBandIndex,
                                  int timeStepIndex,
                                  TdfFace face = Front ) const;
  float averagePartApparentTemperature( int partID,
                                        int radBandIndex,
                                        int timeStepIndex,
                                        TdfFace face = Front ) const;
  TdfStatus apparentTemperaturePartResults( int partID,
                                            int radBandIndex,
                                            int timeStepIndex,
                                            float& minTemp,
                                            float& maxTemp,
                                            float& aveTemp,
                                            TdfFace face = Front ) const;

  static void setVerboseMode( TdfVerboseMode mode );
  static TdfVerboseMode verboseMode();


  // GUI display scales
  TdfStatus setThermalDisplayScale( float minTemp, float maxTemp );
  TdfStatus thermalDisplayScale( float& minTemp, float& maxTemp ) const;

  TdfStatus setRadianceDisplayScale( float minRad, float maxRad );
  TdfStatus radianceDisplayScale( float& minRad, float& maxRad ) const;

  TdfStatus setApparentTemperatureDisplayScale( float minTemp, float maxTemp );
  TdfStatus apparentTemperatureDisplayScale( float& minTemp, float& maxTemp ) const;

  // Thermal Link functions
  TdfStatus addThermalLink( int linkID, const TdfThermalLink& link );
  TdfStatus changeThermalLink( int linkID, const TdfThermalLink& link );
  TdfStatus clearThermalLinks();
  TdfStatus thermalLink( int linkID, TdfThermalLink& link ) const;
  int numberOfThermalLinks() const;
  int thermalLinkID( int index ) const;
  bool validThermalLinkID( int linkID ) const;
  int nextAvailableThermalLinkID() const;

  // Pyranometer Location functions
  TdfStatus addPyranometerLocation( int locationID, const TdfPyranometerLocation& loc );
  TdfStatus changePyranometerLocation( int locationID, const TdfPyranometerLocation& loc );
  TdfStatus clearPyranometerLocations();
  TdfStatus pyranometerLocation( int locationID, TdfPyranometerLocation& loc ) const;
  int numberOfPyranometerLocations() const;
  int pyranometerLocationID( int index ) const;
  bool validPyranometerLocationID( int locationID ) const;
  int nextAvailablePyranometerLocationID() const;

  // Thermal Probe functions - retrieve only
  TdfStatus thermalProbe( int probeID, TdfThermalProbe& probe ) const;
  int numberOfThermalProbes() const;
  int thermalProbeID( int index ) const;
  bool validThermalProbeID( int probeID ) const;


  // User Routine functions
  TdfStatus addUserRoutine( int routineID, const TdfExternalRoutine& routine );
  TdfStatus userRoutine( int routineID, TdfRoutineType, TdfExternalRoutine& routine ) const;
  int numberOfUserRoutines() const;
  int numberOfUserRoutines( TdfRoutineType type ) const;
  int userRoutineID( int routineIdx, TdfRoutineType type ) const;
  bool validUserRoutineID( int routineID, TdfRoutineType type ) const;
  int nextAvailableUserRoutineID( TdfRoutineType type ) const;

  TdfStatus changeUserRoutineLibraryPath( const char* libraryName,
                                          const char* pathToUse,
                                          const char* extensionToUse = 0,
                                          TdfLibraryPrefixChange prefix = TdfNoPrefixChange,
                                          int* nLibsModified = 0 );

  // Element level boundary condition data (imported convection)
  TdfStatus addConvectionRecord( const TdfConvectionRecord& record, int* newRecordIndex );
  TdfStatus changeConvectionRecord( int index,
                                    const TdfConvectionRecord& record,
                                    int* newRecordIndex );
  TdfStatus convectionRecord( int index, TdfConvectionRecord& record );

  TdfStatus addConvectionVariableType( int curveID, TdfCurveType type, const std::string name );
  TdfStatus changeConvectionVariableType( int index,
                                          int curveID,
                                          TdfCurveType type,
                                          const std::string name );
  TdfStatus convectionVariableType( int index,
                                    int& curveID,
                                    TdfCurveType& type,
                                    std::string& name );
  void clearAllConvectionVariableTypes();
  int numberOfConvectionVariableTypes();

  void clearAllConvectionRecords();
  int numberOfConvectionRecords();
  bool validConvectionRecordIndex( int index );
  int convectionRecordIndex( double timeOrSpeed );
  int convectionRecordIndex( const std::vector<double>& values );

  TdfStatus setImportedHCoefficientScaling( TdfImportedConvectionInputType inputType,
                                            const TdfProperty& property );
  TdfStatus importedHCoefficientScaling( TdfImportedConvectionInputType inputType,
                                         TdfProperty& property ) const;
  TdfStatus setImportedFluidTemperatureScaling( TdfImportedConvectionInputType inputType,
                                                const TdfProperty& property );
  TdfStatus importedFluidTemperatureScaling( TdfImportedConvectionInputType inputType,
                                             TdfProperty& property ) const;
  TdfStatus setImportedConvectionScalingReference( double scalingReference );
  TdfStatus importedConvectionScalingReference( double& scalingReference );

  // Element level boundary condition data (imported texture data)
  TdfStatus textureMaterial( int textureMaterialID, TdfTextureMaterial& mtl ) const;
  TdfStatus changeTextureMaterial( int textureMaterialID, const TdfTextureMaterial& mtl );
  int numberOfTextureMaterials() const;
  int textureMaterialID( int textureMaterialIndex ) const;
  bool validTextureMaterialID( int textureMaterialID ) const;

  //
  // Deprecated functions
  //
  // Use calculateApparentArea() instead
  float apparentArea( int elementID,
                      float azimuth,
                      float zenith,
                      float heading,
                      TdfFace face = Front );
  // End deprecated functions

  friend class TdfSkyGridViewFactors;

protected:
  TdfIoData* internalData() const;
  float apparentArea( int elemID,
                      float azimuth,
                      float zenith,
                      float heading,
                      TdfFace face,
                      TdfAccuracy accuracy,
                      const char* fnName );
  void apparentAreaSubdivisions( TdfAccuracy accuracy,
                                 const char* fnName,
                                 int& nSubdiv,
                                 bool& subdiv );

protected:
  TdfIO( TAI_INTERNAL_SKIP );
  void setInternalPointer( void* src );

private:
  TdfIOPrivate* vData;

private:
  void init( const char* materialDatabase, const char* centralMaterialDatabase );

  /*! Disabled copy constructor */
  TdfIO( const TdfIO& );
  /*! Disabled assignment operator */
  TdfIO& operator=( const TdfIO& );
};


/*!
 * \example advec-case1.cpp
 * <b>Exercises some of the tdfio functions that support advection.</b>
 */

/*!
 * \example appareas.cpp
 * <b>Retrieves apparent areas from a tdf file.</b>
 */

/*!
 * \example assembly.cpp
 * <b>Example of adding assemblies to the tdf file.</b>
 */

/*!
 * \example assemblyelement.cpp
 * <b>Retrieves assembly info from a tdf file.</b>
 */

/*!
 * \example cfd-tube.cpp
 * <b>Makes a tube and applies specific CFD inputs (H/Tf/Velocity) to each element.</b>
 */

/*!
 * \example condrule.cpp
 * <b>Retrieves the part conduction rules from a tdf file.</b>
 */

/*!
 * \example convrecord.cpp
 * <b> Reads data from a TDF file, creates a convection record,</b><br>
 * <b> sets variables for each element, copies the record and </b><br>
 * <b> changes the values, and prints values to sdtout.</b>
 */

/*!
 * \example dumpsig.cpp
 * <b>Retrieves signature results from a tdf file.</b>
 */

/*!
 * \example dumpthermal.cpp
 * <b>Retrieves thermal results from a tdf file.</b>
 */

/*!
 * \example environment.cpp
 * <b>Retrieves environment data from a tdf file.</b><br>
 * <b>Modifies the environment data of a tdf file.</b>
 */

/*!
 * \example exhauststream.cpp
 * <b>This example demonstrates accessing, modifying, and creating Exhaust
 * model parts using the TdfIO API.</b>
 */

/*!
 * \example matlsurf.cpp
 * <b> Retrieves the material and surface condition data from a TDF file. </b>
 * <br>
 * Depending on the command line options specified, this example will also
 * add two materials and surface conditions to the TDF file, then add a
 * part that uses those materials and surface conditions.
 */

/*!
 * \example mesh.cpp
 * <b> Retrieves the mesh data from a TDF file. </b>
 */

/*!
 * \example modelinfo.cpp
 * <b>Retrieves general model information from a tdf file.</b>
 */

/*!
 * \example paint.cpp
 * <b> Retrieves the paint data from a TDF file. </b><br>
 * Depending on the command line options specified, this example will also
 * add 2 paints to the TDF file, then add a part that uses those paints.
 */

/*!
 * \example paintable.cpp
 * <b> Retrieves the paintable parts from a model.</b>
 */

/*!
 * \example paintall.cpp
 * <b> Paints all the parts in a tdf the same paint.</b>
 */

/*!
 * \example part.cpp
 * <b>Retrieves part data from a tdf file.</b><br>
 * <b>Modifies the part data of a tdf file.</b>
 */

/*!
 * \example readresults.cpp
 * <b>Retrieves thermal results from two Tdf files.</b><br>
 * The two Tdf files need to have the same geometry, as it reads results from
 * the second file without reading its geometry.
 */

/*!
 * \example rescale.cpp
 * <b>Scales the geometry in a tdf file.</b><br>
 */

/*!
 * \example scenario.cpp
 * <b>Retrieves scenario data from a tdf file.</b><br>
 * <b>Modifies the scenario data of a tdf file.</b>
 */

/*!
 * \example sigparam.cpp
 * <b>Retrieves signature solution parameter data from a tdf file.</b><br>
 * <b>Modifies the signature solution parameter data of a tdf file.</b>
 */

/*!
 * \example skyexample.cpp
 * <b>Demonstrates the use of the Tdf sky grid and directional sky classes </b>
 */

/*!
 * \example solnparam.cpp
 * <b>Retrieves solution parameter data from a tdf file.</b><br>
 * <b>Modifies the solution parameter data of a tdf file.</b>
 */

/*!
 * \example tet.cpp
 * <b>Creates a tdf file containing a tetrahedron.</b>
 */

/*!
 * \example textures.cpp
 * <b>Modifies the texture material data of a tdf file. Refer to </b><br>
 * <b>sample-mapping.txt file for example of the mapping file format.</b><br>
 */

/*!
 * \example thermallink.cpp
 * <b>Creates a few plates that have thermal links between each other.</b>
 */

/*!
 * \example thickness.cpp
 * <b>Creates a plate that has varying layer thicknesses on the second layer.</b>
 */

/*!
 * \example vfcalc.cpp
 * <b>Computes the view factors for a model in a tdf file.</b>
 */

/*!
 * \example viewfactors.cpp
 * <b>Retrieves view factors from a tdf file.</b>
 */

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------*/
/*!
 * \brief Default constructor for TdfIO
 *
 * \par NOTE
 *   This constructor does not read any material database files, so
 *   only the default materials will be available.
 *
 * \sa TdfIO::TdfIO(const char *, const char *),
 *     TdfIO::TdfIO(TdfApplication, const char *)
 */
inline TdfIO::TdfIO()
{
  vData = TdfIO_Constructor();
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Constructor for TdfIO which reads a material database file.
 *
 * \param materialDatabase The name of the (local) material
 *        database file that should be read. If this argument is
 *        specified as a NULL pointer, then no local material
 *        database will be read.
 *
 * \param centralMaterialDatabase The name of the central material database
 *        file that should be read. (This is an optional argument - if it
 *        is not specified, or is specified as a NULL pointer, then no
 *        central material database will be read.)
 *
 * \sa TdfIO::TdfIO(),
 *     TdfIO::TdfIO(TdfApplication, const char *)
 */
inline TdfIO::TdfIO( const char* materialDatabase, const char* centralMaterialDatabase )
{
  vData = TdfIO_Constructor1( materialDatabase, centralMaterialDatabase );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Constructor for TdfIO which reads the material database file(s)
 *        for the specified application (if they are available).
 *
 * \par NOTE
 *   This constructor is not available under Windows (tm).  It uses the
 *   material database file in the user's home directory, which is
 *   written by the specified application.
 *
 * \param app  Name of the application that wrote the material database file.
 *             The default location of the database file will be used to
 *             find the file.
 *
 * \param centralMaterialDatabase The name of the central material database
 *        file that should be read. (This is an optional argument - if it
 *        is not specified, or is specified as a NULL pointer, then no
 *        central material database will be read.)
 *
 * \sa TdfIO::TdfIO(),
 *     TdfIO::TdfIO(const char *, const char *)
 */
inline TdfIO::TdfIO( TdfApplication app, const char* centralMaterialDatabase )
{
  vData = TdfIO_Constructor2( app, centralMaterialDatabase );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Destructor for TdfIO
 */
inline TdfIO::~TdfIO()
{
  TdfIO_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::readFile
 */
/*!
 * \brief Reads the contents of a tdf file.
 *
 * \param fileName The name of the file to be read.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::readFile( const char* fileName )
{
  return static_cast<TDF::TdfStatus>( TdfIO_readFile( vData, fileName ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::writeFile
 */
/*!
 * \brief Writes the contents of a TdfIO class to a tdf file.
 *
 * Writes the contents of a TdfIO class to a tdf file to the most recent
 * version supported by the current TdfIO library.
 *
 * \param fileName The name of the file to be written.
 *
 * \bug Due to a bug in the implementation of this function, an existing
 *      Tdf file that contains results cannot be saved with a different
 *      name without losing the results in the file.  To preserve the
 *      results, the file must be written with the same name, then manually
 *      copied or renamed to the new name.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::writeFile( const char* fileName )
{
  return static_cast<TDF::TdfStatus>( TdfIO_writeFile( vData, fileName ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::archiveFile()
 */
/*!
 * \brief Archives the contents of a TdfIO class to a tdf file.
 *
 *  Archives (saves without results) the contents of a TdfIO class to a tdf
 *  file of a user-specified version.
 *
 * \param fileName The name of the file to be written.
 * \param version  Version of the new file being written.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::archiveFile( const char* fileName,
                                          const TDF::TdfVersionNumber& version )
{
  return static_cast<TDF::TdfStatus>( TdfIO_archiveFile( vData, fileName, version ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::isLockEngaged
 */
/*!
 * \brief This function queries the current lock state.
 *
 * \return Returns true if both a password is defined to the
 *         model, and that password has not been matched yet.
 */
inline bool TdfIO::isLockEngaged() const
{
  return TaiIntToBool( TdfIO_isLockEngaged( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::isLockDisengaged
 */
/*!
 * \brief This function queries the current lock state.
 *
 * \return Returns true if both a password is defined to the
 *         model, and that password has been matched.
 */
inline bool TdfIO::isLockDisengaged() const
{
  return TaiIntToBool( TdfIO_isLockDisengaged( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::unlockPassword
 */
/*!
 * \brief This function attempts to unlock the password and
 *        updates the lock state accordingly.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::unlockPassword( const char* password )
{
  return static_cast<TDF::TdfStatus>( TdfIO_unlockPassword( vData, password ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setPassword
 */
/*!
 * \brief This function attempts to set the password, whether it be
 *        a changed password for a locked model or a new password for
 *        an unlocked model. The lock state is updated accordingly.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::setPassword( const char* password )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setPassword( vData, password ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::version
 */
/*!
 * \brief  Retrieves the version of the TdfIO library.
 *
 *  This function retrieves the version number of the TdfIO library.
 *  The version numbers are broken into 3 sections, major, minor, and
 *  modification.  Version 2022.1.0 would have the following return values:
 *  - major  2022
 *  - minor  1
 *  - modification ".0"
 *
 *  The following code will build up the version number as it appears
 *  in the application Help About dialog:
 *
 * \if CppDoc
 *   \code sprintf( versionStr, "%d.%d%s", major, minor, mod ); \endcode
 *
 *   \param major    Return value.  The major version number
 *   \param minor    Return value.  The minor version number
 *   \param mod      Return value.  The version modification string.  This
 *                   pointer must point to allocated storage, as a simple
 *                   strncpy() is done to copy the modification string into
 *                   this parameter.
 *   \param modSize  Number of characters that are available in the mod
 *                   parameter string.  This parameter is used to help
 *                   prevent memory overwrite errors.  This indicates the
 *                   maximum number of characters that will be written to
 *                   the mod parameter.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \verbatim versionStr = "{:d}".format( major ) + ".{:d}".format( minor ) + mod
     \endverbatim
 *
 *   \return  Returns list [major, minor, mod]
 *            - major: The major version number
 *            - minor: The minor version number
 *            - mod:   The version modification string
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  modelVersionInfoFromFile()
 */
inline TDF::TdfStatus TdfIO::version( int& major, int& minor, char* mod, int modSize )
{
  return static_cast<TDF::TdfStatus>( TdfIO_version( &major, &minor, mod, modSize ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::modelVersionNumber
 */
/*!
 * \brief  Retrieves the version of the Tdf model that was opened
 *
 *  This function retrieves the version number of the application that
 *  wrote the last opened Tdf file.
 *  The version is one of the TDF::TdfVersionNumber enumeration values.
 *
 * \return  Returns a TDF::TdfVersionNumber upon successful completion.
 *          Returns Tdf::NTdfVersionNumbers to indicate a failure occurred.
 *
 * \sa  archiveFile()
 */
inline TDF::TdfVersionNumber TdfIO::modelVersionNumber() const
{
  return static_cast<TDF::TdfVersionNumber>( TdfIO_modelVersion( vData ) );
}
/*!
 * \deprecated  See TdfIO::modelVersionNumber()
 */
inline TDF::TdfVersionNumber TdfIO::modelVersion() const
{
  return modelVersionNumber();
}

/*----------------------------------------------------------------------
 *  TdfIO::modelVersionNumberFromFile
 */
/*!
 * \brief  Retrieves the version of the Tdf model that was opened
 *
 *  This function retrieves the version number of the application that
 *  wrote the last opened Tdf file.
 *  The version is one of the TDF::TdfVersionNumber enumeration values.
 *
 * \param filename Name of the Tdf file to retrieve the version from.
 *
 * \return  Returns a TDF::TdfVersionNumber upon successful completion.
 *          Returns Tdf::NTdfVersionNumbers to indicate a failure occurred.
 *
 * \sa  archiveFile()
 */
inline TDF::TdfVersionNumber TdfIO::modelVersionNumberFromFile( const char* filename )
{
  return static_cast<TDF::TdfVersionNumber>( TdfIO_modelVersion1( filename ) );
}
/*!
 * \deprecated  See TdfIO::modelVersionNumberFromFile()
 */
inline TDF::TdfVersionNumber TdfIO::modelVersion( const char* filename )
{
  return TdfIO::modelVersionNumberFromFile( filename );
}

/*----------------------------------------------------------------------
 *  TdfIO::modelVersionInfo
 */
/*!
 * \brief  Retrieves the version of the Tdf model that was opened
 *
 *  This function retrieves the version number of the application that
 *  wrote the last opened Tdf file.
 *  The version numbers are broken into 3 sections, major, minor, and
 *  modification.  Version 2022.1.0 would have the following return values:
 *   - major:  2022
 *   - minor:  1
 *   - modification: ".0"
 *
 *  The following code will build up the version number as it appears
 *  in the application Help About dialog:
 *
 * \if CppDoc
 *   \code sprintf( versionStr, "%d.%d%s", major, minor, mod ); \endcode
 *
 *  \param major    Return value.  The major version number
 *  \param minor    Return value.  The minor version number
 *  \param mod      Return value.  The version modification string.  This
 *                  pointer must point to allocated storage, as a simple
 *                  strncpy() is done to copy the modification string into
 *                  this parameter.
 *  \param modSize  Number of characters that are available in the mod
 *                  parameter string.  This parameter is used to help
 *                  prevent memory overwrite errors.  This indicates the
 *                  maximum number of characters that will be written to
 *                  the mod parameter.
 *
 *  \return  Returns TDF::Success upon successful completion.
 *           Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \verbatim versionStr = "{:d}".format( major ) + ".{:d}".format( minor ) + mod
     \endverbatim
 *
 *   \return  Returns list [major, minor, mod]
 *            - major: The major version number
 *            - minor: The minor version number
 *            - mod:   The version modification string
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  readFile(), modelVersionInfoFromFile()
 */
inline TDF::TdfStatus TdfIO::modelVersionInfo( int& major,
                                               int& minor,
                                               char* mod,
                                               int modSize ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_modelVersion2( vData, &major, &minor, mod, modSize ) );
}
/*!
 * \deprecated  See TdfIO::modelVersionInfo()
 */
inline TDF::TdfStatus TdfIO::modelVersion( int& major, int& minor, char* mod, int modSize ) const
{
  return modelVersionInfo( major, minor, mod, modSize );
}

/*----------------------------------------------------------------------
 *  TdfIO::modelVersionInfoFromFile()
 */
/*!
 * \brief  Retrieves the version of the specified Tdf model
 *
 *  This function retrieves the version number of the application that
 *  wrote the specified Tdf file.  A TdfIO::read() call is not required.
 *
 *  The version numbers are broken into 3 sections, major, minor, and
 *  modification.  Version 2022.1.0 would have the following return values:
 *    - major:  2022
 *    - minor:  1
 *    - modification: ".0"
 *
 *  The following code will build up the version number as it appears
 *  in the application Help About dialog:
 *
 * \if CppDoc
 *   \code sprintf( versionStr, "%d.%d%s", major, minor, mod ); \endcode
 * \elseif PyDoc
 *   \verbatim versionStr = "{:d}".format( major ) + ".{:d}".format( minor ) + mod
     \endverbatim
 * \endif
 *
 * \param fileName Name of the Tdf file to retrieve the version from.
 * \if CppDoc
 *   \param major    Return value.  The major version number
 *   \param minor    Return value.  The minor version number
 *   \param mod      Return value.  The version modification string.  This
 *                   pointer must point to allocated storage, as a simple
 *                   strncpy() is done to copy the modification string into
 *                   this parameter.
 *   \param modSize  Number of characters that are available in the mod
 *                   parameter string.  This parameter is used to help
 *                   prevent memory overwrite errors.  This indicates the
 *                   maximum number of characters that will be written to
 *                   the mod parameter.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [major, minor, mod]
 *            - major: The major version number
 *            - minor: The minor version number
 *            - mod:   The version modification string
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  readFile(), modelVersionInfo()
 */
inline TDF::TdfStatus TdfIO::modelVersionInfoFromFile( const char* fileName,
                                                       int& major,
                                                       int& minor,
                                                       char* mod,
                                                       int modSize )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_modelVersion3( fileName, &major, &minor, mod, modSize ) );
}
/*!
 * \deprecated  See TdfIO::modelVersionInfoFromFile()
 */
inline TDF::TdfStatus TdfIO::modelVersion( const char* fileName,
                                           int& major,
                                           int& minor,
                                           char* mod,
                                           int modSize )
{
  return TdfIO::modelVersionInfoFromFile( fileName, major, minor, mod, modSize );
}

/*---------------------------------------------------------------------
 *       TdfIO::modelContainsFeaturesUnsupportedByDistributedSolver()
 */
/*!
 * \brief This function determines whether the opened model contains any
 *        features that are not supported by the distributed solver.  A
 *        TdfIO::read() call is expected.
 *
 * \if CppDoc
 *   \param msg      Return value.  A description of the problems (if any) that
 *                   prevent the model from being run with distributed.  This
 *                   pointer must point to allocated storage, as a simple
 *                   strncpy() is done to copy the modification string into this
 *                   parameter.  If the description is too large to fit, the
 *                   string "[truncated]" will be placed at the end (unless
 *                   msgSize < 12)
 *   \param msgSize  Number of characters that are available in the msg
 *                   parameter string.  This parameter is used to help
 *                   prevent memory overwrite errors.  This indicates the
 *                   maximum number of characters that will be written to
 *                   the mod parameter.
 *
 *   \return  Returns true if the model contains any unsupported distributed
 *            solver features; false otherwise
 * \elseif PyDoc
 *   \return  Returns list [isUnsupported, msg]
 *            - isUnsupported: true if the model contains any unsupported
 *                             distributed solver features; false otherwise
 *            - msg: A description of the problems (if any) that
 *                   prevent the model from being run with distributed.
 * \endif
 */
inline bool TdfIO::modelContainsFeaturesUnsupportedByDistributedSolver( char* msg,
                                                                        int msgSize ) const
{
  return TaiIntToBool(
    TdfIO_modelContainsFeaturesUnsupportedByDistributedSolver( vData, msg, msgSize ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addVertex
 */
/*!
 * \brief Adds a vertex to a TdfIO class using an array of values.
 *
 * \param vertexID  ID number for the vertex (must be >= 0)
 * \param vertex    An array of length 3 that holds x, y, and z
 *                  positions for the vertex.  The vertex positions
 *                  are in units of meters.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addVertex(int, float, float, float), addPart(), addElement(),
 *     changeVertex()
 *
 * \warning This function may print error messages to stderr.
 */
inline TDF::TdfStatus TdfIO::addVertex( int vertexID, const float* vertex )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addVertex( vData, vertexID, vertex ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addVertex
 */
/*!
 * \brief Adds a vertex to a TdfIO class given separate x, y, and z values.
 *
 * \param vertexID  ID number for the vertex (must be >= 0)
 * \param x         The x position for the vertex.  (meters)
 * \param y         The y position for the vertex.  (meters)
 * \param z         The z position for the vertex.  (meters)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addVertex(int, float*)
 *
 * \warning This function may print error messages to stderr.
 */
inline TDF::TdfStatus TdfIO::addVertex( int vertexID, float x, float y, float z )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addVertex1( vData, vertexID, x, y, z ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::vertex
 */
/*!
 * \brief Retrieves data for the specified vertex.
 *
 * \param vertexID  The ID of the vertex.
 * \if CppDoc
 *   \param x  Return value.  The x position for the vertex. (meters)
 *   \param y  Return value.  The y position for the vertex. (meters)
 *   \param z  Return value.  The z position for the vertex. (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [x, y, z]
 *            - x: the x position for the vertex. (meters)
 *            - y: the y position for the vertex. (meters)
 *            - z: the z position for the vertex. (meters)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addVertex(), changeVertex()
 */
inline TDF::TdfStatus TdfIO::vertex( int vertexID, float& x, float& y, float& z ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_vertex( vData, vertexID, &x, &y, &z ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeVertex
 */
/*!
 * \brief  Changes the coordinates of the specified vertex
 *
 *  This function changes the x,y,z coordinates of the specified vertex.
 *  Care must be taken when using this function, as a Tdf model can be
 *  rendered invalid if elements are non-planar (which will happen if
 *  only a single vertex is moved).
 *
 * \param vertexID   Id of the vertex to change
 * \param x          X coordinate to use for the vertex, meters
 * \param y          Y coordinate to use for the vertex, meters
 * \param z          Z coordinate to use for the vertex, meters
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addVertex(), vertex(), vertexID()
 */
inline TDF::TdfStatus TdfIO::changeVertex( int vertexID, float x, float y, float z )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changeVertex( vData, vertexID, x, y, z ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::vertexID
 */
/*!
 * \brief  Converts a 0-based index into a vertex ID
 *
 *  If a vertex with the specified index is available, the id associated
 *  with that vertex is returned. The vertex IDs will be returned in the
 *  order the vertices were added.
 *
 * \param index  0-based index to convert to an id
 *
 * \return  Returns the vertex id.  If the index is out of range,
 *          TDF::InvalidID is returned.
 *
 * \sa  elementID(), partID()
 */
inline int TdfIO::vertexID( int index ) const
{
  return TdfIO_vertexID( vData, index );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Checks if the specified vertex ID is valid.
 *
 * \param vertexID  The ID of the vertex to be checked.
 *
 * \return  Returns true if the ID is valid and false if it isn't valid.
 */
inline bool TdfIO::validVertexID( int vertexID ) const
{
  return TaiIntToBool( TdfIO_validVertexID( vData, vertexID ) );
}

/*---------------------------------------------------------------------
 *       TdfIO::nextAvailableVertexID()
 */
/*!
 * \brief Retrieves the next unused ID for adding a new vertex.
 *
 * \return  The next available vertex ID.
 */
inline int TdfIO::nextAvailableVertexID() const
{
  return TdfIO_nextAvailableVertexID( vData );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the number of vertices in the model.
 *
 * \return  Returns the number of vertices in the model.
 */
inline int TdfIO::numberOfVertices() const
{
  return TdfIO_numberOfVertices( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::addElement
 */
/*!
 * \brief Adds an element to the TdfIO class.
 *
 * When finished adding elements to parts, make sure to run
 * elementChangesComplete() before making any changes to part
 * boundary conditions.
 *
 * \param elementID   ID number for the element (must be >= 0)
 * \param partID      ID number for the part that this element belongs to.
 *                    <b>The part must be added using addPart() prior to
 *                    calling addElement().</b>
 * \if CppDoc
 *   \param nVertices   The number of vertices that this element has.
 *                      (maximum of 8)
 * \endif
 * \param vertex      An array of ID numbers for the vertices that this
 *                    element has.  The surface normal of the element
 *                    is derived from the ordering of the vertices using
 *                    the right-hand rule.
 *                    <b>All of the vertices for this element must be added
 *                    using addVertex() prior to calling addElement().</b>
 * \param isVolume    Flag indicating if the element is a solid(Volume) element.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addVertex(), addPart(),
 *     addElement(int, int, int, int, int),
 *     addElement(int, int, int, int, int, int),
 *     addElement(int, const TdfElement &)
 *
 * \warning This function may print error messages to stderr.
 */
inline TDF::TdfStatus TdfIO::addElement( int elementID,
                                         int partID,
                                         int nVertices,
                                         const int* vertex,
                                         bool isVolume )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_addElement( vData, elementID, partID, nVertices, vertex, TaiBoolToInt( isVolume ) ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addElement
 */
/*!
 * \brief Adds a triangular element to the TdfIO class.
 *
 * When finished adding elements to parts, make sure to run
 * elementChangesComplete() before making any changes to part
 * boundary conditions.
 *
 * \param elementID   ID number for the element (must be >= 0)
 * \param partID      ID number for the part that this element belongs to.
 *                    <b>The part must be added using addPart() prior to
 *                    calling addElement().</b>
 * \param vertex1ID   ID number for the first vertex that this element has.
 * \param vertex2ID   ID number for the second vertex that this element has.
 * \param vertex3ID   ID number for the third vertex that this element has.
 *
 * \par NOTE
 *   The surface normal of the element is derived from the
 *   ordering of the vertices using the right-hand rule.
 *   <b>All of the vertices for this element must be added
 *   using addVertex() prior to calling addElement().</b>
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addVertex(), addPart(),
 *     addElement(int, int, int, int, int, int),
 *     addElement(int, const TdfElement &)
 *
 * \warning This function may print error messages to stderr.
 */
inline TDF::TdfStatus TdfIO::addElement( int elementID,
                                         int partID,
                                         int vertex1ID,
                                         int vertex2ID,
                                         int vertex3ID )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_addElement1( vData, elementID, partID, vertex1ID, vertex2ID, vertex3ID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addElement
 */
/*!
 * \brief Adds a quad element to the TdfIO class.
 *
 * When finished adding elements to parts, make sure to run
 * elementChangesComplete() before making any changes to part
 * boundary conditions.
 *
 * \param elementID   ID number for the element (must be >= 0)
 * \param partID      ID number for the part that this element belongs to.
 *                    <b>The part must be added using addPart() prior to
 *                    calling addElement().</b>
 * \param vertex1ID   ID number for the first vertex that this element has.
 * \param vertex2ID   ID number for the second vertex that this element has.
 * \param vertex3ID   ID number for the third vertex that this element has.
 * \param vertex4ID   ID number for the forth vertex that this element has.
 *
 * \par NOTE
 *   The surface normal of the element is derived from the
 *   ordering of the vertices using the right-hand rule.
 *   <b>All of the vertices for this element must be added
 *   using addVertex() prior to calling addElement().</b>
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addVertex(), addPart(),
 *     addElement(int, int, int, int, int),
 *     addElement(int, const TdfElement &)
 *
 * \warning This function may print error messages to stderr.
 */
inline TDF::TdfStatus TdfIO::addElement( int elementID,
                                         int partID,
                                         int vertex1ID,
                                         int vertex2ID,
                                         int vertex3ID,
                                         int vertex4ID )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_addElement2( vData, elementID, partID, vertex1ID, vertex2ID, vertex3ID, vertex4ID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addElement
 */
/*!
 * \brief Adds an element to the TdfIO class.
 *
 * When finished adding elements to parts, make sure to run
 * elementChangesComplete() before making any changes to part
 * boundary conditions.
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param elem       Element to add to the TdfIO class.
 *
 * \par NOTE
 *   The surface normal of the element is derived from the
 *   ordering of the vertices using the right-hand rule.
 *   <b>All of the vertices for this element must be added
 *   using addVertex() prior to calling addElement().</b>
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addVertex(), addPart(),
 *     addElement(int, int, int, int, int),
 *     addElement(int, int, int, int, int, int)
 *
 * \warning This function may print error messages to stderr.
 */
inline TDF::TdfStatus TdfIO::addElement( int elementID, const TdfElement& elem )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addElement3( vData, elementID, elem.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeElement
 */
/*!
 * \brief Sets data for the specified element.
 *
 * The data for the specified element is set by copying data from the
 * specified TdfElement class.
 *
 * If part assignments are changed, make sure to run
 * elementChangesComplete() before making any changes to part
 * boundary conditions.
 *
 * \param elementID  The ID of the element.
 * \param elem       The class that contains the element data to be set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa element(), addElement()
 */
inline TDF::TdfStatus TdfIO::changeElement( int elementID, const TdfElement& elem )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changeElement( vData, elementID, elem.vData ) );
}

/*---------------------------------------------------------------------
 *       TdfIO::elementChangesComplete()
 */
/*!
 * \brief  The TdfIO object needs to refresh information it has for parts
 *         knowing about elements and vertices. Instead of TdfIO updating
 *         this information dynamically, this information should be done
 *         once all geometry changes are complete. This function also cleans
 *         up the extra memory allocated by addElement() and addVertex().
 *
 *         Run this function once after all geometry changes and
 *         part-assignments are done.
 *
 */
inline void TdfIO::elementChangesComplete()
{
  TdfIO_elementChangesComplete( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::element
 */
/*!
 * \brief Retrieves data for the specified element.
 *
 * The data that is retrieved is copied into the specified TdfElement class.
 *
 * \param elementID  The ID of the element.
 *
 * \if CppDoc
 *   \param elem  The class that will be filled with the element data.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfElement that will be filled with the element data.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa changeElement(), addElement()
 */
inline TDF::TdfStatus TdfIO::element( int elementID, TdfElement& elem ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_element( vData, elementID, elem.vData ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the total number of elements (Shell and Volume) in the
 *        model.
 *
 * \return  Returns the total number of elements in the model.
 */
inline int TdfIO::numberOfElements() const
{
  return TdfIO_numberOfElements( vData );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the total number of shell elements in the model.
 *
 * \return  Returns the total number of shell elements in the model.
 */
inline int TdfIO::numberOfShellElements() const
{
  return TdfIO_numberOfShellElements( vData );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the total number of volume elements in the model.
 *
 * \return  Returns the total number of volume elements in the model.
 */
inline int TdfIO::numberOfVolumeElements() const
{
  return TdfIO_numberOfVolumeElements( vData );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Checks if the specified element ID is valid.
 *
 * \param elementID  The ID of the element to be checked.
 *
 * \return  Returns true if the ID is valid and false if it isn't valid.
 */
inline bool TdfIO::validElementID( int elementID ) const
{
  return TaiIntToBool( TdfIO_validElementID( vData, elementID ) );
}

/*---------------------------------------------------------------------
 *       TdfIO::nextAvailableElementID()
 */
/*!
 * \brief Retrieves the next unused ID for adding a new TdfElement.
 *
 * \return  The next available element ID.
 */
inline int TdfIO::nextAvailableElementID() const
{
  return TdfIO_nextAvailableElementID( vData );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief  Returns the element ID for the specified element index.
 *
 *  The element IDs will be returned in the order the elements were added.
 *
 * \param index  Index of the element.  ( Must be >= 0 and
 *               < TdfIO::numberOfElements() )
 *
 * \return  Returns the element ID for the specified element index.
 *          A return value less than zero indicates that the specified
 *          index was invalid.
 *
 * \sa  partID()
 */
inline int TdfIO::elementID( int index ) const
{
  return TdfIO_elementID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::elementHasBackSide
 */
/*!
 * \brief  Checks to see if the specified element has a back side
 *
 *  This function checks to see if the specified element is a two sided
 *  element.  It will only reliably work if the data that has been read
 *  from the Tdf file has thermal data with it, meaning that the model
 *  has been run through the thermal solver.
 *
 * \param elementID  ID of the element to check.  If this is not a valid
 *                   element ID, this function will return false.
 *
 * \return  Returns true if there is a back side associated with the
 *          element, false otherwise
 *
 * \sa  elementID(), elementPartID()
 */
inline bool TdfIO::elementHasBackSide( int elementID ) const
{
  return TaiIntToBool( TdfIO_elementHasBackSide( vData, elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::elementPartID
 */
/*!
 * \brief  Retrieves the part ID of the part that the element belongs to
 *
 *  This is a convenience function that retrieves the ID of the part that
 *  the specified element belongs to.  The same information can be
 *  obtained by retrieving the TdfElement via the TdfIO::element() function,
 *  but this function is a bit more efficient, especially if the part ID
 *  is the only information that is desired.
 *
 * \param elementID  ID of element to query
 *
 * \return  Returns the part ID of the part that the element belongs to.
 *          Returns TDF::InvalidID if the element does not belong to a
 *          part or an error occurs (elementID invalid)
 *
 * \sa  elementHasBackSide()
 */
inline int TdfIO::elementPartID( int elementID ) const
{
  return TdfIO_elementPartID( vData, elementID );
}

/*----------------------------------------------------------------------
 *  TdfIO::elementUTMposition
 */
/*!
 * \brief  Computes the UTM position of the element's centroid
 *
 *  This function retrieves the specified element centroid as a UTM
 *  position.  The UTM position is the Universal Transverse Mercator
 *  projection and grid system, which is a method of using rectangular
 *  coordinates to specify a position on the earth's surface.
 *
 *  The UTM zone and band, as well as the UTM position of the
 *  south-west corner of the model geometry need to be specified via the
 *  TdfEnvironment class.  This function uses that position to determine
 *  what the UTM position of the element is.
 *
 * \param elementID    ID of the element to compute UTM position of
 * \if CppDoc
 *   \param utmEasting   Return value.  UTM Easting of the element's centroid
 *   \param utmNorthing  Return value.  UTM Northing of the element's centroid
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [utmEasting, utmNorthing]
 *            - utmEasting: UTM Easting of the element's centroid
 *            - utmNorthing: UTM Northing of the element's centroid
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  TdfEnvironment::utmPosition(), TdfEnvironment::setUtmPosition(),
 *      TdfElement::centroid()
 */
inline TDF::TdfStatus TdfIO::elementUTMposition( int elementID,
                                                 double& utmEasting,
                                                 double& utmNorthing ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_elementUTMposition( vData, elementID, &utmEasting, &utmNorthing ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addVertexNormal
 */
/*!
 * \brief  Adds a vertex normal to the TdfIO class
 *
 * \param id  Id of the vertex normal to add.  This id must be >= 1.
 *            <b>NOTE: ID numbers must start at 1, be consecutive,
 *               and added in order.</b>
 * \param x   The x component of the vertex normal (meters)
 * \param y   The y component of the vertex normal (meters)
 * \param z   The z component of the vertex normal (meters)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  vertexNormal(), changeVertexNormal(), numberOfVertexNormals()
 */
inline TDF::TdfStatus TdfIO::addVertexNormal( int id, float x, float y, float z )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addVertexNormal( vData, id, x, y, z ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeVertexNormal
 */
/*!
 * \brief  Modifies the specified vertex normal
 *
 * \param id  Id of the vertex normal to change
 * \param x   The new x component of the vertex normal (meters)
 * \param y   The new y component of the vertex normal (meters)
 * \param z   The new z component of the vertex normal (meters)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  vertexNormal(), addVertexNormal(), numberOfVertexNormals()
 */
inline TDF::TdfStatus TdfIO::changeVertexNormal( int id, float x, float y, float z )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changeVertexNormal( vData, id, x, y, z ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::vertexNormal
 */
/*!
 * \brief  Retrieves the specified vertex normal
 *
 * \param id  Id of the vertex normal to retrieve
 * \if CppDoc
 *   \param x   Return value.  X component of the vertex normal. (meters)
 *   \param y   Return value.  Y component of the vertex normal. (meters)
 *   \param z   Return value.  Z component of the vertex normal. (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [x, y, z]
 *            - x:  X component of the vertex normal. (meters)
 *            - y:  Y component of the vertex normal. (meters)
 *            - z:  Z component of the vertex normal. (meters)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addVertexNormal(), numberOfVertexNormals(), validVertexNormalID()
 */
inline TDF::TdfStatus TdfIO::vertexNormal( int id, float& x, float& y, float& z ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_vertexNormal( vData, id, &x, &y, &z ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::vertexNormalID
 */
/*!
 * \brief  Converts a 0-based index into a vertex normal ID
 *
 *  If a vertex normal with the specified index is available, the id
 *  associated with the vertex normal is returned.
 *
 * \param index  0-based index to convert to an id
 *
 * \return  Returns the vertex normal id.  If the index is out of range,
 *          TDF::InvalidID is returned.
 *
 * \sa  validVertexNormalID(), numberOfVertexNormals()
 */
inline int TdfIO::vertexNormalID( int index ) const
{
  return TdfIO_vertexNormalID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validVertexNormalID
 */
/*!
 * \brief  Checks if the specified vertex normal ID is valid
 *
 * \param id  The id of the vertex normal to be checked
 *
 * \return  Returns true if the id is a valid id, false otherwise
 *
 * \sa  vertexNormalID(), numberOfVertexNormals()
 */
inline bool TdfIO::validVertexNormalID( int id ) const
{
  return TaiIntToBool( TdfIO_validVertexNormalID( vData, id ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the next unused ID for adding a new vertex normal.
 *
 * \return  The next available vertex normal ID as an integer.
 * \sa addVertexNormal()
 */
inline int TdfIO::nextAvailableVertexNormalID() const
{
  return TdfIO_nextAvailableVertexNormalID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfVertexNormals
 */
/*!
 * \brief  Retrieves the number of vertex normals in the model
 *
 * \return  Returns the number of vertex normals in the model
 *
 * \sa  validVertexNormalID(), vertexNormalID()
 */
inline int TdfIO::numberOfVertexNormals() const
{
  return TdfIO_numberOfVertexNormals( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::addUvwCoordinate
 */
/*!
 * \brief  Adds a uvw coordinate to the TdfIO class
 *
 * \param id  Id of the uvw coordinate to add.  This id must be >= 1.
 *            <b>NOTE: ID numbers must start at 1, be consecutive,
 *               and added in order.</b>
 * \param u   The u component of the uvw coordinate (meters)
 * \param v   The v component of the uvw coordinate (meters)
 * \param w   The w component of the uvw coordinate (meters)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  uvwCoordinate(), changeUvwCoordinate(), numberOfUvwCoordinates()
 */
inline TDF::TdfStatus TdfIO::addUvwCoordinate( int id, float u, float v, float w )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addUvwCoordinate( vData, id, u, v, w ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeUvwCoordinate
 */
/*!
 * \brief  Modifies the specified uvw coordinate
 *
 * \param id  Id of the uvw coordinate to change
 * \param u   The new u component of the uvw coordinate (meters)
 * \param v   The new v component of the uvw coordinate (meters)
 * \param w   The new w component of the uvw coordinate (meters)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  uvwCoordinate(), addUvwCoordinate(), numberOfUvwCoordinates()
 */
inline TDF::TdfStatus TdfIO::changeUvwCoordinate( int id, float u, float v, float w )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changeUvwCoordinate( vData, id, u, v, w ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::uvwCoordinate
 */
/*!
 * \brief  Retrieves the specified uvw coordinate
 *
 * \param id  Id of the uvw coordinate to retrieve
 * \if CppDoc
 *   \param u   Return value.  U component of the uvw coordinate. (meters)
 *   \param v   Return value.  V component of the uvw coordinate. (meters)
 *   \param w   Return value.  W component of the uvw coordinate. (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [u, v, w]
 *            - u:  U component of the uvw coordinate. (meters)
 *            - v:  V component of the uvw coordinate. (meters)
 *            - w:  W component of the uvw coordinate. (meters)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addUvwCoordinate(), numberOfUvwCoordinates(), validUvwCoordinateID()
 */
inline TDF::TdfStatus TdfIO::uvwCoordinate( int id, float& u, float& v, float& w ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_uvwCoordinate( vData, id, &u, &v, &w ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::uvwCoordinateID
 */
/*!
 * \brief  Converts a 0-based index into a uvw coordinate ID
 *
 *  If a uvw coordinate with the specified index is available, the id
 *  associated with the uvw coordinate is returned.
 *
 * \param index  0-based index to convert to an id
 *
 * \return  Returns the vertex normal id.  If the index is out of range,
 *          TDF::InvalidID is returned.
 *
 * \sa  validUvwCoordinateID(), numberOfUvwCoordinates()
 */
inline int TdfIO::uvwCoordinateID( int index ) const
{
  return TdfIO_uvwCoordinateID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validUvwCoordinateID
 */
/*!
 * \brief  Checks if the specified uvw coordinate ID is valid
 *
 * \param id  The id of the uvw coordinate to be checked
 *
 * \return  Returns true if the id is a valid id, false otherwise
 *
 * \sa  uvwCoordinateID(), numberOfUvwCoordinates()
 */
inline bool TdfIO::validUvwCoordinateID( int id ) const
{
  return TaiIntToBool( TdfIO_validUvwCoordinateID( vData, id ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the next unused ID for adding a new uvw coordinate.
 *
 * \return  The next available uvw coordinate ID as an integer.
 * \sa addUvwCoordinate()
 */

inline int TdfIO::nextAvailableUvwCoordinateID() const
{
  return TdfIO_nextAvailableUvwCoordinateID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfUvwCoordinates
 */
/*!
 * \brief  Retrieves the number of uvw coordinates in the model
 *
 * \return  Returns the number of uvw coordinates in the model
 *
 * \sa  validUvwCoordinateID(), uvwCoordinateID()
 */
inline int TdfIO::numberOfUvwCoordinates() const
{
  return TdfIO_numberOfUvwCoordinates( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::readViewFactors
 */
/*!
 * \brief Reads the view factors for the model.
 *
 *  The view factors are read from the view factor file and are stored
 *  in memory to be used by the view factor access functions.
 *
 *  A check is performed to ensure that the view factor file matches
 *  the current model.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa clearViewFactors(), skyViewFactor(), groundViewFactor()
 */
inline TDF::TdfStatus TdfIO::readViewFactors()
{
  return static_cast<TDF::TdfStatus>( TdfIO_readViewFactors( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::clearViewFactors
 */
/*!
 * \brief Frees the memory used by the view factor data that is read
 *        by readViewFactors().
 *
 * This function usually doesn't need to be called by applications for
 * the following reasons:
 * \arg The view factor data is freed each time readViewFactors() is called.
 * \arg The view factor data is freed in the TdfIO destructor.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa readViewFactors()
 */
inline TDF::TdfStatus TdfIO::clearViewFactors()
{
  return static_cast<TDF::TdfStatus>( TdfIO_clearViewFactors( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::skyViewFactor
 */
/*!
 * \brief Retrieves the view factor from the specified element to the sky.
 *
 * The view factors must be read using the function readViewFactors()
 * prior to calling this function.
 *
 * The environment type must be TdfEnvironment::Natural to obtain sky
 * view factors.
 *
 * \param elementID  The ID of the specified element.
 * \if CppDoc
 *   \param vf       Return value. The view factor from the specified
 *                   element to the sky.
 * \endif
 * \param face       If face is TDF::Front, the view factor for the front
 *                   side of the element will be returned.  If face
 *                   is TDF::Back, the view factor for the back side of the
 *                   element will be returned (TDF::Back is only applicable
 *                   with two sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the view factor from the specified element to the sky.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa readViewFactors(), groundViewFactor()
 */
inline TDF::TdfStatus TdfIO::skyViewFactor( int elementID, float& vf, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_skyViewFactor( vData, elementID, &vf, face ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::groundViewFactor
 */
/*!
 * \brief Retrieves the view factor from the specified element to the ground.
 *
 * The view factors must be read using the function readViewFactors()
 * prior to calling this function.
 *
 * The environment type must be TdfEnvironment::Natural to obtain ground
 * view factors.
 *
 * \param elementID  The ID of the specified element.
 * \if CppDoc
 *   \param vf       Return value. The view factor from the specified
 *                   element to the ground.
 * \endif
 * \param face       If face is TDF::Front, the view factor for the front
 *                   side of the element will be returned.  If face
 *                   is TDF::Back, the view factor for the back side of the
 *                   element will be returned (TDF::Back is only applicable
 *                   with two sided elements).
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the view factor from the specified element to the ground.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa readViewFactors(), skyViewFactor()
 */
inline TDF::TdfStatus TdfIO::groundViewFactor( int elementID, float& vf, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_groundViewFactor( vData, elementID, &vf, face ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchSkyViewFactor
 */
/*!
 * \brief Retrieves the view factor from the specified patch to the sky.
 *
 * The view factors must be read using the function readViewFactors()
 * prior to calling this function.
 *
 * The environment type must be TdfEnvironment::Natural to obtain sky
 * view factors.
 *
 * \param patchID  The ID of the specified patch.
 * \if CppDoc
 *   \param vf       Return value. The view factor from the specified
 *                   patch to the sky.
 * \endif
 * \param face       If face is TDF::Front, the view factor for the front
 *                   side of the patch will be returned.  If face
 *                   is TDF::Back, the view factor for the back side of the
 *                   patch will be returned (TDF::Back is only applicable
 *                   with two sided patchs).
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the view factor from the specified patch to the sky.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa readViewFactors(), patchGroundViewFactor(), skyViewFactor()
 */
inline TDF::TdfStatus TdfIO::patchSkyViewFactor( int patchID, float& vf, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_patchSkyViewFactor( vData, patchID, &vf, face ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchGroundViewFactor
 */
/*!
 * \brief Retrieves the view factor from the specified patch to the ground.
 *
 * The view factors must be read using the function readViewFactors()
 * prior to calling this function.
 *
 * The environment type must be TdfEnvironment::Natural to obtain ground
 * view factors.
 *
 * \param patchID    The ID of the specified patch.
 * \if CppDoc
 *   \param vf       Return value. The view factor from the specified
 *                   patch to the ground.
 * \endif
 * \param face       If face is TDF::Front, the view factor for the front
 *                   side of the patch will be returned.  If face
 *                   is TDF::Back, the view factor for the back side of the
 *                   patch will be returned (TDF::Back is only applicable
 *                   with two sided patchs).
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the view factor from the specified patch to the ground.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa readViewFactors(), patchSkyViewFactor(), groundViewFactor()
 */
inline TDF::TdfStatus TdfIO::patchGroundViewFactor( int patchID, float& vf, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_patchGroundViewFactor( vData, patchID, &vf, face ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the number of patches in the model.
 *
 * \return  Returns the number of patches in the model.
 */
inline int TdfIO::numberOfPatches() const
{
  return TdfIO_numberOfPatches( vData );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Checks if the specified patch ID is valid.
 *
 * \param patchID  The ID of the patch to be checked.
 *
 * \return  Returns true if the ID is valid and false if it isn't valid.
 */
inline bool TdfIO::validPatchID( int patchID ) const
{
  return TaiIntToBool( TdfIO_validPatchID( vData, patchID ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief  Returns the patch ID for the specified patch index.
 *
 * \param index  Index of the patch.  ( Must be >= 0 and
 *               < TdfIO::numberOfPatches() )
 *
 * \return  Returns the patch ID for the specified patch index.
 *          A return value less than zero indicates that the specified
 *          index was invalid.
 *
 * \sa  elementID(), partID()
 */
inline int TdfIO::patchID( int index ) const
{
  return TdfIO_patchID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchHasBackSide
 */
/*!
 * \brief  Checks to see if the specified patch has a back side
 *
 *  This function checks to see if the specified patch is a two sided
 *  patch.  It will only reliably work if the data that has been read
 *  from the Tdf file has thermal data with it, meaning that the model
 *  has been run through the thermal solver.
 *
 * \param patchID  ID of the patch to check.  If this is not a valid
 *                   patch ID, this function will return false.
 *
 * \return  Returns true if there is a back side associated with the
 *          patch, false otherwise
 *
 * \sa  patchID(), elementHasBackSide()
 */
inline bool TdfIO::patchHasBackSide( int patchID ) const
{
  return TaiIntToBool( TdfIO_patchHasBackSide( vData, patchID ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the area of the specified patch.
 *
 * \param patchID  The ID of the patch.
 *
 * \return  Returns the area of the patch in m^2.  If an error occurs,
 *          an area of 0 will be returned.
 */
inline float TdfIO::patchArea( int patchID ) const
{
  return TdfIO_patchArea( vData, patchID );
}

/*----------------------------------------------------------------------
 *  TdfIO::modelExtents
 */
/*!
 * \brief Retrieves the extents of a rectangular box that bounds the model.
 *
 * \warning This function is only valid for a model that has been
 *          read from a tdf file using TdfIO::readFile().
 *
 * \if CppDoc
 *   \param xMin  Return value.  The smallest x value of any element. (meters)
 *   \param xMax  Return value.  The largest x value of any element.  (meters)
 *   \param yMin  Return value.  The smallest y value of any element. (meters)
 *   \param yMax  Return value.  The largest y value of any element.  (meters)
 *   \param zMin  Return value.  The smallest z value of any element. (meters)
 *   \param zMax  Return value.  The largest z value of any element.  (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [xMin, xMax, yMin, yMax, zMin, zMax]
 *            - xMin:  The smallest x value of any element. (meters)
 *            - xMax:  The largest x value of any element.  (meters)
 *            - yMin:  The smallest y value of any element. (meters)
 *            - yMax:  The largest y value of any element.  (meters)
 *            - zMin:  The smallest z value of any element. (meters)
 *            - zMax:  The largest z value of any element.  (meters)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa modelDimensions(), partExtents(), partDimensions()
 */
inline TDF::TdfStatus TdfIO::modelExtents( float& xMin,
                                           float& xMax,
                                           float& yMin,
                                           float& yMax,
                                           float& zMin,
                                           float& zMax ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_modelExtents( vData, &xMin, &xMax, &yMin, &yMax, &zMin, &zMax ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::modelDimensions
 */
/*!
 * \brief Retrieves the dimensions of a rectangular box that bounds the model.
 *
 * \warning This function is only valid for a model that has been
 *          read from a tdf file using TdfIO::readFile().
 *
 * \if CppDoc
 *   \param x  Return value. The dimension of the box along the x axis. (meters)
 *   \param y  Return value. The dimension of the box along the y axis. (meters)
 *   \param z  Return value. The dimension of the box along the z axis. (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [x, y, z]
 *            - x:  The dimension of the box along the x axis. (meters)
 *            - y:  The dimension of the box along the y axis. (meters)
 *            - z:  The dimension of the box along the z axis. (meters)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa modelExtents(), partExtents(), partDimensions()
 */
inline TDF::TdfStatus TdfIO::modelDimensions( float& x, float& y, float& z ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_modelDimensions( vData, &x, &y, &z ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::scaleModel
 */
/*!
 * \brief Multiplicatively scales a model along its x, y, and z axes.
 *
 *  Multiplicatively scales a model along its x, y, and z axes. To reduce
 *  the potential for unexpected results, the transformation is only
 *  performed if all three scale factors are strictly greater than 0.
 *  The scaling is done about the model origin.
 *
 * \param xScale x scale factor ( > 0.0 )
 * \param yScale y scale factor ( > 0.0 )
 * \param zScale z scale factor ( > 0.0 )
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::scaleModel( float xScale, float yScale, float zScale )
{
  return static_cast<TDF::TdfStatus>( TdfIO_scaleModel( vData, xScale, yScale, zScale ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::partExtents
 */
/*!
 * \brief  Retrieves the min and max corners of the rectangular bounding
 *         box that encloses the specified part.
 *
 * \param partID  ID of the part to retrieve the extents from
 * \if CppDoc
 *   \param xMin  Return value.  The smallest x value of any element
 *                in the part.  (meters)
 *   \param xMax  Return value.  The largest x value of any element
 *                in the part.  (meters)
 *   \param yMin  Return value.  The smallest y value of any element
 *                in the part.  (meters)
 *   \param yMax  Return value.  The largest y value of any element
 *                in the part.  (meters)
 *   \param zMin  Return value.  The smallest z value of any element
 *                in the part.  (meters)
 *   \param zMax  Return value.  The largest z value of any element
 *                in the part.  (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [xMin, xMax, yMin, yMax, zMin, zMax]
 *            - xMin:  The smallest x value of any element in the part. (meters)
 *            - xMax:  The largest x value of any element in the part.  (meters)
 *            - yMin:  The smallest y value of any element in the part. (meters)
 *            - yMax:  The largest y value of any element in the part.  (meters)
 *            - zMin:  The smallest z value of any element in the part. (meters)
 *            - zMax:  The largest z value of any element in the part.  (meters)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  partDimensions(), modelExtents(), modelDimensions()
 */
inline TDF::TdfStatus TdfIO::partExtents( int partID,
                                          float& xMin,
                                          float& xMax,
                                          float& yMin,
                                          float& yMax,
                                          float& zMin,
                                          float& zMax ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_partExtents( vData, partID, &xMin, &xMax, &yMin, &yMax, &zMin, &zMax ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::partDimensions
 */
/*!
 * \brief  Retrieves the dimensions of a rectangular bounding box that
 *         encloses the specified part
 *
 * \param partID  ID of the part to retrieve the dimensions from
 * \if CppDoc
 *   \param x     Return value.  The dimension of the box along the
 *                x axis.  (meters)
 *   \param y     Return value.  The dimension of the box along the
 *                y axis.  (meters)
 *   \param z     Return value.  The dimension of the box along the
 *                z axis.  (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [x, y, z]
 *            - x:  The dimension of the box along the x axis.  (meters)
 *            - y:  The dimension of the box along the y axis.  (meters)
 *            - z:  The dimension of the box along the z axis.  (meters)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  partExtents(), modelDimensions(), modelExtents()
 */
inline TDF::TdfStatus TdfIO::partDimensions( int partID, float& x, float& y, float& z ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_partDimensions( vData, partID, &x, &y, &z ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addPart
 */
/*!
 * \brief Adds a part to the TdfIO class.
 *
 *  This function adds a part with the default settings to the TdfIO
 *  class.
 *
 * \param partID  ID number for the part (must be >= 0)
 * \param name    The name of the part (maximum length of 80 chars)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addVertex(), addElement()
 *
 * \warning This function may print error messages to stderr.
 */
inline TDF::TdfStatus TdfIO::addPart( int partID, const char* name )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addPart( vData, partID, name ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addPart
 */
/*!
 * \brief Adds a part to the TdfIO class.
 *
 * \param partID   ID number for the part (must be >= 0)
 * \param part     Data structure containing the part parameters that
 *                 have been set for this part.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addPart(int, const char *),
 *     changePart(), part(), validPartID(), numberOfParts()
 *
 * \warning This function may print error messages to stderr.
 */
inline TDF::TdfStatus TdfIO::addPart( int partID, const TdfPart& part )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addPart1( vData, partID, part.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changePart
 */
/*!
 * \brief Sets data for the specified part.
 *
 * The data for the specified part is set by copying data from the
 * specified TdfPart class.
 *
 * \param partID  The ID of the part.
 * \param part    The class that contains the part data to be set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa part()
 */
inline TDF::TdfStatus TdfIO::changePart( int partID, const TdfPart& part )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changePart( vData, partID, part.vData ) );
}

/*----------------------------------------------------------------------
 * TdfIO::changePartID()
 */
/*!
 * \brief Changes an existing part ID
 *
 * \param oldPartID  Existing part ID that will be changed by the function
 * \param newPartID  New part ID to be assigned - must be unique
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addPart(), changePart()
 */
inline TDF::TdfStatus TdfIO::changePartID( int oldPartID, int newPartID )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changePartID( vData, oldPartID, newPartID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::part
 */
/*!
 * \brief Retrieves data for the specified part.
 *
 * The data that is retrieved is copied into the specified TdfPart class.
 *
 * \param partID  The ID of the part.
 * \if CppDoc
 *   \param part  Return value. The class that will be filled with the part data.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfPart containing part data for the indicated part.
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa changePart(), addPart()
 */
inline TDF::TdfStatus TdfIO::part( int partID, TdfPart& part ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_part( vData, partID, part.vData ) );
}

/*----------------------------------------------------------------------
 * TdfIO::fluidStreamNodeCount
 */
/*!
 * \brief Retrieves the total number of nodes in a fluid stream.
 *
 * \param partID    ID of the fluid stream part to retrieve the node count for.
 * \if CppDoc
 *   \param nodeCount  Return Value. The total number of nodes in the fluid
 *                     stream.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the total number of nodes in the fluid stream.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::fluidStreamNodeCount( int partID, int& nodeCount ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_fluidStreamNodeCount( vData, partID, &nodeCount ) );
}


/*----------------------------------------------------------------------
 * TdfIO::fluidStreamNodeLocation
 */
/*!
 * \brief Retrieves the location of the specified fluid stream node given
 *        a node index into the fluid stream.
 *
 * \param partID     ID of the fluid stream part to retrieve the location for.
 * \param nodeIndex  Index of the node in the fluid stream.
 * \if CppDoc
 *   \param x       Return value. X coordinate of the fluid stream node (meters)
 *   \param y       Return value. Y coordinate of the fluid stream node (meters)
 *   \param z       Return value. Z coordinate of the fluid stream node (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [x, y, z]
 *            - x:  X coordinate of the fluid stream node (meters).
 *            - y:  Y coordinate of the fluid stream node (meters).
 *            - z:  Z coordinate of the fluid stream node (meters).
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::fluidStreamNodeLocation( int partID,
                                                      int nodeIndex,
                                                      float& x,
                                                      float& y,
                                                      float& z ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_fluidStreamNodeLocation( vData, partID, nodeIndex, &x, &y, &z ) );
}


/*----------------------------------------------------------------------
 * TdfIO::exhaustStreamNodeCount
 */
/*!
 * \brief Retrieves the total number of nodes in an exhaust stream.
 *
 * \param partID       ID of the exhaust stream part to retrieve the node
 *                     count for.
 * \if CppDoc
 *   \param nodeCount  Return Value. The total number of nodes in the exhaust
 *                     stream.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the total number of nodes in the exhaust stream.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::exhaustStreamNodeCount( int partID, int& nodeCount ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_exhaustStreamNodeCount( vData, partID, &nodeCount ) );
}


/*----------------------------------------------------------------------
 * TdfIO::exhaustStreamNodeLocation
 */
/*!
 * \brief Retrieves the location of the specified exhaust stream node given
 *        a node index into the exhaust stream.
 *
 * \param partID     ID of the exhaust stream part to retrieve the location for.
 * \param nodeIndex  Index of the node in the exhaust stream.
 * \if CppDoc
 *   \param x     Return value. X coordinate of the exhaust stream node (meters)
 *   \param y     Return value. Y coordinate of the exhaust stream node (meters)
 *   \param z     Return value. Z coordinate of the exhaust stream node (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [x, y, z]
 *            - x:  X coordinate of the exhaust stream node (meters).
 *            - y:  Y coordinate of the exhaust stream node (meters).
 *            - z:  Z coordinate of the exhaust stream node (meters).
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::exhaustStreamNodeLocation( int partID,
                                                        int nodeIndex,
                                                        float& x,
                                                        float& y,
                                                        float& z ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_exhaustStreamNodeLocation( vData, partID, nodeIndex, &x, &y, &z ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the number of parts in the model.
 *
 * \return  Returns the number of parts in the model.
 */
inline int TdfIO::numberOfParts() const
{
  return TdfIO_numberOfParts( vData );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Checks if the specified part ID is valid.
 *
 * \param partID  The ID of the part to be checked.
 *
 * \return  Returns true if the ID is valid and false if it isn't valid.
 */
inline bool TdfIO::validPartID( int partID ) const
{
  return TaiIntToBool( TdfIO_validPartID( vData, partID ) );
}

/*---------------------------------------------------------------------
 *       TdfIO::nextAvailablePartID()
 */
/*!
 * \brief Retrieves the next unused ID for adding a new TdfPart.
 *
 * \return  The next available part ID.
 */
inline int TdfIO::nextAvailablePartID() const
{
  return TdfIO_nextAvailablePartID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::partID
 */
/*!
 * \brief  Retrieves the part ID for the specified part index
 *
 *  The part IDs will be returned in the order the parts were added.
 *
 * \param index  Index of the part.  ( >= 0 and < TdfIO::numberOfParts() )
 *
 * \return  Returns the part ID for the specified part index.  A return
 *          value < 0 indicates that the specified index was invalid.
 *
 * \sa  elementID()
 */
inline int TdfIO::partID( int index ) const
{
  return TdfIO_partID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::partHasGeometry
 */
/*!
 * \brief  Checks if the specified part has geometry associated with it
 *
 * \param partID  ID of the part to check
 *
 * \return  Returns true if the part has geometry, false otherwise
 */
inline bool TdfIO::partHasGeometry( int partID ) const
{
  return TaiIntToBool( TdfIO_partHasGeometry( vData, partID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::partNumberOfElements
 */
/*!
 * \brief  Returns the number of elements associated with this part.
 *
 * \param partID  ID of the part to check
 *
 * \return  Returns the number of elements associated with this part.
 */
inline int TdfIO::partNumberOfElements( int partID ) const
{
  return TdfIO_partNumberOfElements( vData, partID );
}

/*----------------------------------------------------------------------
 *  TdfIO::partIsFluidStream
 */
/*!
 * \brief  Checks if a part is a fluid stream.
 *
 * \param partID  ID of the part to check
 *
 * \return  Returns true if the part is a fluid stream, false otherwise.
 */
inline bool TdfIO::partIsFluidStream( int partID ) const
{
  return TaiIntToBool( TdfIO_partIsFluidStream( vData, partID ) );
}


/*----------------------------------------------------------------------
 *  TdfIO::partIsExhaustStream
 */
/*!
 * \brief  Checks if a part is an exhaust stream.
 *
 * \param partID  ID of the part to check
 *
 * \return  Returns true if the part is an exhaust stream, false otherwise.
 */
inline bool TdfIO::partIsExhaustStream( int partID ) const
{
  return TaiIntToBool( TdfIO_partIsExhaustStream( vData, partID ) );
}

/*!
 * \brief Removes a set of parts.
 *
 * This function removes a set of parts from the model. Any elements and
 * vertices that are unused after removing the parts are also removed. Any
 * references to the parts, such as in advection links or thermal links, are
 * set back to their default values.
 *
 * \if CppDoc
 *   \param partIDs Pointer to beginning of a list of part IDs to remove.
 *   \param nParts  Number of items in partIDs.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \param partIDs List of part IDs to remove.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::removeParts( const int* partIDs, int nParts )
{
  return static_cast<TDF::TdfStatus>( TdfIO_removeParts( vData, partIDs, nParts ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addAssembly
 */
/*!
 * \brief  Adds an assembly to the model
 *
 * \param assemblyID  ID number for the assembly (must be >= 1)
 *                    <b>NOTE: ID numbers must start at 1, be consecutive,
 *                    and added in order.</b>
 * \param assembly    Data structure containing the assembly to add.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa changeAssembly(), assembly(),
 *     numberOfAssemblies(), assemblyID()
 */
inline TDF::TdfStatus TdfIO::addAssembly( int assemblyID, const TdfAssembly& assembly )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addAssembly( vData, assemblyID, assembly.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeAssembly
 */
/*!
 * \brief  Replaces an assembly that exists in the model
 *
 *  Replaces the assembly that exists in the model with the specified
 *  assembly.
 *
 * \param assemblyID  A valid assembly ID
 * \param assembly    Assembly to replace the existing assembly with
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa numberOfAssemblies(), addAssembly(), assembly()
 */
inline TDF::TdfStatus TdfIO::changeAssembly( int assemblyID, const TdfAssembly& assembly )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changeAssembly( vData, assemblyID, assembly.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::assembly
 */
/*!
 * \brief  Retrieves the specified assembly from the model
 *
 *  The data that is retrieved is copied into the specified TdfAssembly class.
 *
 * \param assemblyID  ID of desired assembly
 * \if CppDoc
 *   \param assmCopy  Return value.  The assembly data for the specified
 *                    assembly
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfAssembly containing the assembly data for the
 *            specified assembly
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa numberOfAssemblies(), validAssemblyID(),
 *     addAssembly(), changeAssembly()
 */
inline TDF::TdfStatus TdfIO::assembly( int assemblyID, TdfAssembly& assmCopy ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_assembly( vData, assemblyID, assmCopy.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfAssemblies
 */
/*!
 * \brief Counts the number of assemblies in a model.
 *
 * \return  Returns the number of assemblies in a model.
 *
 * \sa addAssembly(), validAssemblyID()
 */
inline int TdfIO::numberOfAssemblies() const
{
  return TdfIO_numberOfAssemblies( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::assemblyID
 */
/*!
 * \brief  Retrieves the assembly ID using the specified index
 *
 * \param index  Index of the assembly.
 *               ( >= 0 and < TdfIO::numberOfAssemblies() )
 *
 * \return  Returns the assembly ID for the specified assembly index,
 *          TDF::InvalidID if the specified index was invalid.
 *
 * \sa  elementID(), partID()
 */
inline int TdfIO::assemblyID( int index ) const
{
  return TdfIO_assemblyID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validAssemblyID
 */
/*!
 * \brief Checks that an assembly ID is in range (valid).
 *
 * \param assemblyID  assembly ID. Note, valid IDs are in the
 *                    range (1 ... numberOfAssemblies()).
 *
 * \return  Returns true if the specified ID is valid, false otherwise
 *
 * \sa numberOfAssemblies(), assemblyID()
 */
inline bool TdfIO::validAssemblyID( int assemblyID ) const
{
  return TaiIntToBool( TdfIO_validAssemblyID( vData, assemblyID ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the next unused ID for adding a new TdfAssembly.
 *
 * \return  The next available assembly ID as an integer.
 * \sa addAssembly()
 */
inline int TdfIO::nextAvailableAssemblyID() const
{
  return TdfIO_nextAvailableAssemblyID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::findAssembly
 */
/*!
 * \brief Uses an assembly's name to find its assembly ID
 *
 *  Uses a linear search to find the nth occurence of an assembly's name.
 *
 * \param assemblyName Name of the assembly to find
 * \param occurence    Which occurrence of name (defaults to first (1))
 *
 * \return  Returns the assembly ID if the assembly is found, otherwise
 *          returns TDF::InvalidID.
 *
 * \sa validAssemblyID(), assemblyID()
 */
inline int TdfIO::findAssembly( const char* assemblyName, int occurence ) const
{
  return TdfIO_findAssembly( vData, assemblyName, occurence );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfElementsInAssembly
 */
/*!
 * \brief  Retrieves the number of elements that belong to the assembly
 *
 *  This function retrieves the number of elements that belong to the
 *  parts in the specified assembly.
 *
 * \param assemblyID   Id of the assembly from which to retrieve the element
 *                     count
 * \if CppDoc
 *   \param nElement   Return value.  Number of elements whose parts belong
 *                     to the assembly.  This value will only be set if the
 *                     return status is Success.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the number of elements whose parts belong to the assembly.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  assemblyID(), isElementInAssembly()
 */
inline TDF::TdfStatus TdfIO::numberOfElementsInAssembly( int assemblyID, int& nElement ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_numberOfElementsInAssembly( vData, assemblyID, &nElement ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::isElementInAssembly
 */
/*!
 * \brief  Queries assembly to determine whether specified element
 *         is in the assembly
 *
 *  This function checks all the parts that belong to the specified
 *  assembly to determine whether the specified element belongs to any
 *  of the parts.
 *
 * \param elementID     ID of element to check to see whether it belongs
 *                      to the assembly.
 * \param assemblyID    ID of the assembly to query to see whether the
 *                      element belongs to it.
 *
 * \return  Returns true if the element belongs to the assembly,
 *          false otherwise
 *
 * \sa  assemblyID(), numberOfElementsInAssembly()
 */
inline bool TdfIO::isElementInAssembly( int elementID, int assemblyID ) const
{
  return TaiIntToBool( TdfIO_isElementInAssembly( vData, elementID, assemblyID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::paintAllAssemblies
 */
/*!
 * \brief  Paints an entire model with the specified paint
 *
 *  Paints an entire model by assigning the supplied paintID to the
 *  model. Two cases are treated as follows:
 *
 * \arg If one or more assemblies are defined for the model, then ONLY
 *      parts that belong to an existing assembly are assigned the paint
 *      ID.  Parts that belong to no assembly are not assigned the paint.
 *      If only one empty assembly is defined, it is treated as if there
 *      are no assemblies defined.  The sideness of the assemblies
 *      (TdfAssembly::Front, TdfAssembly::Back, TdfAssembly::Both) are
 *      honored and they control which part face(s) are painted.
 * \arg If NO assemblies are defined for the model, then all defined
 *      sides of all parts are assigned the paintID.
 *
 * \param paintID  Paint ID to use for painting the model.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa paintAssembly(), validPaintID(), primaryPaint(int&, bool)
 */
inline TDF::TdfStatus TdfIO::paintAllAssemblies( int paintID )
{
  return static_cast<TDF::TdfStatus>( TdfIO_paintAllAssemblies( vData, paintID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::paintAssembly
 */
/*!
 * \brief  Paints a single assembly
 *
 *  Paints all parts in the specified assembly with the specified paint.
 *  The assembly sideness is honored.
 *
 * \param assemblyID  ID of the assembly to paint.
 * \param paintID     Paint ID to assign to all the parts in the assembly
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa paintAllAssemblies(), validPaintID(), validAssemblyID(),
 *     primaryPaint(int, int&)
 */
inline TDF::TdfStatus TdfIO::paintAssembly( int assemblyID, int paintID )
{
  return static_cast<TDF::TdfStatus>( TdfIO_paintAssembly( vData, assemblyID, paintID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::primaryPaint
 */
/*!
 * \brief  Determines what paint covers the most area on the model
 *
 *  This function determines what the primary paint is that is used
 *  on the model.  There are 2 options with this function:
 *  \arg 1)  Search all parts in the model
 *  \arg 2)  Only search parts that belong to assemblies
 *
 *  To determine the primary paint in a single assembly, use the
 *  primaryPaint(int, int&) function.
 *
 * \if CppDoc
 *   \param paintID  Return value.  The ID of the paint that covers the most
 *                   area on the model.  If an error occurs, or if there are
 *                   no paints used in the model, this will be TDF::InvalidID.
 * \endif
 * \param assembliesOnly  Flag that indicates whether parts that belong
 *                        to assemblies should be the only parts that
 *                        are included in the search.  If false, all
 *                        parts in the model are included.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the ID of the paint that covers the most area on the
 *            model. If there are no paints used in the model, this will be
 *            TDF::InvalidID.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  primaryPaint(int, int&), paintAllAssemblies()
 */
inline TDF::TdfStatus TdfIO::primaryPaint( int& paintID, bool assembliesOnly ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_primaryPaint( vData, &paintID, TaiBoolToInt( assembliesOnly ) ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::primaryPaint
 */
/*!
 * \brief  Finds the primary paint used in the specified assembly
 *
 *  This function determines what the primary paint is that is used by
 *  all the parts in the specified assembly.
 *
 * \param assemblyID  ID of the assembly to search.  The assembly sidedness
 *                    is used to determine which faces of the parts to look
 *                    at.
 * \if CppDoc
 *   \param paintID   Return value.  The ID of the paint that covers the most
 *                    area on the model.  If an error occurs, or if there are
 *                    no paints used in the model, this will be TDF::InvalidID.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the ID of the paint that covers the most area on the
 *            model. If there are no paints used in the model, this will be
 *            TDF::InvalidID.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  primaryPaint(int&, bool), paintAssembly()
 */
inline TDF::TdfStatus TdfIO::primaryPaint( int assemblyID, int& paintID ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_primaryPaint1( vData, assemblyID, &paintID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::translatePart
 */
/*!
 * \brief  Translates a part by the specified distances in x, y, and z.
 *
 * \param partID   The ID of the part to be translated.
 * \param deltaX   The x-direction distance that the part will be
 *                 translated (m)
 * \param deltaY   The y-direction distance that the part will be
 *                 translated (m)
 * \param deltaZ   The z-direction distance that the part will be
 *                 translated (m)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::translatePart( int partID, float deltaX, float deltaY, float deltaZ )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_translatePart( vData, partID, deltaX, deltaY, deltaZ ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::translateAssembly
 */
/*!
 * \brief  Translates an assembly by the specified distances in x, y, and z.
 *
 * \param assemblyID The ID of the assembly to be translated.
 * \param deltaX      The x-direction distance that the assembly will be
 *                    translated (m)
 * \param deltaY      The y-direction distance that the assembly will be
 *                    translated (m)
 * \param deltaZ      The z-direction distance that the assembly will be
 *                    translated (m)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::translateAssembly( int assemblyID,
                                                float deltaX,
                                                float deltaY,
                                                float deltaZ )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_translateAssembly( vData, assemblyID, deltaX, deltaY, deltaZ ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::scalePart
 */
/*!
 * \brief  Scales a part by the specified scale factors.
 *
 * \param partID         The ID of the part to be scaled.
 * \param xScale         Scale factor for x direction
 * \param yScale         Scale factor for y direction
 * \param zScale         Scale factor for z direction
 * \param xScalePoint    X point to scale about (m)
 * \param yScalePoint    Y point to scale about (m)
 * \param zScalePoint    Z point to scale about (m)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::scalePart( int partID,
                                        float xScale,
                                        float yScale,
                                        float zScale,
                                        float xScalePoint,
                                        float yScalePoint,
                                        float zScalePoint )
{
  return static_cast<TDF::TdfStatus>( TdfIO_scalePart( vData,
                                                       partID,
                                                       xScale,
                                                       yScale,
                                                       zScale,
                                                       xScalePoint,
                                                       yScalePoint,
                                                       zScalePoint ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::scaleAssembly
 */
/*!
 * \brief  Scales a part by the specified scale factors.
 *
 * \param assemblyID     The ID of the part to be scaled.
 * \param xScale         Scale factor for x direction
 * \param yScale         Scale factor for y direction
 * \param zScale         Scale factor for z direction
 * \param xScalePoint    X point to scale about (m)
 * \param yScalePoint    Y point to scale about (m)
 * \param zScalePoint    Z point to scale about (m)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::scaleAssembly( int assemblyID,
                                            float xScale,
                                            float yScale,
                                            float zScale,
                                            float xScalePoint,
                                            float yScalePoint,
                                            float zScalePoint )
{
  return static_cast<TDF::TdfStatus>( TdfIO_scaleAssembly( vData,
                                                           assemblyID,
                                                           xScale,
                                                           yScale,
                                                           zScale,
                                                           xScalePoint,
                                                           yScalePoint,
                                                           zScalePoint ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::rotatePart
 */
/*!
 * \brief  Rotates a part by the specified rotate factors.
 *
 * \param partID         The ID of the part to be rotated.
 * \param angle          Angle, in degrees, by which to rotate
 * \param axis           Axis by which to rotate
 * \param xRotatePoint   Rotation point X coordinate
 * \param yRotatePoint   Rotation point Y coordinate
 * \param zRotatePoint   Rotation point Z coordinate
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::rotatePart( int partID,
                                         float angle,
                                         TdfAxis axis,
                                         float xRotatePoint,
                                         float yRotatePoint,
                                         float zRotatePoint )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_rotatePart( vData, partID, angle, axis, xRotatePoint, yRotatePoint, zRotatePoint ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::rotatePart
 */
/*!
 * \brief  Rotates a part by the specified rotate factors.
 *
 * \param partID         The ID of the part to be rotated.
 * \param angle          Angle, in degrees, by which to rotate
 * \param xRotatePoint   Rotation point X coordinate
 * \param yRotatePoint   Rotation point Y coordinate
 * \param zRotatePoint   Rotation point Z coordinate
 * \param xRotateAxis	 X component of unit vector defining rotation axis
 * \param yRotateAxis	 Y component of unit vector defining rotation axis
 * \param zRotateAxis	 Z component of unit vector defining rotation axis
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::rotatePart( int partID,
                                         float angle,
                                         float xRotatePoint,
                                         float yRotatePoint,
                                         float zRotatePoint,
                                         float xRotateAxis,
                                         float yRotateAxis,
                                         float zRotateAxis )
{
  return static_cast<TDF::TdfStatus>( TdfIO_rotatePart1( vData,
                                                         partID,
                                                         angle,
                                                         xRotatePoint,
                                                         yRotatePoint,
                                                         zRotatePoint,
                                                         xRotateAxis,
                                                         yRotateAxis,
                                                         zRotateAxis ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::rotateAssembly
 */
/*!
 * \brief  Rotates a part by the specified rotate factors.
 *
 * \param assemblyID     The ID of the part to be scaled.
 * \param angle          Angle, in degrees, by which to rotate
 * \param axis           Axis by which to rotate
 * \param xRotatePoint   Rotation point X coordinate
 * \param yRotatePoint   Rotation point Y coordinate
 * \param zRotatePoint   Rotation point Z coordinate
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::rotateAssembly( int assemblyID,
                                             float angle,
                                             TdfAxis axis,
                                             float xRotatePoint,
                                             float yRotatePoint,
                                             float zRotatePoint )
{
  return static_cast<TDF::TdfStatus>( TdfIO_rotateAssembly( vData,
                                                            assemblyID,
                                                            angle,
                                                            axis,
                                                            xRotatePoint,
                                                            yRotatePoint,
                                                            zRotatePoint ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::rotateAssembly
 */
/*!
 * \brief  Rotates a part by the specified rotate factors.
 *
 * \param assemblyID     The ID of the part to be scaled.
 * \param angle          Angle, in degrees, by which to rotate
 * \param xRotatePoint   Rotation point X coordinate
 * \param yRotatePoint   Rotation point Y coordinate
 * \param zRotatePoint   Rotation point Z coordinate
 * \param xRotateAxis	 X component of unit vector defining rotation axis
 * \param yRotateAxis	 Y component of unit vector defining rotation axis
 * \param zRotateAxis	 Z component of unit vector defining rotation axis
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::rotateAssembly( int assemblyID,
                                             float angle,
                                             float xRotatePoint,
                                             float yRotatePoint,
                                             float zRotatePoint,
                                             float xRotateAxis,
                                             float yRotateAxis,
                                             float zRotateAxis )
{
  return static_cast<TDF::TdfStatus>( TdfIO_rotateAssembly1( vData,
                                                             assemblyID,
                                                             angle,
                                                             xRotatePoint,
                                                             yRotatePoint,
                                                             zRotatePoint,
                                                             xRotateAxis,
                                                             yRotateAxis,
                                                             zRotateAxis ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addCurve
 */
/*!
 * \brief  Adds a curve to the TdfIO class
 *
 *  Curves must be added before they can be used by any other data in
 *  the Tdf file.  All curves that are added will be stored in the Tdf
 *  file, even if they are not used.
 *
 * \param curveID   ID of the curve to add.  This id must be >= 1, and
 *                  cannot be present already.  IDs must be unique within
 *                  a curve type, and they must be consecutive.
 * \param type      Type of curve being added.
 * \param curve     Curve data to add.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  curve(), changeCurve(), numberOfCurves(), validCurveID(),
 *      curveID()
 */
inline TDF::TdfStatus TdfIO::addCurve( int curveID, TdfCurveType type, const TdfCurve& curve )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addCurve( vData, curveID, type, curve.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeCurve
 */
/*!
 * \brief  Changes the specified curve
 *
 *  Changing the curve replaces the existing curve data with the newly
 *  specified data.  All parts that are referencing the curve will use
 *  the new data.  The curve type cannot be changed.  Once a curve is
 *  added with a specified curve type, that type will always be associated
 *  with that curve ID.
 *
 * \param curveID  ID of the curve to change.
 * \param type     Curve type of the curve being changed.
 * \param curve    Data structure containing the new curve data.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  curve(), addCurve(), numberOfCurves(), validCurveID(),
 *      curveID()
 */
inline TDF::TdfStatus TdfIO::changeCurve( int curveID, TdfCurveType type, const TdfCurve& curve )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changeCurve( vData, curveID, type, curve.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::curve
 */
/*!
 * \brief  Retrieves the specified curve
 *
 * \param curveID  ID of the curve to retrieve
 * \param type     Curve type of the curve to retrieve
 * \if CppDoc
 *   \param curve  Return value.  The curve data for the specified curve.
 *                 This is not modified if an error occurs.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfCurve containing the curve data for the specified
 *            curve.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addCurve(), changeCurve(), numberOfCurves(), validCurveID(),
 *      curveID()
 */
inline TDF::TdfStatus TdfIO::curve( int curveID, TdfCurveType type, TdfCurve& curve ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_curve( vData, curveID, type, curve.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::curve
 */
/*!
 * \brief  Retrieves the specified curve
 *
 * \param name     Name of the curve to retrieve
 * \param type     Curve type of the curve to retrieve
 * \if CppDoc
 *   \param curve  Return value.  The curve data for the specified curve.
 *                 This is not modified if an error occurs.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfCurve containing the curve data for the specified
 *            curve.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addCurve(), changeCurve(), numberOfCurves(), validCurveID()
 */
inline TDF::TdfStatus TdfIO::curve( const char* name, TdfCurveType type, TdfCurve& curve ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_curve1( vData, name, type, curve.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfCurves
 */
/*!
 * \brief  Retrieves the total number of curves available
 *
 *  This function counts the number of curves, of all types, that are
 *  currently available
 *
 * \return  Returns the number of available curves
 *
 * \sa  numberOfCurves(TdfCurveType), addCurve(), validCurveID(), curveID()
 */
inline int TdfIO::numberOfCurves() const
{
  return TdfIO_numberOfCurves( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfCurves
 */
/*!
 * \brief  Retrieves the number of curves of the specified type
 *
 * \param type  Curve type to count available curves in
 *
 * \return  Returns the number of curves available of the specified type
 *
 * \sa  curveType(), validCurveID(), curveID()
 */
inline int TdfIO::numberOfCurves( TdfCurveType type ) const
{
  return TdfIO_numberOfCurves1( vData, type );
}

/*----------------------------------------------------------------------
 *  TdfIO::curveID
 */
/*!
 * \brief  Converts a 0-based curve index into a curve ID
 *
 * \param index  0-based index to convert to an ID
 * \param type   Curve type to search in.
 *
 * \return  Returns the id for the indexed curve.  If the index is out
 *          of range, TDF::InvalidID is returned
 *
 * \sa  numberOfCurves(), validCurveID()
 */
inline int TdfIO::curveID( int index, TdfCurveType type ) const
{
  return TdfIO_curveID( vData, index, type );
}

/*----------------------------------------------------------------------
 *  TdfIO::validCurveID
 */
/*!
 * \brief  Checks the specified ID to see if it is valid
 *
 * \param curveID   Curve ID to check
 * \param type      Curve type of the curve ID
 *
 * \return  Returns true of a curve with the specified ID exists,
 *          false otherwise
 *
 * \sa  curveID(), numberOfCurves()
 */
inline bool TdfIO::validCurveID( int curveID, TdfCurveType type ) const
{
  return TaiIntToBool( TdfIO_validCurveID( vData, curveID, type ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the next unused ID for adding a new TdfCurve.
 *
 * \param type The curve type which you would like a free ID from.
 *
 * \return The next available curve ID as an integer.
 * \sa addCurve()
 */
inline int TdfIO::nextAvailableCurveID( TdfCurveType type ) const
{
  return TdfIO_nextAvailableCurveID( vData, type );
}

/*---------------------------------------------------------------------
 *       TdfIO::importCurves()
 */
/*!
 * \brief   Imports a curve Ascii text file.
 *
 * The format of this text file is documented in the application manual,
 * in the appendix. Curves must have unique names.  If duplicate names
 * are encountered during the import process, either the existing curve
 * or the curve being imported will be renamed.
 *
 * \param fileName   Name of the file to import
 * \param renameExistingCurves  Controls behavior when duplicate curve names
 *                   are encountered:
 *                   - true:  Rename curve in the existing model
 *                   - false:  Rename curve that is being imported
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::importCurves( const char* fileName, bool renameExistingCurves )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_importCurves( vData, fileName, TaiBoolToInt( renameExistingCurves ) ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::importMaterialSurfaceData
 */
/*!
 * \brief  Imports a material database file into the TdfIO object
 *
 *  This function imports the specified material and surface condition
 *  database file.  This database file is the one that TAITherm and MuSES
 *  save from the material editor page.
 *
 * \param fileName  Name of the file to import
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  importMaterialSurfaceData(TdfApplication)
 */
inline TDF::TdfStatus TdfIO::importMaterialSurfaceData( const char* fileName )
{
  return static_cast<TDF::TdfStatus>( TdfIO_importMaterialSurfaceData( vData, fileName ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::importMaterialSurfaceData
 */
/*!
 * \brief  Imports a material database file into the TdfIO object
 *
 *  This function imports the specified material and surface condition
 *  database file.  This database file is the one that TAITherm and MuSES
 *  save from the material editor page.
 *
 * \par NOTE
 *   This function is not available under Windows (tm).  It uses the
 *   material database file in the user's home directory, which is
 *   written by the specified application.
 *
 * \param app  Name of the application that wrote the file.  The default
 *             location of the database file will be used to find the file
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  importMaterialSurfaceData(const char *)
 */
inline TDF::TdfStatus TdfIO::importMaterialSurfaceData( TdfApplication app )
{
  return static_cast<TDF::TdfStatus>( TdfIO_importMaterialSurfaceData1( vData, app ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::importMaterialSurfaceCSV
 */
/*!
 * \brief Imports a Materials & Surfaces CSV file into the TdfIO object.
 *
 * This function imports the specified Material/Surface CSV file, appending the
 * new materials to the existing materials in the TdfIO object.
 *
 * \param fileName Name of the file to import
 * \param region The region that this file was written for.  This determines the
 *        cell seperators and decimal representation.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa importMaterialSurfaceData(TdfApplication),
 *     importMaterialSurfaceData(const char *)
 */
inline TDF::TdfStatus TdfIO::importMaterialSurfaceCSV( const char* fileName, TdfRegion region )
{
  return static_cast<TDF::TdfStatus>( TdfIO_importMaterialSurfaceCSV( vData, fileName, region ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::saveMaterialDatabase(TdfApplication)
 */
/*!
 * \brief Writes the material database for the specified application.
 *
 * This function writes a material database file for the specified
 * application.  The file that will be written is the default
 * material database file for the specified application.
 *
 * \par NOTE
 *   This function is not available under Windows (tm).  Use
 *   TdfIO::saveMaterialDatabase(const char *) instead
 *
 * \param app  Name of the application for which a material database will
 *             be written.  The default location of the material database will
 *             be used when writing the file.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa saveMaterialDatabase(const char *)
 */
inline TDF::TdfStatus TdfIO::saveMaterialDatabase( TdfApplication app )
{
  return static_cast<TDF::TdfStatus>( TdfIO_saveMaterialDatabase( vData, app ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::saveMaterialDatabase(const char *)
 */
/*!
 * \brief  Writes the material database to the specified file.
 *
 * This function writes a material database file from the TdfIO object.
 *
 * \param fileName The name of the file which will be written by
 *                 this function.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa saveMaterialDatabase(TdfApplication)
 */
inline TDF::TdfStatus TdfIO::saveMaterialDatabase( const char* fileName )
{
  return static_cast<TDF::TdfStatus>( TdfIO_saveMaterialDatabase1( vData, fileName ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addMaterial
 */
/*!
 * \brief  Adds a Solid type material to the TdfIO class
 *
 *  Materials must be added before they can be used by parts.
 *  If an added material is not used by a part, it will not be saved to
 *  the Tdf file when the file is saved.
 *
 * \param matlID         ID of the material to add.  This id must be >=
 *                       1, and cannot be present already in the model.
 *                       IDs must be consecutive.
 * \param name           Name of the material.
 * \param density        Density of the material.  (kg/m^3)
 * \param specHeat       Specific heat of the material.  (J/kg-K)
 * \param conductivity   Thermal conductivity of the material. (W/m-K)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addMaterial(int, const char *, float, float, float, float),
 *      addMaterial(int, const TdfMaterial &),
 *      changeMaterial(), material(), numberOfMaterials(),
 *      materialID(), validMaterialID(),
 *      addSurfaceCondition(), addPaint()
 */
inline TDF::TdfStatus TdfIO::addMaterial( int matlID,
                                          const char* name,
                                          float density,
                                          float specHeat,
                                          float conductivity )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_addMaterial( vData, matlID, name, density, specHeat, conductivity ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addMaterial
 */
/*!
 * \brief  Adds a Solid material to the TdfIO class
 *
 *  Materials must be added before they can be used by parts.
 *  If an added material is not used by a part, it will not be saved to
 *  the Tdf file when the file is saved.
 *
 * \param matlID         ID of the material to add.  This id must be >=
 *                       1, and cannot be present already in the model.
 *                       IDs must be consecutive.
 * \param name           Name of the material.
 * \param density        Density of the material.  (kg/m^3)
 * \param specHeat       Specific heat of the material.  (J/kg-K)
 * \param lateralCond    Thermal conductivity within the plane of the
 *                       material. (W/m-K)
 * \param vertCond       Thermal conductivity through the thickness of
 *                       the material. (W/m-K)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addMaterial(int, const char *, float, float, float),
 *      addMaterial(int, const TdfMaterial &),
 *      changeMaterial(), material(), numberOfMaterials(),
 *      materialID(), validMaterialID(),
 *      addSurfaceCondition(), addPaint()
 */
inline TDF::TdfStatus TdfIO::addMaterial( int matlID,
                                          const char* name,
                                          float density,
                                          float specHeat,
                                          float lateralCond,
                                          float vertCond )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_addMaterial1( vData, matlID, name, density, specHeat, lateralCond, vertCond ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addMaterial
 */
/*!
 * \brief  Adds a material to the TdfIO class
 *
 *  Materials must be added before they can be used by parts.
 *  If an added material is not used by a part, it will not be saved to
 *  the Tdf file when the file is saved.
 *
 * \param matlID         ID of the material to add.  This id must be >=
 *                       1, and cannot be present already in the model.
 *                       IDs must be consecutive.
 * \param material       Material to add.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addMaterial(int, const char *, float, float, float),
 *      addMaterial(int, const char *, float, float, float, float),
 *      changeMaterial(), material(), numberOfMaterials(),
 *      materialID(), validMaterialID(),
 *      addSurfaceCondition(), addPaint()
 */
inline TDF::TdfStatus TdfIO::addMaterial( int matlID, const TdfMaterial& material )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addMaterial2( vData, matlID, material.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeMaterial
 */
/*!
 * \brief  Changes the specified material
 *
 *  Changing a material causes all parts that are referencing that
 *  material to use the new material properties.
 *
 * \param matlID      ID of the material to change.
 * \param material    Data structure containing the material properties
 *                    to set for the material.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addMaterial(), material(), numberOfMaterials(), materialID(),
 *      validMaterialID(),
 *      changeSurfaceCondition(), changePaint()
 */
inline TDF::TdfStatus TdfIO::changeMaterial( int matlID, const TdfMaterial& material )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changeMaterial( vData, matlID, material.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::material
 */
/*!
 * \brief  Retrieves the specified material
 *
 * \param matlID    ID of the material to retrieve. Assumes the
 *                  TdfDataLocation of the material is "UserDefined"
 * \if CppDoc
 *   \param material  Return value.  The material data for the specified
 *                    material.  This is not set if an error occurs.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfMaterial containing the material data for the
 *            specified material.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addMaterial(), changeMaterial(), numberOfMaterials(), materialID(),
 *      validMaterialID(),
 *      surfaceCondition(), paint()
 */
inline TDF::TdfStatus TdfIO::material( int matlID, TdfMaterial& material ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_material( vData, matlID, material.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfMaterials
 */
/*!
 * \brief  Retrieves the number of materials available in the model
 *
 * \return  Returns the number of materials, of all material types
 *
 * \sa  materialID(), validMaterialID()
 */
inline int TdfIO::numberOfMaterials() const
{
  return TdfIO_numberOfMaterials( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::materialID
 */
/*!
 * \brief  Converts a 0-based material index into a material ID
 *
 * \param index  0-based index to convert to an ID
 *
 * \return  Returns the id for the indexed material.  If the index is out
 *          of range, TDF::InvalidID is returned
 *
 * \sa  numberOfMaterials(), validMaterialID()
 */
inline int TdfIO::materialID( int index ) const
{
  return TdfIO_materialID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validMaterialID
 */
/*!
 * \brief  Checks the specified ID to see if it is valid.
 *
 * \param matlID  Material ID to check
 *
 * \return  Returns true if a material exists with this ID, false otherwise
 *
 * \sa  numberOfMaterials(), materialID()
 */
inline bool TdfIO::validMaterialID( int matlID ) const
{
  return TaiIntToBool( TdfIO_validMaterialID( vData, matlID ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the next unused ID for adding a new TdfMaterial.
 *
 * \return  The next available material ID as an integer.
 * \sa addMaterial()
 */
inline int TdfIO::nextAvailableMaterialID() const
{
  return TdfIO_nextAvailableMaterialID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::addSurfaceCondition
 */
/*!
 * \brief  Adds a surface condition to the TdfIO class
 *
 *  Surface conditions must be added before they can be used by parts.
 *  If an added surface condition is not used by a part, it will not
 *  be saved to the Tdf file when the file is saved.
 *
 * \param surfID   ID of the surface condition to add.
 *                 <b>NOTE: ID numbers must start at 1, be consecutive,
 *                 and added in order.</b>
 * \param name     Name of the surface condition.
 * \param emiss    Emissivity of the surface condition
 * \param absor    Solar absorptivity of the surface condition
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addSurfaceCondition(int, const TdfSurfaceCondition &),
 *      changeSurfaceCondition(), surfaceCondition(),
 *      numberOfSurfaceConditions(),
 *      surfaceConditionID(), validSurfaceConditionID(),
 *      addMaterial(), addPaint()
 */
inline TDF::TdfStatus TdfIO::addSurfaceCondition( int surfID,
                                                  const char* name,
                                                  float emiss,
                                                  float absor )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_addSurfaceCondition( vData, surfID, name, emiss, absor ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addSurfaceCondition
 */
/*!
 * \brief  Adds a surface condition to the TdfIO class
 *
 *  Surface conditions must be added before they can be used by parts.
 *  If an added surface condition is not used by a part, it will not
 *  be saved to the Tdf file when the file is saved.
 *
 * \param surfID   ID of the surface condition to add.  This id
 *                 must be >= 1, and cannot be present already
 *                 in the model.  IDs must be consecutive.
 * \param surface  Surface condition to add
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addSurfaceCondition(int, const char *, float, float),
 *      changeSurfaceCondition(), surfaceCondition(),
 *      numberOfSurfaceConditions(),
 *      surfaceConditionID(), validSurfaceConditionID(),
 *      addMaterial(), addPaint()
 */
inline TDF::TdfStatus TdfIO::addSurfaceCondition( int surfID, const TdfSurfaceCondition& surface )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addSurfaceCondition1( vData, surfID, surface.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeSurfaceCondition
 */
/*!
 * \brief  Changes the specified surface condition
 *
 *  Changing a surface condition causes all parts that are referencing that
 *  surface condition to use the new surface properties.
 *
 * \warning   The calling function is prevented from making changes to the
 *            "Zero Emissivity" surface condition.
 *
 * \param surfID    ID of the surface condition to change
 * \param surface   Data structure containing the surface condition
 *                  properties to set for the surface condition.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addSurfaceCondition(), surfaceCondition(), numberOfSurfaceConditions(),
 *      surfaceConditionID(),  validSurfaceConditionID(),
 *      changeMaterial(), changePaint()
 */
inline TDF::TdfStatus TdfIO::changeSurfaceCondition( int surfID,
                                                     const TdfSurfaceCondition& surface )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_changeSurfaceCondition( vData, surfID, surface.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::surfaceCondition
 */
/*!
 * \brief  Retrieves the specified surface condition
 *
 * \param surfID   ID of the surface condition to retrieve
 * \if CppDoc
 *   \param surface  Return value.  The surface condition data for the
 *                   specified surface condition.  This is not set if an
 *                   error occurs.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfSurfaceCondition containing the surface condition data
 *            for the specified surface condition.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addSurfaceCondition(), changeSurfaceCondition(),
 *      numberOfSurfaceConditions(), surfaceConditionID(),
 *      validSurfaceConditionID(),
 *      material(), paint()
 */
inline TDF::TdfStatus TdfIO::surfaceCondition( int surfID, TdfSurfaceCondition& surface ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_surfaceCondition( vData, surfID, surface.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfSurfaceConditions
 */
/*!
 * \brief  Retrieves the number of surface conditions available in the model
 *
 * \return  Returns the number of surface conditions
 *
 * \sa  surfaceConditionID(), validSurfaceConditionID()
 */
inline int TdfIO::numberOfSurfaceConditions() const
{
  return TdfIO_numberOfSurfaceConditions( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::surfaceConditionID
 */
/*!
 * \brief  Converts a 0-based surface condition index into a surface
 *         condition ID
 *
 * \param index  0-based index to convert to an ID
 *
 * \return  Returns the id for the indexed surface condition.  If the
 *          index is out of range, TDF::InvalidID is returned
 *
 * \sa  numberOfSurfaceConditions(), validSurfaceConditionID()
 */
inline int TdfIO::surfaceConditionID( int index ) const
{
  return TdfIO_surfaceConditionID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validSurfaceConditionID
 */
/*!
 * \brief  Checks the specified ID to see if it is valid.
 *
 * \param surfID  Surface condition ID to check
 *
 * \return  Returns true if a surface condition exists with this ID,
 *          false otherwise
 *
 * \sa  numberOfSurfaceConditions(), surfaceConditionID()
 */
inline bool TdfIO::validSurfaceConditionID( int surfID ) const
{
  return TaiIntToBool( TdfIO_validSurfaceConditionID( vData, surfID ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the next unused ID for adding a new TdfSurfaceCondition.
 *
 * \return  The next available surface condition ID as an integer.
 * \sa addPaint()
 */
inline int TdfIO::nextAvailableSurfaceConditionID() const
{
  return TdfIO_nextAvailableSurfaceConditionID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::addTransmission
 */
/*!
 * \brief  Adds a transmission to the transmission data in the TdfIO class
 *
 *  Transmissions must be added before they can be used by parts.  Only
 *  transmissions that are actually used by parts will be saved in the Tdf
 *  file with the model.
 *  The TdfIO class contains a single default transmission already, which
 *  has the same properties as the default TdfTransmission properties.
 *
 * \param transmissionID  ID of the transmission to add.  This id must be >=
 *                        1, and cannot already be present.  IDs must be
 *                        consecutive.
 * \param transmission    Transmission to add.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  changeTransmission(), transmission(), numberOfTransmissions(),
 *      transmissionID(), validTransmissionID()
 */
inline TDF::TdfStatus TdfIO::addTransmission( int transmissionID,
                                              const TdfTransmission& transmission )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_addTransmission( vData, transmissionID, transmission.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeTransmission
 */
/*!
 * \brief  Changes the specified transmission
 *
 *  Changing a transmission causes all parts that were referencing the
 *  transmission to use the new transmission data.
 *
 * \param transmissionID   ID of the transmission to change
 * \param transmission     Transmission data to store with the specified ID
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  addTransmission(), transmission(), numberOfTransmissions(),
 *      transmissionID(), validTransmissionID()
 */
inline TDF::TdfStatus TdfIO::changeTransmission( int transmissionID,
                                                 const TdfTransmission& transmission )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_changeTransmission( vData, transmissionID, transmission.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::transmission
 */
/*!
 * \brief  Retrieves the specified transmission
 *
 *  Retrieves the transmission with the specified ID from the
 *  transmission data stored in the TdfIO class.
 *
 * \param transmissionID  ID of the transmission to retrieve
 * \param transmission    Return value.  The transmission data for the
 *                        specified transmission is copied into this
 *                        parameter.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  addTransmission(), changeTransmission(), numberOfTransmissions(),
 *      transmissionID(), validTransmissionID()
 */
inline TDF::TdfStatus TdfIO::transmission( int transmissionID, TdfTransmission& transmission ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_transmission( vData, transmissionID, transmission.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfTransmissions
 */
/*!
 * \brief  Retrieves the number of transmissions available
 *
 * \return  Returns the number of transmissions
 *
 * \sa  addTransmission(), transmissionID(), validTransmissionID()
 */
inline int TdfIO::numberOfTransmissions() const
{
  return TdfIO_numberOfTransmissions( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::transmissionID
 */
/*!
 * \brief  Converts a 0-based transmission index into a transmission ID
 *
 * \param index  0-based index to convert to an ID
 *
 * \return  Returns the id for the indexed transmission.  If the index
 *          is out of range, TDF::InvalidID is returned.
 *
 * \sa  numberOfTransmissions(), validTransmissionID()
 */
inline int TdfIO::transmissionID( int index ) const
{
  return TdfIO_transmissionID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validTransmissionID
 */
/*!
 * \brief  Checks the specified ID to see if it is valid
 *
 * \param transmissionID  Transmission ID to check
 *
 * \return  Returns true if a transmission exists with this ID, false
 *          otherwise
 *
 * \sa  numberOfTransmissions(), transmissionID()
 */
inline bool TdfIO::validTransmissionID( int transmissionID ) const
{
  return TaiIntToBool( TdfIO_validTransmissionID( vData, transmissionID ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the next unused ID for adding a new transmission.
 *
 * \return  The next available transmission ID as an integer.
 * \sa addTransmission()
 */
inline int TdfIO::nextAvailableTransmissionID() const
{
  return TdfIO_nextAvailableTransmissionID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::addEngine
 */
/*!
 * \brief  Adds an engine to the engine data in the TdfIO class
 *
 *  Engines must be added before they can be used by parts.  Only engines
 *  that are actually used by parts will be saved in the Tdf file with
 *  the model.
 *  The TdfIO class contains a single default engine, which has the same
 *  properties as the default TdfDieselEngine properties.
 *
 * \param engineID  ID of the engine to add.  This id must be >= 1, and
 *                  cannot already be present.  IDs must be consecutive.
 * \param engine    Engine to add.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  changeEngine(), engine(), numberOfEngines(),
 *      engineID(), validEngineID()
 */
inline TDF::TdfStatus TdfIO::addEngine( int engineID, const TdfDieselEngine& engine )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addEngine( vData, engineID, engine.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeEngine
 */
/*!
 * \brief  Changes the specified engine
 *
 *  Changing an engine causes all parts that were referencing that engine
 *  to use the new engine data.
 *
 * \param engineID  ID of the engine to change
 * \param engine    Engine data to store with the specified ID
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  addEngine(), engine(), numberOfEngines(), engineID(), validEngineID()
 */
inline TDF::TdfStatus TdfIO::changeEngine( int engineID, const TdfDieselEngine& engine )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changeEngine( vData, engineID, engine.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::engine
 */
/*!
 * \brief  Retrieves the specified engine
 *
 *  Retrieves the engine with the specified ID from the engine data stored
 *  in the TdfIO class.
 *
 * \param engineID  ID of the engine to retrieve
 * \param engine    Return value.  The engine data for the specified
 *                  engine is copied into this parameter.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  addEngine(), changeEngine(), numberOfEngines(),
 *      engineID(), validEngineID()
 */
inline TDF::TdfStatus TdfIO::engine( int engineID, TdfDieselEngine& engine ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_engine( vData, engineID, engine.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfEngines
 */
/*!
 * \brief  Retrieves the number of engines available
 *
 * \return  Returns the number of engines
 *
 * \sa  addEngine(), engineID(), validEngineID()
 */
inline int TdfIO::numberOfEngines() const
{
  return TdfIO_numberOfEngines( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::engineID
 */
/*!
 * \brief  Converts the 0-based engine index into an engine ID
 *
 * \param index  0-based index to convert to an ID
 *
 * \return  Returns the id for the indexed engine.  If the index is out
 *          of range, TDF::InvalidID is returned.
 *
 * \sa  numberOfEngines(), validEngineID()
 */
inline int TdfIO::engineID( int index ) const
{
  return TdfIO_engineID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validEngineID
 */
/*!
 * \brief  Checks the specified ID to see if it is valid
 *
 * \param engineID  Engine ID to check
 *
 * \return  Returns true if an engine with the specified ID exists,
 *          false otherwise
 *
 * \sa  numberOfEngines(), engineID()
 */
inline bool TdfIO::validEngineID( int engineID ) const
{
  return TaiIntToBool( TdfIO_validEngineID( vData, engineID ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the next unused ID for adding a new engine.
 *
 * \return The next available engine ID as an integer.
 * \sa addEngine()
 */
inline int TdfIO::nextAvailableEngineID() const
{
  return TdfIO_nextAvailableEngineID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::setConductionRule
 */
/*!
 * \brief  Sets the conduction rule between the specified parts
 *
 *  Conduction rules are provided for specifying the conduction
 *  paths between parts where layer configurations are different.
 *
 * \param part1ID   ID of the first part that participates in the
 *                  conduction rule.
 * \param part2ID   ID of the second part that participates in the
 *                  conduction rule.
 * \param rule      Conduction rule that specifies the conduction path
 *                  between the two parts.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa  conductionRule()
 */
inline TDF::TdfStatus TdfIO::setConductionRule( int part1ID,
                                                int part2ID,
                                                TDF::TdfConductionRule rule )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setConductionRule( vData, part1ID, part2ID, rule ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::conductionRule
 */
/*!
 * \brief  Retrieves the conduction rule between the specified parts
 *
 * \param part1ID   ID of the first part that follows the conduction rule
 * \param part2ID   ID of the second part that follows the conduction rule
 *
 * \return  Returns the conduction rule.  If no conduction rule has been
 *          specified, returns TdfIO::None
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa  setConductionRule()
 */
inline TDF::TdfConductionRule TdfIO::conductionRule( int part1ID, int part2ID ) const
{
  return static_cast<TDF::TdfConductionRule>( TdfIO_conductionRule( vData, part1ID, part2ID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setEnvironment
 */
/*!
 * \brief Sets environment data for the model.
 *
 * The environment data is set by copying data from the specified
 * TdfEnvironment class.
 *
 * \param envData  The class that contains the environment data to be set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa environment()
 */
inline TDF::TdfStatus TdfIO::setEnvironment( const TdfEnvironment& envData )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setEnvironment( vData, envData.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::environment
 */
/*!
 * \brief Retrieves environment data for the model.
 *
 * \if CppDoc
 *   \param envData  Return value.  The class that will be filled with
 *                   environment data.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfEnvironment containing the environment data.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setEnvironment()
 */
inline TDF::TdfStatus TdfIO::environment( TdfEnvironment& envData ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_environment( vData, envData.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setEngineeringNotes
 */
/*!
 * \brief  Modifies the engineering notes for the model
 *
 *  Engineering notes are notes about the model that are stored with
 *  the model.
 *
 * \param notes  Notes to store about the model.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  engineeringNotes()
 */
inline TDF::TdfStatus TdfIO::setEngineeringNotes( const char* notes )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setEngineeringNotes( vData, notes ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::engineeringNotes
 */
/*!
 * \brief  Retrieves the engineering notes for the model
 *
 *  Engineering notes are notes about the model that are stored with
 *  the model.
 *
 * \return  Returns the notes that have been stored for this model.
 *
 * \sa  setEngineeringNotes()
 */
inline const char* TdfIO::engineeringNotes() const
{
  return TdfIO_engineeringNotes( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::retrieveSizeFromNotes
 */
/*!
 * \brief  Parses the engineering notes to find length, width, height
 *         sizes
 *
 *  This function is provided so that critical model extents can be
 *  stored in the engineering notes, and easily extracted.
 *  The parsing looks for keywords, and assumes the sizes are directly
 *  following the keywords, separated by whitespace.
 *  \verbatim (' ', '\n', '\t', etc) \endverbatim
 *
 *  \arg The length keyword must be a string that starts with "len" or "L:".
 *  \arg The width keyword must be a string that starts with "wid" or "W:".
 *  \arg The height keyword must be a string that starts with "hei", "ht",
 *       or "H:".
 *  The search is not case sensitive.
 *  A simple \verbatim sscanf( str, "%*s %f", &val ); \endverbatim is used to
 *  extract the values.
 *
 * \if CppDoc
 *   \param len   Return value.  The extracted length parameter
 *   \param wid   Return value.  The extracted width parameter
 *   \param ht    Return value.  The extracted height parameter
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [len, wid, ht]
 *            - len:  The extracted length parameter
 *            - wid:  The extracted width parameter
 *            - ht:   The extracted height parameter
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  engineeringNotes(),
 *      modelExtents(), modelDimensions(), partExtents(), partDimensions()
 */
inline TDF::TdfStatus TdfIO::retrieveSizeFromNotes( float& len, float& wid, float& ht ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_retrieveSizeFromNotes( vData, &len, &wid, &ht ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setPatchParameters
 */
/*!
 * \brief  Sets the radiation patch generation parameters
 *
 *  Radiation patches are used to reduce the number of radiation view
 *  factors that are computed.  This reduces the size of the view factor
 *  file and the amount of memory required during the thermal solution.
 *  This usually results in a reduced solution time.
 *
 * \param patch  Patch generation parameters to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  patchParameters()
 */
inline TDF::TdfStatus TdfIO::setPatchParameters( const TdfPatchParam& patch )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setPatchParameters( vData, patch.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchParameters
 */
/*!
 * \brief  Retrieves the radiation patch generation parameters that have
 *         been set.
 *
 * \if CppDoc
 *   \param patch  Return Value.  The patch generation parameters are
 *                 inserted into this data structure.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfPatchParam containing the patch generation parameters.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setPatchParameters()
 */
inline TDF::TdfStatus TdfIO::patchParameters( TdfPatchParam& patch ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_patchParameters( vData, patch.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setSolutionParameters
 */
/*!
 * \brief Sets the solution parameters data for the model.
 *
 * The solution parameter data is set by copying data from the specified
 * TdfSolutionParameters class.
 *
 * \param solnParam  The class that contains the solution parmaeters
 *                   data to be set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa solutionParameters()
 */
inline TDF::TdfStatus TdfIO::setSolutionParameters( const TdfSolutionParameters& solnParam )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setSolutionParameters( vData, solnParam.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::solutionParameters
 */
/*!
 * \brief Retrieves the solution parameters data for the model.
 *
 * \if CppDoc
 *   \param solnParam  The class that will be filled with solution
 *                     parameters data.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *  \return  Returns TdfSolutionParameters containing the solution parameters.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setSolutionParameters()
 */
inline TDF::TdfStatus TdfIO::solutionParameters( TdfSolutionParameters& solnParam ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_solutionParameters( vData, solnParam.vData ) );
}


/*----------------------------------------------------------------------
 *  TdfIO::setScenario
 */
/*!
 * \brief Sets scenario data for the model.
 *
 * The scenario data is set by copying data from the specified
 * TdfScenario class.
 *
 * \param scenario  The class that contains the scenario data to be set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa scenario()
 */
inline TDF::TdfStatus TdfIO::setScenario( const TdfScenario& scenario )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setScenario( vData, scenario.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::scenario
 */
/*!
 * \brief Retrieves scenario data for the model.
 *
 * \if CppDoc
 *   \param scenario  The class that will be filled with scenario data.
 *
 *   \return Returns TDF::Success upon successful completion.
 *           Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfScenario containing the model scenario data.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setScenario()
 */
inline TDF::TdfStatus TdfIO::scenario( TdfScenario& scenario ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_scenario( vData, scenario.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setWindConvectionModel
 */
/*!
 * \brief  Sets the wind convection model data
 *
 *  The wind convection model specifies which model is to be used for
 *  modeling the wind convection.  See the documentation for
 *  TdfWindModel for more information.
 *
 * \param wind  Wind convection model data to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  windConvectionModel()
 */
inline TDF::TdfStatus TdfIO::setWindConvectionModel( const TdfWindModel& wind )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setWindConvectionModel( vData, wind.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::windConvectionModel
 */
/*!
 * \brief  Retrieves the wind convection model data
 *
 * \if CppDoc
 *   \param wind  Return value.  The wind convection model data
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfWindModel containing the wind convection model data
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setWindConvectionModel()
 */
inline TDF::TdfStatus TdfIO::windConvectionModel( TdfWindModel& wind ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_windConvectionModel( vData, wind.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setHumanData
 */
/*!
 * \brief Sets the human data
 *
 * \param human Human data to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::setHumanData( const TdfHumanData& human )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setHumanData( vData, human.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::humanData
 */
/*!
 * \brief Retrieves the human data
 *
 * \if CppDoc
 *   \param human  Return value. The human data
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfHumanData containing the human data
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::humanData( TdfHumanData& human ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_humanData( vData, human.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setBatteryData
 */
/*!
 * \brief Sets the battery data
 *
 * \param battery Battery data to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::setBatteryData( const TdfBatteryData& battery )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setBatteryData( vData, battery.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::batteryData
 */
/*!
 * \brief Retrieves the battery data
 *
 * \if CppDoc
 *   \param battery Return value. The battery data
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfBatteryData containing the battery data
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::batteryData( TdfBatteryData& battery ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_batteryData( vData, battery.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::readResults
 */
/*!
 * \brief  Reads the thermal results from the Tdf file into memory
 *
 * The results are loaded from the Tdf file specified in the most recent call
 * of readFile() and replace any previously loaded results.
 *
 * The thermal results for individual time steps are not loaded until
 * accessed by other results functions in this class.
 *
 * If there are no results in the file, this function will fail.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  readResults(const std::string fileName),
 *      clearResults(), readSignatureResults()
 */
inline TDF::TdfStatus TdfIO::readResults()
{
  return static_cast<TDF::TdfStatus>( TdfIO_readResults( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::readResults
 */
/*!
 * \brief  Reads the thermal results from the specified Tdf file into memory
 *
 * The results are loaded from the specified Tdf file and replace any
 * previously loaded results. The specified Tdf file must match the geometry
 * of the Tdf file in the most recent call of readFile().
 *
 * The thermal results for individual time steps are not loaded until
 * accessed by other results functions in this class.
 *
 * If there are no results in the file, this function will fail.
 *
 * \param fileName  Tdf to read results from. This name must also include
 *                  the path, so that the file can be found.
 *                  If this file does not contain results or if the geometry
 *                  in this file does not match the currently loaded geometry,
 *                  this function will fail.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  readResults(),
 *      clearResults(), readSignatureResults()
 */
// NOTE: Passing string by value to avoid a swig/python memory leak.  If/when
//       the swig bug is fixed, this can be changed back to passing by reference.
inline TDF::TdfStatus TdfIO::readResults( const std::string fileName )
{
  return static_cast<TDF::TdfStatus>( TdfIO_readResults1( vData, fileName.c_str() ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::clearResults
 */
/*!
 * \brief  Clears the thermal results data from memory.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  readResults(), clearSignatureResults()
 */
inline TDF::TdfStatus TdfIO::clearResults()
{
  return static_cast<TDF::TdfStatus>( TdfIO_clearResults( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalResultsAvailable
 */
/*!
 * \brief  Returns whether there are thermal results available in the file
 *
 * \return  Returns true if the file contains thermal results.
 *          Returns false if otherwise.
 *
 * \sa  readResults()
 */
inline bool TdfIO::thermalResultsAvailable() const
{
  return TaiIntToBool( TdfIO_thermalResultsAvailable( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::timeStepCount
 */
/*!
 * \brief  Retrieves the number of time steps of thermal result data
 *         that has loaded into memory
 *
 * \return  Returns the number of time steps of thermal data available
 *
 * \sa  validTimeStep(), time(), validTime(), signatureTimeStepCount()
 */
inline int TdfIO::timeStepCount() const
{
  return TdfIO_timeStepCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::time
 */
/*!
 * \brief  Retrieves the time for the specified thermal time step
 *
 *  This time can be one of two values.  If the model was run with a
 *  bounding box environment, this time is a relative time, defined to be
 *  the number of seconds from the start of solution.  If the model was
 *  run with a natural environment, this time is defined to be the number
 *  of seconds from 12:00:00 noon, December 31, 1899 GMT.
 *
 * \param timeStep   Time step to retrieve the time for
 *
 * \return  Returns the time.  If any parameters are out of range, the
 *          value returned will be 0.0.
 *
 * \sa  timeStepCount(), validTime(), validTimeStep(), signatureTime()
 */
inline double TdfIO::time( int timeStep ) const
{
  return TdfIO_time( vData, timeStep );
}

/*----------------------------------------------------------------------
 *  TdfIO::validTime
 */
/*!
 * \brief  Checks to see if the specified time is present in the thermal
 *         results data
 *
 * \param time  Time to check if present.  The definition of what the
 *              time should be is in the time() function documentation.
 *
 * \return  Returns true if the time is present, false otherwise
 *
 * \sa  timeStepCount(), time(), validTimeStep(), validSignatureTime()
 */
inline bool TdfIO::validTime( double time ) const
{
  return TaiIntToBool( TdfIO_validTime( vData, time ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::validTimeStep
 */
/*!
 * \brief  Checks the specified time step index to see if it is within range
 *
 *  The valid range for the time step index is [0 - nTimeSteps], where
 *  nTimeSteps can be retrieved using the timeStepCount() function.
 *
 * \param timeStep  Time step index to check
 *
 * \return  Returns true if the time step index is within range,
 *          false otherwise
 *
 * \sa  validTime(), timeStepCount(), time(), validSignatureTimeIndex()
 */
inline bool TdfIO::validTimeStep( int timeStep ) const
{
  return TaiIntToBool( TdfIO_validTimeStep( vData, timeStep ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::transientInitializationTimeCount
 */
/*!
 * \brief  Retrieves the number of transient initialization times available
 *         in the results.
 *
 * \return  Returns the number of transient initialization times available
 *
 * \sa  transientInitializationTime()
 */
inline int TdfIO::transientInitializationTimeCount() const
{
  return TdfIO_transientInitializationTimeCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::transientInitializationTime
 */
/*!
 * \brief  Retrieves the transient initialization time stored at the given
 *         index.
 *
 *  The valid range for the index is [0 - nTimes-1], where nTimes can be
 *  retrieved using the transientInitializationTimeCount() function.
 *
 *  This time can be one of two values. If the model was run with a
 *  bounding box environment, this time is a relative time, defined to be
 *  the number of seconds from the start of solution.  If the model was
 *  run with a natural environment, this time is defined to be the number
 *  of seconds from 12:00:00 noon, December 31, 1899 GMT.
 *
 * \param index  Index to retrieve time for
 * \if CppDoc
 *   \param time   Return value. The transient initialization time. If the index
 *                 is out of range, the value returned will be 0.0.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the transient initialization time.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  transientInitializationTimeCount()
 */
inline TdfIO::TdfStatus TdfIO::transientInitializationTime( int index, double& time ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_transientInitializationTime( vData, index, &time ) );
}


/*----------------------------------------------------------------------
 *  TdfIO::solarLoad
 */
/*!
 * \brief Retrieves solar irradiance incident on the requested element face.
 *
 *  Retrieves the irradiance incident on the specified element face.
 *  The element must have geometry associated with it. This value is
 *  in W/m^2 in the plane of the element. It includes both the direct
 *  solar (aka beam solar) and the scattered solar (aka diffuse solar).
 *  It can be multipled by the area of the face in m^2 to determine the
 *  incident solar energy per second that comes directly from the Sun
 *  and the part that is scattered by the atmosphere. It does not
 *  include any solar energy that is reflected onto the face by
 *  the background or other elements in the model.
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param face       If face is TDF::Front, the solar incident on the
 *                   front side of the element will be returned.  If face
 *                   is TDF::Back, the solar incident on the back side of
 *                   the element will be returned (TDF::Back is only
 *                   applicable with two sided elements).
 *
 * \return  Returns the irradiance in W/m^2.  If an error occurs, this
 *          value will be equal to TDF::InvalidRadiance.
 *
 * \sa  temperatureFace(), averagePartTemperatureFace(),
 *      heatRateFace(), heatRateFluxFace()
 *      radianceFace(), apparentTemperatureFace()
 */
inline float TdfIO::solarLoad( int elementID, int timeStep, TdfFace face ) const
{
  return TdfIO_solarLoad( vData, elementID, timeStep, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::solarDirection
 */
/*!
 * \brief Finds solar direction corresponding to a specified thermal time step
 *
 *  Finds solar direction corresponding to a specified thermal time step. The
 *  thermal time step must be valid and the model must use a "natural
 *  environment". The unit normal points from the model towards the Sun and
 *  is expressed in the world coordinate system in terms of East, North and UP.
 *
 * \param thermalTimeIdx A thermal time step index
 * \if CppDoc
 *   \param sunEast      Returns the easterly-component of a normalized vector
 *                       pointing from the model towards the Sun
 *   \param sunNorth     Returns the northerly-component of a normalized vector
 *                       pointing from the model towards the Sun
 *   \param sunUp        Returns he upward-component of a normalized vector
 *                       pointing from the model towards the Sun
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *            For the failed case, unit vector ( 0, 0, 1 ) is returned
 * \elseif PyDoc
 *   \return  Returns list [sunEast, sunNorth, sunUp]
 *            - sunEast:  Easterly-component of a normalized vector pointing
 *                        from the model towards the Sun
 *            - sunNorth: Northerly-component of a normalized vector pointing
 *                        from the model towards the Sun
 *            - sunUp:    Upward-component of a normalized vector pointing from
 *                        the model towards the Sun
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::solarDirection( int thermalTimeIdx,
                                             float& sunEast,
                                             float& sunNorth,
                                             float& sunUp ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_solarDirection( vData, thermalTimeIdx, &sunEast, &sunNorth, &sunUp ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::loadResultsForTimeStep
 */
/*!
 * \brief  Loads all result data for a specified time step into memory.
 *
 *  This function loads all result data for a specified time step into memory
 *  which may improve the speed of retrieving results for many elements at
 *  the same time step.
 *
 *  If using TdfIO::temperatureFace(), TdfIO::heatRateFace(), or TdfIO::heatRateFluxFace()
 *  to retrieve results for multiple elements at the same time step, calling
 *  this function to load results for the time step may improve the retrieval
 *  speed.
 *
 * \param timeStep   Time step to load into memory.  This is the 0-based
 *                   index of the time steps that were saved in the thermal
 *                   results.  It is verified with the validTimeStep() function.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa temperatureFace(), heatRateFace(), heatRateFluxFace()
 */
inline TDF::TdfStatus TdfIO::loadResultsForTimeStep( int timeStep ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_loadResultsForTimeStep( vData, timeStep ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::temperatureFace
 */
/*!
 * \brief  Retrieves the temperature of the specified element
 *
 *  Retrieves the temperature of the specified element, which must have
 *  geometry associated with it.  This function cannot be used to retrieve
 *  the temperature of anything that does not have geometry.  To do so,
 *  use the TdfIO::temperatureNoGeom() function.
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param face       If face is TDF::Front, the temperature of the
 *                   front side of the element will be returned.  If face
 *                   is TDF::Back, the temperature of the back side of
 *                   the element will be returned (TDF::Back is only
 *                   applicable with two sided elements).
 *
 * \return  Returns the temperature in Kelvin.  If an error occurs, this
 *          value will be equal to TDF::InvalidTemperature.
 *
 * \sa  temperatureNoGeom(), temperatureLayer(), averagePartTemperatureFace(),
 *      heatRateFace(), heatRateFluxFace(),
 *      radianceFace(), apparentTemperatureFace(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::temperatureFace( int elementID, int timeStep, TdfFace face ) const
{
  return TdfIO_temperature( vData, elementID, timeStep, face );
}
/*!
 * \deprecated  See TdfIO::temperatureFace()
 */
inline float TdfIO::temperature( int elementID, int timeStep, TdfFace face ) const
{
  return temperatureFace( elementID, timeStep, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::temperatureLayer
 */
/*!
 * \brief  Retrieves the temperature of the specified element
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param layerIndex Index of the layer for which the temperature is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *
 * \return  Returns the temperature in Kelvin.  If an error occurs, this
 *          value will be equal to TDF::InvalidTemperature.
 *
 * \sa  temperatureFace(), temperatureNoGeom()
 *      loadResultsForTimeStep()
 */
inline float TdfIO::temperatureLayer( int elementID, int timeStep, int layerIndex ) const
{
  return TdfIO_temperature1( vData, elementID, timeStep, layerIndex );
}
/*!
 * \deprecated  See TdfIO::temperatureLayer()
 */
inline float TdfIO::temperature( int elementID, int timeStep, int layerIndex ) const
{
  return temperatureLayer( elementID, timeStep, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::temperatureNoGeom
 */
/*!
 * \brief  Retrieves the temperature of the specified geometry-less entity..
 *
 *  Retrieves the temperature of the specified element, which does not have
 *  geometry associated with it.  This function cannot be used to retrieve
 *  the temperature of anything that does have geometry.  To do so, use the
 *  TdfIO::temperatureFace() function.
 *
 * \param entity     Entity to retrieve the temperature for.
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param partID     ID of the geometryless part to retrieve the temperature
 *                   for.  This parameter is only used if the entity type
 *                   is TDF::Part.
 *
 * \return  Returns the temperature in Kelvin.  If an error occurs, this
 *          value will be equal to TDF::InvalidTemperature.
 *
 * \sa  temperatureFace(), temperatureLayer(),
 *      averagePartTemperatureFace(),
 *      heatRateFace(), heatRateFluxFace(),
 *      radianceNoGeom(), apparentTemperatureNoGeom(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::temperatureNoGeom( NoGeomEntity entity, int timeStep, int partID ) const
{
  return TdfIO_temperature2( vData, entity, timeStep, partID );
}
/*!
 * \deprecated  See TdfIO::temperatureNoGeom()
 */
inline float TdfIO::temperature( NoGeomEntity entity, int timeStep, int partID ) const
{
  return temperatureNoGeom( entity, timeStep, partID );
}

/*----------------------------------------------------------------------
 *  TdfIO::humidityRatio
 */
/*!
 * \brief  Retrieves the humidity ratio of the specified element
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the humidity ratio is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param layerIndex Index of the layer for which the humidity ratio is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *
 * \return  Returns the humidity ratio (unitless).  If an error occurs, this
 *          value will be equal to TDF::InvalidTemperature.
 *
 * \sa  temperatureFace()
 */
inline float TdfIO::humidityRatio( int elementID, int timeStep, int layerIndex ) const
{
  return TdfIO_humidityRatio( vData, elementID, timeStep, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::ambientHumidityRatio
 */
/*!
 * \brief  Retrieves the ambient humidity ratio of the specified element
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the ambient humidity ratio is desired.
 *                   This is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param layerIndex Index of the layer for which the ambient humidity ratio is
 *                   desired. Layer 0 is the front face, layer 1 is the layer
 *                   below the front, etc.
 *
 * \return  Returns the ambient humidity ratio (unitless).  If an error occurs,
 *          this value will be equal to TDF::InvalidTemperature.
 */
inline float TdfIO::ambientHumidityRatio( int elementID, int timeStep, int layerIndex ) const
{
  return TdfIO_ambientHumidityRatio( vData, elementID, timeStep, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::liquidContent
 */
/*!
 * \brief  Retrieves the liquid content of the specified element
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the liquid content is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param layerIndex Index of the layer for which the liquid content is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *
 * \return  Returns the liquid content in liters.  If an error occurs, this
 *          value will be equal to 0.0.
 */
inline float TdfIO::liquidContent( int elementID, int timeStep, int layerIndex ) const
{
  return TdfIO_liquidContent( vData, elementID, timeStep, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::relativeHumidity
 */
/*!
 * \brief  Retrieves the relative humidity of the specified element
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the relative humidity is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param layerIndex Index of the layer for which the relative humidity is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *
 * \return  Returns the relative humidity in % (0-100%).  If an error occurs, this
 *          value will be equal to 0.0.
 */
inline float TdfIO::relativeHumidity( int elementID, int timeStep, int layerIndex ) const
{
  return TdfIO_relativeHumidity( vData, elementID, timeStep, layerIndex );
}

/*!
 * \brief Returns the temperature for all vertices in the model at the given
 *        timestep and face.
 *
 * This function returns the area-weighted average temperatures at each vertex
 * in the model.  The return value is indexed to the vertex numbers, not their
 * IDs.  The vertexID function can be used to get the IDs for the associated
 * vertices.
 *
 * \if CppDoc
 *   \param temperatures Return value. This vector will be resized to the number
 *                       of vertices in the model and whatever data it contained
 *                       will be replaced.  The values will be temperatures in
 *                       Kelvin, solved at element centroids and area-weighted
 *                       averaged to vertices.  The ordering will match the
 *                       indices that can be passed to vertexID()
 * \endif
 * \param timeStep Time step for which the temperature is desired.  This is
 *                 the 0-based index of the time steps that were saved in the
 *                 thermal results.  It is verified with the validTimeStep()
 *                 function.
 * \param face If face is TDF::Front, the temperature of the front side of the
 *             element will be returned.  If face is TDF::Back, the
 *             temperature of the back side of the element will be returned
 *             (TDF::Back is only applicable with two sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list containing vertex temperatures sized to the
 *            number of vertices in the model. The values will be temperatures
 *            in Kelvin, solved at element centroids and area-weighted
 *            averaged to vertices.  The ordering will match the
 *            indices that can be passed to vertexID()
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::vertexTemperatures( std::vector<float>& temperatures,
                                                 int timeStep,
                                                 TDF::TdfFace face ) const
{
  if ( numberOfVertices() == 0 ) {
    return TDF::Failure;
  }
  temperatures.resize( numberOfVertices() );
  return static_cast<TDF::TdfStatus>(
    TdfIO_vertexTemperatures( vData, &temperatures[0], (int)temperatures.size(), timeStep, face ) );
}

/*!
 * \brief Returns the temperature for all elements in the model at the given
 *        timestep and face.
 *
 * This function returns the temperatures at each element in the model.  The
 * return value is indexed to the element numbers, not their IDs.  elementID()
 * can be used to get the IDs for the associated elements.
 *
 * \if CppDoc
 *   \param temperatures Return value. This vector will be resized to the number
 *                       of elements in the model and whatever data it contained
 *                       will be replaced.  The values will be temperatures in
 *                       Kelvin.  The ordering will match the indices that can
 *                       be passed to elementID()
 * \endif
 * \param timeStep Time step for which the temperature is desired.  This is
 *                 the 0-based index of the time steps that were saved in the
 *                 thermal results.  It is verified with the validTimeStep()
 *                 function.
 * \param face If face is TDF::Front, the temperature of the front side of the
 *             element will be returned.  If face is TDF::Back, the
 *             temperature of the back side of the element will be returned
 *             (TDF::Back is only applicable with two sided elements).  If an
 *             element is lacking the specified face, its temperature in the
 *             array will be TDF::InvalidTemperature.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list containing element temperatures sized to the
 *            number of elements in the model. The values will be temperatures
 *            in Kelvin.  The ordering will match the indices that can be passed
 *            to elementID()
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::elementTemperaturesFace( std::vector<float>& temperatures,
                                                      int timeStep,
                                                      TdfFace face ) const
{
  if ( numberOfElements() == 0 ) {
    return TDF::Failure;
  }
  temperatures.resize( numberOfElements() );
  return static_cast<TDF::TdfStatus>( TdfIO_elementTemperatures( vData,
                                                                 &temperatures[0],
                                                                 (int)temperatures.size(),
                                                                 timeStep,
                                                                 face ) );
}
/*!
 * \deprecated  See TdfIO::elementTemperaturesFace()
 */
inline TDF::TdfStatus TdfIO::elementTemperatures( std::vector<float>& temperatures,
                                                  int timeStep,
                                                  TdfFace face ) const
{
  return elementTemperaturesFace( temperatures, timeStep, face );
}

/*!
 * \brief Returns the temperature for all elements in the model at the given
 *        timestep and layer.
 *
 * This function returns the temperatures at each element in the model.  The
 * return value is indexed to the element numbers, not their IDs.  elementID()
 * can be used to get the IDs for the associated elements.
 *
 * \if CppDoc
 *   \param temperatures Return value. This vector will be resized to the number
 *                       of elements in the model and whatever data it contained
 *                       will be replaced.  The values will be temperatures in
 *                       Kelvin.  The ordering will match the indices that can
 *                       be passed to elementID()
 * \endif
 * \param timeStep Time step for which the temperature is desired.  This is
 *                 the 0-based index of the time steps that were saved in the
 *                 thermal results.  It is verified with the validTimeStep()
 *                 function.
 * \param layerIndex The layer for which to retrieve results.  If not all
 *                   elements have such a layer, their temperatures in the
 *                   array will be TDF::InvalidTemperature.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list containing element temperatures sized to the
 *            number of elements in the model. The values will be temperatures
 *            in Kelvin.  The ordering will match the indices that can be passed
 *            to elementID()
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::elementTemperaturesLayer( std::vector<float>& temperatures,
                                                       int timeStep,
                                                       int layerIndex ) const
{
  if ( numberOfElements() == 0 ) {
    return TDF::Failure;
  }
  temperatures.resize( numberOfElements() );
  return static_cast<TDF::TdfStatus>( TdfIO_elementTemperatures1( vData,
                                                                  &temperatures[0],
                                                                  (int)temperatures.size(),
                                                                  timeStep,
                                                                  layerIndex ) );
}
/*!
 * \deprecated  See TdfIO::elementTemperaturesLayer()
 */
inline TDF::TdfStatus TdfIO::elementTemperatures( std::vector<float>& temperatures,
                                                  int timeStep,
                                                  int layerIndex ) const
{
  return elementTemperaturesLayer( temperatures, timeStep, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalProbeTemperature
 */
/*!
 * \brief  Retrieves the temperature for the thermal probe at the given
 *         time step.
 *
 * The readResults() function needs to be called prior to this function for
 * temperatures to be available.
 *
 * \param probeID   ID of thermal probe to retrieve temperature for
 * \param timeStep  Time step at which to retrieve temperature
 *
 * \return  Returns temperature (K) for the specified thermal probe at
 *          the specified time step. If an error occurs, this value will
 *          be equal to TDF::InvalidTemperature.
 */
inline float TdfIO::thermalProbeTemperature( int probeID, int timeStep ) const
{
  return TdfIO_thermalProbeTemperature( vData, probeID, timeStep );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalProbeNearestElemID
 */
/*!
 * \brief  Retrieves the ID of the nearest element to the given thermal
 *         probe.
 *
 * The readResults() function needs to be called prior to this function for
 * the nearest element ID to be available.
 *
 * \param probeID   ID of thermal probe to retrieve the nearest element
 *                  ID for.
 *
 * \return  Returns ID of the nearest element to the thermal probe.
 *          If an error occurs, this value will be equal to TDF::InvalidID.
 */
inline int TdfIO::thermalProbeNearestElemID( int probeID ) const
{
  return TdfIO_thermalProbeNearestElemID( vData, probeID );
}

/*----------------------------------------------------------------------
 *  TdfIO::fluidStreamNodeTemperature
 */
/*!
 * \brief  Retrieves the temperature of the specified fluid stream node given
 *         a node index into the fluid stream.
 *
 * \param partID    ID of the fluid stream part to retrieve properties for.
 * \param nodeIdx   Index of the node in the fluid stream.
 * \param timeStep  Time step for which the temperature is desired.  This
 *                  is the 0-based index of the time steps that were
 *                  saved in the thermal results.  It is verified with
 *                  the validTimeStep() function.
 *
 * \return  Returns the temperature of a fluid node in Kelvin.  If an error
 *          occurs, this value will be equal to TDF::InvalidTemperature.
 */
inline float TdfIO::fluidStreamNodeTemperature( int partID, int nodeIdx, int timeStep ) const
{
  return TdfIO_fluidStreamNodeTemperature( vData, partID, nodeIdx, timeStep );
}


/*----------------------------------------------------------------------
 *  TdfIO::exhaustStreamNodeTemperature
 */
/*!
 * \brief  Retrieves the temperature of the specified exhaust stream node given
 *         a node index into the exhaust stream.
 *
 * \param partID    ID of the exhaust stream part to retrieve properties for.
 * \param nodeIdx   Index of the node in the exhaust stream.
 * \param timeStep  Time step for which the temperature is desired.  This
 *                  is the 0-based index of the time steps that were
 *                  saved in the thermal results.  It is verified with
 *                  the validTimeStep() function.
 *
 * \return  Returns the temperature of a exhaust node in Kelvin.  If an error
 *          occurs, this value will be equal to TDF::InvalidTemperature.
 */
inline float TdfIO::exhaustStreamNodeTemperature( int partID, int nodeIdx, int timeStep ) const
{
  return TdfIO_exhaustStreamNodeTemperature( vData, partID, nodeIdx, timeStep );
}


/*----------------------------------------------------------------------
 *  TdfIO::patchTemperatureFace
 */
/*!
 * \brief  Retrieves the temperature of the specified patch
 *
 *  Retrieves the temperature of the specified patch, which must have
 *  geometry associated with it.  This function assumes that all elements
 *  in the patch have the same temperature, and simply retrieves the
 *  temperature for the first element in the patch.
 *
 * \param patchID    ID number for the patch (must be >= 1)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param face       If face is TDF::Front, the temperature of the
 *                   front side of the patch will be returned.  If face
 *                   is TDF::Back, the temperature of the back side of
 *                   the patch will be returned (TDF::Back is only
 *                   applicable with two sided patches).
 *
 * \return  Returns the temperature in Kelvin.  If an error occurs, this
 *          value will be equal to TDF::InvalidTemperature.
 *
 * \sa  patchTemperatureLayer(),
 *      temperatureFace(), averagePartTemperatureFace(),
 *      patchHeatRateFace(), patchHeatRateFluxFace(),
 *      patchRadiance(), patchApparentTemperature()
 */
inline float TdfIO::patchTemperatureFace( int patchID, int timeStep, TdfFace face ) const
{
  return TdfIO_patchTemperature( vData, patchID, timeStep, face );
}
/*!
 * \deprecated  See TdfIO::patchTemperatureFace()
 */
inline float TdfIO::patchTemperature( int patchID, int timeStep, TdfFace face ) const
{
  return patchTemperatureFace( patchID, timeStep, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchTemperatureLayer
 */
/*!
 * \brief  Retrieves the temperature of the specified patch
 *
 * \param patchID    ID number for the patch (must be >= 1)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param layerIndex Index of the layer for which the temperature is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *
 * \return  Returns the temperature in Kelvin.  If an error occurs, this
 *          value will be equal to TDF::InvalidTemperature.
 *
 * \sa  patchTemperatureFace()
 */
inline float TdfIO::patchTemperatureLayer( int patchID, int timeStep, int layerIndex ) const
{
  return TdfIO_patchTemperature1( vData, patchID, timeStep, layerIndex );
}
/*!
 * \deprecated  See TdfIO::patchTemperatureLayer()
 */
inline float TdfIO::patchTemperature( int patchID, int timeStep, int layerIndex ) const
{
  return patchTemperatureLayer( patchID, timeStep, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::moisture
 */
/*!
 * \brief  Retrieves the moisture in the specified element
 *
 *  Retrieves the moisture content of the specified element, which must have
 *  geometry associated with it.
 *  If there is no moisture associated with the element, returns 0.
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the moisture is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param layerIndex Index of the layer for which the moisture is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *
 * \return  Returns the moisture content of the element,
 *          m^3-water/m^3-total.  If an error occurs,
 *          this value will be 0.
 *
 * \sa  temperatureFace()
 */
inline float TdfIO::moisture( int elementID, int timeStep, int layerIndex ) const
{
  return TdfIO_moisture( vData, elementID, timeStep, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::averagePartTemperatureFace
 */
/*!
 * \brief  Retrieves the average temperature of the specified part
 *
 *  Retrieves the average temperature of the specified part.  The
 *  temperature is area averaged with all the elements in the part.  If
 *  the part does not have geometry, the temperature that is returned is
 *  the part temperature.  In that case, this function should return the
 *  same value as the TdfIO::temperatureNoGeom() function.
 *
 * \param partID     ID number for the part (must be >= 0)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param face       If face is TDF::Front, the average temperature of the
 *                   front side of the part will be returned.  If face
 *                   is TDF::Back, the temperature of the back side of
 *                   the part will be returned (TDF::Back is only applicable
 *                   with two sided parts).  If the specified part is a
 *                   geometryless part, this parameter is ignored, as
 *                   geometryless parts do not have sides.
 *
 * \return  Returns the temperature in Kelvin.  If an error occurs, this
 *          value will be equal to TDF::InvalidTemperature.
 *
 * \sa  averagePartTemperatureLayer(), temperatureFace(), temperatureNoGeom(),
 *      partHeatRateFace(), partHeatRateFluxFace(), thermalPartResultsFace()
 */
inline float TdfIO::averagePartTemperatureFace( int partID, int timeStep, TDF::TdfFace face ) const
{
  return TdfIO_averagePartTemperature( vData, partID, timeStep, face );
}
/*!
 * \deprecated  See TdfIO::averagePartTemperatureFace()
 */
inline float TdfIO::averagePartTemperature( int partID, int timeStep, TDF::TdfFace face ) const
{
  return averagePartTemperatureFace( partID, timeStep, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::averagePartTemperatureLayer
 */
/*!
 * \brief  Retrieves the average temperature of the specified part
 *
 * \param partID     ID number for the part (must be >= 0)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param layerIndex Index of the layer for which the temperature is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.  If the specified part is a geometryless
 *                   part, this parameter is ignored, as geometryless parts
 *                   do not have sides.
 *
 * \return  Returns the temperature in Kelvin.  If an error occurs, this
 *          value will be equal to TDF::InvalidTemperature.
 *
 * \sa  averagePartTemperatureFace()
 */
inline float TdfIO::averagePartTemperatureLayer( int partID, int timeStep, int layerIndex ) const
{
  return TdfIO_averagePartTemperature1( vData, partID, timeStep, layerIndex );
}
/*!
 * \deprecated  See TdfIO::averagePartTemperatureLayer()
 */
inline float TdfIO::averagePartTemperature( int partID, int timeStep, int layerIndex ) const
{
  return averagePartTemperatureLayer( partID, timeStep, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalPartResultsFace
 */
/*!
 * \brief  Retrieves the min temperature, max temperature, and average
 *         part temperature for the specified part
 *
 *  This function finds the temperature of the warmest element in the part,
 *  the temperature of the coolest element in the part, and the area weighted
 *  average temperature of the part.  If the part does not have geometry,
 *  all three values will be the same, and will be the same value as that
 *  returned by TdfIO::temperatureNoGeom().
 *
 * \param partID     ID number for the part (must be >= 0)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \if CppDoc
 *   \param minTemp  Return value.  The minimum element temperature that
 *                   is in the part.
 *   \param maxTemp  Return value.  The maximum element temperature that
 *                   is in the part.
 *   \param aveTemp  Return value.  The average temperature of the part.
 * \endif
 * \param face       If face is TDF::Front, the average temperature of the
 *                   front side of the part will be returned.  If face
 *                   is TDF::Back, the temperature of the back side of
 *                   the part will be returned (TDF::Back is only applicable
 *                   with two sided parts).  If the specified part is a
 *                   geometryless part, this parameter is ignored, as
 *                   geometryless parts do not have sides.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [minTemp, maxTemp, aveTemp]
 *            - minTemp:  The minimum element temperature that is in the part.
 *            - maxTemp:  The maximum element temperature that is in the part.
 *            - aveTemp:  The average temperature of the part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  thermalPartResultsLayer(),
 *      thermalPartResultsElemFace(),
 *      thermalPartResultsElemLayer()
 */
inline TDF::TdfStatus TdfIO::thermalPartResultsFace( int partID,
                                                     int timeStep,
                                                     float& minTemp,
                                                     float& maxTemp,
                                                     float& aveTemp,
                                                     TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_thermalPartResults( vData, partID, timeStep, &minTemp, &maxTemp, &aveTemp, face ) );
}
/*!
 * \deprecated  See TdfIO::thermalPartResultsFace()
 */
inline TDF::TdfStatus TdfIO::thermalPartResults( int partID,
                                                 int timeStep,
                                                 float& minTemp,
                                                 float& maxTemp,
                                                 float& aveTemp,
                                                 TdfFace face ) const
{
  return thermalPartResultsFace( partID, timeStep, minTemp, maxTemp, aveTemp, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalPartResultsLayer
 */
/*!
 * \brief  Retrieves the min temperature, max temperature, and average
 *         part temperature for the specified part
 *
 * \param partID     ID number for the part (must be >= 0)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \if CppDoc
 *   \param minTemp  Return value.  The minimum element temperature that
 *                   is in the part.
 *   \param maxTemp  Return value.  The maximum element temperature that
 *                   is in the part.
 *   \param aveTemp  Return value.  The average temperature of the part.
 * \endif
 * \param layerIndex Index of the layer for which the temperature is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.  If the specified part is a geometryless
 *                   part, this parameter is ignored, as geometryless parts
 *                   do not have sides.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [minTemp, maxTemp, aveTemp]
 *            - minTemp:  The minimum element temperature that is in the part.
 *            - maxTemp:  The maximum element temperature that is in the part.
 *            - aveTemp:  The average temperature of the part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  thermalPartResultsFace(),
 *      thermalPartResultsElemFace(),
 *      thermalPartResultsElemLayer()
 */
inline TDF::TdfStatus TdfIO::thermalPartResultsLayer( int partID,
                                                      int timeStep,
                                                      float& minTemp,
                                                      float& maxTemp,
                                                      float& aveTemp,
                                                      int layerIndex ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_thermalPartResults1( vData,
                                                                 partID,
                                                                 timeStep,
                                                                 &minTemp,
                                                                 &maxTemp,
                                                                 &aveTemp,
                                                                 layerIndex ) );
}
/*!
 * \deprecated  See TdfIO::thermalPartResultsLayer()
 */
inline TDF::TdfStatus TdfIO::thermalPartResults( int partID,
                                                 int timeStep,
                                                 float& minTemp,
                                                 float& maxTemp,
                                                 float& aveTemp,
                                                 int layerIndex ) const
{
  return thermalPartResultsLayer( partID, timeStep, minTemp, maxTemp, aveTemp, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalPartResultsElemFace
 */
/*!
 * \brief  Retrieves the min temperature, max temperature, and average
 *         part temperature for the specified part
 *
 * \param partID     ID number for the part (must be >= 0)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \if CppDoc
 *   \param minTempElemId
 * 		     Return value. The element ID of the element with the min
 * 		     temperature for the given part.
 *   \param maxTempElemId
 * 		     Return value. The element ID of the element with the max
 * 		     temperature for the given part.
 *   \param minTemp  Return value.  The minimum element temperature that
 *                   is in the part.
 *   \param maxTemp  Return value.  The maximum element temperature that
 *                   is in the part.
 *   \param aveTemp  Return value.  The average temperature of the part.
 * \endif
 * \param face       If face is TDF::Front, the average temperature of the
 *                   front side of the part will be returned.  If face
 *                   is TDF::Back, the temperature of the back side of
 *                   the part will be returned (TDF::Back is only applicable
 *                   with two sided parts).  If the specified part is a
 *                   geometryless part, this parameter is ignored, as
 *                   geometryless parts do not have sides.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [minTempElemId, maxTempElemId, minTemp, maxTemp, aveTemp]
 *            - minTempElemId: The element ID of the element with the min
 *                             temperature for the given part.
 *            - maxTempElemId: The element ID of the element with the max
 *                             temperature for the given part.
 *            - minTemp:  The minimum element temperature that is in the part.
 *            - maxTemp:  The maximum element temperature that is in the part.
 *            - aveTemp:  The average temperature of the part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  thermalPartResultsFace(),
 *      thermalPartResultsLayer(),
 *      thermalPartResultsElemLayer()
 */
inline TDF::TdfStatus TdfIO::thermalPartResultsElemFace( int partID,
                                                         int timeStep,
                                                         int& minTempElemId,
                                                         int& maxTempElemId,
                                                         float& minTemp,
                                                         float& maxTemp,
                                                         float& aveTemp,
                                                         TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_thermalPartResults2( vData,
                                                                 partID,
                                                                 timeStep,
                                                                 &minTempElemId,
                                                                 &maxTempElemId,
                                                                 &minTemp,
                                                                 &maxTemp,
                                                                 &aveTemp,
                                                                 face ) );
}
/*!
 * \deprecated  See TdfIO::thermalPartResultsElemFace()
 */
inline TDF::TdfStatus TdfIO::thermalPartResults( int partID,
                                                 int timeStep,
                                                 int& minTempElemId,
                                                 int& maxTempElemId,
                                                 float& minTemp,
                                                 float& maxTemp,
                                                 float& aveTemp,
                                                 TdfFace face ) const
{
  return thermalPartResultsElemFace( partID,
                                     timeStep,
                                     minTempElemId,
                                     maxTempElemId,
                                     minTemp,
                                     maxTemp,
                                     aveTemp,
                                     face );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalPartResultsElemLayer
 */
/*!
 * \brief  Retrieves the min temperature, max temperature, and average
 *         part temperature for the specified part
 *
 * \param partID     ID number for the part (must be >= 0)
 * \param timeStep   Time step for which the temperature is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \if CppDoc
 *   \param minTempElemId
 * 		     Return value. The element ID of the element with the min
 * 		     temperature for the given part.
 *   \param maxTempElemId
 * 		     Return value. The element ID of the element with the max
 * 		     temperature for the given part.
 *   \param minTemp  Return value.  The minimum element temperature that
 *                   is in the part.
 *   \param maxTemp  Return value.  The maximum element temperature that
 *                   is in the part.
 *   \param aveTemp  Return value.  The average temperature of the part.
 * \endif
 * \param layerIndex Index of the layer for which the temperature is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.  If the specified part is a geometryless
 *                   part, this parameter is ignored, as geometryless parts
 *                   do not have sides.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [minTempElemId, maxTempElemId, minTemp, maxTemp, aveTemp]
 *            - minTempElemId: The element ID of the element with the min
 *                             temperature for the given part.
 *            - maxTempElemId: The element ID of the element with the max
 *                             temperature for the given part.
 *            - minTemp:  The minimum element temperature that is in the part.
 *            - maxTemp:  The maximum element temperature that is in the part.
 *            - aveTemp:  The average temperature of the part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  thermalPartResultsFace(),
 *      thermalPartResultsLayer(),
 *      thermalPartResultsElemFace()
 */
inline TDF::TdfStatus TdfIO::thermalPartResultsElemLayer( int partID,
                                                          int timeStep,
                                                          int& minTempElemId,
                                                          int& maxTempElemId,
                                                          float& minTemp,
                                                          float& maxTemp,
                                                          float& aveTemp,
                                                          int layerIndex ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_thermalPartResults3( vData,
                                                                 partID,
                                                                 timeStep,
                                                                 &minTempElemId,
                                                                 &maxTempElemId,
                                                                 &minTemp,
                                                                 &maxTemp,
                                                                 &aveTemp,
                                                                 layerIndex ) );
}
/*!
 * \deprecated  See TdfIO::thermalPartResultsElemLayer()
 */
inline TDF::TdfStatus TdfIO::thermalPartResults( int partID,
                                                 int timeStep,
                                                 int& minTempElemId,
                                                 int& maxTempElemId,
                                                 float& minTemp,
                                                 float& maxTemp,
                                                 float& aveTemp,
                                                 int layerIndex ) const
{
  return thermalPartResultsElemLayer( partID,
                                      timeStep,
                                      minTempElemId,
                                      maxTempElemId,
                                      minTemp,
                                      maxTemp,
                                      aveTemp,
                                      layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::heatRateFace
 */
/*!
 * \brief  Retrieves the heat rate of the specified element
 *
 *  Retrieves the specified heat rate of the specified element, which must
 *  have geometry associated with it.  This function cannot be used to
 *  retrieve the heat rate of anything that does not have geometry.  To
 *  do so, use the TdfIO::heatRateNoGeom()
 *  function.
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param face       If face is TDF::Front, the heat rate of the
 *                   front side of the element will be returned.  If face
 *                   is TDF::Back, the heat rate of the back side of
 *                   the element will be returned (TDF::Back is only
 *                   applicable with two sided elements).
 *
 * \return  Returns the heat rate in Watts.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  heatRateLayer(), heatRateNoGeom(),
 *      partHeatRateFace(), temperatureFace(), heatRateFluxFace(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::heatRateFace( int elementID,
                                  int timeStep,
                                  TdfHeatRate heatType,
                                  TdfFace face ) const
{
  return TdfIO_heatRate( vData, elementID, timeStep, heatType, face );
}
/*!
 * \deprecated  See TdfIO::heatRateFace()
 */
inline float TdfIO::heatRate( int elementID,
                              int timeStep,
                              TdfHeatRate heatType,
                              TdfFace face ) const
{
  return heatRateFace( elementID, timeStep, heatType, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::heatRateLayer
 */
/*!
 * \brief  Retrieves the heat rate of the specified element
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param layerIndex Index of the layer for which the heat rate is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *
 * \return  Returns the heat rate in Watts.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  heatRateFace(), heatRateNoGeom(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::heatRateLayer( int elementID,
                                   int timeStep,
                                   TdfHeatRate heatType,
                                   int layerIndex ) const
{
  return TdfIO_heatRate1( vData, elementID, timeStep, heatType, layerIndex );
}
/*!
 * \deprecated  See TdfIO::heatRateLayer()
 */
inline float TdfIO::heatRate( int elementID,
                              int timeStep,
                              TdfHeatRate heatType,
                              int layerIndex ) const
{
  return heatRateLayer( elementID, timeStep, heatType, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::heatRateNoGeom
 */
/*!
 * \brief  Retrieves the heat rate of the specified entity
 *
 *  Retrieves the specified heat rate of the specified entity, which cannot
 *  have geometry associated with it.  This function cannot be used to
 *  retrieve the heat rate of anything that does have geometry.  To
 *  do so, use the TdfIO::heatRateFace()
 *  function.
 *
 * \param entity     Entity to retrieve the heat rate for.
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param partID     ID of the geometryless part to retrieve the heat rate
 *                   for.  This parameter is only used if the entity type
 *                   is TDF::Part.
 *
 * \return  Returns the heat rate in Watts.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  heatRateFace(), heatRateLayer(),
 *      partHeatRateFace(), temperatureFace(), heatRateFluxFace(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::heatRateNoGeom( NoGeomEntity entity,
                                    int timeStep,
                                    TdfHeatRate heatType,
                                    int partID ) const
{
  return TdfIO_heatRate2( vData, entity, timeStep, heatType, partID );
}
/*!
 * \deprecated  See TdfIO::heatRateNoGeom()
 */
inline float TdfIO::heatRate( NoGeomEntity entity,
                              int timeStep,
                              TdfHeatRate heatType,
                              int partID ) const
{
  return heatRateNoGeom( entity, timeStep, heatType, partID );
}


/*----------------------------------------------------------------------
 *  TdfIO::fluidStreamNodeHeatRate
 */
/*!
 * \brief  Retrieves the heat rate of the specified fluid stream node given
 *         a node index into the fluid stream.
 *
 * \param partID     ID of the fluid stream part to retrieve heat rate for.
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param nodeIndex  Index of the node in the fluid stream.
 *
 * \return  Returns the heat rate in Watts.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  fluidStreamNodeTemperature(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::fluidStreamNodeHeatRate( int partID,
                                             int timeStep,
                                             TdfHeatRate heatType,
                                             int nodeIndex ) const
{
  return TdfIO_fluidStreamNodeHeatRate( vData, partID, timeStep, heatType, nodeIndex );
}


/*----------------------------------------------------------------------
 *  TdfIO::fluidStreamNodeMassFlowRate
 */
/*!
 * \brief  Retrieves the mass flow rate of the specified fluid stream node given
 *         a node index into the fluid stream.
 *
 * \param partID     ID of the fluid stream part to retrieve mass flow rate for.
 * \param timeStep   Time step for which the mass flow rate is desired.  This
 *                   is the 0-based index of the time steps that were saved
 *                   in the thermal results.  It is verified with the
 *                   validTimeStep() function.
 * \param nodeIndex  Index of the node in the fluid stream.
 *
 * \return  Returns the mass flow rate in kg/s.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  fluidStreamNodeHeatRate(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::fluidStreamNodeMassFlowRate( int partID, int timeStep, int nodeIndex ) const
{
  return TdfIO_fluidStreamNodeMassFlowRate( vData, partID, timeStep, nodeIndex );
}


/*----------------------------------------------------------------------
 *  TdfIO::exhaustStreamNodeHeatRate
 */
/*!
 * \brief  Retrieves the heat rate of the specified exhaust stream node given
 *         a node index into the exhaust stream.
 *
 * \param partID     ID of the exhaust stream part to retrieve heat rate for.
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param nodeIndex  Index of the node in the exhaust stream.
 *
 * \return  Returns the heat rate in Watts.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  exhaustStreamNodeTemperature(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::exhaustStreamNodeHeatRate( int partID,
                                               int timeStep,
                                               TdfHeatRate heatType,
                                               int nodeIndex ) const
{
  return TdfIO_exhaustStreamNodeHeatRate( vData, partID, timeStep, heatType, nodeIndex );
}


/*----------------------------------------------------------------------
 *  TdfIO::exhaustStreamNodeMassFlowRate
 */
/*!
 * \brief  Retrieves the mass flow rate of the specified exhaust stream node given
 *         a node index into the exhaust stream.
 *
 * \param partID     ID of the exhaust stream part to retrieve mass flow rate for.
 * \param timeStep   Time step for which the mass flow rate is desired.  This
 *                   is the 0-based index of the time steps that were saved
 *                   in the thermal results.  It is verified with the
 *                   validTimeStep() function.
 * \param nodeIndex  Index of the node in the exhaust stream.
 *
 * \return  Returns the mass flow rate in kg/s.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  exhaustStreamNodeHeatRate(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::exhaustStreamNodeMassFlowRate( int partID, int timeStep, int nodeIndex ) const
{
  return TdfIO_exhaustStreamNodeMassFlowRate( vData, partID, timeStep, nodeIndex );
}


/*----------------------------------------------------------------------
 *  TdfIO::vertexHeatRates
 */
/*!
 * \brief Returns heat rate results for all vertices in the model at the given
 *        timestep and face.
 *
 * This function returns the area-weighted average heat rates at each vertex
 * in the model.  The return value is indexed to the vertex numbers, not their
 * IDs.  The vertexID function can be used to get the IDs for the associated
 * vertices.
 *
 * \if CppDoc
 *   \param heatRates Return value. This vector will be resized to the number of
 *                    vertices in the model and whatever data it contained will
 *                    be replaced.  The values will be heat rates in Watts,
 *                    solved at element centroids and area-weighted averaged to
 *                    vertices.  The ordering will match the indices that can be
 *                    passed to vertexID()
 * \endif
 * \param timeStep Time step for which the heat rate is desired.  This is the
 *                 0-based index of the time steps that were saved in the
 *                 thermal results.  It is verified with the validTimeStep()
 *                 function.
 * \param heatType Type of heat rate to retrieve.
 * \param face If face is TDF::Front, the heat rate of the front side of the
 *             element will be returned.  If face is TDF::Back, the
 *             heat rate of the back side of the element will be returned
 *             (TDF::Back is only applicable with two sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list containing vertex heat rates sized to the
 *            number of vertices in the model. The values will be heat rates in
 *            Watts, solved at element centroids and area-weighted
 *            averaged to vertices.  The ordering will match the
 *            indices that can be passed to vertexID()
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::vertexHeatRates( std::vector<float>& heatRates,
                                              int timeStep,
                                              TdfHeatRate heatType,
                                              TdfFace face ) const
{
  if ( numberOfVertices() == 0 ) {
    return TDF::Failure;
  }
  heatRates.resize( numberOfVertices() );
  return static_cast<TDF::TdfStatus>( TdfIO_vertexHeatRates( vData,
                                                             &heatRates[0],
                                                             (int)heatRates.size(),
                                                             timeStep,
                                                             heatType,
                                                             face ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::elementHeatRatesFace
 */
/*!
 * \brief Returns heat rate results for all elements in the model at the given
 *        timestep and face.
 *
 * This function returns the heat rates at each element in the model.  The
 * return value is indexed to the element numbers, not their IDs.  elementID()
 * can be used to get the IDs for the associated elements.
 *
 * \if CppDoc
 *   \param heatRates Return value. This vector will be resized to the number of
 *                    elements in the model and whatever data it contained will
 *                    be replaced.  The values will be heat rates in Watts.
 *                    The ordering will match the indices that can be passed to
 *                    elementID()
 * \endif
 * \param timeStep Time step for which the heat rate is desired.  This is the
 *                 0-based index of the time steps that were saved in the
 *                 thermal results.  It is verified with the validTimeStep()
 *                 function.
 * \param heatType Type of heat rate to retrieve.
 * \param face If face is TDF::Front, the heat rate of the front side of the
 *             element will be returned.  If face is TDF::Back, the
 *             heat rate of the back side of the element will be returned
 *             (TDF::Back is only applicable with two sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list containing element heat rates sized to the
 *            number of elements in the model. The values will be heat rates in
 *            Watts.  The ordering will match the indices that can be passed to
 *            elementID()
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::elementHeatRatesFace( std::vector<float>& heatRates,
                                                   int timeStep,
                                                   TdfHeatRate heatType,
                                                   TdfFace face ) const
{
  if ( numberOfElements() == 0 ) {
    return TDF::Failure;
  }
  heatRates.resize( numberOfElements() );
  return static_cast<TDF::TdfStatus>( TdfIO_elementHeatRates( vData,
                                                              &heatRates[0],
                                                              (int)heatRates.size(),
                                                              timeStep,
                                                              heatType,
                                                              face ) );
}
/*!
 * \deprecated  See TdfIO::elementHeatRatesFace()
 */
inline TDF::TdfStatus TdfIO::elementHeatRates( std::vector<float>& heatRates,
                                               int timeStep,
                                               TdfHeatRate heatType,
                                               TdfFace face ) const
{
  return elementHeatRatesFace( heatRates, timeStep, heatType, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::elementHeatRatesLayer
 */
/*!
 * \brief Returns heat rate results for all elements in the model at the given
 *        timestep and layer.
 *
 * This function returns the heat rates at each element in the model.  The
 * return value is indexed to the element numbers, not their IDs.  elementID()
 * can be used to get the IDs for the associated elements.
 *
 * \if CppDoc
 *   \param heatRates Return value. This vector will be resized to the number of
 *                    elements in the model and whatever data it contained will
 *                    be replaced.  The values will be heat rates in Watts.
 *                    The ordering will match the indices that can be passed to
 *                    elementID()
 * \endif
 * \param timeStep Time step for which the heat rate is desired.  This is the
 *                 0-based index of the time steps that were saved in the
 *                 thermal results.  It is verified with the validTimeStep()
 *                 function.
 * \param heatType Type of heat rate to retrieve.
 * \param layerIndex The layer for which to retrieve results.  If not all
 *                   elements have such a layer, their values in the array
 *                   will be 0.0.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list containing element heat rates sized to the
 *            number of elements in the model. The values will be heat rates in
 *            Watts.  The ordering will match the indices that can be passed to
 *            elementID()
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::elementHeatRatesLayer( std::vector<float>& heatRates,
                                                    int timeStep,
                                                    TdfHeatRate heatType,
                                                    int layerIndex ) const
{
  if ( numberOfElements() == 0 ) {
    return TDF::Failure;
  }
  heatRates.resize( numberOfElements() );
  return static_cast<TDF::TdfStatus>( TdfIO_elementHeatRates1( vData,
                                                               &heatRates[0],
                                                               (int)heatRates.size(),
                                                               timeStep,
                                                               heatType,
                                                               layerIndex ) );
}
/*!
 * \deprecated  See TdfIO::elementHeatRatesLayer()
 */
inline TDF::TdfStatus TdfIO::elementHeatRates( std::vector<float>& heatRates,
                                               int timeStep,
                                               TdfHeatRate heatType,
                                               int layerIndex ) const
{
  return elementHeatRatesLayer( heatRates, timeStep, heatType, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchHeatRateFace()
 */
/*!
 * \brief  Retrieves the heat rate of the specified patch
 *
 *  Retrieves the specified heat rate of the specified patch, which
 *  must have geometry associated with it.  This function assumes that
 *  all elements in the patch have the same heat rate FLUX, and simply
 *  retrieves the heat rate flux for the first element in the patch,
 *  and uses the patch area to compute a heat rate for the entire
 *  patch.
 *
 * \param patchID    ID number for the patch (must be >= 1)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param face       If face is TDF::Front, the heat rate of the
 *                   front side of the patch will be returned.  If face
 *                   is TDF::Back, the heat rate of the back side of
 *                   the patch will be returned (TDF::Back is only
 *                   applicable with two sided patchs).
 *
 * \return  Returns the heat rate in Watts.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  patchHeatRateLayer(), heatRateNoGeom(),
 *      partHeatRateFace(), temperatureFace(), patchHeatRateFluxFace()
 */
inline float TdfIO::patchHeatRateFace( int patchID,
                                       int timeStep,
                                       TdfHeatRate heatType,
                                       TdfFace face ) const
{
  return TdfIO_patchHeatRate( vData, patchID, timeStep, heatType, face );
}
/*!
 * \deprecated  See TdfIO::patchHeatRateFace()
 */
inline float TdfIO::patchHeatRate( int patchID,
                                   int timeStep,
                                   TdfHeatRate heatType,
                                   TdfFace face ) const
{
  return patchHeatRateFace( patchID, timeStep, heatType, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchHeatRateLayer
 */
/*!
 * \brief  Retrieves the heat rate of the specified patch
 *
 * \param patchID    ID number for the patch (must be >= 1)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param layerIndex Index of the layer for which the temperature is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *
 * \return  Returns the heat rate in Watts.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  patchHeatRateFace()
 */
inline float TdfIO::patchHeatRateLayer( int patchID,
                                        int timeStep,
                                        TdfHeatRate heatType,
                                        int layerIndex ) const
{
  return TdfIO_patchHeatRate1( vData, patchID, timeStep, heatType, layerIndex );
}
/*!
 * \deprecated  See TdfIO::patchHeatRateLayer()
 */
inline float TdfIO::patchHeatRate( int patchID,
                                   int timeStep,
                                   TdfHeatRate heatType,
                                   int layerIndex ) const
{
  return patchHeatRateLayer( patchID, timeStep, heatType, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::partHeatRateFace
 */
/*!
 * \brief  Retrieves the heat rate of the specified part
 *
 *  Retrieves the heat rate of the specified part.  The heat rate of all
 *  the elements in the part are summed together for this.  The part is
 *  not required to have geometry.
 *
 * \param partID     ID number for the part (must be >= 0)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param face       If face is TDF::Front, the heat rate of the front side
 *                   of the part will be returned.  If face is TDF::Back,
 *                   the heat rate of the back side of the part will be
 *                   returned (TDF::Back is only applicable with two sided
 *                   parts).  If the specified part is a geometryless
 *                   part, this parameter is ignored, as geometryless
 *                   parts do not have sides.
 *
 * \return  Returns the heat rate in Watts.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  partHeatRateLayer(), heatRateNoGeom(), heatRateFace(),
 *      averagePartTemperatureFace(), partHeatRateFluxFace()
 */
inline float TdfIO::partHeatRateFace( int partID,
                                      int timeStep,
                                      TdfHeatRate heatType,
                                      TdfFace face ) const
{
  return TdfIO_partHeatRate( vData, partID, timeStep, heatType, face );
}

/*!
 * \deprecated  See TdfIO::partHeatRateFace()
 */
inline float TdfIO::partHeatRate( int partID,
                                  int timeStep,
                                  TdfHeatRate heatType,
                                  TdfFace face ) const
{
  return partHeatRateFace( partID, timeStep, heatType, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::partHeatRateLayer
 */
/*!
 * \brief  Retrieves the heat rate of the specified part
 *
 * \param partID     ID number for the part (must be >= 0)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param layerIndex Index of the layer for which the temperature is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *                   If the specified part is a geometryless
 *                   part, this parameter is ignored, as geometryless
 *                   parts do not have sides.
 *
 * \return  Returns the heat rate in Watts.  If an error occurs, this
 *          value will be equal to 0.0.
 *
 * \sa  partHeatRateFace()
 */
inline float TdfIO::partHeatRateLayer( int partID,
                                       int timeStep,
                                       TdfHeatRate heatType,
                                       int layerIndex ) const
{
  return TdfIO_partHeatRate1( vData, partID, timeStep, heatType, layerIndex );
}
/*!
 * \deprecated  See TdfIO::partHeatRateLayer()
 */
inline float TdfIO::partHeatRate( int partID,
                                  int timeStep,
                                  TdfHeatRate heatType,
                                  int layerIndex ) const
{
  return partHeatRateLayer( partID, timeStep, heatType, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::heatRateFluxFace
 */
/*!
 * \brief  Retrieves the heat rate flux for the specified element
 *
 *  Retrieves the specified heat rate of the specified element as a flux.
 *  The element must have geometry associated with it.  This function
 *  cannot be used to retrieve the heat rate of anything that does not
 *  have geometry.  To do so, use the
 *  TdfIO::heatRateFluxNoGeom()
 *  function.
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param face       If face is TDF::Front, the heat rate of the
 *                   front side of the element will be returned.  If face
 *                   is TDF::Back, the heat rate of the back side of
 *                   the element will be returned (TDF::Back is only
 *                   applicable with two sided elements).
 *
 * \return  Returns the heat rate flux in W/m^2.  If an error
 *          occurs, this value will be equal to 0.0.
 *
 * \sa  heatRateFluxLayer(), heatRateFluxNoGeom(),
 *      partHeatRateFluxFace(), temperatureFace(), heatRateFace(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::heatRateFluxFace( int elementID,
                                      int timeStep,
                                      TdfHeatRate heatType,
                                      TdfFace face ) const
{
  return TdfIO_heatRateFlux( vData, elementID, timeStep, heatType, face );
}
/*!
 * \deprecated  See TdfIO::heatRateFluxFace()
 */
inline float TdfIO::heatRateFlux( int elementID,
                                  int timeStep,
                                  TdfHeatRate heatType,
                                  TdfFace face ) const
{
  return heatRateFluxFace( elementID, timeStep, heatType, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::heatRateFluxLayer
 */
/*!
 * \brief  Retrieves the heat rate flux for the specified element
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param layerIndex Index of the layer for which the temperature is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *
 * \return  Returns the heat rate flux in W/m^2.  If an error
 *          occurs, this value will be equal to 0.0.
 *
 * \sa  heatRateFluxFace(), heatRateFluxNoGeom(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::heatRateFluxLayer( int elementID,
                                       int timeStep,
                                       TdfHeatRate heatType,
                                       int layerIndex ) const
{
  return TdfIO_heatRateFlux1( vData, elementID, timeStep, heatType, layerIndex );
}
/*!
 * \deprecated  See TdfIO::heatRateFluxLayer()
 */
inline float TdfIO::heatRateFlux( int elementID,
                                  int timeStep,
                                  TdfHeatRate heatType,
                                  int layerIndex ) const
{
  return heatRateFluxLayer( elementID, timeStep, heatType, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::heatRateFluxNoGeom
 */
/*!
 * \brief  Retrieves the heat rate as a flux for the specified entity
 *
 *  This function returns the same value as the
 *  TdfIO::heatRateNoGeom()
 *  function, as the area of geometryless entities is taken to be 1.0.
 *
 * \param entity     Entity to retrieve the heat rate flux for.
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate flux to retrieve.
 * \param partID     ID of the geometryless part to retrieve the heat rate
 *                   flux for.  This parameter is only used if the entity
 *                   type is TDF::Part.
 *
 * \return  Returns the heat rate flux in W/m^2.  If an error
 *          occurs, this value will be equal to 0.0.
 *
 * \sa  heatRateFluxFace(), heatRateFluxLayer(),
 *      partHeatRateFluxFace(), temperatureFace(), heatRateFace(),
 *      loadResultsForTimeStep()
 */
inline float TdfIO::heatRateFluxNoGeom( NoGeomEntity entity,
                                        int timeStep,
                                        TdfHeatRate heatType,
                                        int partID ) const
{
  return TdfIO_heatRateFlux2( vData, entity, timeStep, heatType, partID );
}
/*!
 * \deprecated  See TdfIO::heatRateFluxNoGeom()
 */
inline float TdfIO::heatRateFlux( NoGeomEntity entity,
                                  int timeStep,
                                  TdfHeatRate heatType,
                                  int partID ) const
{
  return heatRateFluxNoGeom( entity, timeStep, heatType, partID );
}

/*----------------------------------------------------------------------
 *  TdfIO::vertexHeatRatesFlux
 */
/*!
 * \brief Returns heat rate results as a flux for all vertices in the model at
 *        the given timestep and face.
 *
 * This function returns the area-weighted average heat rates as a flux at
 * each vertex in the model.  The return value is indexed to the vertex
 * numbers, not their IDs.  The vertexID function can be used to get the IDs
 * for the associated vertices.
 *
 * \if CppDoc
 *   \param heatRates Return value. This vector will be resized to the number of
 *                    vertices in the model and whatever data it contained will
 *                    be replaced.  The values will be heat rates in
 *                    W/m<sup>2</sup>, solved at element centroids and
 *                    area-weighted averaged to vertices.  The ordering will
 *                    match the indices that can be passed to vertexID()
 * \endif
 * \param timeStep Time step for which the heat rate is desired.  This is
 *                 the 0-based index of the time steps that were saved in the
 *                 thermal results.  It is verified with the validTimeStep()
 *                 function.
 * \param heatType Type of heat rate to retrieve.
 * \param face If face is TDF::Front, the heat rate of the front side of the
 *             element will be returned.  If face is TDF::Back, the
 *             heat rate of the back side of the element will be returned
 *             (TDF::Back is only applicable with two sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list containing vertex heat rates sized to the
 *            number of vertices in the model. The values will be heat rates in
 *            W/m^2, solved at element centroids and area-weighted
 *            averaged to vertices.  The ordering will match the
 *            indices that can be passed to vertexID()
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::vertexHeatRatesFlux( std::vector<float>& heatRates,
                                                  int timeStep,
                                                  TdfHeatRate heatType,
                                                  TdfFace face ) const
{
  if ( numberOfVertices() == 0 ) {
    return TDF::Failure;
  }
  heatRates.resize( numberOfVertices() );
  return static_cast<TDF::TdfStatus>( TdfIO_vertexHeatRatesFlux( vData,
                                                                 &heatRates[0],
                                                                 (int)heatRates.size(),
                                                                 timeStep,
                                                                 heatType,
                                                                 face ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::elementHeatRatesFluxFace
 */
/*!
 * \brief Returns heat rate results as a flux for all elements in the model at
 *        the given timestep and face.
 *
 * This function returns the heat rates as a flux at each element in the
 * model.  The return value is indexed to the element numbers, not their IDs.
 * elementID() can be used to get the IDs for the associated elements.
 *
 * \if CppDoc
 *   \param heatRates Return value. This vector will be resized to the number of
 *                    elements in the model and whatever data it contained will
 *                    be replaced.  The values will be heat rates in
 *                    W/m<sup>2</sup>.  The ordering will match the indices
 *                    that can be passed to elementID()
 * \endif
 * \param timeStep Time step for which the heat rate is desired.  This is
 *                 the 0-based index of the time steps that were saved in the
 *                 thermal results.  It is verified with the validTimeStep()
 *                 function.
 * \param heatType Type of heat rate to retrieve.
 * \param face If face is TDF::Front, the heat rate of the front side of the
 *             element will be returned.  If face is TDF::Back, the
 *             heat rate of the back side of the element will be returned
 *             (TDF::Back is only applicable with two sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list containing element heat rates sized to the
 *            number of elements in the model. The values will be heat rates in
 *            W/m^2.  The ordering will match the indices that can be passed to
 *            elementID()
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::elementHeatRatesFluxFace( std::vector<float>& heatRates,
                                                       int timeStep,
                                                       TdfHeatRate heatType,
                                                       TdfFace face ) const
{
  if ( numberOfElements() == 0 ) {
    return TDF::Failure;
  }
  heatRates.resize( numberOfElements() );
  return static_cast<TDF::TdfStatus>( TdfIO_elementHeatRatesFlux( vData,
                                                                  &heatRates[0],
                                                                  (int)heatRates.size(),
                                                                  timeStep,
                                                                  heatType,
                                                                  face ) );
}
/*!
 * \deprecated  See TdfIO::elementHeatRatesFluxFace()
 */
inline TDF::TdfStatus TdfIO::elementHeatRatesFlux( std::vector<float>& heatRates,
                                                   int timeStep,
                                                   TdfHeatRate heatType,
                                                   TdfFace face ) const
{
  return elementHeatRatesFluxFace( heatRates, timeStep, heatType, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::elementHeatRatesFluxLayer
 */
/*!
 * \brief Returns heat rate results as a flux for all elements in the model at
 *        the given timestep and layer.
 *
 * This function returns the heat rates as a flux at each element in the
 * model.  The return value is indexed to the element numbers, not their IDs.
 * elementID() can be used to get the IDs for the associated elements.
 *
 * \if CppDoc
 *   \param heatRates Return value. This vector will be resized to the number of
 *                    elements in the model and whatever data it contained will
 *                    be replaced.  The values will be heat rates in
 *                    W/m<sup>2</sup>.  The ordering will match the indices
 *                    that can be passed to elementID()
 * \endif
 * \param timeStep Time step for which the heat rate is desired.  This is
 *                 the 0-based index of the time steps that were saved in the
 *                 thermal results.  It is verified with the validTimeStep()
 *                 function.
 * \param heatType Type of heat rate to retrieve.
 * \param layerIndex The layer for which to retrieve results.  If not all
 *                   elements have such a layer, their values in the array
 *                   will be 0.0.
 *
 * \if CppDoc
 *  \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list containing element heat rates sized to the
 *            number of elements in the model. The values will be heat rates in
 *            W/m^2.  The ordering will match the indices that can be passed to
 *            elementID()
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::elementHeatRatesFluxLayer( std::vector<float>& heatRates,
                                                        int timeStep,
                                                        TdfHeatRate heatType,
                                                        int layerIndex ) const
{
  if ( numberOfElements() == 0 ) {
    return TDF::Failure;
  }
  heatRates.resize( numberOfElements() );
  return static_cast<TDF::TdfStatus>( TdfIO_elementHeatRatesFlux1( vData,
                                                                   &heatRates[0],
                                                                   (int)heatRates.size(),
                                                                   timeStep,
                                                                   heatType,
                                                                   layerIndex ) );
}
/*!
 * \deprecated  See TdfIO::elementHeatRatesFluxLayer()
 */
inline TDF::TdfStatus TdfIO::elementHeatRatesFlux( std::vector<float>& heatRates,
                                                   int timeStep,
                                                   TdfHeatRate heatType,
                                                   int layerIndex ) const
{
  return elementHeatRatesFluxLayer( heatRates, timeStep, heatType, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchHeatRateFluxFace
 */
/*!
 * \brief  Retrieves the heat rate flux for the specified patch
 *
 *  Retrieves the specified heat rate of the specified patch as a
 *  flux.  The patch must have geometry associated with it.  This
 *  function assumes that all elements in the patch have the same heat
 *  rate flux, and simply retrieves the heat rate flux for the first
 *  element in the patch.
 *
 *
 * \param patchID    ID number for the patch (must be >= 1)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param face       If face is TDF::Front, the heat rate of the
 *                   front side of the patch will be returned.  If face
 *                   is TDF::Back, the heat rate of the back side of
 *                   the patch will be returned (TDF::Back is only
 *                   applicable with two sided patchs).
 *
 * \return  Returns the heat rate flux in W/m^2.  If an error
 *          occurs, this value will be equal to 0.0.
 *
 * \sa  patchHeatRateFluxLayer(), heatRateFluxFace(),
 *      partHeatRateFluxFace(), patchTemperatureFace(), patchHeatRateFace()
 */
inline float TdfIO::patchHeatRateFluxFace( int patchID,
                                           int timeStep,
                                           TdfHeatRate heatType,
                                           TdfFace face ) const
{
  return TdfIO_patchHeatRateFlux( vData, patchID, timeStep, heatType, face );
}
/*!
 * \deprecated  See TdfIO::patchHeatRateFluxFace()
 */
inline float TdfIO::patchHeatRateFlux( int patchID,
                                       int timeStep,
                                       TdfHeatRate heatType,
                                       TdfFace face ) const
{
  return patchHeatRateFluxFace( patchID, timeStep, heatType, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchHeatRateFluxLayer
 */
/*!
 * \brief  Retrieves the heat rate flux for the specified patch
 *
 * \param patchID    ID number for the patch (must be >= 1)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param layerIndex Index of the layer for which the temperature is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *
 * \return  Returns the heat rate flux in W/m^2.  If an error
 *          occurs, this value will be equal to 0.0.
 *
 * \sa  patchHeatRateFluxFace()
 */
inline float TdfIO::patchHeatRateFluxLayer( int patchID,
                                            int timeStep,
                                            TdfHeatRate heatType,
                                            int layerIndex ) const
{
  return TdfIO_patchHeatRateFlux1( vData, patchID, timeStep, heatType, layerIndex );
}
inline float TdfIO::patchHeatRateFlux( int patchID,
                                       int timeStep,
                                       TdfHeatRate heatType,
                                       int layerIndex ) const
{
  return patchHeatRateFluxLayer( patchID, timeStep, heatType, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::partHeatRateFluxFace
 */
/*!
 * \brief  Retrieves the heat rate flux for the specified part
 *
 *  Retrieves the heat rate of the specified part as a flux.  The part
 *  is not required to have geometry.
 *
 * \param partID     ID number for the part (must be >= 0)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param face       If face is TDF::Front, the heat rate of the front side
 *                   of the part will be returned.  If face is TDF::Back,
 *                   the heat rate of the back side of the part will be
 *                   returned (TDF::Back is only applicable with two sided
 *                   parts).  If the specified part is a geometryless
 *                   part, this parameter is ignored, as geometryless
 *                   parts do not have sides.
 *
 * \return  Returns the heat rate flux in W/m^2.  If an error
 *          occurs, this value will be equal to 0.0.
 *
 * \sa heatRateFluxFace(),
 *     heatRateFluxNoGeom(),
 *     averagePartTemperatureFace(), partHeatRateFace()
 */
inline float TdfIO::partHeatRateFluxFace( int partID,
                                          int timeStep,
                                          TdfHeatRate heatType,
                                          TdfFace face ) const
{
  return TdfIO_partHeatRateFlux( vData, partID, timeStep, heatType, face );
}
/*!
 * \deprecated  See TdfIO::partHeatRateFluxFace()
 */
inline float TdfIO::partHeatRateFlux( int partID,
                                      int timeStep,
                                      TdfHeatRate heatType,
                                      TdfFace face ) const
{
  return partHeatRateFluxFace( partID, timeStep, heatType, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::partHeatRateFluxLayer
 */
/*!
 * \brief  Retrieves the heat rate flux for the specified part
 *
 * \param partID     ID number for the part (must be >= 0)
 * \param timeStep   Time step for which the heat rate is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param heatType   Type of heat rate to retrieve.
 * \param layerIndex Index of the layer for which the temperature is desired.
 *                   Layer 0 is the front face, layer 1 is the layer below
 *                   the front, etc.
 *                   If the specified part is a geometryless
 *                   part, this parameter is ignored, as geometryless
 *                   parts do not have sides.
 *
 * \return  Returns the heat rate flux in W/m^2.  If an error
 *          occurs, this value will be equal to 0.0.
 *
 * \sa partHeatRateFluxFace()
 */
inline float TdfIO::partHeatRateFluxLayer( int partID,
                                           int timeStep,
                                           TdfHeatRate heatType,
                                           int layerIndex ) const
{
  return TdfIO_partHeatRateFlux1( vData, partID, timeStep, heatType, layerIndex );
}
/*!
 * \deprecated  See TdfIO::partHeatRateFluxLayer()
 */
inline float TdfIO::partHeatRateFlux( int partID,
                                      int timeStep,
                                      TdfHeatRate heatType,
                                      int layerIndex ) const
{
  return partHeatRateFluxLayer( partID, timeStep, heatType, layerIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalObjectResultAvailable
 */
/*!
 * \brief  Checks to see if thermal object results are available for the
 *         specified element.
 *
 *  Thermal object results are additional results that are stored for
 *  certain nodes in the model.  See the documentation for
 *  TDF::TdfThermalObjectResult to see what may be available.
 *  An example of thermal object results is the moisture content of a
 *  TdfPart::Terrain type part.
 *
 * \par NOTE
 *  The thermal results MUST be loaded into memory before this function
 *  will work properly.  Use the TdfIO::readResults() function to do this.
 *
 * \param elementID  Element to check.
 *
 * \return  Returns true if thermal object results are available for the
 *          element, false otherwise.
 *
 * \sa  thermalObjectResult()
 */
inline bool TdfIO::thermalObjectResultAvailable( int elementID ) const
{
  return TaiIntToBool( TdfIO_thermalObjectResultAvailable( vData, elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalObjectResult
 */
/*!
 * \brief  Retrieves the thermal object result for the specified element
 *
 *  Thermal object results are additional results that are stored for
 *  certain nodes in the model.  See the documentation for
 *  TDF::TdfThermalObjectResult to see what may be available.
 *  An example of thermal object results is the moisture content of a
 *  TdfPart::Terrain type part.
 *
 * \param elementID   ID number of the element whose thermal object results
 *                    are to be retrieved. (must be >= 0)
 * \param timeStep    Time step for which the thermal object result is
 *                    desired.  This is the 0-based index of the time
 *                    steps that were saved in the thermal results.  It
 *                    is verified with the validTimeStep() function.
 * \param result      Thermal object result type to retrieve
 *
 * \return  Returns the thermal object result.  If none is available,
 *          returns 0.
 *
 * \sa  thermalObjectResultAvailable(), temperatureFace(), heatRateFace()
 */
inline float TdfIO::thermalObjectResult( int elementID,
                                         int timeStep,
                                         TdfThermalObjectResult result ) const
{
  return TdfIO_thermalObjectResult( vData, elementID, timeStep, result );
}

/*----------------------------------------------------------------------
 *  TdfIO::solar
 */
/*!
 * \brief  Retrieves the solar irradiance used in the thermal model
 *
 *  These solar heat rates are either read from the weather file or
 *  modeled internally during the thermal solution (depending upon the
 *  environment setup parameters).
 *
 *  This function will fail if the current model has a bounding box type
 *  environment.
 *  This function will fail if results have not been loaded via the
 *  readResults() function.
 *
 * \param timeStep   Time step for which the solar is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \if CppDoc
 *   \param diffuse  Return value.  Diffuse solar irradiance (W/m<sup>2</sup>)
 *   \param direct   Return value.  Direct solar irradiance (W/m<sup>2</sup>)
 *   \param total    Return value.  Total solar irradiance (W/m<sup>2</sup>)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [diffuse, direct, total]
 *            - diffuse: Diffuse solar irradiance (W/m^2)
 *            - direct:  Direct solar irradiance (W/m^2)
 *            - total:   Total solar irradiance (W/m^2)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfIO::solar( int timeStep,
                                    float& diffuse,
                                    float& direct,
                                    float& total ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_solar( vData, timeStep, &diffuse, &direct, &total ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalEmissivity
 */
/*!
 * \brief  Retrieves the thermal emissivity used in the thermal model
 *
 *  The thermal emissivity determined based on the surface condition,
 *  paint, or texture map applied to the part.
 *
 *  This function will fail if results have not been loaded via the
 *  readResults() function.
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the emissivity is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param face       If face is TDF::Front, the emissivity of the
 *                   front side of the element will be returned.  If face
 *                   is TDF::Back, the emissivity of the back side of
 *                   the element will be returned (TDF::Back is only
 *                   applicable with two sided elements).
 *
 * \return  Returns the emissivity.  If an error occurs, this
 *          value will be equal to TDF::InvalidEmissivity.
 *
 * \sa  thermalAbsorptivity(),
 */
inline float TdfIO::thermalEmissivity( int elementID, int timeStep, TdfFace face ) const
{
  return TdfIO_thermalEmissivity( vData, elementID, timeStep, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalAbsorptivity
 */
/*!
 * \brief  Retrieves the thermal absorptivity used in the thermal model
 *
 *  The thermal absorptivity determined based on the surface condition,
 *  paint, or texture map applied to the part.
 *
 *  This function will fail if results have not been loaded via the
 *  readResults() function.
 *
 * \param elementID  ID number for the element (must be >= 0)
 * \param timeStep   Time step for which the absorptivity is desired.  This
 *                   is the 0-based index of the time steps that were
 *                   saved in the thermal results.  It is verified with
 *                   the validTimeStep() function.
 * \param face       If face is TDF::Front, the absorptivity of the
 *                   front side of the element will be returned.  If face
 *                   is TDF::Back, the absorptivity of the back side of
 *                   the element will be returned (TDF::Back is only
 *                   applicable with two sided elements).
 *
 * \return  Returns the absorptivity.  If an error occurs, this
 *          value will be equal to TDF::InvalidAbsorptivity.
 *
 * \sa  thermalEmissivity(),
 */
inline float TdfIO::thermalAbsorptivity( int elementID, int timeStep, TdfFace face ) const
{
  return TdfIO_thermalAbsorptivity( vData, elementID, timeStep, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::calculateApparentArea
 */
/*!
 * \brief  Computes the apparent area for the specified element
 *
 *  This function uses the accuracy setting from the TdfSolutionParameters
 *  data, inlike the apparentArea() function, which uses the least
 *  accurate setting.
 *
 *  After a tdf file has been read, the first call to
 *  calculateApparentArea() or calculatePatchApparentArea() will
 *  calculate apparent areas for each element for the specified solar
 *  position and object heading.  Subsequent calls with <i>the same
 *  solar position and object heading </i>will result in a lookup in a
 *  table of previously computed apparent areas.  Subsequent call with
 *  <i>a different solar position or object heading</i> will result in
 *  a recalculation of apparent areas.  Calling the apparentArea()
 *  function will also force a recalculation of the apparent areas,
 *  because a different accuracy setting will be used.
 *
 *  Note that the calculated apparent area values will not include
 *  solar transparency effects.
 *
 * \param elementID   ID number for the element (must be >= 0)
 * \param azimuth     Azimuth of the sun.
 *                    (degrees - measured clockwise from North)
 * \param zenith      Zenith angle of the sun.
 *                    (degrees - measured from vertical)
 * \param heading     The heading of the object.
 *                    (degrees - measured clockwise from North)
 * \param face        If face is TDF::Front, the apparent area of the front
 *                    side of the element will be returned.  If face
 *                    is TDF::Back, the apparent area of the back side of the
 *                    element will be returned (TDF::Back is only applicable
 *                    with two sided elements).
 * \param accuracy    The desired accuracy setting.  This parameter defaults
 *                    to using the setting in the TdfSolutionParameter data.
 *
 * \return Returns the apparent area in m^2.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa  calculateViewFactors()
 */
inline float TdfIO::calculateApparentArea( int elementID,
                                           float azimuth,
                                           float zenith,
                                           float heading,
                                           TdfFace face,
                                           TDF::TdfAccuracy accuracy )
{
  return TdfIO_calculateApparentArea( vData, elementID, azimuth, zenith, heading, face, accuracy );
}

/*----------------------------------------------------------------------
 *  TdfIO::calculatePatchApparentArea
 */
/*!
 * \brief  Computes the apparent area for the specified patch
 *
 *  This function uses the accuracy setting from the TdfSolutionParameters
 *  data, unlike the apparentArea() function, which uses the least
 *  accurate setting.
 *
 *  After a tdf file has been read, the first call to
 *  calculatePatchApparentArea() or calculateApparentArea() will
 *  calculate apparent areas for the entire model for the specified solar
 *  position and object heading.  Subsequent calls with <i>the same
 *  solar position and object heading </i>will result in a lookup in a
 *  table of previously computed apparent areas.  Subsequent call with
 *  <i>a different solar position or object heading</i> will result in
 *  a recalculation of apparent areas.  Calling the apparentArea()
 *  function will also force a recalculation of the apparent areas,
 *  because a different accuracy setting will be used.
 *
 *  Note that the calculated apparent area values will not include
 *  solar transparency effects.
 *
 * \param patchID     ID number for the patch (must be >= 1)
 * \param azimuth     Azimuth of the sun.
 *                    (degrees - measured clockwise from North)
 * \param zenith      Zenith angle of the sun.
 *                    (degrees - measured from vertical)
 * \param heading     The heading of the object.
 *                    (degrees - measured clockwise from North)
 * \param face        If face is TDF::Front, the apparent area of the front
 *                    side of the patch will be returned.  If face
 *                    is TDF::Back, the apparent area of the back side of the
 *                    patch will be returned (TDF::Back is only applicable
 *                    with two sided patchs).
 * \param accuracy    The desired accuracy setting.  This parameter defaults
 *                    to using the setting in the TdfSolutionParameter data.
 *
 * \return Returns the apparent area in m^2.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa  calculateApparentArea()
 */
inline float TdfIO::calculatePatchApparentArea( int patchID,
                                                float azimuth,
                                                float zenith,
                                                float heading,
                                                TdfFace face,
                                                TDF::TdfAccuracy accuracy )
{
  return TdfIO_calculatePatchApparentArea( vData,
                                           patchID,
                                           azimuth,
                                           zenith,
                                           heading,
                                           face,
                                           accuracy );
}

/*----------------------------------------------------------------------
 *  TdfIO::calculateViewFactors
 */
/*!
 * \brief  Computes the view factors for the current model
 *
 *  After a tdf file has been read, this function can be used to generate
 *  the view factors for the model.  The file name that was used to read
 *  the Tdf file will be used for the view factor file name, with the
 *  "tdf" extension changed to "vfs".
 *
 *  The view factor calculation is only done if required.  If the model
 *  hasn't changed in a manner that requires recalculation of view factors,
 *  and there is an existing view factor file, the calculation is not done.
 *
 *  During the view factor calculation, the percent complete is reported
 *  to stdout, errors are reported to stderr.  To disable these messages,
 *  set the TdfIO::verboseMode().  The percent complete is an informational
 *  message, and can be disabled by turning off informational messages.
 *
 * \param accuracy  The desired accuracy setting.  This parameter defaults
 *                  to using the setting in the TdfSolutionParameter data.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *           Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  calculateApparentArea()
 */
inline TDF::TdfStatus TdfIO::calculateViewFactors( TDF::TdfAccuracy accuracy )
{
  return static_cast<TDF::TdfStatus>( TdfIO_calculateViewFactors( vData, accuracy ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::readPaintFile
 */
/*!
 * \brief  Reads the specified paint file into memory.
 *
 *  This function reads the specified paint file into memory, so that the
 *  paints that are specified in the file can be accessed for use in the
 *  TdfIO class.  The paints are assigned ID's starting at the first
 *  available, and increasing with each new paint.
 *
 * \param paintFileName  Name of the paint file to read.  This name must
 *                       also include the path, so that the file can
 *                       be found.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *           Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addPaint(), changePaint(), paint(), numberOfPaints(),
 *      paintID(), validPaintID()
 */
inline TDF::TdfStatus TdfIO::readPaintFile( const char* paintFileName )
{
  return static_cast<TDF::TdfStatus>( TdfIO_readPaintFile( vData, paintFileName ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addPaint
 */
/*!
 * \brief  Adds a paint to the TDF file
 *
 *  Before paints can be assigned to parts, they must be added to the
 *  Tdf file, where the id will then be available for assignment to
 *  parts.
 *  If an added paint is not used by a part, it will not be saved to
 *  the Tdf file when the file is saved.
 *
 *  \warning A \ref TdfPaint defined in a .tdf file can only be used by
 *           IR applications. To define the surface properties for use
 *           in TAITherm, use \ref TdfSurfaceCondition. See
 *           also: \ref addSurfaceCondition().
 *
 * \param paintID  ID of the paint to add.  This id must be >= 1, and
 *                 cannot be present already in the model.
 * \param paint    Paint data to add as the specified paint id.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  changePaint(), paint(), numberOfPaints(), paintID(), validPaintID(),
 *      readPaintFile(), addSurfaceCondition(), addMaterial()
 */
// Note, the warning above was prompted from reported bug 3481.
inline TDF::TdfStatus TdfIO::addPaint( int paintID, const TdfPaint& paint )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addPaint( vData, paintID, paint.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changePaint
 */
/*!
 * \brief  Changes the data stored for the specified paint
 *
 *  The spectral data that is stored for the specified paint is
 *  overwritten with the new data.
 *
 * \param paintID  ID of the paint to change.  This must be the id of a
 *                 paint that is already present in the Tdf model.
 * \param paint    Paint data to replace the existing data with.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *           Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addPaint(), paint(), numberOfPaints(), paintID(), validPaintID(),
 *      changeMaterial(), changeSurfaceCondition()
 */
inline TDF::TdfStatus TdfIO::changePaint( int paintID, const TdfPaint& paint )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changePaint( vData, paintID, paint.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::paint
 */
/*!
 * \brief  Retrieves the spectral paint data for the specified paint
 *
 *  The spectral data for the specified paint is retrieved from the
 *  model and copied into the given TdfPaint class.
 *
 * \param paintID  ID of the paint to retrieve the data for
 * \if CppDoc
 *   \param paint  Return value.  The spectral paint data is copied
 *                 into this class, overwriting any data that may already
 *                 be present.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfPaint containing the spectral paint data.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addPaint(), changePaint(), numberOfPaints(), paintID(), validPaintID(),
 *      material(), surfaceCondition()
 */
inline TDF::TdfStatus TdfIO::paint( int paintID, TdfPaint& paint ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_paint( vData, paintID, paint.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfPaints
 */
/*!
 * \brief  Retrieves the number of paints available in the model
 *
 * \return  Returns the number of paints
 *
 * \sa  paintID(), validPaintID(), paint(), changePaint()
 */
inline int TdfIO::numberOfPaints() const
{
  return TdfIO_numberOfPaints( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::paintID
 */
/*!
 * \brief  Converts a 0-based index into a valid paint ID
 *
 *  If a paint with the specified index is available, the id associated
 *  with that paint is returned.
 *
 * \param index  0-based index to convert to an id
 *
 * \return  Returns the paint id.  If the index is out of range,
 *          TDF::InvalidID is returned.
 *
 * \sa  numberOfPaints(), validPaintID()
 */
inline int TdfIO::paintID( int index ) const
{
  return TdfIO_paintID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validPaintID
 */
/*!
 * \brief  Checks if the specified paint id is valid
 *
 * \param paintID  Paint id to check
 *
 * \return  Returns true if the id is valid, false otherwise
 *
 * \sa  paintID()
 */
inline bool TdfIO::validPaintID( int paintID ) const
{
  return TaiIntToBool( TdfIO_validPaintID( vData, paintID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::nextAvailablePaintID
 */
/*!
 * \brief Retrieves the next unused ID for adding a new TdfPaint.
 *
 * \return The next available paint ID as an integer.
 * \sa addPaint()
 */
inline int TdfIO::nextAvailablePaintID() const
{
  return TdfIO_nextAvailablePaintID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::paintName
 */
/*!
 * \brief  Retrieves the name of the specified paint ID
 *
 *  This is a convenience function that retrieves the name of the
 *  specified paint.  The same functionality can be obtained with the
 *  following code fragment:
 *
 * \if CppDoc
   \code
         TdfPaint paint;
         TdfStatus status = tdfio.paint( paintID, paint );
         if (status == Success) {
           const char *name = paint.name();
         }
   \endcode
 * \elseif PyDoc
   \verbatim
         paint = tdfio.paint( paintID )
         name = paint.name()
   \endverbatim
 * \endif
 *
 * \param paintID  ID of the paint to retrieve the name of
 *
 * \return  Returns the paint name.
 *
 * \sa  paint()
 */
inline const char* TdfIO::paintName( int paintID ) const
{
  return TdfIO_paintName( vData, paintID );
}

/*----------------------------------------------------------------------
 *  TdfIO::setSignatureSolutionParameters
 */
/*!
 * \brief Sets the signature solution parameters data for the model.
 *
 *  The signature solution parameter data is set by copying data from the
 *  specified TdfSigSolutionParam class.
 *
 * \param param  The class that contains the signature solution parameters
 *               to set for the model.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa signatureSolutionParameters(), setSolutionParameters()
 */
inline TDF::TdfStatus TdfIO::setSignatureSolutionParameters( const TdfSigSolutionParam& param )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setSignatureSolutionParameters( vData, param.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::signatureSolutionParameters
 */
/*!
 * \brief Retrieves the signature solution parameter data for the model.
 *
 *  The signature solution parameter data that is retrieved is copied
 *  into the specified TdfSigSolutionParam class that is specified.
 *
 * \if CppDoc
 *   \param param  The class that will be filled with the signature solution
 *                 parameter data.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfSigSolutionParam containing the signature solution
 *            parameter data.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setSignatureSolutionParameters(), solutionParameters()
 */
inline TDF::TdfStatus TdfIO::signatureSolutionParameters( TdfSigSolutionParam& param ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_signatureSolutionParameters( vData, param.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::readSignatureResults
 */
/*!
 * \brief  Reads the signature result data from the Tdf file into memory
 *
 *  This function loads the signature results data from the Tdf file into
 *  memory, so that they can be accessed via the other functions in this
 *  class.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  clearSignatureResults(), readResults()
 */
inline TDF::TdfStatus TdfIO::readSignatureResults()
{
  return static_cast<TDF::TdfStatus>( TdfIO_readSignatureResults( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::clearSignatureResults
 */
/*!
 * \brief  Clears the signature results data from memory.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  readSignatureResults(), clearResults()
 */
inline TDF::TdfStatus TdfIO::clearSignatureResults()
{
  return static_cast<TDF::TdfStatus>( TdfIO_clearSignatureResults( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::radianceBandCount
 */
/*!
 * \brief  Retrieves the number of radiance bands for which there is
 *         signature data in the file.
 *
 * \return  Returns the number of radiance bands
 *
 * \sa  validRadianceBandIndex(), radianceBand(), signatureTimeStepCount()
 */
inline int TdfIO::radianceBandCount() const
{
  return TdfIO_radianceBandCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::validRadianceBandIndex
 */
/*!
 * \brief  Checks the specified index to see if it is within range for
 *         accessing radiance band data.
 *
 *  A valid radiance band index is defined to be in the range 0..nBands,
 *  where nBands can be determined via the radianceBandCount() function.
 *
 * \param radBandIndex  Radiance band index to check
 *
 * \return  Returns true if the specified index is within range, false
 *          otherwise
 *
 * \sa  radianceBandCount(), radianceBand(), validSignatureTimeIndex()
 */
inline bool TdfIO::validRadianceBandIndex( int radBandIndex ) const
{
  return TaiIntToBool( TdfIO_validRadianceBandIndex( vData, radBandIndex ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::radianceBand
 */
/*!
 * \brief  Retrieves the wavelengths for the specified radiance band
 *
 *  This function retrieves the limits of the specified radiance band.
 *
 * \param radBandIndex  Index of radiance band to retrieve limits for
 * \if CppDoc
 *   \param lowerWaveLen  Return value. Lower limit of the radiance band, microns.
 *   \param upperWaveLen  Return value. Upper limit of the radiance band, microns.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [lowerWaveLen, upperWaveLen]
 *            - lowerWaveLen:  Lower limit of the radiance band, microns
 *            - upperWaveLen:  Upper limit of the radiance band, microns
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  radianceBandCount(), validRadianceBandIndex(), signatureTime()
 */
inline TDF::TdfStatus TdfIO::radianceBand( int radBandIndex,
                                           float& lowerWaveLen,
                                           float& upperWaveLen ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_radianceBand( vData, radBandIndex, &lowerWaveLen, &upperWaveLen ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::signatureTimeStepCount
 */
/*!
 * \brief  Retrieves the number of time steps of signature data available
 *         for the specified radiance band.
 *
 * \param radBandIndex  Index of the radiance band whose time step count
 *                      is to be queried.
 *
 * \return  Returns the number of time steps of signature data available
 *          for the specified radiance band.
 *
 * \sa  validSignatureTimeIndex(), signatureTime(), validSignatureTime(),
 *      radianceBandCount(), timeStepCount()
 */
inline int TdfIO::signatureTimeStepCount( int radBandIndex ) const
{
  return TdfIO_signatureTimeStepCount( vData, radBandIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::validSignatureTimeIndex
 */
/*!
 * \brief  Checks the specified time step index to see if it is within range
 *
 *  The valid range for the time step index is [0 - nTimeSteps], where
 *  nTimeSteps can be retrieved using the signatureTimeStepCount() function.
 *
 * \param radBandIndex   Radiance band to check the time step index for
 * \param timeStepIndex  Time step index to check
 *
 * \return  Returns true if the time step index is within range,
 *          false otherwise
 *
 * \sa  signatureTimeStepCount(), signatureTime(), validSignatureTime(),
 *      validRadianceBandIndex(), validTimeStep()
 */
inline bool TdfIO::validSignatureTimeIndex( int radBandIndex, int timeStepIndex ) const
{
  return TaiIntToBool( TdfIO_validSignatureTimeIndex( vData, radBandIndex, timeStepIndex ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::signatureTime
 */
/*!
 * \brief  Retrieves the time for the specified radiance band and time step
 *
 *  This time can be one of two values.  If the model was run with a
 *  bounding box environment, this time is a relative time, defined to be
 *  the number of seconds from the start of solution.  If the model was
 *  run with a natural environment, this time is defined to be the number
 *  of seconds from 12:00:00 noon, December 31, 1899 GMT.
 *
 * \param radBandIndex   Radiance band to retrieve the time for
 * \param timeStepIndex  Time step index whose time is desired.
 *
 * \return  Returns the time.  If any parameters are out of range, the
 *          value returned will be 0.0.
 *
 * \sa  signatureTimeStepCount(), validSignatureTimeIndex(),
 *      validSignatureTime(), radianceBand(), time()
 */
inline double TdfIO::signatureTime( int radBandIndex, int timeStepIndex ) const
{
  return TdfIO_signatureTime( vData, radBandIndex, timeStepIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::validSignatureTime
 */
/*!
 * \brief  Checks to see if the specified time is present in the data
 *
 *
 * \param radBandIndex  Index of the radiance band to check to see if the
 *                      time is present
 * \param time          Time to check if present.  The definition of what
 *                      the time should be is in the signatureTime()
 *                      function documentation.
 *
 * \return  Returns true if the time is present for the specified radiance
 *          band, false otherwise.
 *
 * \sa  signatureTimeStepCount(), validSignatureTimeIndex(),
 *      signatureTime(), validTime()
 */
inline bool TdfIO::validSignatureTime( int radBandIndex, double time ) const
{
  return TaiIntToBool( TdfIO_validSignatureTime( vData, radBandIndex, time ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::radianceFace
 */
/*!
 * \brief Retrieves the radiance of the specified element.
 *
 *  Retrieves the radiance of the specified element, which must have
 *  geometry associated with it.  This function cannot be used to retrieve
 *  the radiance of anything that does not have geometry.  To do so, use
 *  the TdfIO::radianceNoGeom() function.
 *
 * \param elementID     ID number for the element (must be >= 0)
 * \param radBandIndex  Index number for the radiance band that is desired.
 *                      This is the 0-based index of the radiance bands that
 *                      were used in the signature calculation.  This index
 *                      is verified with the validRadianceBandIndex() function.
 * \param timeStepIndex Index of the time step at which the apparent
 *                      temperature is desired.  This is the 0-based index
 *                      of the solution times that were used in the signature
 *                      calculation.  This index is verified with the
 *                      validSignatureTimeIndex() function.
 * \param face          If face is TDF::Front, the radiance of the
 *                      front side of the element will be returned.  If face
 *                      is TDF::Back, the radiance of the back side of
 *                      the element will be returned (TDF::Back is only
 *                      applicable with two sided elements).
 *
 * \return  Returns the radiance in W/m^2-sr.  If an error occurs,
 *          this value will be equal to TDF::InvalidRadiance.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa radianceNoGeom(),
 *     temperatureFace(), apparentTemperatureFace()
 */
inline float TdfIO::radianceFace( int elementID,
                                  int radBandIndex,
                                  int timeStepIndex,
                                  TdfFace face ) const
{
  return TdfIO_radiance( vData, elementID, radBandIndex, timeStepIndex, face );
}
/*!
 * \deprecated  See TdfIO::radianceFace()
 */
inline float TdfIO::radiance( int elementID,
                              int radBandIndex,
                              int timeStepIndex,
                              TdfFace face ) const
{
  return radianceFace( elementID, radBandIndex, timeStepIndex, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::radianceNoGeom
 */
/*!
 * \brief Retrieves the radiance of the specified data.
 *
 *  Retrieves the radiance of the specified item, which does not have
 *  geometry associated with it.  This function cannot be used to retrieve
 *  the radiance of anything that does have geometry.  To do so, use the
 *  TdfIO::radianceFace() function.
 *
 * \param entity        Entity to retrieve the radiance for.
 * \param radBandIndex  Index number for the radiance band that is desired.
 *                      This is the 0-based index of the radiance bands that
 *                      were used in the signature calculation.  This index
 *                      is verified with the validRadianceBandIndex() function.
 * \param timeStepIndex Index of the time step at which the radiance is
 *                      desired.  This is the 0-based index of the solution
 *                      times that were used in the signature calculation.
 *                      This index is verified with the
 *                      validSignatureTimeIndex() function.
 * \param partID        ID of the geometryless part to retrieve the radiance
 *                      for.  This parameter is only used if the entity
 *                      type is TDF::Part.
 *
 * \return  Returns the radiance in W/m^2-sr.  If an error occurs,
 *          this value will be equal to TDF::InvalidRadiance.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa radianceFace(), temperatureNoGeom(), apparentTemperatureNoGeom()
 */
inline float TdfIO::radianceNoGeom( NoGeomEntity entity,
                                    int radBandIndex,
                                    int timeStepIndex,
                                    int partID ) const
{
  return TdfIO_radiance1( vData, entity, radBandIndex, timeStepIndex, partID );
}
inline float TdfIO::radiance( NoGeomEntity entity,
                              int radBandIndex,
                              int timeStepIndex,
                              int partID ) const
{
  return radianceNoGeom( entity, radBandIndex, timeStepIndex, partID );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchRadiance
 */
/*!
 * \brief Retrieves the radiance of the specified patch.
 *
 *  Retrieves the radiance of the specified patch, which must have
 *  geometry associated with it.  This function assumes that all elements
 *  in the patch have the same radiance, and simply retrieves the
 *  radiance for the first element in the patch.
 *
 * \param patchID       ID number for the patch (must be >= 1)
 * \param radBandIndex  Index number for the radiance band that is desired.
 *                      This is the 0-based index of the radiance bands that
 *                      were used in the signature calculation.  This index
 *                      is verified with the validRadianceBandIndex() function.
 * \param timeStepIndex Index of the time step at which the apparent
 *                      temperature is desired.  This is the 0-based index
 *                      of the solution times that were used in the signature
 *                      calculation.  This index is verified with the
 *                      validSignatureTimeIndex() function.
 * \param face          If face is TDF::Front, the radiance of the
 *                      front side of the patch will be returned.  If face
 *                      is TDF::Back, the radiance of the back side of
 *                      the patch will be returned (TDF::Back is only
 *                      applicable with two sided patchs).
 *
 * \return  Returns the radiance in W/m^2-sr.  If an error occurs,
 *          this value will be equal to TDF::InvalidRadiance.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa patchTemperatureFace(), patchApparentTemperature()
 */
inline float TdfIO::patchRadiance( int patchID,
                                   int radBandIndex,
                                   int timeStepIndex,
                                   TdfFace face ) const
{
  return TdfIO_patchRadiance( vData, patchID, radBandIndex, timeStepIndex, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::averagePartRadiance
 */
/*!
 * \brief  Retrieves the average radiance of the specified part
 *
 *  The radiance is area averaged with all the elements in the part.  If
 *  the part does not have geometry, there is no radiance for the part,
 *  so this function will return TDF::InvalidRadiance.
 *
 * \param partID        ID number for the part (must be >= 0)
 * \param radBandIndex  Index number for the radiance band that is desired.
 *                      This is the 0-based index of the radiance bands that
 *                      were used in the signature calculation.  This index
 *                      is verified with the validRadianceBandIndex() function.
 * \param timeStepIndex Index of the time step at which the apparent
 *                      temperature is desired.  This is the 0-based index
 *                      of the solution times that were used in the signature
 *                      calculation.  This index is verified with the
 *                      validSignatureTimeIndex() function.
 * \param face          If face is TDF::Front, the radiance of the
 *                      front side of the element will be returned.  If face
 *                      is TDF::Back, the radiance of the back side of
 *                      the element will be returned (TDF::Back is only
 *                      applicable with two sided elements).
 *
 * \return  Returns the radiance in W/m^2-sr.  If an error occurs,
 *          this value will be equal to TDF::InvalidRadiance.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa  radianceFace(), averagePartTemperatureFace(),
 *      averagePartApparentTemperature(), radiancePartResults()
 */
inline float TdfIO::averagePartRadiance( int partID,
                                         int radBandIndex,
                                         int timeStepIndex,
                                         TdfFace face ) const
{
  return TdfIO_averagePartRadiance( vData, partID, radBandIndex, timeStepIndex, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::radiancePartResults
 */
/*!
 * \brief  Retrieves the min, max, and average radiance of the specified part
 *
 *  Finds the radiance of the coolest element in the part, the radiance of
 *  the warmest element in the part, and the area averaged radiance of the
 *  entire part.
 *
 * \param partID        ID number for the part (must be >= 0)
 * \param radBandIndex  Index number for the radiance band that is desired.
 *                      This is the 0-based index of the radiance bands that
 *                      were used in the signature calculation.  This index
 *                      is verified with the validRadianceBandIndex() function.
 * \param timeStepIndex Index of the time step at which the apparent
 *                      temperature is desired.  This is the 0-based index
 *                      of the solution times that were used in the signature
 *                      calculation.  This index is verified with the
 *                      validSignatureTimeIndex() function.
 * \if CppDoc
 *   \param minRad      Return value.  Radiance of coolest element in part.
 *   \param maxRad      Return value.  Radiance of warmest element in part.
 *   \param aveRad      Return value.  Area averaged radiance of entire part.
 * \endif
 * \param face          If face is TDF::Front, the radiance of the
 *                      front side of the element will be returned.  If face
 *                      is TDF::Back, the radiance of the back side of
 *                      the element will be returned (TDF::Back is only
 *                      applicable with two sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [minRad, maxRad, aveRad]
 *            - minRad:  Radiance of coolest element in part.
 *            - maxRad:  Radiance of warmest element in part.
 *            - aveRad:  Area averaged radiance of entire part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa  radianceFace(), averagePartTemperatureFace(),
 *      averagePartApparentTemperature(), averagePartRadiance()
 */
inline TDF::TdfStatus TdfIO::radiancePartResults( int partID,
                                                  int radBandIndex,
                                                  int timeStepIndex,
                                                  float& minRad,
                                                  float& maxRad,
                                                  float& aveRad,
                                                  TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_radiancePartResults( vData,
                                                                 partID,
                                                                 radBandIndex,
                                                                 timeStepIndex,
                                                                 &minRad,
                                                                 &maxRad,
                                                                 &aveRad,
                                                                 face ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::apparentTemperatureFace
 */
/*!
 * \brief Retrieves the apparent temperature of the specified element.
 *
 * Retrieves the apparent temperature of the specified element, which must
 * have geometry associated with it.  This function cannot be used
 * to retrieve the apparent temperature of anything that does not have
 * geometry.  To do so, use the
 * TdfIO::apparentTemperatureNoGeom() function.
 *
 * After a tdf file has been read, the first call to
 * 'apparentTemperatureFace()' or 'patchApparentTemperature()' will
 * calculate apparent temperatures for all entities in the specified
 * waveband.  Subsequent calls with <i>the same waveband </i>will
 * result in a lookup in a table of previously computed apparent
 * temperatures.  Subsequent call with <i> a different waveband </i>
 * will result in a recalculation of apparent temperatures.
 *
 * \param elementID     ID number for the element (must be >= 0)
 * \param radBandIndex  Index number for the radiance band that is desired.
 *                      This is the 0-based index of the radiance bands that
 *                      were used in the signature calculation.  This index
 *                      is verified with the validRadianceBandIndex() function.
 * \param timeStepIndex Index of the time step at which the apparent
 *                      temperature is desired.  This is the 0-based index
 *                      of the solution times that were used in the signature
 *                      calculation.  This index is verified with the
 *                      validSignatureTimeIndex() function.
 * \param face  If face is TDF::Front, the apparent temperature of the
 *              front side of the element will be returned.  If face
 *              is TDF::Back, the apparent temperature of the back side
 *              of the element will be returned (TDF::Back is only
 *              applicable with two sided elements).
 *
 * \return Returns the apparent temperature in Kelvin.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa temperatureFace(), radianceFace(),
 *     apparentTemperatureNoGeom()
 */
inline float TdfIO::apparentTemperatureFace( int elementID,
                                             int radBandIndex,
                                             int timeStepIndex,
                                             TdfFace face ) const
{
  return TdfIO_apparentTemperature( vData, elementID, radBandIndex, timeStepIndex, face );
}
/*!
 * \deprecated  See TdfIO::apparentTemperatureFace()
 */
inline float TdfIO::apparentTemperature( int elementID,
                                         int radBandIndex,
                                         int timeStepIndex,
                                         TdfFace face ) const
{
  return apparentTemperatureFace( elementID, radBandIndex, timeStepIndex, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::apparentTemperatureNoGeom
 */
/*!
 * \brief Retrieves the apparent temperature of the specified data.
 *
 * Retrieves the apparent temperature of the specified item, which does
 * not have geometry associated with it.  This function cannot be used
 * to retrieve the apparent temperature of anything that does have geometry.
 * To do so, use the
 * TdfIO::apparentTemperatureFace() function.
 *
 * After a tdf file has been read, the first call to
 * 'apparentTemperatureNoGeom()' or 'patchApparentTemperature()' will
 * calculate apparent temperatures for all entities in the specified
 * waveband.  Subsequent calls with <i>the same waveband </i>will
 * result in a lookup in a table of previously computed apparent
 * temperatures.  Subsequent call with <i> a different waveband </i>
 * will result in a recalculation of apparent temperatures.
 *
 * \param entity        Entity to retrieve the apparent temperature for.
 * \param radBandIndex  Index number for the radiance band that is desired.
 *                      This is the 0-based index of the radiance bands that
 *                      were used in the signature calculation.  This index
 *                      is verified with the validRadianceBandIndex() function.
 * \param timeStepIndex Index of the time step at which the apparent
 *                      temperature is desired.  This is the 0-based index
 *                      of the solution times that were used in the signature
 *                      calculation.  This index is verified with the
 *                      validSignatureTimeIndex() function.
 * \param partID        ID of the geometryless part to retrieve the apparent
 *                      temperature for.  This parameter is only used if the
 *                      entity type is TDF::Part.
 *
 * \return Returns the apparent temperature in Kelvin.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa apparentTemperatureFace(),
 *     temperatureFace(), radianceFace()
 */
inline float TdfIO::apparentTemperatureNoGeom( NoGeomEntity entity,
                                               int radBandIndex,
                                               int timeStepIndex,
                                               int partID ) const
{
  return TdfIO_apparentTemperature1( vData, entity, radBandIndex, timeStepIndex, partID );
}
/*!
 * \deprecated  See TdfIO::apparentTemperatureNoGeom()
 */
inline float TdfIO::apparentTemperature( NoGeomEntity entity,
                                         int radBandIndex,
                                         int timeStepIndex,
                                         int partID ) const
{
  return apparentTemperatureNoGeom( entity, radBandIndex, timeStepIndex, partID );
}

/*----------------------------------------------------------------------
 *  TdfIO::patchApparentTemperature
 */
/*!
 * \brief Retrieves the apparent temperature of the specified patch.
 *
 * Retrieves the apparent temperature of the specified patch, which must
 * have geometry associated with it.  This function assumes that all elements
 * in the patch have the same apparent temperature, and simply retrieves the
 * apparent temperature for the first element in the patch.
 *
 * After a tdf file has been read, the first call to
 * 'patchApparentTemperature()' or 'apparentTemperature()' will
 * calculate apparent temperatures for all entities in the specified
 * waveband.  Subsequent calls with <i>the same waveband </i>will
 * result in a lookup in a table of previously computed apparent
 * temperatures.  Subsequent call with <i> a different waveband </i>
 * will result in a recalculation of apparent temperatures.
 *
 * \param patchID       ID number for the patch (must be >= 1)
 * \param radBandIndex  Index number for the radiance band that is desired.
 *                      This is the 0-based index of the radiance bands that
 *                      were used in the signature calculation.  This index
 *                      is verified with the validRadianceBandIndex() function.
 * \param timeStepIndex Index of the time step at which the apparent
 *                      temperature is desired.  This is the 0-based index
 *                      of the solution times that were used in the signature
 *                      calculation.  This index is verified with the
 *                      validSignatureTimeIndex() function.
 * \param face  If face is TDF::Front, the apparent temperature of the
 *              front side of the patch will be returned.  If face
 *              is TDF::Back, the apparent temperature of the back side
 *              of the patch will be returned (TDF::Back is only
 *              applicable with two sided patchs).
 *
 * \return Returns the apparent temperature in Kelvin.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa patchTemperatureFace(), patchRadiance(),
 *     apparentTemperatureFace()
 */
inline float TdfIO::patchApparentTemperature( int patchID,
                                              int radBandIndex,
                                              int timeStepIndex,
                                              TdfFace face ) const
{
  return TdfIO_patchApparentTemperature( vData, patchID, radBandIndex, timeStepIndex, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::averagePartApparentTemperature
 */
/*!
 * \brief  Retrieves the average apparent temperature of the specified part
 *
 *  The average apparent temperature is computed by area weighting the
 *  radiance of the part, then converting the radiance to an apparent
 *  temperature.
 *
 * \param partID        ID number for the part (must be >= 0)
 * \param radBandIndex  Index number for the radiance band that is desired.
 *                      This is the 0-based index of the radiance bands that
 *                      were used in the signature calculation.  This index
 *                      is verified with the validRadianceBandIndex() function.
 * \param timeStepIndex Index of the time step at which the apparent
 *                      temperature is desired.  This is the 0-based index
 *                      of the solution times that were used in the signature
 *                      calculation.  This index is verified with the
 *                      validSignatureTimeIndex() function.
 * \param face          If face is TDF::Front, the radiance of the
 *                      front side of the element will be returned.  If face
 *                      is TDF::Back, the radiance of the back side of
 *                      the element will be returned (TDF::Back is only
 *                      applicable with two sided elements).
 *
 * \return  Returns the apparent temperature in Kelvin.  If an error occurs,
 *          returns TDF::InvalidApparentTemperature
 *
 * \sa  apparentTemperatureFace(), apparentTemperaturePartResults()
 */
inline float TdfIO::averagePartApparentTemperature( int partID,
                                                    int radBandIndex,
                                                    int timeStepIndex,
                                                    TdfFace face ) const
{
  return TdfIO_averagePartApparentTemperature( vData, partID, radBandIndex, timeStepIndex, face );
}

/*----------------------------------------------------------------------
 *  TdfIO::apparentTemperaturePartResults
 */
/*!
 * \brief  Retrieves the min, max, and average apparent temperature of
 *         the specified part
 *
 *  Finds the apparent temperature of the coolest element in the part, the
 *  warmest element in the part, and the average apparent temperature of
 *  the entire part.  The average is obtained by computing the area weighted
 *  average radiance of the part, then converting this to apparent temperature.
 *
 * \param partID        ID number for the part (must be >= 0)
 * \param radBandIndex  Index number for the radiance band that is desired.
 *                      This is the 0-based index of the radiance bands that
 *                      were used in the signature calculation.  This index
 *                      is verified with the validRadianceBandIndex() function.
 * \param timeStepIndex Index of the time step at which the apparent
 *                      temperature is desired.  This is the 0-based index
 *                      of the solution times that were used in the signature
 *                      calculation.  This index is verified with the
 *                      validSignatureTimeIndex() function.
 * \if CppDoc
 *   \param minTemp     Return value.  Temperature of coolest element in part.
 *   \param maxTemp     Return value.  Temperature of warmest element in part.
 *   \param aveTemp     Return value.  Area averaged apparent temperature
 *                      of entire part.
 * \endif
 * \param face          If face is TDF::Front, the radiance of the
 *                      front side of the element will be returned.  If face
 *                      is TDF::Back, the radiance of the back side of
 *                      the element will be returned (TDF::Back is only
 *                      applicable with two sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [minTemp, maxTemp, aveTemp]
 *            - minTemp:  Temperature of coolest element in part.
 *            - maxTemp:  Temperature of warmest element in part.
 *            - aveTemp:  Area averaged apparent temperature of entire part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  averagePartApparentTemperature(), apparentTemperature(),
 *      radiancePartResults()
 */
inline TDF::TdfStatus TdfIO::apparentTemperaturePartResults( int partID,
                                                             int radBandIndex,
                                                             int timeStepIndex,
                                                             float& minTemp,
                                                             float& maxTemp,
                                                             float& aveTemp,
                                                             TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_apparentTemperaturePartResults( vData,
                                                                            partID,
                                                                            radBandIndex,
                                                                            timeStepIndex,
                                                                            &minTemp,
                                                                            &maxTemp,
                                                                            &aveTemp,
                                                                            face ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setVerboseMode
 */
/*!
 * \brief  Sets the error/warning/informational message level
 *
 *  Many functions in the Tdf Library will print error or warning messages
 *  to stdout and stderr when an error condition is encountered.  These
 *  messages can be disabled, so that they are not displayed.  This
 *  function sets the desired message level.
 *
 *  When messages are disabled, the return codes from functions must be
 *  checked to determine whether the function succeeded or failed.
 *
 *  The default verbose mode is TdfVerboseMode::AllMessage.
 *
 * \param mode  The desired message level to set
 *
 * \sa  verboseMode()
 */
inline void TdfIO::setVerboseMode( TDF::TdfVerboseMode mode )
{
  TdfIO_setVerboseMode( mode );
}

/*----------------------------------------------------------------------
 *  TDF::TdfVerboseMode TdfIO::verboseMode
 */
/*!
 * \brief  Retrieves the current verbose mode
 *
 *  The default verbose mode is TdfVerboseMode::AllMessage.
 *
 * \return  Returns the message level that is currently set
 *
 * \sa  setVerboseMode()
 */
inline TDF::TdfVerboseMode TdfIO::verboseMode()
{
  return static_cast<TDF::TdfVerboseMode>( TdfIO_verboseMode() );
}

/*----------------------------------------------------------------------
 *  TdfIO::setThermalDisplayScale
 */
/*!
 * \brief  Sets the display scale for thermal results
 *
 *  The display scale is used only by the application GUI to display
 *  the model with results.  The thermal results are represented with
 *  a graduated color ramp, and the display scale sets the temperature
 *  values that correspond to the end points of this color ramp.
 *  Any elements with a temperature lower than the minimum will be
 *  displayed with a black color, and any elements with a temperature
 *  higher than the maximum will be displayed with a white color.
 *
 *  This value is also used by the animation export option, which renders
 *  the model's image off screen before exporting the image to a file.
 *
 * \param minTemp  Temperature value corresponding to the lower end of
 *                 the color ramp, Kelvin
 * \param maxTemp  Temperature value corresponding to the upper end of
 *                 the color ramp, Kelvin
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  thermalDisplayScale(),
 *      setRadianceDisplayScale(), setApparentTemperatureDisplayScale()
 */
inline TDF::TdfStatus TdfIO::setThermalDisplayScale( float minTemp, float maxTemp )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setThermalDisplayScale( vData, minTemp, maxTemp ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalDisplayScale
 */
/*!
 * \brief  Retrieves the display scale for thermal results
 *
 * \if CppDoc
 *   \param minTemp  Return value.  Temperature value corresponding
 *                   to the lower end of the color ramp, Kelvin
 *   \param maxTemp  Return value.  Temperature value corresponding
 *                   to the upper end of the color ramp, Kelvin
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [minTemp, maxTemp]
 *            - minTemp:  Temperature value corresponding
 *                        to the lower end of the color ramp, Kelvin
 *            - maxTemp:  Temperature value corresponding
 *                        to the upper end of the color ramp, Kelvin
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setThermalDisplayScale(),
 *      radianceDisplayScale(), apparentTemperatureDisplayScale()
 */
inline TDF::TdfStatus TdfIO::thermalDisplayScale( float& minTemp, float& maxTemp ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_thermalDisplayScale( vData, &minTemp, &maxTemp ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setRadianceDisplayScale
 */
/*!
 * \brief  Sets the display scale for radiance signature results
 *
 *  The display scale is used only by the application GUI to display
 *  the model with results.  The radiance signature results are
 *  represented with a graduated color ramp, and the display scale
 *  sets the radiance values that correspond to the end points of this
 *  color ramp.  Any elements with a radiance lower than the minimum will be
 *  displayed with a black color, and any elements with a radiance higher
 *  than the maximum will be displayed with a white color.
 *
 * \param minRad   Radiance value corresponding to the lower end of the
 *                 color ramp, W/m^2-sr
 * \param maxRad   Radiance value corresponding to the upper end of the
 *                 color ramp, W/m^2-sr
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  radianceDisplayScale(),
 *      setThermalDisplayScale(), setApparentTemperatureDisplayScale()
 */
inline TDF::TdfStatus TdfIO::setRadianceDisplayScale( float minRad, float maxRad )
{
  return static_cast<TDF::TdfStatus>( TdfIO_setRadianceDisplayScale( vData, minRad, maxRad ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::radianceDisplayScale
 */
/*!
 * \brief  Retrieves the display scale for radiance signature results
 *
 * \if CppDoc
 *   \param minRad   Return value.  Radiance value corresponding to the
 *                   lower end of the color ramp, W/m<sup>2</sup>-sr
 *   \param maxRad   Return value.  Radiance value corresponding to the
 *                   upper end of the color ramp, W/m<sup>2</sup>-sr
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [minRad, maxRad]
 *            - minRad:  Radiance value corresponding to the
 *                       lower end of the color ramp, W/m^2-sr
 *            - maxRad:  Radiance value corresponding to the
 *                       upper end of the color ramp, W/m^2-sr
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setRadianceDisplayScale(),
 *      thermalDisplayScale(), apparentTemperatureDisplayScale()
 */
inline TDF::TdfStatus TdfIO::radianceDisplayScale( float& minRad, float& maxRad ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_radianceDisplayScale( vData, &minRad, &maxRad ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setApparentTemperatureDisplayScale
 */
/*!
 * \brief  Sets the display scale for apparent temperature signature results
 *
 *  The display scale is used only by the application GUI to display
 *  the model with results.  The apparent temperature signature results
 *  are represented with a graduated color ramp, and the display scale
 *  sets the apparent temperature values that correspond to the end
 *  points of this color ramp.  Any elements with an apparent temperature
 *  lower than the minimum will be displayed with a black color, and any
 *  elements with an apparent temperature higher than the maximum will
 *  be displayed with a white color.
 *
 * \param minTemp  Apparent temperature value corresponding to the lower
 *                 end of the color ramp, Kelvin
 * \param maxTemp  Apparent temperature value corresponding to the upper
 *                 end of the color ramp, Kelvin
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  apparentTemperatureDisplayScale(),
 *      setThermalDisplayScale(), setRadianceDisplayScale()
 */
inline TDF::TdfStatus TdfIO::setApparentTemperatureDisplayScale( float minTemp, float maxTemp )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_setApparentTemperatureDisplayScale( vData, minTemp, maxTemp ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::apparentTemperatureDisplayScale
 */
/*!
 * \brief  Retrieves the display scale for apparent temperature signature
 *         results
 *
 * \if CppDoc
 *   \param minTemp  Return value.  Apparent temperature value corresponding
 *                   to the lower end of the color ramp, Kelvin
 *   \param maxTemp  Return value.  Apparent temperature value corresponding
 *                   to the upper end of the color ramp, Kelvin
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [minTemp, maxTemp]
 *            - minTemp:  Apparent temperature value corresponding
 *                        to the lower end of the color ramp, Kelvin
 *            - maxTemp:  Apparent temperature value corresponding
 *                        to the upper end of the color ramp, Kelvin
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setApparentTemperatureDisplayScale(),
 *      thermalDisplayScale(), radianceDisplayScale()
 */
inline TDF::TdfStatus TdfIO::apparentTemperatureDisplayScale( float& minTemp, float& maxTemp ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_apparentTemperatureDisplayScale( vData, &minTemp, &maxTemp ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addThermalLink()
 */
/*!
 * \brief  Adds a thermal link to the TdfIO object
 *
 *  This function adds a thermal link to the TdfIO object. Once added, the
 *  thermal link can be applied to parts and advection links.
 *
 * \param linkID   Thermal link ID to associate with the new thermal link
 * \param link     New thermal link to add
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  thermalLink(), numberOfThermalLinks()
 */
inline TDF::TdfStatus TdfIO::addThermalLink( int linkID, const TdfThermalLink& link )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addThermalLink( vData, linkID, link.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeThermalLink()
 */
/*!
 * \brief  Changes a specific thermal link at a specified ID
 *
 *  This function changes a thermal link at a specified ID. The new
 *  TdfThermalLink instance replaces the instance within the TdfIO object.
 *
 * \param linkID  Thermal link ID to replace with the new thermal link
 * \param link    New thermal link
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addThermalLink(), thermalLink(), numberOfThermalLinks()
 */
inline TDF::TdfStatus TdfIO::changeThermalLink( int linkID, const TdfThermalLink& link )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changeThermalLink( vData, linkID, link.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::clearThermalLinks()
 */
/*!
 * \brief  Clears the entire list of thermal links in the TdfIO object.
 *
 *  This function removes all TdfThermalLink instances in the TdfIO object.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addThermalLink(), thermalLink(), numberOfThermalLinks()
 */
inline TDF::TdfStatus TdfIO::clearThermalLinks()
{
  return static_cast<TDF::TdfStatus>( TdfIO_clearThermalLinks( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalLink()
 */
/*!
 * \brief  Retrieves a thermal link from the TdfIO object.
 *
 *  This function retrieves a thermal link from the TdfIO object at a specific
 *  ID. If the network ID is invalid the TdfThermalLink instance is left
 *  unchanged.
 *
 * \param linkID  Thermal link ID to retrieve
 * \if CppDoc
 *   \param link  Return value.  TdfThermalLink instance to write data into
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfThermalLink containing the indicated thermal link data
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addThermalLink(), numberOfThermalLinks()
 */
inline TDF::TdfStatus TdfIO::thermalLink( int linkID, TdfThermalLink& link ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_thermalLink( vData, linkID, link.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfThermalLinks()
 */
/*!
 * \brief  Returns the number of thermal links in the TdfIO object.
 *
 *  This function returns the number of TdfThermalLink instances in the TdfIO.
 *
 * \return  Returns the number of TdfThermalLink in the TdfIO
 *
 * \sa  addThermalLink(), thermalLink()
 */
inline int TdfIO::numberOfThermalLinks() const
{
  return TdfIO_numberOfThermalLinks( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalLinkID()
 */
/*!
 * \brief  Computes a thermal link ID from a 0-based index
 *
 *  This function computes a thermal link ID from a 0-based index
 *
 * \param index  Thermal link index to find the ID of.
 *
 * \return  Returns the network ID of a TdfThermalLink
 *
 * \sa  addThermalLink(), thermalLink()
 */
inline int TdfIO::thermalLinkID( int index ) const
{
  return TdfIO_thermalLinkID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validThermalLinkID()
 */
/*!
 * \brief  Determines if a thermal link ID is valid
 *
 *  This function determines if a thermal link ID is valid
 *
 * \param linkID Thermal link ID to check
 *
 * \return  Returns true if the thermal link ID is valid, false otherwise
 *
 * \sa  numberOfThermalLinks()
 */
inline bool TdfIO::validThermalLinkID( int linkID ) const
{
  return TaiIntToBool( TdfIO_validThermalLinkID( vData, linkID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::nextAvailableThermalLinkID
 */
/*!
 * \brief Retrieves the next unused ID for adding a new TdfThermalLink.
 *
 * \return The next available thermal link ID as an integer.
 * \sa addThermalLink()
 */
inline int TdfIO::nextAvailableThermalLinkID() const
{
  return TdfIO_nextAvailableThermalLinkID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::addPyranometerLocation()
 */
/*!
 * \brief  Adds a pyranometer location to the TdfIO object
 *
 *  This function adds a pyranometer location to the TdfIO object.
 *
 * \param locationID   Location ID of the new pyranometer location
 *                     (must be >= 1)
 * \param loc          New pyranometer location to add
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  pyranometerLocation(), numberOfPyranometerLocations()
 */
inline TDF::TdfStatus TdfIO::addPyranometerLocation( int locationID,
                                                     const TdfPyranometerLocation& loc )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_addPyranometerLocation( vData, locationID, loc.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changePyranometerLocation()
 */
/*!
 * \brief  Changes a specific pyranometer location at a specified ID
 *
 *  This function changes a pyranometer location at a specified ID. The new
 *  TdfPyranometerLocation instance replaces the instance within the TdfIO object.
 *
 * \param locationID  Pyranometer location ID to replace
 * \param loc         New pyranometer location
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addPyranometerLocation(), pyranometerLocation(),
 *      numberOfPyranometerLocations()
 */
inline TDF::TdfStatus TdfIO::changePyranometerLocation( int locationID,
                                                        const TdfPyranometerLocation& loc )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_changePyranometerLocation( vData, locationID, loc.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::clearPyranometerLocations()
 */
/*!
 * \brief  Clears the entire list of pyranometer locations in the TdfIO object.
 *
 *  This function removes all TdfPyranometerLocation instances in the TdfIO object.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addPyranometerLocation(), pyranometerLocation(), numberOfPyranometerLocations()
 */
inline TDF::TdfStatus TdfIO::clearPyranometerLocations()
{
  return static_cast<TDF::TdfStatus>( TdfIO_clearPyranometerLocations( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::pyranometerLocation()
 */
/*!
 * \brief  Retrieves a pyranometer location from the TdfIO object.
 *
 *  This function retrieves a pyranometer location from the TdfIO object
 *  at a specific ID.
 *
 * \param locationID   ID of pyranometer location to retrieve
 * \if CppDoc
 *   \param loc        Return value. TdfPyranometerLocation instance to write data into
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfPyranometerLocation containing the indicated
 *            pyranometer location data.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addPyranometerLocation(), numberOfPyranometerLocations()
 */
inline TDF::TdfStatus TdfIO::pyranometerLocation( int locationID,
                                                  TdfPyranometerLocation& loc ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_pyranometerLocation( vData, locationID, loc.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfPyranometerLocations()
 */
/*!
 * \brief  Returns the number of pyranometer locations in the TdfIO object.
 *
 *  This function returns the number of TdfPyranometerLocation instances in the TdfIO.
 *
 * \return  Returns the number of TdfPyranometerLocation in the TdfIO
 *
 * \sa  addPyranometerLocation(), pyranometerLocation()
 */
inline int TdfIO::numberOfPyranometerLocations() const
{
  return TdfIO_numberOfPyranometerLocations( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::pyranometerLocationID()
 */
/*!
 * \brief  Computes a pyranometer location ID from a 0-based index
 *
 * \param index  Pyranometer location index to find the ID of.
 *
 * \return  Returns the network ID of a TdfPyranometerLocation
 *
 * \sa  addPyranometerLocation(), pyranometerLocation()
 */
inline int TdfIO::pyranometerLocationID( int index ) const
{
  return TdfIO_pyranometerLocationID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validPyranometerLocationID()
 */
/*!
 * \brief  Determines if a pyranometer location ID is valid
 *
 * \param  locationID   location ID to check
 *
 * \return  Returns true if the ID is valid, false otherwise
 *
 * \sa  numberOfPyranometerLocations()
 */
inline bool TdfIO::validPyranometerLocationID( int locationID ) const
{
  return TaiIntToBool( TdfIO_validPyranometerLocationID( vData, locationID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::nextAvailablePyranometerLocationID()
 */
/*!
 * \brief Retrieves the next unused ID for adding a new TdfPyranometerLocation.
 *
 * \return The next available pyranometer location ID as an integer.
 * \sa addPyranometerLocation()
 */
inline int TdfIO::nextAvailablePyranometerLocationID() const
{
  return TdfIO_nextAvailablePyranometerLocationID( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalProbe()
 */
/*!
 * \brief  Retrieves a thermal probe from the TdfIO object.
 *
 *  This function retrieves the thermal probe from the TdfIO object at the
 *  specified thermal probe ID.
 *
 * \param probeID  ID of thermal probe to retrieve
 * \if CppDoc
 *   \param probe  Return value. TdfThermalProbe instance to write data into
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfThermalProbe containing the indicated thermal probe data.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  validThermalProbeID()
 */
inline TDF::TdfStatus TdfIO::thermalProbe( int probeID, TdfThermalProbe& probe ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_thermalProbe( vData, probeID, probe.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfThermalProbes()
 */
/*!
 * \brief  Returns the number of thermal probes in the TdfIO object.
 *
 *  This function returns the number of TdfThermalProbe instances in the TdfIO.
 *
 * \return  Returns the number of TdfThermalProbe in the TdfIO
 *
 * \sa  thermalProbe()
 */
inline int TdfIO::numberOfThermalProbes() const
{
  return TdfIO_numberOfThermalProbes( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::thermalProbeID()
 */
/*!
 * \brief  Retrieves a thermal probe ID from a 0-based index
 *
 * \param index  Index of thermal probe to find the ID of.
 *
 * \return  Returns the ID of a TdfThermalProbe
 *
 * \sa  thermalProbe()
 */
inline int TdfIO::thermalProbeID( int index ) const
{
  return TdfIO_thermalProbeID( vData, index );
}

/*----------------------------------------------------------------------
 *  TdfIO::validThermalProbeID()
 */
/*!
 * \brief  Determines if a thermal probe ID is valid
 *
 * \param  probeID   thermal probe ID to check
 *
 * \return  Returns true if the ID is valid, false otherwise
 *
 * \sa  thermalProbe()
 */
inline bool TdfIO::validThermalProbeID( int probeID ) const
{
  return TaiIntToBool( TdfIO_validThermalProbeID( vData, probeID ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addUserRoutine()
 */
/*!
 * \brief  Adds a user routine to the TdfIO object
 *
 *  This function adds a user routine to the TdfIO object. Once added, the
 *  user routine can be applied to parts properties.
 *
 * \param routineID  User routine ID to associate with the new user routine
 * \param routine    New user routine to add
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  userRoutine(), numberOfUserRoutines()
 */
inline TDF::TdfStatus TdfIO::addUserRoutine( int routineID, const TdfExternalRoutine& routine )
{
  return static_cast<TDF::TdfStatus>( TdfIO_addUserRoutine( vData, routineID, routine.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::userRoutine()
 */
/*!
 * \brief  Retrieves a user routine from the TdfIO object.
 *
 *  This function retrieves a user routine from the TdfIO object at a specific
 *  ID. If the network ID is invalid the TdfExternalRoutine instance is left
 *  unchanged.
 *
 * \param routineID   User routine ID to retrieve
 * \param type        Routine type to access
 * \if CppDoc
 *   \param routine   Return value. User routine to write data into
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfExternalRoutine containing the user routine data.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addUserRoutine(), numberOfUserRoutines()
 */
inline TDF::TdfStatus TdfIO::userRoutine( int routineID,
                                          TdfRoutineType type,
                                          TdfExternalRoutine& routine ) const
{
  return static_cast<TDF::TdfStatus>( TdfIO_userRoutine( vData, routineID, type, routine.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfUserRoutines()
 */
/*!
 * \brief  Returns the number of user routines in the TdfIO object.
 *
 *  This function returns the number of TdfExternalRoutines instances in the
 *  TdfIO.
 *
 * \return  Returns the number of TdfExternalRoutine in the TdfIO
 *
 * \sa  addUserRoutine(), userRoutine()
 */
inline int TdfIO::numberOfUserRoutines() const
{
  return TdfIO_numberOfUserRoutines( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfUserRoutines()
 */
/*!
 * \brief  Returns the number of user routines of a specific type in the TdfIO
 *         object.
 *
 *  This function returns the number of TdfExternalRoutine instances of a
 *  specific routine type in the TdfIO.
 *
 * \param type   Routine type to count
 *
 * \return  Returns the number of TdfExternalRoutine in the TdfIO
 *
 * \sa  addUserRoutine(), userRoutine()
 */
inline int TdfIO::numberOfUserRoutines( TdfRoutineType type ) const
{
  return TdfIO_numberOfUserRoutines1( vData, type );
}

/*----------------------------------------------------------------------
 *  TdfIO::userRoutineID()
 */
/*!
 * \brief  Computes a user routine ID from a 0-based index
 *
 *  This function computes a user routine ID from a 0-based index
 *
 * \param routineIdx   User routine index to find the ID of.
 * \param type         Routine type to access
 *
 * \return  Returns the user routine ID of a TdfExternalRoutine
 *
 * \sa  addUserRoutine(), userRoutine()
 */
inline int TdfIO::userRoutineID( int routineIdx, TdfRoutineType type ) const
{
  return TdfIO_userRoutineID( vData, routineIdx, type );
}

/*----------------------------------------------------------------------
 *  TdfIO::validUserRoutineID()
 */
/*!
 * \brief  Determines if a user routine ID is valid
 *
 *  This function determines if a user routine ID is valid
 *
 * \param routineID   User routine ID to check
 * \param type        Routine type to access
 *
 * \return  Returns true if the user routine ID is valid, false otherwise
 *
 * \sa  numberOfUserRoutines()
 */
inline bool TdfIO::validUserRoutineID( int routineID, TdfRoutineType type ) const
{
  return TaiIntToBool( TdfIO_validUserRoutineID( vData, routineID, type ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief Retrieves the next unused ID for adding a new TdfExternalRoutine.
 *
 * \param type The user routine type for which you want an available ID.
 *
 * \return The next available user routine ID as an integer.
 * \sa addUserRoutine()
 */
inline int TdfIO::nextAvailableUserRoutineID( TdfRoutineType type ) const
{
  return TdfIO_nextAvailableUserRoutineID( vData, type );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeUserRoutineLibraryPath
 */
/*!
 * \brief  Changes the path to the named library
 *
 *  This function changes the directory path for the specified library.
 *  All the user routines that are available are examined, and the path
 *  to the libraries that contain those routines are compared with the
 *  specified library name.  If there are any matches, the path to that
 *  library is replaced with the specified path.
 *  The name of the library cannot be changed.
 *
 * \par NOTE
 *  Nothing is done if the specified libraryName or pathToUse strings
 *  are NULL pointers.
 *
 * \param libraryName  Library to change the path on.  This name must
 *                     include the entire path.
 * \param pathToUse    New directory path to use for the library.  This
 *                     path will replace the existing path.
 * \param extensionToUse  Optional parameter.  If this parameter is provided
 *                        it will be used as the new extension for the library.
 *                        The extension to replace the existing extension should
 *                        only contain the characters after the dot.
 * \param prefix          Optional parameter.  How this function should format
 *                        the user routine library file name, with or without a
 *                        "lib" prefix.
 * \if CppDoc
 *   \param nLibsModified   Optional parameter, return value. This function
 *                          reports back to the calling function how many user
 *                          routines matched the "libraryName" passed in, and
 *                          thus how many changes were made.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the number of user routines matching the "libraryName"
 *            passed in, and thus how many changes were made.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addUserRoutine(), userRoutine()
 */
inline TDF::TdfStatus TdfIO::changeUserRoutineLibraryPath( const char* libraryName,
                                                           const char* pathToUse,
                                                           const char* extensionToUse,
                                                           TdfLibraryPrefixChange prefix,
                                                           int* nLibsModified )
{
  return static_cast<TDF::TdfStatus>( TdfIO_changeUserRoutineLibraryPath( vData,
                                                                          libraryName,
                                                                          pathToUse,
                                                                          extensionToUse,
                                                                          prefix,
                                                                          nLibsModified ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addConvectionRecord
 */
/*!
 * \brief  Adds a record of convection data to the TdfIO class.
 *
 *  Multiple time steps of data can be contained in a TdfIO object.
 *  For best results, the time should be set in the TdfConvectionRecord
 *  prior to adding the record.
 *
 * \note
 *  This function places the TdfConvectionRecord in an order based on
 *  the model time associated with the record. The data is implicitly
 *  sorted. Calling this function may invalidate other indexes to
 *  TdfConvectionRecord.
 *
 * \param record  Class containing the convection data to be added
 *                to the TdfIO class.
 * \if CppDoc
 *   \param newRecordIndex  Return value. The index pertaining to the newly
 *                          added record.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the index pertaining to the newly added record.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa changeConvectionRecord(), convectionRecord()
 */
inline TDF::TdfStatus TdfIO::addConvectionRecord( const TdfConvectionRecord& record,
                                                  int* newRecordIndex )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_addConvectionRecord( vData, record.vData, newRecordIndex ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeConvectionRecord
 */
/*!
 * \brief  Replaces the values of a convection record in the TdfIO class
 *
 *  This function changes the values in a specified record of the
 *  convection data stored in the TdfIO class.  All values for the
 *  record corresponding to the argument index, including time, will be
 *  be replaced with those values contained in the TdfConvectionRecord
 *  passed into the function.
 *
 * \note
 *  This function sorts the records chronologically in the TdfIO object.
 *  Time record indices can be altered as a result, but that might invalidate
 *  other indexes if times are changed.
 *
 * \param index   Index of the convection record to change
 * \param record  Class containing the convection data to be applied to
 *                the record
 * \if CppDoc
 *   \param newRecordIndex  Return value. The index pertaining to the newly
 *                          added record.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the index pertaining to the newly added record.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addConvectionRecord(), convectionRecord()
 */
inline TDF::TdfStatus TdfIO::changeConvectionRecord( int index,
                                                     const TdfConvectionRecord& record,
                                                     int* newRecordIndex )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_changeConvectionRecord( vData, index, record.vData, newRecordIndex ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::convectionRecord()
 */
/*!
 * \brief  Retrieves the specified record of convection data
 *
 *  The retrieved data is copied into the specified TdfConvectionRecord
 *  class.  Values are retrieved only for those elements that have
 *  valid data set.
 *
 * \param index   Index of the convection record.
 * \if CppDoc
 *   \param record  Return value.  The class to be filled with convection data.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfConvectionRecord containing the indexed convection data.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addConvectionRecord(), changeConvectionRecord()
 */
inline TDF::TdfStatus TdfIO::convectionRecord( int index, TdfConvectionRecord& record )
{
  return static_cast<TDF::TdfStatus>( TdfIO_convectionRecord( vData, index, record.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::addConvectionVariableType
 */
/*!
 * \brief  Adds a convection variable type to the TdfIO class.
 *
 *  Multiple records of data can be contained in a TdfIO object.
 *  For best results, the variable types should be set
 *  prior to adding the records.
 *
 *
 * \param curveID  The curve ID associated with the curve you would
 *                 like to use in conjunction with the new convection
 *                 variable type
 * \param type     The curve type associated with the curveID
 * \param name     The name to be associated with the new variable type
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa changeConvectionVariableType(), convectionVariableType(), numberOfConvectionVariableTypes()
 */
// NOTE: Passing string by value to avoid a swig/python memory leak.  If/when
//       the swig bug is fixed, this can be changed back to passing by reference.
inline TDF::TdfStatus TdfIO::addConvectionVariableType( int curveID,
                                                        TdfCurveType type,
                                                        const std::string name )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_addConvectionVariableType( vData, curveID, type, name.c_str() ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeConvectionVariableType
 */
/*!
 * \brief  Changes an existing convection variable type in the TdfIO class.
 *
 * \param index    Index of the convection record to change
 * \param curveID  The curve ID associated with the curve you would
 *                 like to use in conjunction with the updated convection
 *                 variable type
 * \param type     The curve type associated with the curveID
 * \param name     The name to be associated with the updated variable type
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addConvectionVariableType(), convectionVariableType(), numberOfConvectionVariableTypes()
 */
// NOTE: Passing string by value to avoid a swig/python memory leak.  If/when
//       the swig bug is fixed, this can be changed back to passing by reference.
inline TDF::TdfStatus TdfIO::changeConvectionVariableType( int index,
                                                           int curveID,
                                                           TdfCurveType type,
                                                           const std::string name )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_changeConvectionVariableType( vData, index, curveID, type, name.c_str() ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::convectionVariableType
 */
/*!
 * \brief  returns an existing convection variable type in the TdfIO class.
 *
 * \param index    The index of the convection variable type you
 *                 want to be returned
 * \if CppDoc
 *   \param curveID  Return value. The curve ID associated with the curve being used
 *                   by the desired variable type
 *   \param type     Return value. The curve type associated with the curveID
 *   \param name     Return value. The name associated with the variable type
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [curveID, type, name]
 *            - curveID: The curve ID associated with the curve being used
 *                       the desired variable type
 *            - type:    The curve type associated with the curveID
 *            - name:    The name associated with the variable type
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa addConvectionVariableType(), changeConvectionVariableType(),
 * numberOfConvectionVariableTypes()
 */
inline TDF::TdfStatus TdfIO::convectionVariableType( int index,
                                                     int& curveID,
                                                     TdfCurveType& type,
                                                     std::string& name )
{
  char cName[TDF::MaxStringLength + 1];
  TDF::TdfStatus status = static_cast<TDF::TdfStatus>(
    TdfIO_convectionVariableType( vData, index, curveID, type, cName ) );
  name = cName;
  return status;
}

/*----------------------------------------------------------------------
 *  TdfIO::clearAllConvectionVariableTypes
 */
/*!
 * \brief  Removes all of the convection variable types from the TdfIO object
 *
 * \sa numberOfConvectionVariableTypes()
 */
inline void TdfIO::clearAllConvectionVariableTypes()
{
  TdfIO_clearAllConvectionVariableTypes( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfConvectionVariableTypes
 */
/*!
 * \brief  Returns the number of convection variable types
 *
 * \sa addConvectionVariableType(), changeConvectionVariableType(), convectionVariableType()
 */
inline int TdfIO::numberOfConvectionVariableTypes()
{
  return static_cast<TDF::TdfStatus>( TdfIO_numberOfConvectionVariableTypes( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::clearAllConvectionRecords
 */
/*!
 * \brief  Removes all convection records from the TdfIO object
 *
 */
inline void TdfIO::clearAllConvectionRecords()
{
  TdfIO_clearAllConvectionRecords( vData );
}

/*!
 * \brief  Returns the number of convection records in the TdfIO object
 *
 * \sa validConvectionRecordIndex(), convectionRecordIndex()
 */
inline int TdfIO::numberOfConvectionRecords()
{
  return TdfIO_numberOfConvectionRecords( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::validConvectionRecordIndex
 */
/*!
 * \brief  Returns whether or not the specified convection record is valid
 *
 *
 * \param index  A convection record index
 *
 * \return  Returns true if the given index has a corresponding convection
 *          record, otherwise returns false.
 *
 * \sa numberOfConvectionRecords(), convectionRecordIndex()
 */
inline bool TdfIO::validConvectionRecordIndex( int index )
{
  return TaiIntToBool( TdfIO_validConvectionRecordIndex( vData, index ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::convectionRecordIndex
 */
/*!
 * \brief  Returns the index of a convection record at a specified time
 *
 * \param time  The time at which an index is sought
 *
 * \note
 *   More than one convection record may be defined at a given time.
 *   This function returns the first occurence of the data.
 *
 * \return  Returns the index corresponding to the time specified as
 *          as an argument. A value of -1 indicates no record exists
 *          at the specified time.
 *
 * \sa numberOfConvectionRecords(), validConvectionRecordIndex()
 */
inline int TdfIO::convectionRecordIndex( double time )
{
  return TdfIO_convectionRecordIndex( vData, time );
}

/*----------------------------------------------------------------------
 *  TdfIO::convectionRecordIndex
 */
/*!
 * \brief  Returns the index of a convection record at a specified time
 *
 * \param vals  The values at which an index is sought
 *
 * \note
 *   More than one convection record may be defined at a given point in
 *   parameter space. This function returns the first occurence of the data.
 *
 * \return  Returns the index corresponding to the point specified as
 *          as an argument. A value of -1 indicates no record exists
 *          at the specified time.
 *
 * \sa numberOfConvectionRecords(), validConvectionRecordIndex()
 */
inline int TdfIO::convectionRecordIndex( const std::vector<double>& vals )
{
  return TdfIO_convectionRecordIndexMulti( vData, &vals[0], (int)vals.size() );
}

/*----------------------------------------------------------------------
 *  TdfIO::setImportedHCoefficientScaling(TdfImportedConvectionInputType inputType,
 *                                        const TdfProperty &property)
 */
/*!
 * \brief  Sets the scaling factor to be used with h-coefficients specified
 *         in imported convection data.
 *
 * \param inputType Input type to set. Valid input types are TDF::TimeInput
 *                  and TDF::SpeedInput.
 * \param property  Property to use for the scaling factor.
 *                  Valid data types are TDF::ValueTypeData and TDF::CurveTypeData.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa importedHCoefficientScaling(),
 *     setImportedFluidTemperatureScaling(),
 *     importedFluidTemperatureScaling()
 */
inline TDF::TdfStatus TdfIO::setImportedHCoefficientScaling(
  TdfImportedConvectionInputType inputType,
  const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_setImportedHCoefficientScaling( vData, inputType, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::importedHCoefficientScaling(TdfImportedConvectionInputType inputType
 *                                     TdfProperty &property)
 */
/*!
 * \brief  Retrieves the scaling factor applied to h-coefficients that
 *         have been specified in imported convection data.
 *
 * \param inputType Input type to return the h-coefficient scaling factor for.
 *                  Valid input types are TDF::TimeInput and TDF::SpeedInput.
 * \if CppDoc
 *   \param property  Return value. The h-coefficient scaling factor.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the h-coefficient scaling factor.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setImportedHCoefficientScaling(),
 *     importedFluidTemperatureScaling(),
 *     setImportedFluidTemperatureScaling()
 */
inline TDF::TdfStatus TdfIO::importedHCoefficientScaling( TdfImportedConvectionInputType inputType,
                                                          TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_importedHCoefficientScaling( vData, inputType, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setImportedFluidTemperatureScaling(TdfImportedConvectionInputType inputType,
 *                                            const TdfProperty &property)
 */
/*!
 * \brief  Sets the scaling factor to be used with fluid temperatures specified
 *         in imported convection data. The scaling factor's reference point
 *         can be set using setImportedConvectionScalingReference().
 *
 * \param inputType Input type to set. Valid input types are TDF::TimeInput
 *                  and TDF::SpeedInput.
 * \param property  Property to use for the scaling factor. Valid data types
 *                  are TDF::ValueTypeData and TDF::CurveTypeData.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa importedFluidTemperatureScaling(),
 *     setImportedHCoefficientScaling(),
 *     importedHCoefficientScaling(),
 *     setImportedConvectionScalingReference(),
 *     importedConvectionScalingReference()
 */
inline TDF::TdfStatus TdfIO::setImportedFluidTemperatureScaling(
  TdfImportedConvectionInputType inputType,
  const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_setImportedFluidTemperatureScaling( vData, inputType, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::importedFluidTemperatureScaling(TdfImportedConvectionInputType inputType
 *                                         TdfProperty &property)
 */
/*!
 * \brief  Retrieves the scaling factor applied to fluid temperatures that have
 *         been specified in imported convection data. The scaling factor's
 *         reference point can be retrieved using importedConvectionScalingReference().
 *
 * \param inputType Input type to return the fluid temperature scaling
 *                  factor for. Valid input types are TDF::TimeInput and
 *                  TDF::SpeedInput
 * \if CppDoc
 *   \param property  Return value. The fluid temperature scaling factor.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the fluid temperature scaling factor.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setImportedFluidTemperatureScaling(),
 *     importedHCoefficientScaling(),
 *     setImportedHCoefficientScaling(),
 *     setImportedConvectionScalingReference(),
 *     importedConvectionScalingReference()
 */
inline TDF::TdfStatus TdfIO::importedFluidTemperatureScaling(
  TdfImportedConvectionInputType inputType,
  TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_importedFluidTemperatureScaling( vData, inputType, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::setImportedConvectionScalingReference(double scalingReference)
 */
/*!
 * \brief  Sets the temperature scaling reference value that is used when
 *         scaling imported convection values.
 *
 *   The Temperature Scaling Reference value is the base point about which the
 *   fluid temperatures will be linearly scaled.  The difference between each
 *   fluid temperature and the reference point (positive or negative) will be
 *   multiplied by the scaling factor applied and added to the reference point
 *   to calculate the scaled fluid temperature.
 *
 * \param scalingReference  The reference value to set in Kelvin.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa importedConvectionScalingReference()
 */
inline TDF::TdfStatus TdfIO::setImportedConvectionScalingReference( double scalingReference )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_setImportedConvectionScalingReference( vData, scalingReference ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::importedConvectionScalingReference(double &scalingReference)
 */
/*!
 * \brief  Retrieves the temperature scaling reference value that is used when
 *         scaling imported convection values.
 *
 *   The Temperature Scaling Reference value is the base point about which the
 *   fluid temperatures will be linearly scaled.  The difference between each
 *   fluid temperature and the reference point (positive or negative) will be
 *   multiplied by the scaling factor applied and added to the reference point
 *   to calculate the scaled fluid temperature.
 *
 * \if CppDoc
 *   \param scalingReference  Return value. Reference value in Kelvin
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the reference value in Kelvin.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setImportedConvectionScalingReference()
 */
inline TDF::TdfStatus TdfIO::importedConvectionScalingReference( double& scalingReference )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_importedConvectionScalingReference( vData, &scalingReference ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::textureMaterial
 */
/*!
 * \brief  Retrieves the specified texture material data
 *
 *  The retrieved data is copied into the specified TdfTextureMaterial
 *  class.
 *
 * \param textureMaterialID   1 indexed ID of the texture material.
 * \if CppDoc
 *   \param mtl               The object to fill with texture material
 *                            data (output parameter).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfTextureMaterial containing the indicated texture
 *            material data
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa validTextureMaterialID(), textureMaterialID()
 */
inline TDF::TdfStatus TdfIO::textureMaterial( int textureMaterialID, TdfTextureMaterial& mtl ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_textureMaterial( vData, textureMaterialID, mtl.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::changeTextureMaterial
 */
/*!
 * \brief  Replaces the texture material data for the given ID
 *
 *  The replaced data is copied into the specified TdfTextureMaterial
 *  object.
 *
 * \param textureMaterialID   1 indexed ID of the texture material.
 * \param mtl                 The object to replace the current texture
 *                            material data with.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa validTextureMaterialID(), textureMaterialID()
 */
inline TDF::TdfStatus TdfIO::changeTextureMaterial( int textureMaterialID,
                                                    const TdfTextureMaterial& mtl )
{
  return static_cast<TDF::TdfStatus>(
    TdfIO_changeTextureMaterial( vData, textureMaterialID, mtl.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfIO::numberOfTextureMaterials
 */
/*!
 * \brief  Returns the number of texture materials in the TdfIO object
 *
 * \sa validTextureMaterialID(), textureMaterialID()
 */
inline int TdfIO::numberOfTextureMaterials() const
{
  return TdfIO_numberOfTextureMaterials( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::textureMaterialID
 */
/*!
 * \brief  Returns the unique ID of a texture material object based on
 *         an index. The index is the 0 indexed index into the internal
 *         list of texture materials.
 *
 * \param textureMaterialIndex  The index for the desired texture
 *
 * \return  Returns the ID corresponding to the index specified as
 *          an argument. A value of -1 indicates no texture material exists
 *          for the specified index.
 *
 * \sa numberOfTextureMaterials(), validTextureMaterialID()
 */
inline int TdfIO::textureMaterialID( int textureMaterialIndex ) const
{
  return TdfIO_textureMaterialID( vData, textureMaterialIndex );
}

/*----------------------------------------------------------------------
 *  TdfIO::validTextureMaterialID
 */
/*!
 * \brief  Returns whether or not the specified texture material is valid
 *
 *
 * \param textureMaterialID  The 1 indexed ID of the texture material
 *
 * \return  Returns true if the given ID has a corresponding texture
 *          material, otherwise returns false.
 *
 * \sa numberOfTextureMaterials(), textureMaterialID()
 */
inline bool TdfIO::validTextureMaterialID( int textureMaterialID ) const
{
  return TaiIntToBool( TdfIO_validTextureMaterialID( vData, textureMaterialID ) );
}


/*----------------------------------------------------------------------
 *  TdfIO::apparentArea
 */
/*!
 * \brief  Computes the apparent area of the specified element
 *
 * \warning  This function is being deprecated!
 *           Use calculateApparentArea() instead
 *
 *  This function is still available so that existing code is not
 *  broken by the new library.  This function is equivalent to the
 *  TdfIO::calculateApparentArea() function with the accuracy set to
 *  the fastest setting.  New code should call the new function.  See
 *  the documentation for calculateApparentArea() for more information.
 *
 *  Note that the calculated apparent area values will not include
 *  solar transparency effects.
 *
 *
 * \param elementID   ID number for the element (must be >= 0)
 * \param azimuth     Azimuth of the sun.
 *                    (degrees - measured clockwise from North)
 * \param zenith      Zenith angle of the sun.
 *                    (degrees - measured from vertical)
 * \param heading     The heading of the object.
 *                    (degrees - measured clockwise from North)
 * \param face   If face is TDF::Front, the apparent area of the front
 *               side of the element will be returned.  If face
 *               is TDF::Back, the apparent area of the back side of the
 *               element will be returned (TDF::Back is only applicable with
 *               two sided elements).
 *
 * \return  Returns the apparent area, in m^2
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa  calculateApparentArea()
 */
inline float TdfIO::apparentArea( int elementID,
                                  float azimuth,
                                  float zenith,
                                  float heading,
                                  TdfFace face )
{
  return TdfIO_apparentArea( vData, elementID, azimuth, zenith, heading, face );
}

inline TdfIoData* TdfIO::internalData() const
{
  return TdfIO_internalData( vData );
}

/*----------------------------------------------------------------------
 *  TdfIO::apparentArea
 */
/*!
 * \brief  Private function that computes apparent area
 *
 *  All functions that compute apparent areas call this function.
 *
 * \param elemID      ID number for the element (must be >= 0)
 * \param azimuth     Azimuth of the sun.
 *                    (degrees - measured clockwise from North)
 * \param zenith      Zenith angle of the sun.
 *                    (degrees - measured from vertical)
 * \param heading     The heading of the object.
 *                    (degrees - measured clockwise from North)
 * \param face        If face is TDF::Front, the apparent area of the front
 *                    side of the element will be returned.  If face
 *                    is TDF::Back, the apparent area of the back side of the
 *                    element will be returned (TDF::Back is only applicable
 *                    with two sided elements).
 * \param accuracy    The desired accuracy setting.  This parameter defaults
 *                    to using the setting in the TdfSolutionParameter data.
 * \param fnName      Name of calling function.  Displayed in error
 *                    messages.
 *
 * \return Returns the apparent area in m^2.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa  calculateApparentArea(), calculateWakeApparentArea()
 */
inline float TdfIO::apparentArea( int elemID,
                                  float azimuth,
                                  float zenith,
                                  float heading,
                                  TDF::TdfFace face,
                                  TDF::TdfAccuracy accuracy,
                                  const char* fnName )
{
  return TdfIO_apparentArea1( vData, elemID, azimuth, zenith, heading, face, accuracy, fnName );
}

/*----------------------------------------------------------------------
 *  TdfIO::apparentAreaSubdivisions
 */
/*!
 * \brief  Private function that determines apparent area subdivisions
 *
 * \param accuracy    The desired accuracy setting.
 * \param fnName      Name of calling function.  Displayed in error
 *                    messages.
 * \param nSubdiv     Return value. The number of subdivisions for the given
 *                    accuracy.
 * \param subdiv      Return value. Whether or not subdivisions are used.
 *
 * \warning This function may print error messages to stderr.
 *
 * \sa apparentArea()
 */
inline void TdfIO::apparentAreaSubdivisions( TDF::TdfAccuracy accuracy,
                                             const char* fnName,
                                             int& nSubdiv,
                                             bool& subdiv )
{
  int doSubdiv = TaiBoolToInt( false );
  TdfIO_apparentAreaSubdivisions( vData, accuracy, fnName, &nSubdiv, &doSubdiv );
  subdiv = TaiIntToBool( doSubdiv );
}

inline TdfIO::TdfIO( TAI_INTERNAL_SKIP )
{
  vData = 0;
  // avoid duplicate construction of base class for child class constructors
}

inline void TdfIO::setInternalPointer( void* src )
{
  vData = reinterpret_cast<TdfIOPrivate*>( src );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDFIO_H */
/** @} */  // end of mainentrygroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

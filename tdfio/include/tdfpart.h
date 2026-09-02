/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfpart.h
 *  \brief Definition of TdfPart class.
 *
 *  This file contains the definition of the TdfPart class, which
 *  is a data class provided for setting/retrieving part data to/from
 *  the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_PART_H
#  define TAI_TDF_PART_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"

#  include "tdfadveclink.h"
#  include "tdfcoordinatesystem.h"
#  include "tdfenginepart.h"
#  include "tdfexhaustpart.h"
#  include "tdflibconvec.h"
#  include "tdfpart-wrapper.h"
#  include "tdfproperty.h"
#  include "tdfsolarspectrum.h"
#  include "tdfstream.h"
#  include "tdfterrainbase.h"
#  include "tdfwaterwash.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfPartInternal;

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

/*!
 * \class TdfPart
 * \brief Data class for part data
 *
 *  This class contains all the information needed for adding,
 *  retrieving, or changing part data in the Tdf file.
 *
 * \sa TdfAdvectionLink, TdfLibraryConvection
 */
class TdfPart : public TDF
{
public:
  TdfPart();
  TdfPart( const TdfPart& src );
  ~TdfPart();
  TdfPart& operator=( const TdfPart& src );

  enum TdfPartType {
    Standard,
    HighK,
    MultiLayer,
    MultiLayerSoil,
    Terrain,
    Fluid,
    StandardAssigned,
    Interpolated,
    Engine,
    FluidStream,
    SolarLamp,
    ExhaustStream,
    Physiology,
    NPartTypes
  };
  enum TdfConvectionType {
    NoConvection,
    HandTfilm,
    Wind,
    Library,
    Stream,
    CoSimulation,
    NConvectionTypes
  };
  enum TdfMidLayerType { Solid, Air, Vacuum, Transparent, Soil, NMidLayerTypes };
  enum TdfRadialGeomType { Planar, Cylindrical, Spherical, NRadialTypes };

  TdfStatus setName( const char* name );
  TdfStatus setType( TdfPartType type );

  TdfStatus setNumberOfLayers( int nLayer );
  TdfStatus insertLayer( int newLayerIdx );
  TdfStatus duplicateLayer( int newLayerIdx, int sourceLayerIdx );
  TdfStatus copyLayer( int destinationLayerIdx, int sourceLayerIdx );
  TdfStatus copyLayer( int destinationLayerIdx, const TdfPart& otherPart, int sourceLayerIdx );
  TdfStatus removeLayer( int layerIdx );

  TdfStatus setRadialGeomType( TdfRadialGeomType type );
  TdfStatus setOuterRadius( float radius );
  TdfStatus setSolidCenter( bool isSolid );

  TdfStatus setMaterialNonlayer( int materialID, TdfDataLocation dataLoc = UserDefined );
  TdfStatus setMaterial( int materialID, TdfDataLocation dataLoc = UserDefined );
  TdfStatus setMaterialLayer( int materialID, int layerIdx, TdfDataLocation dataLoc = UserDefined );
  TdfStatus setMaterial( int materialID, int layerIdx, TdfDataLocation dataLoc = UserDefined );
  TdfStatus setMaterialPrincipalDirection( float direction );
  TdfStatus setMaterialRelativeOffset( float offset );
  TdfStatus setMaterialRelativeOffset( float offset, int layerIdx );
  TdfStatus setThickness( float thick );
  TdfStatus setThickness( float thick, int layerIdx );
  TdfStatus setTransparent( bool transparent );
  TdfStatus setSurfaceCondition( int surfCondID, TdfFace face = Front );
  TdfStatus setMiddleLayerSurfaceCondition( int surfCondID, int layerIdx, TDF::TdfFace face );
  TdfStatus setPaint( int paintID, TdfFace face = Front );
  TdfStatus setSurfacePrincipalDirection( float direction, TdfFace face = Front );
  TdfStatus setTextureMap( TdfFace face = Front );

  TdfStatus setGeometrylessVolume( float volume );
  TdfStatus setGeometrylessMass( float mass );
  TdfStatus setGeometrylessArea( float area );

  TdfStatus setPatchParameters( bool usesPatchGenerator,
                                int elementsPerPatch,
                                float devAngle,
                                float aspectRatio );

  TdfStatus setLayerType( TdfMidLayerType layerType, int layerIdx );
  TdfStatus setMiddleLayerType( TdfMidLayerType layerType, int layerIdx );
  TdfStatus setUseMiddleLayerFillerMaterial( bool useFillerMatl, int layerIdx );
  TdfStatus setPercentContactArea( float percent, int layerIdx );

  TdfStatus setIncomingTotalSolar( const TdfProperty& property, TdfFace face = Front );
  TdfStatus setMeanRadiantTemperature( const TdfProperty& property, TdfFace face = Front );

  TdfStatus setAssignedTemperature( const TdfProperty& property, TdfFace face = Front );

  TdfStatus setInitialTemperature( bool bypassSS, float temperature, TdfFace face = Front );

  TdfStatus setMiddleLayerInitialTemperature( float temperature, int layerIdx, TdfFace face );
  TdfStatus setImposedHeat( const TdfProperty& property, TdfFace face = Front );
  TdfStatus setMiddleLayerImposedHeat( const TdfProperty& property,
                                       int layerIdx,
                                       TDF::TdfFace face );

  TdfStatus setInternalImposedHeat( const TdfProperty& property );

  TdfStatus setMinimumDesignTemperature( const TdfProperty& property, int layerIdx = 0 );
  TdfStatus setMaximumDesignTemperature( const TdfProperty& property, int layerIdx = 0 );

  TdfStatus setLayerInitialWaterContent( float water, int layerIdx );
  TdfStatus setSoilRoughnessHeight( float height );
  TdfStatus setSoilMinimumPrecipitationForRunoff( float minPrecip );

  TdfStatus setConvectionType( TdfConvectionType convecType, TdfFace face = Front );

  TdfStatus setEvaporationEnabled( bool enabled, TdfFace face = Front );

  TdfStatus setRelativeHumidity( const TdfProperty& property, TdfFace face = Front );

  TdfStatus setHcoefficient( const TdfProperty& property, TdfFace face = Front );

  TdfStatus setFluidTemperature( const TdfProperty& property, TdfFace face = Front );

  TdfStatus setLibraryConvection( const TdfLibraryConvection& convec, TdfFace face = Front );

  TdfStatus setWindConvectionAreaMultiplier( float mult, TdfFace face = Front );

  TdfStatus enableBacksideRadiationExchange( bool enable );

  TdfStatus setTerrain( const TdfTerrainBase& terrainData );
  TdfStatus setEngine( const TdfEnginePart& engineData );
  TdfStatus setExhaustStream( const TdfExhaustStreamPart& exhaustStreamPartData );

  TdfStatus addInterpElement( int elementID, float temperature );
  TdfStatus addInterpElement( int elementID, int tempCurveID );
  TdfStatus clearInterpElements();

  TdfStatus addAdvectionLink( const TdfAdvectionLink& link );
  TdfStatus removeAdvectionLink( int idx );
  TdfStatus changeAdvectionLink( int idx, const TdfAdvectionLink& link );

  TdfStatus setWaterWashEnabled( bool enabled );
  TdfStatus setWaterWashData( const TdfWaterWash& waterWash );

  TdfStatus setStreamData( const TdfStream& stream );

  TdfStatus setFluidPositionDefined( bool defined );
  TdfStatus setFluidPosition( float x, float y, float z );

  TdfStatus setSolarLampRadiance( const TdfProperty& radiance );
  TdfStatus setSolarLampCoordinateSystem( const TdfCoordinateSystem& cs );
  TdfStatus setSolarLampSpectrum( const TdfSolarSpectrum& spectrum );

  TdfStatus setContactResistance( float contactResistance );

  const char* name() const;
  bool assigned() const;
  TdfPartType type() const;

  TdfStatus numberOfLayers( int& numberOfLayers ) const;
  bool isValidLayerIndex( int layerIdx ) const;

  TdfRadialGeomType radialGeomType() const;
  TdfStatus outerRadius( float& radius ) const;
  bool isSolidCenter() const;

  TdfStatus materialNonlayer( int& materialID, TdfDataLocation& dataLoc ) const;
  TdfStatus material( int& materialID, TdfDataLocation& dataLoc ) const;
  TdfStatus materialLayer( int& materialID, TdfDataLocation& dataLoc, int layerIdx ) const;
  TdfStatus material( int& materialID, TdfDataLocation& dataLoc, int layerIdx ) const;
  TdfStatus materialPrincipalDirection( float& direction ) const;
  TdfStatus materialRelativeOffset( float& offset ) const;
  TdfStatus materialRelativeOffset( float& offset, int layerIdx ) const;
  TdfStatus thickness( float& thick ) const;
  TdfStatus thickness( float& thick, int layerIdx ) const;
  TdfStatus isTransparent( bool& transparent ) const;

  bool paintUsed( TdfFace face = Front ) const;
  bool textureMapUsed( TdfFace face = Front ) const;
  TdfStatus surfaceCondition( int& surfCondID, TdfFace face = Front ) const;
  TdfStatus middleLayerSurfaceCondition( int& surfCondID, int layerIdx, TDF::TdfFace face ) const;
  TdfStatus paint( int& paintID, TdfFace face = Front ) const;
  TdfStatus surfacePrincipalDirection( float& direction, TdfFace face = Front ) const;

  bool geometrylessUsesMass() const;
  TdfStatus geometrylessVolume( float& volume ) const;
  TdfStatus geometrylessMass( float& mass ) const;
  TdfStatus geometrylessArea( float& area ) const;

  TdfStatus patchParameters( bool& usesPatchGenerator,
                             int& elementsPerPatch,
                             float& devangle,
                             float& aspectRatio ) const;

  TdfStatus layerType( TdfMidLayerType& layerType, int layerIdx ) const;
  TdfStatus middleLayerType( TdfMidLayerType& layerType, int layerIdx ) const;
  TdfStatus useMiddleLayerFillerMaterial( bool& useFillerMatl, int layerIdx ) const;
  TdfStatus percentContactArea( float& percent, int layerIdx ) const;

  TdfStatus incomingTotalSolar( TdfProperty& property, TdfFace face = Front ) const;
  TdfStatus meanRadiantTemperature( TdfProperty& property, TdfFace face = Front ) const;

  TdfStatus assignedTemperature( TdfProperty& property, TdfFace face = Front ) const;

  bool bypassSteadyState() const;
  TdfStatus initialTemperature( float& temperature, TdfFace face = Front ) const;
  TdfStatus middleLayerInitialTemperature( float& temperature, int layerIdx, TdfFace face ) const;

  TdfStatus layerInitialWaterContent( float& water, int layerIdx ) const;
  TdfStatus soilRoughnessHeight( float& height ) const;
  TdfStatus soilMinimumPrecipitationForRunoff( float& minPrecip ) const;

  TdfStatus imposedHeat( TdfProperty& property, TdfFace face = Front ) const;

  TdfStatus middleLayerImposedHeat( TdfProperty& property, int layerIdx, TDF::TdfFace face ) const;

  TdfStatus internalImposedHeat( TdfProperty& property ) const;

  TdfStatus minimumDesignTemperature( TdfProperty& property, int layerIdx ) const;
  TdfStatus maximumDesignTemperature( TdfProperty& property, int layerIdx ) const;

  TdfStatus convectionType( TdfConvectionType& convecType, TdfFace face = Front ) const;

  TdfStatus evaporationEnabled( bool& enabled, TdfFace face = Front ) const;

  TdfStatus relativeHumidity( TdfProperty& property, TdfFace face = Front ) const;

  TdfStatus hCoefficient( TdfProperty& property, TdfFace face = Front ) const;

  TdfStatus fluidTemperature( TdfProperty& property, TdfFace face = Front ) const;

  TdfStatus libraryConvection( TdfLibraryConvection& convec, TdfFace face = Front ) const;

  TdfStatus windConvectionAreaMultiplier( float& mult, TdfFace face = Front ) const;

  bool backsideRadiationExchangeEnabled() const;

  TdfStatus terrain( TdfTerrainBase& terrainData ) const;
  TdfStatus engine( TdfEnginePart& engineData ) const;
  TdfStatus exhaustStream( TdfExhaustStreamPart& exhaustStreamPartData ) const;

  int interpElementCount() const;
  int interpElementID( int idx ) const;
  bool validInterpElementID( int elementID ) const;
  bool interpTemperatureCurveUsed( int elementID ) const;
  TdfStatus interpElementTemperatureValue( int elementID, float& temp ) const;
  TdfStatus interpElementTemperatureCurve( int elementID, int& tempCurveID ) const;

  int advectionLinkCount() const;
  TdfStatus advectionLink( int idx, TdfAdvectionLink& link ) const;

  bool waterWashAvailable() const;
  bool waterWashEnabled() const;
  TdfStatus waterWashData( TdfWaterWash& waterWash ) const;

  TdfStatus streamData( TdfStream& stream ) const;

  bool fluidPositionDefined() const;
  TdfStatus fluidPosition( float& x, float& y, float& z ) const;

  TdfStatus solarLampRadiance( TdfProperty& radiance ) const;
  TdfStatus solarLampCoordinateSystem( TdfCoordinateSystem& cs ) const;
  TdfStatus solarLampSpectrum( TdfSolarSpectrum& spectrum ) const;

  TdfStatus contactResistance( float& contactResistance ) const;

  static TdfPartType typeFromDescription( const char* desc );
  static const char* typeDescription( TdfPartType partType );

  static TdfMidLayerType middleLayerTypeFromDescription( const char* desc );
  static const char* middleLayerTypeDescription( TdfMidLayerType layerType );

  static TdfConvectionType convectionTypeFromDescription( const char* desc );
  static const char* convectionTypeDescription( TdfConvectionType convecType );

  bool containsShellElements() const;
  bool containsVolumeElements() const;
  bool containsSurfaceElements() const;

private:
  friend class TdfIO;

  void setInternalData( const PartStruct& part,
                        const CombinedTerrainData& terrain,
                        const InterpPartData& interp,
                        const AdvectionData& advec,
                        const EnginePartData& engine,
                        const WaterWashData& waterWash,
                        const FluidStreamPartData& stream,
                        const FluidPartData& fluidPart,
                        const SolarLampPartData& solarLamp,
                        const ExhaustStreamPartData& exhaustStream );

  void internalData( PartStruct& part,
                     CombinedTerrainData& terrain,
                     InterpPartData& interp,
                     AdvectionData& advec,
                     EnginePartData& engine,
                     WaterWashData& waterWash,
                     FluidStreamPartData& stream,
                     FluidPartData& fluidPart,
                     SolarLampPartData& solarLamp,
                     ExhaustStreamPartData& exhaustStream ) const;

  bool terrainType() const;
  bool multiLayerType() const;
  bool multiLayerSoilType() const;
  bool isValidLayerIndex( int layerIdx,
                          const char* functionName,
                          bool forInsertedLayer = false ) const;
  bool isValidMiddleLayerIndex( int layerIdx, const char* functionName ) const;

private:
  TdfPartInternal* vData;
};

/*!
 *  \enum TdfPart::TdfPartType
 *
 *  Enumerated value for specifying the type of part
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::Standard
 *
 *  Standard part type.  This is a calculated type part, which can have
 *  radiation exchange disabled on the back side.
 *  If the part does not have any geometry assigned to it, this type is
 *  the same as the Lumped Capacitance type that is reported in the GUI.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::HighK
 *
 *  Highly Conductive part type.  This is a calculated type part.  It
 *  differs slightly from the Standard part type in that it handles highly
 *  conductive, thin materials.  If convergence problems are seen with the
 *  Standard part type, try using this part type.  If radiation exchange is
 *  disabled on the back side, this part type is exactly the same as the
 *  Standard.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::MultiLayer
 *
 *  Multi layer part type.  This is a calculated type part.  It allows the
 *  modeling of heat shield type items, which are comprised of three or more
 *  layers.  The internal (or middle) layers can be either solid, air, or
 *  a vacuum; however, the application does not support having adjacent
 *  air or vacuum layers.  Radiation exchange is always enabled on the
 *  back side of these parts.
 *
 *  This type replaces the original ThreeLayer type.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::MultiLayerSoil
 *
 *  Multi layer soil part type.  This is a calculated type part.  It allows
 *  the modeling of soil items, which are comprised of three or more layers.
 *  The internal (or middle) layers can be either soil or solid.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::Physiology
 *
 *  Physiology part type.  This is a calculated type part.  It allows the
 *  modeling of humans and their thermoregulatory system when used with the
 *  human thermal modeling extension.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::Terrain
 *
 *  Terrain part type.  This is a calculated type part.  It is provided for
 *  modeling meshed terrains, using the environmental model.  This part type
 *  cannot be used with the TdfEnvironment::BoundingBox environment, as it
 *  requires weather and solar data.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::Fluid
 *
 *  Fluid part type.  This is a calculated type part for modeling fluid
 *  in a system.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::StandardAssigned
 *
 *  Standard assigned part type.  This is an assigned type part.  Assigned
 *  type parts do not have their temperatures computed during the solution,
 *  it must be assigned beforehand.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::Interpolated
 *
 *  Interpolated part type.  This is an assigned type part.
 *  Interpolated type parts are provided for the case where thermocouple data
 *  is known about certain elements within the part.  This data can be assigned
 *  to those elements, and the temperature of the rest of the elements in the
 *  part are determined via an interpolation.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::Engine
 *
 *  Engine type part.  This is a calculated type part for modeling an
 *  engine in a vehicle.  It accounts for generated heat and fluid flows
 *  due to exhaust, cooling loops, etc.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::FluidStream
 *
 *  Fluid stream type part.  This is a calculated type part for modeling
 *  the thermal effects of internal flow (i.e. ducts, pipes).  It accounts
 *  for the advective heat transfer from the stream inlet to outlet, and
 *  the convective exchange with the stream boundaries.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::SolarLamp
 *
 *  Solar lamp type part.  This is an assigned type part for modeling solar
 *  lamps, such as for automotive solar test chambers.
 */
/*!
 *  \var TdfPart::TdfPartType TdfPart::ExhaustStream
 *
 *  Exhaust Stream type part.  This is a calculated type part for modeling
 *  exhaust systems.
 */

/*!
 *  \enum TdfPart::TdfConvectionType
 *
 *  Enumerated value use for specifying the type of convection
 */
/*!
 *  \var TdfPart::TdfConvectionType TdfPart::NoConvection
 *
 *   No convection boundary conditions are applied to the part
 */
/*!
 *  \var TdfPart::TdfConvectionType TdfPart::HandTfilm
 *
 *   An h coefficient and a fluid temperature must be specified for the part
 */
/*!
 *  \var TdfPart::TdfConvectionType TdfPart::Wind
 *
 *   Forced and natural convection are automatically computed.  This
 *   convection type cannot be used with the TdfEnvironment::BoundingBox
 *   environments.  It is only available for natural environments.
 */
/*!
 *  \var TdfPart::TdfConvectionType TdfPart::Library
 *
 *   A library of convection equations can be used to specify convection.
 *   See the documentation of TdfLibraryConvection for more information
 *   about the available settings.
 */
/*!
 *  \var TdfPart::TdfConvectionType TdfPart::Stream
 *
 *  Fluid temperature is calculated for a sequential group of fluid
 *  parts and transfers heat to the surrounding bounding geometry in
 *  contact with the fluid.  The h-coefficient can be a user defined
 *  value or calculated using the internal duct flow library with
 *  parameters derived directly from the bounding geometry.
 */
/*!
 *  \var TdfPart::TdfConvectionType TdfPart::CoSimulation
 *
 *  Convection is simulated by another tool and is thermally solved
 *  in tandem.
 */

/*!
 * \enum TdfPart::TdfMidLayerType
 *
 *  Enumerated type used to specify the configuration of the middle layer
 *  in TdfPart::MultiLayer, TdfPart::MultiLayerSoil, and TdfPart::Physiology
 *  parts.
 */
/*!
 * \var TdfPart::TdfMidLayerType  TdfPart::Solid
 *
 *  Used to indicate that the middle layer is a solid material.
 */
/*!
 * \var TdfPart::TdfMidLayerType  TdfPart::Air
 *
 *  Used to indicate that the middle layer is an air gap.
 */
/*!
 * \var TdfPart::TdfMidLayerType  TdfPart::Vacuum
 *
 *  Used to indicate that the middle layer is a vacuum gap.
 */
/*!
 * \var TdfPart::TdfMidLayerType  TdfPart::Transparent
 *
 *  Used to indicate that the middle layer is a transparent material.
 */
/*!
 * \var TdfPart::TdfMidLayerType  TdfPart::Soil
 *
 *  Used to indicate that the middle layer is a soil type layer.
 */

/*!
 * \enum TdfPart::TdfRadialGeomType
 *
 *  Enumerated type used to specify the type of geometry the part
 *  has for conduction.
 */
/*!
 * \var TdfPart::TdfRadialGeomType TdfPart::Planar
 *
 *  Used to indicate that the part is planar.
 */
/*!
 * \var TdfPart::TdfRadialGeomType TdfPart::Cylindrical
 *
 *  Used to indicate that the part is cylindrical.
 */
/*!
 * \var TdfPart::TdfRadialGeomType TdfPart::Spherical
 *
 *  Used to indicate that the part is spherical.
 */

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfPart::TdfPart
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs a default TdfPart, with default part
 *  parameter settings.
 *
 * \sa TdfPart(const TdfPart &)
 * \sa ~TdfPart()
 */
inline TdfPart::TdfPart()
{
  vData = TdfPart_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfPart::TdfPart
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa TdfPart()
 * \sa ~TdfPart()
 * \sa operator=()
 */
inline TdfPart::TdfPart( const TdfPart& src )
{
  vData = TdfPart_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfPart::TdfPart
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa TdfPart()
 * \sa TdfPart(const TdfPart &)
 */
inline TdfPart::~TdfPart()
{
  TdfPart_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfPart::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  This function overwrites the class member data with the data from
 *  the specified clas
 *
 * \param src  Instance of the class to copy from
 *
 * \return  Returns the dereferenced `this' pointer.
 *
 * \sa  TdfPart(const TdfPart &)
 */
inline TdfPart& TdfPart::operator=( const TdfPart& src )
{
  TdfPart_OperatorAssignment( vData, src.vData );
  return *this;
}


/*----------------------------------------------------------------------
 *  TdfPart::setName
 */
/*!
 * \brief  Sets the name of the part
 *
 * \param name  Name of the part to store.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  name()
 */
inline TDF::TdfStatus TdfPart::setName( const char* name )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setName( vData, name ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setType
 */
/*!
 * \brief  Sets the part type
 *
 *  The part type determines what properties must be set to describe the
 *  part.
 *
 * \param type  Part type to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  type(), assigned()
 */
inline TDF::TdfStatus TdfPart::setType( TdfPartType type )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setNumberOfLayers
 */
/*!
 * \brief  Sets the number of layers for the part
 *
 * This function is only applicable to parts of type TdfPart::MultiLayer,
 * TdfPart::MultiLayerSoil, and TdfPart::Physiology.
 *
 * \param nLayer  The number of layers to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  numberOfLayers()
 */
inline TDF::TdfStatus TdfPart::setNumberOfLayers( int nLayer )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setNumberOfLayers( vData, nLayer ) );
}

/*---------------------------------------------------------------------
 *       TdfPart::insertLayer()
 */
/*!
 * \brief   Inserts a layer in the part. The new layer has default properties
 *          for a new layer.
 *
 * \param newLayerIdx   The new index of the new layer in the part. This can
 *                      be defined as "0" to be at the front face or the
 *                      number of layers to be at the back face.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  duplicateLayer(),
 *      copyLayer(),
 *      removeLayer()
 */
inline TDF::TdfStatus TdfPart::insertLayer( int newLayerIdx )
{
  return static_cast<TDF::TdfStatus>( TdfPart_insertLayer( vData, newLayerIdx ) );
}


/*---------------------------------------------------------------------
 *       TdfPart::duplicateLayer()
 */
/*!
 * \brief   Duplicates a specific layer in the part to a new position.
 *
 * \param newLayerIdx    The new layer index for which to insert. Use "0"
 *                       to create the layer in the front position. Use the
 *                       number-of-layers to create the layer in the back
 *                       position.
 * \param sourceLayerIdx  A source layer index from which to copy data
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  insertLayer(),
 *      copyLayer(),
 *      removeLayer()
 */
inline TDF::TdfStatus TdfPart::duplicateLayer( int newLayerIdx, int sourceLayerIdx )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_duplicateLayer( vData, newLayerIdx, sourceLayerIdx ) );
}

/*---------------------------------------------------------------------
 *       TdfPart::copyLayer()
 */
/*!
 * \brief  Copies the data from one layer to another.
 *
 * \param destinationLayerIdx  The target layer index for which to copy
 * \param sourceLayerIdx       The source layer index from which to copy
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  insertLayer(),
 *      duplicateLayer(),
 *      removeLayer(),
 *      copyLayer(int, const TdfPart&, int)
 */
inline TDF::TdfStatus TdfPart::copyLayer( int destinationLayerIdx, int sourceLayerIdx )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_copyLayer( vData, destinationLayerIdx, sourceLayerIdx ) );
}

/*---------------------------------------------------------------------
 *       TdfPart::copyLayer()
 */
/*!
 * \brief  Copies the data from one layer of another part to another layer of
 *         this part.
 *
 * \param destinationLayerIdx  The target layer index for which to copy
 * \param otherPart            The source layer index from which to copy
 * \param sourceLayerIdx       The source layer index from which to copy
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  copyLayer(int, int)
 */
inline TDF::TdfStatus TdfPart::copyLayer( int destinationLayerIdx,
                                          const TdfPart& otherPart,
                                          int sourceLayerIdx )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_copyLayer1( vData, destinationLayerIdx, otherPart.vData, sourceLayerIdx ) );
}

/*---------------------------------------------------------------------
 *       TdfPart::removeLayer()
 */
/*!
 * \brief   removes a layer at a specific index
 *
 * \param layerIdx  The layer index for which to remove
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  insertLayer(),
 *      duplicateLayer(),
 *      copyLayer()
 */
inline TDF::TdfStatus TdfPart::removeLayer( int layerIdx )
{
  return static_cast<TDF::TdfStatus>( TdfPart_removeLayer( vData, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setRadialGeomType()
 */
/*!
 * \brief  Sets the geometry type (Planar, Cylindrical, or Spherical)
 *
 * \param type  The TdfRadialGeomType to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  radialGeomType()
 */
inline TDF::TdfStatus TdfPart::setRadialGeomType( TdfRadialGeomType type )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setRadialGeomType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setOuterRadius()
 */
/*!
 * \brief  Sets the outer radius of a radial part.
 *
 * \param radius  The outer radius to set in meters.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  outerRadius()
 */
inline TDF::TdfStatus TdfPart::setOuterRadius( float radius )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setOuterRadius( vData, radius ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setSolidCenter()
 */
/*!
 * \brief  Sets the flag indicating whether a part using radial conduction is
 *         solid.
 *
 * \param isSolid  True if the part is solid, false otherwise.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  isSolidCenter()
 */
inline TDF::TdfStatus TdfPart::setSolidCenter( bool isSolid )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setSolidCenter( vData, TaiBoolToInt( isSolid ) ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setMaterialNonlayer
 */
/*!
 * \brief  Sets the material
 *
 *  Sets the material for parts that are not TdfPart::MultiLayer,
 *  TdfPart::MultiLayerSoil, or TdfPart::Physiology parts.
 *  This function merely calls the setMaterialLayer()
 *  function with an argument of 0 for the layer index.
 *
 * \param materialID  Material ID for the material to assign to this part
 * \param dataLoc     Indicates whether the material data is user defined
 *                    or built in.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMaterialLayer(), materialNonlayer()
 */
inline TDF::TdfStatus TdfPart::setMaterialNonlayer( int materialID, TdfDataLocation dataLoc )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setMaterial( vData, materialID, dataLoc ) );
}
/*!
 * \deprecated  See TdfPart::setMaterialNonlayer()
 */
inline TDF::TdfStatus TdfPart::setMaterial( int materialID, TdfDataLocation dataLoc )
{
  return setMaterialNonlayer( materialID, dataLoc );
}

/*----------------------------------------------------------------------
 *  TdfPart::setMaterialLayer
 */
/*!
 * \brief  Sets the material for the part
 *
 *  Materials are used to specify the thermal properties of a part.
 *
 *  The material setting is ignored for parts of type
 *  TdfPart::StandardAssigned, TdfPart::Interpolated, or TdfPart::Terrain.
 *
 * \param materialID  Material ID for the material to assign to this part
 * \param layerIdx    Layer index, to indicate what part layer the material
 *                    is being assigned to.  This parameter is only needed
 *                    if the part type is TdfPart::MultiLayer,
 *                    TdfPart::MultiLayerSoil, or TdfPart::Physiology.  This
 *                    parameter must be greater than or equal to zero and less
 *                    than the number of layers set for this part.  Values
 *                    outside of this range will cause this function to fail
 * \param dataLoc     Indicates whether the material data is user defined
 *                    or built in.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  materialLayer(), setMaterialNonlayer(), setSurfaceCondition()
 */
inline TDF::TdfStatus TdfPart::setMaterialLayer( int materialID,
                                                 int layerIdx,
                                                 TdfDataLocation dataLoc )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setMaterial1( vData, materialID, layerIdx, dataLoc ) );
}
/*!
 * \deprecated  See TdfPart::setMaterialLayer()
 */
inline TDF::TdfStatus TdfPart::setMaterial( int materialID, int layerIdx, TdfDataLocation dataLoc )
{
  return setMaterialLayer( materialID, layerIdx, dataLoc );
}

/*----------------------------------------------------------------------
 *  TdfPart::setMaterialPrincipalDirection
 */
/*!
 * \fn     TDF::TdfStatus TdfPart::setMaterialPrincipalDirection(float)
 * \brief  Sets the material principal direction
 *
 *  Sets the material principal direction for the current part used for
 *  anisotropic materials. This angle is used to resolve all relative offsets
 *  for the current part.
 *
 * \param direction  New relative direction offset for the part (degrees)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  materialPrincipalDirection()
 */
inline TDF::TdfStatus TdfPart::setMaterialPrincipalDirection( float direction )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setMaterialPrincipalDirection( vData, direction ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setMaterialRelativeOffset
 */
/*!
 * \fn     TDF::TdfStatus TdfPart::setMaterialRelativeOffset(float)
 * \brief  Sets the material relative direction offset
 *
 *  Sets the material relative offset direction for parts that are not
 *  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology parts.
 *  This function merely calls the setMaterialRelativeOffset(float, int)
 *  function with an argument of 0 for the layer index.
 *
 * \param offset  New relative direction offset for the part (degrees)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMaterialRelativeOffset(float, int), materialRelativeOffset()
 */
inline TDF::TdfStatus TdfPart::setMaterialRelativeOffset( float offset )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setMaterialRelativeOffset( vData, offset ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setMaterialRelativeOffset
 */
/*!
 * \brief  Sets the material relative direction for the part
 *
 *  The relative direction is used to control how an anisotropic material is
 *  applied to the elements of the part.
 *
 *  The material relative direction setting is ignored for parts not using
 *  anisotropic materials.
 *
 * \param offset      New relative direction for the part (degrees)
 * \param layerIdx    Layer index, to indicate what part layer the relative
 *                    direction is being assigned to.  This parameter is only
 *                    needed if the part type is TdfPart::MultiLayer,
 *                    TdfPart::MultiLayerSoil, or TdfPart::Physiology.  This
 *                    parameter must be greater than or equal to zero and less
 *                    than the number of layers set for this part.  Values
 *                    outside of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  materialRelativeOffset(), setMaterialRelativeOffset(float),
 *      setSurfaceCondition()
 */
inline TDF::TdfStatus TdfPart::setMaterialRelativeOffset( float offset, int layerIdx )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setMaterialRelativeOffset1( vData, offset, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setThickness
 */
/*!
 * \fn     TDF::TdfStatus TdfPart::setThickness(float)
 * \brief  Sets the thickness for the part
 *
 *  Sets the thickness for parts that are not TdfPart::MultiLayer,
 *  TdfPart::MultiLayerSoil, or TdfPart::Physiology parts.
 *  This function merely calls the setThickness(float, int)
 *  function with an argument of 0 for the layer index.
 *
 *  Thicknesses are used to compute the thermal capacitance of a part.
 *  Thicknesses must be >= 0.
 *
 *  Setting the thickness for a TdfPart::Terrain type part has no effect.
 *
 * \param thick Thickness of the part, in meters
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setThickness(float, int), thickness()
 */
inline TDF::TdfStatus TdfPart::setThickness( float thick )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setThickness( vData, thick ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setThickness
 */
/*!
 * \brief  Sets the thickness for a layer in a part
 *
 *  Thicknesses are used to compute the thermal capacitance of a part.
 *  Thicknesses must be >= 0.
 *
 *  Setting the thickness for a TdfPart::Terrain type part has no effect.
 *
 * \param thick       Thickness of the part, in meters
 * \param layerIdx    Layer index, to indicate what part layer the thickness
 *                    is being assigned to.  This parameter is only needed
 *                    if the part type is TdfPart::MultiLayer,
 *                    TdfPart::MultiLayerSoil, or TdfPart::Physiology.
 *                    This parameter must be greater than zero and less than
 *                    the number of layers set for this part.  Values outside
 *                    of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  thickness()
 */
inline TDF::TdfStatus TdfPart::setThickness( float thick, int layerIdx )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setThickness1( vData, thick, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setTransparent
 */
/*!
 * \brief  Sets the transparent state for the part
 *
 *  Setting the transparent state for a TdfPart::Terrain type part has no effect.
 *
 *  Setting this state for a TdfPart::MultiLayer type part would require also use of
 *  \ref TdfPart::setMiddleLayerType() to set transparent layers and \ref setMaterial()
 *  to set transparent materials.
 *
 * \param transparent  Transparent state for the part
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTransparent(float, int), isTransparent()
 */
inline TDF::TdfStatus TdfPart::setTransparent( bool transparent )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setTransparent( vData, TaiBoolToInt( transparent ) ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setSurfaceCondition
 */
/*!
 * \brief  Sets the surface condition of the part face
 *
 *  The surface condition is used to specify the emissivity and solar
 *  absorptivity of the part.
 *  Surface conditions, paints, and textures are mutually exclusive.  If a paint
 *  or texture has already been specified for this part, setting the surface
 *  condition will clear the use of other settings.
 *
 * \warning
 *  Terrain type parts must have their paints set through the
 *  TdfTerrain::setPaint() function.  Setting the paint here will have
 *  no effect on TdfPart::Terrain type parts.
 *
 * \param surfCondID  Surface condition to assign to the part.
 * \param face        Part face to assign the surface condition to.  If
 *                    face is TDF::Front, the surface condition will be
 *                    assigned to the front side of the part.  If face
 *                    is TDF::Back, the surface condition will be assigned to
 *                    the back side.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  surfaceCondition(), setPaint(), setMaterialNonlayer()
 */
inline TDF::TdfStatus TdfPart::setSurfaceCondition( int surfCondID, TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setSurfaceCondition( vData, surfCondID, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setMiddleLayerSurfaceCondition
 */
/*!
 * \brief  Sets the surface condition on the inside of the front or inside
 *         back of multi layer part's internal layer
 *
 *  The surface condition on an adjacent layer to the specified layer
 *  of type TdfPart::Air or TdfPart::Vacuum needs to be set, as radiation
 *  exchange between layers is computed for for these types of layers.
 *
 *  The 'Front' face is the interface between the specified layer and the
 *  previous layer.
 *  The 'Back' face is the interface between the spcified layer and the
 *  next layer.
 *
 *  This parameter will not have any effect if the current part type is not
 *  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology.
 *
 * \param surfCondID  Surface condition to assign to the part.
 * \param layerIdx    Layer index, to indicate what part layer the surface
 *                    condition is being assigned to.  This
 *                    parameter must be greater or equal to zero and less
 *                    than the number layers set for this part.  Specifying
 *                    a zero index and a back face is valid.  Similarly, an
 *                    index one less than the number of layers specified with
 *                    a front face is valid. Anything outside of this range
 *                    will cause this function to fail.
 * \param face        Layer face to set surface condition
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  middleLayerSurfaceCondition()
 */
inline TDF::TdfStatus TdfPart::setMiddleLayerSurfaceCondition( int surfCondID,
                                                               int layerIdx,
                                                               TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setMiddleLayerSurfaceCondition( vData, surfCondID, layerIdx, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setPaint
 */
/*!
 * \brief  Sets the paint that is used for this part
 *
 *  The paint is used to specify the emissivity and solar absorptivity
 *  of the part, as well as the spectral emissivity and reflectivity.
 *
 *  Surface conditions, paints, and textures are mutually exclusive.  If a
 *  surface condition or texture has already been specified for this part,
 *  setting the paint will clear the use of other settings.
 *
 * \warning
 *  Terrain type parts must have their paints set through the
 *  TdfTerrain::setPaint() function.  Setting the paint here will have
 *  no effect on TdfPart::Terrain type parts.
 *
 * \param paintID  Paint to assign to the part.
 * \param face     Part face to assign the paint to.  If face is TDF::Front,
 *                 the paint will be assigned to the front side of the
 *                 part.  If face is TDF::Back, the paint will be assigned
 *                 to the back side.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  paint(), setSurfaceCondition()
 */
inline TDF::TdfStatus TdfPart::setPaint( int paintID, TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setPaint( vData, paintID, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setSurfacePrincipalDirection
 */
/*!
 * \brief  Set the preferred direction for this part face.
 *
 *  Note: This is only useful if the model is set up with a user paint.
 *
 * \param direction  Preferred direction in degrees.
 * \param face       The part face from which retrieve preferred direction.
 *                   (TDF::Front or TDF::Back)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  surfacePrincipalDirection()
 */
inline TDF::TdfStatus TdfPart::setSurfacePrincipalDirection( float direction, TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setSurfacePrincipalDirection( vData, direction, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setTextureMap
 */
/*!
 * \brief  Set the texture map to be used on this part face.
 *
 *  Surface conditions, paints, and textures are mutually exclusive.  If a
 *  surface condition or paint has already been specified for this part,
 *  setting the paint will clear the use of other settings.
 *
 *  Textures are not supported on terrain parts.
 *
 * \param face  Part face to assign the paint to.  If face is TDF::Front,
 *              the paint will be assigned to the front side of the
 *              part.  If face is TDF::Back, the paint will be assigned
 *              to the back side.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  textureMapUsed(), setSurfaceCondition(), setPaint()
 */
inline TDF::TdfStatus TdfPart::setTextureMap( TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setTextureMap( vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setGeometrylessVolume
 */
/*!
 * \brief  Sets the volume for the part
 *
 *  The volume is used to compute the thermal capacitance of the part.
 *  The volume must be >= 0.
 *
 *  Volume and mass are mutually exclusive.  If volume is set, the mass
 *  is computed from the material properties.
 *
 *  This parameter is not used to describe parts unless they have their
 *  type set to TdfPart::Fluid or TdfPart::Standard.  All other part
 *  types, including geometry-bound parts, ignore this parameter.
 *
 * \param volume Volume of the fluid part, in m^3.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  geometrylessVolume(), setGeometrylessMass()
 */
inline TDF::TdfStatus TdfPart::setGeometrylessVolume( float volume )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setGeometrylessVolume( vData, volume ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setGeometrylessMass
 */
/*!
 * \brief  Sets the mass for a part
 *
 *  The mass is used to compute the thermal capacitance of the part.
 *  The mass must be >= 0.
 *
 *  Volume and mass are mutually exclusive.  If mass is set, the volume
 *  is ignored.
 *
 *  This parameter is not used to describe parts unless they have their
 *  type set to TdfPart::Fluid or TdfPart::Standard.  All other part
 *  types, including geometry-bound parts, ignore this parameter.
 *
 * \param mass  Mass of the fluid part, in kg.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  geometrylessMass(), geometrylessUsesMass()
 */
inline TDF::TdfStatus TdfPart::setGeometrylessMass( float mass )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setGeometrylessMass( vData, mass ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setGeometrylessArea
 */
/*!
 * \brief  Sets the area for a part
 *
 *  The area is used to compute the convection coefficient of a
 *  geometryless part. The area must be >= 0.
 *
 *  This parameter is not used to describe parts unless they have their
 *  type set to TdfPart::StandardAssigned.  All other part types,
 *  including geometry-bound parts, ignore this parameter.
 *
 * \param area  Area of the part, in m^2.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  geometrylessArea()
 */
inline TDF::TdfStatus TdfPart::setGeometrylessArea( float area )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setGeometrylessArea( vData, area ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setPatchParameters
 */
/*!
 * \brief  Sets the different patch parameters for an individual part
 *
 * These items only are useful if the model uses part level patching,
 * as per TdfPatchParam::setPatchMode(). The usesPatchGenerator on this
 * specific part must also be true.
 *
 * \param usesPatchGenerator Whether or not these parameters apply
 * \param aspectRatio        The aspect ratio specification for patching
 * \param devAngle           The deviation angle specification for patching
 * \param elementsPerPatch   The number of elements per patch specification
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa TdfPatchParam::setPatchMode(), patchParameters()
 */
inline TDF::TdfStatus TdfPart::setPatchParameters( bool usesPatchGenerator,
                                                   int elementsPerPatch,
                                                   float devAngle,
                                                   float aspectRatio )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setPatchParameters( vData,
                                TaiBoolToInt( usesPatchGenerator ),
                                elementsPerPatch,
                                devAngle,
                                aspectRatio ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setLayerType
 */
/*!
 * \brief  Sets the layer type of the specified layer
 *
 *  The layer type only applies to the TdfPart::MultiLayer,
 *  TDFPart::MultiLayerSoil, and TDFPart::Physiology part types.  This parameter
 *  will not have any effect if the current part type is of another type.
 *
 * \param layerType   Type of the layer in the multi layer part.
 * \param layerIdx    Layer index, to indicate what part layer the type
 *                    is being assigned to.  This parameter must be
 *                    greater than zero and less than the number of
 *                    layers set for this part.  Values outside
 *                    of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  layerType()
 */
inline TDF::TdfStatus TdfPart::setLayerType( TdfMidLayerType layerType, int layerIdx )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setLayerType( vData, layerType, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setMiddleLayerType
 */
/*!
 * \brief  Sets the layer type of the specified middle layer
 *
 *  The middle layer type only applies to the TdfPart::MultiLayer,
 *  TDFPart::MultiLayerSoil, and TDFPart::Physiology part types.  This parameter
 *  will not have any effect if the current part type is of another type.
 *
 * \param layerType   Type of the middle layer in the three layer part.
 * \param layerIdx    Layer index, to indicate what part layer the type
 *                    is being assigned to.  This parameter must be
 *                    greater than zero and less than the number of
 *                    layers set for this part.  Values outside
 *                    of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  middleLayerType()
 */
inline TDF::TdfStatus TdfPart::setMiddleLayerType( TdfMidLayerType layerType, int layerIdx )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setMiddleLayerType( vData, layerType, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setUseMiddleLayerFillerMaterial
 */
/*!
 * \brief  Sets the flag indicating whether a porous material is used
 *         to fill a middle (or internal) layer
 *
 *  The filler material is used for TdfPart::Air and TdfPart::Vacuum
 *  layers.
 *  A porous material can be inserted into the layer, such that it
 *  allows the convection/radiation to occur in those layer types,
 *  but also allows a path for conduction between the front and back
 *  layers.  The porous material should be specified via the
 *  setMaterialLayer() function, with the middle
 *  layer specified (layer 1).
 *
 *  If the part type is not TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or
 *  TdfPart::Physiology, and the middle layer type is not TdfPart::Air or
 *  TdfPart::Vacuum, this parameter is ignored.
 *
 * \param useFillerMatl  Flag indicating whether the porous material
 *                       should be used.
 * \param layerIdx       Layer index, to indicate what part layer the use middle
 *                       layer filler flag is being assigned to.  This parameter
 *                       must be greater than zero and less than the number of
 *                       layers set for this part.  Values outside
 *                       of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  useMiddleLayerFillerMaterial()
 */
inline TDF::TdfStatus TdfPart::setUseMiddleLayerFillerMaterial( bool useFillerMatl, int layerIdx )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setUseMiddleLayerFillerMaterial( vData, TaiBoolToInt( useFillerMatl ), layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setPercentContactArea
 */
/*!
 * \brief  Sets the percent contact area between the previous and next
 *         layers of a multi layer part.
 *
 *  The percent contact area is used for TdfPart::Air and TdfPart::Vacuum
 *  layers, to compute conduction between the previous and next layers for
 *  parts that have the previous and next layers touching each other.
 *
 *  The valid range of values for the percent contact area is [0.0 - 100.0].
 *  Attempting to set a value outside of this range will cause this function
 *  to fail.
 *
 * \param percent   The percent contact area to set for this part.
 * \param layerIdx  Layer index, to indicate what part layer percent
 *                  contact area is being assigned to.  This parameter
 *                  must be greater than zero and less than the number of
 *                  layers set for this part.  Values outside
 *                  of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  percentContactArea()
 */
inline TDF::TdfStatus TdfPart::setPercentContactArea( float percent, int layerIdx )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setPercentContactArea( vData, percent, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setIncomingTotalSolar
 */
/*!
 * \brief  Sets the total incoming solar loading on a part. If successful,
 *         setEnabled is set to true. False, otherwise.
 *
 * \param property  Property to use for the incoming total solar. Valid
 *                  data types are TDF::ValueTypeData, TDF::CurveTypeData,
 *                  TDF::UserRoutineTypeData, and TDF::CalculatedTypeData.
 * \param face      The part face that is being modified
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  incomingTotalSolar()
 */
inline TDF::TdfStatus TdfPart::setIncomingTotalSolar( const TdfProperty& property,
                                                      TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setIncomingTotalSolar( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setMeanRadiantTemperature
 */
/*!
 * \brief  Sets the mean radiant temperature on a part. If successful,
 *         setEnabled is set to true. False, otherwise.
 *
 * \param property  Property to use for the mean radiant temperature.
 *                  Valid data types are TDF::ValueTypeData,
 *                  TDF::CurveTypeData, TDF::UserRoutineTypeData,
 *                  and TDF::CalculatedTypeData.
 * \param face      The part face that is being modified
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  meanRadiantTemperature()
 */
inline TDF::TdfStatus TdfPart::setMeanRadiantTemperature( const TdfProperty& property,
                                                          TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setMeanRadiantTemperature( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setAssignedTemperature
 */
/*!
 * \brief  Sets the temperature of the assigned part
 *
 *  Assigned parts must have their temperature specified, as their
 *  temperatures do not vary during the thermal solution.
 *  Temperatures must be >= 0.
 *
 *  \param property  Property to use for the assigned temperature
 *  \param face      Face to get surface condition
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  assignedTemperature( TdfProperty )
 */
inline TDF::TdfStatus TdfPart::setAssignedTemperature( const TdfProperty& property,
                                                       TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setAssignedTemperature( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setInitialTemperature
 */
/*!
 * \brief  Sets the initial temperature of the calculated part
 *
 *  The initial temperature is the first guess temperature used for the
 *  part at the start of the solution.  It can also be used to bypass the
 *  steady state solution for the entire part.  Bypassing the steady state
 *  solution must be done for an entire part, it cannot be done separately
 *  for the front and back sides of the same part.
 *
 *  This parameter will be ignored if the current part type is
 *  TdfPart::StandardAssigned, TdfPart::Interpolated, or TdfPart::Terrain.
 *  This function will fail if the specified temperature is less than 0 Kelvin.
 *
 * \param bypassSS      Flag indicating whether the steady state solution
 *                      should be bypassed for this part.  If so, the
 *                      specified temperature will be used as the steady
 *                      state solution.
 * \param temperature   Initial (or bypass) temperature for the part, in
 *                      Kelvin.  This temperature must be greater than 0K.
 * \param face          Part face to assign the temperature to.  If face
 *                      is TDF::Front, the temperature will be assigned to
 *                      the front side of the part.  If face is TDF::Back,
 *                      the temperature will be assigned to the back side.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  initialTemperature()
 */
inline TDF::TdfStatus TdfPart::setInitialTemperature( bool bypassSS,
                                                      float temperature,
                                                      TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setInitialTemperature( vData, TaiBoolToInt( bypassSS ), temperature, face ) );
}

/*---------------------------------------------------------------------
 *       TdfPart::setMiddleLayerInitialTemperature()
 */
/*!
 * \brief  Sets the layer interface initial temperature
 *
 * The 'Front' face is the interface between the specified layer and the
 * previous layer. The 'Back' face is the interface between the specified
 * layer and the next layer.
 *
 * This parameter will not have any effect if the current part type is not
 * TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology.
 *
 * \param temperature Initial temperature for the part, expressed in Kelvin.
 *                    This temperature must be greater than 0K.
 * \param layerIdx  Layer index, to indicate what part layer initial
 *                  temperature is being assigned to.  This parameter
 *                  must be greater than zero and less than the number of
 *                  layers set for this part.  Values outside
 *                  of this range will cause this function to fail
 * \param face      Layer face to set the imposed heat on.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa middleLayerInitialTemperature()
 */
inline TDF::TdfStatus TdfPart::setMiddleLayerInitialTemperature( float temperature,
                                                                 int layerIdx,
                                                                 TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setMiddleLayerInitialTemperature( vData, temperature, layerIdx, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setImposedHeat
 */
/*!
 * \brief  Sets the imposed heat for the calculated part
 *
 *  Imposed heat sources are a method for adding heat sources to a model
 *  that cannot be added by other means.  The extra heat is added to the
 *  energy budget as an imposed heat.
 *
 *  This parameter is ignored if the current part type is
 *  TdfPart::StandardAssigned, TdfPart::Interpolated, or TdfPart::Terrain.
 *
 * \param property  Heat rate to impose on the part, in Watts
 * \param face      Part face to assign the heat rate to.  If face
 *                  is TDF::Front, the heat rate will be assigned to
 *                  the front side of the part.  If face is TDF::Back,
 *                  the heat rate will be assigned to the back side.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  imposedHeat()
 */
inline TDF::TdfStatus TdfPart::setImposedHeat( const TdfProperty& property, TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setImposedHeat( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setMiddleLayerImposedHeat
 */
/*!
 * \brief  Sets the imposed heat on the internal face of the specified layer.
 *
 *  The 'Front' face is the interface between the specified layer and the
 *  previous layer.
 *  The 'Back' face is the interface between the specified layer and the
 *  next layer.
 *
 *  This parameter will not have any effect if the current part type is not
 *  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology.

 * \param property    Imposed heat for this part
 * \param layerIdx    Layer index, to indicate what part layer the imposed
 *                    heat is being assigned to.  This parameter
 *                    must be greater or equal to zero and less than the
 *                    number layers set for this part.  Specifying a zero
 *                    index and a back face is valid, and is useful when
 *                    dealing with a two layer part.  Similarly, an index one
 *                    less than the number of layers specified with a front
 *                    face is valid. Anything outside of this range will cause
 *                    this function to fail.
 * \param face        Layer face to set the imposed heat on.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  middleLayerImposedHeat(), imposedHeat()
 */
inline TDF::TdfStatus TdfPart::setMiddleLayerImposedHeat( const TdfProperty& property,
                                                          int layerIdx,
                                                          TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setMiddleLayerImposedHeat( vData, property.vData, layerIdx, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setInternalImposedHeat
 */
/*!
 * \brief  Sets the internal imposed heat for the calculated solid part
 *
 *  Imposed heat sources are a method for adding heat sources to a model
 *  that cannot be added by other means.  The extra heat is added to the
 *  energy budget as an imposed heat.
 *
 *  This parameter is ignored if the current part type is
 *  TdfPart::StandardAssigned, TdfPart::Interpolated, or TdfPart::Terrain,
 *  or if the part does not contain solid volume elements.
 *
 * \param property  Heat rate to impose on the part, in Watts
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  internalImposedHeat()
 */
inline TDF::TdfStatus TdfPart::setInternalImposedHeat( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setInternalImposedHeat( vData, property.vData ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief  Sets the minimum design temperature for a part.
 *
 *  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, and TdfPart::Physiology part
 *  types have design temperatures set for each layer. The layerIdx parameter
 *  is used to specify the layer and must be greater than or equal to zero and
 *  less than the number of layers in the part. Other part types ignore the
 *  layerIdx parameter.
 *
 * \param property  Minimum design temperature.
 * \param layerIdx  Layer index, to indicate what part layer the minimum design
 *                  temperature is being set for.  This parameter is only needed
 *                  if the part type is TdfPart::MultiLayer,
 *                  TdfPart::MultiLayerSoil, or TdfPart::Physiology.  This
 *                  parameter must be greater than or equal to zero and less
 *                  than the number of layers set for this part.  Values
 *                  outside of this range will cause this function to fail.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa minimumDesignTemperature(),
 *     setMaximumDesignTemperature()
 */
inline TDF::TdfStatus TdfPart::setMinimumDesignTemperature( const TdfProperty& property,
                                                            int layerIdx )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setMinimumDesignTemperature( vData, property.vData, layerIdx ) );
}

/*----------------------------------------------------------------------*/
/*!
 * \brief  Sets the maximum design temperature for a part.
 *
 *  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, and TdfPart::Physiology part
 *  types have design temperatures set for each layer. The layerIdx parameter
 *  is used to specify the layer and must be greater than or equal to zero and
 *  less than the number of layers in the part. Other part types ignore the
 *  layerIdx.
 *
 * \param property  Maximum design temperature.
 * \param layerIdx  Layer index, to indicate what part layer the maximum design
 *                  temperature is being set for.  This parameter is only needed
 *                  if the part type is TdfPart::MultiLayer,
 *                  TdfPart::MultiLayerSoil, or TdfPart::Physiology.  This
 *                  parameter must be greater than or equal to zero and less
 *                  than the number of layers set for this part.  Values
 *                  outside of this range will cause this function to fail.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa maximumDesignTemperature(),
 *     setMinimumDesignTemperature()
 */
inline TDF::TdfStatus TdfPart::setMaximumDesignTemperature( const TdfProperty& property,
                                                            int layerIdx )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setMaximumDesignTemperature( vData, property.vData, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setLayerInitialWaterContent()
 */
/*!
 * \brief  Sets the layer water content on a specific layer
 *
 *  This function sets the water content for a specific layer of a multilayer
 *  soil part.
 *
 * \param water      Water content, expressed as a ratio
 * \param layerIdx   Layer index, to indicate what part layer the water
 *                   content is being assigned to.  This parameter
 *                   must be greater than zero and less than the number of
 *                   layers set for this part.  Values outside
 *                   of this range will cause this function to fail.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTopLayerWaterContent(float),
 *      waterContent(float &, int)
 */
inline TDF::TdfStatus TdfPart::setLayerInitialWaterContent( float water, int layerIdx )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setLayerInitialWaterContent( vData, water, layerIdx ) );
}

/*---------------------------------------------------------------------
 *       TdfPart::setSoilRoughnessHeight()
 */
/*!
 * \brief  Sets the soil momentum roughness height
 *
 *  Sets the momentum roughness height of a soil for a TdfPart::MultiLayerSoil
 *  part, specified in meters. The height must be >= 0.
 *
 *  This parameter is only used if the current part type is
 *  TdfPart::MultiLayerSoil.

 * \param height  The new height of the soil's momentum roughness
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  soilRoughnessHeight()
 */
inline TDF::TdfStatus TdfPart::setSoilRoughnessHeight( float height )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setSoilRoughnessHeight( vData, height ) );
}

/*---------------------------------------------------------------------
 *       TdfPart::setSoilMinimumPrecipitationForRunoff()
 */
/*!
 * \brief  Sets the soil's minimum precipitation for runoff
 *
 *  Sets the soil's minimum precipitation for runoff for a
 *  TdfPart::MultiLayerSoil part, specified in meters. The new value
 *  must be >= 0.
 *
 *  This parameter is only used if the current part type is
 *  TdfPart::MultiLayerSoil.
 *
 * \param minPrecip  The new minimum preciptiation for runoff
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  soilMinimumPrecipitationForRunoff()
 */
inline TDF::TdfStatus TdfPart::setSoilMinimumPrecipitationForRunoff( float minPrecip )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setSoilMinimumPrecipitationForRunoff( vData, minPrecip ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setConvectionType
 */
/*!
 * \brief  Sets the convection type for this part
 *
 * Note imported H and Tf should use HandTfilm here, as well as to make calls
 * to setFluidTemperature() and either setHcoefficient() or
 * TdfLibraryConvection::setFlowSpeed() with a TdfProperty
 * that is set to be imported.
 *
 *  The convection type is ignored if the part type is TdfPart::Terrain.
 *
 * \param convecType  Convection type to set for this part
 * \param face        Part face to set the convection type on.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  convectionType(),
 *      setHcoefficient(), setFluidTemperature(),
 *      setWindConvectionAreaMultiplier(),
 *      setLibraryConvection(),
 *      TdfLibraryConvection::setFlowSpeed()
 */
inline TDF::TdfStatus TdfPart::setConvectionType( TdfConvectionType convecType, TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setConvectionType( vData, convecType, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setEvaporationEnabled
 */
/*!
 * \brief  Sets the evaporation enabled flag for a part face
 *
 * \param enabled    Boolean value for evaporation flag
 * \param face       Part face to set the evaporation flag for
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  evaporationEnabled()
 */
inline TDF::TdfStatus TdfPart::setEvaporationEnabled( bool enabled, TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setEvaporationEnabled( vData, TaiBoolToInt( enabled ), face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setRelativeHumidity()
 */
/*!
 * \brief  Sets the relative humidity on a part face
 *
 *  This parameter is not used if the evaporation is not enabled for the part
 *  face.
 *
 * \param property  The property used for the relative humidity percentage.
 *                  If the TdfProperty::type() of the returned property is
 *                  TdfDataType::WeatherTypeData then the humidity will be
 *                  set from the data in the weather file.
 * \param face  Part face to set the relative humidity for.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  relativeHumidity()
 */
inline TDF::TdfStatus TdfPart::setRelativeHumidity( const TdfProperty& property, TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setRelativeHumidity( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setHcoefficient
 */
/*!
 * \brief  Sets the convective h coefficient for this part
 *
 *  This parameter is used only if the convection type has been set to
 *  TdfPart::HandTfilm or TdfPart::Stream.  It will also be ignored if
 *  the part type is TdfPart::Terrain.
 *
 * \param property  Value to set for the convection coefficient, in
 *                  W/m^2-K.  This value can be directly
 *                  specified, evaluated from a curve, user routine
 *                  or calculated from the internal duct flow library.
 *                  TDF::CalculatedTypeData is only valid for convection
 *                  type TdfPart::Stream.
 * \param face      Part face to set the convection coefficient on.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setHcoefficient(int, TdfFace), setConvectionType(),
 *      setFluidTemperature(), hCoefficient(TdfProperty, TdfFace)
 */
inline TDF::TdfStatus TdfPart::setHcoefficient( const TdfProperty& property, TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setHcoefficient( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setFluidTemperature
 */
/*!
 * \brief  Sets the fluid temperature that is used in conjunction with
 *         the convective h coefficient on this part
 *
 *  This parameter is used only if the convection type has been set to
 *  TdfPart::HandTfilm or TdfPart::Library.  It will be ignored if
 *  the part type is TdfPart::Terrain or if the convection type is set
 *  to Tdf::Stream.  The fluid temperature on faces with stream convection
 *  are programatically connnected to the stream they contain during
 *  solver setup.
 *
 *  This function will fail if the temperature is <= 0.0 Kelvin.
 *
 * \param property  Temperature of the fluid surrounding the part, in Kelvin
 * \param face      Part face to set the fluid temperature for
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  fluidTemperature(),
 *      setHcoefficient(),
 *      setConvectionType()
 */
inline TDF::TdfStatus TdfPart::setFluidTemperature( const TdfProperty& property, TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setFluidTemperature( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setLibraryConvection
 */
/*!
 * \brief  Sets the library convection parameters
 *
 *
 * \param convec  Library convection parameters to store
 * \param face    Part face to set the library convection onto.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setConvectionType(), libraryConvection()
 */
inline TDF::TdfStatus TdfPart::setLibraryConvection( const TdfLibraryConvection& convec,
                                                     TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setLibraryConvection( vData, convec.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setWindConvectionAreaMultiplier
 */
/*!
 * \brief  Sets an area multiplier as a way to tune the convective heat
 *         transfer for this part
 *
 *  The area multiplier allows the area of the part that is exposed to
 *  wind convection to be adjusted.  If everything is exposed, it should
 *  be 1.0.  The area multiplier must be >= 0.0.
 *
 *  This parameter will be ignored if the current part type is set to
 *  TdfPart::StandardAssigned, TdfPart::Interpolated, or TdfPart::Terrain.
 *  It will also be ignored if the convection type is not set to
 *  TdfPart::Wind.
 *
 * \param mult   Multiplier to store.  Setting this to 0.0 is equivalent
 *               to disabling wind convection for this part face.
 * \param face   Part face to set the area multiplier on.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  windConvectionAreaMultiplier(),
 *      setConvectionType()
 */
inline TDF::TdfStatus TdfPart::setWindConvectionAreaMultiplier( float mult, TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setWindConvectionAreaMultiplier( vData, mult, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::enableBacksideRadiationExchange
 */
/*!
 * \brief  Enables or disabled radiation exchange on the backside of
 *         this part.
 *
 *  If radiation exchange is not enabled on the back side of the part,
 *  the back side properties are ignored.
 *
 *  This parameter will be ignored for the following part types:
 *  \arg TdfPart::MultiLayer  Multi layer parts always have radiation
 *                            exchange enabled on the back side
 *  \arg TdfPart::Physiology     Physiology parts always have radiation
 *                            exchange enabled on the back side
 *  \arg TdfPart::Terrain     Terrain type parts never have radiation
 *                            exchange enabled on the back side.
 *
 * \param enable  Flag indicating whether radiation exchange should be
 *                enabled (true) or disabled (false) on the back side
 *                of this part.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  backsideRadiationExchangeEnabled()
 */
inline TDF::TdfStatus TdfPart::enableBacksideRadiationExchange( bool enable )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_enableBacksideRadiationExchange( vData, TaiBoolToInt( enable ) ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setTerrain
 */
/*!
 * \brief  Sets the terrain parameters for this part
 *
 *  The terrain data will be ignored if the part type is not TdfPart::Terrain.
 *
 * \param terrainData  Terrain data to store for this part
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  terrain()
 */
inline TDF::TdfStatus TdfPart::setTerrain( const TdfTerrainBase& terrainData )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setTerrain( vData, terrainData.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setEngine
 */
/*!
 * \brief  Sets the engine part parameters for this part
 *
 *  The majority of the part properties for a TdfPart::Engine type part
 *  need to be specified via the TdfEnginePart class.  The exceptions
 *  are the part initial temperature, the surface condition/paint, and
 *  the convection parameters.  These parameters need to be set via
 *  the following functions:
 *  <ul>
 *    <li> TdfPart::setInitialTemperature()
 *    <li> TdfPart::setSurfaceCondition()
 *    <li> TdfPart::setPaint()
 *    <li> TdfPart::setConvectionType()
 *    <li> TdfPart::setHcoefficient()
 *    <li> TdfPart::setHcoefficient()
 *    <li> TdfPart::setFluidTemperature()
 *    <li> TdfPart::setLibraryConvection()
 *    <li> TdfPart::setWindConvectionAreaMultiplier()
 *  </ul>
 *
 *  This engine part data will be ignored if the part is not a
 *  TdfPart::Engine type part.
 *
 * \param engineData  Engine data to store for this part
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  engine()
 */
inline TDF::TdfStatus TdfPart::setEngine( const TdfEnginePart& engineData )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setEngine( vData, engineData.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setExhaustStream
 */
/*!
 * \brief  Sets the exhaustStream part parameters for this part
 *
 *  The majority of the part properties for a TdfPart::ExhaustStream type part
 *  need to be specified via the TdfExhaustStreamPart class.
 *
 * \param exhaustStreamPartData  ExhaustStream data to store for this part
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  exhaustStream()
 */
inline TDF::TdfStatus TdfPart::setExhaustStream( const TdfExhaustStreamPart& exhaustStreamPartData )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setExhaustStream( vData, exhaustStreamPartData.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::addInterpElement
 */
/*!
 * \brief  Adds an assigned element with a constant temperature to the
 *         interpolated part
 *
 *  TdfPart::Interpolated type parts require a small number of elements
 *  (at least 1) to have their temperatures assigned.  The other elements
 *  in the part will then have their temperatures computed via an
 *  interpolation.
 *
 *  Any elements added to this data will be ignored if the part type is
 *  not set to TdfPart::Interpolated.
 *  This function will fail if the specified temperature is < 0.0 Kelvin
 *
 *  If the specified elementID is already assigned in this part, the
 *  existing data will be overwritten with the new data.
 *
 * \param elementID    Element ID to assign the temperature to.
 * \param temperature  Temperature to assign to the element, in Kelvin.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addInterpElement(int, int), clearInterpElements(),
 *      interpElementCount(), validInterpElementID(),
 *      interpTemperatureCurveUsed(),
 *      interpElementTemperatureValue(), interpElementTemperatureCurve()
 */
inline TDF::TdfStatus TdfPart::addInterpElement( int elementID, float temperature )
{
  return static_cast<TDF::TdfStatus>( TdfPart_addInterpElement( vData, elementID, temperature ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::addInterpElement
 */
/*!
 * \brief  Adds an assigned element with a time varying temperature to the
 *         interpolated part
 *
 *  TdfPart::Interpolated type parts require a small number of elements
 *  (at least 1) to have their temperatures assigned.  The other elements
 *  in the part will then have their temperatures computed via an
 *  interpolation.
 *
 *  Any elements added to this data will be ignored if the part type is
 *  not set to TdfPart::Interpolated.
 *
 *  If the specified elementID is already assigned in this part, the
 *  existing data will be overwritten with the new data.
 *
 * \param elementID    Element ID to assign the temperature to.
 * \param tempCurveID  Temperature curve to assign to the element.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addInterpElement(int, float), clearInterpElements(),
 *      interpElementCount(), validInterpElementID(),
 *      interpTemperatureCurveUsed(),
 *      interpElementTemperatureValue(), interpElementTemperatureCurve()
 */
inline TDF::TdfStatus TdfPart::addInterpElement( int elementID, int tempCurveID )
{
  return static_cast<TDF::TdfStatus>( TdfPart_addInterpElement1( vData, elementID, tempCurveID ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::clearInterpElements
 */
/*!
 * \brief  Clears all the interpolated elements from the part
 *
 *  This function removes the list of elements with assigned temperatures
 *  from the interpolated type part.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addInterpElement(int, float), addInterpElement(int, int),
 *      interpElementCount(), validInterpElementID()
 */
inline TDF::TdfStatus TdfPart::clearInterpElements()
{
  return static_cast<TDF::TdfStatus>( TdfPart_clearInterpElements( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::addAdvectionLink
 */
/*!
 * \brief  Adds an advection link to this part
 *
 *  An advection link is a flow link to an upstream part.  The link
 *  specifies the upstream part and the flow rate of the fluid between
 *  the upstream part and the current part.  Any added links will be
 *  ignored if the current part type is not set to TdfPart::Fluid.
 *
 * \param link  The link to add to the part.  This link contains the
 *              upstream part ID and the flow rate specification.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  changeAdvectionLink(), removeAdvectionLink(),
 *      advectionLinkCount(), advectionLink()
 */
inline TDF::TdfStatus TdfPart::addAdvectionLink( const TdfAdvectionLink& link )
{
  return static_cast<TDF::TdfStatus>( TdfPart_addAdvectionLink( vData, link.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::removeAdvectionLink
 */
/*!
 * \brief  Removes the specified advection link from the part
 *
 *  This function will fail if the specified advection link index is invalid.
 *
 * \param idx  Index of the advection link.  This value must
 *             be >= 0 and less than the return value of advectionLinkCount().
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addAdvectionLink(const TdfAdvectionLink &), changeAdvectionLink(),
 *      advectionLinkCount(), advectionLink()
 */
inline TDF::TdfStatus TdfPart::removeAdvectionLink( int idx )
{
  return static_cast<TDF::TdfStatus>( TdfPart_removeAdvectionLink( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::changeAdvectionLink
 */
/*!
 * \brief  Changes the specified advection link
 *
 *  This function changes the specified advection link.
 *
 * \param idx   Index of the advection link.  This value must be >= 0
 *              and less than the return value of advectionLinkCount().
 * \param link  Link data to replace the existing link with.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addAdvectionLink(const TdfAdvectionLink &), removeAdvectionLink(),
 *      advectionLinkCount(), advectionLink()
 */
inline TDF::TdfStatus TdfPart::changeAdvectionLink( int idx, const TdfAdvectionLink& link )
{
  return static_cast<TDF::TdfStatus>( TdfPart_changeAdvectionLink( vData, idx, link.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setWaterWashEnabled
 */
/*!
 * \brief  Enables the water wash for the front of the part
 *
 *  This function enables the water wash for the current part.  The water
 *  wash is only available for TdfPart::Standard and TdfPart::MultiLayer
 *  part types.  The water wash is only present on the front surface
 *  of the part.
 *
 * \param enabled  Flag that determines if the water wash is enabled.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  waterWashEnabled(), waterWashAvailable()
 */
inline TDF::TdfStatus TdfPart::setWaterWashEnabled( bool enabled )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setWaterWashEnabled( vData, TaiBoolToInt( enabled ) ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setWaterWashData
 */
/*!
 * \brief  Sets the water wash parameters
 *
 *  This class stores the parameters used to describe a water wash on
 *  a part.  A water wash is a fluid on the front surface of a part.
 *  this fluid is usually a film which flows from one fluid part
 *  to another.
 *
 * \param waterWash  Water wash parameters to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  waterWashData(),
 *      waterWashEnabled(), setWaterWashEnabled()
 */
inline TDF::TdfStatus TdfPart::setWaterWashData( const TdfWaterWash& waterWash )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setWaterWashData( vData, waterWash.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setStreamData
 */
/*!
 * \brief  Sets the fluid stream parameters for this part
 *
 *  This class stores the parameters specific to fluid stream part types.
 *  A stream part is a sequential group of fluid parts connected together
 *  via advection links, and convecting with a group of boundary parts.
 *
 * \param stream  Stream parameters to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  streamData()
 */
inline TDF::TdfStatus TdfPart::setStreamData( const TdfStream& stream )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setStreamData( vData, stream.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setFluidPositionDefined()
 */
/*!
 * \brief  Sets a flag that indicates that a position has been defined
 *
 *  Sets a flag that indicates that a position has been defined. The position
 *  is only valid for fluid part types.
 *
 * \param defined  Flag that determines if a position is valid
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  fluidPositionDefined(), setFluidPosition()
 */
inline TDF::TdfStatus TdfPart::setFluidPositionDefined( bool defined )
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_setFluidPositionDefined( vData, TaiBoolToInt( defined ) ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setFluidPosition()
 */
/*!
 * \brief  Sets the position of the fluid part
 *
 *  Sets the position of the fluid part. This is only valid for fluid part
 *  types.
 *
 * \param x  New x position, in meters.
 * \param y  New y position, in meters.
 * \param z  New z position, in meters.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  fluidPosition(), setFluidPositionDefined()
 */
inline TDF::TdfStatus TdfPart::setFluidPosition( float x, float y, float z )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setFluidPosition( vData, x, y, z ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setSolarLampRadiance()
 */
/*!
 * \brief  Sets the radiance of the solar lamp part
 *
 *  Radiance is only valid if it is a value or calculated type.
 *
 * \param  radiance  Radiance to set, measured in W/(m^2-sr)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  solarLampRadiance()
 */
inline TDF::TdfStatus TdfPart::setSolarLampRadiance( const TdfProperty& radiance )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setSolarLampRadiance( vData, radiance.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setSolarLampCoordinateSystem()
 */
/*!
 * \brief Sets the coordinate system for the solar lamp
 *
 *   This function sets the TdfCoordinateSystem for the solar lamp.
 *   The solar lamp coordinate system is used to determine the orientation
 *   of the lamp's intensity falloff. Zero degrees zenith is indicated by
 *   the coordinate system's positive Z axis, whereas zero degrees azimuth
 *   is aligned to the positive X axis.
 *
 *   Note: Coordinate systems are only valid for solar lamp part types.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  solarLampCoordinateSystem()
 */
inline TDF::TdfStatus TdfPart::setSolarLampCoordinateSystem( const TdfCoordinateSystem& cs )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setSolarLampCoordinateSystem( vData, cs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setSolarLampSpectrum()
 */
/*!
 * \brief Sets the spectral shape of the solar energy for a solar lamp
 *        type part.
 *
 *  The spectral solar energy is only used to compute the transmittance and
 *  reflectance properties of transparent parts in the thermal simulation.
 *
 *  Note: The solar spectrum is only used by solar lamp type parts.
 *
 * \param spectrum  Solar spectrum for the lamp type part
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  solarLampSpectrum()
 */
inline TDF::TdfStatus TdfPart::setSolarLampSpectrum( const TdfSolarSpectrum& spectrum )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setSolarLampSpectrum( vData, spectrum.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::setContactResistance()
 */
/*!
 * \brief Sets the contact resistance on the back face of the part.
 *
 *  Note: The contact resistance only applies to the back face of a surface
 *        part that does not contain any volume elements. This value must be
 *        non-negative.
 *
 * \param contactResistance  The contact resistance to assign (m^2-K/W)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  contactResistance()
 */
inline TDF::TdfStatus TdfPart::setContactResistance( float contactResistance )
{
  return static_cast<TDF::TdfStatus>( TdfPart_setContactResistance( vData, contactResistance ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::name
 */
/*!
 * \brief  Retrieves the name of the part
 *
 * \return  Returns the part name
 *
 * \sa  setName()
 */
inline const char* TdfPart::name() const
{
  return TdfPart_name( vData );
}

/*----------------------------------------------------------------------
 *  TdfPart::assigned
 */
/*!
 * \brief  Retrieves the flag indicating whether this part is assigned or
 *         calculated
 *
 * \return  Returns true if this part is assigned, false if it is calculated
 *
 * \sa  type(), setType()
 */
inline bool TdfPart::assigned() const
{
  return TaiIntToBool( TdfPart_assigned( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::type
 */
/*!
 * \brief  Retrieves the part type of this part
 *
 * \return  Returns the part type
 *
 * \sa  setType(), assigned()
 */
inline TdfPart::TdfPartType TdfPart::type() const
{
  return static_cast<TdfPartType>( TdfPart_type( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::numberOfLayers
 */
/*!
 * \brief  retrieves the number of layers in the part
 *
 * This function is only applicable to parts of type TdfPart::MultiLayer,
 * TdfPart::MultiLayerSoil, or TdfPart::Physiology.
 *
 * \if CppDoc
 *   \param numberOfLayers  Return value. The number of layers in the part.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the number of layers in the part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setNumberOfLayers()
 */
inline TDF::TdfStatus TdfPart::numberOfLayers( int& numberOfLayers ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_numberOfLayers( vData, &numberOfLayers ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::isValidLayerIndex
 */
/*!
 * \brief  Checks if the layer index is positive and less than the number
 *         of layers set for this part.
 *
 * \param layerIdx  Layer index to check
 *
 * \return  Returns true if the index is in the
 *          range [0 - TdfPart::numberOfLayers()-1], false otherwise
 */
inline bool TdfPart::isValidLayerIndex( int layerIdx ) const
{
  return TaiIntToBool( TdfPart_isValidLayerIndex( vData, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::radialGeomType()
 */
/*!
 * \brief  Returns the radial geometry type of the part.
 *
 * \return  Returns the TdfRadialGeomType of the part.
 * \sa setRadialGeomType()
 */
inline TdfPart::TdfRadialGeomType TdfPart::radialGeomType() const
{
  return static_cast<TdfRadialGeomType>( TdfPart_radialGeomType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::outerRadius()
 */
/*!
 * \brief  Returns the outer radius of a part if it is using radial conduction.
 *
 * \if CppDoc
 *   \param radius  Return value. The outer radius of the part in meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the outer radius of the part in meters.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setOuterRadius()
 */
inline TDF::TdfStatus TdfPart::outerRadius( float& radius ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_outerRadius( vData, &radius ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::isSolidCenter()
 */
/*!
 * \brief  Returns whether a part using radial conduction is solid
 *
 * \return  True if the part is solid, false otherwise.
 * \sa  setSolidCenter()
 */
inline bool TdfPart::isSolidCenter() const
{
  return TaiIntToBool( TdfPart_isSolidCenter( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::materialNonlayer
 */
/*!
 * \brief  Retrieves the material for this part
 *
 *  Retrieves the material for parts that are not TdfPart::MultiLayer,
 *  TdfPart::MultiLayerSoil, or TdfPart::Physiology parts.
 *  This function merely calls the materialLayer()
 *  function with an argument of 0 for the layer index.
 *
 *  This function will fail if the specified layer index is out of range.
 *
 * \if CppDoc
 *   \param materialID  Return value.  The material ID of the material that
 *                      has been assigned to this part.
 *   \param dataLoc     Return value.  The location of the material data.
 *                      This indicates whether the material is user defined
 *                      (data available in TdfMaterial), or built in.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [materialID, dataLoc]
 *            - materialID: The material ID of the material that has been
 *                          assigned to this part.
 *            - dataLoc: The location of the material data.
 *                       This indicates whether the material is user defined
 *                       (data available in TdfMaterial), or built in.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMaterialNonlayer(),
 *      setMaterialLayer(),
 *      materialLayer()
 */
inline TDF::TdfStatus TdfPart::materialNonlayer( int& materialID, TdfDataLocation& dataLoc ) const
{
  int tmpDataLoc = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfPart_material( vData, &materialID, &tmpDataLoc ) );
  dataLoc = static_cast<TdfDataLocation>( tmpDataLoc );
  return stat;
}
/*!
 * \deprecated  See TdfPart::materialNonlayer()
 */
inline TDF::TdfStatus TdfPart::material( int& materialID, TdfDataLocation& dataLoc ) const
{
  return materialNonlayer( materialID, dataLoc );
}

/*----------------------------------------------------------------------
 *  TdfPart::materialLayer
 */
/*!
 * \brief  Retrieves the material for this part
 *
 *  This function will fail if the specified layer index is out of range.
 *
 * \if CppDoc
 *   \param materialID  Return value.  The material ID of the material that
 *                      has been assigned to this part.
 *   \param dataLoc     Return value.  The location of the material data.
 *                      This indicates whether the material is user defined
 *                      (data available in TdfMaterial), or built in.
 * \endif
 * \param layerIdx    Layer index, to indicate what part layer the material
 *                    is being retrieved from.  This parameter is only needed
 *                    if the part type is TdfPart::MultiLayer,
 *                    TdfPart::MultiLayerSoil, or TdfPart::Physiology.  This
 *                    parameter must be greater than zero and less than the
 *                    number of layers set for this part.  Values outside
 *                    of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [materialID, dataLoc]
 *            - materialID: The material ID of the material that has been
 *                          assigned to this part.
 *            - dataLoc: TdfDataLocation containing the material data.
 *                       This indicates whether the material is user defined
 *                       (data available in TdfMaterial), or built in.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMaterialLayer(),
 *      setMaterialNonlayer(),
 *      materialNonlayer()
 */
inline TDF::TdfStatus TdfPart::materialLayer( int& materialID,
                                              TdfDataLocation& dataLoc,
                                              int layerIdx ) const
{
  int tmpDataLoc = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfPart_material1( vData, &materialID, &tmpDataLoc, layerIdx ) );
  dataLoc = static_cast<TdfDataLocation>( tmpDataLoc );
  return stat;
}
/*!
 * \deprecated  See TdfPart::materialLayer()
 */
inline TDF::TdfStatus TdfPart::material( int& materialID,
                                         TdfDataLocation& dataLoc,
                                         int layerIdx ) const
{
  return materialLayer( materialID, dataLoc, layerIdx );
}

/*----------------------------------------------------------------------
 *  TdfPart::materialPrincipalDirection
 */
/*!
 * \brief  Returns the material principal direction
 *
 *  Returns the material principal direction for the current part used for
 *  anisotropic materials. This angle is used to resolve all relative offsets
 *  for the current part.
 *
 * \if CppDoc
 *   \param direction  Return value. Principal direction for the part (degrees).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the principal direction for the part (degrees).
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMaterialPrincipalDirection()
 */
inline TDF::TdfStatus TdfPart::materialPrincipalDirection( float& direction ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_materialPrincipalDirection( vData, &direction ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::materialRelativeOffset()
 */
/*!
 * \fn     TDF::TdfStatus TdfPart::materialRelativeOffset(float &) const
 * \brief  Retrieves the material relative direction offset for this part
 *
 *  Retrieves the material relative direction for parts that are not
 *  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology parts.
 *  This function merely calls the materialRelativeOffset(float&, int) function
 *  with an argument of 0 for the layer index.
 *
 *  This function will fail if the specified layer index is out of range.
 *
 * \if CppDoc
 *   \param offset  Return value.  The material relative offset that has
 *                  been assigned to this part (degrees).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material relative offset that has been assigned
 *            to this part (degrees).
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMaterialRelativeOffset(float),
 *      setMaterialRelativeOffset(float, int),
 *      materialRelativeOffset(float &, int)
 */
inline TDF::TdfStatus TdfPart::materialRelativeOffset( float& offset ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_materialRelativeOffset( vData, &offset ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::materialRelativeOffset()
 */
/*!
 * \brief  Retrieves the material relative direction offset for this part
 *
 *  This function will fail if the specified layer index is out of range.
 *
 * \if CppDoc
 *   \param offset  Return value.  The material relative offset that has
 *                  been assigned to this part (degrees).
 * \endif
 * \param layerIdx  Layer index, to indicate what part layer the material
 *                  relative direction is being retrieved from.  This
 *                  parameter is only needed if the part type is
 *                  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or
 *                  TdfPart::Physiology. This parameter must be greater than zero
 *                  and less than the number of layers set for this part.
 *                  Values outside of this range will cause this function to
 *                  fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material relative direction that has been
 *            assigned to this part (degrees).
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMaterialRelativeOffset(float, int),
 *      setMaterialRelativeOffset(float),
 *      materialRelativeOffset(float &)
 */
inline TDF::TdfStatus TdfPart::materialRelativeOffset( float& offset, int layerIdx ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_materialRelativeOffset1( vData, &offset, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::thickness
 */
/*!
 * \fn     TDF::TdfStatus TdfPart::thickness(float &) const
 * \brief  Retrieves the thickness for this part
 *
 *  This function retrieves the thickness of parts that are not
 *  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology parts.
 *  It merely calls the thickness(float &, int) function with an argument of 0
 *  for the layer index.
 *
 * \if CppDoc
 *   \param thick  Return value.  The thickness of the part, in meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the thickness of the part, in meters.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setThickness(float), setThickness(float, int),
 *      thickness(float &, int)
 */
inline TDF::TdfStatus TdfPart::thickness( float& thick ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_thickness( vData, &thick ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::thickness
 */
/*!
 * \brief  Retrieves the thickness for this part
 *
 *  This function will fail if the specified layer index is out of range.
 *
 * \if CppDoc
 *   \param thick  Return value.  The thickness of the part, in meters.
 * \endif
 * \param layerIdx  Layer index, to indicate what part layer the thickness
 *                  is being retrieved from. This parameter is only
 *                  needed if the part type is TdfPart::MultiLayer,
 *                  TdfPart::MultiLayerSoil, or TdfPart::Physiology. This
 *                  parameter must be greater than zero and less than the
 *                  number of layers set for this part.  Values outside
 *                  of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the thickness of the part, in meters.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setThickness(float, int), setThickness(float),
 *      thickness(float &)
 */
inline TDF::TdfStatus TdfPart::thickness( float& thick, int layerIdx ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_thickness1( vData, &thick, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::isTransparent
 */
/*!
 * \brief  Retrieves the transparency value for this part.
 *
 *  This function will always succeed.
 *
 * \if CppDoc
 *   \param transparent  Return value. True if the part is
 *                       transparent, false otherwise.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns True if the part is transparent, False otherwise.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 *
 * \sa  setTransparent()
 */
inline TDF::TdfStatus TdfPart::isTransparent( bool& transparent ) const
{
  int tmpTran = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>( TdfPart_isTransparent( vData, &tmpTran ) );
  transparent = TaiIntToBool( tmpTran );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfPart::paintUsed
 */
/*!
 * \brief  Checks to see if a paint was assigned to this part face
 *
 *  This function checks to see if a paint was assigned to the specified
 *  part face.
 *
 * \param face  Part face to check.
 *
 * \return  Returns true if a paint has been assigned to the part face,
 *          false otherwise.
 *
 * \sa  setPaint(), setSurfaceCondition(), setTextureMap()
 */
inline bool TdfPart::paintUsed( TdfFace face ) const
{
  return TaiIntToBool( TdfPart_paintUsed( vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::textureMapUsed
 */
/*!
 * \brief  Checks to see if the texture map is applied to this part face
 *
 * \param face  Part face to check
 *
 * \return  Returns true if a texture map has been applied to the part
 *          face, false otherwise.
 *
 * \sa  setTextureMap(), setPaint(), setSurfaceCondition()
 */
inline bool TdfPart::textureMapUsed( TdfFace face ) const
{
  return TaiIntToBool( TdfPart_textureMapUsed( vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::surfaceCondition
 */
/*!
 * \brief  Retrieves the surface condition assigned to the part
 *
 *  This function will fail if a paint has been assigned to this part,
 *  instead of a surface condition.
 *
 * \if CppDoc
 *   \param surfCondID  Return value.  The surface condition ID of
 *                      the surface condition assigned to the
 *                      specified face of this part.
 * \endif
 * \param face  Part face to retrieve the surface condition from.
 *              If face is TDF::Front, the surface condition will be
 *              retrieved from the front side of the part.  If face
 *              is TDF::Back, the surface condition will be retrieved
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the surface condition ID of the surface condition
 *            assigned to the specified face of this part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSurfaceCondition(), paintUsed(), paint(), textureMapUsed()
 */
inline TDF::TdfStatus TdfPart::surfaceCondition( int& surfCondID, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_surfaceCondition( vData, &surfCondID, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::middleLayerSurfaceCondition
 */
/*!
 * \brief  Retrieves the surface condition assigned to the inside front or
 *         back of a multi layer part's internal layer
 *
 *  The 'Front' face is the interface between the specified layer and the
 *  previous layer.
 *  The 'Back' face is the interface between the specified layer and the
 *  next layer.
 *
 *  This function is not used to describe the part unless the part type
 *  is TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology.
 *
 * \if CppDoc
 *   \param surfCondID  Return value.  ID of the surface condition that has
 *                      been assigned to the inside of the front layer of
 *                      this part.
 * \endif
 * \param layerIdx   Layer index, to indicate what part layer the surface
 *                   condition is being retrieved from. This
 *                   parameter must be greater or equal to zero and less
 *                   than the number layers set for this part.  Specifying
 *                   a zero index and a back face is valid.  Similarly, an
 *                   index one less than the number of layers specified with
 *                   a front face is valid. Anything outside of this range
 *                   will cause this function to fail.
 * \param face       Layer face to get surface condition
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the ID of the surface condition that has been
 *            assigned to the inside of the front layer of this part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMiddleLayerSurfaceCondition()
 */
inline TDF::TdfStatus TdfPart::middleLayerSurfaceCondition( int& surfCondID,
                                                            int layerIdx,
                                                            TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_middleLayerSurfaceCondition( vData, &surfCondID, layerIdx, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::paint
 */
/*!
 * \brief  Retrieves the paint that has been assigned to the part
 *
 *  This function will fail if a surface condition has been assigned
 *  to this part, instead of a paint.
 *
 * \if CppDoc
 *   \param paintID  Return value.  The paint ID of the paint assigned to
 *                   the specified face of this part.
 * \endif
 * \param face  Part face to retrieve the paint from.  If face is
 *              TDF::Front, the paint will be retrieved from the
 *              front side of the part.  If face is TDF::Back, the
 *              paint will be retrieved from the back side.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the paint ID of the paint assigned to the
 *            specified face of this part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setPaint(), paintUsed(), surfaceCondition()
 */
inline TDF::TdfStatus TdfPart::paint( int& paintID, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_paint( vData, &paintID, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::surfacePrincipalDirection
 */
/*!
 * \brief  Retrieves the principal direction for this part face.
 *
 *  Note: This is only useful if the model is set up with a user paint.
 *
 * \if CppDoc
 *   \param direction  Return value. Preferred direction in degrees.
 * \endif
 * \param face  The part face from which retrieve preferred direction.
 *              (TDF::Front or TDF::Back)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the preferred direction in degrees.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setSurfacePrincipalDirection()
 */
inline TDF::TdfStatus TdfPart::surfacePrincipalDirection( float& direction, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_surfacePrincipalDirection( vData, &direction, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::geometrylessUsesMass
 */
/*!
 * \brief  Checks if mass is being used for a fluid part or a standard
 *         geometryless part.
 *
 *  If mass isn't being used, it is assumed that volume is being used.
 *
 * \return  Returns true if mass is being used, and false if volume is
 *          being used.
 *
 * \sa  geometrylessMass(), geometrylessVolume()
 */
inline bool TdfPart::geometrylessUsesMass() const
{
  return TaiIntToBool( TdfPart_geometrylessUsesMass( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::geometrylessVolume
 */
/*!
 * \brief  Retrieves the volume for a fluid part or a standard
 *         geometryless part.
 *
 *  The volume is used to compute the thermal capacitance of the part. This
 *  value is irrelevant if the part has geometry.
 *
 *  This function will fail if the part uses mass instead of volume.
 *
 * \if CppDoc
 *   \param volume  Return value.  Volume of the fluid part, in m<sup>3</sup>.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the volume of the fluid part, in m^3.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setGeometrylessVolume(), geometrylessUsesMass(), geometrylessMass()
 */
inline TDF::TdfStatus TdfPart::geometrylessVolume( float& volume ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_geometrylessVolume( vData, &volume ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::geometrylessMass
 */
/*!
 * \brief  Retrieves the mass for a fluid part or a standard geometryless part.
 *
 *  The mass is used to compute the thermal capacitance of the part. This
 *  value is irrelevant if the part has geometry.
 *
 *  This function will fail if the part uses volume instead of mass.
 *
 * \if CppDoc
 *   \param mass  Return value.  Mass of the fluid part, in kg.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the mass of the fluid part, in kg.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setGeometrylessMass(), geometrylessUsesMass(), geometrylessVolume()
 */
inline TDF::TdfStatus TdfPart::geometrylessMass( float& mass ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_geometrylessMass( vData, &mass ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::geometrylessArea
 */
/*!
 * \brief  Retrieves the area for a standard geometryless part.
 *
 *  The area is used to compute the convection coefficient of the part.
 *  This value is irrelevant if the part has geometry.
 *
 * \if CppDoc
 *   \param area  Return value.  Area of the part, in m<sup>2</sup>.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the area of the part, in m^2.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setGeometrylessArea()
 */
inline TDF::TdfStatus TdfPart::geometrylessArea( float& area ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_geometrylessArea( vData, &area ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::patchParameters
 */
/*!
 * \brief  Gets the different patch parameters for an individual part
 *
 * These items only are useful if the model uses part level patching,
 * as per TdfPatchParam::setPatchMode(). The usesPatchGenerator on this
 * specific part must also be true.
 *
 * \if CppDoc
 *   \param usesPatchGenerator Return Value, Whether or not these parameters apply
 *   \param elementsPerPatch   Return Value, The number of elements per patch specification
 *   \param devangle           Return Value, The deviation angle specification for patching
 *   \param aspectRatio        Return Value, The aspect ratio specification for patching
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [usesPatchGenerator, elementsPerPatch, devangle, aspectRatio]
 *            - usesPatchGenerator: Whether or not these parameters apply
 *            - elementsPerPatch: The number of elements per patch specification
 *            - devangle: The deviation angle specification for patching
 *            - aspectRatio: The aspect ratio specification for patching
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa TdfPatchParam::setPatchMode(),
 *     setPatchParameters()
 */
inline TDF::TdfStatus TdfPart::patchParameters( bool& usesPatchGenerator,
                                                int& elementsPerPatch,
                                                float& devangle,
                                                float& aspectRatio ) const
{
  int tmpUsesPatch = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfPart_patchParameters( vData, &tmpUsesPatch, &elementsPerPatch, &devangle, &aspectRatio ) );
  usesPatchGenerator = TaiIntToBool( tmpUsesPatch );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfPart::layerType
 */
/*!
 * \brief  Retrieves the layer type for multi layer parts
 *
 *  This parameter is not used to describe the part unless the part type
 *  is TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology.
 *
 * \if CppDoc
 *   \param layerType  Return value.  The layer type of the layer.
 * \endif
 * \param layerIdx  Layer index, to indicate what part layer the type
 *                  is being retrieved from. This parameter must be
 *                  greater than zero and less than the number of
 *                  layers set for this part.  Values outside
 *                  of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns the layer type of the layer.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setLayerType()
 */
inline TDF::TdfStatus TdfPart::layerType( TdfMidLayerType& layerType, int layerIdx ) const
{
  int tmpLayerType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfPart_layerType( vData, &tmpLayerType, layerIdx ) );
  layerType = static_cast<TdfMidLayerType>( tmpLayerType );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfPart::middleLayerType
 */
/*!
 * \brief  Retrieves the middle layer type for three layer parts
 *
 *  This parameter is not used to describe the part unless the part type
 *  is TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology.
 *
 * \if CppDoc
 *   \param layerType  Return value.  The layer type of the middle layer.
 * \endif
 * \param layerIdx  Layer index, to indicate what part layer the type
 *                  is being retrieved from. This parameter must be
 *                  greater than zero and less than the number of
 *                  layers set for this part.  Values outside
 *                  of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the layer type of the middle layer.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMiddleLayerType()
 */
inline TDF::TdfStatus TdfPart::middleLayerType( TdfMidLayerType& layerType, int layerIdx ) const
{
  int tmpLayerType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfPart_middleLayerType( vData, &tmpLayerType, layerIdx ) );
  layerType = static_cast<TdfMidLayerType>( tmpLayerType );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfPart::useMiddleLayerFillerMaterial
 */
/*!
 * \brief  Retrieves the flag indicating whether a porous material is used
 *         to fill the middle layer
 *
 *  The filler material is used for TdfPart::Air and TdfPart::Vacuum
 *  layers.
 *  A porous material can be inserted into the layer, such that it
 *  allows the convection/radiation to occur in those layer types,
 *  but also allows a path for conduction between the front and back
 *  layers.  The porous material should be specified via the
 *  setMaterial(int, int, TdfDataLocation) function, with the middle
 *  layer specified (layer 1).
 *
 *  If the part type is not TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or
 *  TdfPart::Physiology, and the middle layer type is not TdfPart::Air or
 *  TdfPart::Vacuum, this parameter is ignored.
 *
 * \if CppDoc
 *   \param useFillerMatl  Return value.  The flag indicating whether a
 *                         porous filler material is used in the middle
 *                         layer.
 * \endif
 * \param layerIdx  Layer index, to indicate what part layer the flag
 *                  is being retrieved from. This parameter must be
 *                  greater than zero and less than the number of
 *                  layers set for this part.  Values outside
 *                  of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns True if a porous filler material is used in the
 *            middle layer, False otherwise.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setUseMiddleLayerFillerMaterial()
 */
inline TDF::TdfStatus TdfPart::useMiddleLayerFillerMaterial( bool& useFillerMatl,
                                                             int layerIdx ) const
{
  int tmpUse = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfPart_useMiddleLayerFillerMaterial( vData, &tmpUse, layerIdx ) );
  useFillerMatl = TaiIntToBool( tmpUse );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfPart::percentContactArea
 */
/*!
 * \brief  Retrieves the percent contact area between the front and back
 *         layers of this multi layer part
 *
 *  This parameter is not used to describe the part unless the part type
 *  is TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology.
 *
 * \if CppDoc
 *   \param percent  Return value. The percent of the front and back layer
 *                   areas that are in contact.
 * \endif
 * \param layerIdx  Layer index, to indicate what part layer the percent
 *                  contact area is being retrieved from. This parameter
 *                  must be greater than zero and less than the number of
 *                  layers set for this part.  Values outside
 *                  of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the percent of the front and back layer areas that
 *            are in contact.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setPercentContactArea()
 */
inline TDF::TdfStatus TdfPart::percentContactArea( float& percent, int layerIdx ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_percentContactArea( vData, &percent, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::incomingTotalSolar
 */
/*!
 * \brief  Retrieves the incoming total solar load on a part
 *
 * \if CppDoc
 *   \param property  Return value.  The incoming total solar load, in W/m^2.
 * \endif
 * \param face  Part face to retrieve the incoming total solar load
 *              from.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  TdfProperty containing the incoming total solar load, in W/m^2.
 * \endif
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setIncomingTotalSolar()
 */
inline TDF::TdfStatus TdfPart::incomingTotalSolar( TdfProperty& property, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_incomingTotalSolar( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::meanRadiantTemperature
 */
/*!
 * \brief  Retrieves the mean radiant temperature on a part
 *
 * \if CppDoc
 *   \param property  Return value.  The mean radiant temperature, in Kelvin.
 * \endif
 * \param face  Part face to retrieve the mean radiant temperature
 *              from.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the mean radiant temperature,
 *            in Kelvin.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMeanRadiantTemperature()
 */
inline TDF::TdfStatus TdfPart::meanRadiantTemperature( TdfProperty& property, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_meanRadiantTemperature( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::assignedTemperature
 */
/*!
 * \brief  Retrieves the assigned temperature value
 *
 *  This function will fail if a curve was used to specify the
 *  assigned temperature.
 *
 * \if CppDoc
 *   \param property  Return value.  The assigned temperature, in Kelvin.
 * \endif
 * \param face Part face to retrieve the assigned temperature from.
 *             If face is TDF::Front, the temperature will be retrieved
 *             from the front side of the part.  If face is TDF::Back,
 *             the temperature will be retrieved from the back side.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the assigned temperature,
 *            in Kelvin.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setAssignedTemperature( TdfProperty )
 */
inline TDF::TdfStatus TdfPart::assignedTemperature( TdfProperty& property, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_assignedTemperature( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::bypassSteadyState
 */
/*!
 * \brief  Checks to see if the part will bypass the steady state solution
 *
 * \return  Returns true if the part is set to bypass the steady state
 *          solution, false otherwise.
 *
 * \sa  setInitialTemperature(), initialTemperature()
 */
inline bool TdfPart::bypassSteadyState() const
{
  return TaiIntToBool( TdfPart_bypassSteadyState( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::initialTemperature
 */
/*!
 * \brief  Retrieves the initial temperature of the part
 *
 *  This parameter is not used if the current part type is
 *  TdfPart::StandardAssigned, TdfPart::Interpolated, or TdfPart::Terrain.
 *
 * \if CppDoc
 *   \param temperature  Return value.  The initial temperature of the part,
 *                       in Kelvin.
 * \endif
 * \param face  Part face to retrieve the temperature from.  If
 *              face is TDF::Front, the temperature will be
 *              retrieved from the front side of the part.  If face
 *              is TDF::Back, the temperature will be retrieved
 *              from the back side.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the initial temperature of the part, in Kelvin.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setInitialTemperature(), bypassSteadyState()
 */
inline TDF::TdfStatus TdfPart::initialTemperature( float& temperature, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_initialTemperature( vData, &temperature, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::middleLayerInitialTemperature
 */
/*!
 * \brief  Retrieves the initial temperature of a specific layer in a part
 *
 * \if CppDoc
 *   \param temperature  Return value.  The initial temperature of the layer,
 *                       in Kelvin.
 * \endif
 * \param layerIdx  Layer index, to indicate what part layer the initial
 *                  temperature is being retrieved from. This parameter
 *                  must be greater than zero and less than the number of
 *                  layers set for this part.  Values outside
 *                  of this range will cause this function to fail
 * \param face      The face of the layer to retrieve the temperature from.
 *                  If face is TDF::Front, the temperature will be retrieved
 *                  from the interface between the specified layer and the
 *                  previous layer. If face is TDF::Back, the temperature
 *                  will be retrieved from the interface between the
 *                  specified layer and the next layer.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the initial temperature of the layer, in Kelvin.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMiddleLayerInitialTemperature()
 */
inline TDF::TdfStatus TdfPart::middleLayerInitialTemperature( float& temperature,
                                                              int layerIdx,
                                                              TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_middleLayerInitialTemperature( vData, &temperature, layerIdx, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::layerInitialWaterContent
 */
/*!
 * \brief  Retrieves the water content of a specific layer in a part
 *
 *  This parameter is only used if the current part type is
 *  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or TdfPart::Physiology.
 *
 * \if CppDoc
 *   \param water  Return value.  The initial water content of the layer,
 *                 expressed as a ratio.
 * \endif
 * \param layerIdx  Layer index, to indicate what part layer the initial
 *                  temperature is being retrieved from. This parameter
 *                  must be greater than zero and less than the number of
 *                  layers set for this part.  Values outside
 *                  of this range will cause this function to fail
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the initial water content of the layer, expressed as
 *            a ratio.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setInitialTemperature(), bypassSteadyState()
 */
inline TDF::TdfStatus TdfPart::layerInitialWaterContent( float& water, int layerIdx ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_layerInitialWaterContent( vData, &water, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::soilRoughnessHeight
 */
/*!
 * \brief  Retrieves the soil momenutum roughness height
 *
 *  This parameter is only used if the current part type is
 *  TdfPart::MultiLayerSoil.
 *
 * \if CppDoc
 *   \param height  Return value.  The initial water content of the layer,
 *                  expressed as a ratio.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the initial water content of the layer, expressed
 *            as a ratio.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setSoilRoughnessHeight()
 */
inline TDF::TdfStatus TdfPart::soilRoughnessHeight( float& height ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_soilRoughnessHeight( vData, &height ) );
}

/*---------------------------------------------------------------------
 *       TdfPart::soilMinimumPrecipitationForRunoff()
 */
/*!
 * \brief  Retrieves the soil's minimum precipitation for runoff
 *
 *  Retrieves the soil's minimum precipitation for runoff for a
 *  TdfPart::MultiLayerSoil part, specified in meters.
 *
 *  This parameter is only used if the current part type is
 *  TdfPart::MultiLayerSoil.
 *
 * \if CppDoc
 *   \param minPrecip  Return value. The new minimum precipitation for runoff.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the new minimum precipitation for runoff.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSoilMinimumPrecipitationForRunoff()
 */
inline TDF::TdfStatus TdfPart::soilMinimumPrecipitationForRunoff( float& minPrecip ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_soilMinimumPrecipitationForRunoff( vData, &minPrecip ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::imposedHeat
 */
/*!
 * \brief  Retrieves the constant value set for imposed heat
 *
 *  This function will fail if a curve was used to specify an imposed heat.
 *  The imposed heat boundary condition is not used to describe the part if
 *  the part type is TdfPart::StandardAssigned, TdfPart::Interpolated, or
 *  TdfPart::Terrain.
 *
 * \if CppDoc
 *   \param property  Return value.  The imposed heat for the specified
 *                    part face.
 * \endif
 * \param face  Part face to retrieve the imposed heat from.  If face
 *              is TDF::Front, the heat rate will be retrieved from the
 *              front side of the part.  If face is TDF::Back, the
 *              heat rate will be retrieved from the back side.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the imposed heat for the
 *            specified part face.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setImposedHeat()
 */
inline TDF::TdfStatus TdfPart::imposedHeat( TdfProperty& property, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_imposedHeat( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::middleLayerImposedHeat
 */
/*!
 * \brief  Retrieves the property set for imposed heat
 *
 *  The imposed heat boundary condition is not used to describe the part if
 *  the part type is TdfPart::StandardAssigned, TdfPart::Interpolated, or
 *  TdfPart::Terrain.
 *
 * \if CppDoc
 *   \param property  Return value.  The imposed heat for the specified
 *                    part face.
 * \endif
 * \param layerIdx  Layer index, to indicate what part layer the imposed
 *                  heat is being retrieved from. This parameter
 *                  must be greater or equal to zero and less than the
 *                  number layers set for this part.  Specifying a zero
 *                  index and a back face is valid, and is useful when
 *                  dealing with a two layer part.  Similarly, an index one
 *                  less than the number of layers specified with a front
 *                  face is valid. Anything outside of this range will cause
 *                  this function to fail.
 * \param face      Layer face to retrieve the imposed heat from.  If face
 *                  is TDF::Front, the heat rate will be retrieved from the
 *                  interface between the specified layer and the previous
 *                  layer. If face is TDF::Back, the heat rate will be
 *                  retrieved from the interface between the specified layer
 *                  and the next layer.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the imposed heat for the
 *            specified part face.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setMiddleLayerImposedHeat()
 */
inline TDF::TdfStatus TdfPart::middleLayerImposedHeat( TdfProperty& property,
                                                       int layerIdx,
                                                       TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_middleLayerImposedHeat( vData, property.vData, layerIdx, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::internalImposedHeat
 */
/*!
 * \brief  Retrieves the constant value set for internal imposed heat
 *
 *  This function will fail if a curve was used to specify an imposed heat.
 *  The imposed heat boundary condition is not used to describe the part if
 *  the part type is TdfPart::StandardAssigned, TdfPart::Interpolated, or
 *  TdfPart::Terrain, or if the part does not contain solid volume elements.
 *
 * \if CppDoc
 *   \param property  Return value.  The internal imposed heat for the part.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the internal imposed heat for
 *            the part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setInternalImposedHeat()
 */
inline TDF::TdfStatus TdfPart::internalImposedHeat( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_internalImposedHeat( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::minimumDesignTemperature
 */
/*!
 * \brief Retrieves the property set for the minimum design temperature.
 *
 * \if CppDoc
 *   \param property  Return value. The minimum design temperature for the
 *                    specified part layer.
 * \endif
 * \param layerIdx  Layer index, to indicate what layer of the part to retrieve
 *                  the minimum design temperature from when the part type is
 *                  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or
 *                  TdfPart::Physiology.  This parameter is ignored for other
 *                  part types.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the minimum design temperature
 *            for the specified part layer.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setMinimumDesignTemperature(),
 *     maximumDesignTemperature()
 */
inline TDF::TdfStatus TdfPart::minimumDesignTemperature( TdfProperty& property,
                                                         int layerIdx = 0 ) const
{
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfPart_minimumDesignTemperature( vData, property.vData, layerIdx ) );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfPart::maximumDesignTemperature
 */
/*!
 * \brief Retrieves the property set for the maximum design temperature.
 *
 * \if CppDoc
 *   \param property  Return value. The maximum design temperature for the
 *                    specified part layer.
 * \endif
 * \param layerIdx  Layer index, to indicate what layer of the part to retrieve
 *                  the maximum design temperature from when the part type is
 *                  TdfPart::MultiLayer, TdfPart::MultiLayerSoil, or
 *                  TdfPart::Physiology.  This parameter is ignored for other
 *                  part types.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the maximum design temperature
 *            for the specified part layer.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setMaximumDesignTemperature(),
 *     minimumDesignTemperature()
 */
inline TDF::TdfStatus TdfPart::maximumDesignTemperature( TdfProperty& property,
                                                         int layerIdx = 0 ) const
{

  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfPart_maximumDesignTemperature( vData, property.vData, layerIdx ) );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfPart::convectionType
 */
/*!
 * \brief  Retrieves the convection type for this part
 *
 *  This parameter is ignored if the part type is TdfPart::Terrain.
 *
 * \if CppDoc
 *   \param convecType  Return value.  Convection type assigned to this part.
 * \endif
 * \param face  Part face to retrieve the convection type from.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the convection type assigned to this part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setConvectionType()
 */
inline TDF::TdfStatus TdfPart::convectionType( TdfConvectionType& convecType, TdfFace face ) const
{
  int tmpType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfPart_convectionType( vData, &tmpType, face ) );
  convecType = static_cast<TdfConvectionType>( tmpType );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfPart::evaporationEnabled
 */
/*!
 * \brief  Retrieves the evaporation enabled flag
 *
 * \if CppDoc
 *   \param enabled  Return variable, flag indicating if evaporation
 *                   heat loss is enabled.
 * \endif
 * \param face  Face of the part to check
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns True if evaporation heat loss is enabled, False otherwise.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setEvaporationEnabled()
 */
inline TDF::TdfStatus TdfPart::evaporationEnabled( bool& enabled, TdfFace face ) const
{
  int tmpEnabled = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfPart_evaporationEnabled( vData, &tmpEnabled, face ) );
  enabled = TaiIntToBool( tmpEnabled );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfPart::relativeHumidity()
 */
/*!
 * \brief  Retrieves the relative humidity
 *
 *  This parameter is not used if the evaporation is not enabled for the part
 *  face.
 *
 * \if CppDoc
 *   \param property  Return value. The relative humidity percentage. If the
 *                    TdfProperty::type() of the returned property is
 *                    TdfDataType::WeatherTypeData then the humidity will be
 *                    set from the data in the weather file.
 * \endif
 * \param face  Part face to retrieve the relative humidity from.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the relative humidity
 *            percentage. If TdfProperty.type() returns
 *            TdfDataType.WeatherTypeData then the humidity will be set
 *            from the data in the weather file.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setRelativeHumidity()
 */
inline TDF::TdfStatus TdfPart::relativeHumidity( TdfProperty& property, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_relativeHumidity( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::hCoefficient
 */
/*!
 * \brief  Retrieves the constant value set for h coefficient
 *
 *  This parameter is not used if the current part type is
 *  TdfPart::StandardAssigned, TdfPart::Interpolated, or TdfPart::Terrain.
 *  This function will fail if a curve was used to specify the h coefficient.
 *
 * \if CppDoc
 *   \param property  Return value.  The h coefficient for the specified
 *                    part face, in W/m<sup>2</sup>-K.
 * \endif
 * \param face  Part face to retrieve the h coefficient from.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the h coefficient for the
 *            specified part face, in W/m^2-K.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setHcoefficient(), fluidTemperature()
 */
inline TDF::TdfStatus TdfPart::hCoefficient( TdfProperty& property, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_hCoefficient( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::fluidTemperature
 */
/*!
 * \brief  Retrieves the constant value set for fluid temperature
 *
 *  This parameter will be ignored if the current part type is
 *  TdfPart::StandardAssigned, TdfPart::Interpolated, or TdfPart::Terrain.
 *  This function will fail if a value is not used to specify the fluid
 *  temperature.
 *
 * \if CppDoc
 *   \param property  Return value.  The fluid temperature for the specified
 *                    part face, in Kelvin.
 * \endif
 * \param face  Part face to retrieve the fluid temperature from.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the fluid temperature
 *            for the specified part face, in Kelvin.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setFluidTemperature(), hCoefficient()
 */
inline TDF::TdfStatus TdfPart::fluidTemperature( TdfProperty& property, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_fluidTemperature( vData, property.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::libraryConvection
 */
/*!
 * \brief  Retrieves the library convection settings
 *
 *  The library convection settings are ignored unless the convection
 *  type is TdfPart::Library.
 *
 * \if CppDoc
 *   \param convec  Return value.  The library convection parameters.
 * \endif
 * \param face  Part face to retrieve the library convection data from.
 *              If face is TDF::Front, the data will be retrieved from
 *              the front side of the part.  If face is TDF::Back, the
 *              data will be retrieved from the back side.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfLibraryConvection containing the library
 *            convection parameters.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setLibraryConvection(), convectionType()
 */
inline TDF::TdfStatus TdfPart::libraryConvection( TdfLibraryConvection& convec, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_libraryConvection( vData, convec.vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::windConvectionAreaMultiplier
 */
/*!
 * \brief  Retrieves the wind convection area multiplier for this part
 *
 *  This function retrieves the wind convection area multiplier on the
 *  specified part face.  If TdfPart::Wind convection is not the current
 *  convection type, this parameter has no meaning.
 *
 * \if CppDoc
 *   \param mult  Return value.  The area multiplier for this part face.
 * \endif
 * \param face  Part face to retrieve the multiplier from.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the area multiplier for this part face.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setWindConvectionAreaMultiplier()
 */
inline TDF::TdfStatus TdfPart::windConvectionAreaMultiplier( float& mult, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_windConvectionAreaMultiplier( vData, &mult, face ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::backsideRadiationExchangeEnabled
 */
/*!
 * \brief  Checks to see if radiation exchange is enabled on the back
 *         side of the part.
 *
 * \return  Returns true if radiation exchange enabled on the back, false
 *          if it is not enabled.
 *
 * \sa  enableBacksideRadiationExchange()
 */
inline bool TdfPart::backsideRadiationExchangeEnabled() const
{
  return TaiIntToBool( TdfPart_backsideRadiationExchangeEnabled( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::terrain
 */
/*!
 * \brief  Retrieves the terrain data used to describe the part
 *
 *  This data is ignored if the current part type is not TdfPart::Terrain.
 *
 * \param terrainData  Return value.  The terrain data used to describe
 *                     the terrain type part.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfTerrainBase containing the data used to
 *            describe the terrain type part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTerrain()
 */
inline TDF::TdfStatus TdfPart::terrain( TdfTerrainBase& terrainData ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_terrain( vData, terrainData.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::engine
 */
/*!
 * \brief  Retrieves the engine data used to describe the part
 *
 *  This data is ignored if the current part type is not TdfPart::Engine.
 *  Some of the part properties for an engine type part are stored in
 *  the TdfPart class, so the following functions must be used to retrieve
 *  the part property data that is not stored in the TdfEnginePart class:
 * \verbatim
     TdfPart::paintUsed()
     TdfPart::surfaceCondition()
     TdfPart::paint()
     TdfPart::bypassSteadyState()
     TdfPart::initialTemperature()
     TdfPart::convectionType()
     TdfPart::hCoefficient()
     TdfPart::fluidTemperature()
     TdfPart::libraryConvection()
     TdfPart::windConvectionEnabled()
     TdfPart::windConvectionAreaMultiplier()
   \endverbatim
 *
 * \if CppDoc
 *   \param engineData  Return value.  The engine part data used to describe
 *                      the engine type part.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfEnginePart containing the data used to describe
 *            the engine type part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setEngine()
 */
inline TDF::TdfStatus TdfPart::engine( TdfEnginePart& engineData ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_engine( vData, engineData.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::exhaustStream
 */
/*!
 * \brief  Retrieves the exhaust stream data used to describe the part
 *
 *  This data is ignored if the current part type is not TdfPart::ExhaustStream.
 *  Some of the part properties for an exhaust stream type part are stored in
 *  the TdfPart class. TdfPart::material() must be used to retrieve
 *  the part property data that is not stored in the TdfExhaustStreamPart class:
 *
 * \if CppDoc
 *   \param exhaustStreamPartData  Return value.  The exhaust stream part
 *                                 data used to describe the exhaust stream type
 *                                 part.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfExhaustStreamPart containing the data used to
 *            describe the exhaust stream type part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfPart::exhaustStream( TdfExhaustStreamPart& exhaustStreamPartData ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_exhaustStream( vData, exhaustStreamPartData.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::interpElementCount
 */
/*!
 * \brief  Retrieves the number of assigned temperature elements in this
 *         interpolated type part
 *
 *  The interpolated element count is not used to describe the part unless
 *  the part type is set to TdfPart::Interpolated.
 *
 * \return  Returns the number of elements that have assigned temperatures
 *          in this part.
 *
 * \sa  validInterpElementID(), interpTemperatureCurveUsed(),
 *      interpElementTemperatureValue(), interpElementTemperatureCurve(),
 *      addInterpElement()
 */
inline int TdfPart::interpElementCount() const
{
  return TdfPart_interpElementCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfPart::interpElementID
 */
/*!
 * \brief  Retrieves the element id of the indexed element
 *
 *  Retrieves the index element id of the interpolated element.
 *
 * \param idx  Index of the element ID to retrieve.  This must be
 *             >= 0 and < interpElementCount()
 *
 * \return  Returns the element ID.  If the index is invalid,
 *          TDF::InvalidID is returned.
 *
 * \sa  interpElementCount(), validInterpElementID()
 */
inline int TdfPart::interpElementID( int idx ) const
{
  return TdfPart_interpElementID( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfPart::validInterpElementID
 */
/*!
 * \brief  Checks to see if the specified element ID is used as an assigned
 *         temperature element in this part
 *
 *  The interpolated elements are not used to describe the part unless
 *  the part type is set to TdfPart::Interpolated.
 *
 * \param elementID  ID of the element to look for in the part.
 *
 * \return  Returns true if the specified element is used as an assigned
 *          temperature element in this part, false otherwise
 *
 * \sa  interpElementCount(), interpTemperatureCurveUsed(),
 *      interpElementTemperatureValue(), interpElementTemperatureCurve(),
 *      addInterpElement(), interpElementID()
 */
inline bool TdfPart::validInterpElementID( int elementID ) const
{
  return TaiIntToBool( TdfPart_validInterpElementID( vData, elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::interpTemperatureCurveUsed
 */
/*!
 * \brief  Checks to see if a curve has been assigned to the assigned type
 *         element in this interpolated type part.
 *
 *  This function will return true if the specified element uses a curve
 *  to prescribe it's temperature.  If the element uses a value, or the
 *  element does not exist in the interpolated element data, this function
 *  will return false.
 *
 * \param elementID  ID of the element to check for curves.
 *
 * \return  Returns true if the element has a temperature curve assigned
 *          to it, false otherwise.
 *
 * \sa  interpElementTemperatureValue(), interpElementTemperatureCurve(),
 *      addInterpElement()
 */
inline bool TdfPart::interpTemperatureCurveUsed( int elementID ) const
{
  return TaiIntToBool( TdfPart_interpTemperatureCurveUsed( vData, elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::interpElementTemperatureValue
 */
/*!
 * \brief  Retrieves the assigned temperature from the specified element
 *
 *  This function will fail if the specified element does not exist in the
 *  interpolated element data, and it will fail if the element has it's
 *  temperature prescribed by a curve.
 *
 *  If the current part type is not TdfPart::Interpolated, this data is
 *  not used to describe the part.
 *
 * \param elementID  ID of the element to retrieve the temperature from
 * \if CppDoc
 *   \param temp  Return value.  Temperature assigned to the element,
 *                in Kelvin.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the temperature assigned to the element, in Kelvin.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  interpElementTemperatureCurve(), interpTemperatureCurveUsed(),
 *      addInterpElement()
 */
inline TDF::TdfStatus TdfPart::interpElementTemperatureValue( int elementID, float& temp ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_interpElementTemperatureValue( vData, elementID, &temp ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::interpElementTemperatureCurve
 */
/*!
 * \brief  Retrieves the assigned temperature curve from the specified element
 *
 *  This function will fail if the specified element does not exist in the
 *  interpolated element data, and it will fail if the element has it's
 *  temperature prescribed by a value.
 *
 *  If the current part type is not TdfPart::Interpolated, this data is
 *  not used to describe the part.
 *
 * \param elementID  ID of the element to retrieve the temperature from
 * \if CppDoc
 *   \param tempCurveID  Return value.  ID of the temperature curve assigned
 *                       to the element.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the ID of the temperature curve assigned to the element.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  interpElementTemperatureValue(), interpTemperatureCurveUsed(),
 *      addInterpElement()
 */
inline TDF::TdfStatus TdfPart::interpElementTemperatureCurve( int elementID,
                                                              int& tempCurveID ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfPart_interpElementTemperatureCurve( vData, elementID, &tempCurveID ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::advectionLinkCount
 */
/*!
 * \brief  Retrieves the number of advection links connected to this part
 *
 *  This count is only valid if the part is currently a TdfPart::Fluid
 *  type part.
 *
 * \return  Returns the number of advection links for this part
 *
 * \sa  advectionLink(), addAdvectionLink(const TdfAdvectionLink &),
 *      removeAdvectionLink(), changeAdvectionLink()
 */
inline int TdfPart::advectionLinkCount() const
{
  return TdfPart_advectionLinkCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfPart::advectionLink
 */
/*!
 * \brief  Retrieves the indexed advection link from this part
 *
 *  This function retrieves the specified advection link from this part.
 *
 *  Here is an example of how all advection links in a part can be
 *  retrieved:
 * \if CppDoc
 * \verbatim
     TdfAdvectionLink link;
     int nLinks = tdfpart.advectionLinkCount();
     for (int i = 0; i < nLinks; i++) {
       status = tdfpart.advectionLink( i, link );
       if (status == TDF::Success) {
         // Do something with the link
       }
     }
    \endverbatim
 * \elseif PyDoc
 * \verbatim
     nLinks = tdfpart.advectionLinkCount()
     for i in range( nLinks ):
       link = tdfpart.advectionLink( i )
       # Do something with the link
    \endverbatim
 * \endif
 *
 * \param idx   Index of the link to retrieve
 * \if CppDoc
 *   \param link  Return value.  The specified advection link.  This value
 *                is invalid if the return value from this function is not
 *                TDF::Success.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfAdvectionLink containing the advection link data
 *            from the part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  advectionLinkCount(), addAdvectionLink(const TdfAdvectionLink &),
 *      changeAdvectionLink(), removeAdvectionLink()
 */
inline TDF::TdfStatus TdfPart::advectionLink( int idx, TdfAdvectionLink& link ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_advectionLink( vData, idx, link.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::waterWashAvailable
 */
/*!
 * \brief  Returns whether water wash is available for a part.
 *
 *  The water wash is only available for TdfPart::Standard and
 *  TdfPart::MultiLayer part types comprised of shell or skin elements.
 *  The water wash is only present on the front surface of the part.
 *
 * \return  Returns true if the water wash is available, false otherwise.
 *
 * \sa  setWaterWashEnabled(), waterWashEnabled()
 */
inline bool TdfPart::waterWashAvailable() const
{
  return TaiIntToBool( TdfPart_waterWashAvailable( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::waterWashEnabled
 */
/*!
 * \brief  Returns whether water wash is enabled or not for a part.
 *
 *  This function returns true if the water wash is enabled for the
 *  current part.  The water wash is only available for TdfPart::Standard
 *  and TdfPart::MultiLayer part types.  The water wash is only present
 *  on the front surface of the part.
 *
 * \return  Returns true if the water wash is enabled, false otherwise.
 *
 * \sa  setWaterWashEnabled(), waterWashAvailable()
 */
inline bool TdfPart::waterWashEnabled() const
{
  return TaiIntToBool( TdfPart_waterWashEnabled( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::waterWashData
 */
/*!
 * \brief  Retrieves the water wash parameters for a part.
 *
 *  This class retrieves the parameters used to describe a water wash for
 *  the part.  A water wash is a fluid on the front surface of a part.
 *  this fluid is usually a film which flows from one fluid part
 *  to another.
 *
 * \if CppDoc
 *   \param waterWash Return value. Water wash parameters for the part.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfWaterWash containing the water wash parameters
 *            for the part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setWaterWashData(),
 *      waterWashEnabled(), setWaterWashEnabled()
 */
inline TDF::TdfStatus TdfPart::waterWashData( TdfWaterWash& waterWash ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_waterWashData( vData, waterWash.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::streamData
 */
/*!
 * \brief  Retrieves the stream parameters for a part.
 *
 *  This class retrieves the parameters specific to fluid stream part types.
 *  A stream part is a sequential group of fluid parts connected together
 *  via advection links, and convecting with a group of boundary parts.
 *
 * \if CppDoc
 *   \param stream  Return value.  Stream parameters to retrieve.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfStream containing the stream parameters to retrieve.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setStreamData()
 */
inline TDF::TdfStatus TdfPart::streamData( TdfStream& stream ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_streamData( vData, stream.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::fluidPositionDefined()
 */
/*!
 * \brief  Returns whether the fluid position is defined or not.
 *
 *  This class stores the position for fluid parts. This flag indicates that
 *  the position is defined. The position is only valid for fluid part types.
 *
 * \return  Returns true if a position is defined and valid, false otherwise.
 *
 * \sa  setFluidPositionDefined(), fluidPosition()
 */
inline bool TdfPart::fluidPositionDefined() const
{
  return TaiIntToBool( TdfPart_fluidPositionDefined( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::fluidPosition()
 */
/*!
 * \brief  Retrieves the position for the fluid part.
 *
 *  This class stores the position for fluid parts. The position is only valid
 *  for fluid part types.
 *
 * \if CppDoc
 *   \param x  Return value. The X position of the fluid, in meters.
 *   \param y  Return value. The Y position of the fluid, in meters.
 *   \param z  Return value. The Z position of the fluid, in meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns list [x, y, z]
 *           - The X position of the fluid, in meters.
 *           - The Y position of the fluid, in meters.
 *           - The Z position of the fluid, in meters.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setFluidPosition(), fluidPositionDefined()
 */
inline TDF::TdfStatus TdfPart::fluidPosition( float& x, float& y, float& z ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_fluidPosition( vData, &x, &y, &z ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::solarLampRadiance()
 */
/*!
 * \brief  Retrieves the radiance of the solar lamp part.
 *
 * \if CppDoc
 *   \param radiance  Return value. Radiance of the solar lamp part,
 *                    in W/(m^2-sr).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the radiance of the solar
 *            lamp, in W/(m^2-sr).
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSolarLampRadiance()
 */
inline TDF::TdfStatus TdfPart::solarLampRadiance( TdfProperty& radiance ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_solarLampRadiance( vData, radiance.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::solarLampCoordinateSystem()
 */
/*!
 * \brief Retrieves the coordinate system for the solar lamp
 *
 *   This function retrieves the TdfCoordinateSystem for the solar lamp.
 *   The solar lamp coordinate system is used to determine the orientation
 *   of the lamp's intensity falloff. Zero degrees zenith is indicated by
 *   the coordinate system's positive Z axis, whereas zero degrees azimuth
 *   is aligned to the positive X axis.
 *
 *   Note: Coordinate systems are only valid for solar lamp part types.
 *
 * \if CppDoc
 *   \param  cs Return value. The TdfCoordinateSystem for the solar lamp.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the TdfCoordinateSystem for the solar lamp.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSolarLampCoordinateSystem()
 */
inline TDF::TdfStatus TdfPart::solarLampCoordinateSystem( TdfCoordinateSystem& cs ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_solarLampCoordinateSystem( vData, cs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::solarLampSpectrum()
 */
/*!
 * \brief Retrieves the spectral shape of the solar energy for a solar lamp
 *        type part.
 *
 *  The spectral solar energy is only used to compute the transmittance and
 *  reflectance properties of transparent parts in the thermal simulation.
 *
 *  Note: The solar spectrum is only used by solar lamp type parts.
 *
 * \if CppDoc
 *   \param spectrum  Return value.  Solar spectrum for the lamp type part.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfSolarSpectrum for the lamp type part.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSolarLampSpectrum()
 */
inline TDF::TdfStatus TdfPart::solarLampSpectrum( TdfSolarSpectrum& spectrum ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_solarLampSpectrum( vData, spectrum.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::contactResistance
 */
/*!
 * \brief Returns the contact resistance assigned to the back face of the
 *        part.
 *
 * \if CppDoc
 *   \param contactResistance  Return value. The contact resistance assigned
 *                             to the back face of the part (m^2-K/W).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the contact resistance assigned to the back face
 *            of the part (m^2-K/W).
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setContactResistance()
 */
inline TDF::TdfStatus TdfPart::contactResistance( float& contactResistance ) const
{
  return static_cast<TDF::TdfStatus>( TdfPart_contactResistance( vData, &contactResistance ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::typeFromDescription
 */
/*!
 * \brief  Converts descriptive string to a part type.
 *
 *  The part type determines what properties must be set to describe the
 *  part.
 *
 * \param desc  Descriptive string to convert. This must exactly match
 *              the output from typeDescription().
 *
 * \return Returns the part type.
 *
 * \sa  typeDescription()
 */
inline TdfPart::TdfPartType TdfPart::typeFromDescription( const char* desc )
{
  return static_cast<TdfPartType>( TdfPart_typeFromDescription( desc ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::typeDescription
 */
/*!
 * \brief  Generates a descriptive string for a part type.
 *
 * \param partType  A part type.
 *
 * \return  Returns a descriptive string for the part type.
 *
 * \sa  typeFromDescription()
 */
inline const char* TdfPart::typeDescription( TdfPartType partType )
{
  return TdfPart_typeDescription( partType );
}


/*----------------------------------------------------------------------
 *  TdfPart::middleLayerTypeFromDescription
 */
/*!
 * \brief  Converts descriptive string to a middle layer type.
 *
 *  The middle layer type determines what properties must be set to
 *  describe the middle layer.
 *
 * \param desc  Descriptive string to convert. This must exactly match
 *              the output from middleLayerTypeDescription().
 *
 * \return Returns the middle layer type.
 *
 * \sa  middleLayerTypeDescription()
 */
inline TdfPart::TdfMidLayerType TdfPart::middleLayerTypeFromDescription( const char* desc )
{
  return static_cast<TdfMidLayerType>( TdfPart_middleLayerTypeFromDescription( desc ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::middleLayerTypeDescription
 */
/*!
 * \brief  Generates a descriptive string for a middle layer type.
 *
 * \param layerType  A middle layer type.
 *
 * \return  Returns a descriptive string for the middle layer type.
 *
 * \sa  middleLayerTypeFromDescription()
 */
inline const char* TdfPart::middleLayerTypeDescription( TdfMidLayerType layerType )
{
  return TdfPart_middleLayerTypeDescription( layerType );
}

/*----------------------------------------------------------------------
 *  TdfPart::convectionTypeFromDescription
 */
/*!
 * \brief  Converts descriptive string to a convection type.
 *
 *  The convection type determines what properties must be set to
 *  describe the convection.
 *
 * \param desc  Descriptive string to convert. This must exactly match
 *              the output from convectionTypeDescription().
 *
 * \return  Returns the convection type.
 *
 * \sa  convectionTypeDescription()
 */
inline TdfPart::TdfConvectionType TdfPart::convectionTypeFromDescription( const char* desc )
{
  return static_cast<TdfConvectionType>( TdfPart_convectionTypeFromDescription( desc ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::convectionTypeDescription
 */
/*!
 * \brief  Generates a descriptive string for a convection type.
 *
 * \param convecType  A convection type.
 *
 * \return Returns a descriptive string for the convection type.
 *
 * \sa  convectionTypeFromDescription()
 */
inline const char* TdfPart::convectionTypeDescription( TdfConvectionType convecType )
{
  return TdfPart_convectionTypeDescription( convecType );
}

/*----------------------------------------------------------------------
 *  TdfPart::containsShellElements
 */
/*!
 * \brief  Returns true if the part contains shell elements,
 *         false otherwise.  Shell elements are defined as elements
 *         that have a thickness and define a boundary, but are not
 *         surfaces to volume elements.
 *
 * \sa containsSurfaceElements(),
 *     containsVolumeElements()
 */
inline bool TdfPart::containsShellElements() const
{
  return TaiIntToBool( TdfPart_containsShellElements( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::containsVolumeElements
 */
/*!
 * \brief  Returns true if the part contains solid volume elements,
 *         false otherwise. Volume elements are defined as those elements
 *         that are tetrahedrons, prisms, or pyramids.
 *
 * \sa containsShellElements(),
 *     containsSurfaceElements()
 */
inline bool TdfPart::containsVolumeElements() const
{
  return TaiIntToBool( TdfPart_containsVolumeElements( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPart::containsSurfaceElements
 */
/*!
 * \brief  Returns true if the part contains surface elements,
 *         false otherwise. Surface elements are defined as those elements
 *         that create a surface around volume elements, and are exclusive
 *         from shell elements.
 *
 * \sa containsShellElements(),
 *     containsVolumeElements()
 */
inline bool TdfPart::containsSurfaceElements() const
{
  return TaiIntToBool( TdfPart_containsSurfaceElements( vData ) );
}

inline void TdfPart::setInternalData( const PartStruct& part,
                                      const CombinedTerrainData& terrain,
                                      const InterpPartData& interp,
                                      const AdvectionData& advec,
                                      const EnginePartData& engine,
                                      const WaterWashData& waterWash,
                                      const FluidStreamPartData& stream,
                                      const FluidPartData& fluidPart,
                                      const SolarLampPartData& solarLamp,
                                      const ExhaustStreamPartData& exhaustStream )
{
  TdfPart_setInternalData( vData,
                           &part,
                           &terrain,
                           &interp,
                           &advec,
                           &engine,
                           &waterWash,
                           &stream,
                           &fluidPart,
                           &solarLamp,
                           &exhaustStream );
}
inline void TdfPart::internalData( PartStruct& part,
                                   CombinedTerrainData& terrain,
                                   InterpPartData& interp,
                                   AdvectionData& advec,
                                   EnginePartData& engine,
                                   WaterWashData& waterWash,
                                   FluidStreamPartData& stream,
                                   FluidPartData& fluidPart,
                                   SolarLampPartData& solarLamp,
                                   ExhaustStreamPartData& exhaustStream ) const
{
  TdfPart_internalData( vData,
                        &part,
                        &terrain,
                        &interp,
                        &advec,
                        &engine,
                        &waterWash,
                        &stream,
                        &fluidPart,
                        &solarLamp,
                        &exhaustStream );
}

/*--------------------------------------------------------------------
  protected function definitions
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  private function definitions
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
#endif     /* end #ifndef TAI_TDF_PART_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfterrain.h
 *  \brief Definition of TdfTerrain class.
 *
 *  This file contains the definition of the TdfTerrain class, which
 *  is a data class provided for setting/retrieving terrain parameters
 *  data to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_TERRAIN_H
#  define TAI_TDF_TERRAIN_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfterrain-wrapper.h"
#  include "tdfterrainbase.h"


/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/

/*!
 * \class TdfTerrain
 * \brief Data class used to describe terrain data.
 *
 *  Terrain data is only used when a model is in a natural environment.
 *  This data class provides a way to describe the model environment.
 */
class TdfTerrain : public TdfTerrainBase
{
public:
  TdfTerrain();
  TdfTerrain( const TdfTerrain& src );
  ~TdfTerrain();
  TdfTerrain& operator=( const TdfTerrain& src );

  enum TdfTerrainType { Asphalt, Concrete, Foliage, Snow, Soil, Water, Swamp, AssignedTemp };
  enum TdfTerrainSubType {
    AverageSoil,
    ClaySoil,
    DesertSandSoil,
    GravelSoil,
    LoamSoil,
    PeatSoil,
    SandySoil,
    RockyFieldSoil,

    ConstantTempWater,
    EmpiricalWater,
    FirstPrinciplesWater,

    FreshSnow,
    OldDrySnow,
    RainedOnSnow,
    SurfaceMeltedSnow,
    UserSpecAbsorSnow,

    ShortGrassFoliage,
    TallGrassFoliage,
    ConiferousTreeFoliage,
    DeciduousTreeFoliage,
    MixedTreeFoliage,

    Interstate,
    Sidewalk,
    Runway,
    ParkingLot,
    HighwayBridge,
    HeavyPad,
    CountryRoad
  };

  enum TdfSnowCondition { DrivenOn, WindyRegion, LateSeason, Tundra, Undisturbed };
  enum TdfConcreteColor { NoColor, Black, Brown, ConcreteAbsor };
  enum TdfAsphaltCondition { Aged, New, AsphaltAbsor };
  enum TdfConcreteAsphaltWetness { CoveredDry, ExposedWet, TotallyWet };

  TdfStatus setType( TdfTerrainType type );
  TdfStatus setSubType( TdfTerrainSubType subType );
  TdfStatus setAbsorptivityModeled( bool modeled );
  TdfStatus setAbsorptivity( float absor );
  TdfStatus setSurfaceMoisture( float moist );
  TdfStatus setBulkMoisture( float moist );
  TdfStatus setDepth( float depth );
  TdfStatus setWaterClearness( float clear );
  TdfStatus setSnowCondition( TdfSnowCondition condition );
  TdfStatus setSnowMeltTime( float days );
  TdfStatus setFoliageGrowthFactor( float growth );
  TdfStatus setFoliageCoverFactor( float cover );
  TdfStatus setConcreteColor( TdfConcreteColor color );
  TdfStatus setAsphaltCondition( TdfAsphaltCondition condition );
  TdfStatus setConcreteAsphaltWetness( TdfConcreteAsphaltWetness wet );
  TdfStatus setCoreTemperature( float temp );
  TdfStatus setQuartzFraction( float quartz );
  TdfStatus setDewMass( float dew );
  TdfStatus setSurfaceCondition( int surfaceConditionID );
  TdfStatus setPaint( int paintID );
  TdfStatus setTemperatureValue( float temperature );
  TdfStatus setTemperatureCurve( int curveID );

  TdfTerrainType type() const;
  const char* name( TdfTerrainType type ) const;
  TdfTerrainSubType subType() const;
  bool absorptivityModeled() const;
  float absorptivity() const;
  float surfaceMoisture() const;
  float bulkMoisture() const;
  float depth() const;
  float waterClearness() const;
  TdfSnowCondition snowCondition() const;
  float snowMeltTime() const;
  float foliageGrowthFactor() const;
  float foliageCoverFactor() const;
  TdfConcreteColor concreteColor() const;
  TdfAsphaltCondition asphaltCondition() const;
  TdfConcreteAsphaltWetness concreteAsphaltWetness() const;
  float coreTemperature() const;
  float quartzFraction() const;
  float dewMass() const;

  bool paintUsed() const;
  TdfStatus surfaceCondition( int& surfCondID ) const;
  TdfStatus paint( int& paintID ) const;

  bool temperatureCurveUsed() const;
  TdfStatus temperatureValue( float& temperature ) const;
  TdfStatus temperatureCurve( int& curveID ) const;

private:
  friend class TdfLayeredTerrain;
  TdfTerrainInternal* vInternalData;
};

/*!
 * \enum TdfTerrain::TdfTerrainType
 *
 *  Enumerated value for defining the type of terrain.
 */
/*!
 * \var TdfTerrain::TdfTerrainType TdfTerrain::Asphalt
 *
 *  Used to indicate the terrain is Asphalt
 */
/*!
 * \var TdfTerrain::TdfTerrainType TdfTerrain::Concrete
 *
 *  Used to indicate the terrain is Concrete
 */
/*!
 * \var TdfTerrain::TdfTerrainType TdfTerrain::Foliage
 *
 *  Used to indicate the terrain is Foliage
 */
/*!
 * \var TdfTerrain::TdfTerrainType TdfTerrain::Snow
 *
 *  Used to indicate the terrain is Snow
 */
/*!
 * \var TdfTerrain::TdfTerrainType TdfTerrain::Soil
 *
 *  Used to indicate the terrain is Soil
 */
/*!
 * \var TdfTerrain::TdfTerrainType TdfTerrain::Water
 *
 *  Used to indicate the terrain is Water
 */
/*!
 * \var TdfTerrain::TdfTerrainType TdfTerrain::Swamp
 *
 *  Used to indicate the terrain is Swamp (Marsh)
 */
/*!
 * \var TdfTerrain::TdfTerrainType TdfTerrain::AssignedTemp
 *
 *  Used to indicate the terrain is an Assigned Temperature terrain.
 *  (used when terrain temperature is known - e.g. from measured data)
 */


/*!
 *  \enum TdfTerrain::TdfTerrainSubType
 *
 *  Enumerated type for specifying the sub type of each terrain model.
 *  For each terrain, there are various terrain types that can be used.
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::AverageSoil
 *  Subtype of the Soil model, Average soil
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::ClaySoil
 *  Subtype of the Soil model, Clay type soil
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::DesertSandSoil
 *  Subtype of the Soil model, Desert (Dry) sand soil
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::GravelSoil
 *  Subtype of the Soil model, Gravel soil
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::LoamSoil
 *  Subtype of the Soil model, Loamy soil
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::PeatSoil
 *  Subtype of the Soil model, Peat soil
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::SandySoil
 *  Subtype of the Soil model, Sandy soil
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::RockyFieldSoil
 *  Subtype of the Soil model, Rocky field soil
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::ConstantTempWater
 *  Subtype of the Water model, the constant temperature model (TCORE)
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::EmpiricalWater
 *  Subtype of the Water model, the empirical model
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::FirstPrinciplesWater
 *  Subtype of the Water model, the first principles model
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::FreshSnow
 *  Subtype of the Snow model, freshly fallen snow
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::OldDrySnow
 *  Subtype of the Snow model, old, dry snow
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::RainedOnSnow
 *  Subtype of the Snow model, snow that has been rained on
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::SurfaceMeltedSnow
 *  Subtype of the Snow model, snow whose surface has been melted
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::UserSpecAbsorSnow
 *  Subtype of the Snow model, snow whose solar absorptivity is specified
 *  by the user
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::ShortGrassFoliage
 *  Subtype of the Foliage model, short grass
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::TallGrassFoliage
 *  Subtype of the Foliage model, tall grass
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::ConiferousTreeFoliage
 *  Subtype of the Foliage model, coniferous (needle bearing) trees
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::DeciduousTreeFoliage
 *  Subtype of the Foliage model, deciduous (leaf bearing) trees
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::MixedTreeFoliage
 *  Subtype of the Foliage model, mixed deciduous and coniferous trees
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::CountryRoad
 *  Subtype of the Asphalt model, a country road
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::HeavyPad
 *  Subtype of the Concrete model, a thick, heavy slab
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::HighwayBridge
 *  Subtype of the Asphalt and Concrete models, bridge on a major highway
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::Interstate
 *  Subtype of the Asphalt and Concrete models, an interstate freeway
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::ParkingLot
 *  Subtype of the Asphalt and Concrete models, a parking lot
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::Runway
 *  Subtype of the Asphalt and Concrete models, an airport runway
 */
/*!
 *  \var TdfTerrain::TdfTerrainSubType  TdfTerrain::Sidewalk
 *  Subtype of the Concrete model, a city sidewalk
 */


/*!
 *  \enum TdfTerrain::TdfSnowCondition
 *
 *  Enumerated type for specifying the condition of the snow.
 */
/*!
 *  \var TdfTerrain::TdfSnowCondition  TdfTerrain::DrivenOn
 *  Snow that has been compacted by vehicles
 */
/*!
 *  \var TdfTerrain::TdfSnowCondition  TdfTerrain::WindyRegion
 *  Snow that has been compacted somewhat by the actions of blowing
 *  wind.  This condition is for very windy areas, not areas where the
 *  wind only blows occasionally.
 */
/*!
 *  \var TdfTerrain::TdfSnowCondition  TdfTerrain::LateSeason
 *  Snow that has been settling all winter
 */
/*!
 *  \var TdfTerrain::TdfSnowCondition  TdfTerrain::Tundra
 *  Tundra type snow
 */
/*!
 *  \var TdfTerrain::TdfSnowCondition  TdfTerrain::Undisturbed
 *  Snow that has not been disturbed
 */


/*!
 *  \enum TdfTerrain::TdfConcreteColor
 *
 *  Enumerated type for specifying the color of concrete.  The
 *  color is used to estimate the solar absorptivity of the concrete.
 */
/*!
 *  \var TdfTerrain::TdfConcreteColor  TdfTerrain::Black
 *  Concrete is colored black.  A solar absorptivity of 0.91 is used
 *  for black concrete.
 */
/*!
 *  \var TdfTerrain::TdfConcreteColor  TdfTerrain::Brown
 *  Concrete is colored brown.  A solar absorptivity of 0.87 is used
 *  for brown concrete.
 */
/*!
 *  \var TdfTerrain::TdfConcreteColor  TdfTerrain::NoColor
 *  Concrete has not been colored.  A solar absorptivity of 0.64 is used
 *  for uncolored concrete.
 */
/*!
 *  \var TdfTerrain::TdfConcreteColor  TdfTerrain::ConcreteAbsor
 *  A specified solar absorptivity value is used for the concrete.  The
 *  TdfTerrain::setAbsorptivity() function should be used to specify the
 *  absorptivity.
 */


/*!
 *  \enum TdfTerrain::TdfAsphaltCondition
 *
 *  Enumerated type for specifying the condition of asphalt.  The
 *  color is used to estimate the solar absorptivity of the asphalt.
 */
/*!
 *  \var TdfTerrain::TdfAsphaltCondition  TdfTerrain::New
 *  New asphalt.  A solar absorptivity of 0.93 is used for new asphalt.
 */
/*!
 *  \var TdfTerrain::TdfAsphaltCondition  TdfTerrain::Aged
 *  Aged asphalt.  A solar absorptivity of 0.85 is used for aged asphalt.
 */
/*!
 *  \var TdfTerrain::TdfAsphaltCondition  TdfTerrain::AsphaltAbsor
 *  A specified solar absorptivity os used for the asphalt.  The
 *  TdfTerrain::setAbsorptivity() function should be used to specify the
 *  absorptivity.
 */


/*!
 *  \enum TdfTerrain::TdfConcreteAsphaltWetness
 *
 *  Enumerated type for specifying the wetness of concrete and asphalt surfaces
 */
/*!
 *  \var TdfTerrain::TdfConcreteAsphaltWetness  TdfTerrain::CoveredDry
 *  Concrete/Asphalt is covered, and does not get wet
 */
/*!
 *  \var TdfTerrain::TdfConcreteAsphaltWetness  TdfTerrain::ExposedWet
 *  Concrete/Asphalt is exposed to the elements, and does get wet
 */
/*!
 *  \var TdfTerrain::TdfConcreteAsphaltWetness  TdfTerrain::TotallyWet
 *  Concrete/Asphalt is wet
 */

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfTerrain::TdfTerrain
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs a default terrain.  The default terrain
 *  type is TdfTerrain::Soil, and the sub type is TdfTerrain::AverageSoil.
 *
 * \sa  TdfTerrain(const TdfTerrain &),  ~TdfTerrain()
 */
inline TdfTerrain::TdfTerrain() : TdfTerrainBase( TAI_INTERNAL_SKIP() )
{
  vInternalData = TdfTerrain_Constructor();
  setInternalPointer( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::TdfTerrain
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfTerrain(),  ~TdfTerrain()
 */
inline TdfTerrain::TdfTerrain( const TdfTerrain& src ) : TdfTerrainBase( TAI_INTERNAL_SKIP() )
{
  vInternalData = TdfTerrain_CopyConstructor( src.vInternalData );
  setInternalPointer( vInternalData );
}

/*----------------------------------------------------------------------
 *  TdfTerrain::~TdfTerrain
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfTerrain(),  TdfTerrain(const TdfTerrain &)
 */
inline TdfTerrain::~TdfTerrain()
{
  setInternalPointer( 0 );
  TdfTerrain_Destructor( vInternalData );
}

/*----------------------------------------------------------------------
 *  TdfTerrain::operator=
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
 * \sa  TdfTerrain(const TdfTerrain &)
 */
inline TdfTerrain& TdfTerrain::operator=( const TdfTerrain& src )
{
  TdfTerrain_OperatorAssignment( vInternalData, src.vInternalData );
  return *this;
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setType
 */
/*!
 * \brief  Sets the terrain type
 *
 * \param type  Type of terrain to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  type(), setSubType()
 */
inline TDF::TdfStatus TdfTerrain::setType( TdfTerrainType type )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setType( vInternalData, type ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setSubType
 */
/*!
 * \brief  Sets the sub type of the terrain.
 *
 *  It is left up to the user to verify that the sub type that is being
 *  set is valid for the current terrain type.  No checking is done
 *  until the thermal model is run.
 *
 * \par NOTE
 *   It is recommended that the terrain type be set before the sub type
 *   is set.  Some sub types require the automatic setting of other
 *   fields in the data which may be prevented if the terrain type is
 *   not set to the correct value.
 *
 * \param subType  Terrain sub type to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  subType(), setType()
 */
inline TDF::TdfStatus TdfTerrain::setSubType( TdfTerrainSubType subType )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setSubType( vInternalData, subType ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setAbsorptivityModeled
 */
/*!
 * \brief  Sets the flag that indicates whether the solar absorptivity will
 *         be modeled or measured
 *
 * \param modeled  Flag indicating whether the solar absorptivity will
 *                 be modeled or measured.  If true, the absorptivity will
 *                 be modeled.  If false, it will be measured.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  absorptivityModeled(), setAbsorptivity()
 */
inline TDF::TdfStatus TdfTerrain::setAbsorptivityModeled( bool modeled )
{
  return static_cast<TDF::TdfStatus>(
    TdfTerrain_setAbsorptivityModeled( vInternalData, TaiBoolToInt( modeled ) ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setAbsorptivity
 */
/*!
 * \brief  Sets the measured solar absorptivity value
 *
 *  Sets the solar absorptivity that is used if the solar absorptivity
 *  is measured.  If not measured, this value will be ignored.
 *
 * \param absor  Solar absorptivity to use for the terrain.  This value
 *               must be in the range [0.0 - 1.0].
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  absorptivity(), setAbsorptivityModeled()
 */
inline TDF::TdfStatus TdfTerrain::setAbsorptivity( float absor )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setAbsorptivity( vInternalData, absor ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setSurfaceMoisture
 */
/*!
 * \brief  Sets the surface moisture volume concentration for the terrain
 *
 *  The surface moisture volume concentration is used in the
 *  TdfTerrain::Soil and TdfTerrain::Foliage terrains.  Setting this
 *  value for other terrain types has no effect.
 *
 *  Valid surface moisture volume concentrations are in the range [0.0 - 1.0].
 *  Surface moisture volume concentrations that are outside of this
 *  range will cause this function to fail.
 *
 *  Settings that are available in the GUI interface correspond to
 *  \arg  Dry       0.0
 *  \arg  Moderate  0.2
 *  \arg  Saturated 0.3
 *
 * \param moist  Surface moisture volume concentration to set (dimensionless)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  surfaceMoisture(), setBulkMoisture()
 */
inline TDF::TdfStatus TdfTerrain::setSurfaceMoisture( float moist )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setSurfaceMoisture( vInternalData, moist ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setBulkMoisture
 */
/*!
 * \brief  Sets the bulk moisture volume concentration for the terrain
 *
 *  The bulk moisture volume concentration is used in the TdfTerrain::Soil
 *  and TdfTerrain::Foliage terrains.  Setting this value for other
 *  terrain types has no effect.
 *
 *  Valid bulk moisture volume concentrations are in the range [0.0 - 1.0].
 *  Surface moisture volume concentrations that are outside of this
 *  range will cause this function to fail.
 *
 *  Settings that are available in the GUI interface correspond to
 *  \arg  Dry       0.0
 *  \arg  Moderate  0.2
 *  \arg  Saturated 0.3
 *
 * \param moist  Bulk moisture volume concentration to set (dimensionless)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  bulkMoisture(), setSurfaceMoisture()
 */
inline TDF::TdfStatus TdfTerrain::setBulkMoisture( float moist )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setBulkMoisture( vInternalData, moist ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setDepth
 */
/*!
 * \brief  Sets the depth of the terrain
 *
 *  The depth setting is used for the TdfTerrain::Water, TdfTerrain::Snow,
 *  and TdfTerrain::Swamp terrains.  Setting this value for other terrain
 *  types has no effect.
 *
 * \param depth  Depth of the water/snow/swamp, in meters.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  depth()
 */
inline TDF::TdfStatus TdfTerrain::setDepth( float depth )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setDepth( vInternalData, depth ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setWaterClearness
 */
/*!
 * \brief  Sets the solar attenutation of water
 *
 *  The solar attenuation is used for the TdfTerrain::Water and
 *  TdfTerrain::Swamp terrains.  Setting this value for other terrain
 *  types has no effect.
 *
 *  The valid range of values for the solar attenutation is [0.05 - 1.0].
 *  Settings outside of this range will cause this function to fail.
 *
 *  Settings that are available in the GUI interface correspond to
 *   \arg  Clear  0.05
 *   \arg  Turbid 1.00
 *
 * \param clear  Solar attenuation value to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  waterClearness()
 */
inline TDF::TdfStatus TdfTerrain::setWaterClearness( float clear )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setWaterClearness( vInternalData, clear ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setSnowCondition
 */
/*!
 * \brief  Sets the snow condition
 *
 *  The snow condition is used only for the TdfTerrain::Snow terrain.
 *  Setting this value for other terrain types has no effect.
 *
 * \param condition  Snow condition to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  snowCondition()
 */
inline TDF::TdfStatus TdfTerrain::setSnowCondition( TdfSnowCondition condition )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setSnowCondition( vInternalData, condition ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setSnowMeltTime
 */
/*!
 * \brief  Sets the time that the snow has been melting
 *
 *  The snow melt time is used only by the TdfTerrain::Snow terrain type,
 *  and only for the TdfTerrain::SurfaceMeltedSnow sub type.  Setting this
 *  value for other snow sub types (as well as other terrain types) has
 *  no effect.
 *
 * \param days  Number of days the snow has been melting for.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  snowMeltTime()
 */
inline TDF::TdfStatus TdfTerrain::setSnowMeltTime( float days )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setSnowMeltTime( vInternalData, days ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setFoliageGrowthFactor
 */
/*!
 * \brief  Sets the growing factor for the terrain
 *
 *  The growth factor is the growing state of the foliage in the terrain.
 *  It is only used for the TdfTerrain::Foliage and TdfTerrain::Swamp
 *  terrains.  Setting this value for other terrain types has no effect.
 *
 *  The valid range for growing factors is [0.0 - 1000.0].  Values outside
 *  of this range will cause this function to fail.
 *
 *  Settings that are available in the GUI interface correspond to
 *  \arg Growing  0.0
 *  \arg Intermediate 5.0
 *  \arg Dormant 1000.0
 *
 * \param growth  The growing factor to set (dimensionless)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  foliageGrowthFactor(), setFoliageCoverFactor()
 */
inline TDF::TdfStatus TdfTerrain::setFoliageGrowthFactor( float growth )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setFoliageGrowthFactor( vInternalData, growth ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setFoliageCoverFactor
 */
/*!
 * \brief  Sets the cover factor for the terrain
 *
 *  The cover factor is the amount of coverage that the foliage in the
 *  terrain provides.  It is only used for the TdfTerrain::Foliage and
 *  TdfTerrain::Swamp terrains.  Setting this value for other terrain
 *  types has no effect.
 *
 *  The valid range for cover factors is [0.0 - 1.0].  Values outside
 *  of this range will cause this function to fail.
 *
 *  Settings that are available in the GUI interface correspond to
 *  \arg No Foliage 0.0
 *  \arg Intermediate 0.75
 *  \arg Complete Coverage 1.0
 *
 * \param cover  The cover factor to set (dimensionless)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  foliageCoverFactor(), setFoliageGrowthFactor()
 */
inline TDF::TdfStatus TdfTerrain::setFoliageCoverFactor( float cover )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setFoliageCoverFactor( vInternalData, cover ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setConcreteColor
 */
/*!
 * \brief  Sets the color of the concrete
 *
 *  The concrete color is used only by the TdfTerrain::Concrete terrain.
 *  Setting this value for other terrain types has no effect.
 *
 * \param color  Color of the concrete to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  concreteColor()
 */
inline TDF::TdfStatus TdfTerrain::setConcreteColor( TdfConcreteColor color )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setConcreteColor( vInternalData, color ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setAsphaltCondition
 */
/*!
 * \brief  Sets the asphalt age condition
 *
 *  The asphalt condition is used only by the TdfTerrain::Asphalt terrain.
 *  Setting this value for other terrain types has no effect.
 *
 * \param condition  Asphalt age condition to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  asphaltCondition()
 */
inline TDF::TdfStatus TdfTerrain::setAsphaltCondition( TdfAsphaltCondition condition )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setAsphaltCondition( vInternalData, condition ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setConcreteAsphaltWetness
 */
/*!
 * \brief  Sets the surface wetness condition of asphalt and concrete
 *
 *  The surface wetness condition is used only by the TdfTerrain::Asphalt
 *  and TdfTerrain::Concrete terrains.  Setting this value for other
 *  terrain types has no effect.
 *
 * \param wet  Surface wetness condition to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  concreteAsphaltWetness()
 */
inline TDF::TdfStatus TdfTerrain::setConcreteAsphaltWetness( TdfConcreteAsphaltWetness wet )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setConcreteAsphaltWetness( vInternalData, wet ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setCoreTemperature
 */
/*!
 * \brief  Sets the core temperature of the terrain.
 *
 *  The core temperature is used by all terrains.
 *
 * \param temp  Core temperature of the terrain, in Kelvin.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  coreTemperature()
 */
inline TDF::TdfStatus TdfTerrain::setCoreTemperature( float temp )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setCoreTemperature( vInternalData, temp ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setQuartzFraction
 */
/*!
 * \brief  Sets the quartz rock fraction for the terrain.
 *
 *  The fraction of quartz content is used only by the TdfTerrain::Soil
 *  terrain type and only by the TdfTerrain::RockyFieldSoil soil sub type.
 *  Setting this value for other sub types (or other terrain types) has
 *  no effect.
 *
 *  The range of valid values is [0.0 - 1.0].  Values outside of this
 *  range will cause this function to fail.
 *
 * \param quartz  Fraction of quartz content in the rocky field
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  quartzFraction()
 */
inline TDF::TdfStatus TdfTerrain::setQuartzFraction( float quartz )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setQuartzFraction( vInternalData, quartz ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setDewMass
 */
/*!
 * \brief  Sets the mass of dew on the terrain
 *
 *  The dew mass is the mass of dew per unit area on the terrain.  It is
 *  used for the TdfTerrain::Foliage and TdfTerrain::Swamp terrains.
 *  Setting this value for other terrain types has no effect.
 *
 *  The valid range of values is [0.0 - 1.0].  Values outside of this range
 *  will cause this function to fail.
 *
 *  Settings that are available in the GUI interface correspond to
 *  \arg Dry 0.0
 *  \arg Moderate 0.1
 *  \arg Wet 0.5
 *
 * \param dew  dew mass to set, in kg/m^2
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  dewMass()
 */
inline TDF::TdfStatus TdfTerrain::setDewMass( float dew )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setDewMass( vInternalData, dew ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setSurfaceCondition
 */
/*!
 * \brief  Sets the surface condition to use for the signature/BRDF solution
 *
 *  For all terrain types except 'Assigned Temp', the surface condition is
 *  used ONLY for signature/BRDF calculations.  If the thermal model is the
 *  only thing that is being run this field can be ignored. This is because a
 *  surface model is used in the thermal model to determine what the emissivity
 *  of the terrain is.
 *
 *  For the 'Assigned Temp' terrain type the surface condition is used to
 *  obtain emissivity and absorptivity for the thermal solution.
 *
 *  For all terrain types, if a signature model is being run either a surface
 *  condition or a paint must be specified. This is because there is no
 *  corresponding surface model for the signature solution.
 *
 *  Surface conditions and paints are mutually exclusive.  Either a paint
 *  or a surface condition can be specified, not both.  If a paint has
 *  already been specified, setting a surface condition will replace the
 *  paint.
 *
 * \param surfaceConditionID  ID of the surface condition to use for this terrain.
 *                            The ID must be a valid surface condition.  If not,
 *                            attempting to set the TdfTerrain in TdfIO will result
 *                            in a TDF::Failure.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  surfaceCondition(), setPaint()
 */
inline TDF::TdfStatus TdfTerrain::setSurfaceCondition( int surfaceConditionID )
{
  return static_cast<TDF::TdfStatus>(
    TdfTerrain_setSurfaceCondition( vInternalData, surfaceConditionID ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setPaint
 */
/*!
 * \brief  Sets the paint to use for the signature/BRDF solution
 *
 *  For all terrain types except 'Assigned Temp', The paint is used ONLY
 *  for signature/BRDF calculations.  If the thermal model is the only thing
 *  that is being run this field can be ignored. This is because a surface model
 *  is used in the thermal model to determine what the emissivity of the terrain is.
 *
 *  For the 'Assigned Temp' terrain type, the paint is used to obtain
 *  emissivity and absorptivity for the thermal solution.
 *
 *  For all terrain types, if a signature model is being run either a
 *  surface condition or a paint must be specified. This is because there is
 *  no corresponding surface model for the signature solution.
 *
 *  Surface conditions and paints are mutually exclusive.  Either a paint
 *  or a surface condition can be specified, not both.  If a paint has
 *  already been specified, setting a surface condition will replace the
 *  paint.
 *
 * \param paintID  ID of the paint to use for this terrain.
 *                 The ID must be a valid paint.  If not, attempting to
 *                 set the TdfTerrain in TdfIO will result in a TDF::Failure.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  paint(), setSurfaceCondition()
 */
inline TDF::TdfStatus TdfTerrain::setPaint( int paintID )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setPaint( vInternalData, paintID ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setTemperatureValue
 */
/*!
 * \brief  Sets the temperature value to use for setting the terrain
 *         temperature during the thermal solution and signature/BRDF
 *         calculations.
 *
 *  This setting is used for the TdfTerrain::AssignedTemp terrain.
 *  Setting this value for other terrain types has no effect.
 *
 * \param temperature Temperature of the terrain (Kelvin)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setTemperatureCurve()
 */
inline TDF::TdfStatus TdfTerrain::setTemperatureValue( float temperature )
{
  return static_cast<TDF::TdfStatus>(
    TdfTerrain_setTemperatureValue( vInternalData, temperature ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::setTemperatureCurve
 */
/*!
 * \brief  Sets the temperature curve to use for setting the terrain
 *         temperature during the thermal solution and signature/BRDF
 *         calculations.
 *
 *  This setting is used for the TdfTerrain::AssignedTemp terrain.
 *  Setting this value for other terrain types has no effect.
 *
 * \param curveID  ID of the temperature curve to use for this terrain.
 *                 The ID must be a valid temperature curve.  If not,
 *                 attempting to set the TdfTerrain in TdfIO will result
 *                 in a TDF::Failure.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setTemperatureValue()
 */
inline TDF::TdfStatus TdfTerrain::setTemperatureCurve( int curveID )
{
  return static_cast<TDF::TdfStatus>( TdfTerrain_setTemperatureCurve( vInternalData, curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::type
 */
/*!
 * \brief  Retrieves the terrain type
 *
 * \return  Returns the type of this terrain
 *
 * \sa  setType(), subType()
 */
inline TdfTerrain::TdfTerrainType TdfTerrain::type() const
{
  return static_cast<TdfTerrainType>( TdfTerrain_type( vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::name
 */
/*!
 * \brief  Retrieves the name for the specified terrain type
 *
 * \return  Returns the name of this type of terrain
 *
 * \sa  type()
 */
inline const char* TdfTerrain::name( TdfTerrainType type ) const
{
  return TdfTerrain_name( vInternalData, type );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::subType
 */
/*!
 * \brief  Retrieves the terrain sub type
 *
 * \return  Returns the sub type of this terrain
 *
 * \sa  setSubType(), type()
 */
inline TdfTerrain::TdfTerrainSubType TdfTerrain::subType() const
{
  return static_cast<TdfTerrain::TdfTerrainSubType>( TdfTerrain_subType( vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::absorptivityModeled
 */
/*!
 * \brief  Checks to see if the solar absorptivity is modeled or measured
 *
 * \return  Returns true if the solar absorptivity is modeled, false if
 *          it is measured for this terrain.
 *
 * \sa  setAbsorptivityModeled(), absorptivity()
 */
inline bool TdfTerrain::absorptivityModeled() const
{
  return TaiIntToBool( TdfTerrain_absorptivityModeled( vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::absorptivity
 */
/*!
 * \brief  Retrieves the solar absorptivity setting
 *
 *  The solar absorptivity may be modeled or measured.  If it is measured,
 *  the value that is returned here is the solar absorptivity that will
 *  be used in the model.  If the solar absorptivity is modeled, this value
 *  is not used in the terrain model.
 *
 * \return  Returns the solar absorptivity that has been set for this terrain
 *
 * \sa  setAbsorptivity(), absorptivityModeled()
 */
inline float TdfTerrain::absorptivity() const
{
  return TdfTerrain_absorptivity( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::surfaceMoisture
 */
/*!
 * \brief  Retrieves the surface moisture volume concentration
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is either TdfTerrain::Foliage or TdfTerrain::Soil.  All other
 *  terrain types ignore this parameter.
 *
 *  A further explanation of the surface moisture is provided in the
 *  setSurfaceMoisture() function documentation.
 *
 * \return  Returns the surface moisture volume concentration (dimensionless)
 *
 * \sa  setSurfaceMoisture(), bulkMoisture()
 */
inline float TdfTerrain::surfaceMoisture() const
{
  return TdfTerrain_surfaceMoisture( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::bulkMoisture
 */
/*!
 * \brief  Retrieves the bulk moisture volume concentration
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is either TdfTerrain::Foliage or TdfTerrain::Soil.  All other
 *  terrain types ignore this parameter.
 *
 *  A further explanation of the bulk moisture is provided in the
 *  setBulkMoisture() function documentation.
 *
 * \return  Returns the bulk moisture volume concentration (dimensionless)
 *
 * \sa  setBulkMoisture(), surfaceMoisture()
 */
inline float TdfTerrain::bulkMoisture() const
{
  return TdfTerrain_bulkMoisture( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::depth
 */
/*!
 * \brief  Retrieves the depth of the terrain
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is either TdfTerrain::Water, TdfTerrain::Swamp, or
 *  TdfTerrain::Snow.  All other terrain types ignore this parameter.
 *
 * \return  Returns the terrain depth, in meters
 *
 * \sa  setDepth()
 */
inline float TdfTerrain::depth() const
{
  return TdfTerrain_depth( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::waterClearness
 */
/*!
 * \brief  Retrieves the solar attenutation of the terrain
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is either TdfTerrain::Water or TdfTerrain::Swamp.  All other
 *  terrain types ignore this parameter.
 *
 * \return  Returns the solar attenuation of the terrain (dimensionless)
 *
 * \sa  setWaterClearness()
 */
inline float TdfTerrain::waterClearness() const
{
  return TdfTerrain_waterClearness( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::snowCondition
 */
/*!
 * \brief  Retrieves the snow condition
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is TdfTerrain::Snow.  All other terrain types ignore this
 *  parameter.
 *
 * \return  Returns the snow condition of the terrain
 *
 * \sa  setSnowCondition(), snowMeltTime()
 */
inline TdfTerrain::TdfSnowCondition TdfTerrain::snowCondition() const
{
  return static_cast<TdfSnowCondition>( TdfTerrain_snowCondition( vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::snowMeltTime
 */
/*!
 * \brief  Retrieves the snow melt time
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is TdfTerrain::Snow and the sub type is
 *  TdfTerrain::SurfaceMeltedSnow.  All other terrain types ignore this
 *  parameter
 *
 * \return  Returns the time that the terrain has been melting, in days
 *
 * \sa  setSnowMeltTime(), snowCondition()
 */
inline float TdfTerrain::snowMeltTime() const
{
  return TdfTerrain_snowMeltTime( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::foliageGrowthFactor
 */
/*!
 * \brief  Retrieves the foliage growing factor
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is either TdfTerrain::Foliage or TdfTerrain::Swamp.  All other
 *  terrain types ignore this parameter.
 *
 * \return  Returns the folaige growing factor of the terrain (dimensionless)
 *
 * \sa  setFoliageGrowthFactor(), foliageCoverFactor()
 */
inline float TdfTerrain::foliageGrowthFactor() const
{
  return TdfTerrain_foliageGrowthFactor( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::foliageCoverFactor
 */
/*!
 * \brief  Retrieves the foliage cover factor
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is either TdfTerrain::Foliage or TdfTerrain::Swamp.  All other
 *  terrain types ignore this parameter.
 *
 * \return  Returns the foliage cover factor of the terrain (dimensionless)
 *
 * \sa  setFoliageCoverFactor(), foliageGrowthFactor()
 */
inline float TdfTerrain::foliageCoverFactor() const
{
  return TdfTerrain_foliageCoverFactor( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::concreteColor
 */
/*!
 * \brief  Retrieves the concrete color
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is TdfTerrain::Concrete.  All other terrain types ignore this
 *  parameter.
 *
 * \return  Returns the concrete color that has been set for the terrain
 *
 * \sa  setConcreteColor()
 */
inline TdfTerrain::TdfConcreteColor TdfTerrain::concreteColor() const
{
  return static_cast<TdfConcreteColor>( TdfTerrain_concreteColor( vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::asphaltCondition
 */
/*!
 * \brief  Retrieves the asphalt age condition
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is TdfTerrain::Asphalt.  All other terrain types ignore this
 *  parameter.
 *
 * \return  Returns the asphalt age condition of the terrain
 *
 * \sa  setAsphaltCondition()
 */
inline TdfTerrain::TdfAsphaltCondition TdfTerrain::asphaltCondition() const
{
  return static_cast<TdfAsphaltCondition>( TdfTerrain_asphaltCondition( vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::concreteAsphaltWetness
 */
/*!
 * \brief  Retrieves the surface wetness condition of the terrain
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is either TdfTerrain::Concrete or TdfTerrain::Asphalt.  All
 *  other terrain types ignore this parameter.
 *
 * \return  Returns the surface wetness condition of the terrain
 *
 * \sa  setConcreteAsphaltWetness()
 */
inline TdfTerrain::TdfConcreteAsphaltWetness TdfTerrain::concreteAsphaltWetness() const
{
  return static_cast<TdfConcreteAsphaltWetness>(
    TdfTerrain_concreteAsphaltWetness( vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::coreTemperature
 */
/*!
 * \brief  Retrieves the core temperature of the terrain
 *
 * \return  Returns the core temperature, in Kelvin
 *
 * \sa  setCoreTemperature()
 */
inline float TdfTerrain::coreTemperature() const
{
  return TdfTerrain_coreTemperature( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::quartzFraction
 */
/*!
 * \brief  Retrieves the quartz fraction of the terrain
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type TdfTerrain::Soil, and the subtype is TdfTerrain::RockyFieldSoil.
 *  All other terrain types ignore this parameter.
 *
 * \return  Returns the quartz fraction of the terrain
 *
 * \sa  setQuartzFraction()
 */
inline float TdfTerrain::quartzFraction() const
{
  return TdfTerrain_quartzFraction( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::dewMass
 */
/*!
 * \brief  Retrieves the dew mass setting of the terrain
 *
 *  This parameter is only used to describe the terrain if the terrain
 *  type is either TdfTerrain::Foliage or TdfTerrain::Swamp.  All other
 *  terrain types ignore this parameter.
 *
 * \return  Returns the dew mass of the terrain, in kg/m^2
 *
 * \sa  setDewMass()
 */
inline float TdfTerrain::dewMass() const
{
  return TdfTerrain_dewMass( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::paintUsed
 */
/*!
 * \brief  Checks to see if a paint has been specified
 *
 * \return  Returns true if a paint has been set, false if a surface
 *          condition has been set.
 *
 * \sa  setPaint(), setSurfaceCondition(), paint(), surfaceCondition()
 */
inline bool TdfTerrain::paintUsed() const
{
  return TaiIntToBool( TdfTerrain_paintUsed( vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::surfaceCondition
 */
/*!
 * \brief  Retrieves the surface condition that has been set for this terrain
 *
 *  Surface conditions only apply if a signature/BRDF model is setup.  If the
 *  terrain has been set to use a paint instead of a surface condition
 *  this function WILL fail.  In that case, the paint() function must be
 *  used instead.  Check the paintUsed() setting to determine whether a
 *  surface condition or a paint has been specified.
 *
 * \if CppDoc
 *   \param surfCondID  Return value.  The ID of the surface condition.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the ID of the surface condition.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setSurfaceCondition(), paintUsed(), paint()
 */
inline TDF::TdfStatus TdfTerrain::surfaceCondition( int& surfCondID ) const
{
  return static_cast<TdfStatus>( TdfTerrain_surfaceCondition( vInternalData, &surfCondID ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::paint
 */
/*!
 * \brief  Retrieves the paint that has been set for this terrain.
 *
 *  Paints only apply if a signature/BRDF model is setup.  If the terrain has
 *  been set to use a surface condition instead of a paint this function
 *  WILL fail.  In that case, the surfaceCondition() function must be used
 *  instead.  Check the paintUsed() setting to determine whether a
 *  surface condition or a paint has been specified.
 *
 * \if CppDoc
 *   \param paintID  Return value.  The ID of the paint that has been set.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the ID of the paint that has been set.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setPaint(), paintUsed(), surfaceCondition()
 */
inline TDF::TdfStatus TdfTerrain::paint( int& paintID ) const
{
  return static_cast<TdfStatus>( TdfTerrain_paint( vInternalData, &paintID ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::temperatureCurveUsed
 */
/*!
 * \brief  Checks if a temperature curve is used for the terrain.
 *
 *  This setting is used for the TdfTerrain::AssignedTemp terrain.
 *
 * \return  Returns true if a curve is used.
 *
 * \sa  temperatureValue(), temperatureCurve()
 */
inline bool TdfTerrain::temperatureCurveUsed() const
{
  return TaiIntToBool( TdfTerrain_temperatureCurveUsed( vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::temperatureValue
 */
/*!
 * \brief  Retrieves the temperature value used for the terrain.
 *
 *  This setting is used for the TdfTerrain::AssignedTemp terrain.
 *
 * \if CppDoc
 *   \param temperature Return value. Temperature of the terrain (Kelvin).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns temperature of the terrain (Kelvin).
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  temperatureCurve()
 */
inline TDF::TdfStatus TdfTerrain::temperatureValue( float& temperature ) const
{
  return static_cast<TdfStatus>( TdfTerrain_temperatureValue( vInternalData, &temperature ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrain::temperatureCurve
 */
/*!
 * \brief  Retrieves the temperature curve used for the terrain.
 *
 *  This setting is used for the TdfTerrain::AssignedTemp terrain.
 *
 * \if CppDoc
 *   \param curveID  Return value.  ID of the temperature curve used for
 *                   this terrain.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns ID of the temperature curve used for
 *           this terrain.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  temperatureValue()
 */
inline TDF::TdfStatus TdfTerrain::temperatureCurve( int& curveID ) const
{
  return static_cast<TdfStatus>( TdfTerrain_temperatureCurve( vInternalData, &curveID ) );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_TERRAIN_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

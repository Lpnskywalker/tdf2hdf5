/** @addtogroup definitiongroup Basic Definition Functions
 *
 *  This file contains the definition of some common parameters and
 *  enumerated types that are used in the Tdf Library.
 *
 *  @{
 */

/*!
 *  \file  tdfbase.h
 *  \brief Description of some common parameters for Tdf library
 *
 *  This file contains the definition of some common parameters and
 *  enumerated types that are used in the Tdf Library.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_BASE_H
#  define TAI_TDF_BASE_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase-wrapper.h"
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/

/*!
 * \class TDF
 * \brief Namespace for identifiers that need to be global-like
 *
 *  This class is used as a namespace for defining identifiers that are
 *  used all over the Tdf Library.  All classes are derived from this class,
 *  so all classes have access to these identifiers.
 */
class TDF
{
public:
  static const int InvalidID = -1;
  static const int InvalidNodeNumber = -1;
  static const int InvalidTemperature = -1;
  static const int InvalidRadiance = -1;
  static const int InvalidApparentTemperature = -1;
  static const int InvalidConvecCoefficient = -1;
  static const int InvalidEmissivity = -1;
  static const int InvalidAbsorptivity = -1;

  static const int AmbientAirID = 0;
  static const int DefaultTerrainID = -2;      // -2 because -1 used by InvalidID
  static const int NearestFluidID = -3;        // -3 because -2 used by DefaultTerrainID
  static const int NearestFluidToFaceID = -4;  // -4 because -3 used by NearestFluidID
  static const int UnspecifiedID = -5;
  static const int AirMaterial = 1;
  static const int WaterMaterial = 2;

  static const int NearestSpatialPointID = -2;
  static const int NearestSpatialPointToFaceID = -3;

  static const int MaxStringLength = 1023;

  enum TdfVerboseMode {
    NoMessage = 0x0000,
    ErrorMessage = 0x0001,
    WarnMessage = 0x0002,
    InfoMessage = 0x0004,
    AllMessage = 0x0007
  };

  enum TdfStatus { Success, Failure };

  enum TdfFace { Front, Back, NFaces };

  enum TdfConductionRule {
    FrontOnly,
    MiddleOnly,
    BackOnly,
    FrontAndMid,
    MidAndBack,
    All,
    Default = All,
    NoRule,
    None = NoRule

  };

  enum TdfApplication { TAITherm, MuSES };

  enum TdfAccuracy { Fastest, UseSolnParam, MostAccurate };
  typedef TdfAccuracy TdfAppAreaAccuracy;

  enum TdfCurveType {
    TempCurve,
    HcoeffCurve,
    HeatRateCurve,
    SpeedCurve,
    HeadingCurve,
    VolumeFlowCurve,
    DensityCurve,
    ConductivityCurve,
    SpecificHeatCurve,
    ViscosityCurve,
    PrandtlCurve,
    CoeffOfVolExpandCurve,
    VelocityCurve,
    PowerCurve,
    AngularVelocityCurve,
    TransmissionCurve,
    MassCurve,
    RollingResistanceCurve,
    RoadGradeCurve,
    MassFlowCurve,
    HeatVsSpeedCurve,
    HeatVsRpmCurve,
    WriteFrequencyCurve,
    StateCurve,
    EmissivityCurve,
    TimeStepSizeCurve,
    DensityVsMoistureCurve,
    SpecificHeatVsMoistureCurve,
    ConductivityVsMoistureCurve,
    EmissivityVsMoistureCurve,
    AbsorptivityVsMoistureCurve,
    RelativeHumidityCurve,
    HeatRateFluxCurve,
    SolarLampRadianceCurve,
    SolarLampIntensityCurve = SolarLampRadianceCurve,  // Deprecated
    ScalingFactorCurve,
    ScalingFactorSpeedCurve,
    SpectralTransmittanceCurve,
    SpectralReflectanceCurve,
    SpectralRadianceCurve,
    SpectralIndexOfRefractionCurve,
    ActivityLevelCurve,
    ActivityTypeCurve,
    VoltageCurve,
    CurrentCurve,
    NTdfCurveTypes
  };

  enum TdfRoutineType {
    TempRoutine,
    HcoeffRoutine,
    HeatRateRoutine,
    SpeedRoutine,
    HeadingRoutine,
    VolumeFlowRoutine,
    VelocityRoutine,
    PowerRoutine,
    AngularVelocityRoutine,
    TransmissionRoutine,
    MassRoutine,
    RollingResistanceRoutine,
    RoadGradeRoutine,
    MassFlowRoutine,
    StateRoutine,
    SolutionStartRoutine,
    SolutionEndRoutine,
    TimeStepStartRoutine,
    TimeStepEndRoutine,
    IterationStartRoutine,
    IterationEndRoutine,
    UserPaintRoutine,
    LibConvecHcoeff,
    RelativeHumidityRoutine,
    SolutionSetupRoutine,
    HeatRateFluxRoutine,
    NTdfRoutineTypes
  };

  enum TdfDataType {
    ValueTypeData,
    CurveTypeData,
    FluidPartTypeData,
    ImportedTypeData,
    UserRoutineTypeData,
    CalculatedTypeData,
    SpatialTypeData,
    WeatherTypeData,
    InheritedTypeData,
    NotApplicableTypeData,
    NDataTypes
  };

  enum NoGeomEntity { Background, Sky, Part, AmbientAir };
  enum TdfSubPart {
    NoSubPart,
    EngineExhaust,
    EngineCoolingAir,
    StreamInlet,
    StreamOutlet,
    NTdfSubParts
  };

  enum TdfHeatRate {
    ConductionIn,
    ConductionOut,
    ConductionNet,
    ConvectionIn,
    ConvectionOut,
    ConvectionNet,
    RadiationIn,
    RadiationOut,
    RadiationNet,
    AdvectionIn,
    AdvectionOut,
    AdvectionNet,
    SolarNet,
    ImposedNet,
    FirstStrikeSolar,
    LatentNet,
    MetabolicNet,
    RespirationNet
  };

  enum TdfDataLocation { BuiltIn, UserDefined, NDataLocations };

  enum TdfThermalObjectResult { SurfaceMoisture, SurfaceMoistureDt, BulkMoisture, BulkMoistureDt };

  enum TdfAxis { XAxis, YAxis, ZAxis };

  enum TdfRegion { America, Europe };

  enum TdfImportedConvectionInputType {
    TimeInput,
    SpeedInput,
    ScaledVsTimeInput,
    MultiVariableInput,
    NTdfImportedConvectionInputTypes
  };

  enum TdfLibraryPrefixChange { TdfNoPrefixChange, TdfWindowsPrefix, TdfUnixPrefix };

  enum TdfVersionNumber {
    Version800,
    Version810,
    Version900,
    Version910,
    Version920,
    Version930,
    Version1000,
    Version1010,
    Version1020,
    Version1030,
    Version1040,
    Version1050,
    Version1100,
    Version1110,
    Version1120,
    Version1130,
    Version1140,
    Version1200,
    Version1210,
    Version1220,
    Version1230,
    Version1240,
    Version1250,
    Version1260,
    Version1270,
    Version1300,
    Version1310,
    Ver2020_1_0,
    Ver2020_2_0,
    Ver2021_1_0,
    Ver2021_2_0,
    Ver2022_1_0,
    Ver2022_2_0,
    NTdfVersionNumbers,
    LibraryVersion
  };

  static TdfDataType dataTypeFromDescription( const char* desc );
  static const char* dataTypeDescription( TdfDataType type );

  static TdfDataLocation dataLocationFromDescription( const char* desc );
  static const char* dataLocationDescription( TdfDataLocation loc );

  static TdfFace faceFromDescription( const char* desc );
  static const char* faceDescription( TdfFace face );
};

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/
/*!
 * \var TDF::InvalidID
 *
 * Invalid ID's are indicated using this predefined value.
 */

/*!
 * \var TDF::InvalidNodeNumber
 *
 * An invalid node number is indicated using this predefined value.
 */

/*! \var TDF::InvalidTemperature
 *
 *  Invalid temperature values are indicated using this predefined value.
 */

/*! \var TDF::InvalidRadiance
 *
 *  Invalid radiance values are indicated using this predefined value.
 */

/*! \var TDF::InvalidApparentTemperature
 *
 *  Invalid apparent temperature values are indicated using this predefined
 *  value.
 */

/*! \var TDF::InvalidConvecCoefficient
 *
 * Invalid convection convection coefficient values are indicated using
 * this predefined value.
 *
 */

/*! \var TDF::InvalidEmissivity
 *
 * Invalid thermal emissivity values are indicated using
 * this predefined value.
 *
 */

/*! \var TDF::InvalidAbsorptivity
 *
 * Invalid thermal absorptivity values are indicated using
 * this predefined value.
 *
 */

/*! \var TDF::AirMaterial
 *
 *  Indicates that the TDF::BuiltIn material 'Air' is used as a fluid
 *  material.
 */

/*! \var TDF::WaterMaterial
 *
 *  Indicates that the TDF::BuiltIn material 'Water' is used as a fluid
 *  material.
 */

/*! \var TDF::AmbientAirID
 *
 *  Indicates that the 'Ambient Air' is to be used as a TdfPart::Fluid
 *  type part.  This ID is only valid when a natural environment is
 *  used, as the Air temperature is taken from the weather file.
 */

/*! \var TDF::DefaultTerrainID
 *
 *  Indicates that the 'Default Terrain' is to be used as a TdfPart::Fluid
 *  type part.  This ID is only valid when a natural environment is
 *  used, and when the default terrain is a Water type terrain.
 */

/*! \var TDF::NearestFluidID
 *
 *  Indicates the 'Nearest Fluid Part' is to be used as a TdfPart::Fluid
 *  type part. This ID is only valid when there exists at least one fluid
 *  node with defined position.
 */

/*! \var TDF::NearestFluidToFaceID
 *
 *  Indicates the 'Nearest Fluid to Part Face' is to be used as a
 *  TdfPart::Fluid type part. This ID is only valid when there exists at least
 *  one fluid node with defined position.
 */

/*! \var TDF::MaxStringLength
 *
 *  Maximum length of strings returned as output parameters.
 */


/*!
 * \enum TDF::TdfVerboseMode
 *
 *  Enumerated type that controls the error reporting mode of the TDF
 *  library.  The errors and warnings that are displayed to stderr can
 *  be eliminated by setting the verbosity mode via the
 *  TdfIO::setVerboseMode() function.
 *  The verbose mode setting is a bitwise OR flag of the following enumerated
 *  values.  Errors, warnings, and informational messages can be enabled
 *  or disabled individually by combining the enumerated value via bitwise
 *  OR or bitwise AND.
 */
/*!
 * \var TDF::TdfVerboseMode TDF::NoMessage
 *
 *  Quiet mode.  No messages are printed to stdout or stderr.
 */
/*!
 * \var TDF::TdfVerboseMode TDF::ErrorMessage
 *
 *  Error messages are printed to stderr when they are encountered.
 */
/*!
 * \var TDF::TdfVerboseMode TDF::WarnMessage
 *
 *  Warning messages are printed to stderr when they are encountered.
 */
/*!
 * \var TDF::TdfVerboseMode TDF::InfoMessage
 *
 *  Informational messages are printed to stdout as they are encountered.
 */
/*!
 * \var TDF::TdfVerboseMode TDF::AllMessage
 *
 *  Default verbose mode setting.  All errors, warnings, and informational
 *  messages that are generated are written to stderr or stdout.
 */


/*!
 * \enum TDF::TdfStatus
 *
 * Enumerated type used as a return code to indicate error conditions.
 */
/*!
 * \var TDF::TdfStatus TDF::Success
 *
 * Used to indicate successful completion of a task.
 */
/*!
 * \var TDF::TdfStatus TDF::Failure
 *
 * Used to indicate failure.
 */


/*!
 * \enum TDF::TdfFace
 *
 * This enumerated type is used to indicate which face of an element is
 * referred to.
 */
/*!
 * \var TDF::TdfFace TDF::Front
 *
 * Used to indicate the front face of the element
 */
/*!
 * \var TDF::TdfFace TDF::Back
 *
 * Used to indicate the back face of the element
 */


/*!
 * \enum TDF::TdfConductionRule
 *
 *  Enumerated type for specifying the conduction rules between two parts.
 *  Conduction rules can be defined between parts when a single layer part
 *  (TdfPart::Standard, TdfPart::HighK, TdfPart::Interpolated) is ajoining
 *  a TdfPart::ThreeLayer type part.
 */
/*!
 * \var TDF::TdfConductionRule TDF::FrontOnly
 *
 *  This conduction rule is used when the single layer part is totally
 *  covering only the front layer of the three layer part, not touching
 *  any of the other two layers.
 *
 *  This rule also applies to the T or + junction case where a single
 *  layer part is connected to a 3-Layer part so that the single layer
 *  part only contacts the front layer in the 3-Layer part.
 */
/*!
 * \var TDF::TdfConductionRule TDF::MiddleOnly
 *
 *  This conduction rule is used when the single layer part is totally
 *  covering only the middle layer of the three layer part, not touching
 *  any of the other two layers.
 */
/*!
 * \var TDF::TdfConductionRule TDF::BackOnly
 *
 *  This conduction rule is used when the single layer part is totally
 *  covering only the back layer of the three layer part, not touching
 *  any of the other two layers.
 *
 *  This rule also applies to the T or + junction case where a single
 *  layer part is connected to a 3-Layer part so that the single layer
 *  part only contacts the back layer in the 3-Layer part.
 */
/*!
 * \var TDF::TdfConductionRule TDF::FrontAndMid
 *
 *  This conduction rule is used when the single layer part is touching
 *  the front and middle layers of the three layer part, not touching
 *  the back layer.
 */
/*!
 * \var TDF::TdfConductionRule TDF::MidAndBack
 *
 *  This conduction rule is used when the single layer part is touching
 *  the middle and back layers of the three layer part, not touching
 *  the front layer.
 */
/*!
 * \var TDF::TdfConductionRule TDF::All
 *
 *  This conduction rule is used when the single layer part is touching
 *  all the layers in the three layer part.
 */
/*!
 * \var TDF::TdfConductionRule TDF::Default
 *
 *  Default conduction rule, which is applied when no other information is
 *  available.  The default is equivalent to TDF::All.
 */
/*!
 * \var TDF::TdfConductionRule TDF::NoRule
 *
 *  This conduction rule is not a valid conduction rule in the sense of
 *  the above rules.  If the user queries the conduction rule between
 *  two single layer parts, this is the rule that is specified.
 */
/*!
 * \var TDF::TdfConductionRule TDF::None
 *
 *  Same as TDF::NoRule.  This enumerated value is kept for backwards compatibility.
 *  Prefer to use TDF::NoRule.
 */


/*!
 *  \enum TDF::TdfApplication
 *
 *  Enumerated type for specifying the application that stored the
 *  material/surface condition database file.  This enumerated type
 *  is taken as a parameter in the importMaterialSurfaceData() function.
 */
/*!
 *  \var TDF::TdfApplication  TDF::TAITherm
 *
 *  The application that stored the material database file was TAITherm
 *  or TAIThermIR.
 */
/*!
 *  \var TDF::TdfApplication  TDF::MuSES
 *
 *  The application that stored the material database file was MuSES
 *  or MuSES Pro.
 */


/*!
 * \enum TDF::TdfAccuracy
 *
 *  Enumerated type indicating the desired accuracy for apparent area
 *  and view factor calculations.   A trade off between speed and
 *  accuracy must be made when doing these computations.
 */
/*!
 * \var TDF::TdfAccuracy  TDF::Fastest
 *
 *  The fastest setting will be used.  This setting results in the
 *  lowest accuracy.
 */
/*!
 * \var TDF::TdfAccuracy  TDF::UseSolnParam
 *
 *  The setting that was made in the TdfSolutionParameter data will be
 *  used to compute apparent areas or view factors.  This setting is
 *  used for computing the apparent areas and view factors when a thermal
 *  model is run using TAITherm or MuSES.
 *  See the documentation for TdfSolutionParameters::TdfResolution for
 *  further information on this setting.
 */
/*!
 * \var TDF::TdfAccuracy  TDF::MostAccurate
 *
 *  The most accurate setting will be used.  This setting requires the
 *  most computation time.
 */

/*!
 * \typedef TDF::TdfAppAreaAccuracy
 *
 *  This enumerated type is typedef'ed to the TDF::TdfAccuracy enumerated
 *  type.  The TdfAppAreaAccuracy enumerated type was renamed because it
 *  is no longer used just for the apparent area calculations.  This
 *  typedef allows existing code to work without changes.
 */

/*!
 * \enum TDF::TdfCurveType
 *
 * Enumerated value used to indicate curve type
 */
/*!
 * \var TDF::TdfCurveType  TDF::TempCurve
 *
 *  Use to indicate temperature vs time curve.<br>
 *  Temperature (Kelvin), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::HcoeffCurve
 *
 *  Use to indicate convection coefficient vs time curve.<br>
 *  h (W/m<sup>2</sup>-K), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::HeatRateCurve
 *
 *  Use to indicate heat rate vs time curve.<br>
 *  Heat rate (Watts), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::SpeedCurve
 *
 *  Use to indicate speed vs time curve.<br>
 *  Speed (meters/second), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::HeadingCurve
 *
 *  Use to indicate heading vs time curve.<br>
 *  Heading (degrees, measured clockwise from North (+x)), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::VolumeFlowCurve
 *
 *  Use to indicate a volumetric flow rate vs time curve.<br>
 *  Volume flow (m<sup>3</sup>/second), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::DensityCurve
 *
 *  Use to indicate a material density vs temperature curve.<br>
 *  Density (kg/m<sup>3</sup>), Temperature (Kelvin)
 */
/*!
 * \var TDF::TdfCurveType  TDF::ConductivityCurve
 *
 *  Use to indicate a material conductivity vs temperature curve.<br>
 *  Conductivity (W/m-K), Temperature (Kelvin)
 */
/*!
 * \var TDF::TdfCurveType  TDF::SpecificHeatCurve
 *
 *  Use to indicate a material specific heat vs temperature curve.<br>
 *  Specific heat (J/kg-K), Temperature (Kelvin)
 */
/*!
 * \var TDF::TdfCurveType  TDF::ViscosityCurve
 *
 *  Use to indicate a material viscosity vs temperature curve.<br>
 *  Viscosity (kg/m-s), Temperature (Kelvin)
 */
/*!
 * \var TDF::TdfCurveType  TDF::PrandtlCurve
 *
 *  Use to indicate a material's Prandtl number vs temperature curve.<br>
 *  Prandtl (unitless), Temperature (Kelvin)
 */
/*!
 * \var TDF::TdfCurveType  TDF::CoeffOfVolExpandCurve
 *
 *  Use to indicate a material's coefficient of volumetric expansion
 *  (&szlig;) vs temperature curve.<br>
 *  &szlig; (K<sup>-1</sup>), Temperature (Kelvin)
 */
/*!
 * \var TDF::TdfCurveType  TDF::VelocityCurve
 *
 *  Use to indicate a velocity vs time curve.<br>
 *  Velocity (meters/second), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::PowerCurve
 *
 *  Use to indicate a power vs time curve.<br>
 *  Power (kW), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::AngularVelocityCurve
 *
 *  Use to indicate an angular velocity vs time curve.<br>
 *  Angular Velocity (RPM), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::TransmissionCurve
 *
 *  Use to indicate a power vs angular velocity curve for a transmission.<br>
 *  Power (kW), Angular Velocity (RPM)
 */
/*!
 * \var TDF::TdfCurveType  TDF::MassCurve
 *
 *  Use to indicate a mass vs time curve.<br>
 *  Mass (kg), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::RollingResistanceCurve
 *
 *  Use to indicate a rolling resistance vs time curve.<br>
 *  Rolling Resistance (unitless), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::RoadGradeCurve
 *
 *  Use to indicate a road grade vs time curve.<br>
 *  Road Grade (%), Time (seconds)
 *
 *  NOTE: The value of the curve is % GRADE, while the value for user routines
 *  are radians.
 */
/*!
 * \var TDF::TdfCurveType  TDF::MassFlowCurve
 *
 *  Use to indicate a mass flow vs time curve.<br>
 *  Mass Flow (kg/s), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::HeatVsSpeedCurve
 *
 *  Use to indicate a heat rate vs vehicle speed curve.<br>
 *  Heat Rate (W), Speed (k/hr)
 */
/*!
 * \var TDF::TdfCurveType  TDF::HeatVsRpmCurve
 *
 *  Use to indicate a heat rate vs engine RPM curve.<br>
 *  Heat Rate (W), RPM (rpm)
 */
/*!
 * \var TDF::TdfCurveType  TDF::WriteFrequencyCurve
 *
 *  Use to indicate a write frequency curve.<br>
 *  time (min) Frequency
 */
/*!
 * \var TDF::TdfCurveType  TDF::StateCurve
 *
 *  Use to indicate an engine state curve.<br>
 *  The value (key) for the engine state should be one of the
 *  following:
 *    TdfEnginePart::OffState,
 *    TdfEnginePart::IdleState,
 *    TdfEnginePart::TacticalIdleState, or
 *    TdfEnginePart::UseVehicleSpeedState.
 *
 *  Engine State (key), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::EmissivityCurve
 *
 *  Use to indicate an emissivity vs temperature curve.<br>
 *  Emissivity (dimensionless [0.0 - 1.0]), Temperature (Kelvin)
 */
/*!
 * \var TDF::TdfCurveType  TDF::TimeStepSizeCurve
 *
 *  Use to indicate a time step size curve to specify a variable time step.<br>
 *  Time Step Size (seconds), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::DensityVsMoistureCurve
 *
 *  Use to indicate a density vs moisture curve.<br>
 *  Density (kg/m<sup>3</sup>),
 *  Volumetric moisture fraction (m<sup>3</sup> water/m<sup>3</sup> total)
 */
/*!
 * \var TDF::TdfCurveType  TDF::SpecificHeatVsMoistureCurve
 *
 *  Use to indicate a specific heat vs moisture curve.<br>
 *  Specific heat (J/kg-K),
 *  Volumetric moisture fraction (m<sup>3</sup> water/m<sup>3</sup> total)
 */
/*!
 * \var TDF::TdfCurveType  TDF::ConductivityVsMoistureCurve
 *
 *  Use to indicate a thermal conductivity vs moisture curve.<br>
 *  Conductivity (W/m-K),
 *  Volumetric moisture fraction (m<sup>3</sup> water/m<sup>3</sup> total)
 */
/*!
 * \var TDF::TdfCurveType  TDF::EmissivityVsMoistureCurve
 *
 *  Use to indicate an emissivity vs moisture curve.<br>
 *  Emissivity (dimensionless [0.0 - 1.0]),
 *  Volumetric moisture fraction (m<sup>3</sup> water/m<sup>3</sup> total)
 */
/*!
 * \var TDF::TdfCurveType  TDF::AbsorptivityVsMoistureCurve
 *
 *  Use to indicate an absorptivity vs moisture curve.<br>
 *  Solar absorptivity (dimensionless, [0 - 1.0]),
 *  Volumetric moisture fraction (m<sup>3</sup> water/m<sup>3</sup> total)
 */
/*!
 * \var TDF::TdfCurveType  TDF::RelativeHumidityCurve
 *
 *  Use to indicate a relative humidity vs time curve.<br>
 *  Relative humidity percentage (unitless), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::HeatRateFluxCurve
 *
 *  Use to indicate a heat rate flux vs time curve.<br>
 *  Heat rate flux (W/m<sup>2</sup>), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::SolarLampRadianceCurve
 *
 *  Use to indicate a solar radiance vs time curve.<br>
 *  Solar Radiance (W/m<sup>2</sup>-sr), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::SolarLampIntensityCurve
 *
 *  Deprecated. Use TDF::SolarLampRadianceCurve instead.
 */
/*!
 * \var TDF::TdfCurveType  TDF::ScalingFactorCurve
 *
 *  Use to indicate the scaling vs time curve that is used to scale
 *  imported convection data.
 */
/*!
 * \var TDF::TdfCurveType  TDF::ScalingFactorSpeedCurve
 *
 *  Use to indicate the scaling vs speed curve that is used to scale
 *  imported convection data.
 */
/*!
 * \var TDF::TdfCurveType  TDF::SpectralTransmittanceCurve
 *
 *  Use to indicate the transmittance vs wavelength curve.<br>
 *  Transmittance (unitless), Wavelength (nanometers)
 */
/*!
 * \var TDF::TdfCurveType  TDF::SpectralReflectanceCurve
 *
 *  Use to indicate the reflectance vs wavelength curve.<br>
 *  Reflectance (unitless), Wavelength (nanometers)
 */
/*!
 * \var TDF::TdfCurveType  TDF::SpectralRadianceCurve
 *
 *  Use to indicate the solar energy radiance spectrum.<br>
 *  Radiance (W/m^2-sr-nm), Wavelength (nanometers)
 */
/*!
 * \var TDF::TdfCurveType  TDF::SpectralIndexOfRefractionCurve
 *
 *  Use to indicate the index of refraction vs wavelength curve.<br>
 *  Index of refraction (unitless), Wavelength (nanometers)
 */
/*!
 * \var TDF::TdfCurveType  TDF::ActivityLevelCurve
 *
 *  Use to indicate the activity level of a human.<br>
 *  Activity level (met), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::ActivityTypeCurve
 *
 *  Use to indicate the activity type of a human.<br>
 *  Activity type (unitless), Time (seconds)<br>
 *  Valid values for activity type are:
 *  - 0 for Sedentary
 *  - 1 for Standing
 */
/*!
 * \var TDF::TdfCurveType  TDF::VoltageCurve
 *
 *  Use to indicate voltage vs time curve.<br>
 *  Voltage (Volts), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::CurrentCurve
 *
 *  Use to indicate current vs time curve.<br>
 *  Current (Amperes), Time (seconds)
 */
/*!
 * \var TDF::TdfCurveType  TDF::NTdfCurveTypes
 *
 *  Not a valid enumerated value.  This value is used to indicate the
 *  number of enumerated values that occur in the enumerated type.  Do
 *  not use this as a curve type!
 */


/*!
 * \enum TDF::TdfRoutineType
 *
 * Enumerated value used to indicate routine type
 */
/*!
 * \var TDF::TdfRoutineType  TDF::TempRoutine
 *
 *  Use to indicate temperature vs time routine.<br>
 *  Temperature (Kelvin), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::HcoeffRoutine
 *
 *  Use to indicate convection coefficient vs time routine.<br>
 *  h (W/m<sup>2</sup>-K), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::HeatRateRoutine
 *
 *  Use to indicate heat rate vs time routine.<br>
 *  Heat rate (Watts), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::SpeedRoutine
 *
 *  Use to indicate speed vs time routine.<br>
 *  Speed (meters/second), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::HeadingRoutine
 *
 *  Use to indicate heading vs time routine.<br>
 *  Heading (degrees, measured clockwise from North (+x)), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::VolumeFlowRoutine
 *
 *  Use to indicate a volumetric flow rate vs time routine.<br>
 *  Volume flow (m<sup>3</sup>/second), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::VelocityRoutine
 *
 *  Use to indicate a velocity vs time routine.<br>
 *  Velocity (meters/second), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::PowerRoutine
 *
 *  Use to indicate a power vs time routine.<br>
 *  Power (kW), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::AngularVelocityRoutine
 *
 *  Use to indicate an angular velocity vs time routine.<br>
 *  Angular Velocity (RPM), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::TransmissionRoutine
 *
 *  Use to indicate a power vs angular velocity routine for a transmission.<br>
 *  Power (kW), Angular Velocity (RPM)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::MassRoutine
 *
 *  Use to indicate a mass vs time routine.<br>
 *  Mass (kg), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::RollingResistanceRoutine
 *
 *  Use to indicate a rolling resistance vs time routine.<br>
 *  Rolling Resistance (unitless), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::RoadGradeRoutine
 *
 *  Use to indicate a road grade vs time routine.<br>
 *  Road Grade (radians), Time (seconds)
 *
 *  NOTE: The value of the user routine is RADIANS, while the value for curves
 *  are % grade
 */
/*!
 * \var TDF::TdfRoutineType  TDF::MassFlowRoutine
 *
 *  Use to indicate a mass flow vs time routine.<br>
 *  Mass Flow (kg/s), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::StateRoutine
 *
 *  Use to indicate an engine state routine.<br>
 *  The value (key) for the engine state should be one of the
 *  following:
 *    TdfEnginePart::OffState,
 *    TdfEnginePart::IdleState,
 *    TdfEnginePart::TacticalIdleState, or
 *    TdfEnginePart::UseVehicleSpeedState.
 *
 *  Engine State (key), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::RelativeHumidityRoutine
 *
 *  Use to indicate a relative humidity vs time routine.<br>
 *  Relative humidity percentage (unitless), Time (seconds)
 */
/*!
 * \var TDF::TdfRoutineType  TDF::SolutionStartRoutine
 *
 *  Use to indicate a hook function that is run before the solution starts.
 */
/*!
 * \var TDF::TdfRoutineType  TDF::SolutionEndRoutine
 *
 *  Use to indicate a hook function that is run after the solution ends.
 */
/*!
 * \var TDF::TdfRoutineType  TDF::TimeStepStartRoutine
 *
 *  Use to indicate a hook function that is run before the time step starts.
 */
/*!
 * \var TDF::TdfRoutineType  TDF::TimeStepEndRoutine
 *
 *  Use to indicate a hook function that is run after the time step ends.
 */
/*!
 * \var TDF::TdfRoutineType  TDF::IterationStartRoutine
 *
 *  Use to indicate a hook function that is run before the iteration starts.
 */
/*!
 * \var TDF::TdfRoutineType  TDF::IterationEndRoutine
 *
 *  Use to indicate a hook function that is run after the iteration ends.
 */
/*!
 * \var TDF::TdfRoutineType  TDF::UserPaintRoutine
 *
 *  Use to indicate a user paint routine.<br>
 *  This enumerated type is for informational purposes only, so that routines
 *  can be identified as belonging to a user paint when querying an existing
 *  model.  This routine type cannot be used to set up a new model using the
 *  TdfIO library.
 */
/*!
 * \var TDF::TdfRoutineType  TDF::LibConvecHcoeff
 *
 *  Use to indicate a library convection h coefficient user routine.<br>
 *  This routine is used with library convection when the library convection
 *  type is set to Plugin.  It is called every iteration for each surface
 *  node in the part.
 */
/*!
 * \var TDF::TdfRoutineType  TDF::SolutionSetupRoutine
 *
 *  Use to indicate a solution setup user routine.<br>
 *  This routine is called prior to the start of the thermal solution and
 *  is intended to be used to add thermal nodes and conductors to the thermal
 *  nodal network via the solver API.
 *  It is called once per thermal solution, prior to the SolutionStartRoutine
 *  type routines.
 */
/*!
 * \var TDF::TdfRoutineType  TDF::NTdfRoutineTypes
 *
 *  Not a valid enumerated value.  This value is used to indicate the
 *  number of enumerated values that occur in the enumerated type.  Do
 *  not use this as a routine type!
 */


/*!
 * \enum TDF::TdfDataType
 *
 *  Enumerated type used to indicate the type of data used for some
 *  boundary conditions.
 */
/*!
 * \var TDF::TdfDataType TDF::ValueTypeData
 *
 *  Indicates that the data is a single value, not varying in any way.
 */
/*!
 * \var TDF::TdfDataType TDF::CurveTypeData
 *
 *  Indicates that the data is a curve, which can vary with either time
 *  or temperature.
 */
/*!
 * \var TDF::TdfDataType TDF::FluidPartTypeData
 *
 *  Indicates that the data is bound to a part.  This is generally used
 *  with convection, where the convective heat exchange is occurring with
 *  a fluid type part.
 */
/*!
 * \var TDF::TdfDataType TDF::ImportedTypeData
 *
 *  Indicates that the data has been imported from an external source,
 *  typically a file containing convection coefficients and fluid
 *  film temperatures.
 */
/*!
 * \var TDF::TdfDataType TDF::UserRoutineTypeData
 *
 *  Indicates that the data has been imported from a user routine.
 */
/*!
 * \var TDF::TdfDataType TDF::CalculatedTypeData
 *
 *  Indicates that the data is calculated using a multiplier.
 */
/*!
 * \var TDF::TdfDataType TDF::WeatherTypeData
 *
 *  Indicates that the data is retrieved from a weather file.
 */
/*!
 * \var TDF::TdfDataType TDF::InheritedTypeData
 *
 *  Indicates that the data is retrieved from another source.
 */
/*!
 * \var TDF::TdfDataType TDF::NotApplicableTypeData
 *
 *  Indicates that the data does not apply.
 */
/*!
 * \var TDF::TdfDataType TDF::NDataTypes
 *
 *  Not a valid enumerated value.  This value is used to indicate the
 *  number of enumerated values that occur in the enumerated type.  Do
 *  not use this as a data type!
 */

/*!
 * \enum TDF::NoGeomEntity
 *
 * This enumerated type is used to access data in the TDF file that has
 * no geometry associated with it.
 */
/*!
 * \var TDF::NoGeomEntity TDF::Background
 *
 * Indicates the default (infinite plane) background.  This is available
 * in the results data if a natural environment was modeled.
 */
/*!
 * \var TDF::NoGeomEntity TDF::Sky
 *
 * Indicates the sky.  This is available in the results data if a
 * natural environment was modeled.
 */
/*!
 * \var TDF::NoGeomEntity TDF::Part
 *
 * Indicates a geometryless part.  This is available in the results data if a
 * geometryless part is present in the model.
 */
/*!
 * \var TDF::NoGeomEntity TDF::AmbientAir
 *
 * Indicates the ambient air.  This is available in the results data if a
 * natural environment was modeled.
 */


/*!
 * \enum TDF::TdfSubPart
 *
 *  Enumerated type used to differentiate between different fluid nodes
 *  that belong to the same part.  Some parts have multiple fluid nodes,
 *  so making advection or convection connections to these fluid nodes
 *  require the specification of a part ID and a sub part, so that the
 *  proper fluid node is specified.
 */
/*!
 * \var TDF::TdfSubPart  TDF::NoSubPart
 *
 *  This enumerated value indicates that there is no sub part specification
 *  needed.  TdfPart::Fluid type parts would use this sub part specification
 *  because there is only a single fluid node for these type parts.
 */
/*!
 * \var TDF::TdfSubPart  TDF::EngineExhaust
 *
 *  This enumerated value indicates that the exhaust fluid in an engine type
 *  part is to be specified.
 */
/*!
 * \var TDF::TdfSubPart  TDF::EngineCoolingAir
 *
 *  This enumerated value indicates that the cooling air fluid in an engine
 *  type part is to be specified.
 */
/*!
 * \var TDF::TdfSubPart  TDF::StreamInlet
 *
 *  This enumerated value indicates that the inlet to a TdfPart::FluidStream
 *  type part is to be specified.
 */
/*!
 * \var TDF::TdfSubPart  TDF::StreamOutlet
 *
 *  This enumerated value indicates that the outlet to a TdfPart::FluidStream
 *  type part is to be specified.
 */


/*!
 *  \enum TDF::TdfHeatRate
 *
 *  Enumerated type for specifying what heat rates are desired.  This
 *  enumeration is needed for retrieving the heat rate data from the
 *  thermal results section of the TDF file.
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::ConductionIn
 *
 *  Incident conduction heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::ConductionOut
 *
 *  Outgoing conduction heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::ConductionNet
 *
 *  Net (incident + outgoing) conduction heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::ConvectionIn
 *
 *  Incident convection heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::ConvectionOut
 *
 *  Outgoing convection heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::ConvectionNet
 *
 *  Net (incident + outgoing) convection heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::RadiationIn
 *
 *  Incident radiation heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::RadiationOut
 *
 *  Outgoing radiation heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::RadiationNet
 *
 *  Net (incident + outgoing) radiation heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::AdvectionIn
 *
 *  Incident advection heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::AdvectionOut
 *
 *  Outgoing advection heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::AdvectionNet
 *
 *  Net (incident + outgoing) advection heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::SolarNet
 *
 *  Net solar heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::ImposedNet
 *
 *  Net imposed heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::FirstStrikeSolar
 *
 *  Solar irradiance impinging on an element face
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::LatentNet
 *
 *  Net latent heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::MetabolicNet
 *
 *  Net metabolic heat rate
 */
/*!
 *  \var TDF::TdfHeatRate  TDF::RespirationNet
 *
 *  Net respiration heat rate
 */

/*!
 * \enum TDF::TdfDataLocation
 *
 *  Enumerated type that indicates where the data is located.  This is
 *  used for materials, where there are TDF::AirMaterial and
 *  TDF::WaterMaterial materials that are built in, whose properties
 *  do not need to be specified in the material data.
 */
/*!
 * \var TDF::TdfDataLocation  TDF::BuiltIn
 *
 *  Indicates that the data is built in, or compiled into the library.
 */
/*!
 * \var TDF::TdfDataLocation  TDF::UserDefined
 *
 *  Indicates that the data has been defined by a user at some point,
 *  and the data is located in the associated data structure (eg  TdfMaterial).
 */

/*!
 * \enum TDF::TdfThermalObjectResult
 *
 *  Enumerated type that indicates what thermal object results are to
 *  be accessed.
 */
/*!
 * \var TDF::TdfThermalObjectResult  TDF::SurfaceMoisture
 *
 *  Corresponds to the Surface Moisture thermal object results
 */
/*!
 * \var TDF::TdfThermalObjectResult  TDF::SurfaceMoistureDt
 *
 *  Corresponds to the Surface Moisture rate of change thermal object results
 */
/*!
 * \var TDF::TdfThermalObjectResult  TDF::BulkMoisture
 *
 *  Corresponds to the Bulk Moisture thermal object results
 */
/*!
 * \var TDF::TdfThermalObjectResult  TDF::BulkMoistureDt
 *
 *  Corresponds to the Bulk Moisture rate of change thermal object results
 */

/*!
 * \enum TDF::TdfAxis
 *
 * Enumerated type used for specifying transformations
 */
/*!
 * \var TDF::TdfAxis TDF::XAxis
 *
 * Enumerated value used to define the X axis.
 */
/*!
 * \var TDF::TdfAxis TDF::YAxis
 *
 * Enumerated value used to define the Y axis.
 */
/*!
 * \var TDF::TdfAxis TDF::ZAxis
 *
 * Enumerated value used to define the Z axis.
 */
/*!
 * \enum TDF::TdfImportedConvectionInputType
 *
 * Enumerated type used for specifying the imported convection record input type
 */
/*!
 * \var TDF::TdfImportedConvectionInputType TDF::TimeInput
 *
 * Enumerated value used to specify time-based convection data
 */
/*!
 * \var TDF::TdfImportedConvectionInputType TDF::SpeedInput
 *
 * Enumerated value used to specify speed-based convection data
 */


/*!
 * \enum TDF::TdfLibraryPrefixChange
 *
 *  Enumerated type used with TdfIO::changeUserRoutineLibraryPath() function
 *  used for setting library names either with or without the "lib" prefix.
 */
/*!
 * \var TDF::TdfLibraryPrefixChange  TDF::TdfNoPrefixChange
 *
 *  Instructs the function to make no changes to the library prefix.
 */
/*!
 * \var TDF::TdfLibraryPrefixChange  TDF::TdfWindowsPrefix
 *
 *  Instructs the function to format the library name to Windows standards.
 */
/*!
 * \var TDF::TdfLibraryPrefixChange  TDF::TdfUnixPrefix
 *
 *  Instructs the function to format the library name to Unix standards.
 */


/*!
 * \enum TDF::TdfVersionNumber
 *
 *  Enumerated type used with TdfIO::archiveFile() function used for writing
 *  older versions of the TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version800
 *
 *  Instructs the function to write a 8.0.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version810
 *
 * Instructs the function to write a 8.1.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version900
 *
 * Instructs the function to write a 9.0.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version910
 *
 * Instructs the function to write a 9.1.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version920
 *
 * Instructs the function to write a 9.2.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version930
 *
 * Instructs the function to write a 9.3.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1000
 *
 * Instructs the function to write a 10.0.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1010
 *
 * Instructs the function to write a 10.1.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1020
 *
 * Instructs the function to write a 10.2.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1030
 *
 * Instructs the function to write a 10.3.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1040
 *
 * Instructs the function to write a 10.4.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1050
 *
 * Instructs the function to write a 10.5.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1100
 *
 * Instructs the function to write a 11.0.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1110
 *
 * Instructs the function to write a 11.1.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1120
 *
 * Instructs the function to write a 11.2.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1130
 *
 * Instructs the function to write a 11.3.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1140
 *
 * Instructs the function to write a 11.4.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1200
 *
 * Instructs the function to write a 12.0.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1210
 *
 * Instructs the function to write a 12.1.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1220
 *
 * Instructs the function to write a 12.2.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1230
 *
 * Instructs the function to write a 12.3.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1240
 *
 * Instructs the function to write a 12.4.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1250
 *
 * Instructs the function to write a 12.5.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1260
 *
 * Instructs the function to write a 12.6.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1270
 *
 * Instructs the function to write a 12.7.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1300
 *
 * Instructs the function to write a 13.0.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Version1310
 *
 * Instructs the function to write a 13.1.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Ver2020_1_0
 *
 * Instructs the function to write a 2020.1.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Ver2020_2_0
 *
 * Instructs the function to write a 2020.2.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Ver2021_1_0
 *
 * Instructs the function to write a 2021.1.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Ver2021_2_0
 *
 * Instructs the function to write a 2021.2.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Ver2022_1_0
 *
 * Instructs the function to write a 2022.1.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::Ver2022_2_0
 *
 * Instructs the function to write a 2022.2.0 compatible TDF file.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::NTdfVersionNumbers
 *
 * Used to indicate an invalid version number.
 */
/*!
 * \var TDF::TdfVersionNumber  TDF::LibraryVersion
 *
 * Instructs the function to write a TDF file using the same version as the
 * current TdfIO library.
 */


/*----------------------------------------------------------------------
 *  TDF::dataTypeFromDescription
 */
/*!
 * \brief  Sets the data type based on a description
 *
 * \param desc  A const char* description of the data type
 *
 * \return  Returns TDF::TdfDataType upon successful completion.
 *
 * \sa  dataTypDescription()
 */
inline TDF::TdfDataType TDF::dataTypeFromDescription( const char* desc )
{
  return static_cast<TDF::TdfDataType>( TDF_dataTypeFromDescription( desc ) );
}


/*----------------------------------------------------------------------
 *  TDF::dataTypeDescription
 */
/*!
 * \brief  Retrieves a const char* version of the data type
 *
 * \return  Returns a const char *
 *
 * \sa  dataTypeFromDescription()
 */
inline const char* TDF::dataTypeDescription( TdfDataType type )
{
  return TDF_dataTypeDescription( type );
}


/*----------------------------------------------------------------------
 *  TDF::dataLocationFromDescription
 */
/*!
 * \brief  Sets the data location based on a description
 *
 * \param desc  A const char* description of the data location
 *
 * \return  Returns TDF::TdfDataLocation upon successful completion.
 *
 * \sa  dataLocationDescription()
 */
inline TDF::TdfDataLocation TDF::dataLocationFromDescription( const char* desc )
{
  return static_cast<TDF::TdfDataLocation>( TDF_dataLocationFromDescription( desc ) );
}


/*----------------------------------------------------------------------
 *  TDF::dataLocationDescription
 */
/*!
 * \brief  Retrieves a const char* version of the data location
 *
 * \return  Returns a const char *
 *
 * \sa  dataLocationFromDescription()
 */
inline const char* TDF::dataLocationDescription( TdfDataLocation loc )
{
  return TDF_dataLocationDescription( loc );
}


/*----------------------------------------------------------------------
 *  TDF::faceFromDescription()
 */
/*!
 * \brief  converts a const char* to a TdfFace
 *
 * \param desc  A const char* description of the face
 *
 * \return  Returns TDF::TdfDataLocation upon successful completion.
 *
 * \sa  faceDescription()
 */
inline TDF::TdfFace TDF::faceFromDescription( const char* desc )
{
  return static_cast<TDF::TdfFace>( TDF_faceFromDescription( desc ) );
}


/*----------------------------------------------------------------------
 *  TDF::faceDescription
 */
/*!
 * \brief  Retrieves a const char* version of the face
 *
 * \return  Returns a const char *
 *
 * \sa  faceFromDescription()
 */
inline const char* TDF::faceDescription( TdfFace face )
{
  return TDF_faceDescription( face );
}

/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_BASE_H */
/** @} */  // end of definition group
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

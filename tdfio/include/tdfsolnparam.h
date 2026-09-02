/** @addtogroup solvergroup
 *
 *  @{
 */

/*!
 *  \file  tdfsolnparam.h
 *  \brief Definition of TdfSolutionParameters class.
 *
 *  This file contains the definition of the TdfSolutionParameters
 *  class, which is a data class provided for setting/retrieving
 *  thermal solution parameters data to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_SOLUTION_PARAM_H
#  define TAI_TDF_SOLUTION_PARAM_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

#  include <vector>

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfsolnparam-wrapper.h"

#  include "tdfproperty.h"
#  include "tdfroutineproperty.h"
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class ResultOutputData;
class SolnParamData;
class TdfSolutionParametersInternal;

/*!
 * \class TdfSolutionParameters
 * \brief Data class for thermal solution parameters
 *
 *  This data class contains all the information needed for setting
 *  the thermal solution parameters for a thermal model in the Tdf file.
 */
class TdfSolutionParameters : public TDF
{
public:
  TdfSolutionParameters();
  TdfSolutionParameters( const TdfSolutionParameters& src );
  ~TdfSolutionParameters();
  TdfSolutionParameters& operator=( const TdfSolutionParameters& src );

  enum TdfResolution {
    VF1,
    VF2,
    VF3,
    VF4,
    VF5,
    APA1 = VF1,
    APA2 = VF2,
    APA3 = VF3,
    APA4 = VF4,
    APA5 = VF5,
    Fastest = VF1,
    Default = VF3,
    MostAccurate = VF5,
    DefaultAPA = VF2,
    DefaultVFsubDiv = VF1
  };

  enum TdfSolutionInit { PartSettings, SeedSteadyState, TransientRestart, TransientInit };

  enum TdfOutputMode { EntireModel, AllGeometryNodes, SurfaceNodesOnly, SurfaceNodesPlusSelected };

  enum TdfConvergeType { ToleranceSlope, Tolerance };

  enum TdfRayPattern { Circular, Helical };

  enum TdfSearchSpace { Uniform, KdTree };

  enum TdfSolutionMethod { PartialDirectMethod, MultiGridMethod };

  enum TdfMultiGridResidualMethod { AbsoluteResidual, ScaledResidual };

  enum TdfThermalSolutionOption { MaximizeSpeed, MaximizeStability };

  enum TdfStepSizeType { Constant, Curve, Adaptive };

  enum TdfThermalLinkAccuracyOption { MaximizeLinkSpeed, MaximizeLinkAccuracy };

  enum TdfMatrixUpdateFrequency {
    NeverFrequency,
    LowFrequency,
    MediumFrequency,
    HighFrequency,
    MaxFrequency
  };

  TdfStatus setStartTime( double start );
  TdfStatus setEndTime( double end );
  TdfStatus setCurveStartTime( bool useSolnStart, double start = 0.0 );
  TdfStatus setIsEnforceEndTime( bool enforce );

  TdfStatus setStepSize( float step );
  TdfStatus setStepSizeCurve( int idx );
  TdfStatus setInitialStepSize( float step );
  TdfStatus setMaxTemperatureChange( float deltaT );
  TdfStatus setMinimumStepSize( float step );
  TdfStatus setMaximumStepSize( float step );
  TdfStatus setEnforcedSolutionTimes( const std::vector<double>& times );

  TdfStatus setConvergenceType( TdfConvergeType type );
  TdfStatus setTolerance( double tol );
  TdfStatus setToleranceSlope( double tolSlope );
  TdfStatus setMaxLoops( int maxLoop );
  TdfStatus enableAdaptiveRelaxation( bool enable );
  TdfStatus setRelaxationFactor( float relax );
  TdfStatus setFluidRelaxationFactor( float relax );
  TdfStatus setSolidVolumeRelaxationFactor( float relax );
  TdfStatus setViewFactorResolution( TdfResolution resolution );
  TdfStatus setViewFactorSubdivisions( TdfResolution subDiv );
  TdfStatus setViewFactorRayPatternType( TdfRayPattern rayPattern );
  TdfStatus setRayTraceSearchSpace( TdfSearchSpace searchSpace );
  TdfStatus setSolutionMethod( TdfSolutionMethod solutionMethod );
  TdfStatus setThermalSolutionOption( TdfThermalSolutionOption solutionOption );
  TdfStatus setThermalLinkAccuracyOption( TdfThermalLinkAccuracyOption linkAccuracy );
  TdfStatus setViewFactorFromPatchCentroid( bool viewFactorFromPatchCentroid );
  TdfStatus setApparentAreaResolution( TdfResolution resolution );
  TdfStatus setApparentAreaSpecularResolution( TdfResolution resolution );
  TdfStatus setApparentAreaSolarLampResolution( TdfResolution resolution );
  TdfStatus setSolutionInitialization( TdfSolutionInit initMethod, const char* initFileName = 0 );
  TdfStatus setUseSolutionInitializationAbsolutePath( bool useAbsolute );
  TdfStatus setSaveTransientRecord( bool save );
  TdfStatus setResultOutputMode( TdfOutputMode mode );
  TdfStatus addElementToOutputList( int elementID );
  TdfStatus clearElementOutputList();
  TdfRoutineType firstHookFunctionType() const;
  int numberOfHookFunctionTypes() const;
  int numberOfHookFunctionsInCallList( TdfRoutineType routineType ) const;
  TdfStatus addHookFunctionToCallList( TdfRoutineType routineType,
                                       const TdfRoutineProperty& routine );
  TdfStatus hookFunctionInCallList( TdfRoutineType routineType,
                                    int index,
                                    TdfRoutineProperty& routineProperty ) const;
  TdfStatus removeHookFunctionFromCallList( TdfRoutineType routineType, int index );
  TdfStatus clearHookFunctionCallList( TdfRoutineType routineType );
  TdfStatus reduceSolarApparentAreaCalcs( bool enable );
  TdfStatus setSolarAngleChange( float angle );

  TdfStatus setMultiGridResidual( TdfMultiGridResidualMethod residualMethod, double residualValue );
  TdfStatus setMultiGridInnerIterations( int iter );
  TdfStatus setMultiGridRelaxation( double relax );
  TdfStatus setMultiGridUpdateFrequency( TdfMatrixUpdateFrequency freq );
  TdfStatus enableMultiGridNodeOrderOptimization( bool enable );
  TdfStatus enableMultiGridMultipleRadiationSweeps( bool enable );
  TdfStatus setMultiGridNumberOfRadiationSweeps( int nSweeps );

  TdfStatus enableOptimizeVolumeElementAccuracy( bool enable );

  double startTime() const;
  double endTime() const;
  double curveStartTime() const;
  bool curveStartUsesSolnStart() const;
  bool isEnforceEndTime() const;

  TdfStepSizeType stepSizeType() const;
  float stepSize() const;
  int stepSizeCurveIndex() const;
  float initialStepSize() const;
  float maxTemperatureChange() const;
  float minimumStepSize() const;
  float maximumStepSize() const;
  std::vector<double> enforcedSolutionTimes() const;

  int maxLoops() const;
  TdfConvergeType convergenceType() const;
  double tolerance() const;
  double toleranceSlope() const;
  bool adaptiveRelaxationEnabled() const;
  TdfStatus relaxationFactor( float& relax ) const;
  float fluidRelaxationFactor() const;
  float solidVolumeRelaxationFactor() const;
  TdfResolution viewFactorResolution() const;
  TdfResolution viewFactorSubdivisions() const;
  TdfRayPattern viewFactorRayPatternType() const;
  TdfSearchSpace rayTraceSearchSpace() const;
  TdfSolutionMethod solutionMethod() const;
  TdfThermalSolutionOption thermalSolutionOption() const;
  TdfThermalLinkAccuracyOption thermalLinkAccuracyOption() const;
  bool viewFactorFromPatchCentroid() const;
  TdfResolution apparentAreaResolution() const;
  TdfResolution apparentAreaSpecularResolution() const;
  TdfResolution apparentAreaSolarLampResolution() const;
  TdfSolutionInit solutionInitializationMethod() const;
  const char* solutionInitializationFileName() const;
  bool useSolutionInitializationAbsolutePath() const;
  bool saveTransientRecord() const;
  TdfOutputMode resultOutputMode() const;
  int elementOutputListCount() const;
  bool validElementOutputListIndex( int idx ) const;
  int elementFromOutputList( int idx ) const;
  TdfStatus setWriteFrequency( const TdfProperty& property );
  TdfStatus writeFrequency( TdfProperty& property ) const;
  bool isSolarApparentAreaCalcsReduced() const;
  float solarAngleChange() const;

  TdfMultiGridResidualMethod multiGridResidualMethod() const;
  double multiGridResidualValue() const;
  int multiGridInnerIterations() const;
  double multiGridRelaxation() const;
  TdfMatrixUpdateFrequency multiGridUpdateFrequency() const;
  bool multiGridNodeOrderOptimizationEnabled() const;
  bool multiGridMultipleRadiationSweepsEnabled() const;
  int multiGridNumberOfRadiationSweeps() const;

  bool optimizeVolumeElementAccuracyEnabled() const;

private:
  friend class TdfIO;
  void setInternalData( const SolnParamData& param,
                        const ResultOutputData& output,
                        bool isAbsTime );
  void internalData( SolnParamData& param, ResultOutputData& output ) const;

  TdfSolutionParametersInternal* vData;
};

/*!
 * \enum TdfSolutionParameters::TdfResolution
 *
 *  Enumerated values for setting the view factor and apparent area resolution
 */
/*!
 * \var TdfSolutionParameters::TdfResolution  TdfSolutionParameters::VF1
 *
 *  Fastest view factor resolution setting.  The calculation is completed
 *  fastest, but they are the least accurate.
 */
/*!
 * \var TdfSolutionParameters::TdfResolution  TdfSolutionParameters::VF2
 *
 *  Midway between the default setting and the fastest
 */
/*!
 * \var TdfSolutionParameters::TdfResolution  TdfSolutionParameters::VF3
 *
 *  Midpoint tradeoff between speed and accuracy.  This is the default setting.
 */
/*!
 * \var TdfSolutionParameters::TdfResolution  TdfSolutionParameters::VF4
 *
 *  Midway between the default setting and the most accurate
 */
/*!
 * \var TdfSolutionParameters::TdfResolution  TdfSolutionParameters::VF5
 *
 *  Most accurate view factor resolution, but it is the most computationally
 *  intensive.
 */
/*!
 * \var TdfSolutionParameters::TdfResolution  TdfSolutionParameters::Fastest
 *
 *  Same as the TdfSolutionParameters::VF1 setting.
 */
/*!
 * \var TdfSolutionParameters::TdfResolution  TdfSolutionParameters::Default
 *
 *  Same as the TdfSolutionParameters::VF3 setting.
 */
/*!
 *\var TdfSolutionParameters::TdfResolution TdfSolutionParameters::MostAccurate
 *
 *  Same as the TdfSolutionParameters::VF5 setting.
 */
/*!
 * \var TdfSolutionParameters::TdfResolution TdfSolutionParameters::APA1
 *
 *  Fastest apparent area setting.  Rays are cast only from element centroid
 */
/*!
 * \var TdfSolutionParameters::TdfResolution TdfSolutionParameters::APA2
 *
 *  Elements are subdivided once, so quads have rays cast from 4 points,
 *  and tris have rays cast from 3 points.
 */
/*!
 * \var TdfSolutionParameters::TdfResolution TdfSolutionParameters::APA3
 *
 *  Elements are subdivided twice, so many more rays are cast.
 */
/*!
 * \var TdfSolutionParameters::TdfResolution TdfSolutionParameters::APA4
 *
 *  Elements are subdivided three times, so many more rays are cast.
 */
/*!
 * \var TdfSolutionParameters::TdfResolution TdfSolutionParameters::APA5
 *
 *  Elements are subdivided four times, so many more rays are cast.
 */
/*!
 * \var TdfSolutionParameters::TdfResolution TdfSolutionParameters::DefaultAPA
 *
 * Same as the TdfSolutionParameters::APA2 setting.
 */
/*!
 * \var TdfSolutionParameters::TdfResolution TdfSolutionParameters::DefaultVFsubDiv
 *
 * Same as the TdfSolutionParameters::VF1 setting.
 */

/*!
 * \enum TdfSolutionParameters::TdfSolutionInit
 *
 *  Enumerated type used to set the thermal solution initialization method.
 */
/*!
 * \var TdfSolutionParameters::TdfSolutionInit  TdfSolutionParameters::PartSettings
 *
 *  The temperature settings from the part data setup are used to initialize
 *  the solution.  This is the default setting.
 */
/*!
 * \var TdfSolutionParameters::TdfSolutionInit  TdfSolutionParameters::SeedSteadyState
 *
 *  The temperatures from a Tdf file are used to seed the steady state
 *  solution.  This can help speed the solution considerably.
 */
/*!
 * \var TdfSolutionParameters::TdfSolutionInit  TdfSolutionParameters::TransientRestart
 *
 *  The steady state solution is not done.  Transient results from the
 *  specified Tdf file are loaded in to set up the solution, so that a
 *  steady state initialization is not needed.  This option sets the solution
 *  start time to be the next time step beyond the transient results available,
 *  so the model is restarted.
 */
/*!
 * \var TdfSolutionParameters::TdfSolutionInit  TdfSolutionParameters::TransientInit
 *
 *  The steady state solution is not done.  Transient results from the
 *  specified Tdf file are loaded in to initialize the solution.  The
 *  user is expected to set a reasonable start time for this run.
 */

/*!
 * \enum TdfSolutionParameters::TdfOutputMode
 *
 *  Enumerated value that specifies which portions of a model should have
 *  the thermal results stored in the Tdf file.  This enumerated value allows
 *  the user to pare down the size of a model that contains results, by
 *  eliminating results that are not important.
 */
/*!
 * \var TdfSolutionParameters::TdfOutputMode TdfSolutionParameters::EntireModel
 *
 *  All the thermal nodes for the entire model are saved with the results.
 */
/*!
 * \var TdfSolutionParameters::TdfOutputMode TdfSolutionParameters::AllGeometryNodes
 *
 *  All the thermal nodes that are associated with geometry in the model have
 *  their thermal results stored in the Tdf file.
 */
/*!
 * \var TdfSolutionParameters::TdfOutputMode  TdfSolutionParameters::SurfaceNodesOnly
 *
 *  Only the thermal nodes that are associated with surfaces of the geometry
 *  in the model have their thermal results stored in the Tdf file.
 */
/*!
 * \var TdfSolutionParameters::TdfOutputMode  TdfSolutionParameters::SurfaceNodesPlusSelected
 *
 *  All the thermal nodes that are associated with surfaces of the geometry
 *  in the model have their thermal results stored in the Tdf file.  Specified
 *  elements have all the internal nodes saved also.
 */

/*!
 * \enum TdfSolutionParameters::TdfConvergeType
 *
 *  Enumerated value that specifies what convergence criteria should be
 *  used for the thermal solution.
 */
/*!
 * \var TdfSolutionParameters::TdfConvergeType TdfSolutionParameters::ToleranceSlope
 *
 *  The maximum temperature change between subsequent iterations in the
 *  thermal solution is tracked.  When the slope of a straight line fitted
 *  to the history of temperature changes drops below the tolerance slope
 *  setting, the solution is considered to be converged.
 */
/*!
 * \var TdfSolutionParameters::TdfConvergeType TdfSolutionParameters::Tolerance
 *
 *  The tolerance is the maximum temperature change between two iterations
 *  during the solution.  If the maximum change falls below this value,
 *  the solution is considered to be converged.
 */

/*!
 * \enum TdfSolutionParameters::TdfRayPattern
 *
 *  Enumerated value that specifies which ray pattern should be used to
 *  determine the view factors in the thermal solution.
 *
 */
/*!
 * \var TdfSolutionParameters::TdfRayPattern TdfSolutionParameters::Circular
 *
 *  Prior to Version 9.2.0, the default pattern was Circular.
 *
 */
/*!
 * \var TdfSolutionParameters::TdfRayPattern TdfSolutionParameters::Helical
 *
 *  Versions 9.2.0 and later default to Helical.
 */

/*!
 * \enum TdfSolutionParameters::TdfSearchSpace
 *
 *  Enumerated value that specifies which search space should be used for
 *  ray tracing in the thermal solution.
 *
 */
/*!
 * \var TdfSolutionParameters::TdfSearchSpace TdfSolutionParameters::Uniform
 *
 *  Prior to Version 10.2.0, the Uniform grid was used.
 */
/*!
 * \var TdfSolutionParameters::TdfSearchSpace TdfSolutionParameters::KdTree
 *
 *  KdTree provides faster performance for sparse scenes.
 */

/*!
 * \enum TdfSolutionParameters::TdfSolutionMethod
 *
 *  Enumerated value that specifies what solution method should be used.
 */
/*!
 * \var TdfSolutionParameters::TdfSolutionMethod TdfSolutionParameters::PartialDirectMethod
 *
 *  This was the only solution method offered prior to 11.0.
 *
 */
/*!
 * \var TdfSolutionParameters::TdfSolutionMethod TdfSolutionParameters::MultiGridMethod
 *
 *  This is a newer solution method available in 11.0.
 */
// TODO: the above descriptions might be more helpful, to add criteria
// as to why the user would choose one or the other.

/*!
 * \enum TdfSolutionParameters::TdfThermalSolutionOption
 *
 *  Enumerated value that specifies what optimization settings chould be applied
 *  to computing thermal solutions for shell elements.
 */
/*!
 * \var TdfSolutionParameters::TdfThermalSolutionOption TdfSolutionParameters::MaximizeSpeed
 *
 *  An optimization setting to prefer speed over stability. It is possible that
 *  choosing this option will cause convergence to be unstable. This setting
 *  should be used unless stability issues with the model are encountered.
 *  This option is the default.
 *
 */
/*!
 * \var TdfSolutionParameters::TdfThermalSolutionOption TdfSolutionParameters::MaximizeStability
 *
 *  A slower method of computing thermal results, with more convergence
 *  stability. The convergence will be more stable, at the cost of performance.
 */

/*!
 * \enum TdfSolutionParameters::TdfStepSizeType
 *
 *  Enumerated value that specifies what kind of step size is in use
 */
/*!
 * \var TdfSolutionParameters::TdfStepSizeType TdfSolutionParameters::Constant
 *
 *  A constant numeric step size.
 */
/*!
 * \var TdfSolutionParameters::TdfStepSizeType TdfSolutionParameters::Curve
 *
 *  A step size based on a time step curve.
 */
/*!
 * \var TdfSolutionParameters::TdfStepSizeType TdfSolutionParameters::Adaptive
 *
 *  Step sizes based on an adaptive algorithm that adjusts within constraints of
 *  maximum temperature change and minimum and maximum bounds on the step size.
 */

/*!
 * \enum TdfSolutionParameters::TdfThermalLinkAccuracyOption
 *
 * Enumerated value that specifies how face-to-face thermal links are computed.
 */
/*!
 * \var TdfSolutionParameters::TdfThermalLinkAccuracyOption TdfSolutionParameters::MaximizeLinkSpeed
 *
 * This option forces thermal links to only look once per element, as to how
 * much overlap is between two elements that face each other.
 */
/*!
 * \var TdfSolutionParameters::TdfThermalLinkAccuracyOption
 * TdfSolutionParameters::MaximizeLinkAccuracy
 *
 * This option forces thermal links to subdivide each element many times, to
 * give a more accurate relationship of how each element links to adjacent elements.
 * This option is the default.
 */

/*!
 * \enum TdfSolutionParameters::TdfMultiGridResidualMethod
 *
 *  Enumerated value that specifies how the residual will be evaluated at the
 *  end of each inner iteration when using the Multi-Grid solution method.
 */
/*!
 * \var TdfSolutionParameters::TdfMultiGridResidualMethod TdfSolutionParameters::AbsoluteResidual
 *
 *  With the "Absolute Residual" method, the norm of the residual vector is
 *  compared to the Multi-Grid residual tolerance to determine if the inner
 *  solution is converged.
 *
 *  This was the default method prior to version 2021.1.0.
 */
/*!
 * \var TdfSolutionParameters::TdfMultiGridResidualMethod TdfSolutionParameters::ScaledResidual
 *
 *  With the "Scaled Residual" method, the norm of the residual vector is
 *  divided by the norm of the initial residual vector prior to being
 *  compared to the Multi-Grid residual tolerance to determine if the inner
 *  solution is converged.
 *
 *  This is the default method as of version 2021.1.0.
 */

/*!
 * \enum TdfSolutionParameters::TdfMatrixUpdateFrequency
 *
 *  Enumerated value that specifies how often the matrix is updated for use
 *  by the multigrid solution.
 */
/*!
 * \var TdfSolutionParameters::TdfMatrixUpdateFrequency TdfSolutionParameters::LowFrequency.
 *
 *  This option forces the matrix to update least frequently.
 *  Fastest option, least stable. Works for most models.
 *  This option is the default.
 */
/*!
 * \var TdfSolutionParameters::TdfMatrixUpdateFrequency TdfSolutionParameters::MediumFrequency.
 *
 *  This option forces the matrix to update more frequently.
 *  Not as fast, more stable. Works for more models.
 */
/*!
 * \var TdfSolutionParameters::TdfMatrixUpdateFrequency TdfSolutionParameters::HighFrequency.
 *
 *  This option forces the matrix to update most frequently.
 *  Slowest option, most stable. Should only be needed for models that have
 *  trouble converging.
 */

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::TdfSolutionParameters()
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs a default solution parameter, which has
 *  all the settings at a default value.
 *
 * \sa  TdfSolutionParameters(const TdfSolutionParameters &), ~TdfSolutionParameters()
 */
inline TdfSolutionParameters::TdfSolutionParameters()
{
  vData = TdfSolutionParameters_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::TdfSolutionParameters()
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfSolutionParameters(),  ~TdfSolutionParameters()
 */
inline TdfSolutionParameters::TdfSolutionParameters( const TdfSolutionParameters& src )
{
  vData = TdfSolutionParameters_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::~TdfSolutionParameters()
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfSolutionParameters(),  TdfSolutionParameters(const TdfSolutionParameters &)
 */
inline TdfSolutionParameters::~TdfSolutionParameters()
{
  TdfSolutionParameters_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::operator=()
 */
/*!
 * \brief  Assignment operator
 *
 *  This function overwrites the class member data with the data from
 *  the specified class
 *
 * \param src  Instance of the class to copy from
 *
 * \return  Returns the dereferenced `this' pointer.
 *
 * \sa  TdfSolutionParameters(const TdfSolutionParameters &)
 */
inline TdfSolutionParameters& TdfSolutionParameters::operator=( const TdfSolutionParameters& src )
{
  TdfSolutionParameters_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setStartTime()
 */
/*!
 * \brief  Sets the start time of the solution
 *
 *  Note: If the solution initialization is
 *        Tdf::SolutionInit::TransientRestart, then the current model's
 *        start time will be advanced by one time step when the thermal
 *        solution is started.
 *
 * \param start  Start time, in seconds.  For a non-natural environment,
 *               this time is usually set to 0.
 *               For a natural environment, this is the number of seconds
 *               since Dec 31, 1899, 12:00 noon.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  startTime(), setEndTime(), setCurveStartTime(), setStepSize()
 */
inline TDF::TdfStatus TdfSolutionParameters::setStartTime( double start )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setStartTime( vData, start ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setEndTime()
 */
/*!
 * \brief  Sets the end time of the solution
 *
 * \param end  End time, in seconds. For a non-natural environment, this
 *             time is the solution end time in seconds. For a natural
 *             environment, this is the number of seconds since Dec 31,
 *             1899, 12:00 noon.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  endTime(), setStartTime(), setCurveStartTime(), setStepSize()
 */
inline TDF::TdfStatus TdfSolutionParameters::setEndTime( double end )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setEndTime( vData, end ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setCurveStartTime()
 */
/*!
 * \brief  Sets the curve start time
 *
 *  The curve start time is only pertinant to the natural environment
 *  models.  In bounding box models, the solution start time provides the
 *  same functionality that the curve start time provides.
 *
 *  The curve start time allows the use of predefined curves that are
 *  not tied to the solution start time.  The curves can be defined to
 *  start from a specified instant in time, and the solution start time
 *  can be modified without changing the curves.
 *
 * \param useSolnStart  Flag indicating that the solution start time
 *                      should be used as the curve start time.  If this
 *                      parameter is true, the next parameter is ignored.
 * \param start         Start time, in seconds.  This is the number of
 *                      seconds from Dec 31, 1899, 12:00 noon.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  curveStartTime(), setStartTime(), setEndTime()
 */
inline TDF::TdfStatus TdfSolutionParameters::setCurveStartTime( bool useSolnStart, double start )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setCurveStartTime( vData, useSolnStart, start ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setIsEnforceEndTime()
 */
/*!
 * \brief  Sets whether the size of the solution's last time step should
 *         be adjusted so that it matches the end time.
 *
 * \param enforce  True if end time should be matched, false otherwise.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  isEnforceEndTime()
 */
inline TDF::TdfStatus TdfSolutionParameters::setIsEnforceEndTime( bool enforce )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setIsEnforceEndTime( vData, TaiBoolToInt( enforce ) ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setStepSize()
 */
/*!
 *
 * \brief  Sets the solution to use a specified step size
 *
 *  Setting the time step size can be omitted if the end time is the
 *  same as the start time.
 *
 * \param step  time step size, in seconds
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  stepSize()
 */
inline TDF::TdfStatus TdfSolutionParameters::setStepSize( float step )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setStepSize( vData, step ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setStepSizeCurve()
 */
/*!
 * \brief  Sets the solution to use a specified step size curve
 *
 * \param idx  The index curve of the step size curve to use
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  stepSizeCurveIndex()
 */
inline TDF::TdfStatus TdfSolutionParameters::setStepSizeCurve( int idx )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setStepSizeCurve( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setInitialStepSize()
 */
/*!
 * \brief  Sets the initial step size for an adaptive step size solution
 *
 * \param step  Initial step size in seconds
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  initialStepSize()
 */
inline TDF::TdfStatus TdfSolutionParameters::setInitialStepSize( float step )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setInitialStepSize( vData, step ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setMaxTemperatureChange()
 */
/*!
 * \brief  Sets the maximum allowed change in temperature for an
 *         adaptive step size solution
 *
 * \param deltaT  Maximum allowed temperature change in K
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  maxTemperatureChange()
 */
inline TDF::TdfStatus TdfSolutionParameters::setMaxTemperatureChange( float deltaT )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setMaxTemperatureChange( vData, deltaT ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setMinimumStepSize()
 */
/*!
 * \brief  Sets the minimum allowed step size for an
 *         adaptive step size solution
 *
 * \param step  Minimum step size in seconds
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  minimumStepSize()
 */
inline TDF::TdfStatus TdfSolutionParameters::setMinimumStepSize( float step )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setMinimumStepSize( vData, step ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setMaximumStepSize()
 */
/*!
 * \brief  Sets the maximum allowed step size for an
 *         adaptive step size solution
 *
 * \param step  Maximum step size in seconds
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  maximumStepSize()
 */
inline TDF::TdfStatus TdfSolutionParameters::setMaximumStepSize( float step )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setMaximumStepSize( vData, step ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setEnforcedSolutionTimes()
 */
/*!
 * \brief  Sets the times at which the solution will be forced to solve for
 *
 * \param times  List of times in seconds
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  enforcedSolutionTimes()
 */
inline TDF::TdfStatus TdfSolutionParameters::setEnforcedSolutionTimes(
  const std::vector<double>& times )
{
  int status = static_cast<int>( TDF::Failure );
  if ( times.size() > 0 ) {
    status = TdfSolutionParameters_setEnforcedSolutionTimes( vData, &times[0], (int)times.size() );
  } else {
    status = TdfSolutionParameters_setEnforcedSolutionTimes( vData, NULL, 0 );
  }
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setConvergenceType()
 */
/*!
 * \brief  Sets the solution convergence type
 *
 *  There are two different solution convergence criteria that can be
 *  used, TdfSolutionParameters::ToleranceSlope and
 *  TdfSolutionParameters::Tolerance.  The ToleranceSlope criteria is
 *  recommended, and is the default.  The Tolerance slope is provided
 *  for models that consist entirely of terrain type parts.  The terrain
 *  parts converge in at most 10 loops, but the tolerance slope forces
 *  more iterations to make sure.
 *
 * \param type  Convergence type to use for the solution
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  convergenceType(), setTolerance(), setToleranceSlope(), setMaxLoops()
 */
inline TDF::TdfStatus TdfSolutionParameters::setConvergenceType( TdfConvergeType type )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setConvergenceType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setTolerance()
 */
/*!
 * \brief  Sets the tolerance convergence criteria
 *
 *  The tolerance is the maximum temperature change between two iterations
 *  during the solution.  If the maximum change falls below this value,
 *  the solution is considered to be converged.
 *
 * \param tol  Tolerance value to set, in Kelvin
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  tolerance(), setToleranceSlope(), setConvergenceType(), setMaxLoops()
 */
inline TDF::TdfStatus TdfSolutionParameters::setTolerance( double tol )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setTolerance( vData, tol ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setToleranceSlope()
 */
/*!
 * \brief  Sets the tolerance slope convergence criteria
 *
 *  The tolerance slope convergence criteria is the criteria that is used
 *  to determine if a thermal solution has converged.  The maximum
 *  temperature change between two iterations in the solution is tracked.
 *  When the slope of a straight line that is fitted to the history of
 *  temperature changes drops below the tolerance slope setting, the
 *  solution is considered to be converged.
 *
 * \param tolSlope  The tolerance slope value to be stored.  The
 *                  default value for this setting is 5e-07
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  toleranceSlope(), setTolerance(), setConvergenceType(), setMaxLoops()
 */
inline TDF::TdfStatus TdfSolutionParameters::setToleranceSlope( double tolSlope )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setToleranceSlope( vData, tolSlope ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setMaxLoops()
 */
/*!
 * \brief  Sets the maximum number of loops that will be executed for
 *         each time step
 *
 * \param maxLoop  Maximum number of loops, must be greater than 0.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  maxLoops(), setToleranceSlope()
 */
inline TDF::TdfStatus TdfSolutionParameters::setMaxLoops( int maxLoop )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setMaxLoops( vData, maxLoop ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::enableAdaptiveRelaxation()
 */
/*!
 * \brief  Enables adaptive relaxation for the model
 *
 * \param enable  If true, adaptive relaxation is enabled.  If false,
 *                the relaxation factor is used instead.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  adaptiveRelaxationEnabled(), setRelaxationFactor()
 */
inline TDF::TdfStatus TdfSolutionParameters::enableAdaptiveRelaxation( bool enable )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_enableAdaptiveRelaxation( vData, TaiBoolToInt( enable ) ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setRelaxationFactor()
 */
/*!
 * \brief  Sets the relaxation factor for this model
 *
 *  Adjusting the relaxation factor can have a significant effect on the
 *  convergence speed of the model.  It can also cause convergence problems,
 *  so care should be taken when tweaking this value.
 *
 *  Valid range for relaxation factor [0.01 - 1.99].  If this function
 *  is called with a value outside of that range, the function will fail.
 *
 *  If convergence problems are encountered, set the relaxation value to
 *  1.0 to eliminate the relaxation as a source of problems.
 *
 * \param relax  Relaxation value to store.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  relaxationFactor(), enableAdaptiveRelaxation()
 */
inline TDF::TdfStatus TdfSolutionParameters::setRelaxationFactor( float relax )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setRelaxationFactor( vData, relax ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setFluidRelaxationFactor
 */
/*!
 * \brief  Sets the fluid node relaxation factor for this model
 *
 *  Adjusting the fluid node relaxation factor can have a significant effect on
 *  the convergence speed of the model.  It can also cause convergence problems,
 *  so care should be taken when tweaking this value.
 *
 *  Valid range for fluid node relaxation factor [0.01 - 1.99]. If this function
 *  is called with a value outside of that range, the function will fail.
 *
 *  If convergence problems are encountered, set the fluid relaxation value to
 *  1.0 to eliminate the fluid node relaxation as a source of problems.
 *
 * \param relax  Fluid node relaxation value to store.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  fluidRelaxationFactor()
 */
inline TDF::TdfStatus TdfSolutionParameters::setFluidRelaxationFactor( float relax )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setFluidRelaxationFactor( vData, relax ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setSolidVolumeRelaxationFactor()
 */
/*!
 * \brief  Sets the solid Volume relaxation factor for this model
 *
 *  Adjusting the volume solid node relaxation factor can have a significant
 *  effect on the convergence speed of the model.  It can also cause
 *  convergence problems, so care should be taken when tweaking this value.
 *
 *  Valid range for volume solid node relaxation factor [0.01 - 1.99].  If
 *  this function is called with a value outside of that range, the function
 *  will fail.
 *
 *  If convergence problems are encountered, set the solid volume relaxation
 *  value to 1.0 to eliminate the volume solid node relaxation as a source
 *  of problems.
 *
 * \param relax  Solid Volume relaxation value to store.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  solidVolumeRelaxationFactor()
 */
inline TDF::TdfStatus TdfSolutionParameters::setSolidVolumeRelaxationFactor( float relax )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setSolidVolumeRelaxationFactor( vData, relax ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setViewFactorResolution()
 */
/*!
 * \brief  Sets the view factor resolution
 *
 *  The view factor resolution can be tuned, trading off accuracy for
 *  computation speed.  This function adjusts the number of rays that
 *  are cast from each point during the ray trace view factor calculation.
 *
 * \param resolution  View factor resolution to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  viewFactorResolution(), setViewFactorSubdivisions(),
 *      setApparentAreaResolution(), setApparentAreaSpecularResolution()
 */
inline TDF::TdfStatus TdfSolutionParameters::setViewFactorResolution( TdfResolution resolution )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setViewFactorResolution( vData, resolution ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setViewFactorSubdivisions()
 */
/*!
 * \brief  Sets the view factor subdivision count
 *
 *  This function adjusts the number of subdivisions that are done for
 *  each element in the view factor calculation.  Increasing the number
 *  of subdivisions has a very large impact on computation time, but the
 *  accuracy is much increased.  The default setting, VF1, causes rays
 *  to be cast from each element centroid.  Increasing the subdivision
 *  count increases the number of points within each element from which
 *  rays are cast.  The setViewFactorResolution() function allows the
 *  setting of the number of rays that are cast from each point.
 *
 * If \ref setViewFactorFromPatchCentroid() is set to true, this value is
 * ignored during the view factor calculation.
 *
 * \param subDiv  View factor subdivision setting to store.  The default
 *                setting is TdfSolutionParameters::VF1.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  viewFactorSubdivisions(), setViewFactorResolution(),
 *      setApparentAreaResolution(), setViewFactorFromPatchCentroid(),
 *      setApparentAreaSpecularResolution()
 */
inline TDF::TdfStatus TdfSolutionParameters::setViewFactorSubdivisions( TdfResolution subDiv )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setViewFactorSubdivisions( vData, subDiv ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setViewFactorRayPatternType()
 */
/*!
 * \brief  Sets the view factor ray pattern type
 *
 *  This function switches the pattern of rays cast to determine
 *  view factors in the thermal solution.  Prior to Version 9.2.0,
 *  the default pattern was Circular.  Versions 9.2.0 and later
 *  default to Helical.
 *
 * \param  rayPattern  The ray casting algorithm type (e.g.
 *                     TdfRayPattern::Helical,
 *                     TdfRayPattern::Circular)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  viewFactorRayPatternType()
 */
inline TDF::TdfStatus TdfSolutionParameters::setViewFactorRayPatternType( TdfRayPattern rayPattern )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setViewFactorRayPatternType( vData, rayPattern ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setRayTraceSearchSpace()
 */
/*!
 * \brief  Sets the ray trace search space
 *
 *  This function switches the search space used for ray tracing:
 *  <ul>
 *    <li> Apparent areas
 *    <li> Thermal links
 *    <li> View factors
 *  </ul>
 *
 *  Prior to Version 10.2.0, the Uniform grid was used.
 *  The TdfSearchSpace::KdTree provides faster performance for sparse scenes.
 *
 * \param  searchSpace  The search space algorithm type (e.g.
 *                      TdfSearchSpace::Uniform, TdfSearchSpace::KdTree)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  rayTraceSearchSpace()
 */
inline TDF::TdfStatus TdfSolutionParameters::setRayTraceSearchSpace( TdfSearchSpace searchSpace )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setRayTraceSearchSpace( vData, searchSpace ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setSolutionMethod()
 */
/*!
 * \brief  Sets the method for computing thermal solutions.
 *
 *  This function sets a method for computing temperatures.
 *
 *  The multi-grid solver is more accurate for models with fine mesh.
 *
 * \param  solutionMethod  The solution option (e.g.
 *                         TdfSolutionMethod::PartialDirectMethod,
 *                         TdfSolutionMethod::MultiGridMethod)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  solutionMethod()
 */
inline TDF::TdfStatus TdfSolutionParameters::setSolutionMethod( TdfSolutionMethod solutionMethod )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setSolutionMethod( vData, solutionMethod ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setThermalSolutionOption()
 */
/*!
 * \brief  Sets the option being used for computing thermal solutions for
 *  shell elements.
 *
 *  This function sets an optimization setting for computing temperatures of
 *  shell elements. This should be set to Maximum Speed unless there is a
 *  problem with convergence in the model.
 *
 *  Maximum stability increases stability, with a performance cost.
 *
 * \param  solutionOption  The solution option (e.g.
 *                      TdfThermalSolutionOption::MaximumSpeed,
 *                      TdfThermalSolutionOption::MaximumStability)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  thermalSolutionOption()
 */
inline TDF::TdfStatus TdfSolutionParameters::setThermalSolutionOption(
  TdfThermalSolutionOption solutionOption )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setThermalSolutionOption( vData, solutionOption ) );
}

/*---------------------------------------------------------------------
 *  TdfSolutionParameters::setThermalLinkAccuracyOption()
 */
/*!
 * \brief    Sets the option being used for computing relationships
 *           between elements in a face to face thermal link.
 *
 *  This function sets the option used by the solver for calculating
 *  face-to-face thermal link relationships.
 *
 * \param linkAccuracy   The new accuracy option for computing
 *                       face to face thermal links.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  thermalLinkAccuracyOption()
 */
inline TDF::TdfStatus TdfSolutionParameters::setThermalLinkAccuracyOption(
  TdfThermalLinkAccuracyOption linkAccuracy )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setThermalLinkAccuracyOption( vData, linkAccuracy ) );
}

/*---------------------------------------------------------------------
 *  TdfSolutionParameters::setViewFactorFromPatchCentroid()
 */
/*!
 * \brief   Set the view factors to calculate only one origin, from the
 *          patch centroid. The default is "false," which causes view factors
 *          to be calculated for every element and averaged.
 *
 * \param viewFactorFromPatchCentroid  If true, only one view factor from the
 *                    patch will be calculated. If false, view factors will be
 *                    calculated for all elements and averaged for the patch.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setViewFactorSubdivisions(), viewFactorFromPatchCentroid()
 */
inline TDF::TdfStatus TdfSolutionParameters::setViewFactorFromPatchCentroid(
  bool viewFactorFromPatchCentroid )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setViewFactorFromPatchCentroid( vData,
                                                          TaiBoolToInt(
                                                            viewFactorFromPatchCentroid ) ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setApparentAreaResolution()
 */
/*!
 * \brief  Sets the apparent area calculation resolution
 *
 *  The apparent area calculation is a ray trace calculation that
 *  determines the area of each element that is visible from the sun's
 *  viewpoint.  Increasing the apparent area resolution is equivalent
 *  to increasing the view factor subdivision count.  A single ray is
 *  cast from each point towards the sun to determine apparent area.
 *  Increasing the resolution increases the number of points on each
 *  element from which a ray is cast, which eliminates some problems
 *  with large elements whose centroid is shadowed, but has a large
 *  area that is not shadowed.
 *
 *  There is a tradeoff with the apparent area resolution.  The higher
 *  the resolution, the longer the computation takes.
 *
 *  The apparent area calculation is only done with models that have
 *  a natural environment.  Bounding box models don't require this
 *  calculation, so this setting will have no effect for those types of
 *  models.
 *
 * \param resolution  Apparent area resolution setting to store.  The
 *                    internal default for this setting is
 *                    TdfSolutionParameters::APA2.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  apparentAreaResolution(), setViewFactorResolution(),
 *      setViewFactorSubdivisions(), setApparentAreaSpecularResolution()
 */
inline TDF::TdfStatus TdfSolutionParameters::setApparentAreaResolution( TdfResolution resolution )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setApparentAreaResolution( vData, resolution ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setApparentAreaSpecularResolution()
 */
/*!
 * \brief  Sets the resolution for apparent area for specular surface
 *         calculation
 *
 *  The apparent area for specular surfaces calculation is a ray trace
 *  calculation that determines the area of each element that is visible
 *  from the a specular surface's viewpoint.  Increasing the apparent
 *  area resolution is equivalent to increasing the view factor subdivision
 *  count.  A single ray is cast from each point towards the specular surface
 *  to determine apparent area. Increasing the resolution increases the number
 *  of points on each element from which a ray is cast, which eliminates some
 *  problems with large elements whose centroid is shadowed, but has a large
 *  area that is not shadowed.
 *
 *  There is a tradeoff with the apparent area resolution.  The higher
 *  the resolution, the longer the computation takes.
 *
 *  The apparent area calculation is only done with models that have
 *  a natural environment.  Bounding box models don't require this
 *  calculation, so this setting will have no effect for those types of
 *  models.
 *
 * \param resolution  Apparent area for specular surfaces resolution
 *                    setting to store.  The internal default for this
 *                    setting is  TdfSolutionParameters::APA2.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  apparentAreaSpecularResolution(), setViewFactorResolution(),
 *      setViewFactorSubdivisions(), setApparentAreaResolution()
 */
inline TDF::TdfStatus TdfSolutionParameters::setApparentAreaSpecularResolution(
  TdfResolution resolution )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setApparentAreaSpecularResolution( vData, resolution ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setApparentAreaSolarLampResolution()
 */
/*!
 * \brief  Sets the resolution for apparent area for solar lamp calculation
 *
 *  The apparent area for solar lamp calculation is a ray trace
 *  calculation that determines the area of each element that is visible
 *  from the solar lamp's viewpoint.  Increasing the apparent
 *  area resolution is equivalent to increasing the view factor subdivision
 *  count.  A single ray is cast from each point towards the solar lamp
 *  to determine apparent area. Increasing the resolution increases the number
 *  of points on each element from which a ray is cast, which eliminates some
 *  problems with large elements whose centroid is shadowed, but has a large
 *  area that is not shadowed.
 *
 *  There is a tradeoff with the apparent area resolution.  The higher
 *  the resolution, the longer the computation takes.
 *
 *  The solar lamp apparent area calculation is only done with models that have
 *  a bounding box environment.  Natural environment models don't require this
 *  calculation, so this setting will have no effect for those types of models,
 *  or for models with no solar lamp data.
 *
 * \param resolution  Apparent area for solar lamp resolution
 *                    setting to store.  The internal default for this
 *                    setting is  TdfSolutionParameters::APA3.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  apparentAreaSolarLampResolution(), setViewFactorResolution(),
 *      setViewFactorSubdivisions(), setApparentAreaResolution()
 */
inline TDF::TdfStatus TdfSolutionParameters::setApparentAreaSolarLampResolution(
  TdfResolution resolution )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setApparentAreaSolarLampResolution( vData, resolution ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setSolutionInitialization()
 */
/*!
 * \brief  Sets the thermal solution initialization method
 *
 *  Sets the method for initializing the thermal node network prior to
 *  the start of the thermal solution.  See the documentation for the
 *  TdfSolutionParameters::TdfSolutionInit enumerated type for more
 *  description of the options.
 *
 * \par NOTE
 *  When setting TdfSolutionParameters::TransientRestart, the file name
 *  that is specified MUST be a valid file, and MUST have the transient
 *  data available in it.  The solution start time is set using this data,
 *  and cannot be changed further until the solution initialization is
 *  changed to be something other than transient restart.
 *
 * \param initMethod    Solution initialization method to use
 * \param initFileName  File name of the file containing the initialization
 *                      data.  This is ignored for the
 *                      TdfSolutionParameters::PartSettings initialization
 *                      method.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  solutionInitializationMethod(), solutionInitializationFileName()
 */
inline TDF::TdfStatus TdfSolutionParameters::setSolutionInitialization( TdfSolutionInit initMethod,
                                                                        const char* initFileName )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setSolutionInitialization( vData, initMethod, initFileName ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setUseSolutionInitializationAbsolutePath()
 */
/*!
 * \brief  Sets the flag indicating whether the absolute path to the
 *         solution initialization file is to be used.
 *
 *  If the initialization file is specified with an absolute path, this flag
 *  indicates whether that path is to be used.
 *
 *  When the initialization file is specified with an absolute path and this
 *  flag is set to false, the path to the initialization file is ignored and
 *  the application looks in the model directory for the initialization file.
 *
 *  When the initialization file is specified with an absolute path and this
 *  flag is set to true, the application looks in the specified location
 *  for the file.
 *
 *  If the initialization file is specified with a relative path (or no path at
 *  all), this flag is ignored and the application always looks relative
 *  to the model directory for the file.
 *
 * \param useAbsolute  Flag indicating whether the absolute path to the
 *                     solution initialization file is to be used.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  useSolutionInitializationAbsolutePath(), setSolutionInitialization()
 */
inline TDF::TdfStatus TdfSolutionParameters::setUseSolutionInitializationAbsolutePath(
  bool useAbsolute )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setUseSolutionInitializationAbsolutePath( vData,
                                                                    TaiBoolToInt( useAbsolute ) ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setSaveTransientRecord()
 */
/*!
 * \brief  Sets the flag indicating whether the transient data should be
 *         saved to the Tdf file
 *
 *  Extra data is needed to use the TdfSolutionParameters::TransientRestart
 *  and TdfSolutionParameters::TransientInit solution initialization
 *  methods.  This data is saved to the Tdf file during a thermal solution,
 *  but the save can be disabled to reduce file size requirements.  If the
 *  model will be used to initialize a transient restart or initialization
 *  run, this flag needs to be set.
 *
 * \param save  Flag indicating whether the extra transient initialization
 *              data is to be saved during the thermal solution.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  saveTransientRecord(), setResultOutputMode(), addElementToOutputList()
 */
inline TDF::TdfStatus TdfSolutionParameters::setSaveTransientRecord( bool save )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setSaveTransientRecord( vData, TaiBoolToInt( save ) ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setResultOutputMode()
 */
/*!
 * \brief  Sets the desired results to store during a thermal solution
 *
 *  The amount of thermal results that are stored in the Tdf file can be
 *  adjusted to eliminate undesired nodes and save on disk space
 *  requirements.  If only the model surface data is required, all other
 *  data can be ignored, significantly reducing the disk space needed to
 *  store large models.
 *
 * \param mode   Thermal results output mode to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  addElementToOutputList(), clearElementOutputList()
 */
inline TDF::TdfStatus TdfSolutionParameters::setResultOutputMode( TdfOutputMode mode )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setResultOutputMode( vData, mode ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::addElementToOutputList()
 */
/*!
 * \brief  Adds an element to the list of elements whose internal nodes
 *         are stored in the thermal results
 *
 *  Add an element that will have all of its internal nodes saved when
 *  a thermal solution is run.  This setting will only have an effect
 *  if the result save selection is
 *  TdfSolutionParameters::SurfaceNodesPlusSelected.  This result save
 *  setting causes all the surface nodes to be saved, ignoring all
 *  internal nodes, except for the specified elements.  Internal nodes
 *  appear in TdfPart::ThreeLayer and TdfPart::Terrain type parts.
 *
 * \param elementID  Element ID of element to save the thermal results
 *                   for all internal nodes.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setResultOutputMode(), clearElementOutputList()
 */
inline TDF::TdfStatus TdfSolutionParameters::addElementToOutputList( int elementID )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_addElementToOutputList( vData, elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::clearElementOutputList()
 */
/*!
 * \brief  Clears the list of elements that have the thermal results for
 *         internal nodes saved
 *
 *  Clears all the elements from the list of elements that have the
 *  thermal results for internal nodes saved to the Tdf file.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  addElementToOutputList(), setResultOutputMode()
 */
inline TDF::TdfStatus TdfSolutionParameters::clearElementOutputList()
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_clearElementOutputList( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::firstHookFunctionType()
 */
/*!
 * \brief Retrieves the first hook function type to appear in
 *        the TDF::TdfRoutineType enumeration
 *
 * \return Returns the first hook function user routine type
 * \sa numberOfHookFunctionTypes()
 */
inline TDF::TdfRoutineType TdfSolutionParameters::firstHookFunctionType() const
{
  return static_cast<TDF::TdfRoutineType>( TdfSolutionParameters_firstHookFunctionType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::numberOfHookFunctionTypes()
 */
/*!
 * \brief Retrieves the number of user routine types applicable for use
 *        as hook functions
 *
 * \return Returns the number of hook function user routine types
 * \sa firstHookFunctionType()
 */
inline int TdfSolutionParameters::numberOfHookFunctionTypes() const
{
  return TdfSolutionParameters_numberOfHookFunctionTypes( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::numberOfHookFunctionsInCallList()
 */
/*!
 * \brief Retrieves the number of hook functions in the call list
 *
 * \param routineType  The routine type
 *
 * \return             Returns the number of hook functions in the call list
 */
inline int TdfSolutionParameters::numberOfHookFunctionsInCallList(
  TdfRoutineType routineType ) const
{
  return TdfSolutionParameters_numberOfHookFunctionsInCallList( vData, routineType );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::addHookFunctionToCallList()
 */
/*!
 * \brief Adds a hook function type user routine to the call list
 *
 * \param routineType  The user routine type
 * \param routine      Contains the routine ID and user data
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa removeHookFunctionFromCallList()
 */
inline TDF::TdfStatus TdfSolutionParameters::addHookFunctionToCallList(
  TdfRoutineType routineType,
  const TdfRoutineProperty& routine )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_addHookFunctionToCallList( vData, routineType, routine.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::hookFunctionInCallList()
 */
/*!
 * \brief Retrieves a hook function from the call list
 *
 * \param routineType  The user routine type
 * \param index        The index (zero-indexed in calling order)
 *
 * \if CppDoc
 *   \param routine Return value. Contains the routine ID and user data
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns TdfRoutineProperty containing the routine ID
 *           and user data.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa addHookFunctionToCallList()
 */
inline TDF::TdfStatus TdfSolutionParameters::hookFunctionInCallList(
  TdfRoutineType routineType,
  int index,
  TdfRoutineProperty& routine ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_hookFunctionInCallList( vData, routineType, index, routine.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::removeHookFunctionFromCallList()
 */
/*!
 * \brief Removes a hook function from the call list
 *
 * \param routineType  The user routine type
 * \param index        The index (zero-indexed in calling order)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa addHookFunctionToCallList()
 */
inline TDF::TdfStatus TdfSolutionParameters::removeHookFunctionFromCallList(
  TdfRoutineType routineType,
  int index )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_removeHookFunctionFromCallList( vData, routineType, index ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::clearHookFunctionCallList()
 */
/*!
 * \brief Clears the call list of all hook functions of the specified type
 *
 * \param routineType  The user routine type
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa removeHookFunctionFromCallList()
 */
inline TDF::TdfStatus TdfSolutionParameters::clearHookFunctionCallList( TdfRoutineType routineType )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_clearHookFunctionCallList( vData, routineType ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::reduceSolarApparentAreaCalcs()
 */
/*!
 * \brief Enables/disables the feature to reduce the number of solar apparent
 *        area calculations
 *
 * \param enable   Enables the ability to reduce the number of solar area
 *                 apparent area calculations
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setSolarAngleChange()
 */
inline TDF::TdfStatus TdfSolutionParameters::reduceSolarApparentAreaCalcs( bool enable )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_reduceSolarApparentAreaCalcs( vData, TaiBoolToInt( enable ) ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setSolarAngleChange()
 */
/*!
 * \brief Sets the angular cutoff for calculating the solar apparent area
 *
 * \param angle   Solar angle cutoff, degrees
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa reduceSolarApparentAreaCals(), solarAngleChange()
 */
inline TDF::TdfStatus TdfSolutionParameters::setSolarAngleChange( float angle )
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_setSolarAngleChange( vData, angle ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setMultiGridResidual()
 */
/*!
 * \brief  Sets the multi-grid solver residual method and value
 *
 * \param residualMethod  Method to use for evaluating the Multi-Grid solver
 *                        residual to determine convergence.
 * \param residualValue   Value of the residual tolerance
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  multiGridResidualMethod(), multiGridResidualValue()
 */
inline TDF::TdfStatus TdfSolutionParameters::setMultiGridResidual(
  TdfMultiGridResidualMethod residualMethod,
  double residualValue )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setMultiGridResidual( vData, residualMethod, residualValue ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setMultiGridInnerIterations()
 */
/*!
 * \brief  Sets the multi-grid solver inner iterations
 *
 * \param iter  Number of inner iterations to be used in the multi-grid solution.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  multiGridInnerIterations()
 */
inline TDF::TdfStatus TdfSolutionParameters::setMultiGridInnerIterations( int iter )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setMultiGridInnerIterations( vData, iter ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setMultiGridRelaxation()
 */
/*!
 * \brief  Sets the multi-grid solver relaxation
 *
 * \param relax  Relaxation value for multi-grid solver. Valid values
 *               are strictly greater than zero and less than or equal to 2.0.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  multiGridRelaxation()
 */
inline TDF::TdfStatus TdfSolutionParameters::setMultiGridRelaxation( double relax )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setMultiGridRelaxation( vData, relax ) );
}

/*---------------------------------------------------------------------
 *  TdfSolutionParameters::setMultiGridUpdateFrequency()
 */
/*!
 * \brief   Updates the frequency at which the matrix is updated for use by
 *          the multi-grid solution.
 *
 * \param freq   The new frequency (Low, Medium, High, Max).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa multiGridUpdateFrequency()
 */
inline TDF::TdfStatus TdfSolutionParameters::setMultiGridUpdateFrequency(
  TdfMatrixUpdateFrequency freq )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setMultiGridUpdateFrequency( vData, freq ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::enableMultiGridNodeOrderOptimization()
 */
/*!
 * \brief Enables/disables the feature to optimize the node order before
 *        performing a multi-grid solution.
 *
 * \param enable   Flag enables/disables the optimization of node order prior
 *                 to performing a multi-grid solution in order to achieve
 *                 optimal distributed-parallel solution performance.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa multiGridNodeOrderOptimizationEnabled()
 */
inline TDF::TdfStatus TdfSolutionParameters::enableMultiGridNodeOrderOptimization( bool enable )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_enableMultiGridNodeOrderOptimization( vData, TaiBoolToInt( enable ) ) );
}


/*----------------------------------------------------------------------
 *  TdfSolutionParameters::enableMultiGridMultipleRadiationSweeps()
 */
/*!
 * \brief Enables/disables the feature to defer the radiation calculation
 *        and allows for multiple sweeps at that time.
 *
 * \param enable   Flag enables/disables the ability to use multiple radiation
 *                 sweeps in a multi-grid solution in order to improve
 *                 convergence with certain models.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setMultiGridNumberOfRadiationSweeps()
 */
inline TDF::TdfStatus TdfSolutionParameters::enableMultiGridMultipleRadiationSweeps( bool enable )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_enableMultiGridMultipleRadiationSweeps( vData, TaiBoolToInt( enable ) ) );
}


/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setMultiGridNumberOfRadiationSweeps()
 */
/*!
 * \brief If multiple radiation sweeps are enabled, this value controls how
 *        many sweeps are performed.  An increased number of sweeps is
 *        intended to improve convergence in a multi-grid solution with
 *        certain models.
 *
 * \param nSweeps  The number of sweeps that should be performed.  Note that
 *                 this value must be greater than zero.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa enableMultiGridMultipleRadiationSweeps()
 */
inline TDF::TdfStatus TdfSolutionParameters::setMultiGridNumberOfRadiationSweeps( int nSweeps )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setMultiGridNumberOfRadiationSweeps( vData, nSweeps ) );
}


/*----------------------------------------------------------------------
 *  TdfSolutionParameters::enableOptimizeVolumeElementAccuracy()
 */
/*!
 * \brief Enables/disables the feature to optimize the accuracy of thermal
 *        calculations on tetrahedral elements.
 *
 * \param enable   Flag enables/disables optimizing the accuracy of
 *                 thermal calculations on tetrahedral elements when
 *                 performing a thermal simulation.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa optimizeVolumeElementAccuracyEnabled()
 */
inline TDF::TdfStatus TdfSolutionParameters::enableOptimizeVolumeElementAccuracy( bool enable )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_enableOptimizeVolumeElementAccuracy( vData, TaiBoolToInt( enable ) ) );
}


/*----------------------------------------------------------------------
 *  TdfSolutionParameters::startTime()
 */
/*!
 * \brief  Retrieves the solution start time
 *
 *  Note: If the solution initialization is
 *        Tdf::SolutionInit::TransientRestart, then the start time is the last
 *        time in the initialization model. In this case, the current model's
 *        start time will be advanced by one time step when the thermal
 *        solution is started.
 *
 * \return  Returns the start time.  For natural environments, this is
 *          the number of seconds from Dec 31, 1899, 12:00 noon.  For
 *          bounding box environments, this is the number of seconds.
 *
 * \sa  setStartTime(), endTime(), curveStartTime()
 */
inline double TdfSolutionParameters::startTime() const
{
  return TdfSolutionParameters_startTime( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::endTime()
 */
/*!
 * \brief  Retrieves the end time of the solution
 *
 * \return  Returns the end time.  For natural environments, this is
 *          the number of seconds from Dec 31, 1899, 12:00 noon.  For
 *          bounding box environments, this is the start time + the
 *          duration.
 *
 * \sa  setEndTime(), startTime(), curveStartTime()
 */
inline double TdfSolutionParameters::endTime() const
{
  return TdfSolutionParameters_endTime( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::curveStartTime()
 */
/*!
 * \brief  Retrieves the curve start time
 *
 * \return  Returns the curve start time.  For natural environments, this
 *          is the number of seconds from Dec 31, 1899, 12:00 noon.  For
 *          bounding box environments, this is always zero.
 *
 * \sa  setCurveStartTime(), curveStartUsesSolnStart(), startTime(), endTime()
 */
inline double TdfSolutionParameters::curveStartTime() const
{
  return TdfSolutionParameters_curveStartTime( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::curveStartUsesSolnStart()
 */
/*!
 * \brief  Retrieves the flag indicating whether the curve star time
 *         is the same as the solution start time.
 *
 * \return  Returns true if the curve start time is the same as the
 *          solution start time, false otherwise.
 *
 * \sa  setCurveStartTime(), curveStartTime()
 */
inline bool TdfSolutionParameters::curveStartUsesSolnStart() const
{
  return TaiIntToBool( TdfSolutionParameters_curveStartUsesSolnStart( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::isEnforceEndTime()
 */
/*!
 * \brief  Retrieves the flag indicating whether the last time step should
 *         be adjusted to match the end time.
 *
 * \return  Returns true if the last time step should match the end time,
 *          false otherwise.
 *
 * \sa  setIsEnforceEndTime()
 */
inline bool TdfSolutionParameters::isEnforceEndTime() const
{
  return TaiIntToBool( TdfSolutionParameters_isEnforceEndTime( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::stepSizeType()
 */
/*!
 * \brief  Retrieves which step size type is set (Constant, Curve, Adaptive).
 *
 * \return  Returns step size type
 */
inline TdfSolutionParameters::TdfStepSizeType TdfSolutionParameters::stepSizeType() const
{
  return static_cast<TdfSolutionParameters::TdfStepSizeType>(
    TdfSolutionParameters_stepSizeType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::stepSize()
 */
/*!
 * \brief  Retrieves the time step size
 *
 * \return  Returns the time step size, in seconds
 *
 * \sa  setStepSize()
 */
inline float TdfSolutionParameters::stepSize() const
{
  return TdfSolutionParameters_stepSize( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::stepSizeCurveIndex()
 */
/*!
 * \brief  Retrieves the curve index of the step size curve
 *
 * \return  Returns the curve index
 *
 * \sa  setStepSizeCurve()
 */
inline int TdfSolutionParameters::stepSizeCurveIndex() const
{
  return TdfSolutionParameters_stepSizeCurveIndex( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::initialStepSize()
 */
/*!
 * \brief  Retrieves the initial step size for an adaptive step size solution
 *
 * \return  Initial step size in seconds
 *
 * \sa  setInitialStepSize()
 */
inline float TdfSolutionParameters::initialStepSize() const
{
  return TdfSolutionParameters_initialStepSize( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::maxTemperatureChange()
 */
/*!
 * \brief  Retrieves the maximum allowed change in temperature for an
 *         adaptive step size solution
 *
 * \return  Maximum temperature change in K
 *
 * \sa  setMaxTemperatureChange()
 */
inline float TdfSolutionParameters::maxTemperatureChange() const
{
  return TdfSolutionParameters_maxTemperatureChange( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::minimumStepSize()
 */
/*!
 * \brief  Retrieves the minimum allowed step size for an
 *         adaptive step size solution
 *
 * \return  Minimum step size in seconds
 *
 * \sa  setMinimumStepSize()
 */
inline float TdfSolutionParameters::minimumStepSize() const
{
  return TdfSolutionParameters_minimumStepSize( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::maximumStepSize()
 */
/*!
 * \brief  Retrieves the maximum allowed step size for an
 *         adaptive step size solution
 *
 * \return  Maximum step size in seconds
 *
 * \sa  setMaximumStepSize()
 */
inline float TdfSolutionParameters::maximumStepSize() const
{
  return TdfSolutionParameters_maximumStepSize( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::enforcedSolutionTimes()
 */
/*!
 * \brief  Retrieves the times at which the solution will be forced to
 *         solve for
 *
 * \return  Enforced solution times in seconds
 *
 * \sa  setEnforcedSolutionTimes()
 */
inline std::vector<double> TdfSolutionParameters::enforcedSolutionTimes() const
{
  int nTimes = TdfSolutionParameters_enforcedSolutionTimesCount( vData );
  std::vector<double> times( nTimes, 0.0 );
  if ( nTimes > 0 ) {
    TdfSolutionParameters_enforcedSolutionTimes( vData, &times[0] );
  }
  return times;
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::maxLoops()
 */
/*!
 * \brief  Retrieves the maximum loop (iteration) count setting
 *
 *  The max loop count is used to bail out of the solution if convergence
 *  has not occurred within that many iterations.
 *
 * \return  Returns the max loop count
 *
 * \sa  setMaxLoops(), toleranceSlope()
 */
inline int TdfSolutionParameters::maxLoops() const
{
  return TdfSolutionParameters_maxLoops( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::convergenceType()
 */
/*!
 * \brief  Retrieves the solution convergence type
 *
 * \return  Returns the current convergence type setting
 *
 * \sa  setConvergenceType(), tolerance(), toleranceSlope(), maxLoops()
 */
inline TdfSolutionParameters::TdfConvergeType TdfSolutionParameters::convergenceType() const
{
  return static_cast<TdfSolutionParameters::TdfConvergeType>(
    TdfSolutionParameters_convergenceType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::tolerance()
 */
/*!
 * \brief  Retrieves the tolerance setting
 *
 *  The tolerance is the maximum temperature change between any 2 nodes
 *  in successive iterations.  When the entire model falls within this
 *  parameter, it is considered to be converged.
 *
 * \return  Returns the tolerance setting, in Kelvin
 *
 * \sa  setTolerance(), toleranceSlope(), convergenceType(), maxLoops()
 */
inline double TdfSolutionParameters::tolerance() const
{
  return TdfSolutionParameters_tolerance( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::toleranceSlope()
 */
/*!
 * \brief  Retrieves the tolerance slope convergence criteria
 *
 * \return  Returns the tolerance slope convergence criteria
 *
 * \sa  setToleranceSlope(), tolerance(), convergenceType(), maxLoops()
 */
inline double TdfSolutionParameters::toleranceSlope() const
{
  return TdfSolutionParameters_toleranceSlope( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::adaptiveRelaxationEnabled()
 */
/*!
 * \brief  Checks to see if the solution will use adaptive relaxation
 *
 *  Adaptive relaxation can help speed up convergence for some models.
 *
 * \return  Returns true if adaptive relaxation enabled, false otherwise
 *
 * \sa  enableAdaptiveRelaxation(), relaxationFactor()
 */
inline bool TdfSolutionParameters::adaptiveRelaxationEnabled() const
{
  return TaiIntToBool( TdfSolutionParameters_adaptiveRelaxationEnabled( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::relaxationFactor()
 */
/*!
 * \brief  Retrieves the solution relaxation factor
 *
 *  This function will fail if the adaptive relaxation flag is set.  In
 *  that case, the relaxation factor is adaptively determined by the
 *  solver.
 *
 * \if CppDoc
 *   \param relax  Return value.  The relaxation factor
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the relaxation factor.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setRelaxationFactor(), adaptiveRelaxationEnabled()
 */
inline TDF::TdfStatus TdfSolutionParameters::relaxationFactor( float& relax ) const
{
  return static_cast<TDF::TdfStatus>( TdfSolutionParameters_relaxationFactor( vData, &relax ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::fluidRelaxationFactor()
 */
/*!
 * \brief  Retrieves the fluid node relaxation factor
 *
 *  This function will retrieve the relaxation factor that is used for
 *  fluid nodes in the model.
 *
 * \return  Returns the fluid node relaxation value stored in data
 *
 * \sa  setFluidRelaxationFactor()
 */
inline float TdfSolutionParameters::fluidRelaxationFactor() const
{
  return TdfSolutionParameters_fluidRelaxationFactor( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::solidVolumeRelaxationFactor()
 */
/*!
 * \brief  Retrieves the volume solid node relaxation factor
 *
 *  This function will retrieve the relaxation factor that is used for
 *  volume solid nodes in the model.
 *
 * \return  Returns the volume solid node relaxation value stored in data
 *
 * \sa  setSolidVolumeRelaxationFactor()
 */
inline float TdfSolutionParameters::solidVolumeRelaxationFactor() const
{
  return TdfSolutionParameters_solidVolumeRelaxationFactor( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::viewFactorResolution
 */
/*!
 * \brief  Retrieves the view factor resolution setting
 *
 *  The view factor resolution can be tuned, trading off computation
 *  speed for accuracy.
 *
 * \return  Returns the view factor resolution setting
 *
 * \sa  setViewFactorResolution(), viewFactorSubdivisions(),
 *      apparentAreaResolution(), apparentAreaSpecularResolution()
 */
inline TdfSolutionParameters::TdfResolution TdfSolutionParameters::viewFactorResolution() const
{
  return static_cast<TdfSolutionParameters::TdfResolution>(
    TdfSolutionParameters_viewFactorResolution( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::viewFactorSubdivisions
 */
/*!
 * \brief  Retrieves the view factor subdivisions accuracy setting
 *
 * If \ref viewFactorFromPatchCentroid() is set to true, this value is
 * ignored during the view factor calculation.
 *
 * \return  Returns the view factor subdivisions accuracy setting
 *
 * \sa  setViewFactorSubdivisions(), viewFactorResolution(),
 *      apparentAreaResolution(), apparentAreaSpecularResolution(),
 *      viewFactorFromPatchCentroid()
 */
inline TdfSolutionParameters::TdfResolution TdfSolutionParameters::viewFactorSubdivisions() const
{
  return static_cast<TdfSolutionParameters::TdfResolution>(
    TdfSolutionParameters_viewFactorSubdivisions( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::viewFactorRayPatternType()
 */
/*!
 * \brief Retrieves the view factor ray pattern
 *
 *  This function retrieves the pattern of rays cast to determine
 *  view factors in the thermal solution.  Prior to Version 9.2.0,
 *  the default pattern was Circular.  Versions 9.2.0 and later
 *  default to Helical.
 *
 * \return Returns the type of ray pattern
 *
 * \sa setViewFactorRayPatternType()
 */
inline TdfSolutionParameters::TdfRayPattern TdfSolutionParameters::viewFactorRayPatternType() const
{
  return static_cast<TdfSolutionParameters::TdfRayPattern>(
    TdfSolutionParameters_viewFactorRayPatternType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::rayTraceSearchSpace()
 */
/*!
 * \brief  Returns the ray trace search space
 *
 *  This function returns the search space used for ray tracing:
 *  <ul>
 *    <li> Apparent areas
 *    <li> Thermal links
 *    <li> View factors
 *  </ul>
 *
 *  Prior to Version 10.2.0, the Uniform grid was used.
 *  The TdfSearchSpace::KdTree provides faster performance for sparse scenes.
 *
 * \return  The search space algorithm type (e.g.
 *          TdfSearchSpace::Uniform, TdfSearchSpace::KdTree)
 *
 * \sa  setRayTraceSearchSpace()
 */
inline TdfSolutionParameters::TdfSearchSpace TdfSolutionParameters::rayTraceSearchSpace() const
{
  return static_cast<TdfSolutionParameters::TdfSearchSpace>(
    TdfSolutionParameters_rayTraceSearchSpace( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::solutionMethod()
 */
/*!
 * \brief  Returns the solution convergence method.
 *
 *  This function returns the solution method used for calculating the thermal
 *  results
 *
 * \return  The solution method (PartialDirectMethod, MultiGridMethod)
 *
 * \sa  setSolutionMethod()
 */
inline TdfSolutionParameters::TdfSolutionMethod TdfSolutionParameters::solutionMethod() const
{
  return static_cast<TdfSolutionParameters::TdfSolutionMethod>(
    TdfSolutionParameters_solutionMethod( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::thermalSolutionOption()
 */
/*!
 * \brief  Returns the thermal solution convergence option.
 *
 *  This function returns the solution option used for calculating the thermal
 *  results of shell elements.
 *
 * \return  The thermal solution option (Maximize speed or Maximize stability)
 *
 * \sa  setThermalSolutionOption()
 */
inline TdfSolutionParameters::TdfThermalSolutionOption
TdfSolutionParameters::thermalSolutionOption() const
{
  return static_cast<TdfSolutionParameters::TdfThermalSolutionOption>(
    TdfSolutionParameters_thermalSolutionOption( vData ) );
}

/*---------------------------------------------------------------------
 *       TdfSolutionParameters::thermalLinkAccuracyOption()
 */
/*!
 * \brief    Returns the thermal link accuracy option.
 *
 *  This function returns the option used by the solver for calculating
 *  face-to-face thermal link relationships.
 *
 * \return   The thermal link acccuracy option (Maximize speed or
 *           Maximize accuracy )
 *
 * \sa  setThermalLinkAccuracyOption()
 */
inline TdfSolutionParameters::TdfThermalLinkAccuracyOption
TdfSolutionParameters::thermalLinkAccuracyOption() const
{
  return static_cast<TdfSolutionParameters::TdfThermalLinkAccuracyOption>(
    TdfSolutionParameters_thermalLinkAccuracyOption( vData ) );
}

/*---------------------------------------------------------------------
 *       TdfSolutionParameters::viewFactorFromPatchCentroid()
 */
/*!
 * \brief   Returns whether the view factors are calculated only once per patch,
 *          from the patch centroid. The default is "false," which causes view
 *          factors to be calculated for every element and averaged.
 *
 *\return   Returns whether the view factors are calculated once per patch.
 *
 * \sa  viewFactorSubdivisions(), setViewFactorFromPatchCentroid()
 */
inline bool TdfSolutionParameters::viewFactorFromPatchCentroid() const
{
  return TaiIntToBool( TdfSolutionParameters_viewFactorFromPatchCentroid( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::apparentAreaResolution()
 */
/*!
 * \brief  Retrieves the resolution for apparent area accuracy setting
 *
 * \return  Returns the resolution for apparent area accuracy setting
 *
 * \sa  setApparentAreaResolution(), viewFactorSubdivisions(), viewFactorResolution(),
 *      apparentAreaSpecularResolution()
 */
inline TdfSolutionParameters::TdfResolution TdfSolutionParameters::apparentAreaResolution() const
{
  return static_cast<TdfSolutionParameters::TdfResolution>(
    TdfSolutionParameters_apparentAreaResolution( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::apparentAreaSpecularResolution()
 */
/*!
 * \brief  Retrieves the resolution for apparent area for specular surfaces
 *         accuracy setting
 *
 * \return  Returns the resolution for apparent area for specular surfaces
 *          accuracy setting
 *
 * \sa  setApparentAreaSpecularResolution(), viewFactorSubdivisions(),
 *      viewFactorResolution(), apparentAreaResolution()
 */
inline TdfSolutionParameters::TdfResolution TdfSolutionParameters::apparentAreaSpecularResolution()
  const
{
  return static_cast<TdfSolutionParameters::TdfResolution>(
    TdfSolutionParameters_apparentAreaSpecularResolution( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::apparentAreaSolarLampResolution()
 */
/*!
 * \brief  Retrieves the resolution for apparent area for solar lamp
 *         accuracy setting
 *
 * \return  Returns the resolution for apparent area for solar lamp
 *          accuracy setting
 *
 * \sa  setApparentAreaSpecularResolution(),  viewFactorSubdivisions(),
 *      viewFactorResolution(), apparentAreaResolution()
 */
inline TdfSolutionParameters::TdfResolution TdfSolutionParameters::apparentAreaSolarLampResolution()
  const
{
  return static_cast<TdfSolutionParameters::TdfResolution>(
    TdfSolutionParameters_apparentAreaSolarLampResolution( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::solutionInitializationMethod()
 */
/*!
 * \brief  Retrieves the solution initialization method
 *
 * \return  Returns the solution initialization method
 *
 * \sa  setSolutionInitialization(), solutionInitializationFileName()
 */
inline TdfSolutionParameters::TdfSolutionInit TdfSolutionParameters::solutionInitializationMethod()
  const
{
  return static_cast<TdfSolutionParameters::TdfSolutionInit>(
    TdfSolutionParameters_solutionInitializationMethod( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::solutionInitializationFileName()
 */
/*!
 * \brief  Retrieves the solution initialization file name
 *
 * \return  Returns the solution initialization file name
 *
 * \sa  setSolutionInitialization(), solutionInitializationMethod()
 */
inline const char* TdfSolutionParameters::solutionInitializationFileName() const
{
  return TdfSolutionParameters_solutionInitializationFileName( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::useSolutionInitializationAbsolutePath()
 */
/*!
 * \brief  Retrieves the flag indicating whether an absolute path is used
 *         to find the solution initialization file
 *
 * \return  Returns true if the absolute path is to be used, false otherwise
 *
 * \sa  setUseSolutionInitializationAbsolutePath(), solutionInitializationFileName()
 */
inline bool TdfSolutionParameters::useSolutionInitializationAbsolutePath() const
{
  return TaiIntToBool( TdfSolutionParameters_useSolutionInitializationAbsolutePath( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::saveTransientRecord()
 */
/*!
 * \brief  Retrieves the save transient record flag
 *
 *  The save transient record flag is used to indicate whether the extra
 *  data needed to do a transient restart should be saved to the Tdf file
 *  when the model is run.
 *
 * \return  Returns true if the transient record will be saved, false if
 *          the record will be omitted from the Tdf file.
 *
 * \sa  setSaveTransientRecord(), resultOutputMode()
 */
inline bool TdfSolutionParameters::saveTransientRecord() const
{
  return TaiIntToBool( TdfSolutionParameters_saveTransientRecord( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::resultOutputMode()
 */
/*!
 * \brief  Retrieves the result output mode
 *
 *  Some of a model's thermal results can be omitted from the Tdf file
 *  to preserve disk space.  This function retrieves the setting that
 *  controls what results are written to disk.
 *
 * \return  Returns the result output setting
 *
 * \sa  setResultOutputMode(), elementFromOutputList()
 */
inline TdfSolutionParameters::TdfOutputMode TdfSolutionParameters::resultOutputMode() const
{
  return static_cast<TdfSolutionParameters::TdfOutputMode>(
    TdfSolutionParameters_resultOutputMode( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::elementOutputListCount()
 */
/*!
 * \brief  Retrieves the number of elements whose internal nodes are stored
 *
 *  When the thermal results for geometry surfaces only are stored in
 *  the Tdf file, selected elements can have their thermal results for
 *  non-surface (internal) nodes stored also.  This function retrieves
 *  the number of elements that will have their internal nodes' thermal
 *  results stored in the Tdf file.
 *
 * \return  Returns the number of selected elements.
 *
 * \sa  addElementToOutputList(), resultOutputMode(), elementFromOutputList(),
 *      validElementOutputListIndex()
 */
inline int TdfSolutionParameters::elementOutputListCount() const
{
  return TdfSolutionParameters_elementOutputListCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::validElementOutputListIndex()
 */
/*!
 * \brief  Checks whether the specified saved element index is in range
 *
 *  This function checks if the specified index is between 0 and the
 *  number of save selection elements.
 *
 * \param idx  The index to retrieve
 *
 * \return  Returns true if the index is valid, false otherwise
 *
 * \sa  elementFromOutputList(), elementOutputListCount()
 */
inline bool TdfSolutionParameters::validElementOutputListIndex( int idx ) const
{
  return TaiIntToBool( TdfSolutionParameters_validElementOutputListIndex( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::elementFromOutputList()
 */
/*!
 * \brief   Retrieves the element ID of the indexed element
 *
 *  Retrieves the element ID of the indexed element that will have the
 *  thermal results for it's internal nodes stored in the Tdf file.
 *
 * \param idx  Index of element to retrieve.  This index should be
 *             validated with the validElementOutputListIndex() function.
 *
 * \return  Returns the element ID of the indexed element.  If the
 *          index is out of range, TDF::InvalidID is returned.
 *
 * \sa  addElementToOutputList(), validElementOutputListIndex(),
 *      elementOutputListCount()
 */
inline int TdfSolutionParameters::elementFromOutputList( int idx ) const
{
  return TdfSolutionParameters_elementFromOutputList( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::setWriteFrequency()
 */
/*!
 * \brief  Sets the write frequency
 *
 *  The write frequency (formerly "save frequency")is the number of time steps
 *  between each results record that is stored in the Tdf file.
 *
 * \param property  Write frequency to store; (value) must be greater than 0
 *   (curve) must be of WriteFrequency curve type
 *
 * \if CppDoc
 *   \return Returns TDF::Success upon successful completion.
 *           Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa writeFrequency()
 */
inline TDF::TdfStatus TdfSolutionParameters::setWriteFrequency( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_setWriteFrequency( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::writeFrequency()
 */
/*!
 * \brief  Retrieves the results write frequency
 *
 *  The results write frequency (formerly "save frequency" )specifies how often
 *  the computed results are saved to the file.  This is the number of time
 *  steps between each results record that is stored in the file.
 *
 * \if CppDoc
 *   \param property  Return value. The save frequency.
 *
 *   \return Returns TDF::Success upon successful completion.
 *           Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the save frequency
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setSaveFrequency()
 */
inline TDF::TdfStatus TdfSolutionParameters::writeFrequency( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfSolutionParameters_writeFrequency( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::isSolarApparentAreaCalcsReduced()
 */
/*!
 * \brief  Returns a flag that indicates that the solar apparent area
 *         calculations are reduced
 *
 *  This function returns a flag that indicates that the solar apparent area
 *  calculations are reduced
 *
 * \return  Returns true if the solar apparent area is reduced.
 *
 * \sa  reduceSolarApparentAreaCalcs()
 */
inline bool TdfSolutionParameters::isSolarApparentAreaCalcsReduced() const
{
  return TaiIntToBool( TdfSolutionParameters_isSolarApparentAreaCalcsReduced( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::solarAngleChange()
 */
/*!
 * \brief  Returns the angular cutoff for calculating the solar apparent area
 *
 *  The previous time steps solar apparent area is reused if the sun's
 *  position is less than this angular cutoff from the previous position.
 *
 * \return  Returns the angular cutoff, degrees
 *
 * \sa  reduceSolarApparentAreaCalcs(), setSolarAngleChange()
 */
inline float TdfSolutionParameters::solarAngleChange() const
{
  return TdfSolutionParameters_solarAngleChange( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::multiGridResidualMethod()
 */
/*!
 * \brief  Returns the residual method used for the multi grid solver
 *
 *
 * \return  Returns the residual method used for the multi grid solver, which
 *          can be either an absolute residual or a scaled residual.
 *
 * \sa  setMultiGridResidual()
 */
inline TdfSolutionParameters::TdfMultiGridResidualMethod
TdfSolutionParameters::multiGridResidualMethod() const
{
  return static_cast<TdfSolutionParameters::TdfMultiGridResidualMethod>(
    TdfSolutionParameters_multiGridResidualMethod( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::multiGridResidualValue()
 */
/*!
 * \brief  Retrieves the residual from the multi grid solver
 *
 * \return  Returns the residual from the multi grid solver.  This value
 *          depends on the residual method
            - TdfSolutionParameters::AbsoluteResidual  Absolute residual value
            - TdfSolutionParameters::ScaledResidual    Scaled residual value
 *
 * \sa  setMultiGridResidual()
 */
inline double TdfSolutionParameters::multiGridResidualValue() const
{
  return TdfSolutionParameters_multiGridResidualValue( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::multiGridInnerIterations()
 */
/*!
 * \brief  Returns the inner iterations from the multi grid solver
 *
 *
 * \return  Returns the inner iterations from the multi grid solver
 *
 * \sa  setMultiGridInnerIterations()
 */
inline int TdfSolutionParameters::multiGridInnerIterations() const
{
  return TdfSolutionParameters_multiGridInnerIterations( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::multiGridRelaxation()
 */
/*!
 * \brief  Returns the relaxation from the multi grid solver
 *
 *
 * \return  Returns the relaxation from the multi grid solver
 *
 * \sa  setMultiGridRelaxation()
 */
inline double TdfSolutionParameters::multiGridRelaxation() const
{
  return TdfSolutionParameters_multiGridRelaxation( vData );
}

/*---------------------------------------------------------------------
 *  TdfSolutionParameters::multiGridUpdateFrequency()
 */
/*!
 * \brief  Returns the frequency at which the matrix is updated for use by
 *         the multi grid solution.
 *
 * \return  The frequency at which the matrix is updated.
 *
 * \sa setMultiGridUpdateFrequency()
 */
inline TdfSolutionParameters::TdfMatrixUpdateFrequency
TdfSolutionParameters::multiGridUpdateFrequency() const
{
  return static_cast<TdfSolutionParameters::TdfMatrixUpdateFrequency>(
    TdfSolutionParameters_multiGridUpdateFrequency( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::multiGridNodeOrderOptimizationEnabled()
 */
/*!
 * \brief  Queries whether a multi-grid solution will optimize the node order.
 *
 * \return  Returns true if node order optimization is enabled for multi-grid
 *          solutions, false otherwise
 *
 * \sa  enableMultiGridNodeOrderOptimization()
 */
inline bool TdfSolutionParameters::multiGridNodeOrderOptimizationEnabled() const
{
  return TaiIntToBool( TdfSolutionParameters_multiGridNodeOrderOptimizationEnabled( vData ) );
}

/*---------------------------------------------------------------------
 *       TdfSolutionParameters::multiGridMultipleRadiationSweepsEnabled()
 */
/*!
 * \brief Returns the enable state of the feature to defer the radiation
 *        calculation and allows for multiple sweeps at that time.
 *
 * \return   Returns true if multiple radiation sweeps is enabled for
 *           multi-grid solutions, false otherwise.
 *
 * \sa multiGridNumberOfRadiationSweeps()
 */
inline bool TdfSolutionParameters::multiGridMultipleRadiationSweepsEnabled() const
{
  return TaiIntToBool( TdfSolutionParameters_multiGridMultipleRadiationSweepsEnabled( vData ) );
}

/*---------------------------------------------------------------------
 *       TdfSolutionParameters::multiGridNumberOfRadiationSweeps()
 */
/*!
 * \brief If multiple radiation sweeps are enabled, this value controls how
 *        many sweeps are performed.  An increased number of sweeps is
 *        intended to improve convergence in a multi-grid solution with
 *        certain models.
 *
 * \return  The number of sweeps that should be performed.
 *
 * \sa multiGridMultipleRadiationSweepsEnabled()
 */
inline int TdfSolutionParameters::multiGridNumberOfRadiationSweeps() const
{
  return TdfSolutionParameters_multiGridNumberOfRadiationSweeps( vData );
}

/*----------------------------------------------------------------------
 *  TdfSolutionParameters::optimizeVolumeElementAccuracyEnabled()
 */
/*!
 * \brief  Queries whether a thermal simulation containing tetrahedral
 *         elements will be optimized for accuracy.
 *
 * \return  Returns true if volume element accuracy optimization is enabled,
 *          false otherwise
 *
 * \sa  enableOptimizeVolumeElementAccuracy()
 */
inline bool TdfSolutionParameters::optimizeVolumeElementAccuracyEnabled() const
{
  return TaiIntToBool( TdfSolutionParameters_optimizeVolumeElementAccuracyEnabled( vData ) );
}


inline void TdfSolutionParameters::setInternalData( const SolnParamData& param,
                                                    const ResultOutputData& output,
                                                    bool isAbsTime )
{
  TdfSolutionParameters_setInternalData( vData, &param, &output, TaiBoolToInt( isAbsTime ) );
}

inline void TdfSolutionParameters::internalData( SolnParamData& param,
                                                 ResultOutputData& output ) const
{
  TdfSolutionParameters_internalData( vData, &param, &output );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_SOLUTION_PARAM_H */
/** @} */  // end of solvergroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

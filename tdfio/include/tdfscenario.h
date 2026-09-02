/** @addtogroup environmentgroup
 *
 *
 *  @{
 */

/*!
 *  \file  tdfscenario.h
 *  \brief Definition of TdfScenario class.
 *
 *  This file contains the definition of the TdfScenario
 *  class, which is a data class provided for setting/retrieving
 *  model scenario parameters data to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_SCENARIO_H
#  define TAI_TDF_SCENARIO_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfproperty.h"
#  include "tdfscenario-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfScenarioInternal;
class TdfScenarioInternalPrivate;

/*!
 * \class TdfScenario
 * \brief Data class for exporting scenario data with the Tdf library
 *
 *  This data class contains all the information needed for setting
 *  the model's scenario parameters for a thermal model in the Tdf file.
 */
class TdfScenario : public TDF
{
public:
  TdfScenario();
  TdfScenario( const TdfScenario& src );
  ~TdfScenario();
  TdfScenario& operator=( const TdfScenario& src );

  static const int OffState = 0;
  static const int IdleState = 1;
  static const int TacticalIdleState = 2;
  static const int UseVehicleSpeedState = 3;

  TdfStatus setHeading( const TdfProperty& property );
  TdfStatus setSpeed( const TdfProperty& property );
  TdfStatus setVehicleMass( const TdfProperty& property );
  TdfStatus setRollingResistance( const TdfProperty& property );
  TdfStatus setRoadGrade( const TdfProperty& property );
  TdfStatus setEngineState( const TdfProperty& property );
  TdfStatus setVehicleFrontalArea( float area );
  TdfStatus setVehicleDragCoefficient( float drag );

  TdfStatus heading( TdfProperty& property ) const;
  TdfStatus speed( TdfProperty& property ) const;
  TdfStatus vehicleMass( TdfProperty& property ) const;
  TdfStatus rollingResistance( TdfProperty& property ) const;
  TdfStatus roadGrade( TdfProperty& property ) const;
  TdfStatus engineState( TdfProperty& property ) const;
  TdfStatus vehicleFrontalArea( float& area ) const;
  TdfStatus vehicleDragCoefficient( float& drag ) const;

  bool isOtherType() const;
  bool isVehicleType() const;
  bool isVehicleWithEngineType() const;

private:
  friend class TdfIO;

  void setInternalData( const TdfScenarioInternalPrivate& scenario );
  const TdfScenarioInternalPrivate& internalData() const;

private:
  TdfScenarioInternal* vData;
};

/*!
 * \var TdfScenario::OffState
 *
 * When setting an engine state, the OffState parameter is reserved for when
 * the engine is off, the auxillary power is off, and the vehicle is not
 * moving.
 *
 * This parameter is used for when the Engine State is a value or curve.
 */
/*!
 * \var TdfScenario::IdleState
 *
 * When setting an engine state, the IdleState parameter is reserved for when
 * the engine is on, the auxillary power is off, and the vehicle is not moving.
 *
 * This parameter is used for when the Engine State is a value or curve.
 */
/*!
 * \var TdfScenario::TacticalIdleState
 *
 * When setting an engine state, the TacticalIdleState parameter is reserved
 * for when the engine is on, auxillary power is on, and the vehicle is not
 * moving.
 *
 * This parameter is used for when the Engine State is a value or curve.
 */
/*!
 * \var TdfScenario::UseVehicleSpeedState
 *
 * When setting an engine state, the UseVehicleSpeedState parameter is
 * reserved for when the engine is on, auxillary power is on, and the vehicle
 * is moving.  The speed of the vehicle is determined by the
 * TdfScenario::vehicleSpeed() function.
 *
 * This parameter is used for when the Engine State is a value or curve.
 */


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfScenario::TdfScenario
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs an empty class, with no data in it.
 *
 * \sa  TdfScenario(const TdfScenario &), ~TdfScenario()
 */
inline TdfScenario::TdfScenario()
{
  vData = TdfScenario_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfScenario::~TdfScenario
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfScenario(), TdfScenario(const TdfScenario &)
 */
inline TdfScenario::~TdfScenario()
{
  TdfScenario_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfScenario::TdfScenario
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfScenario(), ~TdfScenario(), operator=()
 */
inline TdfScenario::TdfScenario( const TdfScenario& src )
{
  vData = TdfScenario_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfScenario::operator=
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
 * \sa  TdfScenario(const TdfScenario &)
 */
inline TdfScenario& TdfScenario::operator=( const TdfScenario& src )
{
  TdfScenario_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfScenario::setHeading
 */
/*!
 * \brief  Sets the vehicle heading as a value or curve.
 *
 *  The vehicle heading is the compass angle, measured clockwise from
 *  North (+x), that the vehicle is pointing towards.
 *
 * \param property  TdfProperty containing heading angle to store, in degrees.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  heading()
 */
inline TDF::TdfStatus TdfScenario::setHeading( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>( TdfScenario_setHeading( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::setSpeed
 */
/*!
 * \brief  Sets the speed of the vehicle as a value or curve.
 *
 * \param property  TdfProperty containing speed to set, measured in m/s.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  speed()
 */
inline TDF::TdfStatus TdfScenario::setSpeed( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>( TdfScenario_setSpeed( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::setVehicleMass
 */
/*!
 * \brief  Sets the mass of the vehicle.
 *
 *  The vehicle mass is only used along with a transmission.  If a
 *  transmission is not used, this setting is ignored.
 *
 * \param property  TdfProperty containing vehicle mass to set, in kg.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  vehicleMass()
 */
inline TDF::TdfStatus TdfScenario::setVehicleMass( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>( TdfScenario_setVehicleMass( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::setRollingResistance
 */
/*!
 * \brief  Sets the rolling resistance to use for the vehicle.
 *
 *  The vehicle's rolling resistance is only used along with a transmission.
 *  If a transmission is not used, this setting is ignored.
 *
 * \param property  TdfProperty containing rolling resistance to set, unitless.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa rollingResistance()
 */
inline TDF::TdfStatus TdfScenario::setRollingResistance( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>( TdfScenario_setRollingResistance( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::setRoadGrade
 */
/*!
 * \brief  Sets the road grade to use for the vehicle.
 *
 *  The vehicle road grade is only used along with a transmission.  If a
 *  transmission is not used, this setting is ignored.
 *
 * \param property  TdfProperty containing vehicle road grade to set (% grade).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  roadGrade()
 */
inline TDF::TdfStatus TdfScenario::setRoadGrade( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>( TdfScenario_setRoadGrade( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::setEngineState
 */
/*!
 * \brief  Sets the engine state to use for the vehicle.
 *
 *  The engine state is only used along with a transmission.  If a
 *  transmission is not used, this setting is ignored.
 *
 *  For value, curve, and user routine type properties, the states are to be
 *  one of the following values:
 *      TdfScenario::OffState,
 *      TdfScenario::IdleState,
 *      TdfScenario::TacticalIdleState, or
 *      TdfScenario::UseVehicleSpeedState.
 *
 * \param property  TdfProperty containing the engine state to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  engineState()
 */
inline TDF::TdfStatus TdfScenario::setEngineState( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>( TdfScenario_setEngineState( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::setVehicleFrontalArea
 */
/*!
 * \brief  Sets the frontal cross sectional area of the vehicle.
 *
 *  The frontal area is used to model air flow resistance with the
 *  transmission model.
 *
 *
 * \if CppDoc
 *   \param area  Vehicle frontal area, m<sup>2</sup>.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \param area  Vehicle frontal area, m^2.
 *
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  vehicleFrontalArea(), setVehicleDragCoefficient()
 */
inline TDF::TdfStatus TdfScenario::setVehicleFrontalArea( float area )
{
  return static_cast<TDF::TdfStatus>( TdfScenario_setVehicleFrontalArea( vData, area ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::setVehicleDragCoefficient
 */
/*!
 * \brief  Sets the vehicle air flow drag coefficient.
 *
 *  The drag coefficient is the vehicle drag that must be overcome by the
 *  vehicle's powertrain.  This parameter is only used along with a
 *  transmission.  If a transmission is not used, this setting is ignored.
 *
 * \param drag  Drag coefficient, [0.0 - 1.0].
 *
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  vehicleDragCoefficient(), setVehicleFrontalArea()
 */
inline TDF::TdfStatus TdfScenario::setVehicleDragCoefficient( float drag )
{
  return static_cast<TDF::TdfStatus>( TdfScenario_setVehicleDragCoefficient( vData, drag ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::heading
 */
/*!
 * \brief  Retrieves the vehicle heading value.
 *
 *  This function retrieves the heading of the vehicle, if the heading
 *  has been set to be a constant value.  If the heading is a curve,
 *  this function will fail.
 *
 * \if CppDoc
 *   \param property   Return value.  The heading angle of the vehicle,
 *                     in degrees, measured clockwise from North (+x).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the heading angle of the vehicle, in degrees, measured
 *            clockwise from North (+x).
 *
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  setHeading()
 */
inline TDF::TdfStatus TdfScenario::heading( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfScenario_heading( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::speed
 */
/*!
 * \brief  Retrieves the vehicle speed value.
 *
 *  This function retrieves the speed of the vehicle, if the speed
 *  has been set to be a constant value.  If the speed is a curve,
 *  this function will fail.
 *
 * \if CppDoc
 *   \param property  Return value.  The ground speed of the vehicle, in m/s.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the ground speed of the vehicle, in m/s.
 *
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  setSpeed()
 */
inline TDF::TdfStatus TdfScenario::speed( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfScenario_speed( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::vehicleMass
 */
/*!
 * \brief  Retrieves the vehicle mass that was specified.
 *
 * \if CppDoc
 *   \param property  Return value.  Mass of the vehicle, in kg.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the mass of the vehicle, in kg.
 *
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  setVehicleMass()
 */
inline TDF::TdfStatus TdfScenario::vehicleMass( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfScenario_vehicleMass( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::rollingResistance
 */
/*!
 * \brief  Retrieves the rolling resistance that was specified.
 *
 * \if CppDoc
 *   \param property  Return value.  Rolling resistance of the vehicle, unitless.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the rolling resistance of the vehicle, unitless.
 *
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  setRollingResistance()
 */
inline TDF::TdfStatus TdfScenario::rollingResistance( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfScenario_rollingResistance( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::roadGrade
 */
/*!
 * \brief  Retrieves the road grade that was specified.
 *
 * \if CppDoc
 *   \param property  Return value.  Road grade of the vehicle (% grade).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the road grade of the vehicle (% grade).
 *
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  setRoadGrade()
 */
inline TDF::TdfStatus TdfScenario::roadGrade( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfScenario_roadGrade( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::engineState
 */
/*!
 * \brief  Retrieves the engine state that was specified.
 *
 *  For value, curve, and user routine type properties, the states will be
 *  one of the following values:
 *      TdfScenario::OffState,
 *      TdfScenario::IdleState,
 *      TdfScenario::TacticalIdleState, or
 *      TdfScenario::UseVehicleSpeedState.
 *
 * \if CppDoc
 *   \param property  Return value.  Engine state of the vehicle.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the engine state of the vehicle.
 *
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  setEngineState()
 */
inline TDF::TdfStatus TdfScenario::engineState( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfScenario_engineState( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::vehicleFrontalArea
 */
/*!
 * \brief  Retrieves the frontal cross section area of the vehicle.
 *
 * \if CppDoc
 *   \param area  Return value.  Cross sectional area, m<sup>2</sup>.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the cross sectional area, m^2.
 *
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  setVehicleFrontalArea(), vehicleDragCoefficient()
 */
inline TDF::TdfStatus TdfScenario::vehicleFrontalArea( float& area ) const
{
  return static_cast<TDF::TdfStatus>( TdfScenario_vehicleFrontalArea( vData, &area ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::vehicleDragCoefficient
 */
/*!
 * \brief  Retrieves the vehicle drag coefficient.
 *
 * \if CppDoc
 *   \param drag  Return value.  Drag coefficient, [0.0 - 1.0].
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the ground speed of the vehicle, in m/s.
 *
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  setVehicleDragCoefficient(), vehicleFrontalArea()
 */
inline TDF::TdfStatus TdfScenario::vehicleDragCoefficient( float& drag ) const
{
  return static_cast<TDF::TdfStatus>( TdfScenario_vehicleDragCoefficient( vData, &drag ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::isOtherType
 */
/*!
 * \brief  Returns true if the scenario type is "Other"
 *
 * \return  Returns true if the scenario type is "Other"; false otherwise.
 *
 * \if PyDoc
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  isVehicleType(), isVehicleWithEngineType()
 */
inline bool TdfScenario::isOtherType() const
{
  return TaiIntToBool( TdfScenario_isOtherType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::isVehicleType
 */
/*!
 * \brief  Returns true if the scenario type is "Vehicle"
 *
 * \return  Returns true if the scenario type is "Vehicle"; false otherwise.
 *
 * \if PyDoc
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  isOtherType(), isVehicleWithEngineType()
 */
inline bool TdfScenario::isVehicleType() const
{
  return TaiIntToBool( TdfScenario_isVehicleType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfScenario::isVehicleWithEngineType
 */
/*!
 * \brief  Returns true if the scenario type is "VehicleWithEngine".
 *
 * \return  Returns true if the scenario type is "VehicleWithEngine";
 *          false otherwise.
 *
 * \if PyDoc
 *   \throw  Exception Exception raised on failure
 * \endif
 *
 * \sa  isOtherType(), isVehicle()
 */
inline bool TdfScenario::isVehicleWithEngineType() const
{
  return TaiIntToBool( TdfScenario_isVehicleWithEngineType( vData ) );
}

inline void TdfScenario::setInternalData( const TdfScenarioInternalPrivate& scenario )
{
  TdfScenario_setInternalData( vData, &scenario );
}

inline const TdfScenarioInternalPrivate& TdfScenario::internalData() const
{
  return *TdfScenario_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_SCENARIO_H */
/** @} */  // end of environmentgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

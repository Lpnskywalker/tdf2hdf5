/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfenginepart.h
 *  \brief Definition of TdfEnginePart class.
 *
 *  This file contains the definition of the TdfEnginePart class,
 *  which is a class provided for specifying the part properties for
 *  an engine type part.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2003  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ENGINE_PART_H
#  define TAI_TDF_ENGINE_PART_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfproperty.h"

#  include "tdfenginepart-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/


/*!
 * \class TdfEnginePart
 * \brief Data class for specifying engine part properties
 *
 *  Engine type parts require additional properties that are not available
 *  in the standard TdfPart class.  The engine specific properties for
 *  engine type parts are specified using this data class.
 *
 * \sa TdfPart
 */
class TdfEnginePart : public TDF
{
public:
  TdfEnginePart();
  ~TdfEnginePart();
  TdfEnginePart( const TdfEnginePart& src );
  TdfEnginePart& operator=( const TdfEnginePart& src );

  friend bool operator==( const TdfEnginePart& lhs, const TdfEnginePart& rhs );
  friend bool operator!=( const TdfEnginePart& lhs, const TdfEnginePart& rhs );

  enum TdfFlowRateType { AutoCalculate, MassFlow, DeltaTFan };

  TdfStatus setEngine( int engineID );
  TdfStatus setInletFluidPart( int partID, TdfSubPart subPart = NoSubPart );
  TdfStatus setInletFluidPressure( float pressure );

  TdfStatus setExhaustInitialTemperature( float temp );
  TdfStatus setExhaustImposedHeat( const TdfProperty& property );

  TdfStatus setCoolingAirFluidMaterial( int materialID, TdfDataLocation dataLoc = UserDefined );
  TdfStatus setCoolingAirInitialTemperature( float temp );
  TdfStatus setCoolingAirEffectiveness( float effective );
  TdfStatus setCoolingAirUpstreamPart( int partID, TdfSubPart subPart = NoSubPart );
  TdfStatus setCoolingAirFlowRate( TdfFlowRateType flowType, float flowRate );

  TdfStatus setTransmissionUsed( bool useTransmission );
  TdfStatus setTransmission( int transmissionID );
  TdfStatus setEngineSpeed( const TdfProperty& property );
  TdfStatus setEnginePower( const TdfProperty& property );

  TdfStatus engine( int& engineID ) const;
  TdfStatus inletFluidPart( int& partID, TdfSubPart& subPart ) const;
  TdfStatus inletFluidPressure( float& pressure ) const;

  TdfStatus exhaustInitialTemperature( float& temp ) const;
  TdfStatus exhaustImposedHeat( TdfProperty& property ) const;

  TdfStatus coolingAirFluidMaterial( int& materialID, TdfDataLocation& dataLoc ) const;
  TdfStatus coolingAirInitialTemperature( float& temp ) const;
  TdfStatus coolingAirEffectiveness( float& effective ) const;
  TdfStatus coolingAirUpstreamPart( int& partID, TdfSubPart& subPart ) const;
  TdfStatus coolingAirFlowRate( TdfFlowRateType& flowType, float& flowRate ) const;

  bool transmissionUsed() const;
  TdfStatus transmission( int& transmissionID ) const;
  TdfStatus engineSpeed( TdfProperty& property ) const;
  TdfStatus enginePower( TdfProperty& property ) const;

  // Deprecated functions
  TdfStatus setExhaustImposedHeat( float heatRate );
  TdfStatus setExhaustImposedHeat( int heatCurveID );
  bool exhaustImposedHeatCurveUsed() const;
  TdfStatus exhaustImposedHeatValue( float& heat ) const;
  TdfStatus exhaustImposedHeatCurve( int& heatCurveID ) const;
  // End deprecated functions

private:
  TdfEnginePartInternal* vData;

  friend class TdfIO;
  friend class TdfPart;
  friend class TdfTest;

  void setInternalData( const EnginePartData& enginePart );
  const EnginePartData& internalData() const;
};

/*!
 * \enum TdfEnginePart::TdfFlowRateType
 *
 *  Enumerated type that indicates the type of cooling air is specified
 *  for the engine part.
 */
/*!
 * \var TdfEnginePart::TdfFlowRateType  TdfEnginePart::AutoCalculate
 *
 *  The cooling air flow rate is computed, determining what would be
 *  needed to keep the engine at it's thermostatic temperature.
 */
/*!
 * \var TdfEnginePart::TdfFlowRateType  TdfEnginePart::MassFlow
 *
 *  The cooling air flow rate is specified as a mass flow rate, kg/s
 */
/*!
 * \var TdfEnginePart::TdfFlowRateType  TdfEnginePart::DeltaTFan
 *
 *  The cooling air flow rate is computed, using a fan model.  The
 *  specified value is the temperature difference across a fan.
 */


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfEnginePart::TdfEnginePart
 */
/*!
 * \brief  Default constructor
 *
 *  Creates a TdfEnginePart with the following default settings:
 *  <table>
 *   <tr><td> Engine                     </td><td> 1                 </td></tr>
 *   <tr><td> Inlet fluid part           </td><td> TDF::AmbientAirID </td></tr>
 *   <tr><td> Inlet fluid pressure       </td><td> 101300.0 Pa       </td></tr>
 *   <tr><td> Exhaust initial temp       </td><td> 293.15 K          </td></tr>
 *   <tr><td> Exhaust imposed heat       </td><td> 0.0 W             </td></tr>
 *   <tr><td> Cooling air fluid material </td><td> TDF::AirMaterial  </td></tr>
 *   <tr><td> Cooling air initial temp   </td><td> 293.15 K          </td></tr>
 *   <tr><td> Cooling air effectiveness  </td><td> 0.75              </td></tr>
 *   <tr><td> Cooling air upstream part  </td><td> TDF::AmbientAirID </td></tr>
 *   <tr><td> Cooling air flow rate      </td>
 *       <td> TdfEnginePart::AutoCalculate </td></tr>
 *   <tr><td> Transmission used          </td><td> true              </td></tr>
 *   <tr><td> Transmission               </td><td> 1                 </td></tr>
 *   <tr><td> Vehicle mass               </td><td> 1000.0 kg         </td></tr>
 *   <tr><td> Rolling resistance         </td><td> 0.015             </td></tr>
 *   <tr><td> Road grade                 </td><td> 0.0 %             </td></tr>
 *   <tr><td> Vehicle frontal area       </td><td> 2.0 m<sup>2</sup> </td></tr>
 *   <tr><td> Vehicle drag coefficient   </td><td> 0.3               </td></tr>
 *  </table>
 *
 * \sa  ~TdfEnginePart(), TdfEnginePart(const TdfEnginePart &)
 */
inline TdfEnginePart::TdfEnginePart()
{
  vData = TdfEnginePart_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::~TdfEnginePart
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfEnginePart(), TdfEnginePart(const TdfEnginePart &)
 */
inline TdfEnginePart::~TdfEnginePart()
{
  TdfEnginePart_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::TdfEnginePart
 */
/*!
 * \brief  Copy constructor
 *
 * \param src  Instance of class to copy from
 *
 * \sa  TdfEnginePart(), ~TdfEnginePart(), operator=()
 */
inline TdfEnginePart::TdfEnginePart( const TdfEnginePart& src )
{
  vData = TdfEnginePart_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  Instance of class to copy from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfEnginePart(const TdfEnginePart &)
 */
inline TdfEnginePart& TdfEnginePart::operator=( const TdfEnginePart& src )
{
  TdfEnginePart_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfEnginePart
 * \brief   Equality operator
 *
 *  Compares the two instances of the class to see if they are identical
 *
 * \param lhs  Instance on left hand side of the operator
 * \param rhs  Instance on right hand side of the operator
 *
 * \return  Returns true if the instances are identical, false otherwise
 *
 * \sa  operator!=()
 */
inline bool operator==( const TdfEnginePart& lhs, const TdfEnginePart& rhs )
{
  return TaiIntToBool( TdfEnginePart_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfEnginePart
 * \brief   Inequality operator
 *
 *  Compares the two instances of the class to see if they are different
 *
 * \param lhs  Instance on left hand side of the operator
 * \param rhs  Instance on right hand side of the operator
 *
 * \return  Returns true if the instances are different, false if they
 *          are identical.
 *
 * \sa  operator==()
 */
inline bool operator!=( const TdfEnginePart& lhs, const TdfEnginePart& rhs )
{
  return TaiIntToBool( TdfEnginePart_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setEngine
 */
/*!
 * \brief  Sets the ID of the engine to use with the part
 *
 *  The ID that is specified is for the engine specification stored in
 *  the TdfIO object as a TdfDieselEngine.
 *
 * \param engineID  Id of the engine to use with the part.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa engine()
 * \sa TdfIO::engine(), TdfIO::engineID(), TdfIO::validEngineID()
 */
inline TDF::TdfStatus TdfEnginePart::setEngine( int engineID )
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_setEngine( vData, engineID ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setInletFluidPart
 */
/*!
 * \brief  Sets the engine inlet fluid part
 *
 *  The inlet fluid part is the fluid part that acts as the engine inlet
 *  fluid.  The fluid properties and temperatures for the engine intake
 *  are retrieved from this part.
 *
 * \param partID   Id of the inlet fluid part.
 * \param subPart  Subpart specification.  If the specified part is a
 *                 part like an engine part, where the part contains more
 *                 than one fluid, this specification indicates which of
 *                 the fluids to use.  For standard fluid type parts, the
 *                 default parameter can be used.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  inletFluidPart(), setInletFluidPressure()
 */
inline TDF::TdfStatus TdfEnginePart::setInletFluidPart( int partID, TdfSubPart subPart )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnginePart_setInletFluidPart( vData, partID, static_cast<TDF::TdfSubPart>( subPart ) ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setInletFluidPressure
 */
/*!
 * \brief  Sets the fluid pressure at the engine inlet
 *
 * \param pressure  Engine inlet fluid pressure, Pa
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  inletFluidPressure(), setInletFluidPart()
 */
inline TDF::TdfStatus TdfEnginePart::setInletFluidPressure( float pressure )
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_setInletFluidPressure( vData, pressure ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setExhaustInitialTemperature
 */
/*!
 * \brief  Sets the initial temperature of the engine exhaust
 *
 * \param temp  Initial temperature, Kelvin
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  exhaustInitialTemperature(), setExhaustImposedHeat()
 */
inline TDF::TdfStatus TdfEnginePart::setExhaustInitialTemperature( float temp )
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_setExhaustInitialTemperature( vData, temp ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setExhaustImposedHeat
 */
/*!
 * \brief  Sets additional heat rate to impose on the engine exhaust
 *
 *  This setting allows the user to add heat to the engine exhaust, heat
 *  which otherwise would not be modeled by the existing engine model.
 *
 * \param property  Imposed heat for the engine exhaust, Watts
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  exhaustImposedHeat()
 */
inline TDF::TdfStatus TdfEnginePart::setExhaustImposedHeat( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnginePart_setExhaustImposedHeat( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setCoolingAirFluidMaterial
 */
/*!
 * \brief   Sets the fluid material used for convective cooling
 *
 *  The typical engine has air flowing through the radiator and around the
 *  engine while it is running, removing heat from the liquid engine coolant.
 *  This fluid material setting allows the use of a fluid other than air.
 *
 * \param materialID   Id of the fluid material to use
 * \param dataLoc      Location where the fluid material is stored, one of
 *                     TDF::BuiltIn or TDF::UserDefined.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  coolingAirFluidMaterial(), setCoolingAirInitialTemperature()
 * \sa  setCoolingAirUpstreamPart(), setCoolingAirEffectiveness()
 * \sa  setCoolingAirFlowRate()
 */
inline TDF::TdfStatus TdfEnginePart::setCoolingAirFluidMaterial( int materialID,
                                                                 TdfDataLocation dataLoc )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnginePart_setCoolingAirFluidMaterial( vData,
                                              materialID,
                                              static_cast<TDF::TdfDataLocation>( dataLoc ) ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setCoolingAirInitialTemperature
 */
/*!
 * \brief  Sets the initial temperature of the fluid cooling the engine
 *
 *  The cooling air fluid is the fluid that removes heat from the engine
 *  coolant.  In a typical application, this is the ambient air.
 *
 * \param temp  Initial temperature, Kelvin
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  coolingAirInitialTemperature(), setCoolingAirFluidMaterial()
 * \sa  setCoolingAirUpstreamPart(), setCoolingAirEffectiveness()
 * \sa  setCoolingAirFlowRate()
 */
inline TDF::TdfStatus TdfEnginePart::setCoolingAirInitialTemperature( float temp )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnginePart_setCoolingAirInitialTemperature( vData, temp ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setCoolingAirEffectiveness
 */
/*!
 * \brief  Sets the effectiveness of the engine cooling air fluid
 *
 *  The effectiveness is a fractional value indicating how much of the
 *  heat produced by the engine is transfered to the cooling air.
 *
 * \param effective  Cooling air effectiveness, [0.0 - 1.0]
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  coolingAirEffectiveness(), setCoolingAirFluidMaterial()
 * \sa  setCoolingAirInitialTemperature(), setCoolingAirUpstreamPart()
 * \sa  setCoolingAirFlowRate()
 */
inline TDF::TdfStatus TdfEnginePart::setCoolingAirEffectiveness( float effective )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnginePart_setCoolingAirEffectiveness( vData, effective ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setCoolingAirUpstreamPart
 */
/*!
 * \brief  Sets the upstream fluid part for the engine cooling air fluid
 *
 * \param partID     Id of the upstream fluid part.
 * \param subPart    The portion of the specified part that indicates
 *                   the fluid used for the upstream part.  This
 *                   parameter defaults to TDF::NoSubPart, which is
 *                   the required setting for any part type that does
 *                   not include multiple fluids.  For a part like the
 *                   TdfPart::Engine type part, which includes multiple
 *                   fluids, this parameter needs to indicate which
 *                   fluid in the part is the upstream fluid for the
 *                   cooling air.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  coolingAirUpstreamPart(), setCoolingAirFluidMaterial()
 * \sa  setCoolingAirInitialTemperature(), setCoolingAirEffectiveness()
 * \sa  setCoolingAirFlowRate()
 */
inline TDF::TdfStatus TdfEnginePart::setCoolingAirUpstreamPart( int partID, TdfSubPart subPart )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnginePart_setCoolingAirUpstreamPart( vData,
                                             partID,
                                             static_cast<TDF::TdfSubPart>( subPart ) ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setCoolingAirFlowRate
 */
/*!
 * \brief  Sets the flow rate to use for the engine cooling air fluid
 *
 * \param flowType  Type of flow rate
 * \param flowRate  Flow rate setting.  Ignored if the flow rate type is
 *                  set to TdfEnginePart::AutoCalculate.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  coolingAirFlowRate(), setCoolingAirFluidMaterial()
 * \sa  setCoolingAirInitialTemperature(), setCoolingAirEffectiveness()
 * \sa  setCoolingAirUpstreamPart()
 */
inline TDF::TdfStatus TdfEnginePart::setCoolingAirFlowRate( TdfFlowRateType flowType,
                                                            float flowRate )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnginePart_setCoolingAirFlowRate( vData,
                                         static_cast<TdfEnginePart::TdfFlowRateType>( flowType ),
                                         flowRate ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setTransmissionUsed
 */
/*!
 * \brief  Sets flag indicating whether a transmission is used to model
 *         engine speed and power output.
 *
 * \param useTransmission  Flag indicating whether transmission is used
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  tranmissionUsed()
 */
inline TDF::TdfStatus TdfEnginePart::setTransmissionUsed( bool useTransmission )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnginePart_setTransmissionUsed( vData, TaiBoolToInt( useTransmission ) ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setTransmission
 */
/*!
 * \brief  Sets the ID of the transmission to use for the engine model
 *
 * \param transmissionID  ID of transmission to use
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  transmissionUsed(), transmission()
 * \sa  TdfIO::numberOfTransmissions(), TdfIO::transmissionID()
 */
inline TDF::TdfStatus TdfEnginePart::setTransmission( int transmissionID )
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_setTransmission( vData, transmissionID ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setEngineSpeed
 */
/*!
 * \brief  Sets the speed of the engine
 *
 *  This value is only used for 'Engine' type parts when the part has
 *  'use transmission model' disabled.
 *
 * \param property  Speed to set, measured in RPM
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  engineSpeed(), setEnginePower()
 */
inline TDF::TdfStatus TdfEnginePart::setEngineSpeed( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_setEngineSpeed( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setEnginePower
 */
/*!
 * \brief  Sets the power of the engine
 *
 *  This value is only used for 'Engine' type parts when the part has
 *  'use transmission model' disabled.
 *
 * \param property  Power to set, measured in Watts
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  enginePower(), setEngineSpeed()
 */
inline TDF::TdfStatus TdfEnginePart::setEnginePower( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_setEnginePower( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::engine
 */
/*!
 * \brief  Retrieves the ID of the engine used by the part
 *
 * \param engineID  Return value.  ID of the engine
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setEngine()
 * \sa  TdfIO::engineID(), TDFIO::validEngineID()
 */
inline TDF::TdfStatus TdfEnginePart::engine( int& engineID ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_engine( vData, &engineID ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::inletFluidPart
 */
/*!
 * \brief  Retrieves the inlet fluid part setting
 *
 *  Retrieves the fluid part that acts as the engine intake fluid.
 *
 * \param partID   Return value.  Id of the inlet fluid part
 * \param subPart  Return value.  Subpart specification.  If the inlet
 *                 fluid part is a part that contains multiple fluids,
 *                 such as the TdfPart::Engine type part, this parameter
 *                 indicates which fluid in the part is being used.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setInletFluidPart(), inletFluidPressure()
 */
inline TDF::TdfStatus TdfEnginePart::inletFluidPart( int& partID, TdfSubPart& subPart ) const
{
  int subPart_ = static_cast<int>( TDF::NoSubPart );
  int status = TdfEnginePart_inletFluidPart( vData, &partID, &subPart_ );
  subPart = static_cast<TDF::TdfSubPart>( subPart_ );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::inletFluidPressure
 */
/*!
 * \brief  Retrieves the inlet fluid part pressure
 *
 * \param pressure  Return value.  Inlet fluid pressure, Pa
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setInletFluidPressure(), inletFluidPart()
 */
inline TDF::TdfStatus TdfEnginePart::inletFluidPressure( float& pressure ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_inletFluidPressure( vData, &pressure ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::exhaustInitialTemperature
 */
/*!
 * \brief  Retrieves the initial temperature of the exhaust fluid
 *
 * \param temp  Return value.  Exhaust initial temperature, Kelvin
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setExhaustInitialTemperature(), exhaustImposedHeatCurveUsed()
 * \sa  exhaustImposedHeatValue(), exhaustImposedHeatCurve()
 */
inline TDF::TdfStatus TdfEnginePart::exhaustInitialTemperature( float& temp ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_exhaustInitialTemperature( vData, &temp ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::exhaustImposedHeat
 */
/*!
 * \brief  Retrieves the exhaust imposed heat as a value
 *
 *  This function will fail if the imposed heat is not specified as a value.
 *
 * \param property  Return value.  Exhaust imposed heat, Watts
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setExhaustImposedHeatCurveUsed()
 */
inline TDF::TdfStatus TdfEnginePart::exhaustImposedHeat( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_exhaustImposedHeat( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::coolingAirFluidMaterial
 */
/*!
 * \brief  Retrieves the material used for the cooling air fluid
 *
 * \param materialID  Return value.  Id of the fluid material
 * \param dataLoc     Return value.  Location of the fluid material
 *                    specification.  There are some materials that are
 *                    available as TDF::BuiltIn, others must be specified
 *                    by the user.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setCoolingAirFluidMaterial(), coolingAirInitialTemperature()
 * \sa  coolingAirUpstreamPart(), coolingAirEffectiveness()
 * \sa  coolingAirFlowRate()
 */
inline TDF::TdfStatus TdfEnginePart::coolingAirFluidMaterial( int& materialID,
                                                              TdfDataLocation& dataLoc ) const
{
  int dataLoc_ = static_cast<int>( TDF::BuiltIn );
  int status = TdfEnginePart_coolingAirFluidMaterial( vData, &materialID, &dataLoc_ );
  dataLoc = static_cast<TDF::TdfDataLocation>( dataLoc_ );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::coolingAirInitialTemperature
 */
/*!
 * \brief  Retrieves the initial temperature of the cooling air fluid
 *
 * \param temp  Return value.  Initial temperature of cooling air, Kelvin
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setCoolingAirInitialTemperature(), coolingAirFluidMaterial()
 * \sa  coolingAirUpstreamPart(), coolingAirEffectiveness()
 * \sa  coolingAirFlowRate()
 */
inline TDF::TdfStatus TdfEnginePart::coolingAirInitialTemperature( float& temp ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_coolingAirInitialTemperature( vData, &temp ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::coolingAirEffectiveness
 */
/*!
 * \brief  Retrieves the cooling air fluid effectiveness
 *
 * \param effective  Return value.  Effectiveness of the cooling air,
 *                   [0.0 - 1.0]
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setCoolingAirEffectiveness()
 * \sa  coolingAirFluidMaterial(), coolingAirInitialTemperature()
 * \sa  coolingAirUpstreamPart(), coolingAirFlowRate()
 */
inline TDF::TdfStatus TdfEnginePart::coolingAirEffectiveness( float& effective ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_coolingAirEffectiveness( vData, &effective ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::coolingAirUpstreamPart
 */
/*!
 * \brief  Retrieves the upstream part for the cooling air fluid
 *
 * \param partID   Return value.  Id of the cooling air upstream part
 * \param subPart  Return value.  Subpart specification.  If the upstream
 *                 part is a part that contains multiple fluids, such as
 *                 the TdfPart::Engine type part, this parameter
 *                 indicates which fluid in the part is being used.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setCoolingAirUpstreamPart()
 * \sa  coolingAirFluidMaterial(), coolingAirInitialTemperature()
 * \sa  coolingAirEffectiveness(), coolingAirFlowRate()
 */
inline TDF::TdfStatus TdfEnginePart::coolingAirUpstreamPart( int& partID,
                                                             TdfSubPart& subPart ) const
{
  int subPart_ = static_cast<TDF::TdfSubPart>( TDF::NoSubPart );
  TDF::TdfStatus status = static_cast<TDF::TdfStatus>(
    TdfEnginePart_coolingAirUpstreamPart( vData, &partID, &subPart_ ) );
  subPart = static_cast<TDF::TdfSubPart>( subPart_ );
  return status;
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::coolingAirFlowRate
 */
/*!
 * \brief  Retrieves the cooling air fluid flow rate
 *
 * \param flowType  Return value.  The type of flow rate.  This indicates
 *                  how the flow rate is specified, and indicates which
 *                  units are used.
 * \param flowRate  Return value.  Flow rate value.  If the flowType is
 *                  set to TDF::AutoCalculate, this parameter is not used.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setCoolingAirFlowRate()
 * \sa  coolingAirFluidMaterial(), coolingAirInitialTemperature()
 * \sa  coolingAirEffectiveness(), coolingAirUpstreamPart()
 */
inline TDF::TdfStatus TdfEnginePart::coolingAirFlowRate( TdfFlowRateType& flowType,
                                                         float& flowRate ) const
{
  int flowType_ = static_cast<TdfEnginePart::TdfFlowRateType>( TdfEnginePart::AutoCalculate );
  TDF::TdfStatus status = static_cast<TDF::TdfStatus>(
    TdfEnginePart_coolingAirFlowRate( vData, &flowType_, &flowRate ) );
  flowType = static_cast<TdfEnginePart::TdfFlowRateType>( flowType_ );
  return status;
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::transmissionUsed
 */
/*!
 * \brief  Retrieves the flag indicating whether a transmission is used
 *
 * \return  Returns true if a transmission model is used, false otherwise
 *
 * \sa  setTransmissionUsed(), transmission()
 */
inline bool TdfEnginePart::transmissionUsed() const
{
  return TaiIntToBool( TdfEnginePart_transmissionUsed( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::transmission
 */
/*!
 * \brief  Retrieves the Id of the transmission used by the engine model
 *
 * \param transmissionID  Return value.  Id of the transmission
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setTransmission(), transmissionUsed()
 * \sa  TdfIO::numerOfTransmissions(), TdfIO::transmissionID()
 */
inline TDF::TdfStatus TdfEnginePart::transmission( int& transmissionID ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_transmission( vData, &transmissionID ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::engineSpeed
 */
/*!
 * \brief  Retrieves the engine speed
 *
 *  This function retrieves the engine speed.
 *
 * \param property  Return value.  The engine speed of the vehicle, in RPM
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  enginePower(), setEngineSpeed()
 */
inline TDF::TdfStatus TdfEnginePart::engineSpeed( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_engineSpeed( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::enginePower
 */
/*!
 * \brief  Retrieves the engine power
 *
 *  This function retrieves the engine power.
 *
 * \param property  Return value.  The engine power of the vehicle, in Watts
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  enginePower(), setEngineSpeed()
 */
inline TDF::TdfStatus TdfEnginePart::enginePower( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_enginePower( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setExhaustImposedHeat
 */
/*!
 * \deprecated  This function has been replaced by
 *              setExhaustImposedHeat(TdfProperty)
 *
 * \brief  Sets additional heat rate to impose on the engine exhaust
 *
 *  This setting allows the user to add heat to the engine exhaust, heat
 *  which otherwise would not be modeled by the existing engine model.
 *
 * \param heatRate  Imposed heat for the engine exhaust, Watts
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setExhaustImposedHeat(int), exhaustImposedHeatCurveUsed()
 * \sa  exhaustImposedHeatValue(), exhaustImposedHeatCurve()
 */
inline TDF::TdfStatus TdfEnginePart::setExhaustImposedHeat( float heatRate )
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_setExhaustImposedHeat1( vData, heatRate ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::setExhaustImposedHeat
 */
/*!
 * \deprecated  This function has been replaced by
 *              setExhaustImposedHeat(TdfProperty)
 *
 * \brief  Sets additional heat rate to impose on the engine exhaust as a
 *         time varying curve
 *
 *  This setting allows the user to add heat to the engine exhaust, heat
 *  which otherwise would not be modeled by the existing engine model.
 *
 * \param heatCurveID  Id of the heat vs time curve to impose on the
 *                     engine exhaust
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setExhaustImposedHeat(float), exhaustImposedHeatCurveUsed()
 * \sa  exhaustImposedHeatValue(), exhaustImposedHeatCurve()
 */
inline TDF::TdfStatus TdfEnginePart::setExhaustImposedHeat( int heatCurveID )
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_setExhaustImposedHeat2( vData, heatCurveID ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::exhaustImposedHeatCurveUsed
 */
/*!
 * \deprecated  This function has been replaced by
 *              exhaustImposedHeat(TdfProperty)
 *
 * \brief  Checks to see whether a curve is used to specify the imposed
 *         heat on the exhaust fluid.
 *
 * \return  Returns true if the exhaust imposed heat is specified as a curve,
 *          false otherwise
 *
 * \sa  exhaustImposedHeatValue(), exhaustImposedHeatCurve()
 * \sa  setExhaustImposedHeat()
 */
inline bool TdfEnginePart::exhaustImposedHeatCurveUsed() const
{
  return TaiIntToBool( TdfEnginePart_exhaustImposedHeatCurveUsed( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::exhaustImposedHeatValue
 */
/*!
 * \deprecated  This function has been replaced by
 *              exhaustImposedHeat(TdfProperty)
 *
 * \brief  Retrieves the exhaust imposed heat as a value
 *
 *  This function will fail if the imposed heat is not specified as a value.
 *
 * \param heat  Return value.  Exhaust imposed heat value, Watts
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  exhaustImposedHeatCurveUsed(), setExhaustImposedHeat(float)
 */
inline TDF::TdfStatus TdfEnginePart::exhaustImposedHeatValue( float& heat ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnginePart_exhaustImposedHeatValue( vData, &heat ) );
}

/*----------------------------------------------------------------------
 *  TdfEnginePart::exhaustImposedHeatCurve
 */
/*!
 * \deprecated  This function has been replaced by
 *              exhaustImposedHeat(TdfProperty)
 *
 * \brief  Retrieves the exhaust imposed heat as a curve Id
 *
 *  This function will fail if the imposed heat is not specified as a curve.
 *
 * \param heatCurveID  Return value.  Id of the heat curve imposed on the
 *                     exhaust fluid.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  exhaustImposedHeatCurveUsed(), setExhaustImposedHeat(int)
 */
inline TDF::TdfStatus TdfEnginePart::exhaustImposedHeatCurve( int& heatCurveID ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfEnginePart_exhaustImposedHeatCurve( vData, &heatCurveID ) );
}

inline void TdfEnginePart::setInternalData( const EnginePartData& enginePart )
{
  TdfEnginePart_setInternalData( vData, &enginePart );
}

inline const EnginePartData& TdfEnginePart::internalData() const
{
  return *TdfEnginePart_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_ENGINE_PART_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

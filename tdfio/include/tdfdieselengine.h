/** @addtogroup referencegroup Reference Data Functions
 *
 *  The Reference functions include classes to specify:
 *   - engine properties
 *   - transmission
 *   - paint data
 *   - user routines
 *   - material properties
 *
 *  @{
 */

/*!
 *  \file  tdfdieselengine.h
 *  \brief Definition of TdfDieselEngine class.
 *
 *  This file contains the definition of the TdfDieselEngine class,
 *  which is a data class used to specify engine properties.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2003  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_DIESEL_ENGINE_H
#  define TAI_TDF_DIESEL_ENGINE_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfdieselengine-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class EngineDef;
class TdfDieselEngineInternal;

/*!
 * \enum TdfDieselEngine::TdfSpecType
 *
 *  The engine type permits different levels of engine specification,
 *  depending upon the known parameters.
 */
/*!
 * \var TdfDieselEngine::TdfSpecType  TdfDieselEngine::MinimumSpec
 *
 *  The minimum level of specification.  The minimum required information
 *  includes the engine name, mass, rated power, rated speed, and
 *  thermostatic temperature.  All other information will be modeled.
 */
/*!
 * \var TdfDieselEngine::TdfSpecType  TdfDieselEngine::EngineSize
 *
 *  This specification level requires the same information as the
 *  TdfDieselEngine::MinimumSpec specification plus the bore, stroke, and
 *  number of cylinders.  All other information will be modeled.
 */
/*!
 * \var TdfDieselEngine::TdfSpecType  TdfDieselEngine::SizeAndCompression
 *
 *  This specification level requires the same information as the
 *  TdfDieselEngine::EngineSize specification plus the compression ratio.
 *  All other information will be modeled.
 */
/*!
 * \var TdfDieselEngine::TdfSpecType  TdfDieselEngine::MaximumSpec
 *
 *  This specification level requires the same information as the
 *  TdfDieselEngine::SizeAndCompression specification plus the
 *  flag indicating whether a turbo charger is present.
 */

/*!
 * \class TdfDieselEngine
 * \brief Data class that stores Diesel engine parameters
 *
 *  Diesel engine parameters are parameters that describe an engine that
 *  can be used in a Tdf model.  Before an engine type part can be used,
 *  at least one of these engines must be created, as the part type
 *  requires the selection of a predefined engine.
 */
class TdfDieselEngine : public TDF
{
public:
  TdfDieselEngine();
  ~TdfDieselEngine();
  TdfDieselEngine( const TdfDieselEngine& src );
  TdfDieselEngine& operator=( const TdfDieselEngine& src );

  friend bool operator==( const TdfDieselEngine& lhs, const TdfDieselEngine& rhs );
  friend bool operator!=( const TdfDieselEngine& lhs, const TdfDieselEngine& rhs );

  enum TdfSpecType { MinimumSpec, EngineSize, SizeAndCompression, MaximumSpec };

  TdfStatus setSpecificationType( TdfSpecType spec );
  TdfStatus setName( const char* name );
  TdfStatus setMass( float massValue );
  TdfStatus setRatedPower( float power );
  TdfStatus setRatedSpeed( float speed );
  TdfStatus setThermostaticTemperature( float temp );

  TdfStatus setBore( float dia );
  TdfStatus setStroke( float strokeLen );
  TdfStatus setCylinderCount( int nCylinder );

  TdfStatus setCompressionRatio( float compRatio );
  TdfStatus setHasTurboCharger( bool hasTurbo );

  TdfSpecType specificationType() const;
  const char* name() const;
  TdfStatus mass( float& massValue ) const;
  TdfStatus ratedPower( float& power ) const;
  TdfStatus ratedSpeed( float& speed ) const;
  TdfStatus thermostaticTemperature( float& temp ) const;
  TdfStatus bore( float& dia ) const;
  TdfStatus stroke( float& strokeLen ) const;
  TdfStatus cylinderCount( int& nCylinder ) const;
  TdfStatus compressionRatio( float& compRatio ) const;
  TdfStatus hasTurboCharger( bool& hasTurbo ) const;

private:
  TdfDieselEngineInternal* vData;

  friend class TdfIO;
  friend class TdfTest;

  void setInternalData( const EngineDef& engine );
  const EngineDef& internalData() const;
};


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfDieselEngine::TdfDieselEngine
 */
/*!
 * \brief  Default constructor
 *
 *  Creates a  TdfDieselEngine with the following default settings:
 *  <table>
 *   <tr><td> Name                     </td>
 *       <td> "Dodge Ram 24-Valve Turbo Diesel"  </td></tr>
 *   <tr><td> Specification Type       </td>
 *       <td> TdfDieselEngine::MaximumSpec </td></tr>
 *   <tr><td> Mass                     </td> <td> 113.0 kg   </td></tr>
 *   <tr><td> Rated Power              </td> <td> 182.7 kW   </td></tr>
 *   <tr><td> Rated Speed              </td> <td> 2700.0 RPM </td></tr>
 *   <tr><td> Thermostatic Temperature </td> <td> 355.372 K  </td></tr>
 *   <tr><td> Bore                     </td> <td> 0.102 m    </td></tr>
 *   <tr><td> Stroke                   </td> <td> 0.120 m    </td></tr>
 *   <tr><td> Number of Cylinders      </td> <td> 6          </td></tr>
 *   <tr><td> Compression ratio        </td> <td> 16.3       </td></tr>
 *   <tr><td> Turbo Charger present    </td> <td> true       </td></tr>
 *  </table>
 *
 *
 * \sa  TdfDieselEngine(const TdfDieselEngine &), ~TdfDieselEngine()
 */
inline TdfDieselEngine::TdfDieselEngine()
{
  vData = TdfDieselEngine_Constructor();
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::~TdfDieselEngine
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfDieselEngine(), TdfDieselEngine(const TdfDieselEngine &)
 */
inline TdfDieselEngine::~TdfDieselEngine()
{
  TdfDieselEngine_Destructor( vData );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::TdfDieselEngine
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a TdfDieselEngine that is a copy of the specified engine
 *
 * \param src  TdfDieselEngine to copy data from
 *
 * \sa  TdfDieselEngine(), ~TdfDieselEngine(), operator=()
 */
inline TdfDieselEngine::TdfDieselEngine( const TdfDieselEngine& src )
{
  vData = TdfDieselEngine_CopyConstructor( src.vData );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  Copies the engine data from the specified engine to the current engine
 *
 * \param src  TdfDieselEngine to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfDieselEngine(const TdfDieselEngine &)
 */
inline TdfDieselEngine& TdfDieselEngine::operator=( const TdfDieselEngine& src )
{
  TdfDieselEngine_OperatorAssignment( vData, src.vData );
  return *this;
}


/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfDieselEngine
 * \brief   Equality operator
 *
 *  Checks to see if the two specified instances of the class are identical
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the two instances are identical, false otherwise
 *
 * \sa  operator!=()
 */
inline bool operator==( const TdfDieselEngine& lhs, const TdfDieselEngine& rhs )
{
  return TaiIntToBool( TdfDieselEngine_OperatorEquality( lhs.vData, rhs.vData ) );
}


/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfDieselEngine
 * \brief   Inequality operator
 *
 *  Checks to see if the two specified instances of the class are different
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the two instances are different, false otherwise
 *
 * \sa  operator==()
 */
inline bool operator!=( const TdfDieselEngine& lhs, const TdfDieselEngine& rhs )
{
  return TaiIntToBool( TdfDieselEngine_OperatorInequality( lhs.vData, rhs.vData ) );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setSpecificationType
 */
/*!
 * \brief  Sets the specification type for the engine
 *
 *  A TdfDieselEngine can be specified with a various number of
 *  parameters, so that an engine model can be used even if all the
 *  operating specifications for the engine are not known.
 *
 * \param spec  Specification type for the engine
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  specificationType()
 */
inline TDF::TdfStatus TdfDieselEngine::setSpecificationType( TdfSpecType spec )
{
  int stat = TdfDieselEngine_setSpecificationType( vData, spec );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setName
 */
/*!
 * \brief  Sets the name of the engine
 *
 *  The engine name is provided for the convenience of the user, so that
 *  an engine can be tagged with an instantly identifiable tag.  It is
 *  not required for any modeling purposes.
 *
 * \param name  Engine name
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  name()
 */
inline TDF::TdfStatus TdfDieselEngine::setName( const char* name )
{
  int stat = TdfDieselEngine_setName( vData, name );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setMass
 */
/*!
 * \brief  Sets the mass of the transmission
 *
 *  The mass parameter is required for all engine specification
 *  types.
 *
 * \param massValue  Mass of engine, kg.  Must be >= 0.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  mass()
 * \sa  setRatedPower(), setRatedSpeed(), setThermostaticTemperature()
 */
inline TDF::TdfStatus TdfDieselEngine::setMass( float massValue )
{
  int stat = TdfDieselEngine_setMass( vData, massValue );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setRatedPower
 */
/*!
 * \brief  Sets the rated power of the engine
 *
 *  The rated power is measured at a specified engine speed, so this
 *  value is used in conjunction with the ratedSpeed() parameter.
 *
 *  The rated power parameter is required for all engine specification
 *  types.
 *
 * \param power  Rated engine power, Watts.  Must be >= 0.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  ratedPower(), setRatedSpeed()
 */
inline TDF::TdfStatus TdfDieselEngine::setRatedPower( float power )
{
  int stat = TdfDieselEngine_setRatedPower( vData, power );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setRatedSpeed
 */
/*!
 * \brief  Sets the rated speed of the engine
 *
 *  The rated speed is the engine speed at which the rated power is
 *  measured.
 *  This value is required for all engine specification types.
 *
 * \param speed  Rated engine speed, RPM.  Must be >= 0.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  ratedSpeed(), setRatedPower()
 */
inline TDF::TdfStatus TdfDieselEngine::setRatedSpeed( float speed )
{
  int stat = TdfDieselEngine_setRatedSpeed( vData, speed );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setThermostaticTemperature
 */
/*!
 * \brief  Sets the thermostatic temperature of the engine
 *
 *  The thermostatic temperature of the engine is the temperature at
 *  which the thermostatically controlled cooling system holds the block.
 *
 *  The thermostatic temperature parameter is required for all engine
 *  specification types.
 *
 * \param temp  Thermostatic temperature, Kelvin.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  thermostaticTemperature()
 * \sa  setMass(), setRatedPower(), setRatedSpeed()
 */
inline TDF::TdfStatus TdfDieselEngine::setThermostaticTemperature( float temp )
{
  int stat = TdfDieselEngine_setThermostaticTemperature( vData, temp );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setBore
 */
/*!
 * \brief  Sets the engine bore
 *
 *  The engine bore is the diameter of the pistons in the engine.
 *
 *  The bore parameter is required for all engine specification types
 *  except TdfDieselEngine::MinimumSpec.
 *
 * \param dia  Diameter of the engine's pistons, meters.
 *             Must be >= 0.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  bore(), setStroke(), setCylinderCount()
 */
inline TDF::TdfStatus TdfDieselEngine::setBore( float dia )
{
  int stat = TdfDieselEngine_setBore( vData, dia );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setStroke
 */
/*!
 * \brief  Sets the engine stroke
 *
 *  The engine stroke is the linear travel of each piston.
 *
 *  The stoke parameter is required for all engine specification types
 *  except TdfDieselEngine::MinimumSpec.
 *
 * \param strokeLen  The linear travel of the engine's pistons, meters.
 *                   Must be >= 0.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  stroke(), setBore(), setCylinderCount()
 */
inline TDF::TdfStatus TdfDieselEngine::setStroke( float strokeLen )
{
  int stat = TdfDieselEngine_setStroke( vData, strokeLen );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setCylinderCount
 */
/*!
 * \brief  Sets the number of pistons in the engine.
 *
 *  The cylinder count parameter is required for all engine specification
 *  types except TdfDieselEngine::MinimumSpec.
 *
 * \param nCylinder  Number of pistons in the engine.  Must be > 0.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  cylinderCount(), setBore(), setStroke()
 */
inline TDF::TdfStatus TdfDieselEngine::setCylinderCount( int nCylinder )
{
  int stat = TdfDieselEngine_setCylinderCount( vData, nCylinder );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setCompressionRatio
 */
/*!
 * \brief  Sets the compression ratio of the engine
 *
 *  The compression ratio is the ratio of the volume when the piston is
 *  at the 'bottom dead center' position to the volume when the piston is
 *  at the 'top dead center' position.
 *
 *  The cylinder count parameter is required only for the
 *  TdfDieselEngine::SizeAndCompression and TdfDieselEngine::MaximumSpec
 *  engine specifications.
 *
 * \param compRatio  Compression ratio.  Must be >= 0.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  compressionRatio()
 */
inline TDF::TdfStatus TdfDieselEngine::setCompressionRatio( float compRatio )
{
  int stat = TdfDieselEngine_setCompressionRatio( vData, compRatio );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::setHasTurboCharger
 */
/*!
 * \brief  Sets the flag indicating whether the engine has a turbo charger
 *
 *  The turbo charger parameter is required only for the
 *  TdfDieselEngine::MaximumSpec engine specification.
 *
 * \param hasTurbo  Flag indicating whether a turbo charger is present
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  hasTurboCharger()
 */
inline TDF::TdfStatus TdfDieselEngine::setHasTurboCharger( bool hasTurbo )
{

  int stat = TdfDieselEngine_setHasTurboCharger( vData, TaiBoolToInt( hasTurbo ) );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::specificationType
 */
/*!
 * \brief  Retrieves the engine specification type.
 *
 *  A TdfDieselEngine can be specified with various levels of
 *  specification, so that the engine model can still be used when all
 *  the information about an engine is not available.
 *
 * \return  Returns the specification type used for the engine
 *
 * \sa  setSpecificationType()
 */
inline TdfDieselEngine::TdfSpecType TdfDieselEngine::specificationType() const
{
  int type = TdfDieselEngine_specificationType( vData );
  return static_cast<TdfSpecType>( type );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::name
 */
/*!
 * \brief  Retrieves the engine name
 *
 * \return  Returns the name of the engine
 *
 * \sa  setName()
 */
inline const char* TdfDieselEngine::name() const
{
  return TdfDieselEngine_name( vData );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::mass
 */
/*!
 * \brief  Retrieves the engine mass
 *
 * \param massValue  Return value.  The engine mass, kg
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setMass(), ratedPower(), ratedSpeed(), thermostaticTemperature()
 */
inline TDF::TdfStatus TdfDieselEngine::mass( float& massValue ) const
{
  int stat = TdfDieselEngine_mass( vData, &massValue );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::ratedPower
 */
/*!
 * \brief  Retrieves the rated power of the engine
 *
 * \param power  Return value.  The engine rated power, Watts
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setRatedPower(), ratedSpeed(), mass(), thermostaticTemperature()
 */
inline TDF::TdfStatus TdfDieselEngine::ratedPower( float& power ) const
{
  int stat = TdfDieselEngine_ratedPower( vData, &power );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::ratedSpeed
 */
/*!
 * \brief  Retrieves the rates speed of the engine
 *
 * \param speed  Return value.  The engine speed at which the engine
 *               develops the rated power, RPM.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setRatedSpeed(), ratedPower(), mass(), thermostaticTemperature()
 */
inline TDF::TdfStatus TdfDieselEngine::ratedSpeed( float& speed ) const
{
  int stat = TdfDieselEngine_ratedSpeed( vData, &speed );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::thermostaticTemperature
 */
/*!
 * \brief  Retrieves the engine's thermostatic temperature
 *
 * \param temp  Return value.  The thermostatic temperature of the engine.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setThermostaticTemperature(), mass(), ratedPower(), ratedSpeed()
 */
inline TDF::TdfStatus TdfDieselEngine::thermostaticTemperature( float& temp ) const
{
  int stat = TdfDieselEngine_thermostaticTemperature( vData, &temp );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::bore
 */
/*!
 * \brief  Retrieves the bore of the engine
 *
 * \param dia  Return value.  The diameter of the pistons in the engine,
 *             meters
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setBore(), stroke(), cylinderCount()
 */
inline TDF::TdfStatus TdfDieselEngine::bore( float& dia ) const
{
  int stat = TdfDieselEngine_bore( vData, &dia );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::stroke
 */
/*!
 * \brief  Retrieves the stroke of the engine
 *
 * \param strokeLen  Return value.  The linear distance that each piston
 *                   travels, meters.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setStroke(), bore(), cylinderCount()
 */
inline TDF::TdfStatus TdfDieselEngine::stroke( float& strokeLen ) const
{
  int stat = TdfDieselEngine_stroke( vData, &strokeLen );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::cylinderCount
 */
/*!
 * \brief  Retrieves the number of cylinders in the engine
 *
 * \param nCylinder  Return value.  The cylinder count
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setCylinderCount(), bore(), stroke()
 */
inline TDF::TdfStatus TdfDieselEngine::cylinderCount( int& nCylinder ) const
{
  int stat = TdfDieselEngine_cylinderCount( vData, &nCylinder );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::compressionRatio
 */
/*!
 * \brief  Retrieves the engine compression ratio
 *
 * \param compRatio  Return value.  The engine compression ratio
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setCompressionRatio()
 */
inline TDF::TdfStatus TdfDieselEngine::compressionRatio( float& compRatio ) const
{
  int stat = TdfDieselEngine_compressionRatio( vData, &compRatio );
  return static_cast<TdfStatus>( stat );
}


/*----------------------------------------------------------------------
 *  TdfDieselEngine::hasTurboCharger
 */
/*!
 * \brief  Retrieves the flag indicating whether a turbo charger is
 *         present
 *
 * \param hasTurbo  Return value.  Flag indicating whether a turbo
 *                  charger is present in the engine
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setHasTurboCharger()
 */
inline TDF::TdfStatus TdfDieselEngine::hasTurboCharger( bool& hasTurbo ) const
{
  int localHasTurbo = 0;
  int stat = TdfDieselEngine_hasTurboCharger( vData, &localHasTurbo );
  hasTurbo = TaiIntToBool( localHasTurbo );
  return static_cast<TdfStatus>( stat );
}


inline void TdfDieselEngine::setInternalData( const EngineDef& engine )
{
  TdfDieselEngine_setInternalData( vData, &engine );
}

inline const EngineDef& TdfDieselEngine::internalData() const
{
  return *TdfDieselEngine_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_DIESEL_ENGINE_H */
/** @} */  // end of reference group
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

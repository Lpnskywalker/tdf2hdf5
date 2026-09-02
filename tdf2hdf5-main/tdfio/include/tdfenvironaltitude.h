/** @addtogroup environmentgroup
 *
 *  @{
 */

/*!
 *  \file  tdfenvironaltitude.h
 *  \brief Definition of TdfEnvironAltitude class.
 *
 *  This file contains the definition of the TdfEnvironAltitude
 *  class, which is a data class that stores the environment settings
 *  for weather data at the model altitude.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2004  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ENVIRON_ALTITUDE_H
#  define TAI_TDF_ENVIRON_ALTITUDE_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfatmprofile.h"
#  include "tdfbase.h"
#  include "tdfenvironaltitude-wrapper.h"
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/
class EnvironAltitudeData;
class TdfEnvironAltitudeInternal;

/*!
 * \class TdfEnvironAltitude
 * \brief Data class for specifying weather data at model altitude
 *
 *  This data class contains the specifications for the weather data
 *  at the model altitude.
 */
class TdfEnvironAltitude : public TDF
{
public:
  TdfEnvironAltitude();
  TdfEnvironAltitude( const TdfEnvironAltitude& src );
  ~TdfEnvironAltitude();
  TdfEnvironAltitude& operator=( const TdfEnvironAltitude& src );

  enum TdfAltitudeType { AboveGroundLevel, AboveSeaLevel, NTdfAltitudeTypes };
  enum TdfWeatherType { WeatherFile, StandardAtm, AtmProfile, ModeledWeather, NTdfWeatherTypes };
  enum TdfStandardAtmosphere {
    Tropical,
    MidLatitudeSummer,
    MidLatitudeWinter,
    SubArcticSummer,
    SubArcticWinter,
    US1976Standard,
    NTdfStandardAtmospheres
  };
  enum TdfWindSpeedType {
    UseVehicleSpeed,
    UseWeatherData,
    ModelUsingSurfaceData,
    NTdfWindSpeedTypes
  };

  friend bool operator==( const TdfEnvironAltitude& lhs, const TdfEnvironAltitude& rhs );
  friend bool operator!=( const TdfEnvironAltitude& lhs, const TdfEnvironAltitude& rhs );

  TdfStatus setAltitudeType( TdfAltitudeType type );
  TdfStatus altitudeType( TdfAltitudeType& type ) const;

  TdfStatus setAltitude( float alt );
  float altitude() const;

  TdfStatus setWeatherType( TdfWeatherType type );
  TdfStatus weatherType( TdfWeatherType& type ) const;

  TdfStatus setStandardAtmosphere( TdfStandardAtmosphere atm );
  TdfStatus standardAtmosphere( TdfStandardAtmosphere& atm ) const;

  TdfStatus setWindSpeedType( TdfWindSpeedType type );
  TdfStatus windSpeedType( TdfWindSpeedType& type ) const;

  TdfStatus setWeatherFile( const char* filename );
  const char* weatherFile() const;

  TdfStatus setAtmosphereProfile( const TdfAtmosphereProfile& atmProf );
  TdfStatus atmosphereProfile( TdfAtmosphereProfile& atmProf ) const;

private:
  friend class TdfIO;
  friend class TdfEnvironment;
  friend class TdfTest;

  void setInternalData( const EnvironAltitudeData& envAlt );
  const EnvironAltitudeData& internalData() const;

  TdfEnvironAltitudeInternal* vData;
};

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/

/*!
 * \enum TdfEnvironAltitude::TdfAltitudeType
 *
 *  Enumerated type that indicates what the model altitude measurement is
 *  referenced to.
 */
/*!
 * \var TdfEnvironAltitude::TdfAltitudeType TdfEnvironAltitude::AboveGroundLevel
 *
 *  Indicates that the model altitude is above the local ground level.
 */
/*!
 * \var TdfEnvironAltitude::TdfAltitudeType TdfEnvironAltitude::AboveSeaLevel
 *
 *  Indicates that the model altitude is above the mean sea level
 */
/*!
 * \var TdfEnvironAltitude::TdfAltitudeType TdfEnvironAltitude::NTdfAltitudeTypes
 *
 *  This enumerated value is used to indicate how many enumerated values
 *  are available in the enumerated type.  This value appears at the end
 *  of the list of enumerated values, so the number of values in the
 *  type is obtained by casting to an integer.
 *  This enumerated value is not a valid altitude type setting.
 */

/*!
 * \enum TdfEnvironAltitude::TdfWeatherType
 *
 *  Enumerated type that indicates how the weather data at the model altitude
 *  is specified.
 */
/*!
 * \var TdfEnvironAltitude::TdfWeatherType TdfEnvironAltitude::WeatherFile
 *
 *  Indicates that the model altitude weather data is specified with a
 *  separate weather file.
 */
/*!
 * \var TdfEnvironAltitude::TdfWeatherType TdfEnvironAltitude::StandardAtm
 *
 *  Indicates that the model altitude weather data is specified by a
 *  standard atmospheric profile.
 *  <table>
 *  <tr><td>Air Temperature</td>
 *      <td>Uses standard atmosphere value</td></tr>
 *  <tr><td>Humidity</td>
 *      <td>Uses standard atmosphere value</td></tr>
 *  <tr><td>Solar</td>
 *      <td>modeled using INSOL</td></tr>
 *  <tr><td>Sky Temperature</td>
 *      <td>modeled using Centeno's model</td></tr>
 *  <tr><td>Cloud Cover</td>
 *      <td>If altitude &lt; 6000 m, use ground level cloud,
 *          else use 0</td></tr>
 *  <tr><td>Wind</td>
 *      <td>See TdfEnvironAltitude::TdfWindSpeedType</td></tr>
 *  </table>
 *
 *  \sa TdfEnvironAltitude::TdfStandardAtmosphere
 */
/*!
 * \var TdfEnvironAltitude::TdfWeatherType TdfEnvironAltitude::AtmProfile
 *
 *  Indicates that the model altitude weather data is specified with a
 *  user defined atmospheric profile.
 *  <table>
 *  <tr><td>Air Temperature</td>
 *      <td>Uses atmospheric profile value</td></tr>
 *  <tr><td>Humidity</td>
 *      <td>Uses atmospheric profile value</td></tr>
 *  <tr><td>Solar</td>
 *      <td>modeled using INSOL</td></tr>
 *  <tr><td>Sky Temperature</td>
 *      <td>modeled using Centeno's model</td></tr>
 *  <tr><td>Cloud Cover</td>
 *      <td>If altitude &lt; 6000 m, use ground level cloud,
 *          else use 0</td></tr>
 *  <tr><td>Wind</td>
 *      <td>See TdfEnvironAltitude::TdfWindSpeedType</td></tr>
 *  </table>
 *
 *  \sa TdfAtmosphereProfile
 */
/*!
 * \var TdfEnvironAltitude::TdfWeatherType TdfEnvironAltitude::ModeledWeather
 *
 *  Indicates that the model altitude weather data is modeled from the
 *  ground level weather data.
 *
 *  <table>
 *  <tr><td>Air Temperature</td>
 *      <td>modeled with a lapse rate of -6.5 K/km</td></tr>
 *  <tr><td>Humidity</td>
 *      <td>uses ground level humidity</td></tr>
 *  <tr><td>Solar</td>
 *      <td>modeled using INSOL</td></tr>
 *  <tr><td>Sky Temperature</td>
 *      <td>modeled using Centeno's model</td></tr>
 *  <tr><td>Cloud Cover</td>
 *      <td>If altitude &lt; 6000 m, use ground level cloud,
 *          else use 0</td></tr>
 *  <tr><td>Wind</td>
 *      <td>See TdfEnvironAltitude::TdfWindSpeedType</td></tr>
 *  </table>
 */
/*!
 * \var TdfEnvironAltitude::WeatherType TdfEnvironAltitude::NTdfWeatherTypes
 *
 *  This enumerated value is used to indicate how many enumerated values
 *  are available in the enumerated type.  This value appears at the end
 *  of the list of enumerated values, so the number of values in the
 *  type is obtained by casting to an integer.
 *  This enumerated value is not a valid weather type setting.
 */

/*!
 * \enum TdfEnvironAltitude::TdfWindSpeedType
 *
 *  Enumerated type indicating how the wind speed at the model altitude
 *  is specified.
 */
/*!
 * \var TdfEnvironAltitude::TdfWindSpeedType TdfEnvironAltitude::UseVehicleSpeed
 *
 *  The vehicle speed will be used as the wind speed.  This implies that the
 *  air speed of the vehicle was measured (as opposed to the ground speed),
 *  and also indicates that the wind direction should be set so that it
 *  directly opposes the vehicle's forward motion.<br>
 */
/*!
 * \var TdfEnvironAltitude::TdfWindSpeedType TdfEnvironAltitude::UseWeatherData
 *
 *  The wind speed and direction from the additional weather file will be used.
 *  This is a valid option only when the TdfEnvironAltitude::WeatherFile
 *  weather type is used.
 */
/*!
 * \var TdfEnvironAltitude::TdfWindSpeedType TdfEnvironAltitude::ModelUsingSurfaceData
 *
 *  The wind speed is modeled using the relation:
 *  <tt>V&nbsp;=&nbsp;V<sub>ref</sub>*(Z<sub>model</sub>/Z<sub>ref</sub>)<sup>0.1429</sup></tt><br>
 *  where V<sub>ref</sub> is the wind speed at the reference height (ground
 *  level weather), and Z<sub>ref</sub> is the reference height, which is
 *  assumed to be 10 m (height of anemometer above ground).
 *  The wind direction is taken from the ground level weather.
 *  \par NOTE
 *  This relation is only valid up to altitudes of ~1500 m above ground level.
 */
/*!
 * \var TdfEnvironAltitude::TdfWindSpeedType TdfEnvironAltitude::NTdfWindSpeedTypes
 *
 *  This enumerated value is used to indicate how many enumerated values
 *  are available in the enumerated type.  This value appears at the end
 *  of the list of enumerated values, so the number of values in the
 *  type is obtained by casting to an integer.
 *  This enumerated value is not a valid wind speed type setting.
 */


/*!
 * \enum TdfEnvironAltitude::TdfStandardAtmosphere
 *
 *  Enumerated type that indicates which standard atmosphere profile is used
 *  to model the weather parameters at the model altitude.  All of these
 *  atmospheric profiles were taken from MODTRAN.
 */
/*!
 * \var TdfEnvironAltitude::TdfStandardAtmosphere TdfEnvironAltitude::Tropical
 *
 *  Average atmospheric profile as measured at the equator.
 */
/*!
 * \var TdfEnvironAltitude::TdfStandardAtmosphere TdfEnvironAltitude::MidLatitudeSummer
 *
 *  Average atmospheric profile as measured at a mid level latitude during
 *  the summer.
 */
/*!
 * \var TdfEnvironAltitude::TdfStandardAtmosphere TdfEnvironAltitude::MidLatitudeWinter
 *
 *  Average atmospheric profile as measured at a mid level latitude during
 *  the winter.
 */
/*!
 * \var TdfEnvironAltitude::TdfStandardAtmosphere TdfEnvironAltitude::SubArcticSummer
 *
 *  Average atmospheric profile as measured at a high level latitude during
 *  the summer.
 */
/*!
 * \var TdfEnvironAltitude::TdfStandardAtmosphere TdfEnvironAltitude::SubArcticWinter
 *
 *  Average atmospheric profile as measured at a high level latitude during
 *  the winter.
 */
/*!
 * \var TdfEnvironAltitude::TdfStandardAtmosphere TdfEnvironAltitude::US1976Standard
 *
 *  The standard atmospheric profile for the United States, adopted in 1976.
 */
/*!
 * \var TdfEnvironAltitude::TdfStandardAtmosphere TdfEnvironAltitude::NTdfStandardAtmospheres
 *
 *  This enumerated value is used to indicate how many enumerated values
 *  are available in the enumerated type.  This value appears at the end
 *  of the list of enumerated values, so the number of values in the
 *  type is obtained by casting to an integer.
 *  This enumerated value is not a valid standard atmosphere setting.
 */

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::TdfEnvironAltitude
 */
/*!
 * \brief  Constructor
 *
 *  Initializes the data with the following default settings:
 *  \verbatim
      Altitude type            TdfEnvironAltitude::AboveGroundLevel
      Altitude                 0.0 meters
      Weather type             TdfEnvironAltitude::WeatherFile
      Standard atmosphere      TdfEnvironAltitude::US1976Standard
      Wind speed type          TdfEnvironAltitude::UseVehicleSpeed
      Weather file             ""
      Atmosphere profile       TdfAtmosphereProfile defaults
    \endverbatim
 *
 * \sa  TdfEnvionAltitude(const TdfEnvionAltitude &), ~TdfEnvionAltitude()
 */
inline TdfEnvironAltitude::TdfEnvironAltitude()
{
  vData = TdfEnvironAltitude_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::TdfEnvironAltitude
 */
/*!
 * \brief  Copy constructor
 *
 * \param src  Instance of class to copy from
 *
 * \sa  TdfEnvironAltitude(), ~TdfEnvironAltitude(), operator=()
 */
inline TdfEnvironAltitude::TdfEnvironAltitude( const TdfEnvironAltitude& src )
{
  vData = TdfEnvironAltitude_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::~TdfEnvironAltitude
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfEnvironAltitude(), TdfEnvironAltitude(const TdfEnvironAltitude &)
 */
inline TdfEnvironAltitude::~TdfEnvironAltitude()
{
  TdfEnvironAltitude_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  Instance of class to copy from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 *
 * \sa  TdfEnvironAltitude(const TdfEnvironAltitude &)
 */
inline TdfEnvironAltitude& TdfEnvironAltitude::operator=( const TdfEnvironAltitude& src )
{
  TdfEnvironAltitude_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \brief  Equality operator
 *
 * Compares the two instances of the class to determine if they are identical
 *
 * \param lhs  Instance of class on Left Hand Side of the operator
 * \param rhs  Instance of class on Right Hand Side of the operator
 *
 * \return  Returns true if the two instances are identical, false if they
 *          are different.
 *
 * \sa  operator!=()
 */
inline bool operator==( const TdfEnvironAltitude& lhs, const TdfEnvironAltitude& rhs )
{
  return TaiIntToBool( TdfEnvironAltitude_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \brief  Inequality operator
 *
 * Compares the two instances of the class to determine if they are different
 *
 * \param lhs  Instance of class on Left Hand Side of the operator
 * \param rhs  Instance of class on Right Hand Side of the operator
 *
 * \return  Returns true if the two instances are different, false if they
 *          are the same.
 *
 * \sa  operator==()
 */
inline bool operator!=( const TdfEnvironAltitude& lhs, const TdfEnvironAltitude& rhs )
{
  return TaiIntToBool( TdfEnvironAltitude_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::setAltitudeType
 */
/*!
 * \brief  Sets the altitude specification type
 *
 *  The altitude type is what the altitude value is referenced to.  This
 *  can be the local ground level or mean sea level.
 *
 * \param type  Altitude specification type
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  altitudeType(), setAltitude()
 */
inline TDF::TdfStatus TdfEnvironAltitude::setAltitudeType( TdfAltitudeType type )
{
  return static_cast<TdfStatus>( TdfEnvironAltitude_setAltitudeType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::altitudeType
 */
/*!
 * \brief  Retrieves the altitude specification type
 *
 *  Retrieves the reference point for the model altitude, one of either
 *  the local ground level or mean sea level.
 *
 * \if CppDoc
 *   \param type  Return value.  The altitude specification type.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the altitude specification type.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setAltitudeType(), altitude()
 */
inline TDF::TdfStatus TdfEnvironAltitude::altitudeType( TdfAltitudeType& type ) const
{
  int getType = 0;
  int status = TdfEnvironAltitude_altitudeType( vData, &getType );
  type = static_cast<TdfAltitudeType>( getType );
  return static_cast<TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::setAltitude
 */
/*!
 * \brief  Sets the altitude of the model
 *
 *  What the altitude is in reference to must be set by the
 *  setAltitudeType() function.
 *
 * \param alt  Model altitude, meters
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  altitude(), setAltitudeType()
 */
inline TDF::TdfStatus TdfEnvironAltitude::setAltitude( float alt )
{
  return static_cast<TdfStatus>( TdfEnvironAltitude_setAltitude( vData, alt ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::altitude
 */
/*!
 * \brief  Retrieves the model altitude
 *
 * \return  Returns the model altitude, meters
 *
 * \sa  setAltitude(), altitudeType()
 */
inline float TdfEnvironAltitude::altitude() const
{
  return TdfEnvironAltitude_altitude( vData );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::setWeatherType
 */
/*!
 * \brief  Sets the method for specifying weather at model altitude
 *
 * \param type  Method for specifying weather at model altitude.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  weatherType()
 */
inline TDF::TdfStatus TdfEnvironAltitude::setWeatherType( TdfWeatherType type )
{
  return static_cast<TdfStatus>( TdfEnvironAltitude_setWeatherType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::weatherType
 */
/*!
 * \brief  Retrieves the method for specifying weather at model altitude
 *
 * \if CppDoc
 *   \param type  Return value.  Method for specifying model altitude weather.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the method for specifying model altitude weather.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setWeatherType()
 */
inline TDF::TdfStatus TdfEnvironAltitude::weatherType( TdfWeatherType& type ) const
{
  int getType = 0;
  int status = TdfEnvironAltitude_weatherType( vData, &getType );
  type = static_cast<TdfWeatherType>( getType );
  return static_cast<TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::setStandardAtmosphere
 */
/*!
 * \brief  Sets the standard atmosphere to use
 *
 *  Sets which standard atmosphere profile is to be used for specifying
 *  the weather data at the model altitude.
 *  This setting is only used when the weather type is
 *  TdfEnvironAltitude::StandardAtm.
 *
 * \param atm  Standard atmosphere profile to use.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  standardAtmosphere(), setWeatherType()
 */
inline TDF::TdfStatus TdfEnvironAltitude::setStandardAtmosphere( TdfStandardAtmosphere atm )
{
  return static_cast<TdfStatus>( TdfEnvironAltitude_setStandardAtmosphere( vData, atm ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::standardAtmosphere
 */
/*!
 * \brief  Retrieves the standard atmosphere
 *
 *  The standard atmosphere is the standard atmospheric profile that is
 *  used to specify the weather data at the model altitude when the
 *  weather type is set to TdfEnvironment::StandardAtm.
 *
 * \if CppDoc
 *   \param atm  Return value.  Standard atmosphere profile.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the standard atmosphere profile.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setStandardAtmosphere(), weatherType()
 */
inline TDF::TdfStatus TdfEnvironAltitude::standardAtmosphere( TdfStandardAtmosphere& atm ) const
{
  int getAtm = 0;
  int status = TdfEnvironAltitude_standardAtmosphere( vData, &getAtm );
  atm = static_cast<TdfStandardAtmosphere>( getAtm );
  return static_cast<TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::setWindSpeedType
 */
/*!
 * \brief  Sets the method for specifying wind speed
 *
 *  Sets the method with which the wind speed at the model altitude is
 *  specified.
 *
 * \param type  Wind speed type
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  windSpeedType()
 */
inline TDF::TdfStatus TdfEnvironAltitude::setWindSpeedType( TdfWindSpeedType type )
{
  return static_cast<TdfStatus>( TdfEnvironAltitude_setWindSpeedType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::windSpeedType
 */
/*!
 * \brief  Retrieves the method used to specify wind speed
 *
 * \if CppDoc
 *   \param type  Return value.  Method for specifying wind speed at the
 *                model altitude.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the method for specifying wind speed at the model altitude.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setWindSpeedType()
 */
inline TDF::TdfStatus TdfEnvironAltitude::windSpeedType( TdfWindSpeedType& type ) const
{
  int getType = 0;
  int status = TdfEnvironAltitude_windSpeedType( vData, &getType );
  type = static_cast<TdfWindSpeedType>( getType );
  return static_cast<TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::setWeatherFile
 */
/*!
 * \brief  Sets the model altitude weather file name
 *
 *  Sets the name of the weather file containing the model altitude
 *  weather data.  Only used when the weather type is set to
 *  TdfEnvironAltitude::WeatherFile.
 *
 * \param filename  Model altitude weather file name.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  weatherFile(), setWeatherType()
 */
inline TDF::TdfStatus TdfEnvironAltitude::setWeatherFile( const char* filename )
{
  return static_cast<TdfStatus>( TdfEnvironAltitude_setWeatherFile( vData, filename ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::weatherFile
 */
/*!
 * \brief  Retrieves the model altitude weather file name
 *
 * \return  Returns the model altitude weather file name
 *
 * \sa  setWeatherFile()
 */
inline const char* TdfEnvironAltitude::weatherFile() const
{
  return TdfEnvironAltitude_weatherFile( vData );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::setAtmosphereProfile
 */
/*!
 * \brief  Sets the user defined atmospheric profile
 *
 *  Sets the user defined atmospheric profile for specifying the weather
 *  data at the model altitude.  This profile is only used when the weather
 *  type is set to TdfEnvironAltitude::AtmProfile.
 *
 * \param atmProf  Atmospheric profile data
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  atmosphereProfile(), setWeatherType()
 */
inline TDF::TdfStatus TdfEnvironAltitude::setAtmosphereProfile(
  const TdfAtmosphereProfile& atmProf )
{
  return static_cast<TdfStatus>( TdfEnvironAltitude_setAtmosphereProfile( vData, atmProf.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironAltitude::atmosphereProfile
 */
/*!
 * \brief  Retrieves the user defined atmospheric profile
 *
 * \if CppDoc
 *   \param atmProf  Return value.  Atmospheric profile data.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the atmospheric profile data.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setAtmosphereProfile()
 */
inline TDF::TdfStatus TdfEnvironAltitude::atmosphereProfile( TdfAtmosphereProfile& atmProf ) const
{
  return static_cast<TdfStatus>( TdfEnvironAltitude_atmosphereProfile( vData, atmProf.vData ) );
}

inline void TdfEnvironAltitude::setInternalData( const EnvironAltitudeData& envAlt )
{
  TdfEnvironAltitude_setInternalData( vData, &envAlt );
}

inline const EnvironAltitudeData& TdfEnvironAltitude::internalData() const
{
  return *TdfEnvironAltitude_internalData( vData );
}

/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_ENVIRON_ALTITUDE_H */
/** @} */  // end of environmentgroup
/*--------------------------------------------------------------------
  End of file - don't put any code beyond the above #endif
  --------------------------------------------------------------------*/

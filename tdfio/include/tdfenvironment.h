/** @addtogroup environmentgroup Environment Functions
 *
 * The environment functions provide for either a Natural environment
 * or a bounding box environment.  If a natural environment is specified,
 * weather, solar effects and terrain interaction can be set.
 *
 * A bounding box is environment is useded to indicate that the model
 * environment is a black box, with *  no weather, solar, or terrain effects.
 * The box is oriented with the axis, so each face is parallel with the
 * plane defined by the x-y, x-z, and y-z axes.  The face is offset from
 * the extreme points in the model geometry by a user specified value.
 *
 *  @{
 */

/*!
 *  \file  tdfenvironment.h
 *  \brief Definition of TdfEnvironment class.
 *
 *  This file contains the definition of the TdfEnvironment
 *  class, which is a data class provided for setting/retrieving
 *  model environment data to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ENVIRONMENT_H
#  define TAI_TDF_ENVIRONMENT_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfenvironaltitude.h"
#  include "tdfenvironment-wrapper.h"
#  include "tdfsolarspectrum.h"
#  include "tdfterrainbase.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class EnvironmentData;
class FileNameData;
class TdfEnvironmentInternal;

/*!
 * \class TdfEnvironment
 * \brief Data class for the model environment parameters
 *
 *  This data class contains all the information needed for setting
 *  the environment parameters for a thermal model in the Tdf file.
 */
class TdfEnvironment : public TDF
{
public:
  TdfEnvironment();
  TdfEnvironment( const TdfEnvironment& src );
  ~TdfEnvironment();
  TdfEnvironment& operator=( const TdfEnvironment& src );

  enum TdfEnvironmentType { Natural, BoundingBox };

  TdfStatus setEnvironmentType( TdfEnvironmentType type );
  TdfEnvironmentType environmentType() const;

  // Bounding box environment
  enum TdfBoxFace { Xpos, Xneg, Ypos, Yneg, Zpos, Zneg };
  TdfStatus setOffset( TdfBoxFace face, float offset );
  TdfStatus setAllOffsets( float offset );
  TdfStatus setTemperature( TdfBoxFace face, float temperature );
  TdfStatus setTemperature( TdfBoxFace face, int tempCurveID );
  TdfStatus setAllTemperatures( float temperature );
  TdfStatus setAllTemperatures( int tempCurveID );

  TdfStatus offset( TdfBoxFace face, float& offset ) const;
  bool boundingBoxTemperatureUsesCurves( TdfBoxFace face ) const;
  TdfStatus temperatureValue( TdfBoxFace face, float& temp ) const;
  TdfStatus temperatureCurve( TdfBoxFace face, int& curveID ) const;


  // Natural environment
  enum TdfWeatherType { Standard, Spatial, NTdfWeatherTypes };
  enum TdfModelWeatherType { GroundLevel, AtAltitude, NTdfModelWeatherTypes };
  enum TdfSkyModelType { Centeno, Brunt, NTdfSkyModelTypes };

  TdfStatus setLatitude( double lat );
  TdfStatus setLongitude( double lon );
  TdfStatus setUtmPosition( int zone, char zoneBand, double easting, double northing );
  TdfStatus setTimeZone( float tz );
  TdfStatus setElevation( float elev );
  TdfStatus setSolarModeled( bool modeled );
  TdfStatus setSunPositionModeled( bool modeled );
  TdfStatus setSkyModeled( bool modeled );
  TdfStatus setWeatherType( TdfWeatherType type );
  TdfStatus setWeatherFile( const char* fileName );
  TdfStatus setWeatherFile( const char* fileName, double start, double duration );
  TdfStatus setUseWeatherFileAbsolutePath( bool useAbsolute );
  TdfStatus setDefaultTerrain( const TdfTerrainBase& terrainData );
  TdfStatus addSpatialWeatherFile( const char* fileName );
  TdfStatus clearSpatialWeatherFiles();
  TdfStatus setModelWeatherType( TdfModelWeatherType type );
  TdfStatus setEnvironAltitudeData( const TdfEnvironAltitude& envAlt );
  TdfStatus setSkyModelType( TdfSkyModelType skyModel );
  TdfStatus setSolarSpectrum( const TdfSolarSpectrum& spectrum );

  TdfStatus latitude( double& lat ) const;
  TdfStatus longitude( double& lon ) const;
  TdfStatus utmPosition( int& zone, char& zoneBand, double& easting, double& northing ) const;
  TdfStatus timeZone( float& tz ) const;
  TdfStatus elevation( float& elev ) const;
  TdfStatus solarIsModeled( bool& modeled ) const;
  TdfStatus sunPositionIsModeled( bool& modeled ) const;
  TdfStatus skyIsModeled( bool& modeled ) const;
  TdfStatus weatherType( TdfWeatherType& type ) const;
  const char* weatherFile() const;
  bool useWeatherFileAbsolutePath() const;
  TdfStatus weatherStartTime( double& start ) const;
  TdfStatus defaultTerrain( TdfTerrainBase& terrainData ) const;
  bool validSpatialWeatherFileIndex( int idx ) const;
  int spatialWeatherFileCount() const;
  const char* spatialWeatherFile( int idx ) const;
  TdfStatus modelWeatherType( TdfModelWeatherType& type ) const;
  TdfStatus environAltitudeData( TdfEnvironAltitude& envAlt ) const;
  TdfStatus skyModelType( TdfSkyModelType& skyModel ) const;
  TdfStatus solarSpectrum( TdfSolarSpectrum& spectrum ) const;

private:
  friend class TdfIO;

  void setInternalData( const EnvironmentData& envData,
                        const TdfTerrainBase& terrain,
                        const FileNameData& spatialFiles );
  TdfStatus internalData( EnvironmentData& envData,
                          TdfTerrainBase& terrain,
                          FileNameData& spatialFiles ) const;

private:
  TdfEnvironmentInternal* vData;
};


/*!
 * \enum TdfEnvironment::TdfEnvironmentType
 *
 *  Enumerated value for specifying the model environment type
 */
/*!
 * \var TdfEnvironment::TdfEnvironmentType  TdfEnvironment::Natural
 *
 *  Used to indicate that the model environment is natural, with
 *  weather and solar effects and terrain interaction.
 */
/*!
 * \var TdfEnvironment::TdfEnvironmentType  TdfEnvironment::BoundingBox
 *
 *  Used to indicate that the model environment is a black box, with
 *  no weather, solar, or terrain effects.  The box is oriented with
 *  the axis, so each face is parallel with the plane defined by the
 *  x-y, x-z, and y-z axes.  The face is offset from the extreme points
 *  in the model geometry by a user specified value.
 */

/*!
 * \enum TdfEnvironment::TdfBoxFace
 *
 *  Enumerated value for specifying the desired face of the bounding box.
 */
/*!
 * \var TdfEnvironment::TdfBoxFace  TdfEnvironment::Xpos
 *
 *  Positive X face of the bounding box.  This is the front face,
 *  parallel to the y-z plane.
 */
/*!
 * \var TdfEnvironment::TdfBoxFace  TdfEnvironment::Xneg
 *
 *  Negative X face of the bounding box.  This is the back face,
 *  parallel to the y-z plane.
 */
/*!
 * \var TdfEnvironment::TdfBoxFace  TdfEnvironment::Ypos
 *
 *  Positive Y face of the bounding box.  This is the left face,
 *  parallel to the x-z plane.
 */
/*!
 * \var TdfEnvironment::TdfBoxFace  TdfEnvironment::Yneg
 *
 *  Negative Y face of the bounding box.  This is the right face,
 *  parallel to the x-z plane.
 */
/*!
 * \var TdfEnvironment::TdfBoxFace  TdfEnvironment::Zpos
 *
 *  Positive Z face of the bounding box.  This is the top face,
 *  parallel to the x-y plane.
 */
/*!
 * \var TdfEnvironment::TdfBoxFace  TdfEnvironment::Zneg
 *
 *  Negative Z face of the bounding box.  This is the bottom face,
 *  parallel to the x-y plane.
 */

/*!
 * \enum TdfEnvironment::TdfWeatherType
 *
 *  Enumerated value for specifying the type of weather data that is
 *  to be used for natural environment models.
 */
/*!
 * \var TdfEnvironment::TdfWeatherType  TdfEnvironment::Standard
 *
 *  Used to indicate that the weather is standard weather, where the
 *  same weather parameters apply to the entire model.
 */
/*!
 * \var TdfEnvironment::TdfWeatherType  TdfEnvironment::Spatial
 *
 *  Used to indicate that the weather is spatial weather, where the
 *  weather parameters only apply to portions of the model.  This type
 *  of weather requires spatial weather files, which contain the
 *  weather in a grid, with each grid cell applying to a small portion
 *  of the model.
 */
/*!
 * \var TdfEnvironment::TdfWeatherType  TdfEnvironment::NTdfWeatherTypes
 *
 *  This enumerated value is used to indicate how many enumerated values
 *  are available in the enumerated type.  This value appears at the end
 *  of the list of enumerated values, so the number of values in the
 *  type is obtained by casting to an integer.
 *  This enumerated value is not a valid weather type setting.
 */

/*!
 * \enum TdfEnvironment::TdfModelWeatherType
 *
 *  Enumerated value for specifying how the weather data is specified for
 *  the model.  The options are to use the ground level weather specification,
 *  or to use a new specification that accounts for the model altitude.
 */
/*!
 * \var TdfEnvironment::TdfModelWeatherType  TdfEnvironment::GroundLevel
 *
 *  Used to indicate that the weather data for the model geometry uses the
 *  specified ground level weather data.
 */
/*!
 * \var TdfEnvironment::TdfModelWeatherType  TdfEnvironment::AtAltitude
 *
 *  Used to indicate that the weather data for the model geometry is
 *  specified separately from the ground level weather.  With this setting,
 *  the TdfEnvironAltitude class is required to specify the weather at
 *  the model altitude.
 */
/*!
 * \var TdfEnvironment::TdfModelWeatherType TdfEnvironment::NTdfModelWeatherTypes
 *
 *  This enumerated value is used to indicate how many enumerated values
 *  are available in the enumerated type.  This value appears at the end
 *  of the list of enumerated values, so the number of values in the
 *  type is obtained by casting to an integer.
 *  This enumerated value is not a valid model weather type setting.
 */

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfEnvironment::TdfEnvironment
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs an empty class, with no data in it.
 *
 * \sa  TdfEnvironment(const TdfEnvironment &), ~TdfEnvironment()
 */
inline TdfEnvironment::TdfEnvironment()
{
  vData = TdfEnvironment_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::TdfEnvironment
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfEnvironment(), ~TdfEnvironment()
 */
inline TdfEnvironment::TdfEnvironment( const TdfEnvironment& src )
{
  vData = TdfEnvironment_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::~TdfEnvironment
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfEnvironment(), TdfEnvironment(const TdfEnvironment &)
 */
inline TdfEnvironment::~TdfEnvironment()
{
  TdfEnvironment_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::operator=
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
 * \sa  TdfEnvironment(const TdfEnvironment &)
 */
inline TdfEnvironment& TdfEnvironment::operator=( const TdfEnvironment& src )
{
  TdfEnvironment_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setEnvironmentType
 */
/*!
 * \brief  Sets the model environment type
 *
 * \param type  The type of environment to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  environmentType()
 */
inline TDF::TdfStatus TdfEnvironment::setEnvironmentType( TdfEnvironmentType type )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setEnvironmentType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::environmentType
 */
/*!
 * \brief  Retrieves the model environment type
 *
 * \return  Returns the environment type for the model
 *
 * \sa  setEnvironmentType()
 */
inline TdfEnvironment::TdfEnvironmentType TdfEnvironment::environmentType() const
{
  return static_cast<TdfEnvironment::TdfEnvironmentType>( TdfEnvironment_environmentType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setOffset
 */
/*!
 * \brief  Sets the bounding box offset from the model
 *
 *  The bounding box offset is the distance from the bounding box face
 *  to the nearest point on the model geometry.
 *
 * \par NOTE
 *  The bounding box offset setting is ignored if the environment
 *  type is not set to TdfEnvironment::BoundingBox.
 *
 * \param face    Face of the bounding box to set
 * \param offset  Offset distance to set for the face, in meters.  This
 *                value must be >= 0
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  offset(), setTemperature(), setAllOffsets()
 */
inline TDF::TdfStatus TdfEnvironment::setOffset( TdfBoxFace face, float offset )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setOffset( vData, face, offset ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setAllOffsets
 */
/*!
 * \brief  Sets the bounding box offset for all faces from the model
 *
 *  The bounding box offset is the distance from the bounding box face
 *  to the nearest point on the model geometry.
 *
 * \par NOTE
 *  The bounding box offset setting is only used when the environment type
 *  is set to TdfEnvironment::BoundingBox.
 *
 * \param offset  Offset distance to set for the face, in meters.  This
 *                value must be >= 0
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  offset(), setOffset(), TdfEnvironment::TdfBoxFace
 */
inline TDF::TdfStatus TdfEnvironment::setAllOffsets( float offset )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setAllOffsets( vData, offset ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setTemperature
 */
/*!
 * \brief  Sets the bounding box face temperature to a constant value
 *
 * \par NOTE
 *  The bounding box temperature setting is ignored if the environment
 *  type is not set to TdfEnvironment::BoundingBox.
 *
 * \param face        Face of the bounding box to set the temperature of
 * \param temperature Temperature of the bounding box face, in Kelvin.
 *                    This value must be >= 0
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTemperature(TdfBoxFace, int),
 *      temperatureValue(), temperatureCurve()
 */
inline TDF::TdfStatus TdfEnvironment::setTemperature( TdfBoxFace face, float temperature )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setTemperature( vData, face, temperature ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setTemperature
 */
/*!
 * \brief  Sets the bounding box face temperature to a time varying curve
 *
 * \par NOTE
 *  The bounding box temperature curve setting is ignored if the environment
 *  type is not set to TdfEnvironment::BoundingBox.
 *
 * \param face        Face of the bounding box to set the temperature curve of
 * \param tempCurveID ID of the temperature curve for the bounding box face.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTemperature(TdfBoxFace, float),
 *      temperatureCurve(), temperatureValue()
 */
inline TDF::TdfStatus TdfEnvironment::setTemperature( TdfBoxFace face, int tempCurveID )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setTemperature1( vData, face, tempCurveID ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setAllTemperatures
 */
/*!
 * \brief  Sets the temperature for all bounding box faces to a constant value
 *
 * \par NOTE
 *  The bounding box temperature setting is only used when the environment
 *  type is set to TdfEnvironment::BoundingBox.
 *
 * \param temperature Temperature of the bounding box faces, in Kelvin.
 *                    This value must be >= 0
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTemperature(TdfBoxFace, float), setAllTemperatures(int),
 *      temperatureValue(), temperatureCurve()
 */
inline TDF::TdfStatus TdfEnvironment::setAllTemperatures( float temperature )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setAllTemperatures( vData, temperature ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setAllTemperatures
 */
/*!
 * \brief  Sets the temperatures of the bounding box faces to a time
 *         varying curve
 *
 * \par NOTE
 *  The bounding box temperature curve setting is only used if the environment
 *  type is set to TdfEnvironment::BoundingBox.
 *
 * \param tempCurveID ID of the temperature curve for the bounding box faces.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTemperature(TdfBoxFace, float), setAllTemperatures(float),
 *      temperatureCurve(), temperatureValue()
 */
inline TDF::TdfStatus TdfEnvironment::setAllTemperatures( int tempCurveID )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setAllTemperatures1( vData, tempCurveID ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::offset
 */
/*!
 * \brief  Retrieves the bounding box face offset
 *
 * \param face    Bounding box face to retrieve the offset for
 * \if CppDoc
 *   \param offset  Return value.  Bounding box face offset from the
 *                  model geometry, in meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the bounding box face offset from the model
 *            geometry, in meters.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setOffset(), temperatureValue(), temperatureCurve()
 */
inline TDF::TdfStatus TdfEnvironment::offset( TdfBoxFace face, float& offset ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_offset( vData, face, &offset ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::boundingBoxTemperatureUsesCurves
 */
/*!
 * \brief  Checks to see if the bounding box face uses a temperature
 *         curve or a value.
 *
 * \param face  Bounding box face to check
 *
 * \return  Returns true if the bounding box face temperature is specified
 *          with a curve, false otherwise.
 *
 * \sa temperatureCurve(), temperatureValue()
 */
inline bool TdfEnvironment::boundingBoxTemperatureUsesCurves( TdfBoxFace face ) const
{
  return TaiIntToBool( TdfEnvironment_boundingBoxTemperatureUsesCurves( vData, face ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::temperatureValue
 */
/*!
 * \brief  Retrieves the bounding box face temperature value
 *
 *  This function will fail if the bounding box face temperature has been
 *  specified with a time varying curve.
 *
 * \param face  Bounding box face whose temperature is desired
 * \if CppDoc
 *   \param temp  Return value.  Temperature of the bounding box face, in
 *                Kelvin.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the temperature of the bounding box face, in Kelvin.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTemperature(), temperatureCurve()
 */
inline TDF::TdfStatus TdfEnvironment::temperatureValue( TdfBoxFace face, float& temp ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_temperatureValue( vData, face, &temp ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::temperatureCurve
 */
/*!
 * \brief  Retrieves the bounding box face temperature curve
 *
 *  This function will fail if the current environment type is not set
 *  to TdfEnvironment::BoundingBox.  It will also fail if the bounding
 *  box face temperature has been specified with a constant value.
 *
 * \param face     Bounding box face whose temperature is desired
 * \if CppDoc
 *   \param curveID  Return value.  Curve ID of the temperature curve that
 *                   is used to specify the bounding box face temperature.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the curve ID of the temperature curve that is used
 *            to specify the bounding box face temperature.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTemperature(), temperatureValue()
 */
inline TDF::TdfStatus TdfEnvironment::temperatureCurve( TdfBoxFace face, int& curveID ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_temperatureCurve( vData, face, &curveID ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setLatitude
 */
/*!
 * \brief  Sets the latitude of the model's global position
 *
 *  The latitude is measured in degrees North from the equator.
 *
 * \par NOTE
 *  The latitude setting is ignored if the environment type is not set
 *  to TdfEnvironment::Natural.
 *
 * \param lat  Latitude to store for the model's position
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  latitude(), setLongitude(), setTimeZone(), setElevation()
 */
inline TDF::TdfStatus TdfEnvironment::setLatitude( double lat )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setLatitude( vData, lat ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setLongitude
 */
/*!
 * \brief  Sets the longitude of the model's global position
 *
 *  The longitude is measured in degrees West from the prime meridian.
 *
 * \warning
 *  Longitude is usually measured in degrees East from the prime meridian.
 *  In the TDF file, Longitude is measured in degrees West.
 *
 * \par NOTE
 *  The longitude setting is ignored if the environment type is not set
 *  to TdfEnvironment::Natural.
 *
 * \param lon  Longitude to store for the model's position
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  longitude(), setLatitude(), setTimeZone(), setElevation()
 */
inline TDF::TdfStatus TdfEnvironment::setLongitude( double lon )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setLongitude( vData, lon ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setUtmPosition
 */
/*!
 * \brief  Sets the UTM position of the south-west corner of the model
 *
 *  The south west corner is the point at which the model maximum Y and
 *  model minimum X converge.  A right handed coordinate system (XYZ)
 *  is used, with the +X axis pointing towards North.
 *
 *  \warning
 *  This function is NOT a substitute for setting the latitude and
 *  longitude of the model, as the UTM coordinate system has not yet
 *  been implemented far enough to use it for sun position calculations.
 *  The UTM position of the south west corner is only used to compute the
 *  relative locations of each element in the model.
 *
 *  The UTM coordinate system is the Universal Transverse Mercator
 *  projection and grid system, which is a method of using rectangular
 *  coordinates to specify a position on the earth's surface.
 *
 *  For more information on the UTM coordinate system, visit the
 *  <a href="http://www.maptools.com"> MapTools </a> website.
 *
 * \param zone      Sets the UTM zone.  UTM zones are numbered 1 through 60,
 *                  start at the international date line (longitude 180 degrees), and
 *                  proceed eastward.  Zone 1 extends from 180 degrees W to 174 degrees W
 *                  and is centered on 177 degrees W.
 * \param zoneBand  Sets the UTM zone band.  Each UTM zone is divided into
 *                  horizontal bands spanning 8 degrees of latitude.  These
 *                  bands are lettered, south to north, beginning at 80 degrees S
 *                  with the letter C and ending with the letter X at 84 degrees N.
 *                  The letters I and O are skipped to avoid confusion with
 *                  the numbers one and zero. The band lettered X spans 12 degrees
 *                  of latitude.
 * \param easting   The east-west coordinate, measured in meters.  The central
 *                  meridian of each zone is assigned the value of 500,000m,
 *                  so this easting measure indicates the east-west location
 *                  within the zone.
 * \param northing  The north-south coordinate, measured in meters.  The
 *                  northing coordinates are measured relative to the equator.
 *                  For locations north of the equator, the equator is assigned
 *                  the northing value of 0 meters.  To avoid negative numbers,
 *                  locations south of the equator are made with the equator
 *                  assigned a northing value of 10,000,000 meters.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  utmPosition(), TdfIO::elementUTMposition()
 */
inline TDF::TdfStatus TdfEnvironment::setUtmPosition( int zone,
                                                      char zoneBand,
                                                      double easting,
                                                      double northing )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnvironment_setUtmPosition( vData, zone, zoneBand, easting, northing ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setTimeZone
 */
/*!
 * \brief  Sets the time zone offset from UTC (GMT)
 *
 *  The time zone offset is the number of hours from UTC.  To compute
 *  this value, tz = UTC - LocalZoneTime.
 *
 *  The valid range for this value is [-12 - +12].  Values outside of
 *  this range will cause this function to fail.
 *
 * \par NOTE
 *  The time zone setting is ignored if the environment type is not set
 *  to TdfEnvironment::Natural.
 *
 * \param tz  Time zone offset (hrs)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  timeZone(), setLatitude(), setLongitude(), setElevation()
 */
inline TDF::TdfStatus TdfEnvironment::setTimeZone( float tz )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setTimeZone( vData, tz ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setElevation
 */
/*!
 * \brief  Sets the elevation above sea level
 *
 * \par NOTE
 *  The elevation setting is ignored if the environment type is not set
 *  to TdfEnvironment::Natural.
 *
 * \param elev  Elevation above sea level (meters)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  elevation(), setLatitude(), setLongitude(), setTimeZone()
 */
inline TDF::TdfStatus TdfEnvironment::setElevation( float elev )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setElevation( vData, elev ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setSolarModeled
 */
/*!
 * \brief  Sets the flag that indicates whether solar insolation values
 *         are to be modeled or measured
 *
 * \par NOTE
 *  The solar modeled setting is ignored if the environment type is
 *  not set to TdfEnvironment::Natural.
 *
 *  The solar insolation values can be modeled or measured.  Modeled
 *  solar uses the Insol() routine to determine what the solar load is,
 *  based on the effects of cloud cover, rain, humidity, etc.  Measured
 *  solar is read from the weather file and used directly.
 *
 * \param modeled  Flag indicating whether solar is to be modeled or
 *                 measured
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  solarIsModeled(), setSkyModeled(), setSunPositionModeled()
 */
inline TDF::TdfStatus TdfEnvironment::setSolarModeled( bool modeled )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnvironment_setSolarModeled( vData, TaiBoolToInt( modeled ) ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setSunPositionModeled
 */
/*!
 * \brief  Sets the flag that indicates whether the sun position is
 *         to be modeled or measured
 *
 *  The sun position can be modeled or measured.
 *
 * \par NOTE
 *  The sun position modeled setting is ignored if the environment type is
 *  not set to TdfEnvironment::Natural.
 *
 * \par NOTE
 *  The sun position setting is ignored for any weather file type other
 *  then an .xwa file.
 *
 * \param modeled  Flag indicating whether the sun position is to be
 *                 modeled or measured
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  sunPositionIsModeled(), setSolarModeled(), setSkyModeled()
 */
inline TDF::TdfStatus TdfEnvironment::setSunPositionModeled( bool modeled )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnvironment_setSunPositionModeled( vData, TaiBoolToInt( modeled ) ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setSkyModeled
 */
/*!
 * \brief  Sets the flag that indicates whether the sky temperature is
 *         to be modeled or measured
 *
 *  The sky temperature can be modeled or measured.
 *
 * \par NOTE
 *  The sky modeled setting is ignored if the environment type is
 *  not set to TdfEnvironment::Natural.
 *
 * \param modeled  Flag indicating whether the sky temperature is to be
 *                 modeled or measured
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  skyIsModeled(), setSolarModeled(), setSunPostionModeled()
 */
inline TDF::TdfStatus TdfEnvironment::setSkyModeled( bool modeled )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnvironment_setSkyModeled( vData, TaiBoolToInt( modeled ) ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setWeatherType
 */
/*!
 * \brief  Sets the type of weather data that is to be used
 *
 *  There are two different types of weather data that are supported,
 *  TdfEnvironment::Standard and TdfEnvironment::Spatial.
 *
 * \param type  Type of weather data that is being specified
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
inline TDF::TdfStatus TdfEnvironment::setWeatherType( TdfWeatherType type )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setWeatherType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setWeatherFile
 */
/*!
 * \brief  Sets the name and path of the weather file
 *
 *  The weather file is required to run with a natural environment.  It
 *  contains all the data needed to set up the model surroundings.
 *
 *  The weather file must be present and valid, or it will be rejected. The
 *  start and duration of the weather file will be obtained by reading the
 *  weather file. The file will be read during the execution of this function.
 *
 * \param fileName Name and path of the weather file to store.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setWeatherFile(const char *, double, double),
       weatherFile(), weatherStartTime()
 */
inline TDF::TdfStatus TdfEnvironment::setWeatherFile( const char* fileName )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setWeatherFile( vData, fileName ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setWeatherFile
 */
/*!
 * \brief  Sets the name and path of the weather file
 *
 *  The weather file is required to run with a natural environment.  It
 *  contains all the data needed to set up the model surroundings.
 *
 *  The weather file must be valid when the thermal solution is performed. The
 *  file will 'not' be read at the time this function is executed. The weather
 *  file is valid if it is a valid weather file type and the file is present
 *  when the thermal solution is perfomed.
 *
 *  The start time and duration will override any start/duration contained in the
 *  weather file. This function will not attempt to read the weather file to obtain
 *  the start and duration.
 *
 *  As of Tdf Library version 6.0, the user can specify a different date than
 *  the date stored in the weather file.
 *
 *  TimeStructToTimeStamp() (tdftime.h) can be used when specifying the start
 *  time of the weather file.
 *
 * \param fileName   Name and path of the weather file to store.
 * \param start      Start date to use for the weather data. This is the
 *                   number of seconds since Dec 31, 1899, 12:00 noon.
 * \param duration   Duration of the weather file. (seconds)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setWeatherFile(const char *), weatherFile(), weatherStartTime(),
       TimeStampToTimeStruct(), TimeStructToTimeStamp()
 */
inline TDF::TdfStatus TdfEnvironment::setWeatherFile( const char* fileName,
                                                      double start,
                                                      double duration )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnvironment_setWeatherFile1( vData, fileName, start, duration ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setUseWeatherFileAbsolutePath
 */
/*!
 * \brief  Sets the flag indicating whether the absolute path to the
 *         weather file is to be used.
 *
 *  If the weather file is specified with an absolute path, this flag
 *  indicates whether that path is to be used.
 *
 *  When the weather file is specified with an absolute path and this
 *  flag is set to false, the path to the weather file is ignored and the
 *  application looks in the model directory for the weather file.
 *
 *  When the weather file is specified with an absolute path and this
 *  flag is set to true, the application looks in the specified location
 *  for the weather file.
 *
 *  If the weather file is specified with a relative path (or no path at
 *  all), this flag is ignored and the application always looks relative
 *  to the model directory for the weather file.
 *
 * \param useAbsolute  Flag indicating whether the absolute path to the
 *                     weather file is to be used.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  useWeatherFileAbsolutePath(), setWeatherFile()
 */
inline TDF::TdfStatus TdfEnvironment::setUseWeatherFileAbsolutePath( bool useAbsolute )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnvironment_setUseWeatherFileAbsolutePath( vData, TaiBoolToInt( useAbsolute ) ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setDefaultTerrain
 */
/*!
 * \brief  Sets the default terrain for the model
 *
 * \param terrainData  Terrain to use for the default terrain.  This is
 *                     the terrain (background) that the model is in,
 *                     which is used for TdfEnvironment::Natural type
 *                     environments.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  defaultTerrain()
 */
inline TDF::TdfStatus TdfEnvironment::setDefaultTerrain( const TdfTerrainBase& terrainData )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnvironment_setDefaultTerrain( vData, terrainData.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::addSpatialWeatherFile
 */
/*!
 * \brief  Adds a spatial weather file to the list of spatial weather
 *         files stored in the environment data
 *
 *  This function attempts to read the weather file, and will fail if
 *  it cannot read it.
 *  Spatial weather files are only used when the weather type is set
 *  to TdfEnvironment::Spatial.
 *
 *  The use of spatial weather files is limited to the RadThermRT
 *  application.  All other applications will ignore the spatial weather
 *  settings.
 *
 * \param fileName  Name of the file to add.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  clearSpatialWeatherFiles(), spatialWeatherFile()
 */
inline TDF::TdfStatus TdfEnvironment::addSpatialWeatherFile( const char* fileName )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_addSpatialWeatherFile( vData, fileName ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::clearSpatialWeatherFiles
 */
/*!
 * \brief  Removes all the spatial weather files from the environment data
 *
 *  Spatial weather files are only used when the weather type is set
 *  to TdfEnvironment::Spatial.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addSpatialWeatherFile(), spatialWeatherFile()
 */
inline TDF::TdfStatus TdfEnvironment::clearSpatialWeatherFiles()
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_clearSpatialWeatherFiles( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setModelWeatherType
 */
/*!
 * \brief  Sets the model weather type
 *
 *  The model weather type indicates whether the weather for the model
 *  geometry is specified with the ground level weather, or if it is
 *  specified separately, at the model altitude.
 *
 * \param type  Model weather type to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  modelWeatherType(), setWeatherType()
 */
inline TDF::TdfStatus TdfEnvironment::setModelWeatherType( TdfModelWeatherType type )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setModelWeatherType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setEnvironAltitudeData
 */
/*!
 * \brief  Sets the environment altitude data
 *
 *  The environment altitude data is the specification of the weather data
 *  at the model altitude.  This data is not used unless the model weather
 *  type is set to TdfEnvironment::AtAltitude.
 *
 * \param envAlt  Model environment altitude data to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  environAltitudeData(), setModelWeatherType()
 */
inline TDF::TdfStatus TdfEnvironment::setEnvironAltitudeData( const TdfEnvironAltitude& envAlt )
{
  return static_cast<TDF::TdfStatus>(
    TdfEnvironment_setEnvironAltitudeData( vData, envAlt.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setSkyModelType()
 */
/*!
 * \brief  Sets the sky temperature model type to be used
 *
 *  The sky temperature model is used in natural environments.
 *  The Brunt-Gubler model is the default for v12.2 and on.
 *  The Centeno model was the default (and only model) prior to v12.2.
 *
 * \param skyModel  Sky Temperature model to store
 *                  TdfEnvironment::Centeno : Centeno Model
 *                  TdfEnvironment::Brunt   : Brunt-Gubler Model
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfEnvironment::setSkyModelType( TdfSkyModelType skyModel )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setSkyModelType( vData, skyModel ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::setSolarSpectrum
 */
/*!
 * \brief  Sets the spectral shape of the solar energy for a natural environment
 *
 *  The spectral solar energy is only used to compute the transmittance and
 *  reflectance properties of transparent parts in the thermal simulation.
 *
 * \param spectrum  Solar spectrum for the environment
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  solarSpectrum()
 */
inline TDF::TdfStatus TdfEnvironment::setSolarSpectrum( const TdfSolarSpectrum& spectrum )
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_setSolarSpectrum( vData, spectrum.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::latitude
 */
/*!
 * \brief  Retrieves the latitude
 *
 * \if CppDoc
 *   \param lat  Return value.  Latitude of the model, measured in degrees
 *               from the equator.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the latitude of the model, measured in degrees
 *            from the equator.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setLatitude(), longitude(), timeZone(), elevation()
 */
inline TDF::TdfStatus TdfEnvironment::latitude( double& lat ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_latitude( vData, &lat ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::longitude
 */
/*!
 * \brief  Retrieves the longitude
 *
 * \if CppDoc
 *   \param lon  Return value.  Longitude of the model, measured in degrees
 *               from the prime meridian.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the longitude of the model, measured in degrees from
 *            the prime meridian.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setLongitude(), latitude(), timeZone(), elevation()
 */
inline TDF::TdfStatus TdfEnvironment::longitude( double& lon ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_longitude( vData, &lon ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::utmPosition
 */
/*!
 * \brief  Retrieves the UTM position of the south-west corner of the
 *         model geometry
 *
 *
 * \if CppDoc
 *   \param zone       Return value.  UTM zone
 *   \param zoneBand   Return value.  UTM zone band
 *   \param easting    Return value.  UTM easting value, meters
 *   \param northing   Return value.  UTM northing value, meters
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [zone, zoneBand, easting, northing]
 *            - zone: UTM zone
 *            - zoneBand: UTM zone band
 *            - easting: UTM easting value, meters
 *            - northing: UTM northing value, meters
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setUtmPosition()
 */
inline TDF::TdfStatus TdfEnvironment::utmPosition( int& zone,
                                                   char& zoneBand,
                                                   double& easting,
                                                   double& northing ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfEnvironment_utmPosition( vData, &zone, &zoneBand, &easting, &northing ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::timeZone
 */
/*!
 * \brief  Retrieves the time zone offset from UTC (GMT)
 *
 * \if CppDoc
 *   \param tz   Return value.  Time zone offset from UTC (hours)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the time zone offset from UTC (hours)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTimeZone(), latitude(), longitude(), elevation()
 */
inline TDF::TdfStatus TdfEnvironment::timeZone( float& tz ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_timeZone( vData, &tz ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::elevation
 */
/*!
 * \brief  Retrieves the elevation above sea level
 *
 * \if CppDoc
 *   \param elev   Return value.  Elevation above sea level (meters)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the elevation above sea level (meters)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setElevation(), latitude(), longitude(), timeZone()
 */
inline TDF::TdfStatus TdfEnvironment::elevation( float& elev ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_elevation( vData, &elev ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::solarIsModeled
 */
/*!
 * \brief  Retrieves the flag indicating whether solar is modeled or measured
 *
 * \if CppDoc
 *   \param modeled  Return value.  True if solar is set to be modeled,
 *                   false if it is set to be measured.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns True if solar is set to be modeled, False if it is
 *            set to be measured.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSolarModeled(), skyIsModeled()
 */
inline TDF::TdfStatus TdfEnvironment::solarIsModeled( bool& modeled ) const
{
  int tmpModeled = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfEnvironment_solarIsModeled( vData, &tmpModeled ) );
  modeled = TaiIntToBool( tmpModeled );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::sunPositionIsModeled
 */
/*!
 * \brief  Retrieves the flag indicating whether sun position is modeled
 * 	   or measured.
 *
 * \if CppDoc
 *   \param modeled  Return value.  True if solar position is set to be
 *   	             modeled, false if it is set to be measured.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns True if solar position is set to be modeled, False
 *            if it is set to be measured.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSunPositionModeled(), skyIsModeled(), solarIsModeled()
 */
inline TDF::TdfStatus TdfEnvironment::sunPositionIsModeled( bool& modeled ) const
{
  int tmpModeled = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfEnvironment_sunPositionIsModeled( vData, &tmpModeled ) );
  modeled = TaiIntToBool( tmpModeled );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::skyIsModeled
 */
/*!
 * \brief  Retrieves the flag indicating whether the sky temperature
 *         is modeled or measured
 *
 * \if CppDoc
 *   \param modeled  Return value.  True if sky temperature is set to be
 *                   modeled, false if it is set to be measured.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return True if sky temperature is set to be modeled, False if it
 *           is set to be measured.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSkyModeled(), solarIsModeled()
 */
inline TDF::TdfStatus TdfEnvironment::skyIsModeled( bool& modeled ) const
{
  int tmpModeled = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfEnvironment_skyIsModeled( vData, &tmpModeled ) );
  modeled = TaiIntToBool( tmpModeled );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::weatherType
 */
/*!
 * \brief  Retrieves the type of weather data that is be used
 *
 *  There are two different types of weather data that are supported,
 *  TdfEnvironment::Standard and TdfEnvironment::Spatial.
 *
 * \if CppDoc
 *   \param type  Return value.  The type of weather data that has been
 *                specified.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the type of weather data that has been specified.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setWeatherType()
 */
inline TDF::TdfStatus TdfEnvironment::weatherType( TdfWeatherType& type ) const
{
  int localType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfEnvironment_weatherType( vData, &localType ) );
  type = static_cast<TdfWeatherType>( localType );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::weatherFile
 */
/*!
 * \brief  Retrieves the weather file name
 *
 *  This weather file is only used when the weather type is set to
 *  to TdfEnvironment::Standard.
 *
 * \return  Returns the weather file name
 *
 * \sa  setWeatherFile(), weatherStartTime()
 */
inline const char* TdfEnvironment::weatherFile() const
{
  return TdfEnvironment_weatherFile( vData );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::useWeatherFileAbsolutePath
 */
/*!
 * \brief  Retrieves the flag indicating whether an absolute path is used
 *         to find the weather file.
 *
 * \return  Returns true if the absolute path is to be used, false otherwise
 *
 * \sa  setUseWeatherFileAbsolutePath(), weatherFile()
 */
inline bool TdfEnvironment::useWeatherFileAbsolutePath() const
{
  return TaiIntToBool( TdfEnvironment_useWeatherFileAbsolutePath( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::weatherStartTime
 */
/*!
 * \brief  Retrieves the weather start time
 *
 *  The weather start time is the start date and time of the weather
 *  data in the weather file.  This parameter can be set to a value
 *  other than what is actually in the weather file, so the value that
 *  is used by the model can be accessed here.
 *
 * \if CppDoc
 *   \param start  Return value.  The weather start time.  This is the
 *                 number of seconds since Dec 31, 1899, 12:00 noon.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  The weather start time.  This is the number of seconds
 *            since Dec 31, 1899, 12:00 noon.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setWeatherFile()
 */
inline TDF::TdfStatus TdfEnvironment::weatherStartTime( double& start ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_weatherStartTime( vData, &start ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::defaultTerrain
 */
/*!
 * \brief  Retrieves the default terrain for the model
 *
 *  The default terrain is only used when the environment type is set
 *  to TdfEnvironment::Natural.
 *
 * \if CppDoc
 *   \param terrainData  Return value.  Terrain data used to describe the
 *                       default terrain.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the terrain data used to describe the default terrain.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setDefaultTerrain()
 */
inline TDF::TdfStatus TdfEnvironment::defaultTerrain( TdfTerrainBase& terrainData ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_defaultTerrain( vData, terrainData.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::validSpatialWeatherFileIndex
 */
/*!
 * \brief  Checks if the specified index into the list of spatial weather
 *         files is valid
 *
 * \param idx  Index to check
 *
 * \return  Returns true if the index is valid, false otherwise
 *
 * \sa  spatialWeatherFileCount(), spatialWeatherFile()
 */
inline bool TdfEnvironment::validSpatialWeatherFileIndex( int idx ) const
{
  return TaiIntToBool( TdfEnvironment_validSpatialWeatherFileIndex( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::spatialWeatherFileCount
 */
/*!
 * \brief  Retrieves the number of spatial weather files that are available
 *
 * \return  Returns the number of stored spatial weather files
 *
 * \sa  validSpatialWeatherFileIndex(), addSpatialWeatherFile(),
 *      spatialWeatherFile()
 */
inline int TdfEnvironment::spatialWeatherFileCount() const
{
  return TdfEnvironment_spatialWeatherFileCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::spatialWeatherFile
 */
/*!
 * \brief  Retrieves the indexed spatial weather file name
 *
 *  Spatial weather files are only used when the weather type is set
 *  to TdfEnvironment::Spatial.
 *
 * \param idx  The index of the spatial weather file to retrieve.  This
 *             index is checked with the
 *             TdfEnvironment::validSpatialWeatherFileIndex() function.
 *
 * \if CppDoc
 *   \return  Returns the file name.  If the index is invalid, or an
 *            error occurs, this will be a NULL pointer.
 * \elseif PyDoc
 *   \return  Returns the file name.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addSpatialWeatherFile(), clearSpatialWeatherFiles()
 */
inline const char* TdfEnvironment::spatialWeatherFile( int idx ) const
{
  return TdfEnvironment_spatialWeatherFile( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::modelWeatherType
 */
/*!
 * \brief  Retrieves the model weather type
 *
 * \if CppDoc
 *   \param type  Return value.  Stored model weather type.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the stored model weather type.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setModelWeatherType()
 */
inline TDF::TdfStatus TdfEnvironment::modelWeatherType( TdfModelWeatherType& type ) const
{
  int localType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfEnvironment_modelWeatherType( vData, &localType ) );
  type = static_cast<TdfModelWeatherType>( localType );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::environAltitudeData
 */
/*!
 * \brief  Retrieves the model environment altitude data
 *
 * \if CppDoc
 *   \param envAlt  Return value.  The stored model environment data.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfEnvironAltitude data for the environment.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setEnvironAltitudeData(), modelWeatherType()
 */
inline TDF::TdfStatus TdfEnvironment::environAltitudeData( TdfEnvironAltitude& envAlt ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_environAltitudeData( vData, envAlt.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::skyModelType
 */
/*!
 * \brief  Retrieves the Sky Temperature model used
 *
 * \if CppDoc
 *   \param skyModel  Return value.  The sky model being used.
 *                    TdfEnvironment::Centeno : Centeno Model
 *                    TdfEnvironment::Brunt   : Brunt-Gubler Model
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the sky model being used.
 *            - TdfEnvironment::Centeno : Centeno Model
 *            - TdfEnvironment::Brunt   : Brunt-Gubler Model
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfEnvironment::skyModelType( TdfSkyModelType& skyModel ) const
{
  int localType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfEnvironment_skyModelType( vData, &localType ) );
  skyModel = static_cast<TdfSkyModelType>( localType );
  return stat;
}

/*----------------------------------------------------------------------
 *  TdfEnvironment::solarSpectrum
 */
/*!
 * \brief  Retrieves the spectral shape of the solar energy for a
 *         natural environment
 *
 *  The spectral solar energy is only used to compute the transmittance and
 *  reflectance properties of transparent parts in the thermal simulation.
 *
 * \if CppDoc
 *   \param spectrum  Return value.  Solar spectrum for the environment.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfSolarSpectrum for the environment.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSolarSpectrum()
 */
inline TDF::TdfStatus TdfEnvironment::solarSpectrum( TdfSolarSpectrum& spectrum ) const
{
  return static_cast<TDF::TdfStatus>( TdfEnvironment_solarSpectrum( vData, spectrum.vData ) );
}


inline void TdfEnvironment::setInternalData( const EnvironmentData& envData,
                                             const TdfTerrainBase& terrain,
                                             const FileNameData& spatialFiles )
{
  TdfEnvironment_setInternalData( vData, &envData, terrain.vData, &spatialFiles );
}


inline TDF::TdfStatus TdfEnvironment::internalData( EnvironmentData& envData,
                                                    TdfTerrainBase& terrain,
                                                    FileNameData& spatialFiles ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfEnvironment_internalData( vData, &envData, terrain.vData, &spatialFiles ) );
}


/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif /* end #ifndef TAI_TDF_ENVIRONMENT_H */

/** @} */  // end of environmentgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  -------------------------------------------------------------------*/

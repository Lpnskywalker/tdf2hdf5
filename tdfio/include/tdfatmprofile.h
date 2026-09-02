/** @addtogroup environmentgroup
 *
 *  @{
 */

/*!
 *  \file  tdfatmprofile.h
 *  \brief Declaration of TdfAtmosphereProfile class.
 *
 *  This file contains the definition of the TdfAtmosphereProfile
 *  class, which is a data class that stores the data necessary to
 *  describe the vertical profile of the atmosphere.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2003  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ATMOSPHERE_PROFILE_H
#  define TAI_TDF_ATMOSPHERE_PROFILE_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfglobal.h"

#  include "tdfatmprofile-wrapper.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfAtmosphereLayerInternal;
class TdfAtmosphereProfileInternal;
class AtmosphereProfile;

/*!
 * \class TdfAtmosphereLayer
 * \brief Stores data to describe a single atmosphere layer
 *
 *  This data class stores the data that is required to describe a
 *  single layer in a vertical atmosphere profile.
 */
class TdfAtmosphereLayer : public TDF
{
public:
  TdfAtmosphereLayer();
  ~TdfAtmosphereLayer();
  TdfAtmosphereLayer( const TdfAtmosphereLayer& src );
  TdfAtmosphereLayer& operator=( const TdfAtmosphereLayer& src );

  TdfStatus setAltitude( float altitude );
  float altitude() const;

  TdfStatus setPressure( float pressure );
  float pressure() const;

  TdfStatus setTemperature( float temp );
  float temperature() const;

  TdfStatus setRelativeHumidity( float humid );
  float relativeHumidity() const;

private:
  friend class TdfAtmosphereProfile;
  friend class TdfAtmosphereProfileInternal;
  TdfAtmosphereLayerInternal* vData;
};


/*!
 * \class TdfAtmosphereProfile
 * \brief Describes the vertical profile of the atmosphere
 *
 *  Data class that describes the vertical profile of the atmosphere.
 */
class TdfAtmosphereProfile : public TDF
{
public:
  TdfAtmosphereProfile();
  virtual ~TdfAtmosphereProfile();
  TdfAtmosphereProfile( const TdfAtmosphereProfile& src );
  TdfAtmosphereProfile& operator=( const TdfAtmosphereProfile& src );

  TdfStatus addLayer( const TdfAtmosphereLayer& layer );
  TdfStatus changeLayer( int layerIdx, const TdfAtmosphereLayer& newLayer );
  TdfStatus removeLayer( int layerIdx );
  TdfStatus layer( int layerIdx, TdfAtmosphereLayer& layer ) const;
  int numberOfLayers() const;
  bool validLayerIndex( int layerIdx ) const;

protected:
  void setInternalData( const AtmosphereProfile& atmProfile );
  void internalData( AtmosphereProfile& atmProfile ) const;

private:
  friend class TdfIO;
  friend class TdfEnvironAltitude;
  friend class TdfTest;

  TdfAtmosphereProfileInternal* vData;
};

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::TdfAtmosphereLayer
 */
/*!
 * \brief  Default constructor
 *
 *  Initializes the data with the following default settings:
 *  <table>
 *   <tr><td> Altitude          </td> <td> 0 m                 </td></tr>
 *   <tr><td> Pressure          </td> <td> 1013 millibars      </td></tr>
 *   <tr><td> Temperature       </td> <td> 293.15 K (20 deg C) </td></tr>
 *   <tr><td> Relative Humidity </td> <td> 50 %                </td></tr>
 *  </table>
 *
 * \sa  TdfAtmosphereLayer(const TdfAtmosphereLayer &), ~TdfAtmosphereLayer()
 */
inline TdfAtmosphereLayer::TdfAtmosphereLayer()
{
  vData = TdfAtmosphereLayer_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::~TdfAtmosphereLayer
 */
/*!
 * \brief  Destructor
 *
 * \sa  ~TdfAtmosphereLayer(), TdfAtmosphereLayer(const TdfAtmosphereLayer &)
 */
inline TdfAtmosphereLayer::~TdfAtmosphereLayer()
{
  TdfAtmosphereLayer_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::TdfAtmosphereLayer
 */
/*!
 * \brief  Copy constructor
 *
 * \param src  Instance of class to copy data from
 *
 * \sa  TdfAtmosphereLayer(), ~TdfAtmosphereLayer(), operator=()
 */
inline TdfAtmosphereLayer::TdfAtmosphereLayer( const TdfAtmosphereLayer& src )
{
  vData = TdfAtmosphereLayer_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  Instance of class to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfAtmosphereLayer(const TdfAtmosphereLayer &)
 */
inline TdfAtmosphereLayer& TdfAtmosphereLayer::operator=( const TdfAtmosphereLayer& src )
{
  TdfAtmosphereLayer_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::setAltitude
 */
/*!
 * \brief  Sets the altitude of the atmosphere layer
 *
 * \param altitude  Altitude of atmosphere layer, meters

 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa  altitude(), setPressure(), setTemperature(), setRelativeHumidity()
 */
inline TDF::TdfStatus TdfAtmosphereLayer::setAltitude( float altitude )
{
  return static_cast<TDF::TdfStatus>( TdfAtmosphereLayer_setAltitude( vData, altitude ) );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::altitude
 */
/*!
 * \brief  Retrieves the altitude of the atmosphere layer
 *
 * \return  Returns the atmosphere layer altitude, meters
 *
 * \sa  setAltitude(), pressure(), temperature(), relativeHumidity()
 */
inline float TdfAtmosphereLayer::altitude() const
{
  return TdfAtmosphereLayer_altitude( vData );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::setPressure
 */
/*!
 * \brief  Sets the barometric pressure of the atmosphere layer
 *
 * \param pressure  Pressure of the atmosphere layer, millibars
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa  pressure(), setAltitude(), setTemperature(), setRelativeHumidity()
 */
inline TDF::TdfStatus TdfAtmosphereLayer::setPressure( float pressure )
{
  return static_cast<TDF::TdfStatus>( TdfAtmosphereLayer_setPressure( vData, pressure ) );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::pressure
 */
/*!
 * \brief  Retrieves the barometric pressure of the atmosphere layer
 *
 * \return  Returns the pressure of the atmosphere layer, millibars
 *
 * \sa  setPressure(), altitude(), temperature(), relativeHumidity()
 */
inline float TdfAtmosphereLayer::pressure() const
{
  return TdfAtmosphereLayer_pressure( vData );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::setTemperature
 */
/*!
 * \brief  Sets the temperature of the atmosphere layer
 *
 * \param temp  Temperature of the atmosphere layer, Kelvin
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa  temperature(), setAltitude(), setPressure(), setRelativeHumidity()
 */
inline TDF::TdfStatus TdfAtmosphereLayer::setTemperature( float temp )
{
  return static_cast<TDF::TdfStatus>( TdfAtmosphereLayer_setTemperature( vData, temp ) );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::temperature
 */
/*!
 * \brief  Retrieves the temperature of the atmosphere layer
 *
 * \return  Returns the atmosphere layer temperature, Kelvin
 *
 * \sa  setTemperature(), altitude(), pressure(), relativeHumidity()
 */
inline float TdfAtmosphereLayer::temperature() const
{
  return TdfAtmosphereLayer_temperature( vData );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::setRelativeHumidity
 */
/*!
 * \brief  Sets the relative humidity of the atmosphere layer
 *
 * \param humid  Relative humidity of the atmosphere layer, percent [0 - 100]
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa  relativeHumidity(), setAltitude(), setPressure(), setTemperature()
 */
inline TDF::TdfStatus TdfAtmosphereLayer::setRelativeHumidity( float humid )
{
  return static_cast<TDF::TdfStatus>( TdfAtmosphereLayer_setRelativeHumidity( vData, humid ) );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereLayer::relativeHumidity
 */
/*!
 * \brief  Retrieves the relative humidity of the atmosphere layer
 *
 * \return  Returns the relative humidity, percent
 *
 * \sa  setRelativeHumidity(), altitude(), pressure(), temperature()
 */
inline float TdfAtmosphereLayer::relativeHumidity() const
{
  return TdfAtmosphereLayer_relativeHumidity( vData );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereProfile::TdfAtmosphereProfile
 */
/*!
 * \brief  Default constructor
 *
 *  Creates an empty atmosphere profile data set, with a single layer
 *  that contains the data specified in the TdfAtmosphereLayer default
 *  constructor.
 *
 * \sa  TdfAtmosphereProfile(const TdfAtmosphereProfile &)
 * \sa  ~TdfAtmosphereProfile()
 */
inline TdfAtmosphereProfile::TdfAtmosphereProfile()
{
  vData = TdfAtmosphereProfile_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereProfile::~TdfAtmosphereProfile
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfAtmosphereProfile()
 * \sa  TdfAtmosphereProfile(const TdfAtmosphereProfile &)
 */
inline TdfAtmosphereProfile::~TdfAtmosphereProfile()
{
  TdfAtmosphereProfile_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereProfile::TdfAtmosphereProfile
 */
/*!
 * \brief  Copy constructor
 *
 * \param src  Instance of class to copy data from
 *
 * \sa  TdfAtmosphereProfile(), ~TdfAtmosphereProfile(), operator=()
 */
inline TdfAtmosphereProfile::TdfAtmosphereProfile( const TdfAtmosphereProfile& src )
{
  vData = TdfAtmosphereProfile_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereProfile::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  Instance of class to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfAtmosphereProfile(const TdfAtmosphereProfile &)
 */
inline TdfAtmosphereProfile& TdfAtmosphereProfile::operator=( const TdfAtmosphereProfile& src )
{
  TdfAtmosphereProfile_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereProfile::addLayer
 */
/*!
 * \brief  Adds a layer to the vertical atmosphere profile
 *
 *  Adds the specified layer to the vertical atmosphere profile.
 *  The order that the layers are added does not matter, as it will be
 *  sorted using the altitude.
 *
 * \param layer  Layer data to add to the vertical atmosphere profile
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa  changeLayer(), removeLayer(), layer(),
 *      numberOfLayers(), validLayerIndex()
 */
inline TDF::TdfStatus TdfAtmosphereProfile::addLayer( const TdfAtmosphereLayer& layer )
{
  return static_cast<TDF::TdfStatus>( TdfAtmosphereProfile_addLayer( vData, layer.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereProfile::changeLayer
 */
/*!
 * \brief  Changes the indexed atmosphere layer
 *
 *  Changes the specified layer to contain the specified layer data.
 *  Note that the index does not necessarily correspond to the order of
 *  layer addition, because the layers are sorted by altitude as they
 *  are added.
 *
 * \param layerIdx  Index of the layer to change.  If this index is out
 *                  of range, nothing is done.
 * \param newLayer  Layer data to use in place of the current data.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa  addLayer(), removeLayer(), layer(),
 *      numberOfLayers(), validLayerIndex()
 */
inline TDF::TdfStatus TdfAtmosphereProfile::changeLayer( int layerIdx,
                                                         const TdfAtmosphereLayer& newLayer )
{
  return static_cast<TDF::TdfStatus>(
    TdfAtmosphereProfile_changeLayer( vData, layerIdx, newLayer.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereProfile::removeLayer
 */
/*!
 * \brief  Removes the indexed layer from the profile
 *
 * \param layerIdx  Index of the layer to remove.  If this index is out
 *                  of range, nothing is done.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa  addLayer(), changeLayer(), layer(),
 *      numberOfLayers(), validLayerIndex()
 */
inline TDF::TdfStatus TdfAtmosphereProfile::removeLayer( int layerIdx )
{
  return static_cast<TDF::TdfStatus>( TdfAtmosphereProfile_removeLayer( vData, layerIdx ) );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereProfile::layer
 */
/*!
 * \brief  Retrieves the indexed layer
 *
 * \param layerIdx  Index of the layer to retrieve.  If this index is out
 *                  of range, nothing is done.
 *
 * \if CppDoc
 *   \param layer     Return value.  The data from the indexed layer is
 *                    copied into this data class.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns TdfAtmosphereLayer containing the data from the
 *           indexed layer.
 *
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa  addLayer(), changeLayer(), removeLayer(),
 *      numberOfLayers(), validLayerIndex()
 */
inline TDF::TdfStatus TdfAtmosphereProfile::layer( int layerIdx, TdfAtmosphereLayer& layer ) const
{
  return static_cast<TDF::TdfStatus>( TdfAtmosphereProfile_layer( vData, layerIdx, layer.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereProfile::numberOfLayers
 */
/*!
 * \brief  Retrieves the number of layers in the atmosphere profile
 *
 * \return  Returns the number of layers in the profile
 *
 * \sa  addLayer(), removeLayer(), validLayerIndex()
 */
inline int TdfAtmosphereProfile::numberOfLayers() const
{
  return TdfAtmosphereProfile_numberOfLayers( vData );
}

/*----------------------------------------------------------------------
 *  TdfAtmosphereProfile::validLayerIndex
 */
/*!
 * \brief  Checks to see if the specified layer index is valid
 *
 * \param layerIdx  Index to check
 *
 * \return  Returns true if the index is in range, false otherwise
 *
 * \sa  numberOfLayers()
 */
inline bool TdfAtmosphereProfile::validLayerIndex( int layerIdx ) const
{
  return TaiIntToBool( TdfAtmosphereProfile_validLayerIndex( vData, layerIdx ) );
}

inline void TdfAtmosphereProfile::setInternalData( const AtmosphereProfile& atmProfile )
{
  TdfAtmosphereProfile_setInternalData( vData, &atmProfile );
}

inline void TdfAtmosphereProfile::internalData( AtmosphereProfile& atmProfile ) const
{
  TdfAtmosphereProfile_internalData( vData, &atmProfile );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_ATMOSPHERE_PROFILE_H */
/** @} */  // end of environmentgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

/** @addtogroup spectral
 *
 *  @{
 */

/*!
 *  \file  tdfdirectionalsky.h
 *
 *  \brief Definition of the TdfDirectionalSky class.
 *
 *  This file contains the definition of the TdfDirectionalSky
 *  class, which is a data class provided for accessing directional
 *  sky radiances based on some directional sky model and the division
 *  of the sky dome into some grid.
 */

/*---------------------------------------------------------------------------
  Copyright (C)  2007  ThermoAnalytics, Inc.
  ---------------------------------------------------------------------------*/

#ifndef TAI_TDF_DIRECTIONALSKY_H
#  define TAI_TDF_DIRECTIONALSKY_H

/*---------------------------------------------------------------------------
  standard includes
  ---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------
  non-standard includes
  ---------------------------------------------------------------------------*/

#  include "tdfbase.h"
#  include "tdfdirectionalsky-wrapper.h"
#  include "tdfskyviewfactors.h"

/*---------------------------------------------------------------------------
  public #defines, enums, etc.
  ---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  ---------------------------------------------------------------------------*/
class TdfDirectionalSkyInternal;

/*!
 * \class TdfDirectionalSky
 * \brief A class provided for handling directional sky radiances.
 *
 * A class provided for accessing directional sky radiances based on
 * some directional sky model and the division of the sky dome into
 * a grid.
 * NOTE: Neither copy consructor nor assigment operator have been implemented.
 */
class TdfDirectionalSky : public TDF
{
public:
  TdfDirectionalSky();
  ~TdfDirectionalSky();

private:  // DISABLED items
  TdfDirectionalSky( const TdfDirectionalSky& src );
  TdfDirectionalSky& operator=( const TdfDirectionalSky& src );

public:
  TdfStatus initializeTdfDirectionalSky( const TdfSkyGridViewFactors& skyGrid,
                                         const char* tpxClearFilename,
                                         const char* tpxCloudyFilename,
                                         unsigned int lowerWavenumber,
                                         unsigned int upperWavenumber,
                                         unsigned int wavenumberIncrement,
                                         float modelHeading,
                                         float sunEastDirection,
                                         float sunNorthDirection,
                                         float sunUpDirection,
                                         float probabilityClearLos );

  TdfStatus getSolarSpectralIrradiance( int wavenumberIndex, float& irradiance ) const;

  TdfStatus getSkySpectralRadiance( int skyGrid0BasedIndex,
                                    int wavenumberIndex,
                                    float& radiance ) const;

private:
  friend class TdfIO;

private:
  TdfDirectionalSkyInternal* vData;
};


/*---------------------------------------------------------------------------
  inline function implementations
  ---------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------
 *  TdfDirectionalSky::TdfDirectionalSky
 */
/*!
 * \brief  Default constructor
 *
 * \sa ~TdfDirectionalSky()
 */
inline TdfDirectionalSky::TdfDirectionalSky()
{
  vData = TdfDirectionalSky_Constructor();
}

/*---------------------------------------------------------------------------
 *  TdfDirectionalSky::~TdfDirectionalSky
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfDirectionalSky()
 */
inline TdfDirectionalSky::~TdfDirectionalSky()
{
  TdfDirectionalSky_Destructor( vData );
}

/*---------------------------------------------------------------------------
 *  TdfDirectionalSky::initializeTdfDirectionalSky()
 */
/*!
 * \brief Use Modtran "tp7" files & sky grid to initialize directional sky.
 *
 * \param skyGrid
 * \param tpxClearFilename  Filename of Modtran tp7  for Clear part of sky
 * \param tpxCloudyFilename Filename of Modtran tp7  for Cloudy part of sky
 * \param lowerWavenumber   Band low  wavenumber in 1/cm
 * \param upperWavenumber   Band high wavenumber in 1/cm
 * \param wavenumberIncrement Wavenumber increment. Currently only 1 and
 *                          5 1/cm are supported.
 * \param modelHeading      The heading of the object.
 *                         (degrees - measured clockwise from North)
 * \param sunEastDirection  East component of vector from model to Sun
 * \param sunNorthDirection North component of vector from model to Sun
 * \param sunUpDirection    Upward component of vector from model to Sun
 * \param probabilityClearLos  Probablility of a clear line of sight in range
 *                             of 0.0 to 1.0
 *
 * \if CppDoc
 *   \return If successful Returns TDF::Success; otherwise  TDF::Failure
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \warning This function may print error messages to stderr.
 */
inline TDF::TdfStatus TdfDirectionalSky::initializeTdfDirectionalSky(
  const TdfSkyGridViewFactors& skyGrid,
  const char* tpxClearFilename,
  const char* tpxCloudyFilename,
  unsigned int lowerWavenumber,
  unsigned int upperWavenumber,
  unsigned int wavenumberIncrement,
  float modelHeading,
  float sunEastDirection,
  float sunNorthDirection,
  float sunUpDirection,
  float probabilityClearLos )
{
  return static_cast<TDF::TdfStatus>(
    TdfDirectionalSky_initializeTdfDirectionalSky( vData,
                                                   skyGrid.vData,
                                                   tpxClearFilename,
                                                   tpxCloudyFilename,
                                                   lowerWavenumber,
                                                   upperWavenumber,
                                                   wavenumberIncrement,
                                                   modelHeading,
                                                   sunEastDirection,
                                                   sunNorthDirection,
                                                   sunUpDirection,
                                                   probabilityClearLos ) );
}


/*---------------------------------------------------------------------
 *       TdfDirectionalSky::getSolarSpectralIrradiance()
 */
/*!
 * \brief Retrieves the solar spectral irradiance.
 *
 * \param wavenumberIndex  Index of the wave number.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the irradiance value of the corresponding wave number, in W/m^2.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfDirectionalSky::getSolarSpectralIrradiance( int wavenumberIndex,
                                                                     float& irradiance ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfDirectionalSky_getSolarSpectralIrradiance( vData, wavenumberIndex, &irradiance ) );
}

/*---------------------------------------------------------------------
 *       TdfDirectionalSky::getSkySpectralRadiance()
 */
/*!
 * \brief Retrieves the sky spectral radiance.
 *
 * \param skyGrid0BasedIndex  0-based index of a sky grid.
 * \param wavenumberIndex  Index of the wave number.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the radiance value, in W/m^2.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfDirectionalSky::getSkySpectralRadiance( int skyGrid0BasedIndex,
                                                                 int wavenumberIndex,
                                                                 float& radiance ) const
{
  return static_cast<TDF::TdfStatus>( TdfDirectionalSky_getSkySpectralRadiance( vData,
                                                                                skyGrid0BasedIndex,
                                                                                wavenumberIndex,
                                                                                &radiance ) );
}

/*---------------------------------------------------------------------------
  public global variable references
  ---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------
  public function prototypes
  ---------------------------------------------------------------------------*/

#endif /* end #ifndef TAI_TDF_DIRECTIONALSKY_H */

/** @} */  // end of spectral
/*---------------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  ---------------------------------------------------------------------------*/

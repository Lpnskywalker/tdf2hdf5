/** @addtogroup spectral
 *
 *  @{
 */

/*!
 *  \file  tdfskyviewfactors.h
 *
 *  \brief Definition of the TdfSkyGridViewFactors class.
 *
 *  This file contains the definition of the TdfSkyGridViewFactors
 *  class, which is a data class provided for accessing directional
 *  sky "grid" view factors and info on the sky grid.
 */

/*---------------------------------------------------------------------------
  Copyright (C)  2006  ThermoAnalytics, Inc.
  ---------------------------------------------------------------------------*/

#ifndef TAI_TDF_SKY_VIEW_FACTORS_H
#  define TAI_TDF_SKY_VIEW_FACTORS_H

/*---------------------------------------------------------------------------
  standard includes
  ---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------
  non-standard includes
  ---------------------------------------------------------------------------*/

#  include "tdfio.h"
#  include "tdfskyviewfactors-wrapper.h"

/*---------------------------------------------------------------------------
  public #defines, enums, etc.
  ---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  ---------------------------------------------------------------------------*/

class TdfSkyGridViewFactorsInternal;

/*!
 * \class TdfSkyGridViewFactors
 * \brief Data class for the accessing sky grid and view factor data.
 *
 * This class, after reading a vfs (view factor) file, will hold data
 * on the directional sky "grid" and sky grid view factors. It is NOT
 * (as originally designed) intended to modify or to write sky view
 * factors. It provides read only access to sky grid view factors.
 */
class TdfSkyGridViewFactors : public TDF
{
public:
  TdfSkyGridViewFactors( const TdfIO& tdfio );
  virtual ~TdfSkyGridViewFactors();

  // Read Sky Grid view factors from vfs file
  TdfStatus readSkyGridViewFactors( const char* vfsFilename );

  int gridCount() const;

  bool validGridIndex( int skyGrid0BasedIndex ) const;

  TdfStatus azimuth( int skyGrid0BasedIndex, float& azim ) const;

  TdfStatus zenith( int skyGrid0BasedIndex, float& zen ) const;

  TdfStatus solidAngle( int skyGrid0BasedIndex, float& solidAng ) const;

  int skyGridViewFactorCount( int hardBodyPatchId, TDF::TdfFace face ) const;

  TdfStatus skyGridViewFactor( int hardBodyPatchId,      // [IN]
                               TDF::TdfFace face,        // [IN]
                               int index0Based,          // [IN]
                               int& skyGrid0BasedIndex,  // [OUT}
                               float& vf                 // [OUT}
  ) const;

  friend class TdfDirectionalSky;
  friend class TdfSkyViewFactorsTest;

private:  // function
  class GriddedDomeVf& griddedDome() const;

private:
  TdfSkyGridViewFactorsInternal* vData;

private:                    // DISABLED
  TdfSkyGridViewFactors();  // Disabled default constructor
  TdfSkyGridViewFactors( const TdfSkyGridViewFactors& src );
  TdfSkyGridViewFactors& operator=( const TdfSkyGridViewFactors& src );
};


/*---------------------------------------------------------------------------
  inline function implementations
  ---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------
 *  TdfSkyGridViewFactors::TdfSkyGridViewFactors
 */
/*!
 * \brief Constructor
 *
 * \param tdfio  TdfIO instance that defines the model from which to retrieve
 *               view factors
 *
 * \sa ~TdfSkyGridViewFactors()
 */
inline TdfSkyGridViewFactors::TdfSkyGridViewFactors( const TdfIO& tdfio )
{
  vData = TdfSkyGridViewFactors_Constructor( tdfio.vData );
}

/*---------------------------------------------------------------------------
 *  TdfSkyGridViewFactors::~TdfSkyGridViewFactors
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfSkyGridViewFactors()
 */
inline TdfSkyGridViewFactors::~TdfSkyGridViewFactors()
{
  TdfSkyGridViewFactors_Destructor( vData );
}

/*---------------------------------------------------------------------------
 *  TdfSkyGridViewFactors::readSkyGridViewFactors
 */
/*!
 * \brief Read Sky Grid view factors from a model's vfs file.
 *
 *  Read Sky Grid view factors from a model's vfs file. If these view
 *  factors (and data on the sky dome partitioning) are to be used in
 *  conjunction with a tdf model, it is the TdfIO user's responsibility
 *  to use the vfs file that goes with the tdf of interest.
 *
 * \param vfsFilename Filename (including path) to TaiTherm view factor file
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfSkyGridViewFactors::readSkyGridViewFactors( const char* vfsFilename )
{
  return static_cast<TDF::TdfStatus>(
    TdfSkyGridViewFactors_readSkyGridViewFactors( vData, vfsFilename ) );
}

/*---------------------------------------------------------------------------
 *  TdfSkyGridViewFactors::gridCount
 */
/*!
 * \brief Returns the number of grids the sky dome contains
 */
inline int TdfSkyGridViewFactors::gridCount() const
{
  return TdfSkyGridViewFactors_gridCount( vData );
}

/*---------------------------------------------------------------------------
 *  TdfSkyGridViewFactors::validGridIndex
 */
/*!
 * \brief Returns true is the grid index is valid [0..nGrid)
 *
 * \param skyGrid0BasedIndex  0-based index of a sky grid
 *
 * \return true if the grid index is valid
 */
inline bool TdfSkyGridViewFactors::validGridIndex( int skyGrid0BasedIndex ) const
{
  return TaiIntToBool( TdfSkyGridViewFactors_validGridIndex( vData, skyGrid0BasedIndex ) );
}

/*---------------------------------------------------------------------------
 *  TdfSkyGridViewFactors::azimuth
 */
/*!
 * \brief Returns the azimuth in degrees near the center of the indexed grid
 *
 *  Returns the azimuth near the center of the indexed grid. The angle is
 *  measured clockwise from the model's x-axis in the range of  0.0 to
 *  360.0 degrees.
 *
 * \param skyGrid0BasedIndex  0-based index of a sky grid.
 *
 * \if CppDoc
 *   \param azimuth  Return value. Azimuth in degrees, if successful.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns azimuth in degrees.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa zenith() solidAngle()
 */
inline TDF::TdfStatus TdfSkyGridViewFactors::azimuth( int skyGrid0BasedIndex, float& azimuth ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfSkyGridViewFactors_azimuth( vData, skyGrid0BasedIndex, &azimuth ) );
}

/*---------------------------------------------------------------------------
 *  TdfSkyGridViewFactors::zenith
 */
/*!
 * \brief Returns the zenith in degrees near the center of the indexed grid
 *
 * Returns the zenith near the center of the indexed grid. The angle is
 * measured down from the local vertical (model coordinate system's z-axis)
 * in the range of 0.0 to 180.0 degrees.
 *
 * \param skyGrid0BasedIndex  0-based index of a sky grid
 *
 *
 * \if CppDoc
 *   \param zenith  Return value. Zenith angle in degrees, if successful
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns zenith angle in degrees.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  azimuth() solidAngle()
 */
inline TDF::TdfStatus TdfSkyGridViewFactors::zenith( int skyGrid0BasedIndex, float& zenith ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfSkyGridViewFactors_zenith( vData, skyGrid0BasedIndex, &zenith ) );
}

/*---------------------------------------------------------------------------
 *  TdfSkyGridViewFactors::solidAngle
 */
/*!
 * \brief Returns the solid angle in steradians subtended by indexed grid
 *
 * \param skyGrid0BasedIndex  0-based index of a sky grid
 *
 * \if CppDoc
 *   \param solidAng  Return value. Solid angle in steradians, if successful.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns solid angle in steradians.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  azimuth() zenith()
 */
inline TDF::TdfStatus TdfSkyGridViewFactors::solidAngle( int skyGrid0BasedIndex,
                                                         float& solidAng ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfSkyGridViewFactors_solidAngle( vData, skyGrid0BasedIndex, &solidAng ) );
}

/*---------------------------------------------------------------------------
 *  TdfSkyGridViewFactors::skyGridViewFactorCount
 */
/*!
 * \brief Returns the number of sky grid view factors > 0.0 for the given
 *        patch ID.
 *
 * \param hardBodyPatchId hard body (or background with geometry) patch ID
 * \param face            TDF::Front or TDF::Back
 *
 * \sa skyGridViewFactor()
 */
inline int TdfSkyGridViewFactors::skyGridViewFactorCount( int hardBodyPatchId,
                                                          TDF::TdfFace face ) const
{
  return TdfSkyGridViewFactors_skyGridViewFactorCount( vData, hardBodyPatchId, face );
}

/*---------------------------------------------------------------------------
 *  TdfSkyGridViewFactors::skyGridViewFactor
 */
/*!
 * \brief Returns the index_th sky grid index and view factor for the given
 *        hard body patch ID
 *
 * \param hardBodyPatchId hard body (or background with geometry) patch ID
 * \param face            TDF::Front or TDF::Back
 * \param index0Based     a 0-based index of sky view factors for the given
 *                        patch ID in the range of 0 to
 *                        skyGridViewFactorCount(patchID,face) - 1
 *
 * \if CppDoc
 *   \param skyGrid0BasedIndex  Returns with the 0-based index of the sky grid
 *                              that acts as the "receiver" for the returned view
 *                              factor. If the index is out of range, returns with
 *                              value -1
 *   \param vf                  Returns with the view factor (or 0.0f);
 *
 *   \return                Success or Failure if the hardBodyPatchId or
 *                          view factor index is out of range.
 *
 * \elseif PyDoc
 *   \return  Returns a list [skyGrid0BasedIndex, vf].
 *            - skyGrid0BasedIndex: the 0-based index of the sky grid
 *                                  that acts as the "receiver" for the returned view
 *                                  factor. If the index is out of range, returns with
 *                                  value -1.
 *            - vf: the view factor (or 0.0f).
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa skyGridViewFactorCount()
 */
inline TDF::TdfStatus TdfSkyGridViewFactors::skyGridViewFactor( int hardBodyPatchId,
                                                                TDF::TdfFace face,
                                                                int index0Based,
                                                                int& skyGrid0BasedIndex,
                                                                float& vf ) const
{
  return static_cast<TDF::TdfStatus>( TdfSkyGridViewFactors_skyGridViewFactor( vData,
                                                                               hardBodyPatchId,
                                                                               face,
                                                                               index0Based,
                                                                               &skyGrid0BasedIndex,
                                                                               &vf ) );
}

inline GriddedDomeVf& TdfSkyGridViewFactors::griddedDome() const
{
  return *TdfSkyGridViewFactors_griddedDome( vData );
}

/*---------------------------------------------------------------------------
  public global variable references
  ---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------
  public function prototypes
  ---------------------------------------------------------------------------*/

#endif /* end #ifndef TAI_TDF_SKY_VIEW_FACTORS_H */

/** @} */  // end of spectral
/*---------------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  ---------------------------------------------------------------------------*/

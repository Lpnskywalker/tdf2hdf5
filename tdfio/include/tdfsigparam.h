/** @addtogroup solvergroup
 *
 *  @{
 */

/*!
 *  \file  tdfsigparam.h
 *  \brief Definition of TdfSigSolutionParam class.
 *
 *  This file contains the definition of the TdfSigSolutionParam
 *  class, which is a data class needed for setting/retrieving the
 *  signature solver parameters to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_SIG_SOLN_PARAM_H
#  define TAI_TDF_SIG_SOLN_PARAM_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfsigparam-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfSigSolutionParamInternal;
class SignatureParamData;

/*!
 * \class TdfSigSolutionParam
 * \brief Data class for signature solution parameters
 *
 *  This data class contains all the information needed for setting
 *  up the signature solution parameters in the Tdf file.  The list
 *  of times and radiance bands can be set and retrieved here.
 */
class TdfSigSolutionParam : public TDF
{
public:
  TdfSigSolutionParam();
  TdfSigSolutionParam( const TdfSigSolutionParam& src );
  ~TdfSigSolutionParam();
  TdfSigSolutionParam& operator=( const TdfSigSolutionParam& src );

  TdfStatus addRadianceBand( float waveLen1, float waveLen2, unsigned int wavenumberIncrement = 5 );
  TdfStatus removeRadianceBand( int radBandIndex );
  TdfStatus setRadianceBandIncrement( int radBandIndex, unsigned int wavenumberIncrement );

  TdfStatus radianceBand( int radBandIndex, float& waveLen1, float& waveLen2 ) const;
  TdfStatus getRadianceBand( int radBandIndex,
                             float& waveLen1,
                             float& waveLen2,
                             unsigned int& wavenumIncrem ) const;
  TdfStatus radianceBand( int radBandIndex,
                          float& waveLen1,
                          float& waveLen2,
                          unsigned int& wavenumIncrem ) const;
  int numberOfRadianceBands() const;
  bool validRadianceBandIndex( int radBandIndex ) const;

  TdfStatus addSolutionTime( double time );
  TdfStatus removeSolutionTime( int solnTimeIndex );
  TdfStatus solutionTime( int solnTimeIndex, double& time ) const;
  int numberOfSolutionTimes() const;
  bool validSolutionTimeIndex( int solnTimeIndex ) const;

  TdfStatus selectAllAvailableTimes( bool all );
  bool allAvailableTimesSelected() const;

private:
  friend class TdfIO;

  void setInternalData( const SignatureParamData& param );
  const SignatureParamData& internalData() const;

private:
  TdfSigSolutionParamInternal* vData;
};

/*--------------------------------------------------------------------
  inline function implementation
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::TdfSigSolutionParam
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs an empty class, with no data in it.
 *
 * \sa  TdfSigSolutionParam(const TdfSigSolutionParam &), ~TdfSigSolutionParam()
 */
inline TdfSigSolutionParam::TdfSigSolutionParam()
{
  vData = TdfSigSolutionParam_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::TdfSigSolutionParam
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfSigSolutionParam(), ~TdfSigSolutionParam(), operator=()
 */
inline TdfSigSolutionParam::TdfSigSolutionParam( const TdfSigSolutionParam& src )
{
  vData = TdfSigSolutionParam_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::~TdfSigSolutionParam
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfSigSolutionParam(), TdfSigSolutionParam(const TdfSigSolutionParam &)
 */
inline TdfSigSolutionParam::~TdfSigSolutionParam()
{
  TdfSigSolutionParam_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  This function overwrites the class member data with the data from
 *  the specified class.
 *
 * \param src  Instance of the class to copy from
 *
 * \return  Returns the dereferenced `this' pointer.
 *
 * \sa  TdfSigSolutionParam(const TdfSigSolutionParam &)
 */
inline TdfSigSolutionParam& TdfSigSolutionParam::operator=( const TdfSigSolutionParam& src )
{
  TdfSigSolutionParam_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::addRadianceBand
 */
/*!
 * \brief  Adds a new radiance band to the signature solution parameter data
 *
 *  This function adds a radiance band to the signature solution
 *  parameters.  Radiance bands are expected in units of microns.
 *
 * \param waveLen1  Lower wavelength of the radiance band, in microns.
 * \param waveLen2  Upper wavelength of the radiance band, in microns.
 * \param wavenumberIncrement Wavenumber increment in cm^-1.
 *                            This parameter may not affect signature
 *                            results at the present time.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  getRadianceBand(), removeRadianceBand(), addSolutionTime()
 */
inline TDF::TdfStatus TdfSigSolutionParam::addRadianceBand( float waveLen1,
                                                            float waveLen2,
                                                            unsigned int wavenumberIncrement )
{
  return static_cast<TDF::TdfStatus>(
    TdfSigSolutionParam_addRadianceBand( vData, waveLen1, waveLen2, wavenumberIncrement ) );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::removeRadianceBand
 */
/*!
 * \brief  Removes the indexed radiance band from the data
 *
 *  This function eliminates the specified radiance band from the data
 *  structure.  If the index is out of range, nothing is done.
 *
 * \param radBandIndex  Index of the radiance band to remove
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  addRadianceBand(), getRadianceBand(), removeSolutionTime()
 */
inline TDF::TdfStatus TdfSigSolutionParam::removeRadianceBand( int radBandIndex )
{
  return static_cast<TDF::TdfStatus>(
    TdfSigSolutionParam_removeRadianceBand( vData, radBandIndex ) );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::setRadianceBandIncrement
 */
/*!
 * \brief If the band index is valid and the wavenumber increment is
 *         greater than zero, sets the wavenumber increment.
 *
 * \param radBandIndex Existing radiance band index.
 * \param wavenumberIncrement   Wavenumber increment in cm^-1.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  getRadianceBand(), removeRadianceBand(), addSolutionTime()
 */
inline TDF::TdfStatus TdfSigSolutionParam::setRadianceBandIncrement(
  int radBandIndex,
  unsigned int wavenumberIncrement )
{
  return static_cast<TDF::TdfStatus>(
    TdfSigSolutionParam_setRadianceBandIncrement( vData, radBandIndex, wavenumberIncrement ) );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::radianceBand
 */
/*!
 * \brief  Retrieves the indexed radiance band
 *
 *  Retrieves the radiance band at the specified index.
 *
 * \param radBandIndex  Index of the radiance band to retrieve
 * \param waveLen1      Return value.  Lower wave length of the band,
 *                      in microns.
 * \param waveLen2      Return value.  Upper wave length of the band,
 *                      in microns.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  addRadianceBand(), solutionTime()
 */
inline TDF::TdfStatus TdfSigSolutionParam::radianceBand( int radBandIndex,
                                                         float& waveLen1,
                                                         float& waveLen2 ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfSigSolutionParam_radianceBand( vData, radBandIndex, &waveLen1, &waveLen2 ) );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::getRadianceBand
 */
/*!
 * \brief  Retrieves indexed band wave lengths endpoints & increment
 *
 *  Retrieves the radiance band at the specified index. This is an overloaded version
 *  that also returns the waveNUMBER increment.
 *
 * \param radBandIndex   Index of the radiance band to retrieve
 *
 * \if CppDoc
 *   \param waveLen1       Return value.  Lower wave length of the band,
 *                         in microns.
 *   \param waveLen2       Return value.  Upper wave length of the band,
 *                         in microns.
 *   \param wavenumIncrem  Return value.  The resolution of the radiance band
 *                         increment in cm<sup>-1</sup>.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns a list [waveLen1, waveLen2, wavenumIncrem]
 *           - waveLen1: Lower wave length of the band, in microns.
 *           - waveLen2: Upper wave length of the band, in microns.
 *           - wavenumIncrem: The resolution of the radiance band
 *                            increment in cm^-1.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  addRadianceBand(), solutionTime()
 */
inline TDF::TdfStatus TdfSigSolutionParam::getRadianceBand( int radBandIndex,
                                                            float& waveLen1,
                                                            float& waveLen2,
                                                            unsigned int& wavenumIncrem ) const
{
  return static_cast<TDF::TdfStatus>( TdfSigSolutionParam_radianceBand1( vData,
                                                                         radBandIndex,
                                                                         &waveLen1,
                                                                         &waveLen2,
                                                                         &wavenumIncrem ) );
}

inline TDF::TdfStatus TdfSigSolutionParam::radianceBand( int radBandIndex,
                                                         float& waveLen1,
                                                         float& waveLen2,
                                                         unsigned int& wavenumIncrem ) const
{
  return getRadianceBand( radBandIndex, waveLen1, waveLen2, wavenumIncrem );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::numberOfRadianceBands
 */
/*!
 * \brief  Counts the number of radiance bands that have been specified
 *
 *  This function retrieves the number of radiance bands that have been
 *  added to the data.  Signature solutions for all the radiance bands
 *  that have been added will be computed.
 *
 * \return  Returns the number of radiance bands that have been specified
 *
 * \sa  validRadianceBandIndex(), numberOfSolutionTimes()
 */
inline int TdfSigSolutionParam::numberOfRadianceBands() const
{
  return TdfSigSolutionParam_numberOfRadianceBands( vData );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::validRadianceBandIndex
 */
/*!
 * \brief  Determines whether the specified radiance band index is in range
 *
 * \param radBandIndex  Radiance band index to check
 *
 * \return  Returns true if the index is valid, false otherwise
 *
 * \sa  validSolutionTimeIndex()
 */
inline bool TdfSigSolutionParam::validRadianceBandIndex( int radBandIndex ) const
{
  return TaiIntToBool( TdfSigSolutionParam_validRadianceBandIndex( vData, radBandIndex ) );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::addSolutionTime
 */
/*!
 * \brief  Adds another time to the list of signature solution times.
 *
 *  This function adds another time to the list of times that a signature
 *  solution is computed for.  The specified time MUST correspond to a
 *  time that a thermal result has been computed, as the thermal results
 *  are needed to compute the signature results.
 *
 * \param time  Time to store.  For a model with a bounding box environment,
 *              this is the number of seconds from the start of the thermal
 *              solution.  For a model with a natural environment, this is
 *              the number of seconds from December 31, 1899, 12:00:00 (noon)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  solutionTime(), addRadianceBand()
 */
inline TDF::TdfStatus TdfSigSolutionParam::addSolutionTime( double time )
{
  return static_cast<TDF::TdfStatus>( TdfSigSolutionParam_addSolutionTime( vData, time ) );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::removeSolutionTime
 */
/*!
 * \brief  Removes the indexed signature solution time from the data
 *
 *  This function eliminates the specified solution time from the data
 *  structure.  If the index is out of range, nothing is done.
 *
 * \param solnTimeIndex  Index of the solution time to remove
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  addSolutionTime(), solutionTime(), removeRadianceBand()
 */
inline TDF::TdfStatus TdfSigSolutionParam::removeSolutionTime( int solnTimeIndex )
{
  return static_cast<TDF::TdfStatus>(
    TdfSigSolutionParam_removeSolutionTime( vData, solnTimeIndex ) );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::solutionTime
 */
/*!
 * \brief  Retrieves the indexed signature solution time
 *
 *  Retrieves the solution time at the specified index.
 *
 * \param solnTimeIndex  Index of the solution time to retrieve
 *
 * \if CppDoc
 *   \param time  Return value.  Solution time.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns solution time.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  addSolutionTime(), getRadianceBand()
 */
inline TDF::TdfStatus TdfSigSolutionParam::solutionTime( int solnTimeIndex, double& time ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfSigSolutionParam_solutionTime( vData, solnTimeIndex, &time ) );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::numberOfSolutionTimes
 */
/*!
 * \brief  Counts the number of signature solution times that have
 *         been specified
 *
 *  This function retrieves the number of times that have been added to
 *  the signature parameter data. Signature solutions for all the times
 *  that have been added will be computed.
 *
 * \return  Returns the number of times that have been specified
 *
 * \sa  validSolutionTimeIndex(), numberOfRadianceBands()
 */
inline int TdfSigSolutionParam::numberOfSolutionTimes() const
{
  return TdfSigSolutionParam_numberOfSolutionTimes( vData );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::validSolutionTimeIndex
 */
/*!
 * \brief  Determines if the specified solution time index is in range
 *
 * \param solnTimeIndex  Solution time index to check
 *
 * \return  Returns true if the index is valid, false otherwise
 *
 * \sa  validRadianceBandIndex()
 */
inline bool TdfSigSolutionParam::validSolutionTimeIndex( int solnTimeIndex ) const
{
  return TaiIntToBool( TdfSigSolutionParam_validSolutionTimeIndex( vData, solnTimeIndex ) );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::selectAllAvailableTimes
 */
/*!
 * \brief  Toggles all available times to be used for the signature solution
 *
 *  To avoid having to select all available times individually, this
 *  function permits the selection/deselection of all of them at once.
 *
 * \par NOTE
 *   This flag overrides the individual times that may be selected, but
 *   does not eliminate them.  Resetting the flag restores the original
 *   selections.
 *
 * \param all  Flag indicating whether all available thermal times should
 *             be used for the signature solution.  If true, all available
 *             times are used.  If false, only selected times are used
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  allAvailableTimesSelected(), addSolutionTime(), removeSolutionTime(),
 *      solutionTime(), numberOfSolutionTimes(), validSolutionTimeIndex()
 */
inline TDF::TdfStatus TdfSigSolutionParam::selectAllAvailableTimes( bool all )
{
  return static_cast<TDF::TdfStatus>(
    TdfSigSolutionParam_selectAllAvailableTimes( vData, TaiBoolToInt( all ) ) );
}

/*----------------------------------------------------------------------
 *  TdfSigSolutionParam::allAvailableTimesSelected
 */
/*!
 * \brief  Retrieves the flag that toggles all available times to be
 *         used for the signature solution
 *
 * \return  Returns true if all available times have been selected, false
 *          otherwise.  If all times were selected individually, this
 *          flag will still be false. It corresponds to the check
 *          box in the GUI, which permits a single operation to select
 *          everything.
 *
 * \sa  selectAllAvailableTimes(),  addSolutionTime(), removeSolutionTime(),
 *      solutionTime(), numberOfSolutionTimes(), validSolutionTimeIndex()
 */
inline bool TdfSigSolutionParam::allAvailableTimesSelected() const
{
  return TaiIntToBool( TdfSigSolutionParam_allAvailableTimesSelected( vData ) );
}

inline void TdfSigSolutionParam::setInternalData( const SignatureParamData& param )
{
  TdfSigSolutionParam_setInternalData( vData, &param );
}

inline const SignatureParamData& TdfSigSolutionParam::internalData() const
{
  return *TdfSigSolutionParam_internalData( vData );
}

/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_SIG_SOLN_PARAM_H */
/** @} */  // end of solvergroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

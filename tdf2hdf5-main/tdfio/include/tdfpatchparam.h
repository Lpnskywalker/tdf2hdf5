/** @addtogroup solvergroup Solver Setup
 *
 * The Solver Setup Functions provide classes for setting/retrieving
 * radiation patch setup parameters, the wind convection model,
 * thermal solution parameters and signature solver parameters.
 *  @{
 */

/*!
 *  \file  tdfpatchparam.h
 *  \brief Definition of TdfPatchParam class.
 *
 *  This file contains the definition of the TdfPatchParam
 *  class, which is a data class provided for setting/retrieving
 *  radiation patch setup parameters data to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_PATCH_PARAM_H
#  define TAI_TDF_PATCH_PARAM_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"
#  include "tdfpatchparam-wrapper.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfPatchParamInternal;
class PatchGeneratorData;

/*!
 *  \enum TdfPatchParam::TdfPatchMode
 *
 *  Enumerated value used for specifying the radiation patch mode
 */
/*!
 * \var TdfPatchParam::TdfPatchMode  TdfPatchParam::OnePatchPerElement
 *
 *  Indicates that the default radiation patch mode will be used, with
 *  one radiation patch per element of real geometry.
 */
/*!
 * \var TdfPatchParam::TdfPatchMode  TdfPatchParam::UsePatchGenerator
 *
 *  Indicates that the radiation patch generator will be used, which
 *  combines multiple elements of real geometry into a single radiation
 *  patch.
 */
/*!
 * \var TdfPatchParam::TdfPatchMode  TdfPatchParam::PartLevelPatching
 *
 *  Indicates that the radiation patch generator will be used with the
 *  patching mode specified on a per-part level.
 */

/*!
 * \class TdfPatchParam
 * \brief Data class for exporting patch setup data with the Tdf library
 *
 *  This data class contains all the information needed for setting
 *  the radiation patch generator setup parameters for a thermal model
 *  in the Tdf file.
 */
class TdfPatchParam : public TDF
{
public:
  TdfPatchParam();
  TdfPatchParam( const TdfPatchParam& src );
  ~TdfPatchParam();
  TdfPatchParam& operator=( const TdfPatchParam& src );

  enum TdfPatchMode { OnePatchPerElement, UsePatchGenerator, PartLevelPatching };

  TdfStatus setPatchMode( TdfPatchMode mode );
  TdfStatus setPatchElementCount( int nElem );
  TdfStatus setMaximumNormalDeviation( float angle );
  TdfStatus setAspectRatio( float ratio );
  TdfStatus setUsePatchSolver( bool usePatchSolver );

  TdfPatchMode patchMode() const;
  TdfStatus elementsPerPatch( int& nElem ) const;
  TdfStatus maximumNormalDeviation( float& angle ) const;
  TdfStatus aspectRatio( float& ratio ) const;
  TdfStatus usePatchSolver( bool& usePatchSolver ) const;

private:
  friend class TdfIO;

  void setInternalData( const PatchGeneratorData& patch );
  const PatchGeneratorData& internalData() const;

private:
  TdfPatchParamInternal* vData;
};


/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  inline function implementation
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfPatchParam::TdfPatchParam
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs an empty class, with no data in it.
 *
 * \sa  TdfPatchParam(const TdfPatchParam &), ~TdfPatchParam()
 */
inline TdfPatchParam::TdfPatchParam()
{
  vData = TdfPatchParam_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::TdfPatchParam
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfPatchParam(), ~TdfPatchParam()
 */
inline TdfPatchParam::TdfPatchParam( const TdfPatchParam& src )
{
  vData = TdfPatchParam_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::~TdfPatchParam
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfPatchParam(), TdfPatchParam(const TdfPatchParam &)
 */
inline TdfPatchParam::~TdfPatchParam()
{
  TdfPatchParam_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::operator=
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
 * \sa  TdfPatchParam(const TdfPatchParam &)
 */
inline TdfPatchParam& TdfPatchParam::operator=( const TdfPatchParam& src )
{
  TdfPatchParam_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::setPatchMode
 */
/*!
 * \brief  Sets the patch mode for the model
 *
 *  There are two patch modes available, the default is to use one patch
 *  per element.  The other option is to use the patch generator, which
 *  reduces the number of radiation nodes required for the model.
 *
 * \param mode  Patch mode to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  patchMode()
 */
inline TDF::TdfStatus TdfPatchParam::setPatchMode( TdfPatchMode mode )
{
  return static_cast<TdfStatus>( TdfPatchParam_setPatchMode( vData, mode ) );
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::setPatchElementCount
 */
/*!
 * \brief  Sets the desired number of elements per radiation patch
 *
 *  The number of elements per radiation patch is used to determine
 *  what size each radiation patch should be.  This element count must
 *  be greater than 0.
 *
 *  This parameter is ignored if the patch mode is set to
 *  TdfPatchParam::OnePatchPerElement.
 *
 * \param nElem  Desired number of elements per radiation patch.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  elementsPerPatch(), setMaximumNormalDeviation(), setAspectRatio()
 */
inline TDF::TdfStatus TdfPatchParam::setPatchElementCount( int nElem )
{
  return static_cast<TdfStatus>( TdfPatchParam_setPatchElementCount( vData, nElem ) );
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::setMaximumNormalDeviation
 */
/*!
 * \brief  Sets the maximum unit normal deviation over each patch
 *
 *  The maximum unit normal deviation controls how flat each radiation
 *  patch is.  This is the maximum angular difference between the unit
 *  normal of any of the elements in the radiation patch.  This angle
 *  cannot be negative.
 *
 *  This parameter is ignored if the patch mode is set to
 *  TdfPatchParam::OnePatchPerElement.
 *
 * \param angle  Maximum angular unit normal deviation, in degrees.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  maximumNormalDeviation(), setPatchElementCount(), setAspectRatio()
 */
inline TDF::TdfStatus TdfPatchParam::setMaximumNormalDeviation( float angle )
{
  return static_cast<TdfStatus>( TdfPatchParam_setMaximumNormalDeviation( vData, angle ) );
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::setAspectRatio
 */
/*!
 * \brief  Sets the allowable aspect ratio for a radiation patch
 *
 *  The aspect ratio controls how square each radiation patch is.  This
 *  is the maximum difference between height and width.  This ratio
 *  cannot be negative.
 *
 *  This parameter is ignored if the patch mode is set to
 *  TdfPatchParam::OnePatchPerElement.
 *
 * \param ratio  Maximum aspect ratio (dimensionless)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  aspectRatio(), setPatchElementCount(), setMaximumNormalDeviation()
 */
inline TDF::TdfStatus TdfPatchParam::setAspectRatio( float ratio )
{
  return static_cast<TdfStatus>( TdfPatchParam_setAspectRatio( vData, ratio ) );
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::setUsePatchSolver
 */
/*!
 * \brief  Sets the flag indicating if the patch solver should be used.
 *
 *  If the patch solver is being used, a single temperature is computed
 *   for each radiation patch, and lateral conduction is eliminated.
 *
 *  This parameter is ignored if the patch mode is set to
 *  TdfPatchParam::OnePatchPerElement.
 *
 * \param usePatchSolver  Set this value to true to use the patch solver.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  usePatchSolver()
 */
inline TDF::TdfStatus TdfPatchParam::setUsePatchSolver( bool usePatchSolver )
{
  return static_cast<TdfStatus>(
    TdfPatchParam_setUsePatchSolver( vData, TaiBoolToInt( usePatchSolver ) ) );
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::patchMode
 */
/*!
 * \brief  Retrieves the current patch mode
 *
 * \return  Returns the radiation patch mode for this model
 *
 * \sa  setPatchMode()
 */
inline TdfPatchParam::TdfPatchMode TdfPatchParam::patchMode() const
{
  return static_cast<TdfPatchMode>( TdfPatchParam_patchMode( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::elementsPerPatch
 */
/*!
 * \brief  Retrieves the number of elements per radiation patch
 *
 *  This parameter is not used if the patch mode is set to
 *  TdfPatchParam::OnePatchPerElement.
 *
 * \if CppDoc
 *   \param nElem  Return value. Desired number of elements per patch.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns desired number of elements per patch.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setPatchElementCount(), maximumNormalDeviation(), aspectRatio()
 */
inline TDF::TdfStatus TdfPatchParam::elementsPerPatch( int& nElem ) const
{
  return static_cast<TdfStatus>( TdfPatchParam_elementsPerPatch( vData, &nElem ) );
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::maximumNormalDeviation
 */
/*!
 * \brief  Retrieves the maximum unit normal angular deviation that is
 *         permitted across a radiation patch
 *
 *  This parameter is not used if the patch mode is set to
 *  TdfPatchParam::OnePatchPerElement.
 *
 * \if CppDoc
 *   \param angle  Return value.  Maximum unit normal deviation, in degrees.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns maximum unit normal deviation, in degrees.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setMaximumNormalDeviation(), elementsPerPatch(), aspectRatio()
 */
inline TDF::TdfStatus TdfPatchParam::maximumNormalDeviation( float& angle ) const
{
  return static_cast<TdfStatus>( TdfPatchParam_maximumNormalDeviation( vData, &angle ) );
}

/*----------------------------------------------------------------------
 *  TdfPatchParam::aspectRatio
 */
/*!
 * \brief  Retrieves the maximum aspect ratio for a radiation patch
 *
 *  This parameter is not used if the patch mode is set to
 *  TdfPatchParam::OnePatchPerElement.
 *
 * \if CppDoc
 *   \param ratio  Return value.  Maximum aspect ratio, dimensionless.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns maximum aspect ratio, dimensionless.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setAspectRatio(), elementsPerPatch(), maximumNormalDeviation()
 */
inline TDF::TdfStatus TdfPatchParam::aspectRatio( float& ratio ) const
{
  return static_cast<TdfStatus>( TdfPatchParam_aspectRatio( vData, &ratio ) );
}


/*----------------------------------------------------------------------
 *  TdfPatchParam::usePatchSolver
 */
/*!
 * \brief  Retrieves the flag which indicates if the patch solver
 *         should be used.
 *
 *  This parameter is not used if the patch mode is set to
 *  TdfPatchParam::OnePatchPerElement.
 *
 * \if CppDoc
 *   \param usePatchSolver Return value.  Flag which indicates if the
 *                         patch solver should be used.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns flag which indicates if the
 *                         patch solver should be used.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setUsePatchSolver()
 */
inline TDF::TdfStatus TdfPatchParam::usePatchSolver( bool& usePatchSolver ) const
{
  int getUsePatchSolver = 0;
  int status = TdfPatchParam_usePatchSolver( vData, &getUsePatchSolver );
  usePatchSolver = TaiIntToBool( getUsePatchSolver );
  return static_cast<TdfStatus>( status );
}


inline void TdfPatchParam::setInternalData( const PatchGeneratorData& patch )
{
  TdfPatchParam_setInternalData( vData, &patch );
}

inline const PatchGeneratorData& TdfPatchParam::internalData() const
{
  return *TdfPatchParam_internalData( vData );
}

#endif     /* end #ifndef TAI_TDF_PATCH_PARAM_H */
/** @} */  // end of solvergroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

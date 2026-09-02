/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdflayeredterrain.h
 *  \brief Definition of TdfLayeredTerrain class.
 *
 *  This file contains the definition of the TdfLayeredTerrain class,
 *  which is a data class provided for setting/retrieving layered
 *  terrain parameters data to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_LAYERED_TERRAIN_H
#  define TAI_TDF_LAYERED_TERRAIN_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdflayeredterrain-wrapper.h"
#  include "tdfterrain.h"
#  include "tdfterrainbase.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/

/*!
 * \class TdfLayeredTerrain
 * \brief Data class for export layered terrain data with the Tdf library
 *
 * \par Limitations
 *   The layered terrains that are supported are two layer terrains, with
 *   the combinations
 *   \arg TdfTerrain::Snow over TdfTerrain::Asphalt
 *   \arg TdfTerrain::Snow over TdfTerrain::Concrete
 */
class TdfLayeredTerrain : public TdfTerrainBase
{
public:
  TdfLayeredTerrain();
  TdfLayeredTerrain( const TdfLayeredTerrain& src );
  ~TdfLayeredTerrain();
  TdfLayeredTerrain& operator=( const TdfLayeredTerrain& src );

  friend bool operator==( const TdfLayeredTerrain& lhs, const TdfLayeredTerrain& rhs );
  friend bool operator!=( const TdfLayeredTerrain& lhs, const TdfLayeredTerrain& rhs );

  TdfStatus setTopLayer( const TdfTerrain& terrain );
  TdfStatus setBottomLayer( const TdfTerrain& terrain );

  TdfStatus topLayer( TdfTerrain& terrain ) const;
  TdfStatus bottomLayer( TdfTerrain& terrain ) const;

private:
  TdfStatus setLayer( const TdfTerrainBase& terrain, int idx );
  TdfStatus layer( TdfTerrainBase& terrain, int idx ) const;

  TdfLayeredTerrainInternal* vInternalData;
};

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfLayeredTerrain::TdfLayeredTerrain
 */
/*!
 * \brief  Default constructor
 *
 * \sa  TdfLayeredTerrain(const TdfLayeredTerrain &), ~TdfLayeredTerrain()
 */
inline TdfLayeredTerrain::TdfLayeredTerrain() : TdfTerrainBase( TAI_INTERNAL_SKIP() )
{
  vInternalData = TdfLayeredTerrain_Constructor();
  setInternalPointer( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfLayeredTerrain::TdfLayeredTerrain
 */
/*!
 * \brief  Copy constructor
 *
 * \param src  Instance of the class top copy from
 *
 * \sa  TdfLayeredTerrain(), ~TdfLayeredTerrain(),  operator=()
 */
inline TdfLayeredTerrain::TdfLayeredTerrain( const TdfLayeredTerrain& src )
  : TdfTerrainBase( TAI_INTERNAL_SKIP() )
{
  vInternalData = TdfLayeredTerrain_CopyConstructor( src.vInternalData );
  setInternalPointer( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfLayeredTerrain::~TdfLayeredTerrain
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfLayeredTerrain(), TdfLayeredTerrain(const TdfLayeredTerrain &)
 */
inline TdfLayeredTerrain::~TdfLayeredTerrain()
{
  setInternalPointer( 0 );
  TdfLayeredTerrain_Destructor( vInternalData );
}


/*----------------------------------------------------------------------
 *  TdfLayeredTerrain::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  Instance of the class to copy from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfLayeredTerrain(const TdfLayeredTerrain &)
 */
inline TdfLayeredTerrain& TdfLayeredTerrain::operator=( const TdfLayeredTerrain& src )
{
  TdfLayeredTerrain_OperatorAssignment( vInternalData, src.vInternalData );
  return *this;
}


/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfLayeredTerrain
 * \brief   Equality operator
 *
 *  Compares two instances of TdfLayeredTerrain class to see if they are
 *  the same.
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the two instances are equivalent, false
 *          otherwise
 *
 * \sa  operator!=()
 */
inline bool operator==( const TdfLayeredTerrain& lhs, const TdfLayeredTerrain& rhs )
{
  return TaiIntToBool( TdfLayeredTerrain_OperatorEquality( lhs.vInternalData, rhs.vInternalData ) );
}


/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfLayeredTerrain
 * \brief   Inequality operator
 *
 *  Compares two instances of TdfLayeredTerrain class to see if they are
 *  not the same.
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the two instances are not equivalent, false
 *          otherwise
 *
 * \sa  operator==()
 */
inline bool operator!=( const TdfLayeredTerrain& lhs, const TdfLayeredTerrain& rhs )
{
  return TaiIntToBool(
    TdfLayeredTerrain_OperatorInequality( lhs.vInternalData, rhs.vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfLayeredTerrain::setTopLayer
 */
/*!
 * \brief  Sets the top layer for the terrain
 *
 *  The top layer of the terrain must be TdfTerrain::Snow.  All other
 *  terrain types will cause this function to exit with an error.
 *
 * \param terrain  Top layer for the terrain
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  topLayer(), setBottomLayer()
 */
inline TDF::TdfStatus TdfLayeredTerrain::setTopLayer( const TdfTerrain& terrain )
{
  return static_cast<TdfStatus>(
    TdfLayeredTerrain_setTopLayer( vInternalData, terrain.vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfLayeredTerrain::setBottomLayer
 */
/*!
 * \brief  Sets the bottom layer for the terrain
 *
 *  The bottom layer of the terrain must be TdfTerrain::Asphalt or
 *  TdfTerrain::Concrete.  All other terrain types will cause this
 *  function to exit with an error.
 *
 * \param terrain  Bottom layer for the terrain
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  bottomLayer(), setTopLayer()
 */
inline TDF::TdfStatus TdfLayeredTerrain::setBottomLayer( const TdfTerrain& terrain )
{
  return static_cast<TdfStatus>(
    TdfLayeredTerrain_setBottomLayer( vInternalData, terrain.vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfLayeredTerrain::topLayer
 */
/*!
 * \brief  Retrieves the top layer for the terrain
 *
 * \if CppDoc
 *   \param terrain  Return value.  The top layer in the terrain.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the top layer in the terrain.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setTopLayer(), bottomLayer()
 */
inline TDF::TdfStatus TdfLayeredTerrain::topLayer( TdfTerrain& terrain ) const
{
  return static_cast<TdfStatus>(
    TdfLayeredTerrain_topLayer( vInternalData, terrain.vInternalData ) );
}


/*----------------------------------------------------------------------
 *  TdfLayeredTerrain::bottomLayer
 */
/*!
 * \brief  Retrieves the bottom layer for the terrain
 *
 * \if CppDoc
 *   \param terrain  Return value.  The bottom layer in the terrain.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the bottom layer in the terrain.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setBottomLayer(), topLayer()
 */
inline TDF::TdfStatus TdfLayeredTerrain::bottomLayer( TdfTerrain& terrain ) const
{
  return static_cast<TdfStatus>(
    TdfLayeredTerrain_bottomLayer( vInternalData, terrain.vInternalData ) );
}


inline TDF::TdfStatus TdfLayeredTerrain::setLayer( const TdfTerrainBase& terrain, int idx )
{
  return static_cast<TdfStatus>( TdfLayeredTerrain_setLayer( vInternalData, terrain.vData, idx ) );
}

inline TDF::TdfStatus TdfLayeredTerrain::layer( TdfTerrainBase& terrain, int idx ) const
{
  return static_cast<TdfStatus>( TdfLayeredTerrain_layer( vInternalData, terrain.vData, idx ) );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif /* end #ifndef TAI_TDF_LAYERED_TERRAIN_H */

/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

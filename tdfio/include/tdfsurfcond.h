/** @addtogroup referencegroup
 *
 *  @{
 */

/*!
 *  \file  tdfsurfcond.h
 *  \brief Definition of TdfSurfaceCondition class.
 *
 *  This file contains the definition of the TdfSurfaceCondition
 *  class, which is a data class provided for setting/retrieving
 *  surface condition data to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_SURFACE_CONDITION_H
#  define TAI_TDF_SURFACE_CONDITION_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"
#  include "tdfsurfcond-wrapper.h"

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
class TdfSurfCondPrivate;
class SurfaceCondition;

/*!
 * \class TdfSurfaceCondition
 * \brief Data class for surface condition data
 *
 *  This class contains all the information needed for adding,
 *  retrieving, or changing surface condition data in the Tdf file.
 */
class TdfSurfaceCondition : public TDF
{
public:
  TdfSurfaceCondition();
  TdfSurfaceCondition( const TdfSurfaceCondition& src );
  ~TdfSurfaceCondition();
  TdfSurfaceCondition& operator=( const TdfSurfaceCondition& src );

  enum TdfSurfaceType { Diffuse, Specular };

  friend bool operator==( const TdfSurfaceCondition& lhs, const TdfSurfaceCondition& rhs );
  friend bool operator!=( const TdfSurfaceCondition& lhs, const TdfSurfaceCondition& rhs );

  TdfStatus setName( const char* surfName );
  TdfStatus setType( TdfSurfaceType type );
  TdfStatus setEmissivity( float emiss );
  TdfStatus setEmissivity( int curveID, TdfCurveType curveType );
  TdfStatus setAbsorptivity( float absor );
  TdfStatus setAbsorptivity( int curveID, TdfCurveType curveType );

  const char* name() const;
  TdfSurfaceType type() const;
  TdfDataType emissivityType() const;
  TdfStatus emissivity( float& emiss ) const;
  TdfStatus emissivityCurve( int& curveID, TdfCurveType& curveType ) const;
  TdfDataType absorptivityType() const;
  TdfStatus absorptivity( float& absor ) const;
  TdfStatus absorptivityCurve( int& curveID, TdfCurveType& curveType ) const;

private:
  friend class TdfIO;

  void setInternalData( const SurfaceCondition& surf );
  const SurfaceCondition& internalData() const;

private:
  TdfSurfaceConditionInternal* vData;
};

/*--------------------------------------------------------------------
  inline function implementation
  --------------------------------------------------------------------*/
/*!
 *  \enum TdfSurfaceCondition::TdfSurfaceType
 *
 *  Enumerated value for specifying the surface condition type
 */
/*!
 *  \var TdfSurfaceCondition::TdfSurfaceType TdfSurfaceCondition::Diffuse
 *
 *  Diffuse surface condition type.  This is the default surface condition
 *  type.
 */
/*!
 *  \var TdfSurfaceCondition::TdfSurfaceType TdfSurfaceCondition::Specular
 *
 *  Specular surface condition type.  This surface condition type reflects
 *  solar energy in a specular manner (ie. mirror)
 */

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::TdfSurfaceCondition
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs an empty class, with no data in it.
 *
 *  The default surface condition type is TdfSurfaceCondition::Diffuse.
 *
 * \sa TdfSurfaceCondition(const TdfSurfaceCondition &), ~TdfSurfaceCondition()
 */
inline TdfSurfaceCondition::TdfSurfaceCondition()
{
  vData = TdfSurfaceCondition_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::TdfSurfaceCondition
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfSurfaceCondition(), ~TdfSurfaceCondition()
 */
inline TdfSurfaceCondition::TdfSurfaceCondition( const TdfSurfaceCondition& src )
{
  vData = TdfSurfaceCondition_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::~TdfSurfaceCondition
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfSurfaceCondition(), TdfSurfaceCondition(const TdfSurfaceCondition &)
 */
inline TdfSurfaceCondition::~TdfSurfaceCondition()
{
  TdfSurfaceCondition_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  This function overwrites the class member data with the data from
 *  the specified clas
 *
 * \param src  Instance of the class to copy from
 *
 * \return  Returns the dereferenced `this' pointer.
 *
 * \sa  TdfSurfaceCondition(const TdfSurfaceCondition &)
 */
inline TdfSurfaceCondition& TdfSurfaceCondition::operator=( const TdfSurfaceCondition& src )
{
  TdfSurfaceCondition_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \brief
 * \relates TdfSurfaceCondition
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
inline bool operator==( const TdfSurfaceCondition& lhs, const TdfSurfaceCondition& rhs )
{
  return TaiIntToBool( TdfSurfaceCondition_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfSurfaceCondition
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
inline bool operator!=( const TdfSurfaceCondition& lhs, const TdfSurfaceCondition& rhs )
{
  return TaiIntToBool( TdfSurfaceCondition_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::setName
 */
/*!
 * \brief  Sets the name of the surface condition
 *
 * \param surfName  Name to store for the surface condition
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  name()
 */
inline TDF::TdfStatus TdfSurfaceCondition::setName( const char* surfName )
{
  return static_cast<TdfStatus>( TdfSurfaceCondition_setName( vData, surfName ) );
}

/*---------------------------------------------------------------------
 *       TdfSurfaceCondition::setType()
 */
/*!
 * \brief Sets the surface condition type
 *
 *  The default surface condition type is TdfSurfaceCondition::Diffuse.
 *
 * \param type New surface condition type
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  type()
 */
inline TDF::TdfStatus TdfSurfaceCondition::setType( TdfSurfaceType type )
{
  return static_cast<TdfStatus>( TdfSurfaceCondition_setType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::setEmissivity
 */
/*!
 * \brief  Sets the emissivity for the surface condition
 *
 *  The valid range for emissivity is [0.0 - 1.0].  Values outside of
 *  this range will cause the function to fail.
 *
 * \param emiss  Emissivity value to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  emissivity(), setAbsorptivity()
 */
inline TDF::TdfStatus TdfSurfaceCondition::setEmissivity( float emiss )
{
  return static_cast<TdfStatus>( TdfSurfaceCondition_setEmissivity( vData, emiss ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::setEmissivity
 */
/*!
 * \brief  Sets the emissivity curve for the surface condition
 *
 *  Sets the emissivity as a temperature or moisture varying curve.
 *
 * \param curveID    Id of the emissivity curve to assign.
 * \param curveType  Type of emissivity curve.  Valid types are
 *                   - TDF::EmissivityCurve
 *                   - TDF::EmissivityVsMoistureCurve
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  emissivityCurve(), setEmissivity(float)
 */
inline TDF::TdfStatus TdfSurfaceCondition::setEmissivity( int curveID, TdfCurveType curveType )
{
  return static_cast<TdfStatus>( TdfSurfaceCondition_setEmissivity1( vData, curveID, curveType ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::setAbsorptivity
 */
/*!
 * \brief  Sets the solar absorptivity for the surface condition
 *
 *  The valid range for absorptivity is [0.0 - 1.0].  Values outside of
 *  this range will cause the function to fail.
 *
 * \param absor  Solar absorptivity value to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  absorptivity(), setEmissivity(int), setEmissivity(float)
 */
inline TDF::TdfStatus TdfSurfaceCondition::setAbsorptivity( float absor )
{
  return static_cast<TdfStatus>( TdfSurfaceCondition_setAbsorptivity( vData, absor ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::setAbsorptivity
 */
/*!
 * \brief  Sets the absorptivity curve for the surface condition
 *
 *  Sets the absorptivity as a moisture varying curve
 *
 * \param curveID    Id of the absorptivity curve to assign.
 * \param curveType  Type of absorptivity curve.  Valid types are
 *                   - TDF::AbsorptivityVsMoistureCurve
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  absorptivityCurve(), setAbsorptivity(float)
 */
inline TDF::TdfStatus TdfSurfaceCondition::setAbsorptivity( int curveID, TdfCurveType curveType )
{
  return static_cast<TdfStatus>(
    TdfSurfaceCondition_setAbsorptivity1( vData, curveID, curveType ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::name
 */
/*!
 * \brief  Retrieves the surface condition name
 *
 * \return  Returns the name of the surface condition
 *
 * \sa  setName()
 */
inline const char* TdfSurfaceCondition::name() const
{
  return TdfSurfaceCondition_name( vData );
}

/*---------------------------------------------------------------------
 *       TdfSurfaceCondition::type()
 */
/*!
 * \brief Retrieves the surface condition type
 *
 * \return   Returns the surface condition type
 */
inline TdfSurfaceCondition::TdfSurfaceType TdfSurfaceCondition::type() const
{
  return static_cast<TdfSurfaceType>( TdfSurfaceCondition_type( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::emissivityType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the
 *         emissivity
 *
 * \return  Returns the emissivity data type
 *
 * \sa  setEmissivity(int,TdfCurveType), setEmissivity(float),
 *      emissivity(), emissivityCurve()
 */
inline TDF::TdfDataType TdfSurfaceCondition::emissivityType() const
{
  return static_cast<TdfDataType>( TdfSurfaceCondition_emissivityType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::emissivity
 */
/*!
 * \brief  Retrieves the emissivity of this surface condition
 *
 *  This function retrieves the constant emissivity value.  The user
 *  must check the emissivityType() return value before calling this
 *  function, as an error will occur if the emissivity is actually
 *  stored as a temperature or moisture varying curve.
 *
 * \if CppDoc
 *   \param emiss  Return value.  The surface's emissivity.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the surface's emissivity.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setEmissivity(), absorptivity()
 */
inline TDF::TdfStatus TdfSurfaceCondition::emissivity( float& emiss ) const
{
  return static_cast<TdfStatus>( TdfSurfaceCondition_emissivity( vData, &emiss ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::emissivityCurve
 */
/*!
 * \brief  Retrieves the emissivity curve ID of this surface condition
 *
 *  This function retrieves the emissivity curve ID.  The user
 *  must check the emissivityType() return value before calling this
 *  function, as an error will occur if the emissivity is actually
 *  stored as a constant emissivity value.
 *
 * \if CppDoc
 *   \param curveID    Return value.  The emissivity curve ID.
 *   \param curveType  Return value.  The type of curve used for emissivity.
 *                     Valid types are
 *                     - TDF::EmissivityCurve
 *                     - TDF::EmissivityVsMoistureCurve.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [curveID, curveType]
 *           - curveID:   The emissivity curve ID.
 *           - curveType: The type of curve used for emissivity.
 *                        Valid types are
 *                        - TDF::EmissivityCurve
 *                        - TDF::EmissivityVsMoistureCurve.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  emissivity(), setEmissivity(int,TdfCurveType), absorptivity()
 */
inline TDF::TdfStatus TdfSurfaceCondition::emissivityCurve( int& curveID,
                                                            TdfCurveType& curveType ) const
{
  int getType = 0;
  int status = TdfSurfaceCondition_emissivityCurve( vData, &curveID, &getType );
  curveType = static_cast<TdfCurveType>( getType );
  return static_cast<TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::absorptivityType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the
 *         absorptivity
 *
 * \return  Returns the absorptivity data type
 *
 * \sa  setAbsorptivity(int,TdfCurveType), setAbsorptivity(float),
 *      absorptivity(), absorptivityCurve()
 */
inline TDF::TdfDataType TdfSurfaceCondition::absorptivityType() const
{
  return static_cast<TdfDataType>( TdfSurfaceCondition_absorptivityType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::absorptivity
 */
/*!
 * \brief  Retrieves the absorptivity of this surface condition
 *
 *  This function retrieves the constant absorptivity value.  The user
 *  must check the absorptivityType() return value before calling this
 *  function, as an error will occur if the absorptivity is actually
 *  stored as a moisture varying curve.
 *
 * \if CppDoc
 *   \param absor  Return value.  The surface's absorptivity.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the surface's aborptivity.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setAbsorptivity(), emissivity()
 */
inline TDF::TdfStatus TdfSurfaceCondition::absorptivity( float& absor ) const
{
  return static_cast<TdfStatus>( TdfSurfaceCondition_absorptivity( vData, &absor ) );
}

/*----------------------------------------------------------------------
 *  TdfSurfaceCondition::absorptivityCurve
 */
/*!
 * \brief  Retrieves the absorptivity curve ID of this surface condition
 *
 *  This function retrieves the absorptivity curve ID.  The user
 *  must check the absorptivityType() return value before calling this
 *  function, as an error will occur if the absorptivity is actually
 *  stored as a constant absorptivity value.
 *
 * \if CppDoc
 *   \param curveID    Return value.  The absorptivity curve ID.
 *   \param curveType  Return value.  The type of curve used for absorptivity.
 *                     Valid types are
 *                     - TDF::AbsorptivityVsMoistureCurve.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [curveID, curveType]
 *           - curveID:   The absorptivity curve ID.
 *           - curveType: The type of curve used for absorptivity.
 *                        Valid types are
 *                        - TDF::AbsorptivityVsMoistureCurve.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  absorptivity(), setAbsorptivity(int,TdfCurveType), emissivity()
 */
inline TDF::TdfStatus TdfSurfaceCondition::absorptivityCurve( int& curveID,
                                                              TdfCurveType& curveType ) const
{
  int getType = 0;
  int status = TdfSurfaceCondition_absorptivityCurve( vData, &curveID, &getType );
  curveType = static_cast<TdfCurveType>( getType );
  return static_cast<TdfStatus>( status );
}

inline void TdfSurfaceCondition::setInternalData( const SurfaceCondition& surf )
{
  TdfSurfaceCondition_setInternalData( vData, &surf );
}

inline const SurfaceCondition& TdfSurfaceCondition::internalData() const
{
  return *TdfSurfaceCondition_internalData( vData );
}


/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_SURFACE_CONDITION_H */
/** @} */  // end of reference group
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

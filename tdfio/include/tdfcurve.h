/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfcurve.h
 *  \brief Definition of TdfCurve class.
 *
 *  This file contains the definition of the TdfCurve class, which
 *  is a data class needed for setting/retrieving curve data to/from
 *  the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_CURVE_H
#  define TAI_TDF_CURVE_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfcurve-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfCurveInternal;
class Curve;

/*!
 * \class TdfCurve
 * \brief Data class for curve data
 *
 *  This data class contains all the information needed for adding
 *  or retrieving curve data to/from the Tdf file.
 */
class TdfCurve : public TDF
{
public:
  TdfCurve();
  TdfCurve( const TdfCurve& src );
  ~TdfCurve();
  TdfCurve& operator=( const TdfCurve& src );

  TdfStatus setName( const char* curveName );
  TdfStatus addPair( double x, double y );

  int pairCount() const;
  const char* name() const;
  bool validPairIndex( int pairIndex ) const;
  TdfStatus y( int pairIndex, double& val ) const;
  TdfStatus x( int pairIndex, double& val ) const;

private:
  friend class TdfIO;

  void setInternalData( const Curve& curve );
  const Curve& internalData() const;

private:
  TdfCurveInternal* vData;
};

/*--------------------------------------------------------------------
  inline function implementation
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfCurve::TdfCurve
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs an empty class, with no data in it.
 *
 * \sa  TdfCurve(const TdfCurve &)
 * \sa  ~TdfCurve()
 */
inline TdfCurve::TdfCurve()
{
  vData = TdfCurve_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfCurve::TdfCurve
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfCurve()
 * \sa  ~TdfCurve()
 * \sa  operator=()
 */
inline TdfCurve::TdfCurve( const TdfCurve& src )
{
  vData = TdfCurve_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfCurve::~TdfCurve
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfCurve()
 * \sa  TdfCurve(const TdfCurve &)
 */
inline TdfCurve::~TdfCurve()
{
  TdfCurve_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfCurve::operator=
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
 * \sa  TdfCurve(const TdfCurve &)
 */
inline TdfCurve& TdfCurve::operator=( const TdfCurve& src )
{
  TdfCurve_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfCurve::setName
 */
/*!
 * \brief  Sets the name of the curve
 *
 * \param curveName  New name to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  name()
 */
inline TDF::TdfStatus TdfCurve::setName( const char* curveName )
{
  return static_cast<TDF::TdfStatus>( TdfCurve_setName( vData, curveName ) );
}

/*----------------------------------------------------------------------
 *  TdfCurve::addPair
 */
/*!
 * \brief  Adds a (x, y) pair to the curve
 *
 *  This function adds a data pair to this curve
 *
 * \param x   Time or temperature value to store in the curve.  Time is
 *            the number of seconds from the curve start, temperature is
 *            measured in Kelvin.
 * \param y   Y value to store.  See the documentation for TDF::TdfCurveType
 *            to see the expected units for each curve type.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  x(), y()
 */
inline TDF::TdfStatus TdfCurve::addPair( double x, double y )
{
  return static_cast<TDF::TdfStatus>( TdfCurve_addPair( vData, x, y ) );
}

/*----------------------------------------------------------------------
 *  TdfCurve::pairCount
 */
/*!
 * \brief  Retrieves the number of data pairs in the curve
 *
 * \return  Returns the number of pairs in the curve
 *
 * \sa  addPair(), validPairIndex(), x(), y()
 */
inline int TdfCurve::pairCount() const
{
  return TdfCurve_pairCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfCurve::name
 */
/*!
 * \brief  Retrieves the curve name
 *
 * \return  Returns the name of the curve
 *
 * \sa  setName()
 */
inline const char* TdfCurve::name() const
{
  return TdfCurve_name( vData );
}

/*----------------------------------------------------------------------
 *  TdfCurve::validPairIndex
 */
/*!
 * \brief  Determines whether the specified curve data pair index is in range
 *
 * \param pairIndex  Curve data pair index to check
 *
 * \return  Returns true if the index is valid, false otherwise
 *
 * \sa  pairCount()
 */
inline bool TdfCurve::validPairIndex( int pairIndex ) const
{
  return TaiIntToBool( TdfCurve_validPairIndex( vData, pairIndex ) );
}

/*----------------------------------------------------------------------
 *  TdfCurve::y
 */
/*!
 * \brief  Retrieves the dependent value from the curve for the specified pair
 *
 *  Retrieves the dependent variable of the specified curve data pair.  If
 *  the pair index is out of range, the value is not set.
 *
 * \param pairIndex  Index of the curve data pair to retrieve the data from
 *
 * \if CppDoc
 *   \param val  Return value.  The dependent value in the curve at the
 *               specified index.
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns the dependent value in the curve at the
 *           specified index.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  x(), addPair()
 */
inline TDF::TdfStatus TdfCurve::y( int pairIndex, double& val ) const
{
  return static_cast<TDF::TdfStatus>( TdfCurve_y( vData, pairIndex, &val ) );
}

/*----------------------------------------------------------------------
 *  TdfCurve::x
 */
/*!
 * \brief  Retrieves the independent value from the curve for the
 *         specified pair
 *
 *  Retrieves the independent variable of the specified curve data pair.
 *  This value usually corresponds to the time or temperature field,
 *  depending on the curve type.  If the pair index is out of range, the
 *  value is not set.
 *
 * \param pairIndex  Index of the curve data pair to retrieve the time from
 *
 * \if CppDoc
 *   \param    Return value.  The x value in the curve at the
 *             specified index.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns the x value in the curve at the specified index.
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  y(), addPair()
 */
inline TDF::TdfStatus TdfCurve::x( int pairIndex, double& val ) const
{
  return static_cast<TDF::TdfStatus>( TdfCurve_x( vData, pairIndex, &val ) );
}


inline void TdfCurve::setInternalData( const Curve& curve )
{
  TdfCurve_setInternalData( vData, &curve );
}

inline const Curve& TdfCurve::internalData() const
{
  return *TdfCurve_internalData( vData );
}

/*--------------------------------------------------------------------
  deprecated function definitions
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_CURVE_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

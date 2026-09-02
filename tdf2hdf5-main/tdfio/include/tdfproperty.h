/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfproperty.h
 *  \brief Definition of TdfProperty class.
 *
 *  The TdfProperty class is used in other classes (TdfPart, TdfScenario,
 *  TdfEnginePart, etc.).  The TdfProperty can store either value, curve,
 *  part, or user routine data.                  */
/*--------------------------------------------------------------------
  Copyright (C)  2004  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_PROPERTY_H
#  define TAI_TDF_PROPERTY_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include <ostream>

#  include "tdfbase.h"
#  include "tdfglobal.h"
#  include "tdfproperty-wrapper.h"
#  include "tdfroutineproperty.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class Property;
class TdfPropertyInternal;

/*!
 * \class TdfProperty
 * \brief Data class that stores a single property
 *
 *  With changes made in TdfIO 7.1, many properties have changed to take a
 *  TdfProperty argument.  This class stores information as a value, curve,
 *  part, or user routine.  Instead of having separate functions of
 *  value, curves, and user routines, this class encapsulates that
 *  information.
 *
 */
class TdfProperty : public TDF
{
public:
  TdfProperty();
  ~TdfProperty();
  TdfProperty( const TdfProperty& src );
  TdfProperty& operator=( const TdfProperty& src );

  friend bool operator==( const TdfProperty& lhs, const TdfProperty& rhs );
  friend bool operator!=( const TdfProperty& lhs, const TdfProperty& rhs );

  friend std::ostream& operator<<( std::ostream& os, const TdfProperty& prop );

  TdfStatus setValue( float value );
  TdfStatus setCurve( int curveID, TdfCurveType curveType );
  TdfStatus setPart( int partID, TdfSubPart subPart );
  TdfStatus setUseImportedData();
  TdfStatus setUseSpatialData( int option );
  TdfStatus setUseSpatialData();
  TdfStatus setRoutine( const TdfRoutineProperty& routine );
  TdfStatus setUseCalculatedData();
  TdfStatus setUseWeatherData();
  TdfStatus setUseInheritedData();
  TdfStatus setUseNotApplicableData();

  TdfDataType type() const;
  TdfStatus value( float& value ) const;
  TdfStatus curve( int& curveID, TdfCurveType& curveType ) const;
  TdfStatus part( int& partID, TdfSubPart& subPart ) const;
  TdfStatus routine( TdfRoutineProperty& routine ) const;
  TdfStatus spatialOption( int& option ) const;

private:
  TdfPropertyInternal* vData;

  friend class TdfAdvectionLink;
  friend class TdfBatteryData;
  friend class TdfEnginePart;
  friend class TdfExhaustStreamPart;
  friend class TdfHumanData;
  friend class TdfIO;
  friend class TdfIoData;
  friend class TdfLibraryConvection;
  friend class TdfPart;
  friend class TdfPyranometerLocation;
  friend class TdfScenario;
  friend class TdfSolutionParameters;
  friend class TdfTest;

  void setInternalData( const Property& prop );
  const Property& internalData() const;
};


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfProperty::TdfProperty
 */
/*!
 * \brief  Default constructor
 *
 *  With changes made in TdfIO 7.1, many properties have changed to take a
 *  TdfProperty argument.  This class stores information as a value, curve,
 *  part, or user routine.  Instead of having separate functions of
 *  value, curves, and user routines, this class encapsulates that
 *  information.
 *
 * \sa  TdfProperty(const TdfProperty &), ~TdfProperty()
 */
inline TdfProperty::TdfProperty()
{
  vData = TdfProperty_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfProperty::~TdfProperty
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfProperty(), TdfProperty(const TdfProperty &)
 */
inline TdfProperty::~TdfProperty()
{
  TdfProperty_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfProperty::TdfProperty
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a TdfProperty that is a copy of another property
 *
 * \param src  TdfProperty to copy data from
 *
 * \sa  TdfProperty(), ~TdfProperty(), operator=()
 */
inline TdfProperty::TdfProperty( const TdfProperty& src )
{
  vData = TdfProperty_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfProperty::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfProperty to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfProperty(const TdfProperty &)
 */
inline TdfProperty& TdfProperty::operator=( const TdfProperty& src )
{
  TdfProperty_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfProperty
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
inline bool operator==( const TdfProperty& lhs, const TdfProperty& rhs )
{
  return TaiIntToBool( TdfProperty_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfProperty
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
inline bool operator!=( const TdfProperty& lhs, const TdfProperty& rhs )
{
  return TaiIntToBool( TdfProperty_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*!
 * \brief operator <<
 * \param os
 * \param prop
 * \return
 */
inline std::ostream& operator<<( std::ostream& os, const TdfProperty& prop )
{
  os << TdfProperty_OperatorStreamInsertion( prop.vData );
  return os;
}

/*----------------------------------------------------------------------
 *  TdfProperty::setValue()
 */
/*!
 * \brief   Sets the value of the property.
 *
 *   This function sets the value of the property.  This also sets the type of
 *   the property to TDF::ValueTypeData.
 *
 * \param value  Value to store in the property.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa value(), type()
 */
inline TDF::TdfStatus TdfProperty::setValue( float value )
{
  return static_cast<TDF::TdfStatus>( TdfProperty_setValue( vData, value ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::setCurve()
 */
/*!
 * \brief Sets the curve ID and type of the property
 *
 *  This function sets the curve of the property.  This also sets the type of
 *  the property to TDF::CurveTypeData.
 *
 * \param curveID  ID of the curve to store in the property.
 * \param curveType  TDF::TdfCurveType of the curve to store in the property.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa curve(), type()
 */
inline TDF::TdfStatus TdfProperty::setCurve( int curveID, TdfCurveType curveType )
{
  return static_cast<TDF::TdfStatus>( TdfProperty_setCurve( vData, curveID, curveType ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::setPart()
 */
/*!
 * \brief Sets the part ID and TDF::TdfSubPart of the property
 *
 *  This function sets the part of the property.  This also sets the type of
 *  the property to TDF::FluidPartTypeData
 *
 *  The const int TDF::NearestFluidID and TDF::NearestFluidToFaceID values can
 *  be specified.
 *
 * \param partID  ID of the part to store in the property.
 * \param subPart  TDF::TdfSubPart of the part to store in the property.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa part(), type()
 */
inline TDF::TdfStatus TdfProperty::setPart( int partID, TdfSubPart subPart )
{
  return static_cast<TDF::TdfStatus>( TdfProperty_setPart( vData, partID, subPart ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::setUseImportedData()
 */
/*!
 * \brief Sets the property to use imported data
 *
 *  This function sets the property to use imported data.  It also sets
 *  the type of the property to TDF::ImportedTypeData
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa type(), setUseCalculatedData()
 */
inline TDF::TdfStatus TdfProperty::setUseImportedData()
{
  return static_cast<TDF::TdfStatus>( TdfProperty_setUseImportedData( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::setUseSpatialData()
 */
/*!
 * \brief Sets the property to use spatial data
 *
 *  This function sets the property to use spatial data.  It also sets
 *  the type of the property to TDF::SpatialTypeData
 *
 *  The const int TDF::NearestSpatialPointID and TDF::NearestSpatialPointToFaceID
 *  values can be specified.
 *
 * \param option  Which spatial option to use
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa spatialOption(), setUseSpatialData()
 */
inline TDF::TdfStatus TdfProperty::setUseSpatialData( int option )
{
  return static_cast<TDF::TdfStatus>( TdfProperty_setUseSpatialData( vData, option ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::setUseSpatialData()
 */
/*!
 * \brief Sets the property to use spatial data
 *
 *  This function sets the property to use spatial data.  It also sets
 *  the type of the property to TDF::SpatialTypeData
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa spatialOption(), setUseSpatialData(int)
 */
inline TDF::TdfStatus TdfProperty::setUseSpatialData()
{
  return static_cast<TDF::TdfStatus>(
    TdfProperty_setUseSpatialData( vData, TDF::NearestSpatialPointID ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::setRoutine()
 */
/*!
 * \brief Sets the property's user routine information
 *
 *  This function sets the property's user routine data.  This also sets the type of
 *  the property to TDF::UserRoutineTypeData
 *
 * \param routine TdfRoutineProperty to store in the property.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa routine(), type()
 */
inline TDF::TdfStatus TdfProperty::setRoutine( const TdfRoutineProperty& routine )
{
  return static_cast<TDF::TdfStatus>( TdfProperty_setRoutine( vData, routine.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::setUseCalculatedData()
 */
/*!
 * \brief Sets the property to use calculated data
 *
 *  This function sets the property to use calculated data.  It also sets
 *  the type of the property to TDF::CalculatedTypeData
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa type(), setUseImportedData()
 */
inline TDF::TdfStatus TdfProperty::setUseCalculatedData()
{
  return static_cast<TDF::TdfStatus>( TdfProperty_setUseCalculatedData( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::setUseWeatherData()
 */
/*!
 * \brief Sets the property to use data from the weather file
 *
 *  This function sets the property to use data from the weather file.  It also
 *  sets the type of the property to TDF::WeatherTypeData
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa type()
 */
inline TDF::TdfStatus TdfProperty::setUseWeatherData()
{
  return static_cast<TDF::TdfStatus>( TdfProperty_setUseWeatherData( vData ) );
}

/*----------------------------------------------------------------------
 * TdfProperty::setUseInheritedData()
 */
/*!
 * \brief Sets the property to use data from another property
 *
 * This function sets the property to use data from another property.
 * It is to be used when dealing with design temperatures on layers.
 *
 * \if CppDoc
 *    \return  Returns TDF::Success upon successful completion.
 *             Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 */
inline TDF::TdfStatus TdfProperty::setUseInheritedData()
{
  return static_cast<TDF::TdfStatus>( TdfProperty_setUseInheritedData( vData ) );
}

/*----------------------------------------------------------------------
 * TdfProperty::setNotApplicableData()
 */
/*!
 * \brief Sets the property to be not applicable
 *
 * This function sets the property to be not applicable.
 * Set on part layers to indicate there is no design temperatures
 * for those layers.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 */
inline TDF::TdfStatus TdfProperty::setUseNotApplicableData()
{
  return static_cast<TDF::TdfStatus>( TdfProperty_setUseNotApplicableData( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::type()
 */
/*!
 * \brief Retrieves the property's type
 *
 *  This function retrieves the property's type.  The type is set by calling
 *  any of the following functions
 *   setValue(), setCurve(), setPart(), setUseImportedData(), setUseSpatialData(), setRoutine(),
 *   setUseCalculatedData(), or setUseWeatherData()
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setValue(), setCurve(), setPart(), setUseImportedData(), setUseSpatialData(), setRoutine(),
 *      setUseCalculatedData(), setUseWeatherData()
 */
inline TDF::TdfDataType TdfProperty::type() const
{
  return static_cast<TDF::TdfDataType>( TdfProperty_type( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::value()
 */
/*!
 * \brief Retrieves the property's value
 *
 *  This function retrieves the property's value.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the value stored in the property.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setValue()
 */
inline TDF::TdfStatus TdfProperty::value( float& value ) const
{
  return static_cast<TDF::TdfStatus>( TdfProperty_value( vData, &value ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::curve()
 */
/*!
 * \brief Retrieves the property's curve
 *
 *  This function retrieves the property's curve and curve type.
 *
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns a list [curve ID, curveType].
 *            - curveID: Curve ID stored in the property.
 *            - curveType: TdfCurveType stored in the property.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setCurve()
 */
inline TDF::TdfStatus TdfProperty::curve( int& curveID, TdfCurveType& curveType ) const
{
  int getCurveType = 0;
  int status = TdfProperty_curve( vData, &curveID, &getCurveType );
  curveType = static_cast<TDF::TdfCurveType>( getCurveType );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfProperty::part()
 */
/*!
 * \brief  Retrieves the part and sub part in the property
 *
 *   This function retrieves the part ID and the TDF::TdfSubPart
 *   for the property.
 *
 *   The part ID can also be one of TDF::NearestFluidID or
 *   TDF::NearestFluidToFaceID.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns a list [partID, subPart].
 *            - partID: ID stored in the property.
 *            - subPart: TdfSubPart stored in the property.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setPart()
 */
inline TDF::TdfStatus TdfProperty::part( int& partID, TdfSubPart& subPart ) const
{
  int getSubPart = 0;
  int status = TdfProperty_part( vData, &partID, &getSubPart );
  subPart = static_cast<TDF::TdfSubPart>( getSubPart );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfProperty::routine()
 */
/*!
 * \brief Retrieves the user routine in the property
 *
 *   This function retrieves the TdfRoutineProperty for the property.  The
 *   TdfRoutineProperty stores the user routine information if the type is
 *   TDF::UserRoutineTypeData.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the TdfRoutineProperty stored in the property.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setRoutine()
 */
inline TDF::TdfStatus TdfProperty::routine( TdfRoutineProperty& routine ) const
{
  return static_cast<TDF::TdfStatus>( TdfProperty_routine( vData, routine.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfProperty::spatialOption()
 */
/*!
 * \brief  Retrieves the spatial option in the property
 *
 *   This function retrieves the option used for spatial points, one of
 *   TDF::NearestSpatialPointID or TDF::NearestSpatialPointToFaceID.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the spatial option stored in the property.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setUseSpatialData(), setUseSpatialData(int)
 */
inline TDF::TdfStatus TdfProperty::spatialOption( int& option ) const
{
  return static_cast<TDF::TdfStatus>( TdfProperty_spatialOption( vData, &option ) );
}

inline void TdfProperty::setInternalData( const Property& prop )
{
  TdfProperty_setInternalData( vData, &prop );
}

inline const Property& TdfProperty::internalData() const
{
  return *TdfProperty_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_PROPERTY_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfroutineproperty.h
 *  \brief Definition of TdfRoutineProperty class.
 *
 *  A TdfRoutineProperty is contained in a TdfProperty.  It encapsulates any
 *  user routine data that is neeeded by a TdfProperty.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2004  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ROUTINE_PROPERTY_H
#  define TAI_TDF_ROUTINE_PROPERTY_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfroutineproperty-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class PropertyInternal;
class TdfRoutinePropertyInternal;

/*!
 * \class TdfRoutineProperty
 * \brief Data class that stores a single user routine property
 *
 *  This class stores information to describe a user routine property
 *
 */
class TdfRoutineProperty : public TDF
{
public:
  TdfRoutineProperty();
  ~TdfRoutineProperty();
  TdfRoutineProperty( const TdfRoutineProperty& );
  TdfRoutineProperty& operator=( const TdfRoutineProperty& );

  friend bool operator==( const TdfRoutineProperty&, const TdfRoutineProperty& );
  friend bool operator!=( const TdfRoutineProperty&, const TdfRoutineProperty& );

  void setId( int id );
  void setUserData( const char* str );

  int id() const;
  const char* userData() const;

private:
  TdfRoutinePropertyInternal* vData;

  friend class TdfTest;
  friend class TdfProperty;
  friend class TdfSolutionParameters;

  void setInternalData( const Property& );
  const Property& internalData() const;
};


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfRoutineProperty::TdfRoutineProperty
 */
/*!
 * \brief  Default constructor
 *
 *  Creates a TdfRoutineProperty with the following default settings:
 *  <table>
 *   <tr><td> Routine Id      </td><td> TDF::InvalidID               </td></tr>
 *   <tr><td> Routine String  </td><td> (empty)                      </td></tr>
 *   <tr><td> Routine Type    </td><td> TDF::TdfTemperatureRoutine   </td></tr>
 *  </table>
 *
 *  This class is used to describe a user routine property.
 *
 * \sa  TdfRoutineProperty(const TdfRoutineProperty &), ~TdfRoutineProperty()
 */
inline TdfRoutineProperty::TdfRoutineProperty()
{
  vData = TdfRoutineProperty_Constructor();
}


/*----------------------------------------------------------------------
 *  TdfRoutineProperty::~TdfRoutineProperty
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfRoutineProperty(), TdfRoutineProperty(const TdfRoutineProperty &)
 */
inline TdfRoutineProperty::~TdfRoutineProperty()
{
  TdfRoutineProperty_Destructor( vData );
}


/*----------------------------------------------------------------------
 *  TdfRoutineProperty::TdfRoutineProperty
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a TdfRoutineProperty that is a copy of another property
 *
 * \param src  TdfRoutineProperty to copy data from
 *
 * \sa  TdfRoutineProperty(), ~TdfRoutineProperty(), operator=()
 */
inline TdfRoutineProperty::TdfRoutineProperty( const TdfRoutineProperty& src )
{
  vData = TdfRoutineProperty_CopyConstructor( src.vData );
}


/*----------------------------------------------------------------------
 *  TdfRoutineProperty::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfRoutineProperty to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfRoutineProperty(const TdfRoutineProperty &)
 */
inline TdfRoutineProperty& TdfRoutineProperty::operator=( const TdfRoutineProperty& src )
{
  TdfRoutineProperty_OperatorAssignment( vData, src.vData );
  return *this;
}


/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfRoutineProperty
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
inline bool operator==( const TdfRoutineProperty& lhs, const TdfRoutineProperty& rhs )
{
  return TaiIntToBool( TdfRoutineProperty_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfRoutineProperty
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
inline bool operator!=( const TdfRoutineProperty& lhs, const TdfRoutineProperty& rhs )
{
  return TaiIntToBool( TdfRoutineProperty_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfRoutineProperty::setId()
 */
/*!
 * \brief Sets the TdfExternalRoutine id for this TdfRoutineProperty.
 *
 *   This function sets the id of a TdfExternalRoutine in this
 *   TdfRoutineProperty.
 *
 * \param id  ID to assign to the routine property.
 *
 * \if CppDoc
 *   \return  (void)
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa id()
 */
inline void TdfRoutineProperty::setId( int id )
{
  TdfRoutineProperty_setId( vData, id );
}


/*----------------------------------------------------------------------
 *  TdfRoutineProperty::id()
 */
/*!
 * \brief Retrieves the routine id.
 *
 *   This function retrieves the TdfExternalRoutine id from this
 *   TdfRoutineProperry.
 *
 * \return  Returns the id of the TdfExternalRoutine applied.
 *
 * \if PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setId()
 */
inline int TdfRoutineProperty::id() const
{
  return TdfRoutineProperty_id( vData );
}


/*----------------------------------------------------------------------
 *  TdfRoutineProperty::setUserData()
 */
/*!
 * \brief Sets the user data for this routine property.
 *
 *   This function sets the user data in this TdfRoutineProperty.  The user
 *   data is a string that can be different for each TdfProperty.
 *
 * \param str  User data string to assign to the routine property.
 *
 * \if CppDoc
 *   \return  (void)
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  userData()
 */
inline void TdfRoutineProperty::setUserData( const char* str )
{
  TdfRoutineProperty_setUserData( vData, str );
}


/*----------------------------------------------------------------------
 *  TdfRoutinePropertY::userData()
 */
/*!
 * \brief  Retrieves the user data from the routine property.
 *
 *   This function retrieves the user data within this TdfRoutineProperty
 *
 * \if CppDoc
 *   \return  A const char pointer to the user data.
 * \elseif PyDoc
 *   \return  Returns the user data string stored in the TdfRoutineProperty.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setUserData()
 */
inline const char* TdfRoutineProperty::userData() const
{
  return TdfRoutineProperty_userData( vData );
}


inline void TdfRoutineProperty::setInternalData( const Property& data )
{
  TdfRoutineProperty_setInternalData( vData, &data );
}

inline const Property& TdfRoutineProperty::internalData() const
{
  return *TdfRoutineProperty_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_ROUTINE_PROPERTY_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

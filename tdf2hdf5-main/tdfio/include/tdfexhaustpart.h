/*!
 *  \file  tdfexhaustpart.h
 *  \brief Definition of TdfExhaustStreamPart class.
 *
 *  This file contains the definition of the TdfExhaustStreamPart class,
 *  which is a class provided for specifying the part properties for
 *  an exhaust type part.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2016  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_EXHAUST_PART
#  define TAI_TDF_EXHAUST_PART

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include <ostream>

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfexhaustpart-wrapper.h"
#  include "tdfglobal.h"
#  include "tdfproperty.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class ExhaustStreamPartData;
class TdfProperty;
class TdfExhaustStreamPartInternal;

/*!
 * \class TdfExhaustStreamPart
 * \brief Data class for specifying exhaust stream part properties
 *
 *  Exhaust stream type parts require additional properties that are not
 *  available in the standard TdfPart class.  The exhaust stream specific
 *  properties are specified using this data class.
 *
 * \sa TdfPart
 */
class TdfExhaustStreamPart : public TDF
{
public:
  TdfExhaustStreamPart();
  ~TdfExhaustStreamPart();
  TdfExhaustStreamPart( const TdfExhaustStreamPart& src );
  TdfExhaustStreamPart& operator=( const TdfExhaustStreamPart& src );

  friend bool operator==( const TdfExhaustStreamPart& lhs, const TdfExhaustStreamPart& rhs );
  friend bool operator!=( const TdfExhaustStreamPart& lhs, const TdfExhaustStreamPart& rhs );

  friend std::ostream& operator<<( std::ostream& os, const TdfExhaustStreamPart& rhs );

  TdfStatus setEngineSpeed( const TdfProperty& property );
  TdfStatus engineSpeed( TdfProperty& property ) const;
  TdfStatus setExhaustGasTemperature( const TdfProperty& temp );
  TdfStatus exhaustGasTemperature( TdfProperty& temp ) const;
  TdfStatus setExhaustGasMassFlow( const TdfProperty& massFlow );
  TdfStatus exhaustGasMassFlow( TdfProperty& massFlow ) const;

private:
  TdfExhaustStreamPartInternal* vData;

  friend class TdfPart;

  void setInternalData( const ExhaustStreamPartData& exhauststreampart );
  const ExhaustStreamPartData& internalData() const;
};

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfExhaustStreamPart::TdfExhaustStreamPart
 */
/*!
 * \brief  Default constructor
 */
inline TdfExhaustStreamPart::TdfExhaustStreamPart()
{
  vData = TdfExhaustStreamPart_Constructor();
}


/*---------------------------------------------------------------------
 *       TdfExhaustStreamPart::~TdfExhaustStreamPart()
 */
/*!
 * \brief Destructor
 */
inline TdfExhaustStreamPart::~TdfExhaustStreamPart()
{
  TdfExhaustStreamPart_Destructor( vData );
}


/*----------------------------------------------------------------------
 *  TdfExhaustStreamPart::TdfExhaustStreamPart
 */
/*!
 * \brief  Copy constructor
 * \param src  Instance of class to copy from
 */
inline TdfExhaustStreamPart::TdfExhaustStreamPart( const TdfExhaustStreamPart& src )
{
  vData = TdfExhaustStreamPart_CopyConstructor( src.vData );
}


/*----------------------------------------------------------------------
 *  TdfExhaustStreamPart::operator=
 */
/*!
 * \brief  Assignment operator
 * \param src  Instance of class to copy from
 * \return  Returns the dereferenced 'this' pointer
 */
inline TdfExhaustStreamPart& TdfExhaustStreamPart::operator=( const TdfExhaustStreamPart& src )
{
  TdfExhaustStreamPart_OperatorAssignment( vData, src.vData );
  return *this;
}


/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfExhaustStreamPart
 * \brief   Equality operator
 *
 *  Compares the two instances of the class to see if they are identical
 *
 * \param lhs  Instance on left hand side of the operator
 * \param rhs  Instance on right hand side of the operator
 *
 * \return  Returns true if the instances are identical, false otherwise
 *
 * \sa  operator!=()
 */
inline bool operator==( const TdfExhaustStreamPart& lhs, const TdfExhaustStreamPart& rhs )
{
  return TaiIntToBool( TdfExhaustStreamPart_OperatorEquality( lhs.vData, rhs.vData ) );
}


/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfExhaustStreamPart
 * \brief   Inequality operator
 *
 *  Compares the two instances of the class to see if they are different
 *
 * \param lhs  Instance on left hand side of the operator
 * \param rhs  Instance on right hand side of the operator
 *
 * \return  Returns true if the instances are different, false if they
 *          are identical.
 *
 * \sa  operator==()
 */
inline bool operator!=( const TdfExhaustStreamPart& lhs, const TdfExhaustStreamPart& rhs )
{
  return TaiIntToBool( TdfExhaustStreamPart_OperatorInequality( lhs.vData, rhs.vData ) );
}


/*!
 * \brief operator << overloads the stream operator to write the content of
 *        the TdfExhaustStreamPartInternal class.
 * \param os  The ostream to write to
 * \param rhs The object to write
 * \return Returns a reference to the ostream used to write to.
 */
inline std::ostream& operator<<( std::ostream& os, const TdfExhaustStreamPart& rhs )
{
  os << TdfExhaustStreamPart_OperatorStreamInsertion( rhs.vData );
  return os;
}


/*---------------------------------------------------------------------
 *       TdfExhaustStreamPart::setEngineSpeed()
 */
/*!
 * \brief Sets the engine speed when given a value or curve data. Verifies
 *        that the curve set for speed is of Angular Velocity, and verifies
 *        the value set for speed is a positive value.
 *
 * \param property TdfProperty that stores the engine speed, in RPM.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successfully setting engine speed,
 *            otherwise returns TDF::Failure.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfExhaustStreamPart::setEngineSpeed( const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>(
    TdfExhaustStreamPart_setEngineSpeed( vData, property.vData ) );
}


/*---------------------------------------------------------------------
 *       TdfExhaustStreamPart::engineSpeed()
 */
/*!
 * \brief TdfExhaustStreamPart::engineSpeed gets the engineSpeed of our ExhaustStreamPart.
 *
 * \if CppDoc
 *   \param property Return value.  The corresponding speed of the engine, in RPM.
 *
 *   \return  Returns TDF::Success upon successfully retrieving engine speed,
 *            otherwise returns TDF::Failure.
 * \elseif PyDoc
 *   \return Returns TdfProperty containing the corresponding speed of the engine,
 *           in RPM.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfExhaustStreamPart::engineSpeed( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfExhaustStreamPart_engineSpeed( vData, property.vData ) );
}


/*---------------------------------------------------------------------
 *       TdfExhaustStreamPart::setExhaustGasTemperature()
 */
/*!
 * \brief Sets the exhaust gas temperature as either a value or curve.
 *
 * \param temp  The temperature, in Kelvin.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successfully setting exhaust temperature,
 *            otherwise returns TDF::Failure.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfExhaustStreamPart::setExhaustGasTemperature( const TdfProperty& temp )
{
  return static_cast<TDF::TdfStatus>(
    TdfExhaustStreamPart_setExhaustGasTemperature( vData, temp.vData ) );
}


/*---------------------------------------------------------------------
 *       TdfExhaustStreamPartInternal::exhaustGasTemperature()
 */
/*!
 * \brief TdfExhaustStreamPart::exhaustGasTemperature gets the exhaust gas temperature
 *
 * \if CppDoc
 *   \param temp  Return Value. The temperature of the exhaust gas, in Kelvin.
 *
 *   \return  Returns TDF::Success upon successfully retrieving exhaust temperature,
 *            otherwise returns TDF::Failure.
 * \elseif PyDoc
 *   \return Returns TdfProperty containing the temperature of the exhaust gas,
 *           in Kelvin.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfExhaustStreamPart::exhaustGasTemperature( TdfProperty& temp ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfExhaustStreamPart_exhaustGasTemperature( vData, temp.vData ) );
}


/*---------------------------------------------------------------------
 *       TdfExhaustStreamPart::setExhaustGasMassFlow()
 */
/*!
 * \brief Sets the exhaust gas mass flow as either a value or curve.
 *
 * \param massFlow  The mass flow, in kg/s.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successfully setting mass flow,
 *            otherwise returns TDF::Failure.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfExhaustStreamPart::setExhaustGasMassFlow( const TdfProperty& massFlow )
{
  return static_cast<TDF::TdfStatus>(
    TdfExhaustStreamPart_setExhaustGasMassFlow( vData, massFlow.vData ) );
}


/*---------------------------------------------------------------------
 *       TdfExhaustStreamPart::exhaustGasMassFlow()
 */
/*!
 * \brief Gets the exhaust gas mass flow from the exhaust stream part.
 *
 * \if CppDoc
 *   \param massFlow Return Value. The exhaust gas mass flow, in kg/s.
 *
 *   \return  Returns TDF::Success upon successfully retrieving mass flow,
 *            otherwise returns TDF::Failure.
 * \elseif PyDoc
 *   \return  Returns TdfProperty containing the mass flow rate of the
 *            exhaust gas, in kg/s.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfExhaustStreamPart::exhaustGasMassFlow( TdfProperty& massFlow ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfExhaustStreamPart_exhaustGasMassFlow( vData, massFlow.vData ) );
}


inline void TdfExhaustStreamPart::setInternalData( const ExhaustStreamPartData& exhauststreampart )
{
  TdfExhaustStreamPart_setInternalData( vData, &exhauststreampart );
}

inline const ExhaustStreamPartData& TdfExhaustStreamPart::internalData() const
{
  return *TdfExhaustStreamPart_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif /* end #ifndef TAI_TDF_EXHAUST_PART */
/*--------------------------------------------------------------------
  End of file
  --------------------------------------------------------------------*/

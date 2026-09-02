/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfconvectionrecord.h
 *  \brief Declaration of TdfConvectionRecord class.
 *
 *  This file contains the declaration of the TdfConvectionRecord
 *  class.  This class is used to manage a single time record of
 *  imported convection data (h-coefficient and fluid film
 *  temperature).  A TdfIO object can contain records at multiple
 *  times, however, not at duplicate times (e.g. two separate records
 *  cannot exist at the same time step value).  The member functions
 *  in this class can be used to retrieve and/or change the time value
 *  of a record and the data values for h and Tf independently.  In
 *  order for any changes to be saved in the TdfIO object, the
 *  TdfConvectionRecord must be set in the TdfIO object.
 *
 */
/*--------------------------------------------------------------------
  Copyright (C)  2005  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_CONVECTION_RECORD_H
#  define TAI_TDF_CONVECTION_RECORD_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include <vector>

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfconvectionrecord-wrapper.h"
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/
class CfdGlobalImportData;
class ElementBCRecord;
class TdfConvectionRecordPrivate;

/*!
 * \class TdfConvectionRecord
 * \brief <b>Class for accessing and modifying imported convection data.</b>
 *
 * This class stores per-element convection data.  This data will be used by the
 * thermal solution for all parts that are set to use imported data for convection.
 *
 * \note This data is an input only and is separate from the convection data in
 * the thermal results.
 *
 */
class TdfConvectionRecord : public TDF
{
public:
  TdfConvectionRecord();
  TdfConvectionRecord( const TdfConvectionRecord& src );
  ~TdfConvectionRecord();
  TdfConvectionRecord& operator=( const TdfConvectionRecord& src );

  int recordSize() const;

  TdfStatus setHCoefficient( int elemID, float h, TdfFace face = TDF::Front );
  TdfStatus setFluidTemperature( int elemID, float Tf, TdfFace face = TDF::Front );
  TdfStatus setVelocity( int elemID,
                         float xVel,
                         float yVel,
                         float zVel,
                         TdfFace face = TDF::Front );

  TdfStatus hCoefficient( int elemID, TdfFace face, float& h ) const;
  TdfStatus fluidTemperature( int elemID, TdfFace face, float& Tf ) const;
  TdfStatus velocity( int elemID, TdfFace face, float& xVel, float& yVel, float& zVel ) const;

  TdfStatus setInputType( TdfImportedConvectionInputType type );
  TdfImportedConvectionInputType inputType() const;

  TdfStatus setTime( double time );
  double time() const;

  TdfStatus setSpeed( double speed );
  double speed() const;

  TdfStatus setMultiVariableInputValues( const std::vector<double>& values );
  std::vector<double> multiVariableInputValues() const;

  // Deprecated functions
  TdfStatus setInputTypeAndValue( TdfImportedConvectionInputType type, double value );
  TdfStatus inputTypeAndValue( TdfImportedConvectionInputType& type, double& value ) const;
  // end deprecated functions

private:
  friend class TdfIO;
  friend class TdfIoData;

  void setInternalData( int nMappedRecords,
                        int* elemID,
                        const ElementBCRecord* bcRecord,
                        const CfdGlobalImportData* globalImportData );
  int internalData( int nMappedRecords, int* elemID, ElementBCRecord* bcRecord ) const;

private:
  TdfConvectionRecordInternal* vData;
};

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfConvectionRecord::TdfConvectionRecord()
 */
/*!
 * \brief  Default constructor
 *
 *  Creates a TdfConvectionRecord with the following default settings:
 *  \verbatim
      Input Type            TDF::TimeInput
      input Value           0 sec
      Number of h/Tf pairs  0
    \endverbatim
 *
 * \sa  ~TdfConvectionRecord(), TdfConvectionRecord(const TdfConvectionRecord &)
 */
inline TdfConvectionRecord::TdfConvectionRecord()
{
  vData = TdfConvectionRecord_Constructor();
}

/*----------------------------------------------------------------------*/
/*!
 * \brief  Destructor
 *
 * \sa  TdfConvectionRecord(), TdfConvectionRecord(const TdfConvectionRecord &)
 */
inline TdfConvectionRecord::~TdfConvectionRecord()
{
  TdfConvectionRecord_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord( const TdfConvectionRecord &src )
 */
/*!
 * \brief  Copy constructor
 *
 * \param src  Instance of class to copy from
 *
 * \sa TdfConvectionRecord(), ~TdfConvectionRecord(), operator=()
 */
inline TdfConvectionRecord::TdfConvectionRecord( const TdfConvectionRecord& src )
{
  vData = TdfConvectionRecord_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  Instance of class to copy from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfConvectionRecord(const TdfConvectionRecord &)
 */
inline TdfConvectionRecord& TdfConvectionRecord::operator=( const TdfConvectionRecord& src )
{
  TdfConvectionRecord_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::recordSize
 */
/*!
 * \brief  Returns the number of data elements in a record
 *
 *  Each data element contains two pairs of values - one to hold the
 *  h-coefficient and the other to hold the fluid film temperature.  One
 *  pair is for the element front side and the other for the back side.
 *
 * \return  The number of data elements in a record
 *
 */
inline int TdfConvectionRecord::recordSize() const
{
  return TdfConvectionRecord_recordSize( vData );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::setHCoefficient
 */
/*!
 * \brief  Sets the h-coefficient for an element
 *
 *  The convective h coefficient must be set in a TdfConvectionRecord
 *  if TdfPart::CFD type convection is specified in the Part data.  If
 *  that convection type is not set, setting this value will have
 *  absolutely no effect on the thermal model.
 *
 * \param elemID  ID number for the element (must be >= 1).
 * \param h  H coefficient to set for this element (W/m^2-K).
 * \param face  If 'face' is TDF::Front, the convection coefficient of the
 *              front side of the element will be set.  If 'face'
 *              is TDF::Back, the convection coefficient of the back side of
 *              the element will be set (only applicable with two
 *              sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa hCoefficient(), setFluidTemperature(), setVelocity()
 */
inline TDF::TdfStatus TdfConvectionRecord::setHCoefficient( int elemID, float h, TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfConvectionRecord_setHCoefficient( vData, elemID, h, static_cast<TDF::TdfFace>( face ) ) );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::setFluidTemperature
 */
/*!
 * \brief  Sets the fluid temperature to use with the element's h-coefficient
 *
 *  If the convection type for the part associated with this element ID part
 *  is set to TdfPart::CFD, this parameter must be set or a temperature of
 *  0 Kelvin will be used when computing the convective heat transfer.
 *
 * \param elemID  ID number for the element (must be >= 1).
 * \param Tf  Temperature of the fluid surrounding this element ID (Kelvin)
 * \param face  If 'face' is TDF::Front, the fluid temperature of the
 *              front side of the element will be set.  If 'face'
 *              is TDF::Back, the fluid temperature  of the back side of
 *              the element will be set (only applicable with two
 *              sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  fluidTemperature(), setHCoefficient(), setVelocity()
 */
inline TDF::TdfStatus TdfConvectionRecord::setFluidTemperature( int elemID, float Tf, TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfConvectionRecord_setFluidTemperature( vData,
                                             elemID,
                                             Tf,
                                             static_cast<TDF::TdfFace>( face ) ) );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::setVelocity()
 */
/*!
 * \brief  Sets the element-level fluid velocity
 *
 *  If the convection type for the part associated with this element ID part
 *  is set to TdfPart::Library and the library convection's flow speed is set
 *  to Imported.
 *
 * \param elemID  ID number for the element (must be >= 1).
 * \param xVel    X-component of the fluid velocity (m/s)
 * \param yVel    Y-component of the fluid velocity (m/s)
 * \param zVel    Z-component of the fluid velocity (m/s)
 * \param face    If 'face' is TDF::Front, the velocity of the front side of
 *                the element will be set.  If 'face' is TDF::Back, the
 *                velocity of the back side of the element will be set (only
 *                applicable with two sided elements).
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  velocity(), setHCoefficient(), setFluidTemperature()
 */
inline TDF::TdfStatus TdfConvectionRecord::setVelocity( int elemID,
                                                        float xVel,
                                                        float yVel,
                                                        float zVel,
                                                        TdfFace face )
{
  return static_cast<TDF::TdfStatus>(
    TdfConvectionRecord_setVelocity( vData,
                                     elemID,
                                     xVel,
                                     yVel,
                                     zVel,
                                     static_cast<TDF::TdfFace>( face ) ) );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::hCoefficient
 */
/*!
 * \brief  Retrieves the convective h coefficient for a specified element
 *
 *  This convective h coefficient is only valid if the TdfPart::CFD
 *  convection type is set in the part data of the specified element.
 *
 * \param elemID  ID number for the element (must be >= 1).
 * \param face  If 'face' is TDF::Front, the convection coefficient of the
 *              front side of the element will be returned.  If 'face'
 *              is TDF::Back, the convection coefficient of the back side of
 *              the element will be returned (only applicable with two
 *              sided elements).
 *
 * \if CppDoc
 *   \param h  Return value. h coefficient set for this element [W/m<sup>2</sup>-K].
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns h coefficient set for this element [W/m^2K].
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setHCoefficient(), fluidTemperature(), velocity()
 */
inline TDF::TdfStatus TdfConvectionRecord::hCoefficient( int elemID, TdfFace face, float& h ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfConvectionRecord_hCoefficient( vData, elemID, static_cast<TDF::TdfFace>( face ), &h ) );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::fluidTemperature
 */
/*!
 * \brief  Retrieves the temperature of the fluid surrounding the specified
 *         element
 *
 *  This fluid temperature is only valid if the TdfPart::CFD convection
 *  type is set in the part data of the specified element.
 *
 * \param elemID  ID number for the element (must be >= 1).
 * \param face  If 'face' is TDF::Front, the fluid temperature of the
 *              front side of the element will be returned.  If 'face'
 *              is TDF::Back, the fluid temperature  of the back side of
 *              the element will be returned (only applicable with two
 *              sided elements).
 *
 * \if CppDoc
 *   \param Tf  Return value. The fluid temperature in Kelvin that has been set for
 *              the specified element.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the fluid temperature in Kelvin that has been set for
 *              the specified element.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setFluidTemperature(), hCoefficient(), velocity()
 */
inline TDF::TdfStatus TdfConvectionRecord::fluidTemperature( int elemID,
                                                             TdfFace face,
                                                             float& Tf ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfConvectionRecord_fluidTemperature( vData, elemID, static_cast<TDF::TdfFace>( face ), &Tf ) );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::velocity()
 */
/*!
 * \brief  Retrieves the element-level fluid velocity
 *
 *  If the convection type for the part associated with this element ID part
 *  is set to TdfPart::Library and the library convection's flow speed is set
 *  to Imported.
 *
 * \param elemID  ID number for the element (must be >= 1).
 * \param face    If 'face' is TDF::Front, the velocity of the front side of
 *                the element will be retrieved.  If 'face' is TDF::Back, the
 *                velocity of the back side of the element will be set only
 *                applicable with two sided elements).
 *
 * \if CppDoc
 *   \param xVel    Return value. X-component of the fluid velocity (m/s).
 *   \param yVel    Return value. Y-component of the fluid velocity (m/s).
 *   \param zVel    Return value. Z-component of the fluid velocity (m/s).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [xVel, yVel, zVel]
 *           - xVel: X-component of the fluid velocity (m/s).
 *           - yVel: Y-component of the fluid velocity (m/s).
 *           - zVel: Z-component of the fluid velocity (m/s).
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setVelocity(), setHCoefficient(), setFluidTemperature()
 */
inline TDF::TdfStatus TdfConvectionRecord::velocity( int elemID,
                                                     TdfFace face,
                                                     float& xVel,
                                                     float& yVel,
                                                     float& zVel ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfConvectionRecord_velocity( vData,
                                  elemID,
                                  static_cast<TDF::TdfFace>( face ),
                                  &xVel,
                                  &yVel,
                                  &zVel ) );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::inputTypeAndValue()
 */
/*!
 * \brief  Retrieves the input type and input value of a convection record.
 *
 * \deprecated
 *  This function will be removed in a future version of the Tdf Library.
 *
 * \param  type   (Return Value) The input type of the record
 * \param  value  (Return Value) The input value of a convection record. If input
 *                type is TDF::TimeInput, the value is in seconds relative to
 *                the 0 time of the solution. If the model is a natural
 *                environment model, time 0 is defined as
 *                TdfSolutionParameters::curveStartTime().
 *                If input type is TDF::SpeedInput the value is in m/s.
 *                If input type is TDF::ScaledVsTimeInput or
 *                TDF::MultiVariableInput the value is not used and thus is unitless.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setInputTypeAndValue()
 */
inline TDF::TdfStatus TdfConvectionRecord::inputTypeAndValue( TdfImportedConvectionInputType& type,
                                                              double& value ) const
{
  int type_ = static_cast<int>( TDF::TimeInput );
  int status = TdfConvectionRecord_inputTypeAndValue( vData, &type_, &value );
  type = static_cast<TDF::TdfImportedConvectionInputType>( type_ );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::setInputType()
 */
/*!
 * \brief  Sets the input type of a convection record.
 *
 * \param  type  The input type of the record
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  inputType()
 */
inline TDF::TdfStatus TdfConvectionRecord::setInputType( TDF::TdfImportedConvectionInputType type )
{
  return static_cast<TDF::TdfStatus>( TdfConvectionRecord_setInputType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::inputType()
 */
/*!
 * \brief  Retrieves the input type of a convection record.
 *
 * \return  Returns the input type of the convection record.
 *
 * \sa  multiVariableInputValues()
 */
inline TDF::TdfImportedConvectionInputType TdfConvectionRecord::inputType() const
{
  return static_cast<TDF::TdfImportedConvectionInputType>( TdfConvectionRecord_inputType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::setTime()
 */
/*!
 * \brief  Sets the input time of a convection record.
 *
 *  Calling this function sets the record input type to TDF::TimeInput.
 *
 * \param  time  The input time of the record (s)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  time()
 */
inline TDF::TdfStatus TdfConvectionRecord::setTime( double time )
{
  return static_cast<TDF::TdfStatus>( TdfConvectionRecord_setTime( vData, time ) );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::time()
 */
/*!
 * \brief  Retrieves the input time of a convection record.
 *
 * \return  Returns the input time of the convection record (s)
 *
 * \sa  setTime()
 */
inline double TdfConvectionRecord::time() const
{
  return TdfConvectionRecord_time( vData );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::setSpeed()
 */
/*!
 * \brief  Sets the input speed of a convection record.
 *
 *  Calling this function sets the record input type to TDF::SpeedInput.
 *
 * \param  speed  The input speed of the record (m/s)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  speed()
 */
inline TDF::TdfStatus TdfConvectionRecord::setSpeed( double speed )
{
  return static_cast<TDF::TdfStatus>( TdfConvectionRecord_setSpeed( vData, speed ) );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::speed()
 */
/*!
 * \brief  Retrieves the input speed of a convection record.
 *
 * \return  Returns the input speed of the convection record (m/s)
 *
 * \sa  setSpeed()
 */
inline double TdfConvectionRecord::speed() const
{
  return TdfConvectionRecord_speed( vData );
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::multiVariableInputValues()
 */
/*!
 * \brief  Retrieves the input values of a convection record.
 *
 *  The associated input type must be TDF::MultiVariableInput.
 *
 * \return  Returns the input values for each variable of a multi-variable
 *          convection record. See the documentation for TDF::TdfCurveType
 *          to see the units for each input variable based on its defined type.
 *
 * \sa  inputType(), setMultiVariableInputValues(),
 *      TdfIO::numberOfConvectionVariableTypes(), TdfIO::convectionVariableType()
 */
inline std::vector<double> TdfConvectionRecord::multiVariableInputValues() const
{
  const int nVals = TdfConvectionRecord_multiVariableInputValuesCount( vData );
  std::vector<double> values( nVals, 0.0 );
  if ( nVals > 0 ) TdfConvectionRecord_multiVariableInputValues( vData, &values[0], nVals );
  return values;
}

/*----------------------------------------------------------------------
 *  TdfConvectionRecord::setInputTypeAndValue()
 */
/*!
 * \brief  Sets the input type and input value of a convection record.
 *
 * \deprecated
 *  This function will be removed in a future version of the Tdf Library.
 *
 * \param type   The input type of the record
 * \param value  The input value. For input type of TDF::TimeInput, the value is
 *               seconds. For input type of TDF::SpeedInput, the value is in m/s.
 *               For TDF::ScaledVsTimeInput or TDF::MultiVariableInput the value
 *               is not used and thus is unitless.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  inputTypeAndValue()
 */
inline TDF::TdfStatus TdfConvectionRecord::setInputTypeAndValue(
  TdfImportedConvectionInputType type,
  double value )
{
  return static_cast<TDF::TdfStatus>(
    TdfConvectionRecord_setInputTypeAndValue( vData,
                                              static_cast<TDF::TdfImportedConvectionInputType>(
                                                type ),
                                              value ) );
}


/*----------------------------------------------------------------------
 *  TdfConvectionRecord::setMultiVariableInputValues()
 */
/*!
 * \brief  Sets the input values of a convection record.
 *
 *  Calling this function sets the record input type to TDF::MultiVariableInput.
 *
 * \param values  The input values for each defined convection variable.
 *                See the documentation for TDF::TdfCurveType to see the units
 *                for each input variable based on its defined type.
 *
 * \if CppDoc
 *  \return  Returns TDF::Success upon successful completion.
 *           Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa multiVariableInputValues(), TdfIO::numberOfConvectionVariableTypes(),
 *     TdfIO::convectionVariableType()
 */
inline TDF::TdfStatus TdfConvectionRecord::setMultiVariableInputValues(
  const std::vector<double>& values )
{
  return static_cast<TDF::TdfStatus>(
    TdfConvectionRecord_setMultiVariableInputValues( vData, &values[0], (int)values.size() ) );
}


inline void TdfConvectionRecord::setInternalData( int nMappedRecords,
                                                  int* elemID,
                                                  const ElementBCRecord* bcRecord,
                                                  const CfdGlobalImportData* globalImportData )
{
  TdfConvectionRecord_setInternalData( vData, nMappedRecords, elemID, bcRecord, globalImportData );
}

inline int TdfConvectionRecord::internalData( int nMappedRecords,
                                              int* elemID,
                                              ElementBCRecord* bcRecord ) const
{
  return TdfConvectionRecord_internalData( vData, nMappedRecords, elemID, bcRecord );
}


/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_CONVECTION_RECORD_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put any code beyond the above #endif
  --------------------------------------------------------------------*/

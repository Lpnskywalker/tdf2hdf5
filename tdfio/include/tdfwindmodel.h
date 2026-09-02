/** @addtogroup solvergroup
 *
 *  @{
 */

/*!
 *  \file  tdfwindmodel.h
 *  \brief Definition of TdfWindModel class.
 *
 *  This file contains the definition of the TdfWindModel class, which
 *  is a class for specifying the wind convection model
 */
/*--------------------------------------------------------------------
  Copyright (C)  2002  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_WIND_MODEL_H
#  define TAI_TDF_WIND_MODEL_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"
#  include "tdfwindmodel-wrapper.h"

#  include "tdfbase.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfWindModelInternal;
class WindModelData;

/*!
 * \class TdfWindModel
 * \brief Data class for specifying the wind convection model
 *
 *  Multiple models are supported for wind convection.  This data
 *  class holds the data that specifies which model is to be used.
 *
 *  There are currently three supported models:
 *  <ol>
 *    <li> TdfWindModel::LowTurbulence
 *    <li> TdfWindModel::LinearModel
 *    <li> TdfWindModel::PowerLawModel
 *  </ol>
 */
class TdfWindModel : public TDF
{
public:
  TdfWindModel();
  TdfWindModel( const TdfWindModel& src );
  ~TdfWindModel();

  TdfWindModel& operator=( const TdfWindModel& src );

  friend bool operator==( const TdfWindModel& lhs, const TdfWindModel& rhs );
  friend bool operator!=( const TdfWindModel& lhs, const TdfWindModel& rhs );

  enum TdfWindModelType { LowTurbulence, LinearModel, PowerLawModel };
  enum TdfWindSubModelType { UserDefined, McAdams, LovedayAndTaki, TCM2 };

  TdfStatus setWindModel( TdfWindModelType model, TdfWindSubModelType subModel );
  TdfStatus setConstant1( float value );
  TdfStatus setConstant2( float value );
  TdfStatus setConstant3( float value );
  TdfStatus setConstant4( float value );


  TdfWindModelType windModel() const;
  TdfWindSubModelType windSubModel() const;
  float constant1() const;
  float constant2() const;
  float constant3() const;
  float constant4() const;

private:
  friend class TdfIO;
  friend class TdfTest;

  TdfWindModelInternal* vData;

  void setInternalData( const WindModelData& wind );
  void internalData( WindModelData& wind ) const;
};

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*!
 * \enum  TdfWindModel::TdfWindModelType
 *
 *  Enumerated type that specifies the wind convection model that will
 *  be used for modeling the wind convection coefficient.
 */
/*!
 * \var  TdfWindModel::TdfWindModelType  TdfWindModel::LowTurbulence
 *
 *  This is the low turbulent intensity model.  It is most suited for
 *  laminar to low turbulence wind conditions.  It is based on wind
 *  tunnel testing and uses standard boundary layer theory for computing
 *  h coefficients.  It includes the effects of temperature dependent
 *  air properties, characteristic length, and the angle between the
 *  wind vector and the geometry surface normal.  It was the only model
 *  available prior to version 7.0.
 *  All sub model specifications are ignored when this wind model is used.
 */
/*!
 * \var  TdfWindModel::TdfWindModelType  TdfWindModel::LinearModel
 *
 *  This empirical model is well suited for modeling flows around
 *  ground vehicles.  Historically, it is the most often used for
 *  vehicle modeling.  The equation used to model the convection
 *  coefficient is:<br>
 *  <center>h = C<sub>1</sub> + C<sub>2</sub>V</center>
 *  <center> C<sub>1</sub> >= 0.1,  C<sub>2</sub> > 0 </center><br>
 *
 *  Two of the sub models are valid for use with this linear model:
 *  <ol>
 *    <li> TdfWindModel::McAdams
 *    <li> TdfWindModel::UserDefined
 *  </ol>
 *  If the Linear convection model is specified with any other sub models,
 *  the TdfWindModel::setWindModel() function will fail.
 */
/*!
 * \var  TdfWindModel::TdfWindModelType  TdfWindModel::PowerLawModel
 *
 *  This empirical model has been used successfully for modeling
 *  flows around buildings and other turbulent flows.  The equation
 *  used to model the convection coefficient is:<br>
 *  <center>h = C<sub>1</sub>V<sup>C<sub>2</sub></sup>/L<sup>C
 *  <sub>3</sub></sup>,  h >= C<sub>4</sub></center>
 *  <center>C<sub>1</sub> > 0, C<sub>2</sub> > 0, C<sub>3</sub> >= 0,
 *  C<sub>4</sub> >= 0.1</center><br>
 *
 *  Three of the sub models are valid for use with this power law model:
 *  <ol>
 *    <li> TdfWindModel::LovedayAndTaki
 *    <li> TdfWindModel::TCM2
 *    <li> TdfWindModel::UserDefined
 *  </ol>
 *  If the Power Law convection model is specified with any other sub models,
 *  the TdfWindModel::setWindModel() function will fail.
 */


/*!
 * \enum  TdfWindModel::TdfWindSubModelType
 *
 *  Enumerated type that specifies the sub model that is used for
 *  wind convection.
 *  All sub model specifications are ignored if the
 *  TdfWindModel::LowTurbulence model is specified
 */
/*!
 * \var  TdfWindModel::TdfWindSubModelType  TdfWindModel::UserDefined
 *
 *  All the coefficients in the equations will be defined by the user.<br>
 *  For a TdfWindModel::LinearModel, the C<sub>1</sub> and C<sub>2</sub>
 *  constants need to be specified; C<sub>3</sub> and C<sub>4</sub>
 *  can be ignored because they are not used.<br>
 *  For a TdfWindModel::PowerLawModel, the C<sub>1</sub>, C<sub>2</sub>
 *  C<sub>3</sub>, and C<sub>4</sub> constants need to be specified;
 *  there are no ignored constants.
 */
/*!
 * \var  TdfWindModel::TdfWindSubModelType  TdfWindModel::McAdams
 *
 *  The McAdam's flat plate model.  This sub model is valid only with
 *  the TdfWindModel::LinearModel convection model.  The coefficients
 *  used in the equation are:<br>
 *  <center>C<sub>1</sub> = 5.7 (W/m<sup>2</sup>-K),
 *          C<sub>2</sub> = 3.8 (W-s/m<sup>3</sup>-K)</center>
 */
/*!
 * \var  TdfWindModel::TdfWindSubModelType  TdfWindModel::LovedayAndTaki
 *
 *  The Loveday and Taki power law convection model.  This sub model is
 *  valid only with the TdfWindModel::PowerLawModel convection model.
 *  The coefficients used in the equation are:<br>
 *  <center>C<sub>1</sub> = 16.21, C<sub>2</sub> = 0.452,
 *          C<sub>3</sub> = 0, C<sub>4</sub> = 4.0</center>
 */
/*!
 * \var  TdfWindModel::TdfWindSubModelType  TdfWindModel::TCM2
 *
 *  The TCM2 power law convection model.  This sub model is valid only
 *  with the TdfWindModel::PowerLawModel convection model.
 *  The coefficients used in the equation are:<br>
 *  <center>C<sub>1</sub> = 8.6, C<sub>2</sub> = 0.6,
 *          C<sub>3</sub> = 0.4, C<sub>4</sub> = 5.0</center>
 */


/*----------------------------------------------------------------------
 *  TdfWindModel::TdfWindModel
 */
/*!
 * \brief  Default constructor
 *
 *  Creates a  TdfWindModel with the following default settings:
 *  \verbatim
      Model Type       TdfWindModel::LinearModel
      Sub Model Type   TdfWindModel::McAdams
      Constant 1       5.7
      Constant 2       3.8
      Constant 3       0.0
      Constant 4       0.0
    \endverbatim
 *
 * \sa  ~TdfWindModel(), TdfWindModel(const TdfWindModel &)
 */
inline TdfWindModel::TdfWindModel()
{
  vData = TdfWindModel_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfWindModel::TdfWindModel
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a wind model with settings copied from the specified wind model
 *
 * \param src  Wind model data to copy from
 *
 * \sa  TdfWindModelData(), ~TdfWindModelData(), operator=()
 */
inline TdfWindModel::TdfWindModel( const TdfWindModel& src )
{
  vData = TdfWindModel_CopyConstructor( src.vData );
}


/*----------------------------------------------------------------------
 *  TdfWindModel::~TdfWindModel
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfWindModel(), TdfWindModel(const TdfWindModel &)
 */
inline TdfWindModel::~TdfWindModel()
{
  TdfWindModel_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfWindModel::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  Copies the wind model data from the specified class to the current one
 *
 * \param src  Wind model data to copy from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfWindModel(const TdfWindModel &)
 */
inline TdfWindModel& TdfWindModel::operator=( const TdfWindModel& src )
{
  TdfWindModel_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfWindModel
 * \brief   Equality operator
 *
 *  Compares 2 instances of TdfWindModel to see if they are identical
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the 2 instances of the class are identical
 *
 * \sa  operator!=()
 */
inline bool operator==( const TdfWindModel& lhs, const TdfWindModel& rhs )
{
  return TaiIntToBool( TdfWindModel_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfWindModel
 * \brief   Inequality operator
 *
 *  Compares 2 instances of TdfWindModel to see if they are different
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the 2 instances of the class are different
 *
 * \sa  operator==()
 */
inline bool operator!=( const TdfWindModel& lhs, const TdfWindModel& rhs )
{
  return TaiIntToBool( TdfWindModel_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::setWindModel
 */
/*!
 * \brief  Sets the wind model and sub model types
 *
 *  Some of the models and sub models do not work together, and
 *  attempting to set them together will cause this function to fail.
 *  See the documentation of TdfWindModel::TdfWindModelType and
 *  TdfWindModel::TdfWindSubModelType to see which ones can be used
 *  together.
 *
 * \param model     Wind model to set
 * \param subModel  Wind sub model to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  windModel(), windSubModel(), setConstant1(), setConstant2(),
 *      setConstant3(), setConstant4()
 */
inline TDF::TdfStatus TdfWindModel::setWindModel( TdfWindModelType model,
                                                  TdfWindSubModelType subModel )
{
  int status = TdfWindModel_setWindModel( vData, model, subModel );
  return static_cast<TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::setConstant1
 */
/*!
 * \brief  Sets the C_1 value
 *
 *  This constant is used in the TdfWindModel::LinearModel and
 *  TdfWindModel::PowerLawModel convection models.
 *
 *  This value does not have to be set unless the
 *  TdfWindModel::UserDefined sub model is specified.  In all other
 *  cases, the setting will be replaced with a built in value.
 *
 * \param value  Constant value to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  constant1(), setConstant2(), setConstant3(), setConstant4()
 */
inline TDF::TdfStatus TdfWindModel::setConstant1( float value )
{
  return static_cast<TdfStatus>( TdfWindModel_setConstant1( vData, value ) );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::setConstant2
 */
/*!
 * \brief  Sets the C_2 value
 *
 *  This constant is used in the TdfWindModel::LinearModel and
 *  TdfWindModel::PowerLawModel convection models.
 *
 *  This value does not have to be set unless the
 *  TdfWindModel::UserDefined sub model is specified.  In all other
 *  cases, the setting will be replaced with a built in value.
 *
 * \param value  Constant value to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  constant2(), setConstant1(), setConstant3(), setConstant4()
 */
inline TDF::TdfStatus TdfWindModel::setConstant2( float value )
{
  return static_cast<TdfStatus>( TdfWindModel_setConstant2( vData, value ) );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::setConstant3
 */
/*!
 * \brief  Sets the C_3 value
 *
 *  This constant is used in the TdfWindModel::PowerLawModel convection
 *  model.
 *
 *  This value does not have to be set unless the
 *  TdfWindModel::UserDefined sub model is specified.  In all other
 *  cases, the setting will be replaced with a built in value.
 *
 * \param value  Constant value to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  constant3(), setConstant1(), setConstant2(), setConstant4()
 */
inline TDF::TdfStatus TdfWindModel::setConstant3( float value )
{
  return static_cast<TdfStatus>( TdfWindModel_setConstant3( vData, value ) );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::setConstant4
 */
/*!
 * \brief  Sets the C_4 value
 *
 *  This constant is used in the TdfWindModel::PowerLawModel convection
 *  model.
 *
 *  This value does not have to be set unless the
 *  TdfWindModel::UserDefined sub model is specified.  In all other
 *  cases, the setting will be replaced with a built in value.
 *
 * \param value  Constant value to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  constant4(), setConstant1(), setConstant2(), setConstant3()
 */
inline TDF::TdfStatus TdfWindModel::setConstant4( float value )
{
  return static_cast<TdfStatus>( TdfWindModel_setConstant4( vData, value ) );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::windModel
 */
/*!
 * \brief  Retrieves the specified wind model type
 *
 * \return  Returns the wind model type
 *
 * \sa  setWindModel(), windSubModel()
 */
inline TdfWindModel::TdfWindModelType TdfWindModel::windModel() const
{
  return static_cast<TdfWindModelType>( TdfWindModel_windModel( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::windSubModel
 */
/*!
 * \brief  Retrieves the specified wind sub model type
 *
 * \return  Returns the wind sub model type
 *
 * \sa  setWindModel(), windModel()
 */
inline TdfWindModel::TdfWindSubModelType TdfWindModel::windSubModel() const
{
  return static_cast<TdfWindSubModelType>( TdfWindModel_windSubModel( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::constant1
 */
/*!
 * \brief  Retrieves the C<sub>1</sub> constant
 *
 *  This function retrieves the specified C<sub>1</sub> constant.  The
 *  retrieved value will be valid only if the TdfWindModel::UserDefined
 *  sub model is specified.  All other sub model settings use a built
 *  in value for this constant.
 *  See the documentation for the specified TdfWindModel::TdfWindSubModelType
 *  to see what value will be used for the specified sub model.
 *
 * \return  Returns the specified constant
 *
 * \sa  setConstant1(), constant2(), constant3(), constant4()
 */
inline float TdfWindModel::constant1() const
{
  return TdfWindModel_constant1( vData );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::constant2
 */
/*!
 * \brief  Retrieves the C<sub>2</sub> constant
 *
 *  This function retrieves the specified C<sub>2</sub> constant.  The
 *  retrieved value will be valid only if the TdfWindModel::UserDefined
 *  sub model is specified.  All other sub model settings use a built
 *  in value for this constant.
 *  See the documentation for the specified TdfWindModel::TdfWindSubModelType
 *  to see what value will be used for the specified sub model.
 *
 * \return  Returns the specified constant
 *
 * \sa  setConstant2(), constant1(), constant3(), constant4()
 */
inline float TdfWindModel::constant2() const
{
  return TdfWindModel_constant2( vData );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::constant3
 */
/*!
 * \brief  Retrieves the C<sub>3</sub> constant
 *
 *  This function retrieves the specified C<sub>3</sub> constant.  The
 *  retrieved value will be valid only if the TdfWindModel::UserDefined
 *  sub model is specified.  All other sub model settings use a built
 *  in value for this constant.
 *  See the documentation for the specified TdfWindModel::TdfWindSubModelType
 *  to see what value will be used for the specified sub model.
 *
 * \return  Returns the specified constant
 *
 * \sa  setConstant3(), constant1(), constant2(), constant4()
 */
inline float TdfWindModel::constant3() const
{
  return TdfWindModel_constant3( vData );
}

/*----------------------------------------------------------------------
 *  TdfWindModel::constant4
 */
/*!
 * \brief  Retrieves the C<sub>4</sub> constant
 *
 *  This function retrieves the specified C<sub>4</sub> constant.  The
 *  retrieved value will be valid only if the TdfWindModel::UserDefined
 *  sub model is specified.  All other sub model settings use a built
 *  in value for this constant.
 *  See the documentation for the specified TdfWindModel::TdfWindSubModelType
 *  to see what value will be used for the specified sub model.
 *
 * \return  Returns the specified constant
 *
 * \sa  setConstant4(), constant1(), constant2(), constant3()
 */
inline float TdfWindModel::constant4() const
{
  return TdfWindModel_constant4( vData );
}


inline void TdfWindModel::setInternalData( const WindModelData& wind )
{
  TdfWindModel_setInternalData( vData, &wind );
}

inline void TdfWindModel::internalData( WindModelData& wind ) const
{
  TdfWindModel_internalData( vData, &wind );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_WIND_MODEL_H */
/** @} */  // end of solvergroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

/** @addtogroup referencegroup
 *
 *  @{
 */

/*!
 *  \file  tdfexternalroutine.h
 *  \brief Definition of TdfExternalRoutine class.
 *
 *  This file contains the definition of the TdfExternalRoutine class,
 *  which is a data class used to set properties which support user
 *  routines
 *
 */
/*--------------------------------------------------------------------
  Copyright (C)  2004  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_EXTERNAL_ROUTINE_H
#  define TAI_TDF_EXTERNAL_ROUTINE_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfexternalroutine-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfExternalRoutineInternal;
class ExternalLibrary;
class ExternalRoutine;

/*!
 * \class TdfExternalRoutine
 * \brief Data class that stores a single external routine.
 *
 *  This class stores information needed to describe a single external
 *  routine.  Specifically, an external routine needs a library name (path)
 *  and routine name (function in that library).  For a external routine to be
 *  used in a model, the routine must have a function type so that it is only
 *  used by the correct properties.  The description is optional.
 *
 */
class TdfExternalRoutine : public TDF
{
public:
  TdfExternalRoutine();
  ~TdfExternalRoutine();
  TdfExternalRoutine( const TdfExternalRoutine& src );
  TdfExternalRoutine& operator=( const TdfExternalRoutine& src );

  friend bool operator==( const TdfExternalRoutine& lhs, const TdfExternalRoutine& rhs );
  friend bool operator!=( const TdfExternalRoutine& lhs, const TdfExternalRoutine& rhs );

  TdfStatus setLibraryName( const char* library );
  TdfStatus setRoutineName( const char* routine );
  TdfStatus setRoutineType( TdfRoutineType routineType );
  TdfStatus setRoutineDescription( const char* description );
  TdfStatus setTypeName( const char* typeName );

  const char* libraryName() const;
  const char* routineName() const;
  TdfRoutineType routineType() const;
  const char* routineDescription() const;
  const char* typeName() const;

private:
  TdfExternalRoutineInternal* vData;

  friend class TdfTest;
  friend class TdfIoData;
  friend class TdfIO;

  void setInternalData( const ExternalLibrary& extLibrary, const ExternalRoutine& extRoutine );
  void internalData( ExternalLibrary& extLibarary, ExternalRoutine& extRoutine ) const;
};


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfExternalRoutine::TdfExternalRoutine
 */
/*!
 * \brief  Default constructor
 *
 *  This class stores information needed to describe a single external
 *  routine.  Specifically, an external routine needs a library name (path)
 *  and routine name (function in that library).  For a external routine to be
 *  used in a model, the routine must have a function type so that it is only
 *  used by the correct properties.  The description is optional.
 *
 *  By default the library name, routine name, and routine description are all
 *  empty.  The routine type has a default value of TDF::TempRoutine.
 *
 * \sa  TdfExternalRoutine(const TdfExternalRoutine &), ~TdfExternalRoutine()
 */
inline TdfExternalRoutine::TdfExternalRoutine()
{
  vData = TdfExternalRoutine_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfExternalRoutine::~TdfExternalRoutine
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfExternalRoutine(), TdfExternalRoutine(const TdfExternalRoutine &)
 */
inline TdfExternalRoutine::~TdfExternalRoutine()
{
  TdfExternalRoutine_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfExternalRoutine::TdfExternalRoutine
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a TdfExternalRoutine that is a copy of another property
 *
 * \param src  TdfExternalRoutine to copy data from
 *
 * \sa  TdfExternalRoutine(), ~TdfExternalRoutine(), operator=()
 */
inline TdfExternalRoutine::TdfExternalRoutine( const TdfExternalRoutine& src )
{
  vData = TdfExternalRoutine_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfExternalRoutine::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfExternalRoutine to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfExternalRoutine(const TdfExternalRoutine &)
 */
inline TdfExternalRoutine& TdfExternalRoutine::operator=( const TdfExternalRoutine& src )
{
  TdfExternalRoutine_OperatorAssignment( vData, src.vData );
  return *this;
}


/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfExternalRoutine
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
inline bool operator==( const TdfExternalRoutine& lhs, const TdfExternalRoutine& rhs )
{
  return TaiIntToBool( TdfExternalRoutine_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfExternalRoutine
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
inline bool operator!=( const TdfExternalRoutine& lhs, const TdfExternalRoutine& rhs )
{
  return TaiIntToBool( TdfExternalRoutine_OperatorInequality( lhs.vData, rhs.vData ) );
}


/*----------------------------------------------------------------------
 *  TdfExternalRoutine::setLibraryName()
 */
/*!
 * \brief  Sets the name of the library's name
 *
 *  This function sets the name of the library.  The library name is the path
 *  to the shared library.  To define a external routine, the
 *   library and function name are required.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  libraryName()
 */
inline TDF::TdfStatus TdfExternalRoutine::setLibraryName( const char* library )
{
  return static_cast<TDF::TdfStatus>( TdfExternalRoutine_setLibraryName( vData, library ) );
}


/*----------------------------------------------------------------------
 *  TdfExternalRoutine::setRoutineName()
 */
/*!
 * \brief Sets the name of the routine's name
 *
 *   This functions sets the name of the routine.  The routine name is the
 *   name of a function in the library.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  routineName()
 */
inline TDF::TdfStatus TdfExternalRoutine::setRoutineName( const char* routine )
{
  return static_cast<TDF::TdfStatus>( TdfExternalRoutine_setRoutineName( vData, routine ) );
}


/*----------------------------------------------------------------------
 *  TdfExternalRoutine::setRoutineType()
 */
/*!
 * \brief  Sets the routine type
 *
 *   This function sets the routine type for the this routine.  The routine
 *   type is used to determine how the return value will be interpreted.  If
 *   the routine type is TDF::TempRoutine, the return type is Kelvin.
 *
 *  \verbatim
      Routine Type                       Units
      TDF::TempRoutine                   K
      TDF::HcoeffRoutine                 W/(m^2-K)
      TDF::HeatRateRoutine               W
      TDF::SpeedRoutine                  k/hr
      TDF::HeadingRoutine                deg CW from N
      TDF::VolumeFlowRoutine             L/min
      TDF::VelocityRoutine               m/s
      TDF::PowerRoutine                  kW
      TDF::AngularVelocityRoutine        RPM
      TDF::TransmissionRoutine           kW vs. RPM
      TDF::MassRoutine                   kg
      TDF::RollingResistanceRoutine      unitless
      TDF::RoadGradeRoutine              %%
      TDF::MassFlowRoutine               kg/sec
      TDF::StateRoutine                  unitless
      TDF::HeatRateFluxRoutine           W/m^2
    \endverbatim
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  routineType()
 */
inline TDF::TdfStatus TdfExternalRoutine::setRoutineType( TdfRoutineType routineType )
{
  return static_cast<TDF::TdfStatus>( TdfExternalRoutine_setRoutineType( vData, routineType ) );
}


/*----------------------------------------------------------------------
 *  TdfExternalRoutine::setRoutineDescription()
 */
/*!
 * \brief Sets a description for the routine
 *
 *    This function sets a description for the routine.  This is not required
 *    but helps organize the routines.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  routineDescription()
 */
inline TDF::TdfStatus TdfExternalRoutine::setRoutineDescription( const char* description )
{
  return static_cast<TDF::TdfStatus>(
    TdfExternalRoutine_setRoutineDescription( vData, description ) );
}

/*----------------------------------------------------------------------
 *  TdfExternalRoutine::setTypeName()
 */
/*!
 * \brief Sets a type name for the routine
 *
 *    This function sets a type name for the routine.  This is not required
 *    and is only applicable for Plugins.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  typeName()
 */
inline TDF::TdfStatus TdfExternalRoutine::setTypeName( const char* typeName )
{
  return static_cast<TDF::TdfStatus>( TdfExternalRoutine_setTypeName( vData, typeName ) );
}

/*----------------------------------------------------------------------
 *  TdfExternalRoutine::libraryName()
 */
/*!
 * \brief  Retrieves library of the routine
 *
 * \return Returns the library's name.  This is the path to the shared library.
 *
 * \sa  setLibraryName()
 */
inline const char* TdfExternalRoutine::libraryName() const
{
  return TdfExternalRoutine_libraryName( vData );
}

/*----------------------------------------------------------------------
 *  TdfExternalRoutine::routineName()
 */
/*!
 * \brief  Retrieves the name of the routine
 *
 * \return  This function returns the routine's name.  This is the name of the
 *          function within the shared library.
 *
 * \sa  setRoutineName()
 */
inline const char* TdfExternalRoutine::routineName() const
{
  return TdfExternalRoutine_routineName( vData );
}

/*----------------------------------------------------------------------
 *  TdfExternalRoutine::routineType()
 */
/*!
 * \brief  Retrieves the user routine type for the routine.
 *
 *   See the documentation for TdfExternalRoutine::setRoutineType() for the
 *   routine types and their units.
 *
 * \return Returns the TDF::TdfRoutineType for the routine.
 *
 * \sa  setRoutineType()
 */
inline TDF::TdfRoutineType TdfExternalRoutine::routineType() const
{
  return static_cast<TDF::TdfRoutineType>( TdfExternalRoutine_routineType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfExternalRoutine::routineDescription()
 */
/*!
 * \brief  Retrieves the routine's description
 *
 * \return Returns the description for the routine.
 *
 * \sa  setRoutineDescription()
 */
inline const char* TdfExternalRoutine::routineDescription() const
{
  return TdfExternalRoutine_routineDescription( vData );
}

/*----------------------------------------------------------------------
 *  TdfExternalRoutine::typeName()
 */
/*!
 * \brief  Retrieves the routine's type name
 *
 * \return Returns the type name for the routine.
 *
 * \sa  setTypeName()
 */
inline const char* TdfExternalRoutine::typeName() const
{
  return TdfExternalRoutine_typeName( vData );
}


inline void TdfExternalRoutine::setInternalData( const ExternalLibrary& extLibrary,
                                                 const ExternalRoutine& extRoutine )
{
  TdfExternalRoutine_setInternalData( vData, &extLibrary, &extRoutine );
}

inline void TdfExternalRoutine::internalData( ExternalLibrary& extLibarary,
                                              ExternalRoutine& extRoutine ) const
{
  TdfExternalRoutine_internalData( vData, &extLibarary, &extRoutine );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_EXTERNAL_ROUTINE_H */
/** @} */  // end of referencegroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfassembly.h
 *  \brief Definition of TdfAssembly class.
 *
 *  This file contains the definition of the TdfAssembly class, which
 *  is a data class provided for accessing simple assemblies stored in
 *  tdf files.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2001  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ASSEMBLY_H
#  define TAI_TDF_ASSEMBLY_H

#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfcoordinatesystem.h"

#  include "tdfassembly-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class GenericAssemblyCls;
class TDFAssemblyPrivate;
class TdfCoordinateSystem;

/*!
 * \enum TdfAssembly::SideAttrib
 *
 *  Enumerated value indicating which side(s) of the parts in an
 *  assembly are accessible.
 */
/*!
 * \var TdfAssembly::SideAttrib TdfAssembly::NoSide
 *
 *   None of the surfaces of the part can be accessed.
 */
/*!
 * \var TdfAssembly::SideAttrib TdfAssembly::None
 *
 *   Same as TdfAssembly::NoSide.  This enumerated value is kept for backwards compatibility.
 *   Prefer to use TdfAssembly::NoSide.
 */
/*!
 * \var TdfAssembly::SideAttrib TdfAssembly::Front
 *
 *   Only the front surface of the part can be accessed.
 */
/*!
 * \var TdfAssembly::SideAttrib TdfAssembly::Back
 *
 *   Only the back surface of the part can be accessed.
 */
/*!
 * \var TdfAssembly::SideAttrib TdfAssembly::Both
 *
 *   Both the front and the back surfaces of the part can be accessed.
 */

/*!
 * \class TdfAssembly
 * \brief Class representing a single assembly
 *
 *  This data class is a container for holding a named collection of
 *  parts.  Operations that are performed on an assembly are performed
 *  on each of the parts that are members of the assembly.
 */
class TdfAssembly : public TDF
{
public:
  TdfAssembly();
  ~TdfAssembly();
  TdfAssembly( const TdfAssembly& src );
  TdfAssembly& operator=( const TdfAssembly& src );

  enum SideAttrib { NoSide, None = NoSide, Front, Back, Both };

  // Query-Get attributes
  const char* name() const;
  SideAttrib sideness() const;
  int partCount() const;
  bool belongs( int partID ) const;
  int partID( int idx ) const;

  // Set attributes
  TdfStatus setSideness( SideAttrib sideness );
  TdfStatus setName( const char* name );

  // Add/remove functions
  TdfStatus addPartID( int partID );
  TdfStatus removePartID( int partID );

  TdfStatus setCoordinateSystem( const TdfCoordinateSystem& cs );
  TdfStatus coordinateSystem( TdfCoordinateSystem& cs ) const;

private:
  friend class TdfIO;

private:
  TdfAssemblyInternal* vData;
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
 *  TdfAssembly::TdfAssembly
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs an empty class, with no data in it.
 *
 * \sa  TdfAssembly(const TdfAssembly &), ~TdfAssembly()
 */
inline TdfAssembly::TdfAssembly()
{
  vData = TdfAssembly_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfAssembly::~TdfAssembly
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfAssembly(), TdfAssembly(const TdfAssembly &)
 */
inline TdfAssembly::~TdfAssembly()
{
  TdfAssembly_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfAssembly::TdfAssembly
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new instance that is a copy of the
 *  supplied assembly instance.
 *
 * \param src  Instance of the class to copy.
 *
 * \sa  TdfAssembly(), ~TdfAssembly(), operator=()
 */
inline TdfAssembly::TdfAssembly( const TdfAssembly& src )
{
  vData = TdfAssembly_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::operator=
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
 * \sa  TdfAssembly(const TdfAssembly &)
 */
inline TdfAssembly& TdfAssembly::operator=( const TdfAssembly& src )
{
  TdfAssembly_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfAssembly::name()
 */
/*!
 * \brief  Retrieves the assembly name
 *
 * \return  Returns the assembly name
 *
 * \sa  setName()
 */
inline const char* TdfAssembly::name() const
{
  return TdfAssembly_name( vData );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::sideness()
 */
/*!
 * \brief Retrieves the assembly's 'sidedness'
 *
 *  The sidedness indicates which surfaces of the parts in the assembly
 *  can be accessed through the assembly.
 *
 * \return  Returns the assembly's 'sidedness'
 *
 * \sa  setSideness(SideAttrib)
 */
inline TdfAssembly::SideAttrib TdfAssembly::sideness() const
{
  return static_cast<TdfAssembly::SideAttrib>( TdfAssembly_sideness( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::partCount()
 */
/*!
 * \brief  Retrieves the number of parts that belong to this assembly.
 *
 * \return Returns the number of parts that belong to this assembly.
 *
 * \sa  addPartID(), removePartID(), partID()
 */
inline int TdfAssembly::partCount() const
{
  return TdfAssembly_partCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::belongs()
 */
/*!
 * \brief  Checks to see if the specified part belongs to this assembly
 *
 * \param partID  Part ID to check for in the assembly.
 *
 * \return Returns true if the part belongs to this assembly, false otherwise.
 *
 * \sa  addPartID(), removePartID(), partID()
 */
inline bool TdfAssembly::belongs( int partID ) const
{
  return TaiIntToBool( TdfAssembly_belongs( vData, partID ) );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::partID
 */
/*!
 * \brief  Retrieves the indexed part ID
 *
 *  The list of parts that belong to an assembly are assumed to be a list,
 *  with the first part in the list at index 0, the last part at
 *  partCount() - 1.
 *
 * \param idx  Index of the part ID to retrieve
 *
 * \return  Returns the part ID, TDF::InvalidID if index is out of range
 *
 * \sa  addPartID(), partCount(), removePartID()
 */
inline int TdfAssembly::partID( int idx ) const
{
  return TdfAssembly_partID( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::setSideness()
 */
/*!
 * \brief  Sets the assembly's 'sideness' attribute.
 *
 *  The sidedness indicates which surfaces of the parts in the assembly
 *  can be accessed through the assembly.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  sideness()
 */
inline TDF::TdfStatus TdfAssembly::setSideness( TdfAssembly::SideAttrib sideness )
{
  return static_cast<TDF::TdfStatus>(
    TdfAssembly_setSideness( vData, static_cast<TdfAssembly::SideAttrib>( sideness ) ) );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::setName()
 */
/*!
 * \brief  Sets the assemblies name
 *
 * \param name  The name to set for the assembly.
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
inline TDF::TdfStatus TdfAssembly::setName( const char* name )
{
  return static_cast<TDF::TdfStatus>( TdfAssembly_setName( vData, name ) );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::addPartID()
 */
/*!
 * \brief Adds a part ID to an assembly's part list.
 *
 *  The list of parts that belong to an assembly are stored as a set,
 *  so multiple additions of identical IDs are ignored.
 *  The user's application should check that the part ID is valid
 *  (see TdfIO::validPartID()).
 *
 * \param partID  ID of the part to add to the assembly.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  removePartID(), partID(), partCount()
 */
inline TDF::TdfStatus TdfAssembly::addPartID( int partID )
{
  return static_cast<TDF::TdfStatus>( TdfAssembly_addPartID( vData, partID ) );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::removePartID()
 */
/*!
 * \brief Removes a part ID from an assembly's part list.
 *
 *  The part is not affected, just the assembly's list of member parts.
 *  The function will fail if the part ID is not in the assembly's
 *  part list.
 *
 * \param partID  ID of the part to remove from the assembly.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  addPartID(), partID(), partCount()
 */
inline TDF::TdfStatus TdfAssembly::removePartID( int partID )
{
  return static_cast<TDF::TdfStatus>( TdfAssembly_removePartID( vData, partID ) );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::setCoordinateSystem()
 */
/*!
 * \brief Sets the coordinate system for the assembly
 *
 *   This function sets the TdfCoordinateSystem for the assembly.
 *
 * \param cs  The TdfCoordinateSystem to set for the assembly.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  coordinateSystem()
 */
inline TDF::TdfStatus TdfAssembly::setCoordinateSystem( const TdfCoordinateSystem& cs )
{
  return static_cast<TDF::TdfStatus>( TdfAssembly_setCoordinateSystem( vData, cs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfAssembly::coordinateSystem()
 */
/*!
 * \brief Retrieves the coordinate system for the assembly
 *
 *   This function retrieves the TdfCoordinateSystem for the assembly.
 *
 * \if CppDoc
 *   \param cs  Return value. The assembly coordinate system.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns TdfCoordinateSystem for the assembly.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setCoordinateSystem()
 */
inline TDF::TdfStatus TdfAssembly::coordinateSystem( TdfCoordinateSystem& cs ) const
{
  return static_cast<TDF::TdfStatus>( TdfAssembly_coordinateSystem( vData, cs.vData ) );
}

#endif
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

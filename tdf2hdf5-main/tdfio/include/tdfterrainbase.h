/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfterrainbase.h
 *  \brief Definition of TdfTerrainBase class.
 *
 *  This file contains the definition of the TdfTerrainBase class, which
 *  is the base class for all the TdfTerrain data classes.  It is used
 *  to transfer data to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_TERRAIN_BASE_H
#  define TAI_TDF_TERRAIN_BASE_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/

#  include "tdfbase.h"

#  include "tdfterrainbase-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class CombinedTerrainData;
class TdfTerrainBaseInternal;


/*!
 * \class TdfTerrainBase
 * \brief Base class for the terrain data classes
 *
 */
class TdfTerrainBase : public TDF
{
public:
  enum TdfTerrainBaseType { Single, Layered };

  TdfTerrainBase( TdfTerrainBaseType type = Single );
  TdfTerrainBase( const TdfTerrainBase& src );
  virtual ~TdfTerrainBase();
  TdfTerrainBase& operator=( const TdfTerrainBase& src );

  friend bool operator==( const TdfTerrainBase& lhs, const TdfTerrainBase& rhs );
  friend bool operator!=( const TdfTerrainBase& lhs, const TdfTerrainBase& rhs );

  TdfTerrainBaseType baseType() const;

protected:
  TdfTerrainBase( TAI_INTERNAL_SKIP );
  void setInternalPointer( void* src );

private:
  friend class TdfEnvironment;
  friend class TdfIO;
  friend class TdfTerrain;
  friend class TdfLayeredTerrain;
  friend class TdfTest;
  friend class TdfPart;

  void setInternalData( const CombinedTerrainData& terrain );
  CombinedTerrainData& internalData() const;

  TdfTerrainBaseInternal* vData;
};

/*!
 * \enum TdfTerrainBase::TdfTerrainBaseType
 *
 *  Enumerated value for defining the type of terrain.
 */
/*!
 * \var TdfTerrainBase::TdfTerrainBaseType TdfTerrainBase::Single
 *
 *  Used to indicate the terrain can be described with a single instance
 *  of the TdfTerrain data class.
 */
/*!
 * \var TdfTerrainBase::TdfTerrainBaseType TdfTerrainBase::Layered
 *
 *  Used to indicate the terrain consists of multiple layers, each layer
 *  described with an instance of the TdfTerrain class.
 */

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfTerrainBase::TdfTerrainBase
 */
/*!
 * \brief  Default constructor
 *
 *  Constructs a TdfTerrainBase object with the specified type
 *
 * \param type  Type of terrain to construct
 *
 * \sa  TdfTerrainBase(const TdfTerrainBase &),  ~TdfTerrainBase()
 */
inline TdfTerrainBase::TdfTerrainBase( TdfTerrainBaseType type )
{
  vData = TdfTerrainBase_Constructor( type );
}


/*----------------------------------------------------------------------
 *  TdfTerrainBase::TdfTerrainBase
 */
/*!
 * \brief  Copy constructor
 *
 *  Constructs a TdfTerrainBase object that is a copy of the specified object
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfTerrainBase(), ~TdfTerrainBase(),  operator=(const TdfTerrainBase &)
 */
inline TdfTerrainBase::TdfTerrainBase( const TdfTerrainBase& src )
{
  vData = TdfTerrainBase_CopyConstructor( src.vData );
}


/*----------------------------------------------------------------------
 *  TdfTerrainBase::~TdfTerrainBase
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfTerrainBase(),  TdfTerrainBase(const TdfTerrainBase &)
 */
inline TdfTerrainBase::~TdfTerrainBase()
{
  TdfTerrainBase_Destructor( vData );
  vData = 0;
}


/*----------------------------------------------------------------------
 *  TdfTerrainBase::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  Instance of the class to copy from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfTerrainBase(const TdfTerrainBase &)
 */
inline TdfTerrainBase& TdfTerrainBase::operator=( const TdfTerrainBase& src )
{
  TdfTerrainBase_OperatorAssignment( vData, src.vData );
  return *this;
}


/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfTerrainBase
 * \brief   Equality operator
 *
 *  Compares two instances of TdfTerrainBase class to see if they are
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
inline bool operator==( const TdfTerrainBase& lhs, const TdfTerrainBase& rhs )
{
  return TaiIntToBool( TdfTerrainBase_OperatorEquality( lhs.vData, rhs.vData ) );
}


/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfTerrainBase
 * \brief   Inequality operator
 *
 *  Compares two instances of TdfTerrainBase class to see if they are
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
inline bool operator!=( const TdfTerrainBase& lhs, const TdfTerrainBase& rhs )
{
  return TaiIntToBool( TdfTerrainBase_OperatorInequality( lhs.vData, rhs.vData ) );
}


/*----------------------------------------------------------------------
 *  TdfTerrainBase::baseType
 */
/*!
 * \brief  Retrieves the type of terrain
 *
 *  The terrain type is one of the TdfTerrainBaseType enumerated values
 *
 * \return  Returns the terrain type
 */
inline TdfTerrainBase::TdfTerrainBaseType TdfTerrainBase::baseType() const
{
  return static_cast<TdfTerrainBase::TdfTerrainBaseType>( TdfTerrainBase_baseType( vData ) );
}

inline TdfTerrainBase::TdfTerrainBase( TAI_INTERNAL_SKIP )
{
  vData = 0;
  // avoid duplicate construction of base class for child class constructors
}

inline void TdfTerrainBase::setInternalPointer( void* src )
{
  vData = reinterpret_cast<TdfTerrainBaseInternal*>( src );
}


inline void TdfTerrainBase::setInternalData( const CombinedTerrainData& terrain )
{
  TdfTerrainBase_setInternalData( vData, &terrain );
}

inline CombinedTerrainData& TdfTerrainBase::internalData() const
{
  return *TdfTerrainBase_internalData( vData );
}
/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif /* end #ifndef TAI_TDF_TERRAIN_BASE_H */

/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

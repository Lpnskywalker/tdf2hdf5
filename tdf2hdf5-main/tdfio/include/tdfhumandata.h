/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file    tdfhumandata.h
 *  \brief   Declaration of TdfHumanData class.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_HUMAN_DATA_H
#  define TAI_TDF_HUMAN_DATA_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfhumandata-wrapper.h"
#  include "tdfproperty.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/
class TdfHumanDataInternal;

/*!
 * \class TdfHumanData
 * \brief Data class for human thermal model settings
 *
 *  This data class contains the Tdf model settings that are specific
 *  to the human thermal and human comfort simulations.
 */
class TdfHumanData : public TDF
{
public:
  TdfHumanData();
  TdfHumanData( const TdfHumanData& src );
  ~TdfHumanData();
  TdfHumanData& operator=( const TdfHumanData& src );

  friend bool operator==( const TdfHumanData& lhs, const TdfHumanData& rhs );
  friend bool operator!=( const TdfHumanData& lhs, const TdfHumanData& rhs );

  int numberOfHumans() const;

  void setHumanName( int idx, const char* name );
  const char* humanName( int idx ) const;

  void addHuman( const char* name );
  void removeHuman( int idx );

  void setBaseDirectory( int idx, const char* directory );
  const char* baseDirectory( int idx ) const;
  void setBaseDirectoryRelativeToTdf( int idx, bool relative );
  bool isBaseDirectoryRelativeToTdf( int idx ) const;

  void setBodyPartMapFilename( int idx, const char* filename );
  const char* bodyPartMapFilename( int idx ) const;

  void setPhysiologyBuiltIn( int idx );
  bool isPhysiologyBuiltIn( int idx ) const;

  void setPhysiologyFromPhysiogenFile( int idx, const char* filename );
  bool isPhysiologyFromPhysiogenFile( int idx ) const;
  const char* physiogenFilename( int idx ) const;

  const char* physiologyFilename( int idx ) const;

  void setPhysiologyCustom( int idx,
                            const char* filename,
                            bool isPartial,
                            const char* physiogenFilename );
  bool isPhysiologyCustom( int idx ) const;
  bool isPhysiologyPartialCustom( int idx ) const;

  void setConfigurationFilename( int idx, const char* filename );
  const char* configurationFilename( int idx ) const;
  void setConfigurationBuiltIn( int idx );
  bool configurationBuiltIn( int idx ) const;

  void setReferenceVariablesFilename( int idx, const char* filename );
  const char* referenceVariablesFilename( int idx ) const;
  void setReferenceVariablesBuiltIn( int idx );
  bool referenceVariablesBuiltIn( int idx ) const;

  void setBoundaryConditionsFilename( int idx, const char* filename );
  const char* boundaryConditionsFilename( int idx ) const;
  void setIsActivityFromBoundaryConditionsFile( int idx, bool isActivityFromFile );
  bool isActivityFromBoundaryConditionsFile( int idx ) const;
  void setActivityLevel( int idx, const TdfProperty& prop );
  TdfProperty activityLevel( int idx ) const;
  void setActivityType( int idx, const TdfProperty& prop );
  TdfProperty activityType( int idx ) const;

  void setBerkeleySetPointsFilename( int idx, const char* filename );
  const char* berkeleySetPointsFilename( int idx ) const;

  void setBerkeleySegmentsFilename( int idx, const char* filename );
  const char* berkeleySegmentsFilename( int idx ) const;
  void setBerkeleySegmentsBuiltIn( int idx );
  bool berkeleySegmentsBuiltIn( int idx ) const;

  void setIsInitializeFromModel( int idx, bool initFromModel );
  bool isInitializeFromModel( int idx ) const;

  void setIsInitializeFromInitialConditionsFile( int idx, bool initFromInitialConditions );
  bool isInitializeFromInitialConditionsFile( int idx ) const;

  void setIsInitializeFromReferenceState( int idx, bool initFromReferenceState );
  bool isInitializeFromReferenceState( int idx ) const;

  void setThermalInitialConditionsFilename( int idx, const char* filename );
  const char* thermalInitialConditionsFilename( int idx ) const;

  void setBerkeleyInitialConditionsFilename( int idx, const char* filename );
  const char* berkeleyInitialConditionsFilename( int idx ) const;

  void setBerkeleyComfortEnabled( int idx, bool enable );
  bool berkeleyComfortEnabled( int idx ) const;

  void setPartLevelBerkeleyComfortEnabled( int idx, bool enabled );
  bool partLevelBerkeleyComfortEnabled( int idx ) const;

private:
  void setInternalData( const HumanData& human );
  const HumanData& internalData() const;

  bool validIndex( int idx ) const;

private:
  TdfHumanDataInternal* vData;

  friend class TdfIO;
};

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfHumanData::TdfHumanData
 */
/*!
 * \brief Default constructor
 *
 *  Creates a TdfHumanData where the human model is disabled and contains
 *  zero humans
 */
inline TdfHumanData::TdfHumanData()
{
  vData = TdfHumanData_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfHumanData::TdfHumanData
 */
/*!
 * \brief  Copy constructor
 *
 * \param src  TdfHumanData to copy from
 */
inline TdfHumanData::TdfHumanData( const TdfHumanData& src )
{
  vData = TdfHumanData_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::~TdfHumanData
 */
/*!
 * \brief  Destructor
 */
inline TdfHumanData::~TdfHumanData()
{
  TdfHumanData_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfHumanData to copy from
 *
 * \return  Returns the dereferenced 'this' pointer
 */
inline TdfHumanData& TdfHumanData::operator=( const TdfHumanData& src )
{
  TdfHumanData_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfHumanData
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
inline bool operator==( const TdfHumanData& lhs, const TdfHumanData& rhs )
{
  return TaiIntToBool( TdfHumanData_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfHumanData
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
inline bool operator!=( const TdfHumanData& lhs, const TdfHumanData& rhs )
{
  return TaiIntToBool( TdfHumanData_OperatorInequality( lhs.vData, rhs.vData ) );
}


/*----------------------------------------------------------------------
 *  TdfHumanData::numberOfHumans
 */
/*!
 * \brief  Retrieves the number of humans
 *
 * \return  The number of humans
 */
inline int TdfHumanData::numberOfHumans() const
{
  return TdfHumanData_numberOfHumans( vData );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setHumanName
 */
/*!
 * \brief  Sets the name of a single human
 *
 * \param idx  Index of human
 * \param name Name to set
 */
inline void TdfHumanData::setHumanName( int idx, const char* name )
{
  TdfHumanData_setHumanName( vData, idx, name );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::humanName
 */
/*!
 * \brief  Retrieves the name of a human at a given index
 *
 * \param idx  Index of human to retrieve name of
 *
 * \return  Name of human, or null if the index is invalid
 */
inline const char* TdfHumanData::humanName( int idx ) const
{
  return TdfHumanData_humanName( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::addHuman
 */
/*!
 * \brief  Adds a human to the list of humans
 *
 * \param name  Name of the new human to be added
 */
inline void TdfHumanData::addHuman( const char* name )
{
  TdfHumanData_addHuman( vData, name );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::removeHuman
 */
/*!
 * \brief  Removes a human from the list of humans
 *
 * \param idx  Index of the human to be removed
 */
inline void TdfHumanData::removeHuman( int idx )
{
  TdfHumanData_removeHuman( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setBaseDirectory
 */
/*!
 * \brief  Sets the base directory for filenames for a single human
 *
 * \param idx       Index of human
 * \param directory Directory to set
 */
inline void TdfHumanData::setBaseDirectory( int idx, const char* directory )
{
  TdfHumanData_setBaseDirectory( vData, idx, directory );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::baseDirectory
 */
/*!
 * \brief  Retrieves the base directory for filenames for a single human
 *
 * \param idx Index of human
 *
 * \return  Base directory, or null if the index is invalid
 */
inline const char* TdfHumanData::baseDirectory( int idx ) const
{
  return TdfHumanData_baseDirectory( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setBaseDirectoryRelativeToTdf
 */
/*!
 * \brief  Sets the base directory to be relative to the TDF location
 *
 * \param idx      Index of human
 * \param relative True if the base directory is relative to the TDF location
 */
inline void TdfHumanData::setBaseDirectoryRelativeToTdf( int idx, bool relative )
{
  TdfHumanData_setBaseDirectoryRelativeToTdf( vData, idx, TaiBoolToInt( relative ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::isBaseDirectoryRelativeToTdf
 */
/*!
 * \brief  Retrieves whether the base directory is relative to the TDF location
 *
 * \param idx Index of human
 *
 * \return True if the base directory is relative to the TDF location
 */
inline bool TdfHumanData::isBaseDirectoryRelativeToTdf( int idx ) const
{
  return TaiIntToBool( TdfHumanData_isBaseDirectoryRelativeToTdf( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setBodyPartMapFilename
 */
/*!
 * \brief  Sets the filename for the body part map for a single human
 *
 * \param idx      Index of human
 * \param filename Filename to set
 */
inline void TdfHumanData::setBodyPartMapFilename( int idx, const char* filename )
{
  TdfHumanData_setBodyPartMapFilename( vData, idx, filename );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::bodyPartMapFilename
 */
/*!
 * \brief  Retrieves the filename of the body part map for a single human
 *
 * \param idx Index of human
 *
 * \return  Body part map filename, or null if the index is invalid
 */
inline const char* TdfHumanData::bodyPartMapFilename( int idx ) const
{
  return TdfHumanData_bodyPartMapFilename( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setPhysiologyBuiltIn
 */
/*!
 * \brief  Sets the human's physiology to the built in physiology
 *
 * \param idx Index of human
 */
inline void TdfHumanData::setPhysiologyBuiltIn( int idx )
{
  TdfHumanData_setPhysiologyBuiltIn( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::isPhysiologyBuiltIn
 */
/*!
 * \brief  Retrieves whether the human is using the built in physiology
 *
 * \param idx Index of human
 *
 * \return True if the human is using the built in physiology
 */
inline bool TdfHumanData::isPhysiologyBuiltIn( int idx ) const
{
  return TaiIntToBool( TdfHumanData_isPhysiologyBuiltIn( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setPhysiologyFromPhysiogenFile
 */
/*!
 * \brief  Sets that the human's physiology scaling and settings are from
 *         the given file
 *
 * \param idx      Index of human
 * \param filename Filename to use for the physiology scaling and setttngs
 */
inline void TdfHumanData::setPhysiologyFromPhysiogenFile( int idx, const char* filename )
{
  TdfHumanData_setPhysiologyFromPhysiogenFile( vData, idx, filename );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::isPhysiologyFromPhysiogenFile
 */
/*!
 * \brief  Retrieves whether the human's physiology scaling and settings
 *         are specified from a file
 *
 * \param idx Index of human
 *
 * \return True if the human's physiology scaling and settings are from a file
 */
inline bool TdfHumanData::isPhysiologyFromPhysiogenFile( int idx ) const
{
  return TaiIntToBool( TdfHumanData_isPhysiologyFromPhysiogenFile( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::physiogenFilename
 */
/*!
 * \brief  Retrieves the filename of the file used to specify the physiology
 *         scaling and settings
 *
 * \param idx Index of human
 *
 * \return  Filename of file used to specify physiology scaling, or null if
 *          the index is invalid
 */
inline const char* TdfHumanData::physiogenFilename( int idx ) const
{
  return TdfHumanData_physiogenFilename( vData, idx );
}


/*----------------------------------------------------------------------
 *  TdfHumanData::physiologyFilename
 */
/*!
 * \brief  Retrieves the filename of the file that contains the physiology
 *         for a single human
 *
 * \param idx Index of human
 *
 * \return  Physiology filename, or null if the index is invalid
 */
inline const char* TdfHumanData::physiologyFilename( int idx ) const
{
  return TdfHumanData_physiologyFilename( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setPhysiologyCustom
 */
/*!
 * \brief  Sets that the human uses a custom physiology and sets the filename
 *         containing the custom physiology
 *
 * \param idx		      Index of human
 * \param filename	      Filename that contains the custom physiology
 * \param isPartial	      Flag indicating whether the physiology file
 *			      contains a complete specification of physiology data
 * \param physiogenFilename   Filename that contains the physiology scaling and
 *			      settings for the portions of the physiology not in
 *			      the physiology file. Only used if isPartial is true
 */
inline void TdfHumanData::setPhysiologyCustom( int idx,
                                               const char* filename,
                                               bool isPartial,
                                               const char* physiogenFilename )
{
  TdfHumanData_setPhysiologyCustom( vData,
                                    idx,
                                    filename,
                                    TaiBoolToInt( isPartial ),
                                    physiogenFilename );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::isPhysiologyCustom
 */
/*!
 * \brief  Retrieves whether the human is using a custom physiology
 *
 * \param idx Index of human
 *
 * \return True if the human is using a custom physiology
 */
inline bool TdfHumanData::isPhysiologyCustom( int idx ) const
{
  return TaiIntToBool( TdfHumanData_isPhysiologyCustom( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::isPhysiologyPartialCustom
 */
/*!
 * \brief  Retrieves whether the human is using a partial custom physiology
 *
 * \param idx Index of human
 *
 * \return True if the human is using a partial custom physiology
 */
inline bool TdfHumanData::isPhysiologyPartialCustom( int idx ) const
{
  return TaiIntToBool( TdfHumanData_isPhysiologyPartialCustom( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setConfigurationFilename
 */
/*!
 * \brief  Sets the filename for the configuration for a single human
 *
 * \param idx      Index of human
 * \param filename Filename to set
 */
inline void TdfHumanData::setConfigurationFilename( int idx, const char* filename )
{
  TdfHumanData_setConfigurationFilename( vData, idx, filename );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::configurationFilename
 */
/*!
 * \brief  Retrieves the filename of the configuration for a single human
 *
 * \param idx Index of human
 *
 * \return  Configuration filename, or null if the index is invalid
 */
inline const char* TdfHumanData::configurationFilename( int idx ) const
{
  return TdfHumanData_configurationFilename( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setConfigurationBuiltIn
 */
/*!
 * \brief  Sets the configuration to use built-in data instead of a specified file
 *
 * \param idx Index of human
 */
inline void TdfHumanData::setConfigurationBuiltIn( int idx )
{
  TdfHumanData_setConfigurationBuiltIn( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::configurationBuiltIn
 */
/*!
 * \brief  Retrieves whether the configuration is using built-in data
 *
 * \param idx Index of human
 *
 * \return True if the physiology is using built-in data
 */
inline bool TdfHumanData::configurationBuiltIn( int idx ) const
{
  return TaiIntToBool( TdfHumanData_configurationBuiltIn( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setReferenceVariablesFilename
 */
/*!
 * \brief  Sets the filename for the reference variables for a single human
 *
 * \param idx      Index of human
 * \param filename Filename to set
 */
inline void TdfHumanData::setReferenceVariablesFilename( int idx, const char* filename )
{
  TdfHumanData_setReferenceVariablesFilename( vData, idx, filename );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::referenceVariablesFilename
 */
/*!
 * \brief  Retrieves the filename of the reference variables for a single human
 *
 * \param idx Index of human
 *
 * \return  Reference variables filename, or null if the index is invalid
 */
inline const char* TdfHumanData::referenceVariablesFilename( int idx ) const
{
  return TdfHumanData_referenceVariablesFilename( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setReferenceVariablesBuiltIn
 */
/*!
 * \brief  Sets the reference variables to use built-in data instead of a
 *         specified file
 *
 * \param idx Index of human
 */
inline void TdfHumanData::setReferenceVariablesBuiltIn( int idx )
{
  TdfHumanData_setReferenceVariablesBuiltIn( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::referenceVariablesBuiltIn
 */
/*!
 * \brief  Retrieves whether the reference variables are using built-in data
 *
 * \param idx Index of human
 *
 * \return True if the reference variables are using built-in data
 */
inline bool TdfHumanData::referenceVariablesBuiltIn( int idx ) const
{
  return TaiIntToBool( TdfHumanData_referenceVariablesBuiltIn( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setBoundaryConditionsFilename
 */
/*!
 * \brief  Sets the filename for the boundary conditions for a single human
 *
 * \param idx      Index of human
 * \param filename Filename to set
 */
inline void TdfHumanData::setBoundaryConditionsFilename( int idx, const char* filename )
{
  TdfHumanData_setBoundaryConditionsFilename( vData, idx, filename );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::boundaryConditionsFilename
 */
/*!
 * \brief  Retrieves the filename of the boundary conditions for a single human
 *
 * \param idx Index of human
 *
 * \return  Boundary conditions filename, or null if the index is invalid
 */
inline const char* TdfHumanData::boundaryConditionsFilename( int idx ) const
{
  return TdfHumanData_boundaryConditionsFilename( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setIsActivityFromBoundaryConditionsFile
 */
/*!
 * \brief  Sets the flag indicating whether activity level and activity type
 *         from the boundary conditions file are to be used by the human
 *
 * \param idx  Index of human
 * \param isActivityFromFile  Whether the activity is taken from a file or not
 */
inline void TdfHumanData::setIsActivityFromBoundaryConditionsFile( int idx,
                                                                   bool isActivityFromFile )
{
  TdfHumanData_setIsActivityFromBoundaryConditionsFile( vData,
                                                        idx,
                                                        TaiBoolToInt( isActivityFromFile ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::isActivityFromBoundaryConditionsFile
 */
/*!
 * \brief  Retrieves whether activity level and activity type
 *         from the boundary conditions file are to be used by the human
 *
 * \param idx Index of human
 *
 * \return True if the boundary conditions are using built-in data
 */
inline bool TdfHumanData::isActivityFromBoundaryConditionsFile( int idx ) const
{
  return TaiIntToBool( TdfHumanData_isActivityFromBoundaryConditionsFile( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setActivityLevel
 */
/*!
 * \brief  Sets the activity level for the human
 *
 * \param idx Index of human
 * \param prop Activity level to be set to the human
 */
inline void TdfHumanData::setActivityLevel( int idx, const TdfProperty& prop )
{
  TdfHumanData_setActivityLevel( vData, idx, prop.vData );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::ActivityLevel
 */
/*!
 * \brief  Retrieves the activity level for a human at the specific index
 *
 * \param idx Index of human
 *
 * \return Activity level for a human at the specific index
 */
inline TdfProperty TdfHumanData::activityLevel( int idx ) const
{
  TdfProperty prop;
  TdfHumanData_activityLevel( vData, idx, prop.vData );
  return prop;
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setActivityType
 */
/*!
 * \brief  Sets the activity type for the human
 *
 * \param idx Index of human
 * \param prop Activity type to be set to the human
 */
inline void TdfHumanData::setActivityType( int idx, const TdfProperty& prop )
{
  TdfHumanData_setActivityType( vData, idx, prop.vData );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::activityType
 */
/*!
 * \brief  Retrieves the activity type for a human at the specific index
 *
 * \param idx Index of human
 *
 * \return Activity type for a human at the specific index
 */
inline TdfProperty TdfHumanData::activityType( int idx ) const
{
  TdfProperty prop;
  TdfHumanData_activityType( vData, idx, prop.vData );
  return prop;
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setBerkeleySetPointsFilename
 */
/*!
 * \brief  Sets the filename for the Berkeley set points for a single human
 *
 * \param idx      Index of human
 * \param filename Filename to set
 */
inline void TdfHumanData::setBerkeleySetPointsFilename( int idx, const char* filename )
{
  TdfHumanData_setBerkeleySetPointsFilename( vData, idx, filename );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::berkeleySetPointsFilename
 */
/*!
 * \brief  Retrieves the filename of the Berkeley set points for a single human
 *
 * \param idx Index of human
 *
 * \return  Berkeley set points filename, or null if the index is invalid
 */
inline const char* TdfHumanData::berkeleySetPointsFilename( int idx ) const
{
  return TdfHumanData_berkeleySetPointsFilename( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setBerkeleySegmentsFilename
 */
/*!
 * \brief  Sets the filename for the Berkeley segments for a single human
 *
 * \param idx      Index of human
 * \param filename Filename to set
 */
inline void TdfHumanData::setBerkeleySegmentsFilename( int idx, const char* filename )
{
  TdfHumanData_setBerkeleySegmentsFilename( vData, idx, filename );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::berkeleySegmentsFilename
 */
/*!
 * \brief  Retrieves the filename of the Berkeley segments for a single human
 *
 * \param idx Index of human
 *
 * \return  Berkeley segments filename, or null if the index is invalid
 */
inline const char* TdfHumanData::berkeleySegmentsFilename( int idx ) const
{
  return TdfHumanData_berkeleySegmentsFilename( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setBerkeleySegmentsBuiltIn
 */
/*!
 * \brief  Sets the Berkeley segments to use built-in data instead of a
 *         specified file
 *
 * \param idx Index of human
 */
inline void TdfHumanData::setBerkeleySegmentsBuiltIn( int idx )
{
  TdfHumanData_setBerkeleySegmentsBuiltIn( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::berkeleySegmentsBuiltIn
 */
/*!
 * \brief  Retrieves whether the Berkeley segments are using built-in data
 *
 * \param idx Index of human
 *
 * \return True if the Berkeley segments are using built-in data
 */
inline bool TdfHumanData::berkeleySegmentsBuiltIn( int idx ) const
{
  return TaiIntToBool( TdfHumanData_berkeleySegmentsBuiltIn( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setIsInitializeFromModel
 */
/*!
 * \brief  Sets whether the initialization data should be obtained from the
 *         model (tdf file, HTM results files, etc) for a single human.
 *
 * \param idx           Index of human
 * \param initFromModel Flag indicating whether initialization data should
 *                      be obtained from the model.
 *
 */
inline void TdfHumanData::setIsInitializeFromModel( int idx, bool initFromModel )
{
  TdfHumanData_setIsInitializeFromModel( vData, idx, TaiBoolToInt( initFromModel ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::isInitializeFromModel
 */
/*!
 * \brief  Returns whether the initialization data should be obtained from the
 *         model (tdf file, HTM results files, etc) for a single human.
 *
 * \param idx Index of human
 *
 * \return  True if initialization data should be obtained from the model
 *          for the specified human.
 */
inline bool TdfHumanData::isInitializeFromModel( int idx ) const
{
  return TaiIntToBool( TdfHumanData_isInitializeFromModel( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setIsInitializeFromInitialConditionsFile
 */
/*!
 * \brief  Sets flag indicating whether to look at the specified initial
 *         conditions files for initialization data for a single human.
 *
 * \param idx                       Index of human
 * \param initFromInitialConditions Flag indicating whether initialization
 *                                  data should be obtained from the initial
 *                                  conditions files.
 *
 */
inline void TdfHumanData::setIsInitializeFromInitialConditionsFile( int idx,
                                                                    bool initFromInitialConditions )
{
  TdfHumanData_setIsInitializeFromInitialConditionsFile( vData,
                                                         idx,
                                                         TaiBoolToInt(
                                                           initFromInitialConditions ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::isInitializeFromInitialConditionsFile
 */
/*!
 * \brief  Returns flag indicating whether to look at the specified initial
 *         conditions files for initialization data for a single human.
 *
 * \param idx Index of human
 *
 * \return  True if initialization data should be obtained from the specified
 *          initial conditions files.
 */
inline bool TdfHumanData::isInitializeFromInitialConditionsFile( int idx ) const
{
  return TaiIntToBool( TdfHumanData_isInitializeFromInitialConditionsFile( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setIsInitializeFromReferenceState
 */
/*!
 * \brief  Sets flag indicating whether to look at the reference state for
 *         initialization data for a single human.
 *
 * \param idx                    Index of human
 * \param initFromReferenceState Flag indicating whether initialization
 *                               data should be obtained from the reference
 *                               state.
 *
 */
inline void TdfHumanData::setIsInitializeFromReferenceState( int idx, bool initFromReferenceState )
{
  TdfHumanData_setIsInitializeFromReferenceState( vData,
                                                  idx,
                                                  TaiBoolToInt( initFromReferenceState ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::isInitializeFromReferenceState
 */
/*!
 * \brief  Returns flag indicating whether to look at the reference state
 *         for initialization data for a single human.
 *
 * \param idx Index of human
 *
 * \return  True if initialization data should be obtained from the reference
 *          state.
 */
inline bool TdfHumanData::isInitializeFromReferenceState( int idx ) const
{
  return TaiIntToBool( TdfHumanData_isInitializeFromReferenceState( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setThermalInitialConditionsFilename
 */
/*!
 * \brief  Sets the filename for the thermal initial conditions for a single
 *         human
 *
 * \param idx      Index of human
 * \param filename Filename to set
 */
inline void TdfHumanData::setThermalInitialConditionsFilename( int idx, const char* filename )
{
  TdfHumanData_setThermalInitialConditionsFilename( vData, idx, filename );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::thermalInitialConditionsFilename
 */
/*!
 * \brief  Retrieves the filename of the thermal initial conditions for a
 *         single human
 *
 * \param idx Index of human
 *
 * \return  Thermal initial conditions filename, or null if the index is invalid
 */
inline const char* TdfHumanData::thermalInitialConditionsFilename( int idx ) const
{
  return TdfHumanData_thermalInitialConditionsFilename( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setBerkeleyInitialConditionsFilename
 */
/*!
 * \brief  Sets the filename for the Berkeley initial conditions for a single
 *         human
 *
 * \param idx      Index of human
 * \param filename Filename to set
 */
inline void TdfHumanData::setBerkeleyInitialConditionsFilename( int idx, const char* filename )
{
  TdfHumanData_setBerkeleyInitialConditionsFilename( vData, idx, filename );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::berkeleyInitialConditionsFilename
 */
/*!
 * \brief  Retrieves the filename of the Berkeley initial conditions for a
 *         single human
 *
 * \param idx Index of human
 *
 * \return  Berkeley initial conditions filename, or null if the index is invalid
 */
inline const char* TdfHumanData::berkeleyInitialConditionsFilename( int idx ) const
{
  return TdfHumanData_berkeleyInitialConditionsFilename( vData, idx );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::berkeleyComfortEnabled
 */
/*!
 * \brief  Returns the berkeleyComfortEnabled flag for a single human
 *
 * \param idx Index of human
 *
 * \return  Boolean flag indicating whether berkeley comfort is enabled
 *          for the human
 */
inline bool TdfHumanData::berkeleyComfortEnabled( int idx ) const
{
  return TaiIntToBool( TdfHumanData_berkeleyComfortEnabled( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::setBerkeleyComfortEnabled
 */
/*!
 * \brief  Sets the setBerkeleyComfortEnabled flag for a single human
 *
 * \param idx Index of human
 * \param enable  Flag indicating whether the Berkeley Comfort model is
 *                enabled for the human
 */
inline void TdfHumanData::setBerkeleyComfortEnabled( int idx, bool enable )
{
  TdfHumanData_setBerkeleyComfortEnabled( vData, idx, TaiBoolToInt( enable ) );
}


/*----------------------------------------------------------------------
 *  TdfHumanData::setPartLevelBerkeleyComfortEnabled
 */
/*!
 * \brief  Sets whether the human will report berkeley comfort values
 *         on a part level
 *
 * \param idx      Index of human
 * \param enable  Flag indicating whether the part level Berkeley Comfort
 *                model is enabled for the human
 */
inline void TdfHumanData::setPartLevelBerkeleyComfortEnabled( int idx, bool enable )
{
  TdfHumanData_setPartLevelBerkeleyComfortEnabled( vData, idx, enable );
}

/*----------------------------------------------------------------------
 *  TdfHumanData::partLevelBerkeleyComfortEnabled
 */
/*!
 * \brief  Retrieves whether the human will report berkeley comfort values
 *         on a part level
 *
 * \param idx Index of human
 *
 * \return  boolean indicating whether the human uses part level comfort
 */
inline bool TdfHumanData::partLevelBerkeleyComfortEnabled( int idx ) const
{
  return TdfHumanData_partLevelBerkeleyComfortEnabled( vData, idx );
}


inline void TdfHumanData::setInternalData( const HumanData& human )
{
  TdfHumanData_setInternalData( vData, &human );
}

inline const HumanData& TdfHumanData::internalData() const
{
  return *TdfHumanData_internalData( vData );
}
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_HUMAN_DATA_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

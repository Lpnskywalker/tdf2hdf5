/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file    tdfbatterydata.h
 *  \brief   Declaration of TdfBatteryData class.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2019  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_BATTERYDATA_H
#  define TAI_TDF_BATTERYDATA_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include <string>
#  include <vector>

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

#  include "tdfbase.h"
#  include "tdfbatterydata-wrapper.h"
#  include "tdfproperty.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/
class TdfBatteryDataInternal;

/*!
 * \class TdfBatteryData
 * \brief Data class for battery settings
 *
 *  This data class contains the Tdf model settings that are specific
 *  to the battery.
 */
class TdfBatteryData : public TDF
{
public:
  enum TdfBatteryElectricalSourceType { TdfImposedCurrentType, TdfImposedVoltageType };

  enum TdfBatteryHeatingDistributionType {
    TdfAllLayersDistribution,
    TdfPouchLegacyDistribution,
    TdfBackOnlyDistribution
  };

  enum TdfBatteryBusIndices {
    TdfUndefinedBusIndex = -3,
    TdfPackPositiveIndex = -2,
    TdfPackNegativeIndex = -1
  };

  TdfBatteryData();
  TdfBatteryData( const TdfBatteryData& src );
  ~TdfBatteryData();
  TdfBatteryData& operator=( const TdfBatteryData& src );

  friend bool operator==( const TdfBatteryData& lhs, const TdfBatteryData& rhs );
  friend bool operator!=( const TdfBatteryData& lhs, const TdfBatteryData& rhs );

  // Global parameters
  void setEnabled( bool enable );
  bool isEnabled() const;

  TdfStatus setElectricalSourceType( TdfBatteryElectricalSourceType type );
  TdfBatteryElectricalSourceType electricalSourceType() const;

  TdfStatus setImposedCurrent( const TdfProperty& imposedCurrent );
  TdfStatus imposedCurrent( TdfProperty& imposedCurrent ) const;

  TdfStatus setImposedVoltage( const TdfProperty& imposedVoltage );
  TdfStatus imposedVoltage( TdfProperty& imposedVoltage ) const;

  TdfStatus setCutoffVoltage( const TdfProperty& cutoffVoltage );
  TdfStatus cutoffVoltage( TdfProperty& cutoffVoltage ) const;

  // Cells
  int numberOfCells() const;
  int addCell();
  TdfStatus removeCell( int idx );

  TdfStatus setCellID( int idx, int id );
  TdfStatus cellID( int idx, int& id ) const;
  TdfStatus setCellName( int idx, const std::string name );
  TdfStatus cellName( int idx, std::string& name ) const;
  TdfStatus setCellPartIDList( int idx, const std::vector<int>& partList );
  TdfStatus cellPartIDList( int idx, std::vector<int>& partList ) const;
  TdfStatus setCathodeBus( int idx, int busIdx );
  TdfStatus cathodeBus( int idx, int& busIdx ) const;
  TdfStatus setAnodeBus( int idx, int busIdx );
  TdfStatus anodeBus( int idx, int& busIdx ) const;

  TdfStatus setInitialDepthOfDischarge( int idx, double initialDoD );
  TdfStatus initialDepthOfDischarge( int idx, double& initialDoD ) const;
  TdfStatus setCapacity( int idx, double capacity );
  TdfStatus capacity( int idx, double& capacity ) const;
  TdfStatus setScaleResistance( int idx, double scaleResistance );
  TdfStatus scaleResistance( int idx, double& scaleResistance ) const;
  TdfStatus setElectrodeArea( int idx, double electrodeArea );
  TdfStatus electrodeArea( int idx, double& electrodeArea ) const;
  TdfStatus setHeatingDistributionType( int idx, TdfBatteryHeatingDistributionType type );
  TdfStatus heatingDistributionType( int idx, TdfBatteryHeatingDistributionType& type ) const;

  TdfStatus setCurrentLimitingResistanceEnabled( int idx, bool hasRcl );
  TdfStatus currentLimitingResistanceEnabled( int idx, bool& hasRcl ) const;
  TdfStatus setCurrentLimitingResistancePartID( int idx, const int partID );
  TdfStatus currentLimitingResistancePartID( int idx, int& partID ) const;

  // Buses
  int numberOfBusConnectors() const;
  int addBusConnector();
  TdfStatus removeBusConnector( int idx );

  TdfStatus setBusConnectorName( int idx, const std::string name );
  TdfStatus busConnectorName( int idx, std::string& name ) const;

  void setPackPositiveTerminalName( const std::string name );
  void packPositiveTerminalName( std::string& name ) const;

  void setPackNegativeTerminalName( const std::string name );
  void packNegativeTerminalName( std::string& name ) const;

private:
  void setInternalData( const BatteryData& battery );
  const BatteryData& internalData() const;

private:
  TdfBatteryDataInternal* vData;

  friend class TdfIO;
};

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/
/*!
 * \enum TdfBatteryData::TdfBatteryElectricalSourceType
 *
 *  Enumerated type used to indicate which battery electrical source to use in the simulation.
 */
/*!
 * \var TdfBatteryData::TdfBatteryElectricalSourceType TdfBatteryData::TdfImposedCurrentType
 *
 *  Indicates that the imposed current source will be used in the simulation.
 */
/*!
 * \var TdfBatteryData::TdfBatteryElectricalSourceType TdfBatteryData::TdfImposedVoltageType
 *
 *  Indicates that the imposed voltage source will be used in the simulation.
 */

/*!
 * \enum TdfBatteryData::TdfBatteryHeatingDistributionType
 *
 *  Enumerated type used to indicate which cell heating distribution to use in the simulation.
 */
/*!
 * \var TdfBatteryData::TdfBatteryHeatingDistributionType TdfBatteryData::TdfAllLayersDistribution
 *
 *  Indicates that cell heating will be distributed to all layers.
 */
/*!
 * \var TdfBatteryData::TdfBatteryHeatingDistributionType TdfBatteryData::TdfPouchLegacyDistribution
 *
 *  Indicates that cell heating will use the Pouch (Legacy) distribution.
 */
/*!
 * \var TdfBatteryData::TdfBatteryHeatingDistributionType TdfBatteryData::TdfBackOnlyDistribution
 *
 *  Indicates that cell heating will be distributed to the back layer only.
 */

/*!
 * \enum TdfBatteryData::TdfBatteryBusIndices
 *
 *  Enumerated type used to indicate non-connector bus indices for a cell's cathode and anode bus.
 */
/*!
 * \var TdfBatteryData::TdfBatteryBusIndices TdfBatteryData::TdfUndefinedBusIndex
 *
 *  Index for a cathode or anode bus that is not set.
 */
/*!
 * \var TdfBatteryData::TdfBatteryBusIndices TdfBatteryData::TdfPackPositiveIndex
 *
 *  Index for the Pack Positive Terminal.
 */
/*!
 * \var TdfBatteryData::TdfBatteryBusIndices TdfBatteryData::TdfPackNegativeIndex
 *
 *  Index for the Pack Negative Terminal.
 */


/*----------------------------------------------------------------------
 *  TdfBatteryData::TdfBatteryData
 */
/*!
 * \brief Default constructor
 *
 *  Creates a TdfBatteryData where the battery model is disabled.
 */
inline TdfBatteryData::TdfBatteryData()
{
  vData = TdfBatteryData_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfBatteryData::TdfBatteryData
 */
/*!
 * \brief  Copy constructor
 *
 * \param src  TdfBatteryData to copy from
 */
inline TdfBatteryData::TdfBatteryData( const TdfBatteryData& src )
{
  vData = TdfBatteryData_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfBatteryData::~TdfBatteryData
 */
/*!
 * \brief  Destructor
 */
inline TdfBatteryData::~TdfBatteryData()
{
  TdfBatteryData_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfBatteryData::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfBatteryData to copy from
 *
 * \return  Returns the dereferenced 'this' pointer
 */
inline TdfBatteryData& TdfBatteryData::operator=( const TdfBatteryData& src )
{
  TdfBatteryData_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfBatteryData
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
inline bool operator==( const TdfBatteryData& lhs, const TdfBatteryData& rhs )
{
  return TaiIntToBool( TdfBatteryData_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfBatteryData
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
inline bool operator!=( const TdfBatteryData& lhs, const TdfBatteryData& rhs )
{
  return TaiIntToBool( TdfBatteryData_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfBatteryData::setEnabled
 */
/*!
 * \brief  Enables or disables the battery model
 *
 * \param enable  True to enable the battery model
 */
inline void TdfBatteryData::setEnabled( bool enable )
{
  TdfBatteryData_setEnabled( vData, TaiBoolToInt( enable ) );
}

/*----------------------------------------------------------------------
 *  TdfBatteryData::isEnabled
 */
/*!
 * \brief  Retrieves whether the battery model is enabled
 *
 * \return  True if the battery model is enabled
 */
inline bool TdfBatteryData::isEnabled() const
{
  return TaiIntToBool( TdfBatteryData_isEnabled( vData ) );
}


/*---------------------------------------------------------------------
 *       TdfBatteryData::setElectricalSourceType()
 */
/*!
 * \brief Sets the type of the electrical source.
 *
 *        Electrical source type controls whether the property imposedCurrent()
 *        or imposedVoltage() is used in the solution.
 *
 * \param type The electrical source type to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa electricalSourceType(),setImposedCurrent(),setImposedVoltage()
 */
inline TDF::TdfStatus TdfBatteryData::setElectricalSourceType(
  TdfBatteryData::TdfBatteryElectricalSourceType type )
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_setElectricalSourceType( vData, type ) );
}


/*---------------------------------------------------------------------
 *       TdfBatteryData::electricalSourceType()
 */
/*!
 * \brief Gets the type of electrical source used in the model.
 *
 *        Electrical source type controls whether the property imposedCurrent()
 *        or imposedVoltage() is used in the solution.
 *
 * \returns The type of the electrical source
 *
 * \sa setElectricalSourceType(), imposedCurrent(), imposedVoltage()
 */
inline TdfBatteryData::TdfBatteryElectricalSourceType TdfBatteryData::electricalSourceType() const
{
  return static_cast<TdfBatteryData::TdfBatteryElectricalSourceType>(
    TdfBatteryData_electricalSourceType( vData ) );
}


/*---------------------------------------------------------------------
 *       TdfBatteryData::setImposedCurrent()
 */
/*!
 * \brief Sets the current to be uses as the battery pack electrical source
 *        when the electricalSourceType() is TdfImposedCurrentType.
 *
 * \param imposedCurrent  The electrical source property as an imposed current.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setImposedVoltage(), setElectricalSourceType()
 */
inline TDF::TdfStatus TdfBatteryData::setImposedCurrent( const TdfProperty& imposedCurrent )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setImposedCurrent( vData, imposedCurrent.vData ) );
}


/*---------------------------------------------------------------------
 *       TdfBatteryData::imposedCurrent()
 */
/*!
 * \brief Retrieves the current that is used as the battery pack electrical
 *        source when the electricalSourceType() is TdfImposedCurrentType.
 *
 * \if CppDoc
 *   \param imposedCurrent  Return value. The electrical source property as an
 *                          imposed current.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns TdfProperty containing the electrical source property as an
 *           imposed current.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa imposedVoltage(), electricalSourceType()
 */
inline TDF::TdfStatus TdfBatteryData::imposedCurrent( TdfProperty& imposedCurrent ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_imposedCurrent( vData, imposedCurrent.vData ) );
}


/*---------------------------------------------------------------------
 *       TdfBatteryData::setImposedVoltage()
 */
/*!
 * \brief Sets the voltage that is used as the battery pack electrical source
 *        when the electricalSourceType() is TdfImposedVoltageType.
 *
 * \param imposedVoltage  The electrical source property as an imposed voltage.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setImposedCurrent(), setElectricalSourceType()
 */
inline TDF::TdfStatus TdfBatteryData::setImposedVoltage( const TdfProperty& imposedVoltage )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setImposedVoltage( vData, imposedVoltage.vData ) );
}


/*---------------------------------------------------------------------
 *       TdfBatteryData::imposedVoltage()
 */
/*!
 * \brief Retrieves the voltage that is used as the battery pack electrical
 *        source when the electricalSourceType() is TdfImposedVoltageType.
 *
 * \if CppDoc
 *   \param imposedVoltage  Return value. The electrical source property as an
 *                          imposed voltage.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns TdfProperty containing the electrical source property as an
 *           imposed voltage.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa imposedCurrent(), setElectricalSourceType()
 */
inline TDF::TdfStatus TdfBatteryData::imposedVoltage( TdfProperty& imposedVoltage ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_imposedVoltage( vData, imposedVoltage.vData ) );
}


/*---------------------------------------------------------------------
 *       TdfBatteryData::setCutoffVoltage()
 */
/*!
 * \brief Sets the cutoff voltage.
 *
 * \param cutoffVoltage Property containing the cutoff voltage. Valid data types
 *                      are TDF::ValueTypeData or TDF::NotApplicableTypeData.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfBatteryData::setCutoffVoltage( const TdfProperty& cutoffVoltage )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setCutoffVoltage( vData, cutoffVoltage.vData ) );
}


/*---------------------------------------------------------------------
 *       TdfBatteryData::cutoffVoltage()
 */
/*!
 * \brief Gets the cutoff voltage.
 *
 * \if CppDoc
 *   \param cutoffVoltage  Return value. The cutoff voltage property.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns TdfProperty containing the cutoff voltage.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfBatteryData::cutoffVoltage( TdfProperty& cutoffVoltage ) const
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_cutoffVoltage( vData, cutoffVoltage.vData ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::numberOfCells
 */
/*!
 * \brief  Retrieves the number of cells in the battery.
 *
 * \return Returns the number of cells in the battery.
 *
 * \sa addCell(), removeCell()
 */
inline int TdfBatteryData::numberOfCells() const
{
  return TdfBatteryData_numberOfCells( vData );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::addCell
 */
/*!
 * \brief  Adds a cell with the default cell name and no associated geometry.
 *
 * \return Returns the index of the new cell.
 *
 * \sa numberOfCells(), removeCell()
 */
inline int TdfBatteryData::addCell()
{
  return TdfBatteryData_addCell( vData );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::removeCell
 */
/*!
 * \brief  Removes the cell at the given index.
 *
 * \param idx  Index of cell to remove
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa numberOfCells(), addCell()
 */
inline TDF::TdfStatus TdfBatteryData::removeCell( int idx )
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_removeCell( vData, idx ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setCellID
 */
/*!
 * \brief  Sets the Cell ID of the cell at the given index.
 *
 * \param idx  Index of cell to set ID for.
 * \param id   Cell ID to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa cellID()
 */
inline TDF::TdfStatus TdfBatteryData::setCellID( int idx, int id )
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_setCellID( vData, idx, id ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::cellID
 */
/*!
 * \brief  Gets the Cell ID of the cell at the given index.
 *
 * \param idx  Index of cell to set ID for.
 *
 * \if CppDoc
 *   \param id   Return value. ID for cell at index.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns ID for cell at index.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setCellID()
 */
inline TDF::TdfStatus TdfBatteryData::cellID( int idx, int& id ) const
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_cellID( vData, idx, &id ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setCellName
 */
/*!
 * \brief  Sets the name of the cell at the given index.
 *
 * \param idx  Index of cell to set name for.
 * \param name Name to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa cellName()
 */
// NOTE: Passing string by value to avoid a swig/python memory leak.  If/when
//       the swig bug is fixed, this can be changed back to passing by reference.
inline TDF::TdfStatus TdfBatteryData::setCellName( int idx, const std::string name )
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_setCellName( vData, idx, name.c_str() ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::cellName
 */
/*!
 * \brief  Retrieves the name of the cell at the given index.
 *
 * \param idx  Index of cell to retrieve name for.
 *
 * \if CppDoc
 *   \param name Return value. Name of cell at index.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns name of cell at index.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setCellName()
 */
inline TDF::TdfStatus TdfBatteryData::cellName( int idx, std::string& name ) const
{
  char cName[TDF::MaxStringLength + 1];
  TDF::TdfStatus status = static_cast<TDF::TdfStatus>(
    TdfBatteryData_cellName( vData, idx, cName ) );
  name = cName;
  return status;
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setCellPartIDList
 */
/*!
 * \brief  Sets the parts associated with the cell at the given index.
 *
 * \param idx       Index of cell to set part list for.
 * \param partList  List of part IDs associated with the cell.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa cellPartIDList()
 */
inline TDF::TdfStatus TdfBatteryData::setCellPartIDList( int idx, const std::vector<int>& partList )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setCellPartIDList( vData, idx, &partList[0], (int)partList.size() ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::cellPartIDList
 */
/*!
 * \brief  Retrieves the parts associated with the cell at the given index.
 *
 * \param idx       Index of cell to retrieve part list for.
 *
 * \if CppDoc
 *   \param partList  Return value. List of part IDs associated with the cell.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list of part IDs associated with the cell.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setCellPartIDList()
 */
inline TDF::TdfStatus TdfBatteryData::cellPartIDList( int idx, std::vector<int>& partList ) const
{
  int nPartsInList = TdfBatteryData_cellPartIDListCount( vData, idx );
  partList.resize( nPartsInList );

  int* partListPtr = NULL;
  if ( nPartsInList > 0 ) {
    partListPtr = &partList[0];
  }

  return static_cast<TDF::TdfStatus>( TdfBatteryData_cellPartIDList( vData, idx, partListPtr ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setCathodeBus
 */
/*!
 * \brief Sets the cathode bus index for the cell at the given index.
 *
 * \param idx     Index of cell to set cathode bus for.
 * \param busIdx  Index of the connector bus or one of TdfBatteryData::TdfBatteryBusIndices.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfBatteryData::setCathodeBus( int idx, int busIdx )
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_setCathodeBus( vData, idx, busIdx ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::cathodeBus
 */
/*!
 * \brief Retrieves the cathode bus index for the cell at the given index.
 *
 * \param idx     Index of cell to retrieve cathode bus for.
 *
 * \if CppDoc
 *   \param busIdx  Return value. Index of the connector bus or one of
 *                  TdfBatteryData::TdfBatteryBusIndices.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return  Returns index of the connector bus or one of TdfBatteryData::TdfBatteryBusIndices.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfBatteryData::cathodeBus( int idx, int& busIdx ) const
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_cathodeBus( vData, idx, &busIdx ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setAnodeBus
 */
/*!
 * \brief Sets the anode bus index for the cell at the given index.
 *
 * \param idx     Index of cell to set anode bus for.
 * \param busIdx  Index of the connector bus or one of TdfBatteryData::TdfBatteryBusIndices.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfBatteryData::setAnodeBus( int idx, int busIdx )
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_setAnodeBus( vData, idx, busIdx ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::anodeBus
 */
/*!
 * \brief Retrieves the anode bus index for the cell at the given index.
 *
 * \param idx     Index of cell to retrieve anode bus for.
 *
 * \if CppDoc
 *   \param busIdx  Return value. Index of the connector bus or one of
 *                  TdfBatteryData::TdfBatteryBusIndices.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return  Returns index of the connector bus or one of TdfBatteryData::TdfBatteryBusIndices.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfBatteryData::anodeBus( int idx, int& busIdx ) const
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_anodeBus( vData, idx, &busIdx ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setInitialDepthOfDischarge
 */
/*!
 * \brief  Sets the initial depth of discharge for the cell at the given index.
 *
 * \param idx         Index of cell to set initial depth of discharge for.
 * \param initialDoD  Initial depth of discharge to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa initialDepthOfDischarge()
 */
inline TDF::TdfStatus TdfBatteryData::setInitialDepthOfDischarge( int idx, double initialDoD )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setInitialDepthOfDischarge( vData, idx, initialDoD ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::initialDepthOfDischarge
 */
/*!
 * \brief  Retrieves the initial depth of discharge for the cell at the given index.
 *
 * \param idx         Index of cell to retrieve initial depth of discharge for.
 *
 * \if CppDoc
 *   \param initialDoD  Return value. Initial depth of discharge for cell.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns initial depth of discharge for cell.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setInitialDepthOfDischarge()
 */
inline TDF::TdfStatus TdfBatteryData::initialDepthOfDischarge( int idx, double& initialDoD ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_initialDepthOfDischarge( vData, idx, &initialDoD ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setCapacity
 */
/*!
 * \brief  Sets the capacity for the cell at the given index.
 *         Valid for Equivalent Circuit Models only.
 *
 * \param idx       Index of cell to set capacity for.
 * \param capacity  Capacity (A-hr) to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa capacity()
 */
inline TDF::TdfStatus TdfBatteryData::setCapacity( int idx, double capacity )
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_setCapacity( vData, idx, capacity ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::capacity
 */
/*!
 * \brief  Retrieves the capacity for the cell at the given index.
 *         Valid for Equivalent Circuit Models only.
 *
 * \param idx       Index of cell to retrieve capacity for.
 *
 * \if CppDoc
 *   \param capacity  Return value. Capacity (A-hr) for cell.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns capacity (A-hr) for cell.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setCapacity()
 */
inline TDF::TdfStatus TdfBatteryData::capacity( int idx, double& capacity ) const
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_capacity( vData, idx, &capacity ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setScaleResistance
 */
/*!
 * \brief  Sets the scale resistance for the cell at the given index.
 *         Valid for Equivalent Circuit Models only.
 *
 * \param idx              Index of cell to set scale resistance for.
 * \param scaleResistance  Scale resistance to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa scaleResistance()
 */
inline TDF::TdfStatus TdfBatteryData::setScaleResistance( int idx, double scaleResistance )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setScaleResistance( vData, idx, scaleResistance ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::scaleResistance
 */
/*!
 * \brief  Retrieves the scale resistance for the cell at the given index.
 *         Valid for Equivalent Circuit Models only.
 *
 * \param idx              Index of cell to retrieve scale resistance for.
 *
 * \if CppDoc
 *   \param scaleResistance  Return value. Scale resistance for cell.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns scale resistance for cell.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setScaleResistance()
 */
inline TDF::TdfStatus TdfBatteryData::scaleResistance( int idx, double& scaleResistance ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_scaleResistance( vData, idx, &scaleResistance ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setElectrodeArea
 */
/*!
 * \brief  Sets the electrode area for the cell at the given index.
 *         Valid for Equivalent Circuit Models only.
 *
 * \param idx            Index of cell to set electrode area for.
 * \param electrodeArea  Electrode area (m^2) to set.
 *                       If an invalid area (a negative value) is provided,
 *                       the Equivalent Circuit Model will attempt to use
 *                       the geometric areas of the associated cell parts.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa electrodeArea()
 */
inline TDF::TdfStatus TdfBatteryData::setElectrodeArea( int idx, double electrodeArea )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setElectrodeArea( vData, idx, electrodeArea ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::electrodeArea
 */
/*!
 * \brief  Retrieves the electrode area for the cell at the given index.
 *         Valid for Equivalent Circuit Models only.
 *
 * \param idx            Index of cell to retrieve electrode area for.
 *
 * \if CppDoc
 *   \param electrodeArea  Return value. Electrode area (m<sup>2</sup>) for cell.
 *                         A negative value indicates the Equivalent Circuit
 *                         Model was set up to use the geometric areas of the
 *                         associated cell parts.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return  Returns electrode area (m^2) for cell.
 *             A negative value indicates the Equivalent Circuit
 *             Model was set up to use the geometric areas of the
 *             associated cell parts.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setElectrodeArea()
 */
inline TDF::TdfStatus TdfBatteryData::electrodeArea( int idx, double& electrodeArea ) const
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_electrodeArea( vData, idx, &electrodeArea ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setHeatingDistributionType
 */
/*!
 * \brief  Sets the heating distribution type for the cell at the given index.
 *
 * \param idx   Index of cell to set heating distribution type for.
 * \param type  Heating distribution type to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa heatingDistributionType()
 */
inline TDF::TdfStatus TdfBatteryData::setHeatingDistributionType(
  int idx,
  TdfBatteryHeatingDistributionType type )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setHeatingDistributionType( vData, idx, type ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::heatingDistributionType
 */
/*!
 * \brief  Retrieves the heating distribution type for the cell at the given index.
 *
 * \param idx   Index of cell to retrieve heating distribution type for.
 *
 * \if CppDoc
 *   \param type  Return value. Heating distribution type for cell.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns heating distribution type for cell.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setHeatingDistributionType()
 */
inline TDF::TdfStatus TdfBatteryData::heatingDistributionType(
  int idx,
  TdfBatteryHeatingDistributionType& type ) const
{
  int localType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfBatteryData_heatingDistributionType( vData, idx, &localType ) );
  type = static_cast<TdfBatteryHeatingDistributionType>( localType );
  return stat;
}


/*---------------------------------------------------------------------
 *       setCurrentLimitingResistanceEnabled()
 */
/*!
 * \brief Sets whether the cell uses the global curve for the current limiting
 *        resistor
 *
 * \param idx     Index of cell on which to set this value
 * \param hasRcl  Whether the cell uses the global current limiting resistor
 *                curve
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfBatteryData::setCurrentLimitingResistanceEnabled( int idx, bool hasRcl )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setCurrentLimitingResistanceEnabled( vData, idx, TaiBoolToInt( hasRcl ) ) );
}


/*---------------------------------------------------------------------
 *       currentLimitingResistanceEnabled()
 */
/*!
 * \brief Retrieves whether the cell uses the global curve for the current
 *        limiting resistor.
 *
 * \param idx   Index of cell for which to check this value
 *
 * \if CppDoc
 *   \param hasRcl  Return value. True if the cell uses the global current limiting resistor
 *                  curve, false otherwise.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns True if the cell uses the global current limiting resistor
 *                   curve, False otherwise.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfBatteryData::currentLimitingResistanceEnabled( int idx,
                                                                        bool& hasRcl ) const
{
  int localType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfBatteryData_currentLimitingResistanceEnabled( vData, idx, &localType ) );
  hasRcl = TaiIntToBool( localType );
  return stat;
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::numberOfBusConnectors
 */
/*!
 * \brief  Retrieves the number of bus connectors in the battery.
 *
 * \return Returns the number of bus connectors in the battery.
 *
 * \sa addBusConnector(), removeBusConnector()
 */
inline int TdfBatteryData::numberOfBusConnectors() const
{
  return TdfBatteryData_numberOfBusConnectors( vData );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::addBusConnector
 */
/*!
 * \brief  Adds a bus connector with the default bus name and no associated geometry.
 *
 * \return Returns the index of the new bus connector.
 *
 * \sa numberOfBusConnectors(), removeBusConnector()
 */
inline int TdfBatteryData::addBusConnector()
{
  return TdfBatteryData_addBusConnector( vData );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::removeBusConnector
 */
/*!
 * \brief  Removes the bus connector at the given index.
 *
 * \param idx  Index of bus connector to remove
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa numberOfBusConnectors(), addBusConnector()
 */
inline TDF::TdfStatus TdfBatteryData::removeBusConnector( int idx )
{
  return static_cast<TDF::TdfStatus>( TdfBatteryData_removeBusConnector( vData, idx ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setBusConnectorName
 */
/*!
 * \brief  Sets the name of the bus connector at the given index.
 *
 * \param idx  Index of bus connector to set name for.
 * \param name Name to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa busConnectorName()
 */
// NOTE: Passing string by value to avoid a swig/python memory leak.  If/when
//       the swig bug is fixed, this can be changed back to passing by reference.
inline TDF::TdfStatus TdfBatteryData::setBusConnectorName( int idx, const std::string name )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setBusConnectorName( vData, idx, name.c_str() ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::busConnectorName
 */
/*!
 * \brief  Retrieves the name of the bus connector at the given index.
 *
 * \param idx   Index of bus connector to retrieve name for.
 *
 * \if CppDoc
 *   \param name  Return value. Name of bus connector at index.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns name of bus connector at index.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setBusConnectorName()
 */
inline TDF::TdfStatus TdfBatteryData::busConnectorName( int idx, std::string& name ) const
{
  char cName[TDF::MaxStringLength + 1];
  TDF::TdfStatus status = static_cast<TDF::TdfStatus>(
    TdfBatteryData_busConnectorName( vData, idx, cName ) );
  name = cName;
  return status;
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setPackPositiveTerminalName
 */
/*!
 * \brief  Sets the name of the pack positive terminal.
 *
 * \param name  Name to set.
 *
 * \sa packPositiveTerminalName()
 */
// NOTE: Passing string by value to avoid a swig/python memory leak.  If/when
//       the swig bug is fixed, this can be changed back to passing by reference.
inline void TdfBatteryData::setPackPositiveTerminalName( const std::string name )
{
  TdfBatteryData_setPackPositiveTerminalName( vData, name.c_str() );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::packPositiveTerminalName
 */
/*!
 * \brief  Retrieves the name of the pack positive terminal.
 *
 * \param name  Return value. Name of pack positive terminal.
 *
 * \sa setPackPositiveTerminalName()
 */
inline void TdfBatteryData::packPositiveTerminalName( std::string& name ) const
{
  char cName[TDF::MaxStringLength + 1];
  TdfBatteryData_packPositiveTerminalName( vData, cName );
  name = cName;
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setPackNegativeTerminalName
 */
/*!
 * \brief  Sets the name of the pack negative terminal.
 *
 * \param name  Name to set.
 *
 * \sa packNegativeTerminalName()
 */
// NOTE: Passing string by value to avoid a swig/python memory leak.  If/when
//       the swig bug is fixed, this can be changed back to passing by reference.
inline void TdfBatteryData::setPackNegativeTerminalName( const std::string name )
{
  TdfBatteryData_setPackNegativeTerminalName( vData, name.c_str() );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::packNegativeTerminalName
 */
/*!
 * \brief  Retrieves the name of the pack negative terminal.
 *
 * \param name  Return value. Name of pack negative terminal.
 *
 * \sa setPackNegativeTerminalName()
 */
inline void TdfBatteryData::packNegativeTerminalName( std::string& name ) const
{
  char cName[TDF::MaxStringLength + 1];
  TdfBatteryData_packNegativeTerminalName( vData, cName );
  name = cName;
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::setCurrentLimitingResistancePartID
 */
/*!
 * \brief  Sets the part associated with the cell's current-limiting
 *         resistance at the given index.
 *
 * \param idx       Index of cell to set the associated part
 * \param partID    Part ID associated with the cell.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa currentLimitingResistancePartID()
 */
inline TDF::TdfStatus TdfBatteryData::setCurrentLimitingResistancePartID( int idx, int partID )
{
  return static_cast<TDF::TdfStatus>(
    TdfBatteryData_setCurrentLimitingResistancePartID( vData, idx, &partID ) );
}


/*----------------------------------------------------------------------
 *  TdfBatteryData::currentLimitingResistancePartID
 */
/*!
 * \brief  Retrieves the part associated with the cell's current-limiting
 *         resistance at the given index.
 *
 * \param idx       Index of cell for which to retrieve associated part.
 *
 * \if CppDoc
 *   \param partID    Return value. Part ID associated with the cell.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns part ID associated with the cell.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setCurrentLimitingResistancePartID()
 */
inline TDF::TdfStatus TdfBatteryData::currentLimitingResistancePartID( int idx, int& partID ) const
{
  {
    return static_cast<TDF::TdfStatus>(
      TdfBatteryData_currentLimitingResistancePartID( vData, idx, &partID ) );
  }
}


inline void TdfBatteryData::setInternalData( const BatteryData& battery )
{
  TdfBatteryData_setInternalData( vData, &battery );
}

inline const BatteryData& TdfBatteryData::internalData() const
{
  return *TdfBatteryData_internalData( vData );
}
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif /* end #ifndef TAI_TDF_BATTERYDATA_H */

/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdflibconvec.h
 *  \brief Definition of TdfLibraryConvection class.
 *
 *  This file contains the definition of the TdfLibraryConvection
 *  class, which is a data class used to set up the library convection
 *  parameters for part boundary conditions.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2001  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_LIB_CONVEC_H
#  define TAI_TDF_LIB_CONVEC_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdflibconvec-wrapper.h"
#  include "tdfproperty.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class LibConvecParam;
class TdfLibraryConvectionInternal;


/*!
 * \class TdfLibraryConvection
 * \brief Data class for library convection data
 *
 *  This class contains all the information needed for setting library
 *  convection parameters for parts.  Library convection is a library
 *  of convection types that allow the modeling of convection on parts.
 */
class TdfLibraryConvection : public TDF
{
public:
  TdfLibraryConvection();
  TdfLibraryConvection( const TdfLibraryConvection& src );
  ~TdfLibraryConvection();
  TdfLibraryConvection& operator=( const TdfLibraryConvection& src );

  enum TdfLibConvecType { Automatic, Duct, Simple, Aerodynamic, Plugin, Human };
  enum TdfDuctType { Circular, Rectangular, Other };
  enum TdfFlowType { Velocity, VolumeFlow, MassFlow };
  enum TdfAeroSurfaceType { Airfoil, Nose };
  enum TdfAeroNoseType { Blunt, Conical, Spherical };

  TdfStatus setConvectionType( TdfLibConvecType type );
  TdfStatus convectionType( TdfLibConvecType& type ) const;

  TdfStatus setPluginConvectionRoutine( int routineId );
  TdfStatus pluginConvectionRoutine( int& routineId ) const;

  TdfStatus setFlowSpeed( TdfFlowType flowType, const TdfProperty& property );
  TdfStatus flowType( TdfFlowType& flowType ) const;
  TdfStatus flowSpeed( TdfProperty& property ) const;

  TdfStatus setFluidMaterial( int matlID, TdfDataLocation matlLoc = UserDefined );
  TdfStatus fluidMaterial( int& matlID, TdfDataLocation& matlLoc ) const;

  TdfStatus setDuctType( TdfDuctType type );
  TdfStatus ductType( TdfDuctType& type ) const;

  TdfStatus setFlowXSectionArea( float area );
  TdfStatus flowXSectionArea( float& area ) const;

  TdfStatus setDiameter( float dia );
  TdfStatus diameter( float& dia ) const;

  TdfStatus setForcedLength( float len );
  TdfStatus forcedLength( float& len ) const;

  TdfStatus setLength( float len );
  TdfStatus length( float& len ) const;

  TdfStatus setWidth( float wid );
  TdfStatus width( float& wid ) const;

  TdfStatus setHeight( float ht );
  TdfStatus height( float& ht ) const;

  TdfStatus setHydraulicDiameter( float dh );
  TdfStatus hydraulicDiameter( float& dh ) const;

  TdfStatus setConstant1( float c1 );
  TdfStatus constant1( float& c1 ) const;

  TdfStatus setConstant2( float c2 );
  TdfStatus constant2( float& c2 ) const;

  TdfStatus setMultiplier( float mult );
  TdfStatus multiplier( float& mult ) const;

  TdfStatus setAeroSurfaceType( TdfAeroSurfaceType type );
  TdfStatus aeroSurfaceType( TdfAeroSurfaceType& type ) const;

  TdfStatus setAeroNoseType( TdfAeroNoseType type );
  TdfStatus aeroNoseType( TdfAeroNoseType& type ) const;

  TdfStatus setConeHalfAngle( float delta );
  TdfStatus coneHalfAngle( float& delta ) const;

  TdfStatus setLeadingEdgeDiameter( float dia );
  TdfStatus leadingEdgeDiameter( float& dia ) const;

  TdfStatus setStagnationElement( int elementID );
  TdfStatus stagnationElement( int& elementID ) const;

  TdfStatus setLeadingEdgeStartElement( int elementID );
  TdfStatus leadingEdgeStartElement( int& elementID ) const;

  TdfStatus setLeadingEdgeEndElement( int elementID );
  TdfStatus leadingEdgeEndElement( int& elementID ) const;

  TdfStatus setAltitude( float altitude );
  TdfStatus altitude( float& altitude ) const;

private:
  friend class TdfIO;
  friend class TdfTest;
  friend class TdfPart;

  void setInternalData( const LibConvecParam& param );
  LibConvecParam& internalData() const;

  TdfLibraryConvectionInternal* vData;
};

/*!
 * \enum TdfLibraryConvection::TdfLibConvecType
 *
 *  Indicates the type of library convection that is being used
 */
/*!
 * \var TdfLibraryConvection::TdfLibConvecType  TdfLibraryConvection::Automatic
 *
 *  Automatic library convection.  This convection type is forced and
 *  natural convection with the forced and natural components automatically
 *  mixed together.
 */
/*!
 * \var TdfLibraryConvection::TdfLibConvecType  TdfLibraryConvection::Duct
 *
 *  Duct library convection.  This convection type allows the modeling of
 *  forced convection through an enclosed duct.
 */
/*!
 * \var TdfLibraryConvection::TdfLibConvecType  TdfLibraryConvection::Simple
 *
 *  Simple library convection.  This convection type allows the modeling of
 *  convection as a linear relationship with the flow speed.<br><code>
      h = C2 + C1*V</code>
 */
/*!
 * \var TdfLibraryConvection::TdfLibConvecType  TdfLibraryConvection::Aerodynamic
 *
 *  Aerodynamic convection.  This convection type allows the modeling of
 *  convection due to high-speed external flows.
 */
/*!
 * \var TdfLibraryConvection::TdfLibConvecType  TdfLibraryConvection::Plugin
 *
 *  Convection provided by plugin.
 */
/*!
 * \var TdfLibraryConvection::TdfLibConvecType  TdfLibraryConvection::Human
 *
 *  Human convection.  This convection type enables the modeling of convection
 *  using formulation of hc,mix as defined by "Fiala et al".
 *  This is only available when the human thermal modeling is enabled.
 */

/*!
 * \enum TdfLibraryConvection::TdfDuctType
 *
 *  Indicates the duct configuration that is desired.  This option only
 *  has meaning when the TdfLibraryConvection::Duct convection type has
 *  been selected.
 */
/*!
 * \var TdfLibraryConvection::TdfDuctType  TdfLibraryConvection::Circular
 *
 *  Indicates a duct with a round cross section.  This duct configuration
 *  requires the input of a length and a diameter.
 */
/*!
 * \var TdfLibraryConvection::TdfDuctType  TdfLibraryConvection::Rectangular
 *
 *  Indicates a duct with a rectangular cross section.  This duct
 *  configuration requires the input of a length, cross section width, and
 *  cross section diameter.
 */
/*!
 * \var TdfLibraryConvection::TdfDuctType  TdfLibraryConvection::Other
 *
 *  Indicates a duct that does not have a round nor a rectangular cross
 *  section.  This duct configuration requires the input of a length and
 *  hydraulic diameter.<br><code>
    Dh = 4.0*area/perimeter </code>
 */

/*!
 * \enum TdfLibraryConvection::TdfFlowType
 *
 *  Indicates the units of the fluid flow speed that are specified.
 */
/*!
 * \var TdfLibraryConvection::TdfFlowType  TdfLibraryConvection::Velocity
 *
 *  The flow speed is specified as a velocity, in units of m/s.
 */
/*!
 * \var TdfLibraryConvection::TdfFlowType  TdfLibraryConvection::VolumeFlow
 *
 *  The flow speed is specified as a volumetric flow, in units of
 *  m<sup>3</sup>/s.
 */
/*!
 * \var TdfLibraryConvection::TdfFlowType  TdfLibraryConvection::MassFlow
 *
 *  The flow speed is specified as a mass flow rate, in units of kg/s.
 */

/*!
 * \enum TdfLibraryConvection::TdfAeroSurfaceType
 *
 *  Indicates the general type of aerodynamic surface over which high speed
 *  flow occurs.  This option only has meaning when the convection type
    TDFLibraryConvection::Aerodynamic is selected.
 */
/*!
 * \var TdfLibraryConvection::TdfAeroSurfaceType  TdfLibraryConvection::Airfoil
 *
 *  Indicates a surface designed to produce aerodynamic lift, including but
 *  not limited to wings and stabilizers.
 */
/*!
 * \var TdfLibraryConvection::TdfAeroSurfaceType  TdfLibraryConvection::Nose
 *
 *  Indicates a pointed, rounded or blunt surface at the front of an
 *  aircraft.
 */

/*!
 * \enum TdfLibraryConvection::TdfAeroNoseType
 *
 *  Indicates the shape of a nose on an aeronautic or aerospace craft.
 *  This option only has meaning when the TdfLibraryConvection::Nose
 *  aerodynamic surface type has been selected.
 */
/*!
 * \var TdfLibraryConvection::AeroNoseType  TdfLibraryConvection::Blunt
 *
 *  Indicates the nose is a flat (planar) surface, generally at the end
 *  of an adjacent cylindrical or conical surface.
 */
/*!
 * \var TdfLibraryConvection::AeroNoseType  TdfLibraryConvection::Conical
 *
 *  Indicates the nose is a conical surface with a sharp or very small
 *  radius tip.
 */
/*!
 * \var TdfLibraryConvection::AeroNoseType  TdfLibraryConvection::Spherical
 *
 *  Indicates the nose is a hemispherical surface, generally at the end of
 *  an adjacent cylindrical or conical surface.
 */

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::TdfLibraryConvection
 */
/*!
 * \brief  Default constructor
 *
 *  Constructs a TdfLibraryConvection instance with default settings
 *
 * \sa  TdfLibraryConvection(const TdfLibraryConvection &), ~TdfLibraryConvection()
 */
inline TdfLibraryConvection::TdfLibraryConvection()
{
  vData = TdfLibraryConvection_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::TdfLibraryConvection
 */
/*!
 * \brief  Copy Constructor
 *
 *  Constructs a TdfLibraryConvection instance that is a copy of the
 *  specified instance.
 *
 * \param src  Instance of the TdfLibraryConvection class to copy from
 *
 * \sa  TdfLibraryConvection(), ~TdfLibraryConvection(), operator=()
 */
inline TdfLibraryConvection::TdfLibraryConvection( const TdfLibraryConvection& src )
{
  vData = TdfLibraryConvection_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::~TdfLibraryConvection
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfLibraryConvection(), TdfLibraryConvection(const TdfLibraryConvection &)
 */
inline TdfLibraryConvection::~TdfLibraryConvection()
{
  TdfLibraryConvection_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  Copies the data from the specified instance of the TdfLibraryConvection
 *  class to the current instance.
 *
 * \param src  Instance of the TdfLibraryConvection class to copy from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfLibraryConvection(const TdfLibraryConvection &)
 */
inline TdfLibraryConvection& TdfLibraryConvection::operator=( const TdfLibraryConvection& src )
{
  TdfLibraryConvection_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setConvectionType
 */
/*!
 * \brief  Sets the library convection type
 *
 * \param type  Library convection type to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  convectionType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setConvectionType( TdfLibConvecType type )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setConvectionType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::convectionType
 */
/*!
 * \brief  Retrieves the library convection type that has been set
 *
 * \if CppDoc
 *   \param type  Return value.  The library convection type.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the library convection type.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setConvectionType()
 */
inline TDF::TdfStatus TdfLibraryConvection::convectionType( TdfLibConvecType& type ) const
{
  int getType = 0;
  int status = TdfLibraryConvection_convectionType( vData, &getType );
  type = static_cast<TdfLibraryConvection::TdfLibConvecType>( getType );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setPluginConvectionRoutine
 */
/*!
 * \brief  Sets the routine id to use for plugin type convection
 *
 * \param routineId  Routine ID to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  pluginConvectionRoutine()
 */
inline TDF::TdfStatus TdfLibraryConvection::setPluginConvectionRoutine( int routineId )
{
  return static_cast<TDF::TdfStatus>(
    TdfLibraryConvection_setPluginConvectionRoutine( vData, routineId ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::pluginConvectionRoutine
 */
/*!
 * \brief  Retrieves the routine id of the routine used for plugin type
 *         convection
 *
 * \if CppDoc
 *   \param routineId  Return value.  ID of the routine used for plugin type
 *                     convection.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns ID of the routine used for plugin type convection.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setPluginConvectionRoutine()
 */
inline TDF::TdfStatus TdfLibraryConvection::pluginConvectionRoutine( int& routineId ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfLibraryConvection_pluginConvectionRoutine( vData, &routineId ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setFlowSpeed
 */
/*!
 * \brief  Sets the flow speed used for convection
 *
 *  This function sets the flow speed.
 *
 *  The flow speed is used for forced convection.  It is assumed that
 *  the flow is parallel to the geometry, so that the specified speed
 *  is not adjusted at all for attack angle, unless the flow is defined
 *  as an imported velocity.
 *
 * \param flowType  Type of flow speed
 * \param property  Flow speed to store.
 *                  Valid settings are:
 *                  - TdfLibraryConvection::Velocity
 *                    - TDF::ValueTypeData, m/s
 *                    - TDF::CurveTypeData
 *                    - TDF::ImportedTypeData
 *                  - TdfLibraryConvection::VolumeFlow
 *                    - TDF::ValueTypeData, m<sup>3</sup>/s
 *                    - TDF::CurveTypeData
 *                    - TDF::FluidPartTypeData
 *                      - Fluid temperature must be specified as a Part
 *                      - Part and TdfSubPart must match the value specified
 *                      in TdfPart::setFluidTemperature()
 *                  - TdfLibraryConvection::MassFlow
 *                    - TDF::ValueTypeData, kg/s
 *                    - TDF::CurveTypeData
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  flowType(), flowSpeed()
 */
inline TDF::TdfStatus TdfLibraryConvection::setFlowSpeed( TdfFlowType flowType,
                                                          const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>(
    TdfLibraryConvection_setFlowSpeed( vData, flowType, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::flowType
 */
/*!
 * \brief  Retrieves the flow type that has been specified for convection
 *
 *  The flow type indicates the  type of flow that has been specified for
 *  convection.  This is one of TdfLibraryConvection::TdfFlowType enumerated
 *  values.
 *
 * \if CppDoc
 *   \param flowType  Return value.  The flow type.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the flow type.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setFlowSpeed(), flowSpeed()
 */
inline TDF::TdfStatus TdfLibraryConvection::flowType( TdfFlowType& flowType ) const
{
  int getType = 0;
  int status = TdfLibraryConvection_flowType( vData, &getType );
  flowType = static_cast<TdfLibraryConvection::TdfFlowType>( getType );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::flowSpeed
 */
/*!
 * \brief  Retrieves the convection flow speed
 *
 * Possible property types include TDF::ValueTypeData, TDF::CurveTypeData,
 * TDF::FluidPartTypeData (only as a volume type), or TDF::ImportedTypeData
 * (only as a velocity type). This result should be used with the flow type,
 * TdfLibraryConvection::Velocity, TdfLibraryConvection::VolumeFlow, or
 * TdfLibraryConvection::MassFlow.
 *
 * \if CppDoc
 *   \param property  Return value.  The convection flow speed.
 *                    If specified as a value, the units are m/s for
 *                    TdfLibraryConvection::Velocity, m<sup>3</sup>/s for
 *                    TdfLibraryConvection::VolumeFlow, or kg/s for
 *                    TdfLibraryConvection::MassFlow.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns The convection flow speed.
 *           If specified as a value, the units are m/s for
 *           TdfLibraryConvection::Velocity, m^3/s for
 *           TdfLibraryConvection::VolumeFlow, or kg/s for
 *           TdfLibraryConvection::MassFlow.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setFlowSpeed(), flowType()
 */
inline TDF::TdfStatus TdfLibraryConvection::flowSpeed( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_flowSpeed( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setFluidMaterial
 */
/*!
 * \brief  Sets the fluid material that is used for convection
 *
 *  This function sets the material that is used to obtain the fluid
 *  properties that are needed for convection.
 *
 *  This parameter is not used if the fluid temperature type is set
 *  to TDF::FluidPartTypeData, as the properties will be obtained from
 *  the fluid part itself.
 *
 * \param matlID    Material ID of the fluid material.  This must be a
 *                  TdfMaterial::Fluid type material.
 * \param matlLoc   Location of the material data.  If the TDF::WaterMaterial
 *                  or TDF::AirMaterial built in materials are used, this
 *                  parameter should be TDF::BuiltIn.  Otherwise, it should
 *                  be TDF::UserDefined.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  fluidMaterial()
 */
inline TDF::TdfStatus TdfLibraryConvection::setFluidMaterial( int matlID, TdfDataLocation matlLoc )
{
  return static_cast<TDF::TdfStatus>(
    TdfLibraryConvection_setFluidMaterial( vData, matlID, matlLoc ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::fluidMaterial
 */
/*!
 * \brief  Retrieves the fluid material that is assigned for convection
 *
 *  This parameter is not used if the fluid temperature type is set
 *  to TDF::FluidPartTypeData, as the properties will be obtained from
 *  the fluid part itself.
 *
 * \if CppDoc
 *   \param matlID   Return value.  The material ID of the fluid material.
 *   \param matlLoc  Return value.  The location of the material data.
 *                   If this is TDF::BuiltIn, the data is not available in
 *                   the TdfMaterial class, it is compiled in.  If this
 *                   is TDF::UserDefined, the data is available in the
 *                   TdfMaterial class.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [matID, matlLoc]
 *           - matID: The material ID of the fluid material.
 *           - matlLoc: The location of the material data.
 *                      If this is TDF::BuiltIn, the data is not available in
 *                      the TdfMaterial class, it is compiled in.  If this
 *                      is TDF::UserDefined, the data is available in the
 *                      TdfMaterial class.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setFluidMaterial()
 */
inline TDF::TdfStatus TdfLibraryConvection::fluidMaterial( int& matlID,
                                                           TdfDataLocation& matlLoc ) const
{
  int getLoc = 0;
  int status = TdfLibraryConvection_fluidMaterial( vData, &matlID, &getLoc );
  matlLoc = static_cast<TDF::TdfDataLocation>( getLoc );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setDuctType
 */
/*!
 * \brief  Sets the duct type for duct type convection
 *
 *  The duct type is only used when TdfLibraryConvection::Duct is the
 *  convection type that has been specified.  All other convection types
 *  ignore this parameter.
 *
 * \param type  The duct type to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  ductType(), convectionType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setDuctType( TdfDuctType type )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setDuctType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::ductType
 */
/*!
 * \brief  Retrieves the duct type
 *
 *  The duct type is only used when TdfLibraryConvection::Duct is the
 *  convection type that has been specified.  All other convection types
 *  ignore this parameter.
 *
 * \if CppDoc
 *   \param type  Return value.  The duct type that has been specified.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the duct type that has been specified.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setDuctType(), convectionType()
 */
inline TDF::TdfStatus TdfLibraryConvection::ductType( TdfDuctType& type ) const
{
  int getType = 0;
  int status = TdfLibraryConvection_ductType( vData, &getType );
  type = static_cast<TdfLibraryConvection::TdfDuctType>( getType );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setFlowXSectionArea
 */
/*!
 * \brief  Sets the cross sectional area of the flow
 *
 *  The cross sectional area of the flow is required for converting the
 *  flow speed to mass flow rate from volume flow rate.
 *
 *  If the flow type is specified as TdfLibraryConvection::VolumeFlow,
 *  or the flow speed type is specified as TDF::FluidPartTypeData, this
 *  parameter is required to convert the flow rate.
 *
 *  If the convection type is TdfLibraryConvection::Duct, and the
 *  duct type is either TdfLibraryConvection::Circular or
 *  TdfLibraryConvection::Rectangular, this parameter does not need
 *  to be specified, as it will be calculated from the other parameters
 *  needed to specify the duct cross section.
 *
 * \param area  Cross sectional area of the flow, in m^2.  The
 *              area must be > 0.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  flowXSectionArea(), flowType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setFlowXSectionArea( float area )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setFlowXSectionArea( vData, area ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::flowXSectionArea
 */
/*!
 * \brief  Retrieves the cross sectional area of the flow.
 *
 * \if CppDoc
 *   \param area  Return value.  The cross sectional area of the flow,
 *                in m<sup>2</sup>.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns The cross sectional area of the flow, in m^2.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setFlowXSectionArea()
 */
inline TDF::TdfStatus TdfLibraryConvection::flowXSectionArea( float& area ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_flowXSectionArea( vData, &area ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setDiameter
 */
/*!
 * \brief  Sets the diameter of the duct
 *
 *  This parameter is only used when the convection type is
 *  TdfLibraryConvection::Duct, and the duct type is
 *  TdfLibraryConvection::Circular.
 *
 *  The diameter must be > 0.
 *
 * \param dia  Diameter of the duct, in meters.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  diameter(), setLength(), setForcedLength()
 */
inline TDF::TdfStatus TdfLibraryConvection::setDiameter( float dia )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setDiameter( vData, dia ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::diameter
 */
/*!
 * \brief  Retrieves the duct diameter
 *
 *  This parameter is only used when the convection type is
 *  TdfLibraryConvection::Duct, and the duct type is
 *  TdfLibraryConvection::Circular.
 *
 * \if CppDoc
 *   \param dia  Return value.  The diameter of the duct, in meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the diameter of the duct, in meters.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setDiameter(), length(), forcedLength()
 */
inline TDF::TdfStatus TdfLibraryConvection::diameter( float& dia ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_diameter( vData, &dia ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setForcedLength
 */
/*!
 * \brief  Sets the length used for forced convection
 *
 *  The forced length is the length of the geometry along which the
 *  forced convection is applied, and as such it is the length parallel
 *  to the direction of the flow.  This length is only used when the
 *  library convection type is TdfLibraryConvection::Automatic.
 *
 *  The forced length must be >= 0.
 *
 * \param len  Forced convection length, in meters
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  forcedLength(), setLength(), setWidth(), setHeight(), setDiameter()
 */
inline TDF::TdfStatus TdfLibraryConvection::setForcedLength( float len )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setForcedLength( vData, len ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::forcedLength
 */
/*!
 * \brief  Retrieves the forced convection characteristic length
 *
 * \if CppDoc
 *   \param len  Return value.  The forced length, in meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the forced length, in meters.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setForcedLength(), length(), width(), height(), diameter()
 */
inline TDF::TdfStatus TdfLibraryConvection::forcedLength( float& len ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_forcedLength( vData, &len ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setLength
 */
/*!
 * \brief  Sets the length used for convection
 *
 * The length means different things, depending on the convection type:
 *
 * \arg TdfLibraryConvection::Automatic
 *    The horizontal projected length of the geometry, used to compute the
 *    horizontal plate characteristic length.
 * \arg TdfLibraryConvection::Duct
 *    The length of the duct.
 *
 *  The length must be >= 0.
 *
 * \param len  Length to store, in meters
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  length(), setForcedLength(), setWidth(), setHeight(), setDiameter()
 */
inline TDF::TdfStatus TdfLibraryConvection::setLength( float len )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setLength( vData, len ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::length
 */
/*!
 * \brief  Retrieves the length
 *
 * \if CppDoc
 *   \param len  Return value.  Length, in meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns length, in meters.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setLength(), forcedLength(), width(), height(), diameter()
 */
inline TDF::TdfStatus TdfLibraryConvection::length( float& len ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_length( vData, &len ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setWidth
 */
/*!
 * \brief  Sets the width used for convection
 *
 *  The width means different things, based on convection type
 *
 * \arg TdfLibraryConvection::Automatic
 *    The horizontal projected width of the geometry, used to compute the
 *    horizontal plate characteristic length.
 * \arg TdfLibraryConvection::Duct
 *    The width of the duct cross section.  This is only used when
 *    the duct type is TdfLibraryConvection::Rectangular.
 *
 *  The width must be >= 0.
 *
 * \param wid  The width to store, in meters.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  width(), setLength(), setForcedLength(), setHeight(), setDiameter()
 */
inline TDF::TdfStatus TdfLibraryConvection::setWidth( float wid )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setWidth( vData, wid ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::width
 */
/*!
 * \brief  Retrieves the width
 *
 * \if CppDoc
 *   \param wid  Return value.  The width, in meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the width, in meters.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setWidth(), length(), forcedLength(), height(), diameter()
 */
inline TDF::TdfStatus TdfLibraryConvection::width( float& wid ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_width( vData, &wid ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setHeight
 */
/*!
 * \brief  Sets the height used for convection
 *
 *  The height means different things, based on convection type
 *
 * \arg TdfLibraryConvection::Automatic
 *    The height of the geometry that is subjected to convection.  This
 *    is the characteristic length used for vertical plate natural convection.
 * \arg TdfLibraryConvection::Duct
 *    The height of the duct cross section.  This is only used when
 *    the duct type is TdfLibraryConvection::Rectangular.
 *
 *  The height must be >= 0.
 *
 * \param ht  The height to store, in meters
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  height(), setLength(), setForcedLength(), setWidth(), setDiameter()
 */
inline TDF::TdfStatus TdfLibraryConvection::setHeight( float ht )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setHeight( vData, ht ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::height
 */
/*!
 * \brief  Retrieves the height
 *
 * \if CppDoc
 *   \param ht  Return value.  The height, in meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the height, in meters.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setHeight(), length(), forcedLength(), width(), diameter()
 */
inline TDF::TdfStatus TdfLibraryConvection::height( float& ht ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_height( vData, &ht ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setHydraulicDiameter
 */
/*!
 * \brief  Sets the hydraulic diameter
 *
 *  The hydraulic diameter is only used when the convection type is
 *  TdfLibraryConvection::Duct, and the duct type is
 *  TdfLibraryConvection::Other.  When the duct type is one of the
 *  other choices, the hydraulic diameter is computed from the duct
 *  cross section specifications that are given.
 *
 *  The hdyraulic diameter must be > 0.
 *
 * \param dh  Hydraulic diameter to store, in meters
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  hydraulicDiameter(), setDiameter()
 */
inline TDF::TdfStatus TdfLibraryConvection::setHydraulicDiameter( float dh )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setHydraulicDiameter( vData, dh ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::hydraulicDiameter
 */
/*!
 * \brief  Retrieves the hydraulic diameter
 *
 *  The hydraulic diameter is only used when the convection type is
 *  TdfLibraryConvection::Duct, and the duct type is
 *  TdfLibraryConvection::Other.  When the duct type is one of the
 *  other choices, the hydraulic diameter is computed from the duct
 *  cross section specifications that are given.
 *
 * \if CppDoc
 *   \param dh  Return value.  The hydraulic diameter, in meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the hydraulic diameter, in meters.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setHydraulicDiameter(), diameter()
 */
inline TDF::TdfStatus TdfLibraryConvection::hydraulicDiameter( float& dh ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_hydraulicDiameter( vData, &dh ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setConstant1
 */
/*!
 * \brief  Sets the constant C1
 *
 *  The constant C1 is only used when the convection type is
 *  TdfLibraryConvection::Simple, and is used in the formula<br>
 *  <code>
      h = C2 + C1*V
    </code><br>
 *  for computing the convective heat transfer.
 *
 * \param c1  Constant C1 to store, in W-s/m^3-K.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  constant1(), setConstant2()
 */
inline TDF::TdfStatus TdfLibraryConvection::setConstant1( float c1 )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setConstant1( vData, c1 ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::constant1
 */
/*!
 * \brief  Retrieves the C1 constant
 *
 *  The constant C1 is only used when the convection type is
 *  TdfLibraryConvection::Simple.
 *
 *
 * \if CppDoc
 *   \param c1  Return value.  The C1 constant, in W-s/m<sup>3</sup>-K.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the C1 constant, in W-s/m^3-K.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setConstant1(), constant2()
 */
inline TDF::TdfStatus TdfLibraryConvection::constant1( float& c1 ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_constant1( vData, &c1 ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setConstant2
 */
/*!
 * \brief  Sets the constant C2
 *
 *  The constant C2 is only used when the convection type is
 *  TdfLibraryConvection::Simple, and is used in the formula<br>
 *  <code>
      h = C2 + C1*V
    </code><br>
 *  for computing the convective heat transfer.
 *
 * \param c2  Constant C2 to store, in W/m^2-K.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  constant2(), setConstant1()
 */
inline TDF::TdfStatus TdfLibraryConvection::setConstant2( float c2 )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setConstant2( vData, c2 ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::constant2
 */
/*!
 * \brief  Retrieves the C2 constant
 *
 *  The constant C2 is only used when the convection type is
 *  TdfLibraryConvection::Simple.
 *
 * \if CppDoc
 *   \param c2  Return value.  The C2 constant, in W/m<sup>2</sup>-K.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns  the C2 constant, in W/m^2-K.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setConstant2(), constant1()
 */
inline TDF::TdfStatus TdfLibraryConvection::constant2( float& c2 ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_constant2( vData, &c2 ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setMultiplier
 */
/*!
 * \brief  Sets the library convection multiplier
 *
 *  The multiplier is a constant value that is multiplied by the
 *  computed h coefficient.  A multiplier of 2 doubles the amount of
 *  heat that is transferred via convection.  A multiplier of 0 will
 *  disable the library convection.
 *
 * \param mult  Convection multiplier to store, unitless
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  multiplier()
 */
inline TDF::TdfStatus TdfLibraryConvection::setMultiplier( float mult )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setMultiplier( vData, mult ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::multiplier
 */
/*!
 * \brief  Retrieves the library convection  multiplier
 *
 * \if CppDoc
 *   \param mult  Return value.  The convection multiplier, unitless.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the convection multiplier, unitless.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setMultiplier()
 */
inline TDF::TdfStatus TdfLibraryConvection::multiplier( float& mult ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_multiplier( vData, &mult ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setAeroSurfaceType
 */
/*!
 * \brief  Sets the surface type for aerodynamic convection
 *
 *  This function sets the type of surface subjected to convection via
 *  high-speed flow.  The type is used to select the appropriate convection
 *  correlation for this flow regime, and is only used when the convection
 *  type is set to TdfLibraryConvection::Aerodynamic.  All other convection
 *  types ignore this parameter.
 *
 * \param type  The aerodynamic surface type to store.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa aeroSurfaceType(), convectionType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setAeroSurfaceType( TdfAeroSurfaceType type )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setAeroSurfaceType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::aeroSurfaceType
 */
/*!
 * \brief  Retrieves the surface type for aerodynamic convection
 *
 *  This function retrieves the type of surface subjected to convection via
 *  high-speed flow.  The type is used to select the appropriate convection
 *  correlation for this flow regime, and is only used when the convection
 *  type is set to TdfLibraryConvection::Aerodynamic.  All other convection
 *  types ignore this parameter.
 *
 * \if CppDoc
 *   \param type  Return value. The aerodynamic surface type.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the aerodynamic surface type.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setAeroSurfaceType(), convectionType()
 */
inline TDF::TdfStatus TdfLibraryConvection::aeroSurfaceType( TdfAeroSurfaceType& type ) const
{
  int getType = 0;
  int status = TdfLibraryConvection_aeroSurfaceType( vData, &getType );
  type = static_cast<TdfLibraryConvection::TdfAeroSurfaceType>( getType );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setAeroNoseType
 */
/*!
 * \brief  Sets the nose shape for aerodynamic convection
 *
 *  This function sets the type of nose shape subjected to convection via
 *  high-speed flow.  The type is used to select the appropriate convection
 *  correlation for this flow regime, and is only used when the convection
 *  type is set to TdfLibraryConvection::Aerodynamic and the aerodynamic
 *  surface type is set to TdfLibraryConvection::Nose.  All other convection
 *  types and aerodynamic surface types ignore this parameter.
 *
 * \param type  The nose shape to set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa aeroNoseType(), convectionType(), aeroSurfaceType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setAeroNoseType( TdfAeroNoseType type )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setAeroNoseType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::aeroNoseType
 */
/*!
 * \brief  Retrieves the nose shape for aerodynamic convection
 *
 *  This function retrieves the type of nose shape subjected to convection
 *  via high-speed flow.  The type is used to select the appropriate
 *  convection correlation for this flow regime, and is only used when the
 *  convection type is set to TdfLibraryConvection::Aerodynamic and the
 *  aerodynamic surface type is set to TdfLibraryConvection::Nose.  All
 *  other convection types and aerodynamic surface types ignore this
 *  parameter.
 *
 * \if CppDoc
 *   \param type  Return value.  The nose shape.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the nose shape.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setAeroNoseType(), convectionType(), aeroSurfaceType()
 */
inline TDF::TdfStatus TdfLibraryConvection::aeroNoseType( TdfAeroNoseType& type ) const
{
  int getType = 0;
  int status = TdfLibraryConvection_aeroNoseType( vData, &getType );
  type = static_cast<TdfLibraryConvection::TdfAeroNoseType>( getType );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setConeHalfAngle
 */
/*!
 * \brief  Sets the half angle of a conical nose type
 *
 *  The half angle is defined as the angle between a cone centerline and
 *  its outer surface.  This parameter is used to determine the aerodynamic
 *  convection coefficient for cone shaped noses.  It is only used when the
 *  convection type is set to TdfLibraryConvection::Aerodynamic and the
 *  aerodynamic surface type is set to TdfLibraryConvection::Nose.  All
 *  other convection types and aerodynamic surface types ignore this
 *  parameter.
 *
 * \param delta  The half angle to set measured in degrees.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa coneHalfAngle(), convectionType(), aeroNoseType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setConeHalfAngle( float delta )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setConeHalfAngle( vData, delta ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::coneHalfAngle
 */
/*!
 * \brief  Retrieves the half angle of a conical nose type
 *
 *  The half angle is defined as the angle between a cone centerline and
 *  its outer surface.  This parameter is used to determine the aerodynamic
 *  convection coefficient for cone shaped noses.  It is only used when the
 *  convection type is set to TdfLibraryConvection::Aerodynamic and the
 *  aerodynamic surface type is set to TdfLibraryConvection::Nose.  All
 *  other convection types and aerodynamic surface types ignore this
 *  parameter.
 *
 * \if CppDoc
 *   \param delta  Return value.  The half angle measured in degrees.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the half angle measured in degrees.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa coneHalfAngle(), convectionType(), aeroNoseType()
 */
inline TDF::TdfStatus TdfLibraryConvection::coneHalfAngle( float& delta ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_coneHalfAngle( vData, &delta ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setLeadingEdgeDiameter
 */
/*!
 * \brief  Sets the leading edge diameter for an aerodynamic surface.
 *
 *  The leading edge diameter is defined the diameter at the point where
 *  airflow first meets an airfoil or nose of an aircraft.  This parameter
 *  is used in correlations for calculating the convection via high-speed
 *  flow.  It is only used when TdfLibraryConvection::Aerodynamic is
 *  the specified convection type.  All other convection types ignore this
 *  parameter.
 *
 * \param dia  The diameter to set measured in meters.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  leadingEdgeDiameter(), convectionType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setLeadingEdgeDiameter( float dia )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setLeadingEdgeDiameter( vData, dia ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::leadingEdgeDiameter
 */
/*!
 * \brief  Retrieves the leading edge diameter for an aerodyanmic surface.
 *
 *  The leading edge diameter is defined as the diameter at the point where
 *  airflow first meets an airfoil or nose of an aircraft.  This parameter
 *  is used in correlations for calculating the convection via high-speed
 *  flow.  It is only used when TdfLibraryConvection::Aerodynamic is
 *  the specified convection type.  All other convection types ignore this
 *  parameter.
 *
 * \if CppDoc
 *   \param dia  Return value. The leading edge diameter, meters.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the leading edge diameter, meters.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  leadingEdgeDiameter(), convectionType()
 */
inline TDF::TdfStatus TdfLibraryConvection::leadingEdgeDiameter( float& dia ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_leadingEdgeDiameter( vData, &dia ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setStagnationElement
 */
/*!
 * \brief  Sets the ID of the element that defines the stagnation point
 *
 *  The stagnation point is the point on a TdfLibraryConvection::Nose where
 *  the fluid flow velocity is zero.  This parameter is used to determine
 *  the aerodynamic convection coefficient for noses.  It is only used when
 *  the convection type is set to TdfLibraryConvection::Aerodynamic and the
 *  aerodynamic surface type is set to TdfLibraryConvection::Nose.  All
 *  other convection types and aerodynamic surface types ignore this parameter.
 *
 * \param elementID  The element ID
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa stagnationElement(), convectionType(), aeroSurfaceType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setStagnationElement( int elementID )
{
  return static_cast<TDF::TdfStatus>(
    TdfLibraryConvection_setStagnationElement( vData, elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::stagnationElement
 */
/*!
 * \brief  Retrieves the ID of the element that defines the stagnation point
 *
 *  The stagnation point is the point on a TdfLibraryConvection::Nose where
 *  the fluid flow velocity is zero.  This parameter is used to determine
 *  the aerodynamic convection coefficient for noses.  It is only used when
 *  the convection type is set to TdfLibraryConvection::Aerodynamic and the
 *  aerodynamic surface type is set to TdfLibraryConvection::Nose.  All
 *  other convection types and aerodynamic surface types ignore this parameter.
 *
 * \if CppDoc
 *   \param elementID  Return value.  The element ID.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the element ID.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa stagnationElement(), convectionType(), aeroSurfaceType()
 */
inline TDF::TdfStatus TdfLibraryConvection::stagnationElement( int& elementID ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_stagnationElement( vData, &elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setLeadingEdgeStartElement
 */
/*!
 * \brief  Sets the ID of the element that defines the initial point on
 *         the stagnation line
 *
 *  The stagnation line is the locus of points where the fluid flow velocity
 *  is zero on a TdfLibraryConvection::Airfoil.  This parameter is used to
 *  determine the aerodynamic convection coefficient for noses.  It is only
 *  used when the convection type is set to TdfLibraryConvection::Aerodynamic
 *  and the aerodynamic surface type is set to TdfLibraryConvection::Airfoil.
 *  All other convection types and aerodynamic surface types ignore this
 *  parameter.
 *
 * \param elementID  The element ID.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa leadingEdgeStartElement(), convectionType(), aeroSurfaceType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setLeadingEdgeStartElement( int elementID )
{
  return static_cast<TDF::TdfStatus>(
    TdfLibraryConvection_setLeadingEdgeStartElement( vData, elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::leadingEdgeStartElement
 */
/*!
 * \brief  Retrieves the ID of the element that defines the initial point on
 *         the stagnation line
 *
 *  The stagnation line is the locus of points where the fluid flow velocity
 *  is zero on a TdfLibraryConvection::Airfoil.  This parameter is used to
 *  determine the aerodynamic convection coefficient for noses.  It is only
 *  used when the convection type is set to TdfLibraryConvection::Aerodynamic
 *  and the aerodynamic surface type is set to TdfLibraryConvection::Airfoil.
 *  All other convection types and aerodynamic surface types ignore this
 *  parameter.
 *
 * \if CppDoc
 *   \param elementID  Return value.  The element ID.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the element ID.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setLeadingEdgeStartElement(), convectionType(), aeroSurfaceType()
 */
inline TDF::TdfStatus TdfLibraryConvection::leadingEdgeStartElement( int& elementID ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfLibraryConvection_leadingEdgeStartElement( vData, &elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setLeadingEdgeEndElement
 */
/*!
 * \brief  Sets the ID of the element that defines the final point on
 *         the stagnation line
 *
 *  The stagnation line is the locus of points where the fluid flow velocity
 *  is zero on a TdfLibraryConvection::Airfoil.  This parameter is used to
 *  determine the aerodynamic convection coefficient for noses.  It is only
 *  used when the convection type is set to TdfLibraryConvection::Aerodynamic
 *  and the aerodynamic surface type is set to TdfLibraryConvection::Airfoil.
 *  All other convection types and aerodynamic surface types ignore this
 *  parameter.
 *
 * \param elementID  The element ID.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa leadingEdgeEndElement(), convectionType(), aeroSurfaceType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setLeadingEdgeEndElement( int elementID )
{
  return static_cast<TDF::TdfStatus>(
    TdfLibraryConvection_setLeadingEdgeEndElement( vData, elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::leadingEdgeEndElement
 */
/*!
 * \brief  Retrieves the ID of the element that defines the final point on
 *         the stagnation line
 *
 *  The stagnation line is the locus of points where the fluid flow velocity
 *  is zero on a TdfLibraryConvection::Airfoil.  This parameter is used to
 *  determine the aerodynamic convection coefficient for noses.  It is only
 *  used when the convection type is set to TdfLibraryConvection::Aerodynamic
 *  and the aerodynamic surface type is set to TdfLibraryConvection::Airfoil.
 *  All other convection types and aerodynamic surface types ignore this
 *  parameter.
 *
 * \if CppDoc
 *   \param elementID  Return value.  The element ID.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the element ID.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setLeadingEdgeEndElement(), convectionType(), aeroSurfaceType()
 */
inline TDF::TdfStatus TdfLibraryConvection::leadingEdgeEndElement( int& elementID ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfLibraryConvection_leadingEdgeEndElement( vData, &elementID ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::setAltitude
 */
/*!
 * \brief  Sets the altitude for an aerodynamic surface.
 *
 *  Altitude is used to determine the air properties used in correlations
 *  for calculating the convection via high-speed flow.  It is only used
 *  when TdfLibraryConvection::Aerodynamic is the specified convection
 *  type.  All other convection types ignore this parameter.
 *
 * \param altitude The altitude of the surface in meters above sea level.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  altitude(), convectionType()
 */
inline TDF::TdfStatus TdfLibraryConvection::setAltitude( float altitude )
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_setAltitude( vData, altitude ) );
}

/*----------------------------------------------------------------------
 *  TdfLibraryConvection::altitude
 */
/*!
 * \brief  Retrieves the altitude for an aerodynamic surface.
 *
 *  Altitude is used to determine the air properties used in correlations
 *  for calculating the convection via high-speed flow.  It is only used
 *  when TdfLibraryConvection::Aerodynamic is the specified convection
 *  type.  All other convection types ignore this parameter.
 *
 * \if CppDoc
 *   \param altitude  The altitude of the surface in meters above sea level.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the altitude of the surface in meters above sea level.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setAltitude(), convectionType()
 */
inline TDF::TdfStatus TdfLibraryConvection::altitude( float& altitude ) const
{
  return static_cast<TDF::TdfStatus>( TdfLibraryConvection_altitude( vData, &altitude ) );
}


inline void TdfLibraryConvection::setInternalData( const LibConvecParam& param )
{
  TdfLibraryConvection_setInternalData( vData, &param );
}

inline LibConvecParam& TdfLibraryConvection::internalData() const
{
  return *TdfLibraryConvection_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_LIB_CONVEC_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

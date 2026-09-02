/** @addtogroup referencegroup
 *
 *  @{
 */

/*!
 *  \file  tdfmaterial.h
 *  \brief Definition of TdfMaterial class.
 *
 *  This file contains the definition of the TdfMaterial class, which
 *  is a data class provided for setting/retrieving material data
 *  to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_MATERIAL_H
#  define TAI_TDF_MATERIAL_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfmaterial-wrapper.h"

/*--------------------------------------------------------------------
  public #defines,
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfMaterialInternal;
class Material;

/*!
 * \class TdfMaterial
 * \brief Data class for material data
 *
 *  This class contains all the information needed for adding,
 *  retrieving, or changing material data in the Tdf file.
 */
class TdfMaterial : public TDF
{
public:
  TdfMaterial();
  TdfMaterial( const TdfMaterial& src );
  ~TdfMaterial();
  TdfMaterial& operator=( const TdfMaterial& src );

  enum TdfMaterialType {
    Solid,
    Anisotropic,
    Transparent,
    Fluid,
    Clothing,
    Soil,
    PhaseChange,
    DirectionalTransparent,
    CoatedFabric,
    FabricAdhesive,
    LivingTissue
  };

  enum TdfPhysiologicalType {
    Brain,
    Lung,
    Bone,
    Muscle,
    InnerMuscle,
    GITract,
    Fat,
    Skin,
    Hypothalamus,
    Blood,
    Other
  };

  // Set functions
  TdfStatus setName( const char* matlName );
  TdfStatus setType( TdfMaterialType type );

  TdfStatus setConductivity( float k );
  TdfStatus setConductivity( int curveID, TdfCurveType type );

  TdfStatus setVerticalConductivity( float k );
  TdfStatus setVerticalConductivity( int curveID );

  TdfStatus setPrincipalLateralConductivity( float k );
  TdfStatus setPrincipalLateralConductivity( int curveID );

  TdfStatus setTwoDimensionalAnisotropicConductivity( bool twoD );

  TdfStatus setDensity( float rho );
  TdfStatus setDensity( int curveID, TdfCurveType type );

  TdfStatus setSpecificHeat( float Cp );
  TdfStatus setSpecificHeat( int curveID, TdfCurveType type );

  TdfStatus setViscosity( float visc );
  TdfStatus setViscosity( int curveID );

  TdfStatus setPrandtl( float Pr );
  TdfStatus setPrandtl( int curveID );

  TdfStatus setCoefficientOfVolumetricExpand( float beta );
  TdfStatus setCoefficientOfVolumetricExpand( int curveID );

  TdfStatus setTransmittance( float trans );
  TdfStatus setTransmittance( int curveID );

  TdfStatus setReflectance( float refl );
  TdfStatus setReflectance( int curveID );

  TdfStatus setThickness( float thick );

  TdfStatus setEvaporativeResistance( float evapRes );
  TdfStatus setAreaFactor( float areaFactor );
  TdfStatus setThermalResistance( float thermRes );

  TdfStatus setClappAndHornbergerBParameter( float clappB );
  TdfStatus setSaturatedHydraulicConductivity( float hydraulicK );
  TdfStatus setSaturatedMatricPotential( float matricPot );
  TdfStatus setPorosity( float porosity );

  TdfStatus setLiquidusTemperature( float liquidusTemperature );
  TdfStatus setSolidusTemperature( float solidusTemperature );
  TdfStatus setSpecificHeatSolid( float specificHeatSolid );
  TdfStatus setSpecificHeatLiquid( float specificHeatLiquid );
  TdfStatus setLatentHeatOfFusion( float latentHeatOfFusion );

  TdfStatus setIndexOfRefraction( float index );
  TdfStatus setIndexOfRefraction( int curveID );

  TdfStatus setIsDiffuseIllumination( bool isDiffuse );
  TdfStatus setIlluminationIncidentAngle( float angle );

  TdfStatus setPhysiologicalType( TdfPhysiologicalType type );
  TdfStatus setBasalBloodFlow( float bloodFlow );
  TdfStatus setBasalMetabolicHeating( float heating );

  // Get functions
  const char* name() const;
  TdfMaterialType type() const;

  TdfDataType conductivityType() const;
  TdfStatus conductivity( float& k ) const;
  TdfStatus conductivityCurve( int& curveID, TdfCurveType& type ) const;

  TdfDataType verticalConductivityType() const;
  TdfStatus verticalConductivity( float& k ) const;
  TdfStatus verticalConductivityCurve( int& curveID ) const;

  TdfDataType principalLateralConductivityType() const;
  TdfStatus principalLateralConductivity( float& k ) const;
  TdfStatus principalLateralConductivityCurve( int& curveID ) const;

  TdfStatus twoDimensionalAnisotropicConductivity( bool& twoD ) const;

  TdfDataType densityType() const;
  TdfStatus density( float& rho ) const;
  TdfStatus densityCurve( int& curveID, TdfCurveType& type ) const;

  TdfDataType specificHeatType() const;
  TdfStatus specificHeat( float& Cp ) const;
  TdfStatus specificHeatCurve( int& curveID, TdfCurveType& type ) const;

  TdfDataType viscosityType() const;
  TdfStatus viscosity( float& visc ) const;
  TdfStatus viscosityCurve( int& curveID ) const;

  TdfDataType prandtlType() const;
  TdfStatus prandtl( float& Pr ) const;
  TdfStatus prandtlCurve( int& curveID ) const;

  TdfDataType coefficientOfVolumetricExpandType() const;
  TdfStatus coefficientOfVolumetricExpand( float& beta ) const;
  TdfStatus coefficientOfVolumetricExpandCurve( int& curveID ) const;

  TdfDataType transmittanceType() const;
  TdfStatus transmittance( float& trans ) const;
  TdfStatus transmittanceCurve( int& curveID ) const;

  TdfDataType reflectanceType() const;
  TdfStatus reflectance( float& refl ) const;
  TdfStatus reflectanceCurve( int& curveID ) const;

  TdfStatus thickness( float& thick ) const;
  TdfStatus clappAndHornbergerBParameter( float& clappB ) const;
  TdfStatus saturatedHydraulicConductivity( float& hydraulicK ) const;
  TdfStatus saturatedMatricPotential( float& matricPot ) const;
  TdfStatus porosity( float& porosity ) const;

  TdfStatus liquidusTemperature( float& liquidusTemperature ) const;
  TdfStatus solidusTemperature( float& solidusTemperature ) const;
  TdfStatus specificHeatSolid( float& specificHeatSolid ) const;
  TdfStatus specificHeatLiquid( float& specificHeatLiquid ) const;
  TdfStatus latentHeatOfFusion( float& latentHeatOfFusion ) const;

  TdfStatus evaporativeResistance( float& evapRes ) const;
  TdfStatus areaFactor( float& areaFactor ) const;
  TdfStatus thermalResistance( float& thermRes ) const;

  TdfDataType indexOfRefractionType() const;
  TdfStatus indexOfRefraction( float& index ) const;
  TdfStatus indexOfRefractionCurve( int& curveID ) const;

  TdfStatus isDiffuseIllumination( bool& isDiffuse ) const;
  TdfStatus illuminationIncidentAngle( float& angle ) const;

  TdfPhysiologicalType physiologicalType() const;
  TdfStatus basalBloodFlow( float& bloodFlow ) const;
  TdfStatus basalMetabolicHeating( float& heating ) const;

private:
  friend class TdfIO;

  void setInternalData( const Material& matl );
  const Material& internalData() const;

private:
  TdfMaterialInternal* vData;
};

/*!
 * \enum TdfMaterial::TdfMaterialType
 *
 * Enumerated type used to indicate the type of material.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::Solid
 *
 *  Indicates that the material is a solid material.
 *  Only constant material properties are supported with this material type.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::Anisotropic
 *
 *  Indicates that the material does not have a homogeneous conductivity.
 *  The conductivity through the thickness is different than the conductivity
 *  parallel to the surface of the material.
 *  Only constant material properties are supported with this material type.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::Transparent
 *
 *  Indicates that the material is a transparent material, which will
 *  transmit solar energy through it.
 *  Only constant material properties are supported with this material type.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::Fluid
 *
 *  Indicates that the material is a fluid or gaseous material.
 *  This material type supports temperature-varying material properties,
 *  as well as constant properties.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::Clothing
 *
 *  Indicates that the material is a clothing material.
 *  This material type supports specifying clothing properties as resistances
 *  as well as increased radiation and convection due to increased surface
 *  area.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::Soil
 *
 *  Indicates that the material is a soil, as part of a multi-layer soil
 *  type part. This material type supports the modeling of soil moisture
 *  through layers of parts.  Moisture dependent properties are only
 *  supported by this material type.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::PhaseChange
 *
 *  Indicates that the material supports phase change.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::DirectionalTransparent
 *
 *  Indicates that the material is a directional transparent material, which
 *  will transmit solar energy through it.
 *  Only constant material properties are supported with this material type.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::CoatedFabric
 *
 *  Indicates that the material is a coated fabric material, which has a
 *  temperature and humidity ratio dependent evaporative resistance.  This
 *  type of material does not affect the thermal simulation.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::FabricAdhesive
 *
 *  Indicates that the material is an adhesive used to bind layers of fabric
 *  or clothing together.
 */
/*!
 * \var TdfMaterial::TdfMaterialType TdfMaterial::LivingTissue
 *
 *  Indicates that the material is a living tissue, which supports a physiological type,
 *  Basal Metabolic Heating rate, and Blood Flow Rate. This material can be used by the
 *  Human Thermal Extension.
 */


/*!
 * \enum TdfMaterial::TdfPhysiologicalType
 *
 * Enumerated type used to indicate the physiological type of tissue materials
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::Brain
 *
 *  Indicates that the material is Brain tissue
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::Lung
 *
 *  Indicates that the material is Lung tissue
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::Bone
 *
 *  Indicates that the material is Bone tissue
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::Muscle
 *
 *  Indicates that the material is Muscle tissue
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::InnerMuscle
 *
 *  Indicates that the material is Inner Muscle tissue
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::GITract
 *
 *  Indicates that the material is Gastrointestinal Tract tissue
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::Fat
 *
 *  Indicates that the material is Fat tissue
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::Skin
 *
 *  Indicates that the material is Skin tissue
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::Hypothalamus
 *
 *  Indicates that the material is Hypothalamus tissue
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::Blood
 *
 *  Indicates that the material is Blood tissue
 */
/*!
 * \var TdfMaterial::TdfPhysiologicalType TdfMaterial::Other
 *
 *  Indicates that the material is of some other physiological type.
 *  Other types do not have special meaning to the Human Thermal Extension.
 */

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfMaterial::TdfMaterial
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs a default material, which is a
 *  TdfMaterial::Solid type material.
 *
 * \sa  TdfMaterial(const TdfMaterial &), ~TdfMaterial()
 */
inline TdfMaterial::TdfMaterial()
{
  vData = TdfMaterial_Constructor();
}


/*----------------------------------------------------------------------
 *  TdfMaterial::TdfMaterial
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfMaterial(), ~TdfMaterial(), operator=()
 */
inline TdfMaterial::TdfMaterial( const TdfMaterial& src )
{
  vData = TdfMaterial_CopyConstructor( src.vData );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::~TdfMaterial
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfMaterial(), TdfMaterial(const TdfMaterial &)
 */
inline TdfMaterial::~TdfMaterial()
{
  TdfMaterial_Destructor( vData );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  This function overwrites the class member data with the data from
 *  the specified clas
 *
 * \param src  Instance of the class to copy from
 *
 * \return  Returns the dereferenced `this' pointer.
 *
 * \sa  TdfMaterial(const TdfMaterial &)
 */
inline TdfMaterial& TdfMaterial::operator=( const TdfMaterial& src )
{
  TdfMaterial_OperatorAssignment( vData, src.vData );
  return *this;
}


// Set functions
/*----------------------------------------------------------------------
 *  TdfMaterial::setName
 */
/*!
 * \brief  Sets the name of the material
 *
 * \param matlName  Name to set for the material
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
inline TDF::TdfStatus TdfMaterial::setName( const char* matlName )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setName( vData, matlName ) );
}


/*----------------------------------------------------------------------
 *  TDF::TdfStatus TdfMaterial::setType
 */
/*!
 * \brief  Sets the material type
 *
 * \param type  The material type to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  type()
 */
inline TDF::TdfStatus TdfMaterial::setType( TdfMaterialType type )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setType( vData, type ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setConductivity
 */
/*!
 * \brief  Sets the thermal conductivity of the material
 *
 *  Sets the material conductivity as a constant value.
 *
 *  If the material type is TdfMaterial::Solid, this conductivity is the
 *  conductivity used for the entire material.  If the type is
 *  TdfMaterial::Anisotropic, this conductivity is the conductivity used
 *  for transferring heat parallel to the surface of the material.  In this
 *  case, use the setVerticalConductivity() function to set the conductivity
 *  through the thickness.
 *
 * \param k  Thermal conductivity to store, in W/m-K
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setConductivity(int, TdfCurveType),
 *     conductivityType(), conductivity(), conductivityCurve(),
 *     setVerticalConductivity(float),
 *     setPrincipalLateralConductivity(float)
 */
inline TDF::TdfStatus TdfMaterial::setConductivity( float k )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setConductivity( vData, k ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setConductivity
 */
/*!
 * \brief  Sets the thermal conductivity as a temperature-varying curve
 *
 *  Sets the material conductivity as a curve that varies with
 *  temperature or moisture.
 *
 *  If the material type is TdfMaterial::Solid, this conductivity is the
 *  conductivity used for the entire material.  If the type is
 *  TdfMaterial::Anisotropic, this conductivity is the conductivity used
 *  for transferring heat parallel to the surface of the material.  In this
 *  case, use the setVerticalConductivity() function to set the conductivity
 *  through the thickness.
 *
 * \param curveID  Id of the ConductivityCurve curve to assign.
 * \param type     Type of conductivity curve.  Valid types are
 *                   - TDF::ConductivityCurve
 *                   - TDF::ConductivityVsMoistureCurve
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setConductivity(float), conductivity(),
 *     conductivityType(), conductivityCurve(),
 *     setVerticalConductivity(int, TdfCurveType),
 *     setPrincipalLateralConductivity(int)
 */
inline TDF::TdfStatus TdfMaterial::setConductivity( int curveID, TdfCurveType type )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setConductivity1( vData, curveID, type ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setVerticalConductivity
 */
/*!
 * \brief  Sets the conductivity through the thickness
 *
 *  Sets the material conductivity as a constant value.
 *
 *  This property is only used to describe TdfMaterial::Anisotropic
 *  materials.  All other material types ignore this property.
 *
 * \param k  Conductivity to store, in W/m-K
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setVerticalConductivity(int, TdfCurveType),
 *     verticalConductivityType(), verticalConductivity(),
 *     verticalConductivityCurve(),
 *     setConductivity(float),
 *     setPrincipalLateralConductivity(float)
 */
inline TDF::TdfStatus TdfMaterial::setVerticalConductivity( float k )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setVerticalConductivity( vData, k ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setVerticalConductivity
 */
/*!
 * \brief  Sets the conductivity through the thickness
 *
 *  Sets the material conductivity as a curve that varies with temperature.
 *
 *  This property is only used to describe TdfMaterial::Anisotropic
 *  materials.  All other material types ignore this property.
 *
 * \param curveID  Id of the curve to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setVerticalConductivity(int)
 */
inline TDF::TdfStatus TdfMaterial::setVerticalConductivity( int curveID )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setVerticalConductivity1( vData, curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setPrincipalLateralConductivity
 */
/*!
 * \brief  Sets the conductivity along the principal direction defined by
 *         the part or the part layer.
 *
 *  Sets the material conductivity as a constant value.
 *
 *  This property is only used to describe TdfMaterial::Anisotropic
 *  materials.  All other material types ignore this property.
 *
 * \param k  Conductivity to store, in W/m-K
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setPrincipalLateralConductivity(int),
 *     principalLateralConductivityType(),
 *     principalLateralConductivity(),
 *     setVerticalConductivity(float),
 *     setConductivity(float)
 */
inline TDF::TdfStatus TdfMaterial::setPrincipalLateralConductivity( float k )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setPrincipalLateralConductivity( vData, k ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setPrincipalLateralConductivity
 */
/*!
 * \brief  Sets the conductivity along the principal direction defined by
 *         the part or the part layer.
 *
 *  Sets the material conductivity as a curve that varies with temperature.
 *
 *  This property is only used to describe TdfMaterial::Anisotropic
 *  materials.  All other material types ignore this property.
 *
 * \param curveID  Id of the curve to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa principalLateralConductivityType(),
 *     principalLateralConductivityCurve(),
 *     setPrincipalLateralConductivity(float),
 *     setVerticalConductivity(int),
 *     setConductivity(int, TdfCurveType)
 */
inline TDF::TdfStatus TdfMaterial::setPrincipalLateralConductivity( int curveID )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setPrincipalLateralConductivity1( vData, curveID ) );
}


/*---------------------------------------------------------------------
 *       TdfMaterial::setTwoDimensionalAnisotropicConductivity()
 */
/*!
 * \brief  Sets the 2-D flag that signifies if the material has a single lateral
 *         conductivity. True - 2D, False - 3D.
 *
 *  This property is only used to describe TdfMaterial::Anisotropic materials.
 *  All other material types ignore this property.
 *
 * \param twoD The value to set the two dimensional flag to.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::setTwoDimensionalAnisotropicConductivity( bool twoD )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setTwoDimensionalAnisotropicConductivity( vData, TaiBoolToInt( twoD ) ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setDensity
 */
/*!
 * \brief  Sets the density of the material as a constant value
 *
 *  This property is used for all material types.
 *
 * \param rho  Density to store, in kg/m^3
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setDensity(int), densityType(), density(), densityCurve()
 */
inline TDF::TdfStatus TdfMaterial::setDensity( float rho )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setDensity( vData, rho ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setDensity
 */
/*!
 * \brief  Sets the density of the material as a curve that varies with
 *         temperature or moisture.
 *
 *  This property is used for all material types.
 *
 * \param curveID  Id of the density curve, which has units of kg/m^3
 * \param type     Type of density curve.  Valid types are
 *                   - TDF::DensityCurve
 *                   - TDF::DensityVsMoistureCurve
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setDensity(float), densityType(), density(), densityCurve()
 */
inline TDF::TdfStatus TdfMaterial::setDensity( int curveID, TdfCurveType type )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setDensity1( vData, curveID, type ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setSpecificHeat
 */
/*!
 * \brief  Sets the specific heat of the material as a constant value
 *
 *  This property is used for all material types.
 *
 * \param Cp  Specific heat to store, in J/kg-K
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSpecificHeat(int),
 *      specificHeatType(), specificHeat(), specificHeatCurve()
 */
inline TDF::TdfStatus TdfMaterial::setSpecificHeat( float Cp )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setSpecificHeat( vData, Cp ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setSpecificHeat
 */
/*!
 * \brief  Sets the specific heat of the material as a curve that varies
 *         with temperature or moisture.
 *
 *  This property is used for all material types.
 *
 * \param curveID  Id of the specific heat curve, which has units of J/kg-K
 * \param type     Type of specific heat curve.  Valid types are
 *                   - TDF::SpecificHeatCurve
 *                   - TDF::SpecificHeatVsMoistureCurve
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSpecificHeat(float),
 *      specificHeatType(), specificHeat(), specificHeatCurve()
 */
inline TDF::TdfStatus TdfMaterial::setSpecificHeat( int curveID, TdfCurveType type )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setSpecificHeat1( vData, curveID, type ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setViscosity
 */
/*!
 * \brief  Sets the material viscosity
 *
 *  Sets the material viscosity as a constant value.
 *
 *  This material property is only used to describe TdfMaterial::Fluid type
 *  materials.  All other material types ignore this property.
 *
 * \param visc  Viscosity to store, in kg/m-s
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setViscosity(int), viscosityType(), viscosity(), viscosityCurve()
 */
inline TDF::TdfStatus TdfMaterial::setViscosity( float visc )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setViscosity( vData, visc ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setViscosity
 */
/*!
 * \brief  Sets the material viscosity
 *
 *  Sets the material viscosity as a temperature-varying curve.
 *
 *  This material property is only used to describe TdfMaterial::Fluid type
 *  materials.  All other material types ignore this property.
 *
 * \param curveID  Id of the viscosity curve to store
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setViscosity(float), viscosityType(), viscosity(), viscosityCurve()
 */
inline TDF::TdfStatus TdfMaterial::setViscosity( int curveID )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setViscosity1( vData, curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setPrandtl
 */
/*!
 * \brief  Sets the material's Prandtl number
 *
 *  Sets the Prandtl number as a constant value.
 *
 *  This material property is only used to describe TdfMaterial::Fluid type
 *  materials.  All other material types ignore this property.
 *
 * \param Pr  Prandtl number, unitless
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setPrandtl(int), prandtlType(), prandtl(), prandtlCurve()
 */
inline TDF::TdfStatus TdfMaterial::setPrandtl( float Pr )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setPrandtl( vData, Pr ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setPrandtl
 */
/*!
 * \brief  Sets the material's Prandtl number
 *
 *  Sets the Prandtl number as a temperature-varying curve.
 *
 *  This material property is only used to describe TdfMaterial::Fluid type
 *  materials.  All other material types ignore this property.
 *
 * \param curveID  Id of the Prandtl number curve to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setPrandtl(float), prandtlType(), prandtl(), prandtlCurve()
 */
inline TDF::TdfStatus TdfMaterial::setPrandtl( int curveID )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setPrandtl1( vData, curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setCoefficientOfVolumetricExpand
 */
/*!
 * \brief  Sets the material's coefficient of volumetric expansion
 *
 *  Sets the coefficient of volumetric expansion as a constant value.
 *
 *  This material property is only used to describe TdfMaterial::Fluid type
 *  materials.  All other material types ignore this property.
 *
 *  This property, usually referred to as &szlig;, is required for natural
 *  convection calculations.  For ideal gases, &szlig; is 1/T.  Liquids must
 *  use values from a property table.
 *
 * \param beta  Coefficient of volumetric expansion, K^-1
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setCoefficientOfVolumetricExpand(int),
 *      coefficientOfVolumetricExpandType(),
 *      coefficientOfVolumetricExpand(),
 *      coefficientOfVolumetricExpandCurve()
 */
inline TDF::TdfStatus TdfMaterial::setCoefficientOfVolumetricExpand( float beta )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setCoefficientOfVolumetricExpand( vData, beta ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setCoefficientOfVolumetricExpand
 */
/*!
 * \brief  Sets the material's coefficient of volumetric expansion
 *
 *  Sets the coefficient of volumetric expansion as a temperature
 *  varying curve
 *
 *  This material property is only used to describe TdfMaterial::Fluid type
 *  materials.  All other material types ignore this property.
 *
 *  This property, usually referred to as &szlig;, is required for natural
 *  convection calculations.  For ideal gases, &szlig; is 1/T.  Liquids must
 *  use values from a property table.
 *
 * \param curveID  Id of the Coefficient of volumetric expansion curve
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setCoefficientOfVolumetricExpand(float),
 *      coefficientOfVolumetricExpandType(),
 *      coefficientOfVolumetricExpand(),
 *      coefficientOfVolumetricExpandCurve()
 */
inline TDF::TdfStatus TdfMaterial::setCoefficientOfVolumetricExpand( int curveID )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setCoefficientOfVolumetricExpand1( vData, curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setTransmittance
 */
/*!
 * \brief  Sets the material transmittance
 *
 *  Sets the material transmittance as a constant value.
 *
 *  This material property is only used to describe TdfMaterial::Transparent
 *  and TdfMaterial::DirectionalTransparent type materials. All other material
 *  types ignore this property.
 *
 *  The transmittance indicates the amount of solar energy that is
 *  transmitted through the material. This property is required for
 *  modeling glass.
 *
 *  The intrinsic material property of transmissivity cannot be measured
 *  directly, but it can be inferred from the transmittance of a known
 *  thickness of the material, which can be measured. This material property
 *  specifies the value of transmittance that was measured for a given
 *  thickness of the material. From this information the transmittance of a
 *  part of arbitrary thickness of the same material can be determined.
 *
 *  For directional transparent materials, the thickness, index of refraction,
 *  and illumination incident angle are used to determine the transmittance,
 *  so those properties must also be specified.
 *
 * \param trans  Transmittance to store. [0.0 ... 1.0]
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setTransmittance(int), transmittance(),
 *     setReflectance(), setThickness(),
 *     setIndexOfRefraction(), setIsDiffuseIllumination(),
 *     setIlluminationIncidentAngle()
 */
inline TDF::TdfStatus TdfMaterial::setTransmittance( float trans )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setTransmittance( vData, trans ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setTransmittance
 */
/*!
 * \brief  Sets the material transmittance
 *
 *  Sets the material transmittance as a wavelength-dependent curve.
 *
 *  This material property is only used to describe TdfMaterial::Transparent
 *  and TdfMaterial::DirectionalTransparent type materials. All other material
 *  types ignore this property.
 *
 *  The transmittance indicates the amount of solar energy that is
 *  transmitted through the material. This property is required for
 *  modeling glass.
 *
 *  The intrinsic material property of transmissivity cannot be measured
 *  directly, but it can be inferred from the transmittance of a known
 *  thickness of the material, which can be measured. This material property
 *  specifies the value of transmittance that was measured for a given
 *  thickness of the material. From this information the transmittance of a
 *  part of arbitrary thickness of the same material can be determined.
 *
 *  For directional transparent materials, the thickness, index of refraction,
 *  and illumination incident angle are used to determine the transmittance,
 *  so those properties must also be specified.
 *
 * \param curveID  Id of the SpectralTransmittanceCurve to store.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setTransmittance(float), transmittance(),
 *     setReflectance(), setThickness(),
 *     setIndexOfRefraction(), setIsDiffuseIllumination(),
 *     setIlluminationIncidentAngle()
 */
inline TDF::TdfStatus TdfMaterial::setTransmittance( int curveID )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setTransmittance1( vData, curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setReflectance
 */
/*!
 * \brief  Sets the material reflectance
 *
 *  Sets the material reflectance as a constant value.
 *
 *  This material property is only used to describe TdfMaterial::Transparent
 *  type materials.  All other material types ignore this property.
 *
 *  The reflectance indicates the amount of solar energy that is
 *  reflected from the material.
 *
 * \param refl  Reflectance to store. [0.0 ... 1.0]
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  reflectance(), setReflectance(int),
 *      setTransmittance(), setThickness()
 */
inline TDF::TdfStatus TdfMaterial::setReflectance( float refl )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setReflectance( vData, refl ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setReflectance
 */
/*!
 * \brief  Sets the material reflectance
 *
 *  Sets the material reflectance as a wavelength-dependent curve.
 *
 *  This material property is only used to describe TdfMaterial::Transparent
 *  type materials.  All other material types ignore this property.
 *
 *  The reflectance indicates the amount of solar energy that is
 *  reflected from the material.
 *
 * \param curveID  Id of the SpectralReflectanceCurve to store.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  reflectance(), setReflectance(float),
 *      setTransmittance(), setThickness()
 */
inline TDF::TdfStatus TdfMaterial::setReflectance( int curveID )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setReflectance1( vData, curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setThickness
 */
/*!
 * \brief  Sets the material thickness
 *
 *  Sets the material thickness as a constant value.
 *
 *  This material property is only used to describe TdfMaterial::Transparent
 *  and TdfMaterial::DirectionalTransparent type materials.  All other material
 *  types ignore this property.
 *
 *  The intrinsic material property of transmissivity cannot be measured
 *  directly, but it can be inferred from the transmittance of a known
 *  thickness of the material, which can be measured. This material property
 *  specifies the thickness of a material sample for which transmittance was
 *  measured. From this information the transmittance of a part of arbitrary
 *  thickness of the same material can be determined.
 *
 * \param thick  Material thickness, in meters.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  thickness(), setTransmittance(), setReflectance()
 */
inline TDF::TdfStatus TdfMaterial::setThickness( float thick )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setThickness( vData, thick ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setEvaporativeResistance
 */
/*!
 * \brief  Sets the material evaporative resistance.
 *
 *         This material property is only used to describe
 *         TdfMaterial::Clothing type materials. All other material types
 *         ignore this property.
 *
 * \param evapRes  Material evaporative resistance, in m^2-kPa/W .
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  evaporativeResistance()
 */
inline TDF::TdfStatus TdfMaterial::setEvaporativeResistance( float evapRes )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setEvaporativeResistance( vData, evapRes ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setAreaFactor
 */
/*!
 * \brief  Sets the material area factor.
 *
 *         This function sets the material area factor. This value is
 *         multiplied by the surface node area of the part to which the
 *         material is applied to increase the overall surface area. This
 *         value must be greater than or equal to 1.
 *
 *         This material property is only used to describe
 *         TdfMaterial::Clothing type materials. All other material types
 *         ignore this property.
 *
 * \param areaFactor  Material area factor.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  areaFactor()
 */
inline TDF::TdfStatus TdfMaterial::setAreaFactor( float areaFactor )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setAreaFactor( vData, areaFactor ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setThermalResistance
 */
/*!
 * \brief  Sets the material thermal resistance.
 *
 *         This value replaces vertical conductivity for clothing material
 *         types.
 *
 *         This material property is only used to describe
 *         TdfMaterial::Clothing type materials. All other material types
 *         ignore this property.
 *
 * \param thermRes  Material thermal resistance, in m^2-K/W .
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  thermalResistance()
 */
inline TDF::TdfStatus TdfMaterial::setThermalResistance( float thermRes )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setThermalResistance( vData, thermRes ) );
}


/*---------------------------------------------------------------------
 *       TdfMaterial::setClappAndHornbergerBParameter()
 */
/*!
 * \brief  Set the soil material's Clapp and Hornberger B Parameter
 *
 *  This material property is only used to describe TdfMaterial::Soil
 *  type materials.  All other material types ignore this property.
 *
 *  The Clapp and Hornberger B Parameter regards the diffusivity of a soil
 *  type. It is an empirical constant, tied to the diffusivity of a soil.
 *
 * \param clappB   The new clapp and Hornberger B Parameter. It is unitless.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa clappAndHornbergerBParameter()
 */
inline TDF::TdfStatus TdfMaterial::setClappAndHornbergerBParameter( float clappB )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setClappAndHornbergerBParameter( vData, clappB ) );
}


/*---------------------------------------------------------------------
 *       TdfMaterial::setSaturatedHydraulicConductivity()
 */
/*!
 * \brief  Set the soil material's Saturated Hydraulic Conductivity
 *
 *  This material property is only used to describe TdfMaterial::Soil
 *  type materials.  All other material types ignore this property.
 *
 *  The Saturated Hydraulic Conductivity measures the maximum ability for
 *  moisture to move within a soil.
 *
 * \param hydraulicK  The new saturated hydraulic conducivity, in m/s units
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa saturatedHydraulicConductivity()
 */
inline TDF::TdfStatus TdfMaterial::setSaturatedHydraulicConductivity( float hydraulicK )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setSaturatedHydraulicConductivity( vData, hydraulicK ) );
}


/*---------------------------------------------------------------------
 *       TdfMaterial::setSaturatedMatricPotential()
 */
/*!
 * \brief  Set the soil material's Saturated Matric Potential
 *
 *  This material property is only used to describe TdfMaterial::Soil
 *  type materials.  All other material types ignore this property.
 *
 *  The Saturated Matric Potential measures the surface tension (or negative
 *  tension) of a water adhering to the soil. This is expressed as a unit
 *  of length, which is often also described as a "tension head." This unit
 *  can be positive or negative.
 *
 * \param matricPot  The new saturated matric potential, in meter units
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa saturatedMatricPotential()
 */
inline TDF::TdfStatus TdfMaterial::setSaturatedMatricPotential( float matricPot )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setSaturatedMatricPotential( vData, matricPot ) );
}


/*---------------------------------------------------------------------
 *       TdfMaterial::setPorosity()
 */
/*!
 * \brief  Set the soil material's porosity, or saturated volumetric
 *         moisture content
 *
 *  This material property is only used to describe TdfMaterial::Soil
 *  type materials.  All other material types ignore this property.
 *
 *
 * \param porosity The new porosity value. It is a ration, so is unitless.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa porosity()
 */
inline TDF::TdfStatus TdfMaterial::setPorosity( float porosity )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setPorosity( vData, porosity ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setLiquidusTemperature
 */
/*!
 * \brief  Sets the material Liquidus Temperature.
 *
 *         This material property is only used to describe
 *         TdfMaterial::PhaseChange type materials. All other material types
 *         ignore this property.
 *
 * \param liquidusTemperature  Material liquidus temperature, in K.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::setLiquidusTemperature( float liquidusTemperature )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setLiquidusTemperature( vData, liquidusTemperature ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setSolidusTemperature
 */
/*!
 * \brief  Sets the material's Solidus Temperature
 *
 *         This material property is only used to describe
 *         TdfMaterial::Phase Change type materials. All other material types
 *         ignore this property.
 *
 * \param solidusTemperature  Material solidus temperature, in K.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::setSolidusTemperature( float solidusTemperature )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setSolidusTemperature( vData, solidusTemperature ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setSpecificHeatSolid
 */
/*!
 * \brief  Sets the material specific heat as a solid
 *
 *         This material property is only used to describe
 *         TdfMaterial::Phase Change type materials. All other material types
 *         ignore this property.
 *
 * \param specificHeatSolid  Material specific heat as a solid, in J/kg-K
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::setSpecificHeatSolid( float specificHeatSolid )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setSpecificHeatSolid( vData, specificHeatSolid ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setSpecificHeatLiquid
 */
/*!
 * \brief  Sets the material specific heat as a liquid
 *
 *         This material property is only used to describe
 *         TdfMaterial::Phase Change type materials. All other material types
 *         ignore this property.
 *
 * \param specificHeatLiquid  Material specific heat as a liquid, in J/kg-K
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::setSpecificHeatLiquid( float specificHeatLiquid )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setSpecificHeatLiquid( vData, specificHeatLiquid ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setLatentHeatOfFusion
 */
/*!
 * \brief  Sets the material latent heat of fusion
 *
 *         This material property is only used to describe
 *         TdfMaterial::Phase Change type materials. All other material types
 *         ignore this property.
 *
 * \param latentHeatOfFusion  Material latent heat of fusion, in J/kg
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::setLatentHeatOfFusion( float latentHeatOfFusion )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setLatentHeatOfFusion( vData, latentHeatOfFusion ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setIndexOfRefraction
 */
/*!
 * \brief  Sets the material index of refraction as a constant value.
 *
 *  This material property is only used to describe
 *  TdfMaterial::DirectionalTransparent type materials. All other material
 *  types ignore this property.
 *
 * \param index  Material index of refraction. (unitless)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setIndexOfRefraction(int), indexOfRefraction(),
 *     setIsDiffuseIllumination(),
 *     setIlluminationIncidentAngle()
 */
inline TDF::TdfStatus TdfMaterial::setIndexOfRefraction( float index )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setIndexOfRefraction( vData, index ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setIndexOfRefraction
 */
/*!
 * \brief  Sets the material index of refraction.
 *
 *  Sets the material index of refraction as a wavelength-dependent curve.
 *
 *  This material property is only used to describe
 *  TdfMaterial::DirectionalTransparent type materials. All other material
 *  types ignore this property.
 *
 * \param curveID  Id of the SpectralIndexOfRefractionCurve to store.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setIndexOfRefraction(float), indexOfRefraction(),
 *     setIsDiffuseIllumination(),
 *     setIlluminationIncidentAngle()
 */
inline TDF::TdfStatus TdfMaterial::setIndexOfRefraction( int curveID )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setIndexOfRefraction1( vData, curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setIsDiffuseIllumination
 */
/*!
 * \brief  Sets whether the illumination is diffuse or not.
 *
 * The intrinsic material property of transmissivity cannot be measured
 * directly, but it can be inferred from the transmittance of a known thickness
 * of the material, which can be measured. The way the transmissivity is
 * inferred depends on the nature of the illumination of the material during
 * the test. This property indicates that the test measurement was made with
 * diffuse illumination if set to True, or with direct (directional)
 * illumination if set to False.
 *
 * This material property is only used to describe
 * TdfMaterial::DirectionalTransparent type materials. All other material
 * types ignore this property.
 *
 * \param isDiffuse  True if the illumination used is diffuse,
 *                   False if the illumination used is not diffuse.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa isDiffuseIllumination(),
 *     setIndexOfRefraction(),
 *     setIlluminationIncidentAngle()
 */
inline TDF::TdfStatus TdfMaterial::setIsDiffuseIllumination( bool isDiffuse )
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_setIsDiffuseIllumination( vData, TaiBoolToInt( isDiffuse ) ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setIlluminationIncidentAngle
 */
/*!
 * \brief  Sets the illumination incident angle
 *
 * The intrinsic material property of transmissivity cannot be measured
 * directly, but it can be inferred from the transmittance of a known thickness
 * of the material, which can be measured. The way the transmissivity is
 * inferred depends on the nature of the illumination of the material during
 * the test. If the illumination is direct (directional), this property is used
 * to define the incident angle (or zenith angle, relative to the illuminated
 * face normal) of the incident radiation. From this information, the
 * transmittance of a part of arbitrary thickness of the same material can be
 * determined.
 *
 * This material property is only used to describe
 * TdfMaterial::DirectionalTransparent type materials. All other material
 * types ignore this property.
 *
 * \param angle  The illumination incident angle in degrees
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa illuminationIncidentAngle(),
 *     setIndexOfRefraction(),
 *     indexOfRefraction()
 */
inline TDF::TdfStatus TdfMaterial::setIlluminationIncidentAngle( float angle )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setIlluminationIncidentAngle( vData, angle ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setPhysiologicalType
 */
/*!
 * \brief  Sets the physiological type
 *
 *
 * This material property is only used to describe
 * TdfMaterial::LivingTissue type materials. All other material
 * types ignore this property.
 *
 * \param type	  The physiological type to set
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa physiologicalType()
 */
inline TDF::TdfStatus TdfMaterial::setPhysiologicalType( TdfPhysiologicalType type )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setPhysiologicalType( vData, type ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setBasalBloodFlow
 */
/*!
 * \brief  Sets the basal blood flow rate
 *
 *
 * This material property is only used to describe
 * TdfMaterial::LivingTissue type materials. All other material
 * types ignore this property.
 *
 * \param bloodFlow	  The blood flow rate to set, m^3/s-m^3
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa basalBloodFlow()
 */
inline TDF::TdfStatus TdfMaterial::setBasalBloodFlow( float bloodFlow )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setBasalBloodFlow( vData, bloodFlow ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::setBasalMetabolicHeating
 */
/*!
 * \brief  Sets the basal metabolic heating rate
 *
 *
 * This material property is only used to describe
 * TdfMaterial::LivingTissue type materials. All other material
 * types ignore this property.
 *
 * \param heating	  The heating rate to set, W/m^3
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa basalMetabolicHeating()
 */
inline TDF::TdfStatus TdfMaterial::setBasalMetabolicHeating( float heating )
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_setBasalMetabolicHeating( vData, heating ) );
}


// Get functions
/*----------------------------------------------------------------------
 *  TdfMaterial::name
 */
/*!
 * \brief  Retrieves the material name
 *
 * \return  Returns the name of the material
 *
 * \sa  setName()
 */
inline const char* TdfMaterial::name() const
{
  return TdfMaterial_name( vData );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::type
 */
/*!
 * \brief  Retrieves the material type
 *
 * \return  Returns the material type
 *
 * \sa  setType()
 */
inline TdfMaterial::TdfMaterialType TdfMaterial::type() const
{
  return static_cast<TdfMaterial::TdfMaterialType>( TdfMaterial_type( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::conductivityType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         conductivity
 *
 * \return  Returns the conductivity data type
 *
 * \sa  setConductivity(), verticalConductivityType()
 */
inline TDF::TdfDataType TdfMaterial::conductivityType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_conductivityType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::conductivity
 */
/*!
 * \brief  Retrieves the material conductivity
 *
 *  This function retrieves the constant conductivity value.  The user
 *  must check the conductivityType() return value before calling this
 *  function, as an error will occur if the conductivity is actually
 *  stored as a temperature-varying curve.
 *
 * \if CppDoc
 *   \param k  Return value.  The material's conductivity, in W/m-K
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material's conductivity, in W/m-K
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setConductivity(), conductivityType(), conductivityCurve(),
 *      setVerticalConductivity(), verticalConductivityType(),
 *      verticalConductivity(), verticalConductivityCurve()
 */
inline TDF::TdfStatus TdfMaterial::conductivity( float& k ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_conductivity( vData, &k ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::conductivityCurve
 */
/*!
 * \brief  Retrieves the material conductivity
 *
 *  This function retrieves the curve id for the temperature or moisture
 *  varying conductivity curve.
 *  The user must check the conductivityType() return value before
 *  calling this function, as an error will occur if the conductivity is
 *  actually stored as a constant value instead of a curve.
 *
 * \if CppDoc
 *   \param curveID    Return value.  Id of the conductivity curve
 *   \param type       Return value.  The type of curve used for conductivity.
 *                     Valid types are
 *                     - TDF::ConductivityCurve
 *                     - TDF::ConductivityVsMoistureCurve.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [curveID, type]
 *            - curveID: Id of the conductivity curve.
 *            - type:    Type of curve used for conductivity.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setConductivity(), conductivityType(), conductivity(),
 *      setVerticalConductivity(), verticalConductivityType(),
 *      verticalConductivity(), verticalConductivityCurve()
 */
inline TDF::TdfStatus TdfMaterial::conductivityCurve( int& curveID, TdfCurveType& type ) const
{
  int localType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfMaterial_conductivityCurve( vData, &curveID, &localType ) );
  type = static_cast<TdfCurveType>( localType );
  return stat;
}


/*----------------------------------------------------------------------
 *  TdfMaterial::verticalConductivityType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         conductivity
 *
 * \return  Returns the conductivity data type
 *
 * \sa  setVerticalConductivity(), conductivityType()
 */
inline TDF::TdfDataType TdfMaterial::verticalConductivityType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_verticalConductivityType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::verticalConductivity
 */
/*!
 * \brief  Retrieves the conductivity through the thickness
 *
 *  This function retrieves the constant conductivity value for the
 *  conductivity through the thickness of the material.  The user
 *  must check the verticalConductivityType() return value before calling
 *  this function, as an error will occur if the vertical conductivity is
 *  actually stored as a temperature-varying curve.
 *
 *  This property is only used to describe TdfMaterial::Anisotropic type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param k  Return value.  The material's conductivity, in W/m-K
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material's conductivity, in W/m-K
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setVerticalConductivity(), verticalConductivityType(),
 *      verticalConductivityCurve(),
 *      setConductivity(), conductivityType(), conductivityCurve(),
 *      conductivity()
 */
inline TDF::TdfStatus TdfMaterial::verticalConductivity( float& k ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_verticalConductivity( vData, &k ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::verticalConductivityCurve
 */
/*!
 * \brief  Retrieves the conductivity through the thickness
 *
 *  This function retrieves the curve id for the temperature-varying
 *  conductivity curve for the conductivity through the thickness of the
 *  material.  The user
 *  must check the verticalConductivityType() return value before calling
 *  this function, as an error will occur if the vertical conductivity is
 *  actually stored as a constant value.
 *
 * \if CppDoc
 *   \param curveID    Return value.  Id of the conductivity curve
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns Id of the conductivity curve
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  verticalConductivityCurve(int&)
 */
inline TDF::TdfStatus TdfMaterial::verticalConductivityCurve( int& curveID ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_verticalConductivityCurve( vData, &curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::principalLateralConductivityType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         conductivity along the principal direction defined by the part
 *         or the part layer.
 *
 * \return  Returns the conductivity data type
 *
 * \sa  principalLateralConductivity(),
 *      principalLateralConductivityCurve(),
 *      verticalConductivityType(),
 *      conductivityType()
 */
inline TDF::TdfDataType TdfMaterial::principalLateralConductivityType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_principalLateralConductivityType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::principalLateralConductivity
 */
/*!
 * \brief  Retrieves the conductivity along the principal direction defined by
 *         the part or the part layer.
 *
 *  This function retrieves the constant conductivity value for the
 *  conductivity through the thickness of the material.  The user
 *  must check the principalLateralConductivityType() return value before calling
 *  this function, as an error will occur if the principal lateral conductivity is
 *  actually stored as a temperature-varying curve.
 *
 *  This property is only used to describe TdfMaterial::Anisotropic type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param k  Return value.  The material's conductivity, in W/m-K
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material's conductivity, in W/m-K
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  principalLateralConductivityType(),
 *      principalLateralConductivityCurve(),
 *      setPrincipalLateralConductivity(float),
 *      verticalConductivity(),
 *      conductivity()
 */
inline TDF::TdfStatus TdfMaterial::principalLateralConductivity( float& k ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_principalLateralConductivity( vData, &k ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::principalLateralConductivityCurve
 */
/*!
 * \brief  Retrieves the conductivity along the principal direction defined by
 *         the part or the part layer.
 *
 *  This function retrieves the curve id for the temperature-varying
 *  conductivity curve for the conductivity through the thickness of the
 *  material.  The user must check the principalLateralConductivityType()
 *  return value before calling this function, as an error will occur if
 *  the principal lateral conductivity is actually stored as a constant value.
 *
 * \if CppDoc
 *   \param curveID    Return value.  Id of the conductivity curve
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns Id of the conductivity curve
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  principalLateralConductivityType(),
 *      principalLateralConductivity(),
 *      setPrincipalLateralConductivity(int),
 *      verticalConductivity(),
 *      conductivityCurve()
 */
inline TDF::TdfStatus TdfMaterial::principalLateralConductivityCurve( int& curveID ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_principalLateralConductivityCurve( vData, &curveID ) );
}


/*---------------------------------------------------------------------
 *       TdfMaterial::twoDimensionalAnisotropicConductivity()
 */
/*!
 * \brief  Retrieves the twoDimensional flag that signifies if the material
 *         has a single lateral conductivity. True - 2D, False - 3D.
 *
 * \if CppDoc
 *   \param twoD Return value. Value of the twoDimensional flag.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns value of the twoDimensional flag.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::twoDimensionalAnisotropicConductivity( bool& twoD ) const
{
  int localTwoD = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfMaterial_twoDimensionalAnisotropicConductivity( vData, &localTwoD ) );
  twoD = TaiIntToBool( localTwoD );
  return stat;
}


/*----------------------------------------------------------------------
 *  TdfMaterial::densityType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         density
 *
 * \return  Returns the density data type
 *
 * \sa  setDensity()
 */
inline TDF::TdfDataType TdfMaterial::densityType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_densityType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::density
 */
/*!
 * \brief  Retrieves the material density
 *
 *  This function retrieves the constant density value.  The user must
 *  check the densityType() return value before calling this function,
 *  as an error will occur if the density is actually stored as a
 *  temperature-varying curve.
 *
 * \if CppDoc
 *   \param rho  Return value.  The material's density, in kg/m^3
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material's density, in kg/m^3.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setDensity(), densityType(), densityCurve()
 */
inline TDF::TdfStatus TdfMaterial::density( float& rho ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_density( vData, &rho ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::densityCurve
 */
/*!
 * \brief  Retrieves the material density
 *
 *  This function retrieves the Id of the temperature or moisture varying
 *  density curve.
 *  The user must check the densityType() return value before calling this
 *  function, as an error will occur if the density is actually stored as a
 *  constant value.
 *
 * \if CppDoc
 *   \param curveID  Return value.  The material's density curve Id.
 *   \param type     Return value.  The type of curve used for density.
 *                   Valid types are
 *                   - TDF::DensityCurve
 *                   - TDF::DensityVsMoistureCurve.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [curveID, type]
 *            - curveID: The material's density curve Id.
 *            - type:    The type of curve used for density.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setDensity(), densityType(), density()
 */
inline TDF::TdfStatus TdfMaterial::densityCurve( int& curveID, TdfCurveType& type ) const
{
  int localType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfMaterial_densityCurve( vData, &curveID, &localType ) );
  type = static_cast<TDF::TdfCurveType>( localType );
  return stat;
}


/*----------------------------------------------------------------------
 *  TdfMaterial::specificHeatType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         specific heat
 *
 * \return  Returns the specific heat data type
 *
 * \sa  setSpecificHeat()
 */
inline TDF::TdfDataType TdfMaterial::specificHeatType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_specificHeatType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::specificHeat
 */
/*!
 * \brief  Retrieves the material specific heat
 *
 *  This function retrieves the constant specific heat value.  The user
 *  must check the specificHeatType() return value before calling this
 *  function, as an error will occur if the specific heat is actually
 *  stored as a temperature-varying curve.
 *
 * \if CppDoc
 *   \param Cp  Return value.  The material's specific heat, in J/kg-K
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material's specific heat, in J/kg-K
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSpecificHeat(), specificHeatType(), specificHeatCurve()
 */
inline TDF::TdfStatus TdfMaterial::specificHeat( float& Cp ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_specificHeat( vData, &Cp ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::specificHeatCurve
 */
/*!
 * \brief  Retrieves the material specific heat
 *
 *  This function retrieves the curve id of the temperature or moisture
 *  varying specific heat curve.
 *  The user must check the specificHeatType() return value before
 *  calling this function, as an error will occur if the specific heat
 *  is actually stored as a constant value.
 *
 * \if CppDoc
 *   \param curveID  Return value.  Id of the specific heat curve.
 *   \param type     Return value.  The type of curve used for specific
 *                   heat.  Valid types are
 *                   - TDF::SpecificHeatCurve
 *                   - TDF::SpecificHeatVsMoistureCurve.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns list [curveID, type]
 *            -curveID:  Id of the specific heat curve.
 *            -type:     The type of curve used for specific heat.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSpecificHeat(), specificHeatType(), specificHeat()
 */
inline TDF::TdfStatus TdfMaterial::specificHeatCurve( int& curveID, TdfCurveType& type ) const
{
  int localType = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfMaterial_specificHeatCurve( vData, &curveID, &localType ) );
  type = static_cast<TdfCurveType>( localType );
  return stat;
}


/*----------------------------------------------------------------------
 *  TdfMaterial::viscosityType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         viscosity
 *
 * \return  Returns the viscosity data type
 *
 * \sa  setViscosity()
 */
inline TDF::TdfDataType TdfMaterial::viscosityType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_viscosityType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::viscosity
 */
/*!
 * \brief  Retrieves the material viscosity
 *
 *  This function retrieves the constant viscosity value.
 *  The user must check the viscosityType() return value before
 *  calling this function, as an error will occur if the viscosity
 *  is actually stored as a temperature-varying curve.
 *
 *  This property is only used to describe TdfMaterial::Fluid type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param visc  Return value.  Viscosity of the material, in kg/m-s
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the viscosity of the material, in kg/m-s
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setViscosity(), viscosityType(), viscosityCurve()
 */
inline TDF::TdfStatus TdfMaterial::viscosity( float& visc ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_viscosity( vData, &visc ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::viscosityCurve
 */
/*!
 * \brief  Retrieves the material viscosity
 *
 *  This function retrieves the temperature-varying viscosity curve.
 *  The user must check the viscosityType() return value before
 *  calling this function, as an error will occur if the viscosity
 *  is actually stored as a constant value.
 *
 *  This property is only used to describe TdfMaterial::Fluid type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param curveID  Return value.  Id of the viscosity curve.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the Id of the viscosity curve.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setViscosity(), viscosityType(), viscosity()
 */
inline TDF::TdfStatus TdfMaterial::viscosityCurve( int& curveID ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_viscosityCurve( vData, &curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::prandtlType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         Prandtl number
 *
 * \return  Returns the Prandtl number data type
 *
 * \sa  setPrandtl()
 */
inline TDF::TdfDataType TdfMaterial::prandtlType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_prandtlType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::prandtl
 */
/*!
 * \brief  Retrieves the material's Prandtl number
 *
 *  This function retrieves the constant Prandtl number value.
 *  The user must check the prandtlType() return value before
 *  calling this function, as an error will occur if the Prandtl number
 *  is actually stored as a temperature-varying curve.
 *
 *  This property is only used to describe TdfMaterial::Fluid type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param Pr  Return value.  Prandtl number, unitless
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the Prandtl number, unitless
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setPrandtl(), prandtlType(), prandtlCurve()
 */
inline TDF::TdfStatus TdfMaterial::prandtl( float& Pr ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_prandtl( vData, &Pr ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::prandtlCurve
 */
/*!
 * \brief  Retrieves the material's Prandtl number
 *
 *  This function retrieves the temperature-varying Prandtl number curve.
 *  The user must check the prandtlType() return value before
 *  calling this function, as an error will occur if the Prandtl number
 *  is actually stored as a constant value.
 *
 *  This property is only used to describe TdfMaterial::Fluid type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param curveID  Return value.  Id of the Prandtl number curve.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the Id of the Prandtl number curve.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setPrandtl(), prandtlType(), prandtl()
 */
inline TDF::TdfStatus TdfMaterial::prandtlCurve( int& curveID ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_prandtlCurve( vData, &curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::coefficientOfVolumetricExpandType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         coefficient of volumetric expansion
 *
 * \return  Returns the coefficient of volumetric expansion data type
 *
 * \sa  setCoefficientOfVolumetricExpand()
 */
inline TDF::TdfDataType TdfMaterial::coefficientOfVolumetricExpandType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_coefficientOfVolumetricExpandType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::coefficientOfVolumetricExpand
 */
/*!
 * \brief  Retrieves the material's coefficient of volumetric expansion
 *
 *  This function retrieves the constant &szlig; coefficient.
 *  The user must check the coefficientOfVolumetricExpandType() return
 *  value before calling this function, as an error will occur if the
 *  Coefficient Of Volumetric Expansion is actually stored as a
 *  temperature-varying curve.
 *
 *  This property is only used to describe TdfMaterial::Fluid type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param beta  Return value.  Coefficient of Volumetric Expansion,
 *                in K^-1
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the Coefficient of Volumetric Expansion, in K^-1
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setCoefficientOfVolumetricExpand(),
 *      coefficientOfVolumetricExpandType(),
 *      coefficientOfVolumetricExpandCurve()
 */
inline TDF::TdfStatus TdfMaterial::coefficientOfVolumetricExpand( float& beta ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_coefficientOfVolumetricExpand( vData, &beta ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::coefficientOfVolumetricExpandCurve
 */
/*!
 * \brief  Retrieves the material's coefficient of volumetric expansion
 *
 *  This function retrieves the temperature-varying &szlig; coefficient.
 *  The user must check the coefficientOfVolumetricExpandType() return
 *  value before calling this function, as an error will occur if the
 *  Coefficient Of Volumetric Expansion is actually stored as a constant
 *  value.
 *
 *  This property is only used to describe TdfMaterial::Fluid type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param curveID  Return value.  Id of the Coefficient of Volumetric
 *                   Expansion curve
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the Coefficient of Volumetric Expansion curve Id.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setCoefficientOfVolumetricExpand(),
 *      coefficientOfVolumetricExpandType(),
 *      coefficientOfVolumetricExpand()
 */
inline TDF::TdfStatus TdfMaterial::coefficientOfVolumetricExpandCurve( int& curveID ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_coefficientOfVolumetricExpandCurve( vData, &curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::transmittanceType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         transmittance
 *
 * \return  Returns the transmittance data type
 *
 * \sa  setTransmittance()
 */
inline TDF::TdfDataType TdfMaterial::transmittanceType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_transmittanceType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::transmittance
 */
/*!
 * \brief  Retrieves the material's transmittance
 *
 *  This function retrieves the constant transmittance. The user must check
 *  the transmittanceType() return value before calling this function, as an
 *  error will occur if the transmittance is actually stored as a wavelength
 *  varying value.
 *
 *  This property is only used to describe TdfMaterial::Transparent and
 *  TdfMaterial::DirectionalTransparent type materials.  It is ignored by
 *  all other material types.
 *
 * \if CppDoc
 *   \param trans  Return value.  The material's transmittance [0.0 ... 1.0]
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material's transmittance [0.0 ... 1.0]
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTransmittance(), transmittanceCurve(), reflectance(), thickness()
 */
inline TDF::TdfStatus TdfMaterial::transmittance( float& trans ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_transmittance( vData, &trans ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::transmittanceCurve
 */
/*!
 * \brief  Retrieves the material's transmittance
 *
 *  This function retrieves the wavelength-varying transmittance. The user
 *  must check the transmittanceType() return value before calling this
 *  function, as an error will occur if the transmittance is actually
 *  stored as a constant value.
 *
 *  This property is only used to describe TdfMaterial::Transparent and
 *  TdfMaterial::DirectionalTransparent type materials.  It is ignored by
 *  all other material types.
 *
 * \if CppDoc
 *   \param curveID  Return value.  Id of the spectral transmittance curve
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the Id of the spectral transmittance curve
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  transmittance(), setTransmittance(), reflectance(), thickness()
 */
inline TDF::TdfStatus TdfMaterial::transmittanceCurve( int& curveID ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_transmittanceCurve( vData, &curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::reflectanceType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         reflectance
 *
 * \return  Returns the reflectance data type
 *
 * \sa  setReflectance()
 */
inline TDF::TdfDataType TdfMaterial::reflectanceType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_reflectanceType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::reflectance
 */
/*!
 * \brief  Retrieves the material's reflectance
 *
 *  This function retrieves the constant reflectance. The user must check
 *  the reflectanceType() return value before calling this function, as an
 *  error will occur if the reflectance is actually stored as a wavelength
 *  varying value.
 *
 *  This property is only used to describe TdfMaterial::Transparent type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param refl  Return value.  The material's reflectance [0.0 ... 1.0]
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material's reflectance [0.0 ... 1.0]
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setReflectance(), reflectanceCurve(), transmittance(), thickness()
 */
inline TDF::TdfStatus TdfMaterial::reflectance( float& refl ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_reflectance( vData, &refl ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::reflectanceCurve
 */
/*!
 * \brief  Retrieves the material's reflectance
 *
 *  This function retrieves the wavelength-varying reflectance. The user
 *  must check the reflectanceType() return value before calling this
 *  function, as an error will occur if the reflectance is actually
 *  stored as a constant value.
 *
 *  This property is only used to describe TdfMaterial::Transparent type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param curveID  Return value.  Id of the spectral reflectance curve
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the Id of the spectral reflectance curve
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  reflectance(), setReflectance(), transmittance(), thickness()
 */
inline TDF::TdfStatus TdfMaterial::reflectanceCurve( int& curveID ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_reflectanceCurve( vData, &curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::thickness
 */
/*!
 * \brief  Retrieves the material's thickness
 *
 *  This property is only used to describe TdfMaterial::Transparent
 *  and TdfMaterial::DirectionalTransparent type materials.  It is
 *  ignored by all other material types.
 *
 * \if CppDoc
 *   \param thick  Return value.  Material thickness, in meters
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material thickness, in meters
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setThickness(), transmittance(), reflectance()
 */
inline TDF::TdfStatus TdfMaterial::thickness( float& thick ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_thickness( vData, &thick ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::clappAndHornbergerBParameter
 */
/*!
 * \brief  Retrieves the material's Clapp and Hornberger B Parameter
 *
 *  This property is only used to describe TdfMaterial::Soil type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param clappB  Return value.  Clapp and Hornberger B param, in meters
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the Clapp and Hornberger B param, in meters
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setClappAndHornbergerBParameter()
 */
inline TDF::TdfStatus TdfMaterial::clappAndHornbergerBParameter( float& clappB ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_clappAndHornbergerBParameter( vData, &clappB ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::saturatedHydraulicConductivity
 */
/*!
 * \brief  Retrieves the material's saturated hydraulic conducivity
 *
 *  This property is only used to describe TdfMaterial::Soil type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param hydraulicK  Return value.  Saturated hydraulic conductivity, in m/s
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the saturated hydraulic conductivity, in m/s
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSaturatedHydraulicConductivity()
 */
inline TDF::TdfStatus TdfMaterial::saturatedHydraulicConductivity( float& hydraulicK ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_saturatedHydraulicConductivity( vData, &hydraulicK ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::saturatedMatricPotential
 */
/*!
 * \brief  Retrieves the material's saturated matric potential
 *
 *  This property is only used to describe TdfMaterial::Soil type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param matricPot  Return value.  Material saturated matric potential, in meters
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material saturated matric potential, in meters
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setSaturatedMatricPotential()
 */
inline TDF::TdfStatus TdfMaterial::saturatedMatricPotential( float& matricPot ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_saturatedMatricPotential( vData, &matricPot ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::porosity
 */
/*!
 * \brief  Retrieves the material's porosity
 *
 *  This property is only used to describe TdfMaterial::Soil type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param porosity  Return value.  Porosity, as a ratio (unitless)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the material's porosity as a ratio (unitless)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setPorosity(),
 */
inline TDF::TdfStatus TdfMaterial::porosity( float& porosity ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_porosity( vData, &porosity ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::liquidusTemperature
 */
/*!
 * \brief  Retrieves the material's liquidus temperature
 *
 *  This property is only used to describe TdfMaterial::PhaseChange type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param liquidusTemperature  Return value.  Liquidus Temperature, as a temperature (K)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the liquidus temperature (K)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::liquidusTemperature( float& liquidusTemperature ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_liquidusTemperature( vData, &liquidusTemperature ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::solidusTemperature
 */
/*!
 * \brief  Retrieves the material's solidus temperature
 *
 *  This property is only used to describe TdfMaterial::PhaseChange type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param solidusTemperature  Return value.  Solidus Temperature, as a temperature (K)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the solidus temperature, (K)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::solidusTemperature( float& solidusTemperature ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_solidusTemperature( vData, &solidusTemperature ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::specificHeatSolid
 */
/*!
 * \brief  Retrieves the material's specific heat as a solid
 *
 *  This property is only used to describe TdfMaterial::PhaseChange type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param specificHeatSolid  Return value.  Solid face specific heat, in J/kg-K
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the solid phase specific heat, in J/kg-K
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::specificHeatSolid( float& specificHeatSolid ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_specificHeatSolid( vData, &specificHeatSolid ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::specificHeatLiquid
 */
/*!
 * \brief  Retrieves the material's specific heat as a liquid
 *
 *  This property is only used to describe TdfMaterial::PhaseChange type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param specificHeatLiquid  Return value.  Liquid phase specific heat, in J/kg-K
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the liquid phase specific heat, in J/kg-K
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::specificHeatLiquid( float& specificHeatLiquid ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_specificHeatLiquid( vData, &specificHeatLiquid ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::latentHeatOfFusion
 */
/*!
 * \brief  Retrieves the material's latent heat of fusion
 *
 *  This property is only used to describe TdfMaterial::PhaseChange type
 *  materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param latentHeatOfFusion  Return value.  Latent heat of fusion, in J/kg
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the latent heat of fusion, in J/kg
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 */
inline TDF::TdfStatus TdfMaterial::latentHeatOfFusion( float& latentHeatOfFusion ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfMaterial_latentHeatOfFusion( vData, &latentHeatOfFusion ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::evaporativeResistance
 */
/*!
 * \brief  Retrieves the material evaporative resistance.
 *
 *         This material property is only used to describe
 *         TdfMaterial::Clothing type materials. All other material types
 *         ignore this property.
 *
 * \if CppDoc
 *   \param evapRes  Return value. The evaporative resistance,
 *                   in m<sup>2</sup>kPa/W.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the evaporative resistance, in m^2-kPa/W.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setEvaporativeResistance()
 */
inline TDF::TdfStatus TdfMaterial::evaporativeResistance( float& evapRes ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_evaporativeResistance( vData, &evapRes ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::areaFactor
 */
/*!
 * \brief  Retrieves the material surface factor.
 *
 * This function retrieves the material area factor. This value is multiplied
 * by the surface node area of the part to which the material is applied to
 * increase the overall surface area.
 *
 * This material property is only used to describe TdfMaterial::Clothing type
 * materials. All other material types ignore this property.
 *
 * \if CppDoc
 *   \param areaFactor  Return value. The area factor, unitless.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the area factor, unitless.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setAreaFactor()
 */
inline TDF::TdfStatus TdfMaterial::areaFactor( float& areaFactor ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_areaFactor( vData, &areaFactor ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::thermalResistance
 */
/*!
 * \brief  Retrieves the material thermal resistance.
 *
 *         This material property is only used to describe
 *         TdfMaterial::Clothing type materials. All other material types
 *         ignore this property.
 *
 * \if CppDoc
 *   \param thermRes  Return value. The thermal resistance,
 *                    in  m<sup>2</sup>K/W.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns thermal resistance, in m^2-K/W.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setThermalResistance()
 */
inline TDF::TdfStatus TdfMaterial::thermalResistance( float& thermRes ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_thermalResistance( vData, &thermRes ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::indexOfRefractionType
 */
/*!
 * \brief  Retrieves the data type of the data used to specify the material
 *         index of refraction
 *
 * \return  Returns the index of refraction data type
 *
 * \sa  setIndexOfRefraction()
 */
inline TDF::TdfDataType TdfMaterial::indexOfRefractionType() const
{
  return static_cast<TDF::TdfDataType>( TdfMaterial_indexOfRefractionType( vData ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::indexOfRefraction
 */
/*!
 * \brief  Retrieves the material index of refraction.
 *
 * This material property is only used to describe
 * TdfMaterial::DirectionalTransparent type materials. All other material
 * types ignore this property.
 *
 * \if CppDoc
 *   \param index  Return value. The index of refraction. (unitless)
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the index of refraction. (unitless)
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setIndexOfRefraction(), isDiffuseIllumination(), illuminationIncidentAngle()
 */
inline TDF::TdfStatus TdfMaterial::indexOfRefraction( float& index ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_indexOfRefraction( vData, &index ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::indexOfRefractionCurve
 */
/*!
 * \brief  Retrieves the material's index of refraction
 *
 *  This function retrieves the wavelength-varying index of refraction.
 *  The user must check the indexOfRefractionType() return value before
 *  calling this function, as an error will occur if the index of refraction
 *  is actually stored as a constant value.
 *
 *  This property is only used to describe TdfMaterial::DirectionalTransparent
 *  type materials.  It is ignored by all other material types.
 *
 * \if CppDoc
 *   \param curveID  Return value.  Id of the spectral index of refraction curve
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the Id of the spectral index of refraction curve
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  indexOfRefraction(), setIndexOfRefraction()
 */
inline TDF::TdfStatus TdfMaterial::indexOfRefractionCurve( int& curveID ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_indexOfRefractionCurve( vData, &curveID ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::isDiffuseIllumination
 */
/*!
 * \brief  Retrieves whether the illumination is diffuse or not.
 *
 * This material property is only used to describe
 * TdfMaterial::DirectionalTransparent type materials. All other material
 * types ignore this property.
 *
 * \if CppDoc
 *   \param isDiffuse  Return value.
                       True if the illumination used is diffuse,
 *                     False if the illumination is not diffuse.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \Returns flag indicating whether the illumination is diffuse.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setIsDiffuseIllumination(), indexOfRefraction(), illuminationIncidentAngle()
 */
inline TDF::TdfStatus TdfMaterial::isDiffuseIllumination( bool& isDiffuse ) const
{
  int localIsDiffuse = 0;
  TDF::TdfStatus stat = static_cast<TDF::TdfStatus>(
    TdfMaterial_isDiffuseIllumination( vData, &localIsDiffuse ) );
  isDiffuse = TaiIntToBool( localIsDiffuse );
  return stat;
}


/*----------------------------------------------------------------------
 *  TdfMaterial::illuminationIncidentAngle
 */
/*!
 * \brief  Retrieves the illumination incident angle.
 *
 * This material property is only used to describe
 * TdfMaterial::DirectionalTransparent type materials. All other material
 * types ignore this property.
 *
 * \if CppDoc
 *   \param angle  Return value. The illumination incident angle, degrees
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the illumination incident angle, degrees
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setIlluminationIncidentAngle(), indexOfRefraction(), setIndexOfRefraction()
 */
inline TDF::TdfStatus TdfMaterial::illuminationIncidentAngle( float& angle ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_illuminationIncidentAngle( vData, &angle ) );
}


/*----------------------------------------------------------------------
 *  TdfMaterial::physiologicalType
 */
/*!
 * \brief  Retrieves the physiological type.
 *
 * This material property is only used to describe
 * TdfMaterial::LivingTissue type materials. All other material
 * types ignore this property.
 *
 *
 * \return  Returns physiological type as a TDFMaterial::TdfPhysiologicalType
 *
 * \sa setPhysiologicalType()
 */
inline TdfMaterial::TdfPhysiologicalType TdfMaterial::physiologicalType() const
{
  return static_cast<TdfMaterial::TdfPhysiologicalType>(
    TdfMaterial_getPhysiologicalType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfMaterial::basalBloodFlow
 */
/*!
 * \brief  Retrieves the basal blood flow rate
 *
 * This material property is only used to describe
 * TdfMaterial::LivingTissue type materials. All other material
 * types ignore this property.
 *
 * \if CppDoc
 *   \param bloodFlow  Return value. The basal blood flow rate, m^3/s-m^3
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the basal blood flow rate, m^3/s-m^3
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setBasalBloodFlow()
 */
inline TDF::TdfStatus TdfMaterial::basalBloodFlow( float& bloodFlow ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_getBasalBloodFlow( vData, &bloodFlow ) );
}

/*----------------------------------------------------------------------
 *  TdfMaterial::basalMetabolicHeating
 */
/*!
 * \brief  Retrieves the basal metabolic heating rate
 *
 * This material property is only used to describe
 * TdfMaterial::LivingTissue type materials. All other material
 * types ignore this property.
 *
 * \if CppDoc
 *   \param heating  Return value. The rate of basal metabolic heating, W/m^3
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the basal metabolic heating, W/m^3
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setBasalMetabolicHeating()
 */
inline TDF::TdfStatus TdfMaterial::basalMetabolicHeating( float& heating ) const
{
  return static_cast<TDF::TdfStatus>( TdfMaterial_getBasalMetabolicHeating( vData, &heating ) );
}


inline void TdfMaterial::setInternalData( const Material& matl )
{
  TdfMaterial_setInternalData( vData, &matl );
}


inline const Material& TdfMaterial::internalData() const
{
  return *TdfMaterial_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_MATERIAL_H */
/** @} */  // end of reference group
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

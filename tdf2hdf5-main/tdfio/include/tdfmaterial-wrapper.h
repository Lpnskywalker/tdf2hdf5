/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_MATERIAL_WRAPPER
#  define TAI_TDF_MATERIAL_WRAPPER

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"

/*--------------------------------------------------------------------
  public #defines,
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/

extern "C"
{
  class TdfMaterialInternal;
  class Material;

  TAI_EXPORT TdfMaterialInternal* TdfMaterial_Constructor();
  TAI_EXPORT TdfMaterialInternal* TdfMaterial_CopyConstructor( const TdfMaterialInternal* );
  TAI_EXPORT void TdfMaterial_Destructor( TdfMaterialInternal* );
  TAI_EXPORT void TdfMaterial_OperatorAssignment( TdfMaterialInternal*,
                                                  const TdfMaterialInternal* );


  // Set functions
  TAI_EXPORT int TdfMaterial_setName( TdfMaterialInternal*, const char* );
  TAI_EXPORT int TdfMaterial_setType( TdfMaterialInternal*, int );

  TAI_EXPORT int TdfMaterial_setConductivity( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setConductivity1( TdfMaterialInternal*, int, int );

  TAI_EXPORT int TdfMaterial_setVerticalConductivity( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setVerticalConductivity1( TdfMaterialInternal*, int );

  TAI_EXPORT int TdfMaterial_setPrincipalLateralConductivity( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setPrincipalLateralConductivity1( TdfMaterialInternal*, int );

  TAI_EXPORT int TdfMaterial_setTwoDimensionalAnisotropicConductivity( TdfMaterialInternal*, int );

  TAI_EXPORT int TdfMaterial_setDensity( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setDensity1( TdfMaterialInternal*, int, int );

  TAI_EXPORT int TdfMaterial_setSpecificHeat( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setSpecificHeat1( TdfMaterialInternal*, int, int );

  TAI_EXPORT int TdfMaterial_setViscosity( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setViscosity1( TdfMaterialInternal*, int );

  TAI_EXPORT int TdfMaterial_setPrandtl( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setPrandtl1( TdfMaterialInternal*, int );

  TAI_EXPORT int TdfMaterial_setCoefficientOfVolumetricExpand( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setCoefficientOfVolumetricExpand1( TdfMaterialInternal*, int );

  TAI_EXPORT int TdfMaterial_setTransmittance( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setTransmittance1( TdfMaterialInternal*, int );

  TAI_EXPORT int TdfMaterial_setReflectance( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setReflectance1( TdfMaterialInternal*, int );

  TAI_EXPORT int TdfMaterial_setThickness( TdfMaterialInternal*, float );

  TAI_EXPORT int TdfMaterial_setEvaporativeResistance( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setAreaFactor( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setThermalResistance( TdfMaterialInternal*, float );

  TAI_EXPORT int TdfMaterial_setClappAndHornbergerBParameter( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setSaturatedHydraulicConductivity( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setSaturatedMatricPotential( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setPorosity( TdfMaterialInternal*, float );

  TAI_EXPORT int TdfMaterial_setLiquidusTemperature( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setSolidusTemperature( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setSpecificHeatSolid( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setSpecificHeatLiquid( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setLatentHeatOfFusion( TdfMaterialInternal*, float );

  TAI_EXPORT int TdfMaterial_setIndexOfRefraction( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setIndexOfRefraction1( TdfMaterialInternal*, int );

  TAI_EXPORT int TdfMaterial_setIsDiffuseIllumination( TdfMaterialInternal*, int );
  TAI_EXPORT int TdfMaterial_setIlluminationIncidentAngle( TdfMaterialInternal*, float );

  TAI_EXPORT int TdfMaterial_setPhysiologicalType( TdfMaterialInternal*, int );
  TAI_EXPORT int TdfMaterial_setBasalBloodFlow( TdfMaterialInternal*, float );
  TAI_EXPORT int TdfMaterial_setBasalMetabolicHeating( TdfMaterialInternal*, float );

  // Get functions
  TAI_EXPORT const char* TdfMaterial_name( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_type( const TdfMaterialInternal* );

  TAI_EXPORT int TdfMaterial_conductivityType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_conductivity( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_conductivityCurve( const TdfMaterialInternal*, int*, int* );

  TAI_EXPORT int TdfMaterial_verticalConductivityType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_verticalConductivity( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_verticalConductivityCurve( const TdfMaterialInternal*, int* );

  TAI_EXPORT int TdfMaterial_principalLateralConductivityType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_principalLateralConductivity( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_principalLateralConductivityCurve( const TdfMaterialInternal*, int* );

  TAI_EXPORT int TdfMaterial_twoDimensionalAnisotropicConductivity( const TdfMaterialInternal*,
                                                                    int* );

  TAI_EXPORT int TdfMaterial_densityType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_density( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_densityCurve( const TdfMaterialInternal*, int*, int* );

  TAI_EXPORT int TdfMaterial_specificHeatType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_specificHeat( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_specificHeatCurve( const TdfMaterialInternal*, int*, int* );

  TAI_EXPORT int TdfMaterial_viscosityType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_viscosity( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_viscosityCurve( const TdfMaterialInternal*, int* );

  TAI_EXPORT int TdfMaterial_prandtlType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_prandtl( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_prandtlCurve( const TdfMaterialInternal*, int* );

  TAI_EXPORT int TdfMaterial_coefficientOfVolumetricExpandType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_coefficientOfVolumetricExpand( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_coefficientOfVolumetricExpandCurve( const TdfMaterialInternal*, int* );

  TAI_EXPORT int TdfMaterial_transmittanceType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_transmittance( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_transmittanceCurve( const TdfMaterialInternal*, int* );

  TAI_EXPORT int TdfMaterial_reflectanceType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_reflectance( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_reflectanceCurve( const TdfMaterialInternal*, int* );

  TAI_EXPORT int TdfMaterial_thickness( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_clappAndHornbergerBParameter( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_saturatedHydraulicConductivity( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_saturatedMatricPotential( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_porosity( const TdfMaterialInternal*, float* );

  TAI_EXPORT int TdfMaterial_liquidusTemperature( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_solidusTemperature( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_specificHeatSolid( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_specificHeatLiquid( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_latentHeatOfFusion( const TdfMaterialInternal*, float* );

  TAI_EXPORT int TdfMaterial_evaporativeResistance( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_areaFactor( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_thermalResistance( const TdfMaterialInternal*, float* );

  TAI_EXPORT int TdfMaterial_indexOfRefractionType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_indexOfRefraction( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_indexOfRefractionCurve( const TdfMaterialInternal*, int* );

  TAI_EXPORT int TdfMaterial_isDiffuseIllumination( const TdfMaterialInternal*, int* );
  TAI_EXPORT int TdfMaterial_illuminationIncidentAngle( const TdfMaterialInternal*, float* );

  TAI_EXPORT int TdfMaterial_getPhysiologicalType( const TdfMaterialInternal* );
  TAI_EXPORT int TdfMaterial_getBasalBloodFlow( const TdfMaterialInternal*, float* );
  TAI_EXPORT int TdfMaterial_getBasalMetabolicHeating( const TdfMaterialInternal*, float* );


  TAI_EXPORT void TdfMaterial_setInternalData( TdfMaterialInternal*, const Material* );
  TAI_EXPORT const Material* TdfMaterial_internalData( const TdfMaterialInternal* );
}


/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif /* end #ifndef TAI_TDF_MATERIAL_WRAPPER */
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

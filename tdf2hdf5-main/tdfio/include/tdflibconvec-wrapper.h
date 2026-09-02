/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_LIB_CONVEC_WRAPPER
#  define TAI_TDF_LIB_CONVEC_WRAPPER

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
extern "C"
{
  class LibConvecParam;
  class TdfPropertyInternal;
  class TdfLibraryConvectionInternal;


  TAI_EXPORT TdfLibraryConvectionInternal* TdfLibraryConvection_Constructor();
  TAI_EXPORT TdfLibraryConvectionInternal* TdfLibraryConvection_CopyConstructor(
    const TdfLibraryConvectionInternal* );
  TAI_EXPORT void TdfLibraryConvection_Destructor( TdfLibraryConvectionInternal* );
  TAI_EXPORT void TdfLibraryConvection_OperatorAssignment( TdfLibraryConvectionInternal*,
                                                           const TdfLibraryConvectionInternal* );

  TAI_EXPORT int TdfLibraryConvection_setConvectionType( TdfLibraryConvectionInternal*, int );
  TAI_EXPORT int TdfLibraryConvection_convectionType( const TdfLibraryConvectionInternal*, int* );

  TAI_EXPORT int TdfLibraryConvection_setPluginConvectionRoutine( TdfLibraryConvectionInternal*,
                                                                  int );
  TAI_EXPORT int TdfLibraryConvection_pluginConvectionRoutine( const TdfLibraryConvectionInternal*,
                                                               int* );

  TAI_EXPORT int TdfLibraryConvection_setFlowSpeed( TdfLibraryConvectionInternal*,
                                                    int,
                                                    const TdfPropertyInternal* );
  TAI_EXPORT int TdfLibraryConvection_flowType( const TdfLibraryConvectionInternal*, int* );
  TAI_EXPORT int TdfLibraryConvection_flowSpeed( const TdfLibraryConvectionInternal*,
                                                 TdfPropertyInternal* );

  TAI_EXPORT int TdfLibraryConvection_setFluidMaterial( TdfLibraryConvectionInternal*, int, int );
  TAI_EXPORT int TdfLibraryConvection_fluidMaterial( const TdfLibraryConvectionInternal*,
                                                     int*,
                                                     int* );

  TAI_EXPORT int TdfLibraryConvection_setDuctType( TdfLibraryConvectionInternal*, int );
  TAI_EXPORT int TdfLibraryConvection_ductType( const TdfLibraryConvectionInternal*, int* );

  TAI_EXPORT int TdfLibraryConvection_setFlowXSectionArea( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_flowXSectionArea( const TdfLibraryConvectionInternal*,
                                                        float* );

  TAI_EXPORT int TdfLibraryConvection_setDiameter( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_diameter( const TdfLibraryConvectionInternal*, float* );

  TAI_EXPORT int TdfLibraryConvection_setForcedLength( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_forcedLength( const TdfLibraryConvectionInternal*, float* );

  TAI_EXPORT int TdfLibraryConvection_setLength( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_length( const TdfLibraryConvectionInternal*, float* );

  TAI_EXPORT int TdfLibraryConvection_setWidth( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_width( const TdfLibraryConvectionInternal*, float* );

  TAI_EXPORT int TdfLibraryConvection_setHeight( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_height( const TdfLibraryConvectionInternal*, float* );

  TAI_EXPORT int TdfLibraryConvection_setHydraulicDiameter( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_hydraulicDiameter( const TdfLibraryConvectionInternal*,
                                                         float* );

  TAI_EXPORT int TdfLibraryConvection_setConstant1( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_constant1( const TdfLibraryConvectionInternal*, float* );

  TAI_EXPORT int TdfLibraryConvection_setConstant2( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_constant2( const TdfLibraryConvectionInternal*, float* );

  TAI_EXPORT int TdfLibraryConvection_setMultiplier( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_multiplier( const TdfLibraryConvectionInternal*, float* );

  TAI_EXPORT int TdfLibraryConvection_setAeroSurfaceType( TdfLibraryConvectionInternal*, int );
  TAI_EXPORT int TdfLibraryConvection_aeroSurfaceType( const TdfLibraryConvectionInternal*, int* );

  TAI_EXPORT int TdfLibraryConvection_setAeroNoseType( TdfLibraryConvectionInternal*, int );
  TAI_EXPORT int TdfLibraryConvection_aeroNoseType( const TdfLibraryConvectionInternal*, int* );

  TAI_EXPORT int TdfLibraryConvection_setConeHalfAngle( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_coneHalfAngle( const TdfLibraryConvectionInternal*, float* );

  TAI_EXPORT int TdfLibraryConvection_setLeadingEdgeDiameter( TdfLibraryConvectionInternal*,
                                                              float );
  TAI_EXPORT int TdfLibraryConvection_leadingEdgeDiameter( const TdfLibraryConvectionInternal*,
                                                           float* );

  TAI_EXPORT int TdfLibraryConvection_setStagnationElement( TdfLibraryConvectionInternal*, int );
  TAI_EXPORT int TdfLibraryConvection_stagnationElement( const TdfLibraryConvectionInternal*,
                                                         int* );

  TAI_EXPORT int TdfLibraryConvection_setLeadingEdgeStartElement( TdfLibraryConvectionInternal*,
                                                                  int );
  TAI_EXPORT int TdfLibraryConvection_leadingEdgeStartElement( const TdfLibraryConvectionInternal*,
                                                               int* );

  TAI_EXPORT int TdfLibraryConvection_setLeadingEdgeEndElement( TdfLibraryConvectionInternal*,
                                                                int );
  TAI_EXPORT int TdfLibraryConvection_leadingEdgeEndElement( const TdfLibraryConvectionInternal*,
                                                             int* );

  TAI_EXPORT int TdfLibraryConvection_setAltitude( TdfLibraryConvectionInternal*, float );
  TAI_EXPORT int TdfLibraryConvection_altitude( const TdfLibraryConvectionInternal*, float* );


  TAI_EXPORT void TdfLibraryConvection_setInternalData( TdfLibraryConvectionInternal*,
                                                        const LibConvecParam* );
  TAI_EXPORT LibConvecParam* TdfLibraryConvection_internalData( TdfLibraryConvectionInternal* );
}

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif
/*--------------------------------------------------------------------
  End of file
  --------------------------------------------------------------------*/

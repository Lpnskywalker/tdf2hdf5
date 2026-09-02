/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ELEMENT_WRAPPER_H
#  define TAI_TDF_ELEMENT_WRAPPER_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public #defines,
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  forward references
  --------------------------------------------------------------------*/
extern "C"
{

  class TdfElementInternal;
  struct ElemStruct;
  struct SNEData;
  class ElementBC;
  class ElementOverrideFloatRecords;

  TAI_EXPORT TdfElementInternal* TdfElement_Constructor();
  TAI_EXPORT TdfElementInternal* TdfElement_CopyConstructor( const TdfElementInternal* );
  TAI_EXPORT void TdfElement_Destructor( TdfElementInternal* );
  TAI_EXPORT void TdfElement_OperatorAssignment( TdfElementInternal*, const TdfElementInternal* );

  TAI_EXPORT const char* TdfElement_elementTypeDescription( int );

  TAI_EXPORT int TdfElement_setVertices( TdfElementInternal*, int, int, int );
  TAI_EXPORT int TdfElement_setVertices1( TdfElementInternal*, int, int, int, int );
  TAI_EXPORT int TdfElement_setVertices2( TdfElementInternal*, const int*, int );

  TAI_EXPORT int TdfElement_setType( TdfElementInternal*, int );
  TAI_EXPORT int TdfElement_setPart( TdfElementInternal*, int );

  TAI_EXPORT int TdfElement_numberOfVertices( const TdfElementInternal* );
  TAI_EXPORT int TdfElement_vertices( const TdfElementInternal*, int*, int*, int*, int* );
  TAI_EXPORT int TdfElement_vertices1( const TdfElementInternal*, int*, int );
  TAI_EXPORT int TdfElement_type( const TdfElementInternal* );
  TAI_EXPORT int TdfElement_part( const TdfElementInternal* );
  TAI_EXPORT int TdfElement_patch( const TdfElementInternal*, int );
  TAI_EXPORT float TdfElement_area( const TdfElementInternal* );
  TAI_EXPORT float TdfElement_volume( const TdfElementInternal* );
  TAI_EXPORT int TdfElement_unitNormal( const TdfElementInternal*, float*, float*, float* );
  TAI_EXPORT int TdfElement_centroid( const TdfElementInternal*, float*, float*, float* );

  TAI_EXPORT int TdfElement_thickness( const TdfElementInternal*, int, float* );
  TAI_EXPORT int TdfElement_setThickness( TdfElementInternal*, int, float );
  TAI_EXPORT void TdfElement_unsetThickness( TdfElementInternal*, int );
  TAI_EXPORT void TdfElement_unsetThicknesses( TdfElementInternal* );

  TAI_EXPORT int TdfElement_conductivity( const TdfElementInternal*, int, float*, float* );
  TAI_EXPORT int TdfElement_setConductivity( TdfElementInternal*, int, float, float );
  TAI_EXPORT void TdfElement_unsetConductivity( TdfElementInternal*, int );
  TAI_EXPORT void TdfElement_unsetConductivities( TdfElementInternal* );

  TAI_EXPORT int TdfElement_specificHeat( const TdfElementInternal*, int, float* );
  TAI_EXPORT int TdfElement_setSpecificHeat( TdfElementInternal*, int, float );
  TAI_EXPORT void TdfElement_unsetSpecificHeat( TdfElementInternal*, int );
  TAI_EXPORT void TdfElement_unsetSpecificHeats( TdfElementInternal* );

  TAI_EXPORT int TdfElement_density( const TdfElementInternal*, int, float* );
  TAI_EXPORT int TdfElement_setDensity( TdfElementInternal*, int, float );
  TAI_EXPORT void TdfElement_unsetDensity( TdfElementInternal*, int );
  TAI_EXPORT void TdfElement_unsetDensities( TdfElementInternal* );

  TAI_EXPORT int TdfElement_setVertexNormals( TdfElementInternal*, int, int, int );
  TAI_EXPORT int TdfElement_setVertexNormals1( TdfElementInternal*, int, int, int, int );
  TAI_EXPORT int TdfElement_vertexNormals( const TdfElementInternal*, int*, int*, int*, int* );
  TAI_EXPORT int TdfElement_numberOfVertexNormals( const TdfElementInternal* );

  TAI_EXPORT int TdfElement_setVertexUvw( TdfElementInternal*, int, int, int );
  TAI_EXPORT int TdfElement_setVertexUvw1( TdfElementInternal*, int, int, int, int );
  TAI_EXPORT int TdfElement_vertexUvw( const TdfElementInternal*, int*, int*, int*, int* );
  TAI_EXPORT int TdfElement_numberOfVertexUvw( const TdfElementInternal* );

  TAI_EXPORT int TdfElement_setEmissivity( TdfElementInternal*, float, int );
  TAI_EXPORT int TdfElement_emissivity( const TdfElementInternal*, float*, int );

  TAI_EXPORT int TdfElement_setAbsorptivity( TdfElementInternal*, float, int );
  TAI_EXPORT int TdfElement_absorptivity( const TdfElementInternal*, float*, int );

  TAI_EXPORT int TdfElement_setTexture( TdfElementInternal*, int, int );
  TAI_EXPORT int TdfElement_texture( const TdfElementInternal*, int*, int );

  TAI_EXPORT int TdfElement_setTextureMaterialID( TdfElementInternal*, int );
  TAI_EXPORT int TdfElement_textureMaterialID( const TdfElementInternal*, int* );

  TAI_EXPORT void TdfElement_setInternalData( TdfElementInternal*,
                                              const ElemStruct*,
                                              const ElementBC*,
                                              const SNEData*,
                                              const ElementOverrideFloatRecords*,
                                              const ElementOverrideFloatRecords*,
                                              const ElementOverrideFloatRecords*,
                                              const ElementOverrideFloatRecords*,
                                              const ElementOverrideFloatRecords* );

  TAI_EXPORT void TdfElement_internalData( const TdfElementInternal*,
                                           ElemStruct*,
                                           ElementBC*,
                                           SNEData*,
                                           ElementOverrideFloatRecords*,
                                           ElementOverrideFloatRecords*,
                                           ElementOverrideFloatRecords*,
                                           ElementOverrideFloatRecords*,
                                           ElementOverrideFloatRecords* );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
#endif /* end #ifndef TAI_TDF_ELEMENT_WRAPPER_H */
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_TEXTURE_MATERIAL_WRAPPER
#  define TAI_TDF_TEXTURE_MATERIAL_WRAPPER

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
  class TextureMaterialData;
  class TdfTextureMaterialInternal;

  TAI_EXPORT TdfTextureMaterialInternal* TdfTextureMaterial_Constructor();
  TAI_EXPORT void TdfTextureMaterial_Destructor( TdfTextureMaterialInternal* );
  TAI_EXPORT TdfTextureMaterialInternal* TdfTextureMaterial_CopyConstructor(
    const TdfTextureMaterialInternal* );
  TAI_EXPORT void TdfTextureMaterial_OperatorAssignment( TdfTextureMaterialInternal*,
                                                         const TdfTextureMaterialInternal* );

  TAI_EXPORT int TdfTextureMaterial_OperatorEquality( const TdfTextureMaterialInternal*,
                                                      const TdfTextureMaterialInternal* );
  TAI_EXPORT int TdfTextureMaterial_OperatorInequality( const TdfTextureMaterialInternal*,
                                                        const TdfTextureMaterialInternal* );

  TAI_EXPORT const char* TdfTextureMaterial_name( const TdfTextureMaterialInternal* );
  TAI_EXPORT int TdfTextureMaterial_ka( const TdfTextureMaterialInternal*, float*, float*, float* );
  TAI_EXPORT int TdfTextureMaterial_kd( const TdfTextureMaterialInternal*, float*, float*, float* );
  TAI_EXPORT int TdfTextureMaterial_ks( const TdfTextureMaterialInternal*, float*, float*, float* );
  TAI_EXPORT int TdfTextureMaterial_tf( const TdfTextureMaterialInternal*, float*, float*, float* );
  TAI_EXPORT int TdfTextureMaterial_illum( const TdfTextureMaterialInternal*, int* );
  TAI_EXPORT int TdfTextureMaterial_dissolve( const TdfTextureMaterialInternal*, float* );
  TAI_EXPORT int TdfTextureMaterial_ns( const TdfTextureMaterialInternal*, float* );
  TAI_EXPORT int TdfTextureMaterial_sharpness( const TdfTextureMaterialInternal*, int* );
  TAI_EXPORT int TdfTextureMaterial_ni( const TdfTextureMaterialInternal*, float* );
  TAI_EXPORT const char* TdfTextureMaterial_mapKd( const TdfTextureMaterialInternal* );
  TAI_EXPORT int TdfTextureMaterial_rgb( const TdfTextureMaterialInternal*,
                                         float,
                                         float,
                                         int*,
                                         int*,
                                         int* );

  TAI_EXPORT int TdfTextureMaterial_surfaceProperty( const TdfTextureMaterialInternal*,
                                                     int,
                                                     int*,
                                                     int*,
                                                     int*,
                                                     int*,
                                                     int* );
  TAI_EXPORT int TdfTextureMaterial_changeSurfaceProperty( TdfTextureMaterialInternal*,
                                                           int,
                                                           int,
                                                           int );
  TAI_EXPORT int TdfTextureMaterial_surfacePropertyCount( const TdfTextureMaterialInternal* );
  TAI_EXPORT int TdfTextureMaterial_clearSurfaceProperties( TdfTextureMaterialInternal* );

  TAI_EXPORT void TdfTextureMaterial_setInternalData( TdfTextureMaterialInternal*,
                                                      const TextureMaterialData* );
  TAI_EXPORT const TextureMaterialData* TdfTextureMaterial_internalData(
    const TdfTextureMaterialInternal* );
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
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

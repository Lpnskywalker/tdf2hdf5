/*!
 *  \file    tdfpaint-wrapper.h
 *  \ingroup
 *  \brief   Declaration of C-Funtions to wrap TdfPaint.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_PAINT_WRAPPER
#  define TAI_TDF_PAINT_WRAPPER

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/
extern "C"
{
  class TdfPaintInternal;
  class PaintWaveBandSR;

  TAI_EXPORT TdfPaintInternal* TdfPaint_Constructor();
  TAI_EXPORT void TdfPaint_Destructor( TdfPaintInternal* );
  TAI_EXPORT TdfPaintInternal* TdfPaint_CopyConstructor( TdfPaintInternal* );
  TAI_EXPORT void TdfPaint_OperatorAssignment( TdfPaintInternal*, const TdfPaintInternal* );
  TAI_EXPORT int TdfPaint_OperatorEquality( TdfPaintInternal*, TdfPaintInternal* );
  TAI_EXPORT int TdfPaint_OperatorInequality( TdfPaintInternal*, TdfPaintInternal* );
  TAI_EXPORT int TdfPaint_setName( TdfPaintInternal*, const char* );
  TAI_EXPORT int TdfPaint_setFresnelCoefficient( TdfPaintInternal*, float );
  TAI_EXPORT int TdfPaint_setSpectralLobeWidth( TdfPaintInternal*, float );
  TAI_EXPORT int TdfPaint_setSolarAbsorptivity( TdfPaintInternal*, float );
  TAI_EXPORT int TdfPaint_setThermalEmissivity( TdfPaintInternal*, float );
  TAI_EXPORT int TdfPaint_setThermalConductance( TdfPaintInternal*, float );
  TAI_EXPORT int TdfPaint_addSpectralData( TdfPaintInternal*, float, float, float );
  TAI_EXPORT const char* TdfPaint_name( TdfPaintInternal* );
  TAI_EXPORT float TdfPaint_minWaveLength( TdfPaintInternal* );
  TAI_EXPORT float TdfPaint_maxWaveLength( TdfPaintInternal* );
  TAI_EXPORT float TdfPaint_fresnelCoefficient( TdfPaintInternal* );
  TAI_EXPORT float TdfPaint_spectralLobeWidth( TdfPaintInternal* );
  TAI_EXPORT float TdfPaint_solarAbsorptivity( TdfPaintInternal* );
  TAI_EXPORT float TdfPaint_thermalEmissivity( TdfPaintInternal* );
  TAI_EXPORT float TdfPaint_thermalConductance( TdfPaintInternal* );
  TAI_EXPORT int TdfPaint_numberOfSpectralDataPoints( TdfPaintInternal* );
  TAI_EXPORT int TdfPaint_spectralData( TdfPaintInternal*, int, float*, float*, float* );
  TAI_EXPORT void TdfPaint_setInternalData( TdfPaintInternal*, const PaintWaveBandSR* );
  TAI_EXPORT const PaintWaveBandSR* TdfPaint_internalData( TdfPaintInternal* );

}  // end extern "C"

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
#endif
/*--------------------------------------------------------------------
  End of file
  --------------------------------------------------------------------*/

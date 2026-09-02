/*!
 *  \file    tdfcoordinatesystem-wrapper.h
 *  \ingroup
 *  \brief   Declaration of C-Funtions to wrap TdfCoordinateSystem.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_COORDINATESYSTEM_WRAPPER_H
#  define TAI_TDF_COORDINATESYSTEM_WRAPPER_H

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
  class TdfCoordinateSystemInternal;
  class CoordSystem;

  TAI_EXPORT TdfCoordinateSystemInternal* TdfCoordinateSystem_Constructor();
  TAI_EXPORT void TdfCoordinateSystem_Destructor( TdfCoordinateSystemInternal* );
  TAI_EXPORT TdfCoordinateSystemInternal* TdfCoordinateSystem_CopyConstructor(
    TdfCoordinateSystemInternal* );
  TAI_EXPORT void TdfCoordinateSystem_OperatorAssignment( TdfCoordinateSystemInternal*,
                                                          const TdfCoordinateSystemInternal* );

  TAI_EXPORT int TdfCoordinateSystem_OperatorEquality( const TdfCoordinateSystemInternal*,
                                                       const TdfCoordinateSystemInternal* );
  TAI_EXPORT int TdfCoordinateSystem_OperatorInequality( const TdfCoordinateSystemInternal*,
                                                         const TdfCoordinateSystemInternal* );

  TAI_EXPORT int TdfCoordinateSystem_setXTranslation( TdfCoordinateSystemInternal*, double );
  TAI_EXPORT int TdfCoordinateSystem_setYTranslation( TdfCoordinateSystemInternal*, double );
  TAI_EXPORT int TdfCoordinateSystem_setZTranslation( TdfCoordinateSystemInternal*, double );

  TAI_EXPORT int TdfCoordinateSystem_setXRotation( TdfCoordinateSystemInternal*, double );
  TAI_EXPORT int TdfCoordinateSystem_setYRotation( TdfCoordinateSystemInternal*, double );
  TAI_EXPORT int TdfCoordinateSystem_setZRotation( TdfCoordinateSystemInternal*, double );

  TAI_EXPORT int TdfCoordinateSystem_xTranslation( const TdfCoordinateSystemInternal*, double* );
  TAI_EXPORT int TdfCoordinateSystem_yTranslation( const TdfCoordinateSystemInternal*, double* );
  TAI_EXPORT int TdfCoordinateSystem_zTranslation( const TdfCoordinateSystemInternal*, double* );

  TAI_EXPORT int TdfCoordinateSystem_xRotation( const TdfCoordinateSystemInternal*, double* );
  TAI_EXPORT int TdfCoordinateSystem_yRotation( const TdfCoordinateSystemInternal*, double* );
  TAI_EXPORT int TdfCoordinateSystem_zRotation( const TdfCoordinateSystemInternal*, double* );

  TAI_EXPORT void TdfCoordinateSystem_setInternalData( TdfCoordinateSystemInternal*,
                                                       const CoordSystem* );
  TAI_EXPORT const CoordSystem* TdfCoordinateSystem_internalData(
    const TdfCoordinateSystemInternal* );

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

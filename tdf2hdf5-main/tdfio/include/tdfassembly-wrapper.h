/*!
 *  \file    tdfassembly-wrapper.h
 *  \ingroup
 *  \brief   Declaration of C-Funtions to wrap TdfAssembly
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ASSEMBLY_WRAPPER_H
#  define TAI_TDF_ASSEMBLY_WRAPPER_H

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

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
extern "C"
{

  class TdfCoordinateSystemInternal;
  class TdfAssemblyInternal;

  TAI_EXPORT TdfAssemblyInternal* TdfAssembly_Constructor();
  TAI_EXPORT void TdfAssembly_Destructor( TdfAssemblyInternal* );
  TAI_EXPORT TdfAssemblyInternal* TdfAssembly_CopyConstructor( const TdfAssemblyInternal* );
  TAI_EXPORT void TdfAssembly_OperatorAssignment( TdfAssemblyInternal*,
                                                  const TdfAssemblyInternal* );

  TAI_EXPORT const char* TdfAssembly_name( const TdfAssemblyInternal* );
  TAI_EXPORT int TdfAssembly_sideness( const TdfAssemblyInternal* );
  TAI_EXPORT int TdfAssembly_partCount( const TdfAssemblyInternal* );
  TAI_EXPORT int TdfAssembly_belongs( const TdfAssemblyInternal*, int );
  TAI_EXPORT int TdfAssembly_partID( const TdfAssemblyInternal*, int );

  TAI_EXPORT int TdfAssembly_setSideness( TdfAssemblyInternal*, int );
  TAI_EXPORT int TdfAssembly_setName( TdfAssemblyInternal*, const char* );

  TAI_EXPORT int TdfAssembly_addPartID( TdfAssemblyInternal*, int );
  TAI_EXPORT int TdfAssembly_removePartID( TdfAssemblyInternal*, int );

  TAI_EXPORT int TdfAssembly_setCoordinateSystem( TdfAssemblyInternal*,
                                                  const TdfCoordinateSystemInternal* cs );
  TAI_EXPORT int TdfAssembly_coordinateSystem( const TdfAssemblyInternal*,
                                               TdfCoordinateSystemInternal* cs );

}  // end extern "C"

#endif
/*--------------------------------------------------------------------
  End of file
  --------------------------------------------------------------------*/

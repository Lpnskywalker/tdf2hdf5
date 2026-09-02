/*!
 *  \file  tdfterrainbase-wrapper.h
 *  \brief Declaration of TdfTerrainBase wrapper.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_TERRAIN_BASE_WRAPPER
#  define TAI_TDF_TERRAIN_BASE_WRAPPER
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
extern "C"
{
  class TdfTerrainBaseInternal;
  class CombinedTerrainData;

  TAI_EXPORT TdfTerrainBaseInternal* TdfTerrainBase_Constructor( int type );
  TAI_EXPORT TdfTerrainBaseInternal* TdfTerrainBase_CopyConstructor(
    const TdfTerrainBaseInternal* );
  TAI_EXPORT void TdfTerrainBase_Destructor( TdfTerrainBaseInternal* );
  TAI_EXPORT void TdfTerrainBase_OperatorAssignment( TdfTerrainBaseInternal*,
                                                     const TdfTerrainBaseInternal* );

  TAI_EXPORT int TdfTerrainBase_OperatorEquality( const TdfTerrainBaseInternal*,
                                                  const TdfTerrainBaseInternal* );
  TAI_EXPORT int TdfTerrainBase_OperatorInequality( const TdfTerrainBaseInternal*,
                                                    const TdfTerrainBaseInternal* );

  TAI_EXPORT int TdfTerrainBase_baseType( const TdfTerrainBaseInternal* );

  TAI_EXPORT void TdfTerrainBase_setInternalData( TdfTerrainBaseInternal*,
                                                  const CombinedTerrainData* );
  TAI_EXPORT CombinedTerrainData* TdfTerrainBase_internalData( const TdfTerrainBaseInternal* );

}  // End extern "C"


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

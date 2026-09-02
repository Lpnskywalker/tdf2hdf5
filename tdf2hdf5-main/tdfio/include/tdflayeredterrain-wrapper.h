/*!
 *  \file  tdflayeredterrain-wrapper.h
 *  \brief Definition of TdfLayeredTerrain wrapper.
 *
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_LAYERED_TERRAIN_WRAPPER
#  define TAI_TDF_LAYERED_TERRAIN_WRAPPER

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
  class TdfLayeredTerrainInternal;
  class TdfTerrain;
  class TdfTerrainBaseInternal;
  class TdfTerrainInternal;

  TAI_EXPORT TdfLayeredTerrainInternal* TdfLayeredTerrain_Constructor();
  TAI_EXPORT TdfLayeredTerrainInternal* TdfLayeredTerrain_CopyConstructor(
    const TdfLayeredTerrainInternal* );
  TAI_EXPORT void TdfLayeredTerrain_Destructor( TdfLayeredTerrainInternal* );
  TAI_EXPORT void TdfLayeredTerrain_OperatorAssignment( TdfLayeredTerrainInternal*,
                                                        const TdfLayeredTerrainInternal* );

  TAI_EXPORT int TdfLayeredTerrain_OperatorEquality( const TdfLayeredTerrainInternal*,
                                                     const TdfLayeredTerrainInternal* );
  TAI_EXPORT int TdfLayeredTerrain_OperatorInequality( const TdfLayeredTerrainInternal*,
                                                       const TdfLayeredTerrainInternal* );

  TAI_EXPORT int TdfLayeredTerrain_setTopLayer( TdfLayeredTerrainInternal*,
                                                const TdfTerrainInternal* );
  TAI_EXPORT int TdfLayeredTerrain_setBottomLayer( TdfLayeredTerrainInternal*,
                                                   const TdfTerrainInternal* );

  TAI_EXPORT int TdfLayeredTerrain_topLayer( const TdfLayeredTerrainInternal*,
                                             TdfTerrainInternal* );
  TAI_EXPORT int TdfLayeredTerrain_bottomLayer( const TdfLayeredTerrainInternal*,
                                                TdfTerrainInternal* );

  TAI_EXPORT int TdfLayeredTerrain_setLayer( TdfLayeredTerrainInternal*,
                                             const TdfTerrainBaseInternal*,
                                             int );
  TAI_EXPORT int TdfLayeredTerrain_layer( const TdfLayeredTerrainInternal*,
                                          TdfTerrainBaseInternal*,
                                          int );
}  // End extern "C"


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

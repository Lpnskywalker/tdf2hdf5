/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_WIND_MODEL_WRAPPER_H
#  define TAI_TDF_WIND_MODEL_WRAPPER_H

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
  class TdfWindModelInternal;
  class WindModelData;

  TAI_EXPORT TdfWindModelInternal* TdfWindModel_Constructor();
  TAI_EXPORT TdfWindModelInternal* TdfWindModel_CopyConstructor( const TdfWindModelInternal* );
  TAI_EXPORT void TdfWindModel_Destructor( TdfWindModelInternal* );
  TAI_EXPORT void TdfWindModel_OperatorAssignment( TdfWindModelInternal*,
                                                   const TdfWindModelInternal* );

  TAI_EXPORT int TdfWindModel_OperatorEquality( const TdfWindModelInternal*,
                                                const TdfWindModelInternal* );
  TAI_EXPORT int TdfWindModel_OperatorInequality( const TdfWindModelInternal*,
                                                  const TdfWindModelInternal* );

  TAI_EXPORT int TdfWindModel_setWindModel( TdfWindModelInternal*, int, int );
  TAI_EXPORT int TdfWindModel_setConstant1( TdfWindModelInternal*, float );
  TAI_EXPORT int TdfWindModel_setConstant2( TdfWindModelInternal*, float );
  TAI_EXPORT int TdfWindModel_setConstant3( TdfWindModelInternal*, float );
  TAI_EXPORT int TdfWindModel_setConstant4( TdfWindModelInternal*, float );

  TAI_EXPORT int TdfWindModel_windModel( const TdfWindModelInternal* );
  TAI_EXPORT int TdfWindModel_windSubModel( const TdfWindModelInternal* );
  TAI_EXPORT float TdfWindModel_constant1( const TdfWindModelInternal* );
  TAI_EXPORT float TdfWindModel_constant2( const TdfWindModelInternal* );
  TAI_EXPORT float TdfWindModel_constant3( const TdfWindModelInternal* );
  TAI_EXPORT float TdfWindModel_constant4( const TdfWindModelInternal* );


  TAI_EXPORT void TdfWindModel_setInternalData( TdfWindModelInternal*, const WindModelData* );
  TAI_EXPORT void TdfWindModel_internalData( const TdfWindModelInternal*, WindModelData* );

}  // end extern "C"

#endif /* end #ifndef TAI_TDF_WIND_MODEL_WRAPPER_H */

/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

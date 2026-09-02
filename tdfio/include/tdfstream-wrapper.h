/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_STREAM_WRAPPER
#  define TAI_TDF_STREAM_WRAPPER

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
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/
extern "C"
{
  class TdfStreamInternal;
  class FluidStreamPartData;

  TAI_EXPORT TdfStreamInternal* TdfStream_Constructor();
  TAI_EXPORT TdfStreamInternal* TdfStream_CopyConstructor( const TdfStreamInternal* );
  TAI_EXPORT void TdfStream_Destructor( TdfStreamInternal* );
  TAI_EXPORT void TdfStream_OperatorAssignment( TdfStreamInternal*, const TdfStreamInternal* );
  TAI_EXPORT int TdfStream_OperatorEquality( const TdfStreamInternal*, const TdfStreamInternal* );
  TAI_EXPORT int TdfStream_OperatorInequality( const TdfStreamInternal*, const TdfStreamInternal* );

  TAI_EXPORT int TdfStream_setNumberOfNodes( TdfStreamInternal*, int );
  TAI_EXPORT int TdfStream_setInletPoint( TdfStreamInternal*, float, float, float );
  TAI_EXPORT int TdfStream_setOutletPoint( TdfStreamInternal*, float, float, float );
  TAI_EXPORT int TdfStream_setNodeBiasParameters( TdfStreamInternal*, int, float );
  TAI_EXPORT int TdfStream_numberOfNodes( const TdfStreamInternal* );
  TAI_EXPORT int TdfStream_inletPoint( const TdfStreamInternal*, float*, float*, float* );
  TAI_EXPORT int TdfStream_outletPoint( const TdfStreamInternal*, float*, float*, float* );
  TAI_EXPORT int TdfStream_nodeBiasParameters( const TdfStreamInternal*, int*, float* );

  TAI_EXPORT int TdfStream_addBoundaryPart( TdfStreamInternal*, int, int );
  TAI_EXPORT int TdfStream_removeBoundaryPart( TdfStreamInternal*, int );
  TAI_EXPORT int TdfStream_removeAllBoundaryParts( TdfStreamInternal* );

  TAI_EXPORT int TdfStream_boundaryPartCount( const TdfStreamInternal* );
  TAI_EXPORT int TdfStream_boundaryPart( const TdfStreamInternal*, int, int*, int* );

  TAI_EXPORT void TdfStream_setInternalData( TdfStreamInternal*, const FluidStreamPartData* );
  TAI_EXPORT const FluidStreamPartData* TdfStream_internalData( const TdfStreamInternal* );
}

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

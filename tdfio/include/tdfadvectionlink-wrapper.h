/*!
 *  \file    tdfadvectionlink-wrapper.h
 *  \ingroup
 *  \brief   Declaration of TdfAdvectionLink wrapper
 */
/*--------------------------------------------------------------------
  Copyright (C)  2017  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ADVECTIONLINK_WRAPPER_H
#  define TAI_TDF_ADVECTIONLINK_WRAPPER_H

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

  class TdfAdvectionLinkInternal;
  class TdfPropertyInternal;
  class AdvectionLink;

  TAI_EXPORT TdfAdvectionLinkInternal* TdfAdvectionLink_Constructor();
  TAI_EXPORT void TdfAdvectionLink_Destructor( TdfAdvectionLinkInternal* );
  TAI_EXPORT TdfAdvectionLinkInternal* TdfAdvectionLink_CopyConstructor(
    TdfAdvectionLinkInternal* );

  TAI_EXPORT void TdfAdvectionLink_OperatorAssignment( TdfAdvectionLinkInternal*,
                                                       const TdfAdvectionLinkInternal* );

  TAI_EXPORT int TdfAdvectionLink_OperatorEquality( const TdfAdvectionLinkInternal*,
                                                    const TdfAdvectionLinkInternal* );
  TAI_EXPORT int TdfAdvectionLink_OperatorInequality( const TdfAdvectionLinkInternal*,
                                                      const TdfAdvectionLinkInternal* );

  TAI_EXPORT int TdfAdvectionLink_setFlowRate( TdfAdvectionLinkInternal*,
                                               int,
                                               const TdfPropertyInternal* );
  TAI_EXPORT int TdfAdvectionLink_setUpstreamPart( TdfAdvectionLinkInternal*, int, int );

  TAI_EXPORT int TdfAdvectionLink_flowRateType( const TdfAdvectionLinkInternal* );
  TAI_EXPORT int TdfAdvectionLink_flowRate( const TdfAdvectionLinkInternal*, TdfPropertyInternal* );
  TAI_EXPORT int TdfAdvectionLink_upstreamPart( const TdfAdvectionLinkInternal*, int*, int* );

  TAI_EXPORT int TdfAdvectionLink_setFlowRateValue( TdfAdvectionLinkInternal*, int, float );
  TAI_EXPORT int TdfAdvectionLink_setFlowRateCurve( TdfAdvectionLinkInternal*, int, int );
  TAI_EXPORT int TdfAdvectionLink_flowRateCurveUsed( const TdfAdvectionLinkInternal* );
  TAI_EXPORT int TdfAdvectionLink_flowRateValue( const TdfAdvectionLinkInternal*, float* );
  TAI_EXPORT int TdfAdvectionLink_flowRateCurve( const TdfAdvectionLinkInternal*, int* );

  TAI_EXPORT void TdfAdvectionLink_setInternalData( TdfAdvectionLinkInternal*,
                                                    const AdvectionLink* );
  TAI_EXPORT const AdvectionLink* TdfAdvectionLink_internalData( const TdfAdvectionLinkInternal* );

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

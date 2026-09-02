/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfadveclink.h
 *  \brief Definition of TdfAdvectionLink class.
 *
 *  This file contains the definition of the TdfAdvectionLink
 *  class, which is the data class for specifying advection links
 *  for fluid type parts.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2002  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ADVECTION_LINK_H
#  define TAI_TDF_ADVECTION_LINK_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfglobal.h"
#  include "tdfproperty.h"

#  include "tdfadvectionlink-wrapper.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class AdvectionLink;

/*!
 * \class TdfAdvectionLink
 * \brief Data class for advection link data
 *
 *  This data class permits the specification of advection link
 *  properties that are used by fluid type parts (TdfPart::Fluid).
 */
class TdfAdvectionLink : public TDF
{
public:
  TdfAdvectionLink();
  ~TdfAdvectionLink();
  TdfAdvectionLink( const TdfAdvectionLink& src );

  TdfAdvectionLink& operator=( const TdfAdvectionLink& src );

  enum TdfFlowType { VolumeFlow, MassFlow, PercentUpstream };

  friend bool operator==( const TdfAdvectionLink& lhs, const TdfAdvectionLink& rhs );
  friend bool operator!=( const TdfAdvectionLink& lhs, const TdfAdvectionLink& rhs );

  TdfStatus setFlowRate( TdfFlowType flowType, const TdfProperty& property );
  TdfStatus setUpstreamPart( int upstreamPartID, TdfSubPart subPart = NoSubPart );

  TdfFlowType flowRateType() const;
  TdfStatus flowRate( TdfProperty& property ) const;
  TdfStatus upstreamPart( int& upstreamPartID, TdfSubPart& subPart ) const;

  // Deprecated functions
  TdfStatus setFlowRateValue( TdfFlowType flowType, float flowRate );
  TdfStatus setFlowRateCurve( TdfFlowType flowType, int flowRateCurveID );
  bool flowRateCurveUsed() const;
  TdfStatus flowRateValue( float& flowRate ) const;
  TdfStatus flowRateCurve( int& flowRateCurve ) const;
  // End deprecated functions

private:
  friend class TdfIO;
  friend class TdfTest;
  friend class TdfPart;
  friend class TdfWaterWash;

  void setInternalData( const AdvectionLink& link );
  const AdvectionLink& internalData() const;

  TdfAdvectionLinkInternal* vData;
};

/*!
 * \enum TdfAdvectionLink::TdfFlowType
 *
 *  Enumerated type that indicates the type of flow rate is specified
 *  for the advection link.
 */
/*!
 * \var TdfAdvectionLink::TdfFlowType  TdfAdvectionLink::VolumeFlow
 *
 *  Advection link flow rate is a volumetric flow rate, m<sup>3</sup>/s.
 */
/*!
 * \var TdfAdvectionLink::TdfFlowType  TdfAdvectionLink::MassFlow
 *
 *  Advection link flow rate is a mass flow rate, kg/s.
 */
/*!
 * \var TdfAdvectionLink::TdfFlowType  TdfAdvectionLink::PercentUpstream
 *
 *  Advection link flow rate is a percentage of the upstream flow rate.
 *  The upstream part must have a flow rate associated with it for this
 *  setting to be valid.  The ambient air part (TDF::AmbientAirID)
 *  uses the wind speed for the flow rate, TdfPart::Engine type parts
 *  compute a mass flow rate of the exhaust and cooling air fluids, and
 *  other TdfPart::Fluid type parts with a specified flow rate can be
 *  specified with a percentage of the upstream flow.
 */

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*----------------------------------------------------------------------
 *  TdfAdvectionLink::TdfAdvectionLink
 */
/*!
 * \brief  Default constructor
 *
 *  Creates an advection link with the following default settings:
 *  <table>
 *   <tr><td> Flow Rate Type </td> <td> TdfAdvectionLink::MassFlow</td></tr>
 *   <tr><td> Flow Rate Value</td> <td> 0.0                       </td></tr>
 *   <tr><td> Upstream Part  </td> <td> TDF::AmbientAirID         </td></tr>
 *  </table>
 *
 * \sa  TdfAdvectionLink(const TdfAdvectionLink &), ~TdfAdvectionLink()
 */
inline TdfAdvectionLink::TdfAdvectionLink()
{
  vData = TdfAdvectionLink_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::~TdfAdvectionLink
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfAdvectionLink(), TdfAdvectionLink(const TdfAdvectionLink &)
 */
inline TdfAdvectionLink::~TdfAdvectionLink()
{
  TdfAdvectionLink_Destructor( vData );
  vData = 0;
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::TdfAdvectionLink
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates an advection link with settings copied from the specified
 *  advection link.
 *
 * \param src  Advection link to copy data from
 *
 * \sa  TdfAdvectionLink(), ~TdfAdvectionLink(), operator=()
 */
inline TdfAdvectionLink::TdfAdvectionLink( const TdfAdvectionLink& src )
{
  vData = TdfAdvectionLink_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  Copies advection link settings from the specified advection link
 *
 * \param src  Advection link to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfAdvectionLink(const TdfAdvectionLink &)
 */
inline TdfAdvectionLink& TdfAdvectionLink::operator=( const TdfAdvectionLink& src )
{
  TdfAdvectionLink_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfAdvectionLink
 * \brief   Equality operator
 *
 *  Compares 2 instances of the TdfAdvectionLink class to see if they
 *  are the same.
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the 2 instances of the class are the same,
 *          false otherwise
 *
 * \sa  operator!=()
 */
inline bool operator==( const TdfAdvectionLink& lhs, const TdfAdvectionLink& rhs )
{
  return TaiIntToBool( TdfAdvectionLink_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfAdvectionLink
 * \brief   Inequality operator
 *
 *  Compares 2 instances of the TdfAdvectionLink class to see if they
 *  are different.
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the 2 instances of the class are different,
 *          false otherwise
 *
 * \sa  operator==()
 */
inline bool operator!=( const TdfAdvectionLink& lhs, const TdfAdvectionLink& rhs )
{
  return TaiIntToBool( TdfAdvectionLink_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::setFlowRate()
 */
/*!
 * \brief  Sets the advection link flow rate as a value
 *
 * \param flowType  The flow rate type
 * \param property  The flow rate value.  If the flow type is
 *                  TdfAdvectionLink::PercentUpstream, this flow rate
 *                  must be in the range [0 - 100].  Otherwise, this
 *                  flow rate must be >= 0.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa  flowRate()
 */
inline TDF::TdfStatus TdfAdvectionLink::setFlowRate( TdfFlowType flowType,
                                                     const TdfProperty& property )
{
  return static_cast<TDF::TdfStatus>(
    TdfAdvectionLink_setFlowRate( vData,
                                  static_cast<TdfAdvectionLink::TdfFlowType>( flowType ),
                                  property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::setUpstreamPart
 */
/*!
 * \brief  Sets the ID of the upstream part
 *
 *  The upstream part is the fluid type part that is upstream in the
 *  advection network from the current part.  The fluid flow comes from
 *  the upstream part into the current part.
 *
 * \param upstreamPartID  ID of the upstream part
 * \param subPart         The portion of the specified part that indicates
 *                        the fluid used for the upstream part.  This
 *                        parameter defaults to TDF::NoSubPart, which is
 *                        the required setting for any part type that does
 *                        not include multiple fluids.  For a part like the
 *                        TdfPart::Engine type part, which includes multiple
 *                        fluids, this parameter needs to indicate which
 *                        fluid in the part is the upstream fluid for the
 *                        advection link.  The outlet of TdfPart::FluidStream
 *                        type parts must be the upstream part of any
 *                        advection link.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  upstreamPart(), setFlowRate()
 */
inline TDF::TdfStatus TdfAdvectionLink::setUpstreamPart( int upstreamPartID, TdfSubPart subPart )
{
  return static_cast<TDF::TdfStatus>(
    TdfAdvectionLink_setUpstreamPart( vData,
                                      upstreamPartID,
                                      static_cast<TdfAdvectionLink::TdfSubPart>( subPart ) ) );
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::flowRateType
 */
/*!
 * \brief  Retrieves the flow rate type
 *
 *  This function retrieves the flow rate type that has been specified
 *  for this advection link
 *
 * \return  Returns the flow rate type
 *
 * \sa setFlowRate()
 */
inline TdfAdvectionLink::TdfFlowType TdfAdvectionLink::flowRateType() const
{
  return static_cast<TdfAdvectionLink::TdfFlowType>( TdfAdvectionLink_flowRateType( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::flowRate
 */
/*!
 * \brief  Retrieves the flow rate value
 *
 *  This function retrieves the advection link's flow rate.
 *
 * \if CppDoc
 *   \param property  Return value.  The advection flow rate.  Units depend
 *                    upon the flow rate type:
 *                    <table>
 *                      <tr><td> TdfAdvectionLink::VolumeFlow </td>
 *                          <td> m<sup>3</sup>/s </td></tr>
 *                      <tr><td> TdfAdvectionLink::MassFlow </td>
 *                          <td> kg/s </td></tr>
 *                      <tr><td> TdfAdvectionLink::PercentUpstream </td>
 *                          <td> % </td></tr>
 *                    </table>
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns the advection flow rate. Units depend upon the flow
 *           rate type:
 *             - TdfAdvectionLink.VolumeFlow: m^3/s
 *             - TdfAdvectionLink.MassFlow: kg/s
 *             - TdfAdvectionLink.PercentUpstream: %
 *
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa setFlowRate(),
 *     upstreamPart()
 */
inline TDF::TdfStatus TdfAdvectionLink::flowRate( TdfProperty& property ) const
{
  return static_cast<TDF::TdfStatus>( TdfAdvectionLink_flowRate( vData, property.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::upstreamPart
 */
/*!
 * \brief  Retrieves the upstream part ID
 *
 *  Retrieves the ID of the upstream part in the advection network
 *
 * \if CppDoc
 *   \param upstreamPartID  Return value.  The id of the upstream part
 *   \param subPart         Return value.  The portion of the upstream part
 *                          that is the fluid.  This parameter will be
 *                          TDF::NoSubPart for all standard fluid type parts.
 *                          If the upstream part is a part like the
 *                          TdfPart::Engine type part, which includes multiple
 *                          fluids, this parameter will indicate which
 *                          fluid in the part is the upstream fluid for the
 *                          advection link.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns list [upstreamPartID, subPart]
 *           - upstreamPartID: The id of the upstream part.
 *           - subPart: The portion of the upstream part
 *                      that is the fluid.  This parameter will be
 *                      TDF::NoSubPart for all standard fluid type parts.
 *                      If the upstream part is a part like the
 *                      TdfPart::Engine type part, which includes multiple
 *                      fluids, this parameter will indicate which
 *                      fluid in the part is the upstream fluid for the
 *                      advection link.
 *
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa setUpstreamPart(), flowRate()
 */
inline TDF::TdfStatus TdfAdvectionLink::upstreamPart( int& upstreamPartID,
                                                      TdfSubPart& subPart ) const
{
  int subPart_ = static_cast<int>( TDF::NoSubPart );
  TDF::TdfStatus status = static_cast<TDF::TdfStatus>(
    TdfAdvectionLink_upstreamPart( vData, &upstreamPartID, &subPart_ ) );
  subPart = static_cast<TDF::TdfSubPart>( subPart_ );
  return status;
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::setFlowRateValue
 */
/*!
 * \deprecated
 *   This function has been replaced by setFlowRate( TdfProperty )
 *
 * \brief  Sets the advection link flow rate as a value
 *
 * \param flowType  The flow rate type
 * \param flowRate  The flow rate value.  If the flow type is
 *                  TdfAdvectionLink::PercentUpstream, this flow rate
 *                  must be in the range [0 - 100].  Otherwise, this
 *                  flow rate must be >= 0.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setFlowRate()
 */
inline TDF::TdfStatus TdfAdvectionLink::setFlowRateValue( TdfFlowType flowType, float flowRate )
{
  return static_cast<TDF::TdfStatus>(
    TdfAdvectionLink_setFlowRateValue( vData,
                                       static_cast<TdfAdvectionLink::TdfFlowType>( flowType ),
                                       flowRate ) );
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::setFlowRateCurve
 */
/*!
 * \deprecated
 *   This function has been replaced by setFlowRate( TdfProperty )
 *
 * \brief  Sets the advection flow rate as a curve
 *
 * \param flowType         The flow rate type
 * \param flowRateCurveID  The flow rate curve ID.  To specify a curve,
 *                         the flow rate type must be either
 *                         TdfAdvectionLink::VolumeFlow or
 *                         TdfAdvectionLink::MassFlow.  The curve ID for
 *                         the appropriate curve type must be specified.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setFlowRate()
 */
inline TDF::TdfStatus TdfAdvectionLink::setFlowRateCurve( TdfFlowType flowType,
                                                          int flowRateCurveID )
{
  return static_cast<TDF::TdfStatus>(
    TdfAdvectionLink_setFlowRateCurve( vData,
                                       static_cast<TdfAdvectionLink::TdfFlowType>( flowType ),
                                       flowRateCurveID ) );
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::flowRateCurveUsed
 */
/*!
 * \deprecated
 *   This function has been replaced by flowRate( TdfProperty )
 *
 * \brief  Checks to see if the flow rate is specified as a curve
 *
 * \return  Returns true if the flow rate is specified as a curve,
 *          false otherwise.
 *
 * \sa  flowRate()
 */
inline bool TdfAdvectionLink::flowRateCurveUsed() const
{
  return TaiIntToBool( TdfAdvectionLink_flowRateCurveUsed( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::flowRateValue
 */
/*!
 * \deprecated
 *   This function has been replaced by flowRate( TdfProperty )
 *
 * \brief  Retrieves the flow rate value
 *
 *  This function retrieves the value type flow rate if the flow rate was
 *  specified as a value.  If the flow rate was not specified as a value,
 *  this function will error out.  Use the
 *  TdfAdvectionLink::flowRateCurveUsed() function to determine whether a
 *  curve or a value is used by the advection link.
 *
 * \param flowRate  Return value.  The advection flow rate.  Units depend
 *                  upon the flow rate type:
 *                      <table>
 *                        <tr><td> TdfAdvectionLink::VolumeFlow </td>
 *                            <td> m<sup>3</sup>/s </td></tr>
 *                        <tr><td> TdfAdvectionLink::MassFlow </td>
 *                            <td> kg/s </td></tr>
 *                        <tr><td> TdfAdvectionLink::PercentUpstream </td>
 *                            <td> % </td></tr>
 *                      </table>
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  flowRate()
 * \sa  upstreamPart()
 */
inline TDF::TdfStatus TdfAdvectionLink::flowRateValue( float& flowRate ) const
{
  return static_cast<TDF::TdfStatus>( TdfAdvectionLink_flowRateValue( vData, &flowRate ) );
}

/*----------------------------------------------------------------------
 *  TdfAdvectionLink::flowRateCurve
 */
/*!
 * \deprecated
 *   This function has been replaced by flowRate( TdfProperty )
 *
 * \brief  Retrieves the flow rate curve ID.
 *
 *  This function retrieves the curve type flow rate if the flow rate was
 *  specified as a curve.  If the flow rate was not specified as a curve,
 *  this function will error out.  Use the
 *  TdfAdvectionLink::flowRateCurveUsed() function to determine whether a
 *  curve or a value is used by the advection link.
 *
 *   \param flowRateCurve  Return value.  The curve ID of the curve used to
 *                         specify the advection flow rate.  The curve type
 *                         depends upon the flow rate type:
 *                    <table>
 *                      <tr><td> TdfAdvectionLink::VolumeFlow </td>
 *                          <td> TDF::VolumeFlowCurve </td></tr>
 *                      <tr><td> TdfAdvectionLink::MassFlow </td>
 *                          <td> TDF::MassFlowCurve </td></tr>
 *                      <tr><td> TdfAdvectionLink::PercentUpstream </td>
 *                          <td> Curve Not Supported </td></tr>
 *                    </table>
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \sa  flowRate()
 * \sa  upstreamPart()
 */
inline TDF::TdfStatus TdfAdvectionLink::flowRateCurve( int& flowRateCurve ) const
{
  return static_cast<TDF::TdfStatus>( TdfAdvectionLink_flowRateCurve( vData, &flowRateCurve ) );
}

inline void TdfAdvectionLink::setInternalData( const AdvectionLink& link )
{
  TdfAdvectionLink_setInternalData( vData, &link );
}

inline const AdvectionLink& TdfAdvectionLink::internalData() const
{
  return *TdfAdvectionLink_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_ADVECTION_LINK_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

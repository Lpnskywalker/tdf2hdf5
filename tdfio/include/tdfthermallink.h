/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfthermallink.h
 *  \brief Definition of TdfThermalLink class.
 *
 */
/*--------------------------------------------------------------------
  Copyright (C)  2004  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_THERMAL_LINK_H
#  define TAI_TDF_THERMAL_LINK_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfglobal.h"
#  include "tdfthermallink-wrapper.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class ThermalLinkItem;
class TdfThermalLinkInternal;

/*!
 * \class TdfThermalLink
 * \brief Data class that stores a single thermal link
 *
 *  This class stores information to describe a single thermal link.  The
 *  TdfIO class stores a list of thermal links.
 *
 *  What is a Thermal Link?
 *    Before answering this it is important to understand how a thermal model
 *    is created.  For each element, there are 1, 2, 4, or more thermal nodes
 *    created based on the part's type.
 *
 *    There is conduction, convection, radiation, and advection occuring
 *    between all the nodes in the system.  A thermal link is a general link
 *    betweeen two nodes.  Conduction, convection radiation, and advection
 *    are all thermal links.
 *
 *    Thermal links can be used to "thermally" connect two pieces of geometry.
 *    This connection may be modeling a spot weld between two surfaces or a
 *    contact resistance at an edge.  The benefit of thermal links is that
 *    they are arbitrary links and the user has control of the link's value.
 */
class TdfThermalLink : public TDF
{
public:
  TdfThermalLink();
  ~TdfThermalLink();
  TdfThermalLink( const TdfThermalLink& src );
  TdfThermalLink& operator=( const TdfThermalLink& src );

  friend bool operator==( const TdfThermalLink& lhs, const TdfThermalLink& rhs );
  friend bool operator!=( const TdfThermalLink& lhs, const TdfThermalLink& rhs );

  enum TdfEndType { Element, Part };
  enum TdfLinkType { Conductor, ConvectionH, FaceToFace };
  enum TdfAreaType { ElementArea, AreaValue };

  TdfStatus setFirstLinkEnd( TdfEndType type, int id, TDF::TdfFace face );
  TdfStatus setSecondLinkEnd( TdfEndType type, int id, TDF::TdfFace face );
  TdfStatus setLinkValue( TdfLinkType linkType, float value );
  TdfStatus setAreaValue( TdfAreaType areaType, float area );
  TdfStatus setPercentContactEnabled( bool isEnabled, float percent );

  TdfStatus firstLinkEnd( TdfEndType& type, int& id, TDF::TdfFace& face ) const;
  TdfStatus secondLinkEnd( TdfEndType& type, int& id, TDF::TdfFace& face ) const;
  TdfStatus linkValue( TdfLinkType& linkType, float& value ) const;
  TdfStatus areaValue( TdfAreaType& areaType, float& area ) const;
  TdfStatus percentContactEnabled( bool& isEnabled, float& percent ) const;

  void setOffsetDistance( float distance );
  float offsetDistance() const;

  // Deprecated functions
  TdfStatus setFirstElement( int elementID, TDF::TdfFace face );
  TdfStatus setSecondElement( int elementID, TDF::TdfFace face );
  TdfStatus firstElement( int& elementID, TDF::TdfFace& face ) const;
  TdfStatus secondElement( int& elementID, TDF::TdfFace& face ) const;
  // End deprecated functions


private:
  TdfThermalLinkInternal* vData;

  friend class TdfIO;
  friend class TdfTest;

  void setInternalData( const ThermalLinkItem& thermalLink );
  const ThermalLinkItem& internalData() const;
};

/*!
 * \enum TdfThermalLink::TdfEndType
 *
 *  Enumerated type used to indicate how the end of the thermal link
 *  is specified.
 */
/*!
 * \var TdfThermalLink::TdfEndType TdfThermalLink::Element
 *
 *  Used to indicate that the end of the thermal link is connected to
 *  a geometric element.
 */
/*!
 * \var TdfThermalLink::TdfEndType TdfThermalLink::Part
 *
 *  Used to indicate that the end of the thermal link is connected to
 *  a TdfPart.  This option is required when connecting the thermal
 *  link to a geometryless entity.
 */

/*!
 * \enum TdfThermalLink::TdfLinkType
 *
 *  Enumerated type used to specify the type of thermal link that is
 *  being created.
 */
/*!
 * \var TdfThermalLink::TdfLinkType  TdfThermalLink::Conductor
 *
 *  Used to indicate that a conductor value is being specified for the
 *  thermal link.  The units for a conductor are W/K.
 *
 *  <pre>
 *    Thermal Link Value = (conductor value)
 *  </pre>
 */
/*!
 * \var TdfThermalLink::TdfLinkType  TdfThermalLink::ConvectionH
 *
 *  Used to indicate that a convection coefficient value is being specified
 *  for the thermal link.  The units for a convection coefficient are
 *  W/m<sup>2</sup>-K.
 *
 *  If a convection coefficient is specified, the area is used to determine the
 *  final value of the thermal link.
 *  <pre>
 *    Thermal Link Value = (convection coefficient) * (area)
 *  </pre>
 */
/*!
 * \var TdfThermalLink::TdfLinkType  TdfThermalLink::FaceToFace
 *
 *  Used to indicate that a face-to-face link, where parts or elements that
 *  face other geometry within a certain distance are linked.
 */

/*!
 * \enum TdfThermalLink::TdfAreaType
 *
 *  Enumerated type used to specify the technique for calculating the
 *  area of the thermal link.
 */
/*!
 * \var TdfThermalLink::TdfAreaType  TdfThermalLink::ElementArea
 *
 *  Used to indicate that the link area will be the smallest of the first
 *  or second element areas.
 *
 *  With this setting, the link's area value is not used.
 */
/*!
 * \var TdfThermalLink::TdfAreaType  TdfThermalLink::AreaValue
 *
 *  Used to indicate that a used specified are is being specified for the
 *  thermal link area.  The units for area are m².
 *
 *  The area value is only used if the link type is TdfThermalLink::ConvectionH.
 */

/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfThermalLink::TdfThermalLink
 */
/*!
 * \brief  Default constructor
 *
 *  Creates a TdfThermalLink with the following default settings:
 *  \verbatim
      First Element ID         TDF::InvalidID
      First Element Face       TDF::Front
      Second Element ID        TDF::InvalidID
      Second Element Face      TDF::Front
      Link Type                TdfThermalLink::Conductor
      Conductor Value          0.0 W/K
      Area Type                TdfThermalLink::ElementArea
      Area Value               0.0 m^2
    \endverbatim
 *
 *  This class is used to describe a single thermal link.
 *
 * \sa  TdfThermalLink(const TdfThermalLink &), ~TdfThermalLink()
 */
inline TdfThermalLink::TdfThermalLink()
{
  vData = TdfThermalLink_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::~TdfThermalLink
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfThermalLink(), TdfThermalLink(const TdfThermalLink &)
 */
inline TdfThermalLink::~TdfThermalLink()
{
  TdfThermalLink_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::TdfThermalLink
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a TdfThermalLink that is a copy of another thermal link
 *
 * \param src  TdfThermalLink to copy data from
 *
 * \sa  TdfThermalLink(), ~TdfThermalLink(), operator=()
 */
inline TdfThermalLink::TdfThermalLink( const TdfThermalLink& src )
{
  vData = TdfThermalLink_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfThermalLink to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfThermalLink(const TdfThermalLink &)
 */
inline TdfThermalLink& TdfThermalLink::operator=( const TdfThermalLink& src )
{
  TdfThermalLink_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfThermalLink
 * \brief   Equality operator
 *
 *  Checks to see if the two specified instances of the class are identical
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the two instances are identical, false otherwise
 *
 * \sa  operator!=()
 */
inline bool operator==( const TdfThermalLink& lhs, const TdfThermalLink& rhs )
{
  return TaiIntToBool( TdfThermalLink_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfThermalLink
 * \brief   Inequality operator
 *
 *  Checks to see if the two specified instances of the class are different
 *
 * \param lhs  Instance of class on left hand side of operator
 * \param rhs  Instance of class on right hand side of operator
 *
 * \return  Returns true if the two instances are different, false otherwise
 *
 * \sa  operator==()
 */
inline bool operator!=( const TdfThermalLink& lhs, const TdfThermalLink& rhs )
{
  return TaiIntToBool( TdfThermalLink_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::setFirstLinkEnd
 */
/*!
 * \brief  Sets the first endpoint of the thermal link
 *
 *  This function sets the thermal link's endpoint.
 *
 * \param type  Type of end that is being specified
 * \param id    Id of the element or part that is the end of the link
 * \param face  Face of the element or part that is the end of the link
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  firstLinkEnd(), setSecondLinkEnd()
 */
inline TDF::TdfStatus TdfThermalLink::setFirstLinkEnd( TdfEndType type, int id, TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfThermalLink_setFirstLinkEnd( vData, type, id, face ) );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::setSecondLinkEnd
 */
/*!
 * \brief  Sets the second endpoint of the thermal link
 *
 *  This function sets the thermal link's endpoint.
 *
 * \param type  Type of end that is being specified
 * \param id    Id of the element or part that is the end of the link
 * \param face  Face of the element or part that is the end of the link
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  secondLinkEnd(), setFirstLinkEnd()
 */
inline TDF::TdfStatus TdfThermalLink::setSecondLinkEnd( TdfEndType type, int id, TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfThermalLink_setSecondLinkEnd( vData, type, id, face ) );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::setLinkValue()
 */
/*!
 * \brief Sets the thermal link's type and conductor/convection value.
 *
 *   This function sets the thermal link's type and value.  The type can be
 *   either:
 *    - TdfThermalLink::Conductor:
 *       This type of link specifies the link's value directly.  This value is
 *       constant and is independent of the elements at the link's ends. This
 *       conductor value input is in W/K units.
 *
 *    - TdfThermalLink::ConvectionH:
 *       This type of link specifies the link's value indirectly.  The link's
 *       value depends on the links area value. This convection coefficient
 *       value input is in W/m^2-K. The area value has 2 options:
 *
 *    - TdfThermalLink::ElementArea:
 *       This option for the link's area applies the smallest element
 *       area to the conductors value.  The following equation determines
 *       the conductors value:
 *           (Conductor value) = (Convection H) * (Element Area)
 *
 *    - TdfThermalLink::AreaValue:
 *       This option for the link's area applies a specified area.  This
 *       value can be independent of the elements at the ends of the
 *       thermal link.  The following equation determines the conductors
 *       value:
 *           (Conductor value) = (Convection H) * (Specified Area)
 *
 *    - TdfThermalLink::FaceToFace:
 *        This type of link specifies a face-to-face thermal link. The contact
 *        resistance value input is in m^2-K/W
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  linkValue(), setAreaValue()
 */
inline TDF::TdfStatus TdfThermalLink::setLinkValue( TdfLinkType linkType, float value )
{
  return static_cast<TDF::TdfStatus>( TdfThermalLink_setLinkValue( vData, linkType, value ) );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::setAreaValue()
 */
/*!
 * \brief Sets the thermal link's area and area type.
 *
 *   This function is NOT needed or used if the TdfThermalLink::TdfLinkType is
 *   TdfThermalLink::Conductor since the conductor value doesn't require an
 *   area value.
 *
 *   This function is ONLY needed and used if the TdfThermalLink::TdfLinkType is
 *   TdfThermalLink::ConvectionH since the convection coefficient value needes
 *   an area value.
 *
 *   The area units are in m^2.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  areaValue(), setLinkType()
 */
inline TDF::TdfStatus TdfThermalLink::setAreaValue( TdfAreaType areaType, float area )
{
  return static_cast<TDF::TdfStatus>( TdfThermalLink_setAreaValue( vData, areaType, area ) );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::setPercentContactEnabled
 */
/*!
 * \brief Sets the percentContactArea flag and percentContactArea value
 *
 *  When there is a FaceToFace link, the user can specify whether the
 *  link is between solid materials or porous materials by setting
 *  the percentContactArea to be less than 100%. This is used only for the
 *  FaceToFace links. Users can set the percent for other links, but it
 *  will not be used.
 *
 * \param isEnabled   True if using percent for contact area, false otherwise
 * \param percent     Percent of link area that is in contact (0.0-100.0)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa percentContactEnabled()
 */
inline TDF::TdfStatus TdfThermalLink::setPercentContactEnabled( bool isEnabled, float percent )
{
  return static_cast<TDF::TdfStatus>(
    TdfThermalLink_setPercentContactEnabled( vData, TaiBoolToInt( isEnabled ), percent ) );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::firstLinkEnd
 */
/*!
 * \brief Retrieves the first endpoint of the thermal link
 *
 * This function retrieves the endpoint specification for the first link end
 *
 * \if CppDoc
 *   \param type  Return value.  Type of endpoint for the link.
 *   \param id    Return value.  Id of the element or part that is the link's endpoint.
 *   \param face  Return value.  Face of the element or part that the link is
 *                connected to.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [type, id, face]
 *           - type: Type of endpoint for the link.
 *           - id:   Id of the element or part that is the link's endpoint.
 *           - face: Face of the element or part that the link is
 *                   connected to.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setFirstLinkEnd(), secondLinkEnd()
 */
inline TDF::TdfStatus TdfThermalLink::firstLinkEnd( TdfEndType& type,
                                                    int& id,
                                                    TDF::TdfFace& face ) const
{
  int getType = 0;
  int getFace = 0;
  int status = TdfThermalLink_firstLinkEnd( vData, &getType, &id, &getFace );
  type = static_cast<TdfEndType>( getType );
  face = static_cast<TDF::TdfFace>( getFace );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::secondLinkEnd
 */
/*!
 * \brief Retrieves the second endpoint of the thermal link
 *
 * This function retrieves the endpoint specification for the second link end
 *
 * \if CppDoc
 *   \param type  Return value.  Type of endpoint for the link.
 *   \param id    Return value.  Id of the element or part that is the link's endpoint.
 *   \param face  Return value.  Face of the element or part that the link is
 *                connected to.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [type, id, face]
 *           - type: Type of endpoint for the link.
 *           - id:   Id of the element or part that is the link's endpoint.
 *           - face: Face of the element or part that the link is
 *                   connected to.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setSecondLinkEnd(), firstLinkEnd()
 */
inline TDF::TdfStatus TdfThermalLink::secondLinkEnd( TdfEndType& type,
                                                     int& id,
                                                     TDF::TdfFace& face ) const
{
  int getType = 0;
  int getFace = 0;
  int status = TdfThermalLink_secondLinkEnd( vData, &getType, &id, &getFace );
  type = static_cast<TdfEndType>( getType );
  face = static_cast<TDF::TdfFace>( getFace );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::linkValue()
 */
/*!
 * \brief Retrieves the thermal link's link value.
 *
 * \if CppDoc
 *   \param linkType  Return value.  Can be TdfThermalLink::Conductor,
 *                    TdfThermalLink::ConvectionH, or TdfThermalLink::FaceToFace.
 *   \param value     Return value.  Depending on the link type, the value will
 *                    either be the conductor value (W/K), the convection
 *                    coefficient (W/m^2-K), or the contact resistance (m^2-K/W).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [linktype, value]
 *           - linktype: Can be TdfThermalLink.Conductor,
 *                       TdfThermalLink.ConvectionH, or TdfThermalLink.FaceToFace.
 *           - value:    Depending on the link type, the value will
 *                       either be the conductor value (W/K), the convection
 *                       coefficient (W/m^2-K), or the contact resistance (m^2-K/W).
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setLinkValue()
 */
inline TDF::TdfStatus TdfThermalLink::linkValue( TdfLinkType& linkType, float& value ) const
{
  int getType = 0;
  int status = TdfThermalLink_linkValue( vData, &getType, &value );
  linkType = static_cast<TdfLinkType>( getType );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::areaValue()
 */
/*!
 * \brief  Retrieves the thermal link's area type and value.
 *
 * \if CppDoc
 *   \param areaType  Return value. Will be either TdfThermalLink::ElementArea
 *                    or TdfThermalLink::AreaValue.
 *   \param area      Return value.  If the area type is TdfThermalLink::ElementArea
 *                    the value will be unmodified. If the area type is
 *                    TdfThermalLink::AreaValue the value will be the link's area.
 *                    Units are in m^2.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [areaType, area]
 *           - areaType:  Will be either TdfThermalLink.ElementArea
 *                        or TdfThermalLink.AreaValue.
 *           - area:      If the area type is TdfThermalLink.ElementArea
 *                        the value will be unmodified. If the area type is
 *                        TdfThermalLink.AreaValue the value will be the link's area.
 *                        Units are in m^2.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setAreaValue()
 */
inline TDF::TdfStatus TdfThermalLink::areaValue( TdfAreaType& areaType, float& area ) const
{
  int getType = 0;
  int status = TdfThermalLink_areaValue( vData, &getType, &area );
  areaType = static_cast<TdfAreaType>( getType );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::percentContactEnabled
 */
/*!
 * \brief Retrieves the percentContactArea flag and percentContactArea value
 *
 *  This function returns whether a percentage is being used for the area
 *  of contact for the link and the value of the percentage.
 *
 * \if CppDoc
 *   \param isEnabled   True if percentage being used, false otherwise.
 *   \param percent     Percent of link area that is in contact (0.0-100.0).
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [isEnabled, percent]
 *           - isEnabled: True if percentage being used, False otherwise.
 *           - percent:   Percent of link area that is in contact (0.0-100.0).
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setPercentContactEnabled()
 */
inline TDF::TdfStatus TdfThermalLink::percentContactEnabled( bool& isEnabled, float& percent ) const
{
  int isEnabledP = 0;
  int status = TdfThermalLink_percentContactEnabled( vData, &isEnabledP, &percent );
  isEnabled = TaiIntToBool( isEnabledP );
  return static_cast<TDF::TdfStatus>( status );
}

/*---------------------------------------------------------------------
 *       TdfThermalLink::setOffsetDistance()
 */
/*!
 * \brief   Sets the offset distance for the face to face thermal link.
 *          This value is only useful for links of type
 *          \ref TdfThermalLink::FaceToFace.
 *
 * \param distance   The new offset distance, specified in meters.
 */
inline void TdfThermalLink::setOffsetDistance( float distance )
{
  TdfThermalLink_setOffsetDistance( vData, distance );
}

/*---------------------------------------------------------------------
 *       TdfThermalLink::offsetDistance()
 */
/*!
 * \brief   Returns the offset distance for the face to face thermal link.
 *          This value is only useful for links of type
 *          \ref TdfThermalLink::FaceToFace.
 *
 * \return    The offset distance, specified in meters.
 */
inline float TdfThermalLink::offsetDistance() const
{
  return TdfThermalLink_offsetDistance( vData );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::setFirstElement
 */
/*!
 * \brief  Sets the first element of the thermal link
 *
 * \deprecated
 *    This function has been replaced with setFirstLinkEnd()
 *
 *  This function sets the first element ID of the thermal link.  The first
 *  element ID is one end of the thermal link, the second element ID is the
 *  other end.
 *
 * \param elementID  Id of the element for the first end of the thermal link
 * \param face       Face of the element that the link is connected to
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setFirstLinkEnd()
 */
inline TDF::TdfStatus TdfThermalLink::setFirstElement( int elementID, TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfThermalLink_setFirstElement( vData, elementID, face ) );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::setSecondElement
 */
/*!
 * \brief  Sets the second element of the thermal link
 *
 * \deprecated
 *    This function has been replaced with setSecondLinkEnd()
 *
 *  This function sets the second element ID of the thermal link.  The second
 *  element ID is one end of the thermal link, the first element ID is the
 *  other end.
 *
 * \param elementID  Id of the element for the second end of the thermal link
 * \param face       Face of the element that the link is connected to
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  setSecondLinkEnd()
 */
inline TDF::TdfStatus TdfThermalLink::setSecondElement( int elementID, TDF::TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfThermalLink_setSecondElement( vData, elementID, face ) );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::firstElement
 */
/*!
 * \brief  Retrieves the first element ID of the thermal link
 *
 * \deprecated
 *    This function has been replaced with firstLinkEnd()
 *
 *  This function retrieves the first element ID of the thermal link.  The
 *  first element ID is one end of the thermal link, the second element ID
 *  is the other end.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  firstLinkEnd()
 */
inline TDF::TdfStatus TdfThermalLink::firstElement( int& elementID, TDF::TdfFace& face ) const
{
  int getFace = 0;
  int status = TdfThermalLink_firstElement( vData, &elementID, &getFace );
  face = static_cast<TDF::TdfFace>( getFace );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfThermalLink::secondElement
 */
/*!
 * \brief  Retrieves the second element ID of the thermal link
 *
 * \deprecated
 *    This function has been replaced with secondLinkEnd()
 *
 *  This function retrieves the second element ID of the thermal link.  The
 *  second element ID is one end of the thermal link, the first element ID
 *  is the other end.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  secondLinkEnd()
 */
inline TDF::TdfStatus TdfThermalLink::secondElement( int& elementID, TDF::TdfFace& face ) const
{
  int getFace = 0;
  int status = TdfThermalLink_secondElement( vData, &elementID, &getFace );
  face = static_cast<TDF::TdfFace>( getFace );
  return static_cast<TDF::TdfStatus>( status );
}

inline void TdfThermalLink::setInternalData( const ThermalLinkItem& thermalLink )
{
  TdfThermalLink_setInternalData( vData, &thermalLink );
}

inline const ThermalLinkItem& TdfThermalLink::internalData() const
{
  return *TdfThermalLink_internalData( vData );
}


/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_THERMAL_LINK_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

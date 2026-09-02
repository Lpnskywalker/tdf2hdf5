/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfwaterwash.h
 *  \brief Definition of TdfWaterWash class.
 *
 *  This file contains the definition of the TdfWaterWash class,
 *  which is a data class used to specify water wash parameters
 */
/*--------------------------------------------------------------------
  Copyright (C)  2004  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_WATER_WASH_H
#  define TAI_TDF_WATER_WASH_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

#  include "tdfadveclink.h"
#  include "tdfbase.h"
#  include "tdfwaterwash-wrapper.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TdfWaterWashInternal;
class WaterWashData;


/*!
 * \class TdfWaterWash
 * \brief Data class that stores water wash paramters
 *
 *  This class stores the water wash parameters for a single part.  The water
 *  wash can be enabled for a TDF::Standard or TDF::ThreeLayer part.
 */
class TdfWaterWash : public TDF
{
public:
  TdfWaterWash();
  ~TdfWaterWash();
  TdfWaterWash( const TdfWaterWash& src );
  TdfWaterWash& operator=( const TdfWaterWash& src );

  friend bool operator==( const TdfWaterWash& lhs, const TdfWaterWash& rhs );
  friend bool operator!=( const TdfWaterWash& lhs, const TdfWaterWash& rhs );

  TdfStatus setFlowWidth( float width );
  TdfStatus setMaterial( int materialID, TdfDataLocation dataLoc = UserDefined );
  TdfStatus setSurfaceCondition( int surfCondID );
  TdfStatus setPaint( int paintID );
  TdfStatus setInitialTemperature( bool bypassSS, float temperature );
  TdfStatus setImposedHeat( float heatRate );
  TdfStatus setImposedHeat( int heatCurveID );

  TdfStatus addAdvectionLink( const TdfAdvectionLink& link );
  TdfStatus removeAdvectionLink( int idx );
  TdfStatus changeAdvectionLink( int idx, const TdfAdvectionLink& link );

  TdfStatus flowWidth( float& width ) const;
  TdfStatus material( int& materialID, TdfDataLocation& dataLoc ) const;
  bool paintUsed() const;
  TdfStatus surfaceCondition( int& surfCondID ) const;
  TdfStatus paint( int& paintID ) const;
  bool bypassSteadyState() const;
  TdfStatus initialTemperature( float& temperature ) const;
  bool imposedHeatCurveUsed() const;
  TdfStatus imposedHeatValue( float& heat ) const;
  TdfStatus imposedHeatCurve( int& heatCurveID ) const;

  int advectionLinkCount() const;
  TdfStatus advectionLink( int idx, TdfAdvectionLink& link ) const;

private:
  TdfWaterWashInternal* vData;

  friend class TdfIO;
  friend class TdfTest;
  friend class TdfPart;

  void setInternalData( const WaterWashData& waterWash );
  const WaterWashData& internalData() const;
};


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfWaterWash::TdfWaterWash
 */
/*!
 * \brief  Default constructor
 *
 *  Creates a TdfWaterWash with the following default settings:
 *  \verbatim
      Flow Width                  1 m
      Material                    TDF::WaterMaterial
      Surface Condition           Default Surface
      Paint Used                  false
      Paint                       0
      Bypass Used                 false (Seed SS)
      Initial Temperature         20 C
      Heat Rate                   0 W
      Heat Rate Curve Used        false
      Advection Links             None
    \endverbatim
 *
 *  This class is used when water wash has been enabled for a TdfPart.
 *
 * \sa  TdfWaterWash(const TdfWaterWash &), ~TdfWaterWash(),
 *      TdfPart::setWaterWashData(), TdfPart::waterWashData()
 */
inline TdfWaterWash::TdfWaterWash()
{
  vData = TdfWaterWash_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::~TdfWaterWash
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfWaterWash(), TdfWaterWash(const TdfWaterWash &)
 */
inline TdfWaterWash::~TdfWaterWash()
{
  TdfWaterWash_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::TdfWaterWash
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a TdfWaterWash that is a copy of another water wash
 *
 * \param src  TdfWaterWash to copy data from
 *
 * \sa  TdfWaterWash(), ~TdfWaterWash(), operator=()
 */
inline TdfWaterWash::TdfWaterWash( const TdfWaterWash& src )
{
  vData = TdfWaterWash_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfWaterWash to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfWaterWash(const TdfWaterWash &)
 */
inline TdfWaterWash& TdfWaterWash::operator=( const TdfWaterWash& src )
{
  TdfWaterWash_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfWaterWash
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
inline bool operator==( const TdfWaterWash& lhs, const TdfWaterWash& rhs )
{
  return TaiIntToBool( TdfWaterWash_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfWaterWash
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
inline bool operator!=( const TdfWaterWash& lhs, const TdfWaterWash& rhs )
{
  return TaiIntToBool( TdfWaterWash_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::setFlowWidth
 */
/*!
 * \brief  Sets the flow width for the water wash
 *
 *  The flow width and the mass flow rate determine the mass of the water
 *  on the surface of the part.  If the mass flow rate doesn't change, the
 *  mass of water will increase as the flow width decreases.
 *
 * \param width   The flow width of the water wash, meters
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa flowWidth()
 */
inline TDF::TdfStatus TdfWaterWash::setFlowWidth( float width )
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_setFlowWidth( vData, width ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::setMaterial
 */
/*!
 * \brief  Sets the material for the water wash
 *
 *  The material for the water wash is the fluid material that is on the
 *  surface of the part.  The default value is TDF::WaterMaterial.
 *
 * \param materialID    Material ID for the material to assign
 * \param dataLoc       Indicates whether the material data is user defined
 *                      or built in.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 *   \sa material(), TdfIO::material(), TdfIO::validMaterialID()
 */
inline TDF::TdfStatus TdfWaterWash::setMaterial( int materialID, TdfDataLocation dataLoc )
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_setMaterial( vData, materialID, dataLoc ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::setSurfaceCondition
 */
/*!
 * \brief  Sets the surface condition for the water wash
 *
 *  The water wash surface condition is the surface property of the fluid
 *  that is on the part.  The default surface condition is the "Default
 *  Surface" surface condition.
 *
 * \param surfCondID    Surface condition ID for the water wash
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa surfaceCondition(), paintUsed(), TdfIO::surfaceCondition(),
 *     TdfIO::validSurfaceConditionID()
 */
inline TDF::TdfStatus TdfWaterWash::setSurfaceCondition( int surfCondID )
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_setSurfaceCondition( vData, surfCondID ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::setPaint
 */
/*!
 * \brief  Sets the paint for the water wash
 *
 *  The water wash paint is the surface property of the fluid that is
 *  on the part.  By default, a paint is NOT used the "Default Surface"
 *  surface condition is used.
 *
 * \param paintID    Paint ID for the water wash
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa paint(), paintUsed(), TdfIO::paint(), TdfIO::validPaintID()
 */
inline TDF::TdfStatus TdfWaterWash::setPaint( int paintID )
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_setPaint( vData, paintID ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::setInitialTemperature
 */
/*!
 * \brief  Sets the initial temperature of the water wash
 *
 *  The initial temperature is the first guess temperature used for the
 *  part at the start of the solution.  It can also be used to bypass the
 *  steady state solution for the entire part.  Bypassing the steady state
 *  solution must be done for an entire part, it cannot be done separately
 *  for the front and back sides of the same part.
 *
 *  This function will fail if the specified temperature is less than 0 Kelvin.
 *
 * \param bypassSS      Flag indicating whether the steady state solution
 *                      should be bypassed for this part.  If so, the
 *                      specified temperature will be used as the steady
 *                      state solution.
 * \param temperature   Initial (or bypass) temperature for the part, in
 *                      Kelvin.  This temperature must be greater than 0K.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  initialTemperature(), bypassSteadyState()
 */
inline TDF::TdfStatus TdfWaterWash::setInitialTemperature( bool bypassSS, float temperature )
{
  return static_cast<TDF::TdfStatus>(
    TdfWaterWash_setInitialTemperature( vData, TaiBoolToInt( bypassSS ), temperature ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::setImposedHeat
 */
/*!
 * \brief  Sets the imposed heat value for the water wash
 *
 *  The imposed heat for the water wash is the heat rate applied to the fluid
 *  on the part.  By default there is no heat applied to the fluid.
 *
 * \param heatRate   Heat rate applied to the water wash
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa imposedHeatValue(), imposedHeatCurveUsed()
 */
inline TDF::TdfStatus TdfWaterWash::setImposedHeat( float heatRate )
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_setImposedHeat( vData, heatRate ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::setImposedHeat
 */
/*!
 * \brief  Sets the imposed heat curve for the water wash
 *
 *  The imposed heat for the water wash is the heat rate applied to the fluid
 *  on the part.  By default there is no heat applied to the fluid.
 *
 * \param heatCurveID   Heat rate curve ID applied to the water wash
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa imposedHeatCurve(), imposedHeatCurveUsed(), TdfIO::validCurveID()
 */
inline TDF::TdfStatus TdfWaterWash::setImposedHeat( int heatCurveID )
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_setImposedHeat1( vData, heatCurveID ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::addAdvectionLink
 */
/*!
 * \brief  Adds an advection link to the water wash data
 *
 *  An advection link is a flow link to an upstream part.  The link
 *  specifies the upstream part and the flow rate of the fluid between
 *  the upstream part and the current part.
 *
 * \param link  The link to add to the part.  This link contains the
 *              upstream part ID and the flow rate specification.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  changeAdvectionLink(), removeAdvectionLink(), advectionLinkCount(),
 *      advectionLink()
 */
inline TDF::TdfStatus TdfWaterWash::addAdvectionLink( const TdfAdvectionLink& link )
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_addAdvectionLink( vData, link.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::removeAdvectionLink
 */
/*!
 * \brief  Removes the specified advection link from the part
 *
 *  This function will fail if the specified advection link index is invalid.
 *
 * \param idx  Index of the advection link.  This value must
 *             be >= 0 and less than the return value of advectionLinkCount().
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  addAdvectionLink(const TdfAdvectionLink &), changeAdvectionLink(),
 *      advectionLinkCount(), advectionLink()
 */
inline TDF::TdfStatus TdfWaterWash::removeAdvectionLink( int idx )
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_removeAdvectionLink( vData, idx ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::changeAdvectionLink
 */
/*!
 * \brief  Changes the specified advection link
 *
 *  This function changes the specified advection link.
 *
 * \param idx   Index of the advection link.  This value must be >= 0
 *              and less than the return value of advectionLinkCount().
 * \param link  Link data to replace the existing link with.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  addAdvectionLink(const TdfAdvectionLink &), removeAdvectionLink(),
 *      advectionLinkCount(), advectionLink()
 */
inline TDF::TdfStatus TdfWaterWash::changeAdvectionLink( int idx, const TdfAdvectionLink& link )
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_changeAdvectionLink( vData, idx, link.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::flowWidth
 */
/*!
 * \brief  Retrieves the flow width for the water wash
 *
 *  The flow width and the mass flow rate determine the mass of the water
 *  on the surface of the part.  If the mass flow rate doesn't change, the
 *  mass of water will increase as the flow width decreases.
 *
 * \if CppDoc
 *   \param width   Return value.  The flow width of the water wash, meters
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return  Returns the flow width of the water wash, meters.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setFlowWidth()
 */
inline TDF::TdfStatus TdfWaterWash::flowWidth( float& width ) const
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_flowWidth( vData, &width ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::material
 */
/*!
 * \brief  Retrieves the material for the water wash
 *
 *  The material for the water wash is the fluid material that is on the
 *  surface of the part.  The default value is TDF::WaterMaterial.
 *
 * \if CppDoc
 *   \param materialID    Return value.  Material ID for the material to assign
 *   \param dataLoc       Return value.  Indicates whether the material data is
 *                        user defined or built in.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return  Returns list [materialID, dataLoc]
 *           - materialID: Material ID for the material to assign
 *           - dataLoc: Indicates whether the material data is
 *                      user defined or built in.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setMaterial(), TdfIO::material(), TdfIO::validMaterialID()
 */
inline TDF::TdfStatus TdfWaterWash::material( int& materialID, TdfDataLocation& dataLoc ) const
{
  int getLoc = 0;
  int status = TdfWaterWash_material( vData, &materialID, &getLoc );
  dataLoc = static_cast<TDF::TdfDataLocation>( getLoc );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::paintUsed
 */
/*!
 * \brief  Retrieves whether a paint is used for the water wash
 *
 *  The paint for the water wash is used for the surface of the part if water
 *  is on the surface.
 *
 * \return  Returns true if a paint is used, false if a surface
 *          condition is used.
 *
 * \sa setPaint(), paint()
 */
inline bool TdfWaterWash::paintUsed() const
{
  return TaiIntToBool( TdfWaterWash_paintUsed( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::surfaceCondition
 */
/*!
 * \brief  Retrieves the surface condition for the water wash
 *
 *  The water wash surface condition is the surface property of the fluid
 *  that is on the part.  The default surface condition is the "Default
 *  Surface" surface condition.
 *
 * \if CppDoc
 *   \param surfCondID    Return value.  Surface condition ID for the water wash
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns surface condition ID for the water wash.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setSurfaceCondition(), paintUsed(), TdfIO::surfaceCondition(),
 *     TdfIO::validSurfaceConditionID()
 */
inline TDF::TdfStatus TdfWaterWash::surfaceCondition( int& surfCondID ) const
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_surfaceCondition( vData, &surfCondID ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::paint
 */
/*!
 * \brief  Retrieves the paint for the water wash
 *
 *  The water wash paint is the surface property of the fluid that is
 *  on the part.  By default, a paint is NOT used the "Default Surface"
 *  surface condition is used.
 *
 * \if CppDoc
 *   \param paintID    Return value.  Paint ID for the water wash
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns paint ID for the water wash.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setPaint(), paintUsed(), TdfIO::paint(), TdfIO::validPaintID()
 */
inline TDF::TdfStatus TdfWaterWash::paint( int& paintID ) const
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_paint( vData, &paintID ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::bypassSteadyState
 */
/*!
 * \brief  Checks to see if the part will bypass the steady state solution
 *
 * \return  Returns true if the part is set to bypass the steady state
 *          solution, false otherwise.
 *
 * \sa  setInitialTemperature(), initialTemperature()
 */
inline bool TdfWaterWash::bypassSteadyState() const
{
  return TaiIntToBool( TdfWaterWash_bypassSteadyState( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::initialTemperature
 */
/*!
 * \brief  Retrieves the initial temperature of the part
 *
 * \if CppDoc
 *   \param temperature  Return value.  The initial temperature of the part,
 *                       in Kelvin.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the initial temperature of the part, in Kelvin.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setInitialTemperature(), bypassSteadyState()
 */
inline TDF::TdfStatus TdfWaterWash::initialTemperature( float& temperature ) const
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_initialTemperature( vData, &temperature ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::imposedHeatCurveUsed
 */
/*!
 * \brief  Retrieves whether a curve is used for the imposed heat
 *         of the water wash
 *
 *  The imposed heat for the water wash is the heat rate applied to the fluid
 *  on the part.  By default there is no heat applied to the fluid.
 *
 * \return  Returns true if a curve is used,
 *          Returns false if a value is used
 *
 * \sa setImposedHeat(), imposedHeatValue(), imposedHeatCurve()
 */
inline bool TdfWaterWash::imposedHeatCurveUsed() const
{
  return TaiIntToBool( TdfWaterWash_imposedHeatCurveUsed( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::imposedHeatValue
 */
/*!
 * \brief  Retrieves the imposed heat value for the water wash
 *
 *  The imposed heat for the water wash is the heat rate applied to the fluid
 *  on the part.  By default there is no heat applied to the fluid.
 *
 * \if CppDoc
 *   \param heat   Return value.  Heat rate applied to the water wash, in Watts.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns heat rate applied to the water wash, in Watts.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setImposedHeat(), imposedHeatCurveUsed()
 */
inline TDF::TdfStatus TdfWaterWash::imposedHeatValue( float& heat ) const
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_imposedHeatValue( vData, &heat ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::imposedHeatCurve
 */
/*!
 * \brief  Retrieves the imposed heat curve for the water wash
 *
 *  The imposed heat for the water wash is the heat rate applied to the fluid
 *  on the part.  By default there is no heat applied to the fluid.
 *
 * \if CppDoc
 *   \param heatCurveID   Return value.  Heat rate curve ID applied to the
 *                        water wash.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns heat rate curve ID applied to the water wash.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setImposedHeat(), imposedHeatCurveUsed(), TdfIO::validCurveID()
 */
inline TDF::TdfStatus TdfWaterWash::imposedHeatCurve( int& heatCurveID ) const
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_imposedHeatCurve( vData, &heatCurveID ) );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::advectionLinkCount
 */
/*!
 * \brief  Retrieves the number of advection links connected to this part
 *
 * \return  Returns the number of advection links for this part
 *
 * \sa  advectionLink(), addAdvectionLink(const TdfAdvectionLink &),
 *      removeAdvectionLink(), changeAdvectionLink()
 */
inline int TdfWaterWash::advectionLinkCount() const
{
  return TdfWaterWash_advectionLinkCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfWaterWash::advectionLink
 */
/*!
 * \brief  Retrieves the indexed advection link from this part
 *
 *  This function retrieves the specified advection link from this part.
 *
 *  Here is an example of how all advection links in a part can be
 *  retrieved:
 * \if CppDoc
 * \verbatim
     TdfAdvectionLink link;
     int nLinks = tdfWaterWash.advectionLinkCount();
     for (int i = 0; i < nLinks; i++) {
       status = tdfWaterWash.advectionLink( i, link );
       if (status == TDF::Success) {
         // Do something with the link
       }
     }
    \endverbatim
 * \elseif PyDoc
 * \verbatim
     nLinks = tdfWaterWash.advectionLinkCount()
     for i in range( nLinks ):
       link = tdfWaterWash.advectionLink( i )
       # Do something with the link
    \endverbatim
 * \endif
 *
 * \param idx   Index of the link to retrieve
 *
 * \if CppDoc
 *   \param link  Return value.  The indexed advection link.  This value
 *                is invalid if the return value from this function is not
 *                TDF::Success.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the indexed advection link.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  advectionLinkCount(), addAdvectionLink(const TdfAdvectionLink &),
 *      changeAdvectionLink(), removeAdvectionLink()
 */
inline TDF::TdfStatus TdfWaterWash::advectionLink( int idx, TdfAdvectionLink& link ) const
{
  return static_cast<TDF::TdfStatus>( TdfWaterWash_advectionLink( vData, idx, link.vData ) );
}

inline void TdfWaterWash::setInternalData( const WaterWashData& waterWash )
{
  TdfWaterWash_setInternalData( vData, &waterWash );
}

inline const WaterWashData& TdfWaterWash::internalData() const
{
  return *TdfWaterWash_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_WATER_WASH_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

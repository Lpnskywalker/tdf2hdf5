// -*- mode: c++; -*-
/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdfstream.h
 *  \brief Definition of TdfStream class.
 *
 *  This file contains the declaration of the TdfStream class, which
 *  is a data class used to specify fluid stream parameters.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2005  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_STREAM_H
#  define TAI_STREAM_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfglobal.h"
#  include "tdfstream-wrapper.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/


/*--------------------------------------------------------------------
  public typedefs, class definitions, etc.
  --------------------------------------------------------------------*/
class TdfStreamInternal;
class FluidStreamPartData;

/*!
 * \class TdfStream
 * \brief Data class for specifying fluid stream part properties
 *
 *  Fluid stream type parts require additional properties that are not
 *  available in the standard TdfPart class.  The stream specific
 *  properties are specified using this class.
 *
 * \sa TdfPart, TdfTerrain, TdfEnginePart
 */
class TdfStream : public TDF
{
public:
  enum TdfBiasDatum {
    NoBiasDatum,
    None = NoBiasDatum,
    Inlet,
    Outlet,
    BothEnds,
    Center,
    NTdfBiasDatums
  };
  enum TdfStreamBoundaryFace { Front, Back, Both, NTdfBoundaryFaces };

  TdfStream();
  ~TdfStream();
  TdfStream( const TdfStream& src );
  TdfStream& operator=( const TdfStream& src );

  friend bool operator==( const TdfStream& lhs, const TdfStream& rhs );
  friend bool operator!=( const TdfStream& lhs, const TdfStream& rhs );

  TdfStatus setNumberOfNodes( int nodes );

  TdfStatus setInletPoint( float xCoord, float yCoord, float zCoord );
  TdfStatus setOutletPoint( float xCoord, float yCoord, float zCoord );

  TdfStatus setNodeBiasParameters( TdfBiasDatum biasDatum, float biasRatio );

  int numberOfNodes() const;

  TdfStatus inletPoint( float& xCoord, float& yCoord, float& zCoord ) const;
  TdfStatus outletPoint( float& xCoord, float& yCoord, float& zCoord ) const;

  TdfStatus nodeBiasParameters( TdfBiasDatum& datum, float& ratio ) const;

  TdfStatus addBoundaryPart( int partID, TdfStreamBoundaryFace face );
  TdfStatus removeBoundaryPart( int partID );
  TdfStatus removeAllBoundaryParts();
  int boundaryPartCount() const;

  TdfStatus boundaryPart( int idx, int& partID, TdfStreamBoundaryFace& face ) const;

private:
  void setInternalData( const FluidStreamPartData& stream );
  const FluidStreamPartData& internalData() const;

  TdfStreamInternal* vData;

  friend class TdfIO;
  friend class TdfTest;
  friend class TdfPart;
};

/*!
 *  \enum TdfStream::TdfBiasDatum
 *
 *  Enumerated value for specifying the datum location for the fluid
 *  node bias proportion value.
 */
/*!
 *  \var TdfStream::TdfBiasDatum TdfStream::NoBiasDatum
 *
 *  No bias datum specified.  This implies nodes will be evenly
 *  distributed between the inlet and outlet of a fluid stream.
 */
/*!
 *  \var TdfStream::TdfBiasDatum TdfStream::None
 *
 *   Same as TdfStream::NoBiasDatum.  This enumerated value is kept for backwards compatibility.
 *   Prefer to use TdfStream::NoBiasDatum.
 */
/*!
 *  \var TdfStream::TdfBiasDatum TdfStream::Inlet
 *
 *  Nodes will be biased toward the inlet.  More nodes will be located
 *  at the stream inlet in proportion to the outlet.  The ratio of
 *  nodes at the inlet to outlet is defined by the biasRatio parameter
 *  of TdfStream::setNodeBiasParameters().
 */
/*!
 *  \var TdfStream::TdfBiasDatum TdfStream::Outlet
 *
 *  Nodes will be biased toward the outlet.  More nodes will be located
 *  at the stream outlet in proportion to the outlet.  The ratio of
 *  nodes at the outlet to intlet is defined by the biasRatio parameter
 *  of TdfStream::setNodeBiasParameters().
 *
 */
/*!
 *  \var TdfStream::TdfBiasDatum TdfStream::BothEnds
 *
 *  Nodes will be biased toward the inlet and outlet.  More nodes will be
 *  located at the stream ends in proportion to the center.  The ratio of
 *  nodes at the ends to center is defined by the biasRatio parameter of
 *  TdfStream::setNodeBiasParameters().
 *
 */
/*!
 *  \var TdfStream::TdfBiasDatum TdfStream::Center
 *
 *  Nodes will be biased toward the center of the stream length.  More
 *  nodes will be located at the center  in proportion to the inlet and
 *  outlet.  The ratio of nodes at the center to the ends is defined by
 *  the biasRatio parameter of TdfStream::setNodeBiasParameters().
 *
 */

/*!
 *  \enum TdfStream::TdfStreamBoundaryFace
 *
 *  Enumerated value for specifying the face of the boundary part in
 *  contact with the fluid stream.
 */
/*!
 *  \var TdfStream::TdfStreamBoundaryFace TdfStream::Front
 *
 *  The front face of the part bounds the fluild stream.
 *
 */
/*!
 *  \var TdfStream::TdfStreamBoundaryFace TdfStream::Back
 *
 *  The front face of the part bounds the fluild stream.
 *
 */
/*!
 *  \var TdfStream::TdfStreamBoundaryFace TdfStream::Back
 *
 *  Both the front and back faces of the part bound the fluild stream.
 *
 */

/*--------------------------------------------------------------------
  inline function definitions
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfStream::TdfStream
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor creates an instance of a TdfStream with the
 *  following default parameters:
 *  \verbatim
      Number of Nodes   2
      Inlet X           0
      Inlet Y           0
      Inlet Z           0
      Outlet X          0
      Outlet Y          0
      Outlet Z          0
      Node Bias Datum   None
      Node Bias Ratio   1.0f
    \endverbatim
 *
 * \sa  TdfStream(const TdfStream &), ~TdfStream(),
 *      TdfPart::setStreamData(), TdfPart::streamData()
 */
inline TdfStream::TdfStream()
{
  vData = TdfStream_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfStream::~TdfStream()
 */
/*!
 * \brief  Default Destructor
 *
 * \sa  TdfStream(), TdfStream(const TdfStream &)
 */
inline TdfStream::~TdfStream()
{
  TdfStream_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfStream::TdfStream(const TdfStream &src)
 */
/*!
 * \brief  Copy Constructor
 *
 *  Creates a new instance of a TdfStream that is a copy of an existing
 *  TdfStream.
 *
 * \param src  TdfStream instance to copy data from
 *
 * \sa  TdfStream(), ~TdfStream(), operator=()
 */
inline TdfStream::TdfStream( const TdfStream& src )
{
  vData = TdfStream_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfStream& TdfStream::operator= (const TdfStream &src)
 */
/*!
 * \brief  Assignment Operator
 *
 * \param src  TdfStream instance to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfStream(const TdfStream &)
 */
inline TdfStream& TdfStream::operator=( const TdfStream& src )
{
  TdfStream_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfStream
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
inline bool operator==( const TdfStream& lhs, const TdfStream& rhs )
{
  return TaiIntToBool( TdfStream_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfStream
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
inline bool operator!=( const TdfStream& lhs, const TdfStream& rhs )
{
  return TaiIntToBool( TdfStream_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfStream::setNumberOfNodes( int nodes )
 */
/*!
 * \brief  Sets the maximum number of nodes in a stream
 *
 *  This function sets the maximum number of nodes in a stream part.
 *
 * \param nodes  The maximum number of nodes including the inlet and outlet.
 *               The actual number of nodes generated may be less than this
 *               value.  This value must be greater than or equal to 2.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  numberOfNodes()
 */
inline TDF::TdfStatus TdfStream::setNumberOfNodes( int nodes )
{
  return static_cast<TDF::TdfStatus>( TdfStream_setNumberOfNodes( vData, nodes ) );
}

/*----------------------------------------------------------------------
 *  TdfStream::setInletPoint()
 */
/*!
 * \brief  Sets the inlet point for a fluid stream part by using the Cartesian
 *         coordinate system.
 *
 * \param xCoord  The x coordinate of the point in space at which the inlet
 *                will be set.
 * \param yCoord  The y coordinate of the point in space at which the inlet
 *                will be set.
 * \param zCoord  The z coordinate of the point in space at which the inlet
 *                will be set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  inletPoint(), setOutletPoint()
 */
inline TDF::TdfStatus TdfStream::setInletPoint( float xCoord, float yCoord, float zCoord )
{
  return static_cast<TDF::TdfStatus>( TdfStream_setInletPoint( vData, xCoord, yCoord, zCoord ) );
}

/*----------------------------------------------------------------------
 *  TdfStream::setOutletPoint()
 */
/*!
 * \brief  Sets the outlet point for a fluid stream part by using the Cartesian
 *         coordinate system.
 *
 * \param xCoord  The x coordinate of the point in space at which the outlet
 *                will be set.
 * \param yCoord  The y coordinate of the point in space at which the outlet
 *                will be set.
 * \param zCoord  The z coordinate of the point in space at which the outlet
 *                will be set.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  outletPoint(), setInletPoint()
 */
inline TDF::TdfStatus TdfStream::setOutletPoint( float xCoord, float yCoord, float zCoord )
{
  return static_cast<TDF::TdfStatus>( TdfStream_setOutletPoint( vData, xCoord, yCoord, zCoord ) );
}

/*----------------------------------------------------------------------
 *  TdfStream::setNodeBiasParameters()
 */
/*!
 * \brief  Sets the parameters used to define stream node biasing.
 *
 *  This function sets the parameters used to determine how nodes in a
 *  stream are spaced between the inlet and outlet.  The node bias ratio
 *  is the proportion of nodes at the specified datum to the nodes at
 *  the opposite datum.  For example, assuming a datum of
 *  TdfBiasDatum::Inlet and a proportion of 2.0 will produce two times
 *  as many nodes at the inlet as compared to the outlet.
 *
 * \param biasDatum  The reference datum used to define the proportion
 *                   of nodes.
 * \param biasRatio  The number of nodes at the specified datum point
 *                   divided by the number of nodes at the opposite
 *                   datum.  This value must be greater than zero.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  nodeBiasParameters()
 */
inline TDF::TdfStatus TdfStream::setNodeBiasParameters( TdfBiasDatum biasDatum, float biasRatio )
{
  return static_cast<TDF::TdfStatus>(
    TdfStream_setNodeBiasParameters( vData, biasDatum, biasRatio ) );
}

/*----------------------------------------------------------------------
 *  TdfStream::numberOfNodes()
 */
/*!
 * \brief  Retrieves the total number of nodes in a stream.
 *
 * \return  The maximum number of nodes including the inlet and outlet.
 *          The actual number of nodes generated may be less than this value.
 *
 * \sa  setNumberOfNodes()
 */
inline int TdfStream::numberOfNodes() const
{
  return TdfStream_numberOfNodes( vData );
}

/*----------------------------------------------------------------------
 *  TdfStream::inletPoint()
 */
/*!
 * \brief  This function retrieves the X, Y, Z coordinate that the fluid
 *         stream's inlet point is located at.
 *
 * \if CppDoc
 *   \param xCoord  Return value.  X coordinate of the fluid stream's inlet point.
 *   \param yCoord  Return value.  Y coordinate of the fluid stream's inlet point.
 *   \param zCoord  Return value.  Z coordinate of the fluid stream's inlet point.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return  Returns list [xCoord, yCoord, zCoord]
 *            - xCoord: X coordinate of the fluid stream's inlet point.
 *            - yCoord: Y coordinate of the fluid stream's inlet point.
 *            - zCoord: Z coordinate of the fluid stream's inlet point.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setInletPoint(), outletPoint()
 */
inline TDF::TdfStatus TdfStream::inletPoint( float& xCoord, float& yCoord, float& zCoord ) const
{
  return static_cast<TDF::TdfStatus>( TdfStream_inletPoint( vData, &xCoord, &yCoord, &zCoord ) );
}

/*----------------------------------------------------------------------
 *  TdfStream::outletPoint()
 */
/*!
 * \brief  This function retrieves the X, Y, Z coordinate that the fluid
 *         stream's outlet point is located at.
 *
 * \if CppDoc
 *   \param xCoord  Return value.  X coordinate of the fluid stream's outlet point.
 *   \param yCoord  Return value.  Y coordinate of the fluid stream's outlet point.
 *   \param zCoord  Return value.  Z coordinate of the fluid stream's outlet point.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [xCoord, yCoord, zCoord]
 *           - xCoord: X coordinate of the fluid stream's outlet point.
 *           - yCoord: Y coordinate of the fluid stream's outlet point.
 *           - zCoord: Z coordinate of the fluid stream's outlet point.
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa setOutletPoint(), inletPoint()
 */
inline TDF::TdfStatus TdfStream::outletPoint( float& xCoord, float& yCoord, float& zCoord ) const
{
  return static_cast<TDF::TdfStatus>( TdfStream_outletPoint( vData, &xCoord, &yCoord, &zCoord ) );
}

/*----------------------------------------------------------------------
 *  TdfStream::nodeBiasParameters()
 */
/*!
 * \brief  Retrieves the node biasing parameters
 *
 *  This function retrieves the parameters used to determine how nodes
 *  in a stream are spaced between the inlet and outlet.  The node bias
 *  ratio is the proportion of nodes at the specified datum to the nodes
 *  at the opposite datum.  For example, assuming a datum of
 *  TdfBiasDatum::Inlet and a proportion of 2.0 will produce two times
 *  as many nodes at the inlet as compared to the outlet.
 *
 * \if CppDoc
 *   \param datum  Return value.  The reference datum used to define
 *                 the proportion of nodes.
 *   \param ratio  Return value.  The number of nodes at the specified
 *                 datum point divided by the number of nodes at the
 *                 opposite datum.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [datum, ratio]
 *           - datum: The reference datum used to define
 *                    the proportion of nodes.
 *           - ratio: The number of nodes at the specified
 *                    datum point divided by the number of nodes at the
 *                    opposite datum.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  setNodeBiasParameters()
 */
inline TDF::TdfStatus TdfStream::nodeBiasParameters( TdfBiasDatum& datum, float& ratio ) const
{
  int getDatum = 0;
  int status = TdfStream_nodeBiasParameters( vData, &getDatum, &ratio );
  datum = static_cast<TdfBiasDatum>( getDatum );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfStream::addBoundaryPart()
 */
/*!
 * \brief  Adds a part face to the list of boundaries
 *
 *  This function adds a part number and face to the list of stream
 *  boundaries.  The specified part face is assumed to contact the
 *  fluid material comprising the stream.
 *
 * \par NOTE
 *   The part faces in the boundary list must have their convection
 *   type set to TdfPart::FluidStream to participate in convective heat
 *   transfer with the stream.  In addition, they must have their
 *   h-coefficient set to TDF::CalculatedDataType to calculate the
 *   convection coefficient using the internal duct flow library.
 *
 * \param partID  ID of the part bounding the stream.
 * \param face    Face in contact with the stream fluid.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa boundaryPart(), removeBoundaryPart(), removeAllBoundaryParts()
 */
inline TDF::TdfStatus TdfStream::addBoundaryPart( int partID, TdfStreamBoundaryFace face )
{
  return static_cast<TDF::TdfStatus>( TdfStream_addBoundaryPart( vData, partID, face ) );
}

/*----------------------------------------------------------------------
 *  TdfStream::removeBoundaryPart()
 */
/*!
 * \brief  Removes the specified part from the stream boundary list
 *
 * \param partID  The ID number of the part to be removed.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa removeAllBoundaryParts(), addBoundaryPart()
 */
inline TDF::TdfStatus TdfStream::removeBoundaryPart( int partID )
{
  return static_cast<TDF::TdfStatus>( TdfStream_removeBoundaryPart( vData, partID ) );
}

/*----------------------------------------------------------------------
 *  TdfStream::removeAllBoundaryParts()
 */
/*!
 * \brief  Removes all stream boundary parts
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa removeBoundaryPart(), addBoundaryPart(), boundaryPart()
 */
inline TDF::TdfStatus TdfStream::removeAllBoundaryParts()
{
  return static_cast<TDF::TdfStatus>( TdfStream_removeAllBoundaryParts( vData ) );
}

/*----------------------------------------------------------------------
 *  boundaryPartCount()
 */
/*!
 * \brief  Retrieves the number of bounding parts
 *
 * \return  Returns the number of part faces bounding a stream.
 */
inline int TdfStream::boundaryPartCount() const
{
  return TdfStream_boundaryPartCount( vData );
}

/*----------------------------------------------------------------------
 *  boundaryPart()
 */
/*!
 * \brief  Retrieves the stream boundary part face.
 *
 *  This function retrieves the stream bounding part number and face using
 *  from the array of boundaries.
 *
 * \par NOTE
 *   The part faces in the boundary list must have their convection
 *   type set to TdfPart::FluidStream to participate in convective heat
 *   transfer with the stream.  In addition, they must have their
 *   h-coefficient set to TDF::CalculatedDataType to calculate the
 *   convection coefficient using the internal duct flow library.
 *
 * \param idx  An index into the array of stream boundaries.  This
 *             value must be >=0 and less than the return value of
 *             boundaryPartCount().
 *
 * \if CppDoc
 *   \param partID  Return value.  The corresponding bounding part ID.
 *   \param face    Return value.  The corresponding bounding part face,
 *                  TdfStream::TdfStreamBoundaryFace.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [partID, face]
 *           - partID: The corresponding bounding part ID.
 *           - face:   The corresponding bounding part face, TdfStream::TdfStreamBoundaryFace.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 * \sa  boundaryPartCount(), addBoundaryPart(), removeBoundaryPart()
 */
inline TDF::TdfStatus TdfStream::boundaryPart( int idx,
                                               int& partID,
                                               TdfStreamBoundaryFace& face ) const
{
  int getFace = 0;
  int status = TdfStream_boundaryPart( vData, idx, &partID, &getFace );
  face = static_cast<TdfStreamBoundaryFace>( getFace );
  return static_cast<TDF::TdfStatus>( status );
}

inline void TdfStream::setInternalData( const FluidStreamPartData& stream )
{
  TdfStream_setInternalData( vData, &stream );
}

inline const FluidStreamPartData& TdfStream::internalData() const
{
  return *TdfStream_internalData( vData );
}

/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put Anything beyond the #ifndef TAI_STREAM_H #endif
  --------------------------------------------------------------------*/

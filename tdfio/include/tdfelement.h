/** @addtogroup modelgroup Model Functions
 *
 *  The Model functions provide routines to add, modify, and query
 *  for information on elements and parts defined in the current model.
 *
 *  @{
 */

/*!
 *  \file  tdfelement.h
 *  \brief Definition of TdfElement class.
 *
 *  This file contains the definition of the TdfElement
 *  class, which is a data class needed for setting/retrieving element
 *  data to/from the Tdf file.
 */
/*--------------------------------------------------------------------
  Copyright (C)  2000  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_ELEMENT_H
#  define TAI_TDF_ELEMENT_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfglobal.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfelement-wrapper.h"

/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  forward references
  --------------------------------------------------------------------*/
class TdfElementInternal;
struct ElemStruct;
struct SNEData;
class ElementBC;
class ElementOverrideFloatRecords;

/*!
 * \class TdfElement
 * \brief Data class for setting/retrieving element data from Tdf file
 *
 *  This data class contains all the information needed for accessing
 *  information about a single geometry element in the Tdf file.
 */
class TdfElement : public TDF
{
public:
  TdfElement();
  TdfElement( const TdfElement& src );
  ~TdfElement();
  TdfElement& operator=( const TdfElement& src );

  enum TdfElementType { Shell, Volume };
  static const char* elementTypeDescription( TdfElementType type );

  TdfStatus setVertices( int vert1ID, int vert2ID, int vert3ID );
  TdfStatus setVertices( int vert1ID, int vert2ID, int vert3ID, int vert4ID );
  TdfStatus setVertexList( const int* vertices, int nVert );
  TdfStatus setVertices( const int* vertices, int nVert );
  TdfStatus setType( TdfElementType type );
  TdfStatus setPart( int partID );

  int numberOfVertices() const;
  TdfStatus vertices( int& vert1ID, int& vert2ID, int& vert3ID, int& vert4ID ) const;
  TdfStatus vertexList( int* vertices, int size ) const;
  TdfStatus vertices( int* vertices, int size ) const;
  TdfElementType type() const;
  int part() const;
  int patch( TdfFace face = Front ) const;
  float area() const;
  float volume() const;
  TdfStatus unitNormal( float& x, float& y, float& z ) const;
  TdfStatus centroid( float& x, float& y, float& z ) const;

  TdfStatus thickness( int layerIdx, float& thick ) const;
  TdfStatus setThickness( int layerIdx, float thick );
  void unsetThickness( int layerIdx );
  void unsetThicknesses();

  TdfStatus conductivity( int layerIdx,
                          float& lateralConductivity,
                          float& verticalConductivity ) const;
  TdfStatus setConductivity( int layerIdx, float lateralConductivity, float verticalConductivity );
  void unsetConductivity( int layerIdx );
  void unsetConductivities();

  TdfStatus specificHeat( int layerIdx, float& specHeat ) const;
  TdfStatus setSpecificHeat( int layerIdx, float specHeat );
  void unsetSpecificHeat( int layerIdx );
  void unsetSpecificHeats();

  TdfStatus density( int layerIdx, float& dens ) const;
  TdfStatus setDensity( int layerIdx, float dens );
  void unsetDensity( int layerIdx );
  void unsetDensities();

  TdfStatus setVertexNormals( int vert1NormalID, int vert2NormalID, int vert3NormalID );
  TdfStatus setVertexNormals( int vert1NormalID,
                              int vert2NormalID,
                              int vert3NormalID,
                              int vert4NormalID );
  TdfStatus vertexNormals( int& vert1NormalID,
                           int& vert2NormalID,
                           int& vert3NormalID,
                           int& vert4NormalID ) const;
  int numberOfVertexNormals() const;

  TdfStatus setVertexUvw( int vert1UvwID, int vert2UvwID, int vert3UvwID );
  TdfStatus setVertexUvw( int vert1UvwID, int vert2UvwID, int vert3UvwID, int vert4UvwID );
  TdfStatus vertexUvw( int& vert1UvwID, int& vert2UvwID, int& vert3UvwID, int& vert4UvwID ) const;
  int numberOfVertexUvw() const;

  TdfStatus setEmissivity( float emiss, TdfFace face = Front );
  TdfStatus emissivity( float& emiss, TdfFace face = Front ) const;

  TdfStatus setAbsorptivity( float absor, TdfFace face = Front );
  TdfStatus absorptivity( float& absor, TdfFace face = Front ) const;

  TdfStatus setTexture( int id, TdfFace face = Front );
  TdfStatus texture( int& id, TdfFace face = Front ) const;

  TdfStatus setTextureMaterialID( int id );
  TdfStatus textureMaterialID( int& id ) const;


private:
  friend class TdfIO;
  friend class TdfSeaModel;

  void setInternalData( const ElemStruct* elem,
                        const ElementBC* elementBC,
                        const SNEData* sneData,
                        const ElementOverrideFloatRecords* overrideThickness,
                        const ElementOverrideFloatRecords* overrideConductivity,
                        const ElementOverrideFloatRecords* overrideVConductivity,
                        const ElementOverrideFloatRecords* overrideSpecificHeat,
                        const ElementOverrideFloatRecords* overrideDensity );
  void internalData( ElemStruct* elem,
                     ElementBC* elementBC,
                     SNEData* sneData,
                     ElementOverrideFloatRecords* overrideThickness,
                     ElementOverrideFloatRecords* overrideConductivity,
                     ElementOverrideFloatRecords* overrideVConductivity,
                     ElementOverrideFloatRecords* overrideSpecificHeat,
                     ElementOverrideFloatRecords* overrideDensity ) const;

private:
  TdfElementInternal* vData;
};


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/
/*!
 * \enum TdfElement::TdfElementType
 *
 * Enumerated type used to specify the element type
 */
/*!
 * \var TdfElement::TdfElementType TdfElement::Shell
 *
 * Used to indicate a shell element.
 */
/*!
 * \var TdfElement::TdfElementType TdfElement::Volume
 *
 * Used to indicate a volume element.
 */

/*----------------------------------------------------------------------
 *  TdfElement::TdfElement
 */
/*!
 * \brief  Default constructor
 *
 *  This constructor constructs an empty class, with no data in it.
 *
 * \sa  TdfElement(const TdfElement &),
 *      ~TdfElement()
 */
inline TdfElement::TdfElement()
{
  vData = TdfElement_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfElement::TdfElement
 */
/*!
 * \brief  Copy constructor
 *
 *  This constructor constructs a new class that is a copy of the
 *  specified data class
 *
 * \param src  Instance of the class to copy from
 *
 * \sa  TdfElement(),
 *      ~TdfElement(),
 *      operator=(),
 */
inline TdfElement::TdfElement( const TdfElement& src )
{
  vData = TdfElement_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfElement::~TdfElement
 */
/*!
 * \brief  Destructor
 *
 *  Frees all allocated memory used to store the data within this class
 *
 * \sa  TdfElement(),
 *      TdfElement(const TdfElement &)
 */
inline TdfElement::~TdfElement()
{
  TdfElement_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfElement::operator=
 */
/*!
 * \brief  Assignment operator
 *
 *  This function overwrites the class member data with the data from
 *  the specified clas
 *
 * \param src  Instance of the class to copy from
 *
 * \return  Returns the dereferenced `this' pointer.
 *
 * \sa  TdfElement(const TdfElement &)
 */
inline TdfElement& TdfElement::operator=( const TdfElement& src )
{
  TdfElement_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  TdfElement::elementTypeDescription
 */
/*!
 * \brief  Retrieves the element type as a descriptive string.
 *
 * \if CppDoc
 *   \return  Returns a const char *
 * \elseif PyDoc
 *   \return  Returns a string
 * \endif
 */

inline const char* TdfElement::elementTypeDescription( TdfElementType type )
{
  return TdfElement_elementTypeDescription( type );
}

/*----------------------------------------------------------------------
 *  TdfElement::setVertices
 */
/*!
 * \brief  Sets the vertex list for this element
 *
 *  This function sets the list of vertices for this element.  The element
 *  will be a tri, with 3 vertices.  The order of the vertices does matter,
 *  as the right hand rule is used to determine the direction of the
 *  element's unit normal.
 *
 * \param vert1ID  vertex ID for the first vertex
 * \param vert2ID  vertex ID for the second vertex
 * \param vert3ID  vertex ID for the third vertex
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setVertexList(),
 *      numberOfVertices(),
 *      vertexList()
 */
inline TDF::TdfStatus TdfElement::setVertices( int vert1ID, int vert2ID, int vert3ID )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setVertices( vData, vert1ID, vert2ID, vert3ID ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::setVertices
 */
/*!
 * \brief  Sets the vertex list for this element
 *
 *  This function sets the list of vertices for this element.  The element
 *  will be a quad, with 4 vertices.  The order of the vertices does matter,
 *  as the right hand rule is used to determine the direction of the
 *  element's unit normal.
 *
 * \param vert1ID  vertex ID for the first vertex
 * \param vert2ID  vertex ID for the second vertex
 * \param vert3ID  vertex ID for the third vertex
 * \param vert4ID  vertex ID for the fourth vertex
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setVertexList(),
 *      numberOfVertices(),
 *      vertexList()
 */
inline TDF::TdfStatus TdfElement::setVertices( int vert1ID, int vert2ID, int vert3ID, int vert4ID )
{
  return static_cast<TDF::TdfStatus>(
    TdfElement_setVertices1( vData, vert1ID, vert2ID, vert3ID, vert4ID ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::setVertexList
 */
/*!
 * \brief  Sets the vertex list for this element
 *
 *  This function sets the list of vertices for this element.  The element
 *  can be a tri, quad, tet, pyramid, prism, or hex element.  The order of the
 *  vertices does matter, as the right hand rule is used to determine the
 *  direction of the element's unit normal for tri's and quads. For solid
 *  elements the right hand rule is used to determine the unit normal for
 *  only the first face of the element, which should always be facing inward
 *  toward the volume. If the normal faces outward the element may have
 *  a negative volume. For pyramid elements the vertices of the base
 *  face are defined first, followed by the vertex at the apex of the
 *  pyramid. For prism and hex elements the vertices of the base
 *  face are defined first, followed by the vertices of the adjacent (top)
 *  face. The adjacent face does not follow the right hand rule instead
 *  the first vertex of the top is connected to the first vertex defined
 *  for the bottom face. The second vertex shares an edge with the second
 *  vertex of the bottom and so on. The following diagrams show the proper
 *  vertex ordering for each element type. <br>
 *  Tet:
 <pre>

                                  vert3-------------vert2
                                   / \              . /
                                  /   \          .   /
                                 /     \      .     /
                                /       \  .       /
                               /         \        /
                              /      .    \      /
                             /    .        \    /
                            /  .            \  /
                           /.                \/
                        vert0--------------vert1
</pre>
* Pyramid
<pre>
                                         vert4
                                          /.\
                                         / . \\
                                        /  .  \ \
                                       /  .    \  \
                                      /   .     \   \
                                     /    .      \    \
                                    /    .        \     \
                                   /     .         \      \
                                  /      .          \       \
                                 /       .           \        \
                                /  vert3 . . . . . . .\ . . . .vert2
                               /      .                \      /
                              /    .                    \    /
                             /  .                        \  /
                            /.                            \/
                        vert0----------------------------vert1
</pre>
* Prism:
<pre>
                                                    vert5
                                                  . /|
                                               .   / |
                                            .     /  |
                                         .       /   |
                                      .         /    |
                                   .           /     |
                                .             /      |
                             .               /       |
                          .                 /        |
                        vert3-------------vert4     vert2
                         |                 |      . /
                         |                 |   .   /
                         |                 |.     /
                         |               . |     /
                         |            .    |    /
                         |         .       |   /
                         |      .          |  /
                         |   .             | /
                         |.                |/
                        vert0-------------vert1
</pre>
 * Hex:
<pre>
                                 vert7-------------vert6
                                 /.                /|
                                / .               / |
                               /  .              /  |
                              /   .             /   |
                             /    .            /    |
                            /     .           /     |
                           /      .          /      |
                          /       .         /       |
                        vert4-------------vert5     |
                         |       vert3.....|.......vert2
                         |       .         |       /
                         |      .          |      /
                         |     .           |     /
                         |    .            |    /
                         |   .             |   /
                         |  .              |  /
                         | .               | /
                         |.                |/
                        vert0-------------vert1
</pre>
 *
 * \param vertices Array of vertex ID's
 *
 * \if CppDoc
 *   \param nVert    Number of vertices to set. This should be less than 8,
 *                   the max number of vertices supported for an element.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  numberOfVertices(),
 *      vertexList()
 */
inline TDF::TdfStatus TdfElement::setVertexList( const int* vertices, int nVert )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setVertices2( vData, vertices, nVert ) );
}
/*!
 * \deprecated  See TdfElement::setVertexList()
 */
inline TDF::TdfStatus TdfElement::setVertices( const int* vertices, int nVert )
{
  return setVertexList( vertices, nVert );
}

/*----------------------------------------------------------------------
 *  TdfElement::setType
 */
/*!
 * \brief Sets the element type (TdfElement::Shell or TdfElement::Volume)
 *
 * \param type The TdfElementType to set on the element.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  type()
 */
inline TDF::TdfStatus TdfElement::setType( TdfElementType type )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setType( vData, type ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::setPart
 */
/*!
 * \brief  Sets the part ID that this element belongs to
 *
 *  For a valid thermal model, all elements must be assigned to a part,
 *  as the part data is where the thermal properties are stored.  If any
 *  elements are unassigned, the thermal model will not be permitted to
 *  run.
 *
 * \param partID  ID of the part to assign this element to.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  part()
 */
inline TDF::TdfStatus TdfElement::setPart( int partID )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setPart( vData, partID ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::numberOfVertices
 */
/*!
 * \brief  Retrieves the number of vertices in this element
 *
 * \return  Returns the number of vertices used to describe this element
 *
 * \sa  setVertexList(), vertexList()
 */
inline int TdfElement::numberOfVertices() const
{
  return TdfElement_numberOfVertices( vData );
}

/*----------------------------------------------------------------------
 *  TdfElement::vertices
 */
/*!
 * \brief  Retrieves the list of vertices used to describe this element
 *
 *  If this element does not use four vertices, any unused vertices will
 *  be returned as TDF::InvalidID.
 *
 * \if CppDoc
 *  If the element has more than four vertices then vertices(int*,int) const
 *  should be used instead of this function.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns a list of vertices [vert1ID vert2ID vert3ID vert4ID]
 * \endif
 *
 * \sa  numberOfVertices(),
 *      setVertexList(),
 */
inline TDF::TdfStatus TdfElement::vertices( int& vert1ID,
                                            int& vert2ID,
                                            int& vert3ID,
                                            int& vert4ID ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfElement_vertices( vData, &vert1ID, &vert2ID, &vert3ID, &vert4ID ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::vertexList
 */
/*!
 * \brief  Retrieves an array of vertices used to describe this element
 *
 * \if CppDoc
 *  If this size of the vertex buffer is not sized large enough to store
 *  all vertices of the element then TDF::Failure is returned and the array is
 *  unchanged.
 *
 * \param vertices Return buffer.  Array of Vertex ID's
 * \param size     The size of the array passed in.  This value should be
 *                 >= TdfElement::numberOfVertices().
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns a list of Vertex ID's
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  numberOfVertices(),
 *      setVertexList()
 */
inline TDF::TdfStatus TdfElement::vertexList( int* vertices, int size ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_vertices1( vData, vertices, size ) );
}
/*!
 * \deprecated  See TdfElement::vertexList()
 */
inline TDF::TdfStatus TdfElement::vertices( int* vertices, int size ) const
{
  return vertexList( vertices, size );
}

/*----------------------------------------------------------------------
 *  TdfElement::type()
 */
/*!
 * \brief Return the type TdfElementType of this element
 *
 * \return  Returns the type (TdfElement::Shell or TdfElement::Volume)
 */
inline TdfElement::TdfElementType TdfElement::type() const
{
  return static_cast<TdfElement::TdfElementType>( TdfElement_type( vData ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::part
 */
/*!
 * \brief  Retrieves the part ID of the part that this element is assigned to
 *
 * \return  Returns this element's part ID.
 *
 * \sa  setPart()
 */
inline int TdfElement::part() const
{
  return TdfElement_part( vData );
}

/*----------------------------------------------------------------------
 *  TdfElement::patch
 */
/*!
 * \brief  Retrieves the patch number of the radiation patch that this
 *         element is assigned to.
 *
 * \param face  Element face to retrieve the patch number from.
 *
 * \return  Returns this element's radiation patch number or if this element
 *          is a TdfElement::Volume, -1.
 */
inline int TdfElement::patch( TdfFace face ) const
{
  return TdfElement_patch( vData, face );
}

/*----------------------------------------------------------------------
 *  TdfElement::area
 */
/*!
 * \brief  Retrieves the area of this element
 *
 * \return  Returns this element's area, in m^2 or if this element
 *          is a TdfElement::Volume, -1;
 *
 * \sa unitNormal()
 */
inline float TdfElement::area() const
{
  return TdfElement_area( vData );
}

/*----------------------------------------------------------------------
 *  TdfElement::volume
 */
/*!
 * \brief  Retrieves the volume of this element
 *
 * \return  Returns this element's volume, in m^3 or if this element
 *          is a TdfElement::Shell, -1;
 *
 */
inline float TdfElement::volume() const
{
  return TdfElement_volume( vData );
}

/*----------------------------------------------------------------------
 *  TdfElement::unitNormal
 */
/*!
 * \brief  Retrieves the unit normal vector for this element.
 *
 * \if CppDoc
 *   If this element is not a TdfElement::Shell type element, this function will
 *   return TDF::Failure.
 *
 *   \param x  Return value.  X coordinate of the unit normal vector
 *   \param y  Return value.  Y coordinate of the unit normal vector
 *   \param z  Return value.  Z coordinate of the unit normal vector
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the unit normal as a list [Xcoordinate, Ycoordinate, Zcoordinate]
 *           - Xcoordinate: X coordinate of the unit normal vector
 *           - Ycoordinate: Y coordinate of the unit normal vector
 *           - Zcoordinate: Z coordinate of the unit normal vector
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  area(), centroid(), type()
 */
inline TDF::TdfStatus TdfElement::unitNormal( float& x, float& y, float& z ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_unitNormal( vData, &x, &y, &z ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::centroid
 */
/*!
 * \brief  Retrieves the centroid of this element
 *
 * \if CppDoc
 *   \param x  Return value.  X coordinate of the centroid
 *   \param y  Return value.  Y coordinate of the centroid
 *   \param z  Return value.  Z coordinate of the centroid
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns the centroid as a list [Xcoordinate, Ycoordinate, Zcoordinate]
 *           - Xcoordinate: X coordinate of the centroid
 *           - Ycoordinate: Y coordinate of the centroid
 *           - Zcoordinate: Z coordinate of the centroid
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  area(), unitNormal()
 */
inline TDF::TdfStatus TdfElement::centroid( float& x, float& y, float& z ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_centroid( vData, &x, &y, &z ) );
}

/*---------------------------------------------------------------------
 * TdfElement::thickness()
 */
/*!
 * \brief   Retrieves an overridden thickness for the given layer index.
 *
 * \note Note that by default, thickness values would be defined by the
 *       \ref TdfPart. They can be defined on \ref TdfElement if the element
 *       needs to redefine thickness from what \ref TdfPart defines.
 *
 *       There is no check for whether the given layer index is a valid range
 *       based on the number of layers for the part.
 * \if CppDoc
 *       If thickness is not defined by \ref TdfElement, this function will
 *       return TDF::Failure.
 * \endif
 *
 * \param layerIdx   Layer index to check (0 indexed)
 *
 * \if CppDoc
 *   \param thick  Return value. The thickness of the given layer, if set.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns the thickness of the given layer, if set.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setThickness(),
 *     unsetThickness(),
 *     unsetThicknesses()
 */
inline TDF::TdfStatus TdfElement::thickness( int layerIdx, float& thick ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_thickness( vData, layerIdx, &thick ) );
}

/*---------------------------------------------------------------------
 * TdfElement::setThickness()
 */
/*!
 * \brief   Sets an overridden thickness for the given layer index.
 *
 * \note Note that by default, thickness values would be defined by the
 *       \ref TdfPart. They can be defined on \ref TdfElement if the element
 *       needs to redefine thickness from what \ref TdfPart defines.
 *
 *       There is no check for whether the given layer index is a valid range
 *       based on the number of layers for the part.
 *
 * \param layerIdx   Layer index to set (0 indexed)
 * \param thick      The new thickness of the given layer.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa thickness(),
 *     unsetThickness(),
 *     unsetThicknesses()
 */
inline TDF::TdfStatus TdfElement::setThickness( int layerIdx, float thick )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setThickness( vData, layerIdx, thick ) );
}

/*---------------------------------------------------------------------
 *  TdfElement::unsetThickness()
 */
/*!
 * \brief  Unsets a thickness, if set, for the given layer.
 *
 *    The effect of this function is to cause the thickness defined with
 *    the \ref TdfPart to be the defined thickness for the given layer.
 *
 *    There is no check for whether the given layer index is a valid range
 *    based on the number of layers for the part.
 *
 * \param layerIdx   Layer index to unset (0 indexed)
 *
 * \sa setThickness(),
 *     thickness(),
 *     unsetThicknesses()
 */
inline void TdfElement::unsetThickness( int layerIdx )
{
  TdfElement_unsetThickness( vData, layerIdx );
}

/*---------------------------------------------------------------------
 *  TdfElement::unsetThicknesses()
 */
/*!
 * \brief  Unsets all thicknesses, if any, defined for this element.
 *
 *    The effect of this function is to cause the thickness defined with
 *    the \ref TdfPart to be the defined thickness for all layers.
 *
 * \sa setThickness(),
 *     thickness(),
 *     unsetThickness()
 */
inline void TdfElement::unsetThicknesses()
{
  TdfElement_unsetThicknesses( vData );
}

/*---------------------------------------------------------------------
 *  TdfElement::conductivity()
 */
/*!
 * \brief   Retrieves any overridden conductivity data for the given layer index.
 *
 * \note Note that by default, conductivity values would be defined by the
 *       \ref TdfMaterial. They can be defined on \ref TdfElement if the element
 *       needs to redefine conductivities from what \ref TdfMaterial defines.
 *       There is no check for whether the given layer index is a valid range
 *       based on the number of layers for the part.
 *
 * \if CppDoc
 *       If conductivity is not defined by \ref TdfElement, this function will
 *       return TDF::Failure.
 * \endif
 *
 * \param layerIdx   Layer index to check (0 indexed)
 *
 * \if CppDoc
 *   \param lateralConductivity  Return value. The lateral conductivity of the given layer.
 *   \param verticalConductivity Return value. The vertical conductivity of the given layer.
 * \elseif PyDoc
 *   \return Returns a list containing:  [lateralConductivity, verticalConductivity]
 *           - lateralConductivity:  The lateral conductivity of the given layer.
 *           - verticalConductivity: The vertical conductivity of the given layer.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setConductivity(),
 *     unsetConductivities(),
 *     unsetConductivity()
 */
inline TDF::TdfStatus TdfElement::conductivity( int layerIdx,
                                                float& lateralConductivity,
                                                float& verticalConductivity ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfElement_conductivity( vData, layerIdx, &lateralConductivity, &verticalConductivity ) );
}

/*---------------------------------------------------------------------
 *  TdfElement::setConductivity()
 */
/*!
 * \brief   Sets to override conductivities for the given layer index.
 *
 * \note Note that by default, conductivity values would be defined by the
 *       \ref TdfMaterial. They can be defined on \ref TdfElement if the element
 *       needs to redefine conductivities from what \ref TdfMaterial defines.
 *
 *       There is no check for whether the given layer index is a valid range
 *       based on the number of layers for the part.
 *
 * \param layerIdx   Layer index to set (0 indexed)
 * \param lateralConductivity  The new lateral conductivity of the given layer.
 * \param verticalConductivity The new vertical conductivity of the given layer.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa conductivity(),
 *     unsetConductivities(),
 *     unsetConductivity()
 *
 */
inline TDF::TdfStatus TdfElement::setConductivity( int layerIdx,
                                                   float lateralConductivity,
                                                   float verticalConductivity )
{
  return static_cast<TDF::TdfStatus>(
    TdfElement_setConductivity( vData, layerIdx, lateralConductivity, verticalConductivity ) );
}

/*---------------------------------------------------------------------
 *  TdfElement::unsetConductivity()
 */
/*!
 * \brief  Unsets conductivities of all types, if set, for the given layer.
 *
 *    The effect of this function is to cause the conductivities defined with
 *    the \ref TdfMaterial to be the defined conductivity for the given layer.
 *
 *    There is no check for whether the given layer index is a valid range
 *    based on the number of layers for the part.
 *
 * \param layerIdx   Layer index to unset (0 indexed)
 *
 * \sa conductivity(),
 *     setConductivity(),
 *     unsetConductivities()
 */
inline void TdfElement::unsetConductivity( int layerIdx )
{
  TdfElement_unsetConductivity( vData, layerIdx );
}

/*---------------------------------------------------------------------
 *  TdfElement::unsetConductivities()
 */
/*!
 * \brief  Unsets all conductivities, if any, defined for this element.
 *
 *    The effect of this function is to cause the conductivities defined with
 *    the \ref TdfMaterial to be the defined conductivities for all layers.
 *
 * \sa conductivity(),
 *     setConductivity(),
 *     unsetConductivity()
 */
inline void TdfElement::unsetConductivities()
{
  TdfElement_unsetConductivities( vData );
}

/*---------------------------------------------------------------------
 *  TdfElement::specificHeat
 */
/*!
 * \brief   Retrieves an overridden specific heat for the given layer index.
 *
 * \note Note that by default, specific heat values would be defined by the
 *       \ref TdfMaterial. They can be defined on \ref TdfElement if the element
 *       needs to redefine specific heat from what \ref TdfMaterial defines.
 *
 *       There is no check for whether the given layer index is a valid range
 *       based on the number of layers for the part.
 *
 * \param layerIdx   Layer index to check (0 indexed)
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 *   \param specHeat   Return value. The specific heat of the given layer, if set.
 * \elseif PyDoc
 *   \return Returns the specific heat of the given layer, if set.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa setSpecificHeat(),
 *     unsetSpecificHeat(),
 *     unsetSpecificHeats()
 */
inline TDF::TdfStatus TdfElement::specificHeat( int layerIdx, float& specHeat ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_specificHeat( vData, layerIdx, &specHeat ) );
}

/*---------------------------------------------------------------------
 *  TdfElement::setSpecificHeat()
 */
/*!
 * \brief   Sets an overridden specific heat for the given layer index.
 *
 * \note Note that by default, specific heat values would be defined by the
 *       \ref TdfMaterial. They can be defined on \ref TdfElement if the element
 *       needs to redefine specific heat from what \ref TdfMaterial defines.
 *
 *       There is no check for whether the given layer index is a valid range
 *       based on the number of layers for the part.
 *
 * \param layerIdx   Layer index to set (0 indexed)
 * \param specHeat   The new specific heat of the given layer.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa specificHeat(),
 *     unsetSpecificHeat(),
 *     unsetSpecificHeats()
 */
inline TDF::TdfStatus TdfElement::setSpecificHeat( int layerIdx, float specHeat )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setSpecificHeat( vData, layerIdx, specHeat ) );
}

/*---------------------------------------------------------------------
 *  TdfElement::unsetSpecificHeat()
 */
/*!
 * \brief  Unsets a specific heat, if set, for the given layer.
 *
 *    The effect of this function is to cause the specific heat defined with
 *    the \ref TdfMaterial to be the defined specific heat for the given layer.
 *
 *    There is no check for whether the given layer index is a valid range
 *    based on the number of layers for the part.
 *
 * \param layerIdx   Layer index to unset (0 indexed)
 *
 * \sa specificHeat(),
 *     setSpecificHeat(),
 *     unsetSpecificHeats()
 */
inline void TdfElement::unsetSpecificHeat( int layerIdx )
{
  TdfElement_unsetSpecificHeat( vData, layerIdx );
}

/*---------------------------------------------------------------------
 *  TdfElement::unsetSpecificHeats()
 */
/*!
 * \brief  Unsets all specific heats, if any, defined for this element.
 *
 *    The effect of this function is to cause the specific heat defined with
 *    the \ref TdfMaterial to be the defined specific heat for all layers.
 *
 * \sa specificHeat(),
 *     setSpecificHeat(),
 *     unsetSpecificHeat()
 */
inline void TdfElement::unsetSpecificHeats()
{
  TdfElement_unsetSpecificHeats( vData );
}

/*---------------------------------------------------------------------
 *  TdfElement::density()
 */
/*!
 * \brief   Retrieves an overridden density for the given layer index.
 *
 * \note Note that by default, density values would be defined by the
 *       \ref TdfMaterial. They can be defined on \ref TdfElement if the element
 *       needs to redefine density from what \ref TdfMaterial defines.
 *       If density is not defined by \ref TdfElement, this function will
 *       return TDF::Failure.
 *
 *       There is no check for whether the given layer index is a valid range
 *       based on the number of layers for the part.
 *
 * \param layerIdx   Layer index to check (0 indexed)
 *
 * \if CppDoc
 *   \param dens  Return value. The density of the given layer, if set.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Return the density of the given layer, if set.
 *
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa setDensity(),
 *     unsetDensity(),
 *     unsetDensities()
 */
inline TDF::TdfStatus TdfElement::density( int layerIdx, float& dens ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_density( vData, layerIdx, &dens ) );
}

/*---------------------------------------------------------------------
 *  TdfElement::setDensity()
 */
/*!
 * \brief   Sets an overridden density for the given layer index.
 *
 * \note Note that by default, density values would be defined by the
 *       \ref TdfMaterial. They can be defined on \ref TdfElement if the element
 *       needs to redefine density from what \ref TdfMaterial defines.
 *
 *       There is no check for whether the given layer index is a valid range
 *       based on the number of layers for the part.
 *
 * \param layerIdx   Layer index to set (0 indexed)
 * \param dens       The new density of the given layer.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 * \endif
 *
 * \sa density()
 *     unsetDensity(),
 *     unsetDensities()
 */
inline TDF::TdfStatus TdfElement::setDensity( int layerIdx, float dens )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setDensity( vData, layerIdx, dens ) );
}

/*---------------------------------------------------------------------
 *  TdfElement::unsetDensity()
 */
/*!
 * \brief  Unsets a density, if set, for the given layer.
 *
 *    The effect of this function is to cause the density defined with
 *    the \ref TdfMaterial to be the defined density for the given layer.
 *
 *    There is no check for whether the given layer index is a valid range
 *    based on the number of layers for the part.
 *
 * \param layerIdx   Layer index to unset (0 indexed)
 *
 * \sa density()
 *     setDensity(),
 *     unsetDensities()
 */
inline void TdfElement::unsetDensity( int layerIdx )
{
  TdfElement_unsetDensity( vData, layerIdx );
}

/*---------------------------------------------------------------------
 *  TdfElement::unsetDensities()
 */
/*!
 * \brief  Unsets all densities, if any, defined for this element.
 *
 *    The effect of this function is to cause the density defined with
 *    the \ref TdfMaterial to be the defined density for all layers.
 *
 * \sa density()
 *     setDensity(),
 *     unsetDensity()
 */
inline void TdfElement::unsetDensities()
{
  TdfElement_unsetDensities( vData );
}

/*----------------------------------------------------------------------
 *  TdfElement::setVertexNormals
 */
/*!
 * \brief  Sets the vertex normal ids for this element
 *
 *  This function sets the vertex normals for a three sided element (tri).
 *
 *  Vertex normals can be specified for each vertex that the element
 *  contains.  This function sets the list of vertex normal ids for this
 *  element.  The ids are assumed to be in the same order as the actual
 *  vertices, so that the first vertex normal id specified corresponds
 *  to the first vertex id for this element.
 *
 *  If this element is TdfElement::Volume, this function will fail.
 *
 * \param vert1NormalID  Vertex normal ID for the first vertex
 * \param vert2NormalID  Vertex normal ID for the second vertex
 * \param vert3NormalID  Vertex normal ID for the third vertex
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  vertexNormals(), numberOfVertexNormals(), setVertexList(), setVertexUvw()
 */
inline TDF::TdfStatus TdfElement::setVertexNormals( int vert1NormalID,
                                                    int vert2NormalID,
                                                    int vert3NormalID )
{
  return static_cast<TDF::TdfStatus>(
    TdfElement_setVertexNormals( vData, vert1NormalID, vert2NormalID, vert3NormalID ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::setVertexNormals
 */
/*!
 * \brief  Sets the vertex normal ids for this element
 *
 *  This function sets the vertex normals for a four sided element (quad).
 *
 *  Vertex normals can be specified for each vertex that the element
 *  contains.  This function sets the list of vertex normal ids for this
 *  element.  The ids are assumed to be in the same order as the actual
 *  vertices, so that the first vertex normal id specified corresponds
 *  to the first vertex id for this element.
 *
 *  If this element is TdfElement::Volume, this function will fail.
 *
 * \param vert1NormalID  Vertex normal ID for the first vertex
 * \param vert2NormalID  Vertex normal ID for the second vertex
 * \param vert3NormalID  Vertex normal ID for the third vertex
 * \param vert4NormalID  Vertex normal ID for the fourth vertex
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  vertexNormals(), numberOfVertexNormals(), setVertexList(), setVertexUvw()
 */
inline TDF::TdfStatus TdfElement::setVertexNormals( int vert1NormalID,
                                                    int vert2NormalID,
                                                    int vert3NormalID,
                                                    int vert4NormalID )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setVertexNormals1( vData,
                                                                    vert1NormalID,
                                                                    vert2NormalID,
                                                                    vert3NormalID,
                                                                    vert4NormalID ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::vertexNormals
 */
/*!
 * \brief  Retrieves the list of vertex normal ids specified for this element
 *
 *  If this element does not have four vertices, any unused vertex normal
 *  ids will be returned as TDF::InvalidID. If this element is a
 *  TdfElement::Volume, this function will fail.
 *
 * \if CppDoc
 *   \param vert1NormalID  Return value.  Vertex normal ID of the first vertex
 *   \param vert2NormalID  Return value.  Vertex normal ID of the second vertex
 *   \param vert3NormalID  Return value.  Vertex normal ID of the third vertex
 *   \param vert4NormalID  Return value.  Vertex normal ID of the fourth vertex
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns a list containing: [vert1NormalID, vert2NormalID, vert3NormalID, vert4NormalID]
 *           - vert1NormalID:  Vertex normal ID of the first vertex
 *           - vert2NormalID:  Vertex normal ID of the second vertex
 *           - vert3NormalID:  Vertex normal ID of the third vertex
 *           - vert4NormalID:  Vertex normal ID of the fourth vertex
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setVertexNormals(), numberOfVertexNormals(), vertexList(), vertexUvw()
 */
inline TDF::TdfStatus TdfElement::vertexNormals( int& vert1NormalID,
                                                 int& vert2NormalID,
                                                 int& vert3NormalID,
                                                 int& vert4NormalID ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_vertexNormals( vData,
                                                                &vert1NormalID,
                                                                &vert2NormalID,
                                                                &vert3NormalID,
                                                                &vert4NormalID ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::numberOfVertexNormals
 */
/*!
 * \brief  Determines the number of vertex normals that have been specified
 *         for this element
 *
 * \return  Returns the number of vertex normals that have been specified.
 *          If this element is a TdfElement::Volume, -1 is returned.
 *
 * \sa  setVertexNormals(), vertexNormals()
 */
inline int TdfElement::numberOfVertexNormals() const
{
  return TdfElement_numberOfVertexNormals( vData );
}

/*----------------------------------------------------------------------
 *  TdfElement::setVertexUvw
 */
/*!
 * \brief  Sets the vertex uvw coordinate ids for this element
 *
 *  This function sets the vertex uvw coordinate ids for a three sided
 *  element (tri).
 *
 *  The uvw coordinates are NOT used to define the element.  The cartesian
 *  coordinate vertices must be specified to define the element.  The ids
 *  are assumed to be in the same order as the actual vertices, so that the
 *  first uvw id specified corresponds to the first vertex id for this element.
 *
 *  If this element is a TdfElement::Volume this function will fail.
 *
 * \param vert1UvwID  Vertex uvw ID for the first vertex
 * \param vert2UvwID  Vertex uvw ID for the second vertex
 * \param vert3UvwID  Vertex uvw ID for the third vertex
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  vertexUvw(), numberOfVertexUvw(), setVertexList(), setVertexNormals()
 */
inline TDF::TdfStatus TdfElement::setVertexUvw( int vert1UvwID, int vert2UvwID, int vert3UvwID )
{
  return static_cast<TDF::TdfStatus>(
    TdfElement_setVertexUvw( vData, vert1UvwID, vert2UvwID, vert3UvwID ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::setVertexUvw
 */
/*!
 * \brief  Sets the vertex uvw coordinate ids for this element
 *
 *  This function sets the vertex uvw coordinate ids for a four sided
 *  element (quad).
 *
 *  The uvw coordinates are NOT used to define the element.  The cartesian
 *  coordinate vertices must be specified to define the element.  The ids
 *  are assumed to be in the same order as the actual vertices, so that the
 *  first uvw id specified corresponds to the first vertex id for this element.
 *
 *  If this element is a TdfElement::Volume this function will fail.
 *
 * \param vert1UvwID  Vertex uvw ID for the first vertex
 * \param vert2UvwID  Vertex uvw ID for the second vertex
 * \param vert3UvwID  Vertex uvw ID for the third vertex
 * \param vert4UvwID  Vertex uvw ID for the fourth vertex
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  vertexUvw(), numberOfVertexUvw(), setVertexList(), setVertexNormals()
 */
inline TDF::TdfStatus TdfElement::setVertexUvw( int vert1UvwID,
                                                int vert2UvwID,
                                                int vert3UvwID,
                                                int vert4UvwID )
{
  return static_cast<TDF::TdfStatus>(
    TdfElement_setVertexUvw1( vData, vert1UvwID, vert2UvwID, vert3UvwID, vert4UvwID ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::vertexUvw
 */
/*!
 * \brief  Retrieves the list of vertex uvw coordinate ids
 *
 *  If this element does not have four vertices, any unused vertex uvw
 *  coordinate ids will be returned as TDF::InvalidID. If this element is
 *  a TdfElement::Volume this function will fail.
 *
 * \if CppDoc
 *   \param vert1UvwID  Return value.  Vertex uvw coordinate ID of the first
 *                      vertex
 *   \param vert2UvwID  Return value.  Vertex uvw coordinate ID of the second
 *                      vertex
 *   \param vert3UvwID  Return value.  Vertex uvw coordinate ID of the third
 *                      vertex
 *   \param vert4UvwID  Return value.  Vertex uvw coordinate ID of the fourth
 *                      vertex
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns a list containing: [vert1UvwID, vert2UvwID, vert3UvwID, vert4UvwID]
 *           - vert1UvwID:  Vertex uvw coordinate ID of the first vertex
 *           - vert2UvwID:  Vertex uvw coordinate ID of the second vertex
 *           - vert3UvwID:  Vertex uvw coordinate ID of the third vertex
 *           - vert4UvwID:  Vertex uvw coordinate ID of the fourth vertex
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setVertexUvw(), numberOfVertexUvw(), vertexList(), vertexNormals()
 */
inline TDF::TdfStatus TdfElement::vertexUvw( int& vert1UvwID,
                                             int& vert2UvwID,
                                             int& vert3UvwID,
                                             int& vert4UvwID ) const
{
  return static_cast<TDF::TdfStatus>(
    TdfElement_vertexUvw( vData, &vert1UvwID, &vert2UvwID, &vert3UvwID, &vert4UvwID ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::numberOfVertexUvw
 */
/*!
 * \brief  Determines the number of vertex uvw coordinate that have been
 *         specified for this element.
 *
 * \return  Returns the number of vertex uvw coordinates or if this element
 *          is a TdfElement::Volume, -1.
 *
 * \sa  setVertexUvw(), vertexUvw()
 */
inline int TdfElement::numberOfVertexUvw() const
{
  return TdfElement_numberOfVertexUvw( vData );
}

/*----------------------------------------------------------------------
 *  TdfElement::setEmissivity
 */
/*!
 * \brief  Sets the thermal emissivity for the specified element face
 *
 *  If an emissivity is specified for an element face, it will override
 *  the emissivity that is specified for the TdfPart that the element
 *  belongs to (TdfElement::part()).
 *  This setting must be used with caution, as it is not displayed in the
 *  application GUI, and it overrides the settings that are displayed in
 *  the GUI.
 *
 *  If this element is a TdfElement::Volume, this function will fail.
 *
 * \param emiss  Element emissivity to store.  This value must be in the
 *               range [0.0 - 1.0]
 * \param face   Element face that the emissivity applies to.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  emissivity(), setAbsorptivity()
 */
inline TDF::TdfStatus TdfElement::setEmissivity( float emiss, TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setEmissivity( vData, emiss, face ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::emissivity
 */
/*!
 * \brief  Retrieves the element level thermal emissivity
 *
 *  This function will fail if an element level emissivity has not been
 *  specified for this element or if this element is a TdfElement::Volume.
 *
 * \param face   Element face to retrieve emissivity from
 *
 * \if CppDoc
 *   \param emiss  Return value.  Element emissivity
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return  Returns the element emissivity.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setEmissivity(), absorptivity()
 */
inline TDF::TdfStatus TdfElement::emissivity( float& emiss, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_emissivity( vData, &emiss, face ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::setAbsorptivity
 */
/*!
 * \brief  Sets the solar absorptivity for the specified element face
 *
 *  If a solar absorptivity is specified for an element face, it will
 *  override the absorptivity that is specified for the TdfPart that the
 *  element belongs to (TdfElement::part()).
 *  This setting must be used with caution, as it is not displayed in the
 *  application GUI, and it overrides the settings that are displayed in
 *  the GUI.
 *
 * \param absor  Element solar absorptivity to store.  This value must be
 *               in the range [0.0 - 1.0]
 * \param face   Element face that the absorptivity applies to.
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  absorptivity(), setEmissivity()
 */
inline TDF::TdfStatus TdfElement::setAbsorptivity( float absor, TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setAbsorptivity( vData, absor, face ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::absorptivity
 */
/*!
 * \brief  Retrieves the element level solar absorptivity
 *
 *  This function will fail if an element level absorptivity has not been
 *  specified for this element or if this element is a TdfElement::Volume.
 *
 * \param face   Element face to retrieve absorptivity from
 *
 * \if CppDoc
 *   \param absor  Return value.  Element absorptivity
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns the element absorptivity
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setAbsorptivity(), emissivity()
 */
inline TDF::TdfStatus TdfElement::absorptivity( float& absor, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_absorptivity( vData, &absor, face ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::setTexture
 */
/*!
 * \brief  Sets the texture id for the element face
 *
 *  This function provides a way to specified the texture id for an
 *  element face.  The TaiTherm set of applications does not use this
 *  value, it merely carries it along with the element data that is being
 *  used.
 *
 *  If this element is a TdfElement::Volume this function will fail.
 *
 * \param id    Texture id to store
 * \param face  Element face that the texture applies to
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  texture()
 */
inline TDF::TdfStatus TdfElement::setTexture( int id, TdfFace face )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setTexture( vData, id, face ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::texture
 */
/*!
 * \brief  Retrieves the element face texture id
 *
 *  This function will fail if a texture has not been specified for this
 *  element face or if this element is a TdfElement:Volume.
 *
 * \param face  Element face to retrieve texture id from.
 *
 * \if CppDoc
 *   \param id    Return value.  Texture id.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns the texture id.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTexture()
 */
inline TDF::TdfStatus TdfElement::texture( int& id, TdfFace face ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_texture( vData, &id, face ) );
}

/*----------------------------------------------------------------------
 *  TdfElement::setTextureMaterialID
 */
/*!
 * \brief  Sets the texture material id for the element
 *
 *  This function provides a way to specify the texture material id for an
 *  element.  This function does not check the validity of the ID before
 *  assignment. If an id less than or equal to 0 is specified then the ID
 *  will be set to TDF::InvalidID.
 *
 *  If the element is a TdfElement::Volume this function fail.
 *
 * \param id    Texture Material ID to use for the element
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  textureMaterialID()
 */
inline TDF::TdfStatus TdfElement::setTextureMaterialID( int id )
{
  return static_cast<TDF::TdfStatus>( TdfElement_setTextureMaterialID( vData, id ) );
}


/*----------------------------------------------------------------------
 *  TdfElement::textureMaterialID
 */
/*!
 * \brief  Retrieves the element texture material id
 *
 *  This function will fail if a texture material index has not been
 *  specified for this element or if this element is a TdfElement::Volume.
 *
 * \if CppDoc
 *   \param id    Return value.  1 Indexed Texture Material ID. If a
 *                failure occurs id will be set to -1.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 * \elseif PyDoc
 *   \return Returns the 1-Indexed Texture Material ID.
 *
 *   \throw  Exception Exception raised on failure.
 * \endif
 *
 * \sa  setTextureMaterialID()
 */
inline TDF::TdfStatus TdfElement::textureMaterialID( int& id ) const
{
  return static_cast<TDF::TdfStatus>( TdfElement_textureMaterialID( vData, &id ) );
}


inline void TdfElement::setInternalData( const ElemStruct* elem,
                                         const ElementBC* elementBC,
                                         const SNEData* sneData,
                                         const ElementOverrideFloatRecords* overrideThickness,
                                         const ElementOverrideFloatRecords* overrideConductivity,
                                         const ElementOverrideFloatRecords* overrideVConductivity,
                                         const ElementOverrideFloatRecords* overrideSpecificHeat,
                                         const ElementOverrideFloatRecords* overrideDensity )
{
  TdfElement_setInternalData( vData,
                              elem,
                              elementBC,
                              sneData,
                              overrideThickness,
                              overrideConductivity,
                              overrideVConductivity,
                              overrideSpecificHeat,
                              overrideDensity );
}

inline void TdfElement::internalData( ElemStruct* elem,
                                      ElementBC* elementBC,
                                      SNEData* sneData,
                                      ElementOverrideFloatRecords* overrideThickness,
                                      ElementOverrideFloatRecords* overrideConductivity,
                                      ElementOverrideFloatRecords* overrideVConductivity,
                                      ElementOverrideFloatRecords* overrideSpecificHeat,
                                      ElementOverrideFloatRecords* overrideDensity ) const
{
  TdfElement_internalData( vData,
                           elem,
                           elementBC,
                           sneData,
                           overrideThickness,
                           overrideConductivity,
                           overrideVConductivity,
                           overrideSpecificHeat,
                           overrideDensity );
}

/*--------------------------------------------------------------------
  protected function definitions
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  private function definitions
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/
#endif     /* end #ifndef TAI_TDF_ELEMENT_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

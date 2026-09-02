/** @addtogroup modelgroup
 *
 *  @{
 */

/*!
 *  \file  tdftexturematerial.h
 *  \brief Definition of TdfTextureMaterial class.
 *
 */
/*--------------------------------------------------------------------
  Copyright (C)  2004  ThermoAnalytics, Inc.
  --------------------------------------------------------------------*/
#ifndef TAI_TDF_TEXTURE_MATERIAL_H
#  define TAI_TDF_TEXTURE_MATERIAL_H

/*--------------------------------------------------------------------
  standard includes
  --------------------------------------------------------------------*/
#  include "tdfbase.h"
#  include "tdfglobal.h"
#  include "tdftexturematerial-wrapper.h"

/*--------------------------------------------------------------------
  non-standard includes
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public #defines, enums, etc.
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public typedefs, structure definitions, etc.
  --------------------------------------------------------------------*/
class TextureMaterialData;
class TdfTextureMaterialInternal;


/*!
 * \class TdfTextureMaterial
 * \brief Data class that stores a single texture material
 *
 *  This class stores information to describe a single texture material.  The
 *  TdfIO class stores a list of texture materials.
 *
 *  A Texture Material is a material read in from a texture OBJ file.  The
 *  material definition consists of reflectivity information, illuminance
 *  information, the image name used by the material, etc.  Not all of this
 *  data is currently used, however it is read from the standard obj mtl file
 *  and stored so that the data can be written back out if the model is
 *  exported as a textured obj file.
 */
class TdfTextureMaterial : public TDF
{
public:
  TdfTextureMaterial();
  ~TdfTextureMaterial();
  TdfTextureMaterial( const TdfTextureMaterial& src );
  TdfTextureMaterial& operator=( const TdfTextureMaterial& src );

  friend bool operator==( const TdfTextureMaterial& lhs, const TdfTextureMaterial& rhs );
  friend bool operator!=( const TdfTextureMaterial& lhs, const TdfTextureMaterial& rhs );

  const char* name() const;
  TdfStatus ka( float& r, float& g, float& b ) const;
  TdfStatus kd( float& r, float& g, float& b ) const;
  TdfStatus ks( float& r, float& g, float& b ) const;
  TdfStatus tf( float& r, float& g, float& b ) const;
  TdfStatus illum( int& illum ) const;
  TdfStatus dissolve( float& d ) const;
  TdfStatus ns( float& ns ) const;
  TdfStatus sharpness( int& sharpness ) const;
  TdfStatus ni( float& ni ) const;
  const char* mapKd() const;
  TdfStatus rgb( float u, float v, int& r, int& g, int& b ) const;

  TdfStatus surfaceProperty( int index,
                             int& r,
                             int& g,
                             int& b,
                             int& surfOrPaintID,
                             bool& paintUsed ) const;
  TdfStatus changeSurfaceProperty( int index, int surfOrPaintID, bool paintUsed );
  int surfacePropertyCount() const;
  TdfStatus clearSurfaceProperties();

private:
  TdfTextureMaterialInternal* vData;

  friend class TdfIO;
  friend class TdfTest;

  void setInternalData( const TextureMaterialData& textureMtl );
  const TextureMaterialData& internalData() const;
};


/*--------------------------------------------------------------------
  inline function implementations
  --------------------------------------------------------------------*/

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::TdfTextureMaterial
 */
/*!
 * \brief  Default constructor
 *
 *  Creates a default TdfTextureMaterial.  This class is used to describe
 *  a single texture material.
 *
 * \sa  TdfTextureMaterial(const TdfTextureMaterial &), ~TdfTextureMaterial()
 */
inline TdfTextureMaterial::TdfTextureMaterial()
{
  vData = TdfTextureMaterial_Constructor();
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::~TdfTextureMaterial
 */
/*!
 * \brief  Destructor
 *
 * \sa  TdfTextureMaterial(), TdfTextureMaterial(const TdfTextureMaterial &)
 */
inline TdfTextureMaterial::~TdfTextureMaterial()
{
  TdfTextureMaterial_Destructor( vData );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::TdfTextureMaterial
 */
/*!
 * \brief  Copy constructor
 *
 *  Creates a TdfTextureMaterial that is a copy of another texture material
 *
 * \param src  TdfTextureMaterial to copy data from
 *
 * \sa  TdfTextureMaterial(), ~TdfTextureMaterial(), operator=()
 */
inline TdfTextureMaterial::TdfTextureMaterial( const TdfTextureMaterial& src )
{
  vData = TdfTextureMaterial_CopyConstructor( src.vData );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::operator=
 */
/*!
 * \brief  Assignment operator
 *
 * \param src  TdfTextureMaterial to copy data from
 *
 * \return  Returns the dereferenced 'this' pointer
 *
 * \sa  TdfTextureMaterial(const TdfTextureMaterial &)
 */
inline TdfTextureMaterial& TdfTextureMaterial::operator=( const TdfTextureMaterial& src )
{
  TdfTextureMaterial_OperatorAssignment( vData, src.vData );
  return *this;
}

/*----------------------------------------------------------------------
 *  operator==
 */
/*!
 * \relates TdfTextureMaterial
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
inline bool operator==( const TdfTextureMaterial& lhs, const TdfTextureMaterial& rhs )
{
  return TaiIntToBool( TdfTextureMaterial_OperatorEquality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  operator!=
 */
/*!
 * \relates TdfTextureMaterial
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
inline bool operator!=( const TdfTextureMaterial& lhs, const TdfTextureMaterial& rhs )
{
  return TaiIntToBool( TdfTextureMaterial_OperatorInequality( lhs.vData, rhs.vData ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::name
 */
/*!
 * \brief  Retrieves the name of the texture material
 *
 * \return  Returns the name of the texture material.
 *
 */
inline const char* TdfTextureMaterial::name() const
{
  return TdfTextureMaterial_name( vData );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::ka
 */
/*
 * \brief  Retrieves the ambient reflectivity of the texture material
 *         This value is not currently used by the application.
 *
 * \param r  Return value.  red component of the ambient reflectivity
 * \param g  Return value.  green component of the ambient reflectivity
 * \param b  Return value.  blue component of the ambient reflectivity
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  kd(), ks()
 */
inline TDF::TdfStatus TdfTextureMaterial::ka( float& r, float& g, float& b ) const
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_ka( vData, &r, &g, &b ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::kd
 */
/*
 * \brief  Retrieves the diffuse reflectivity of the texture material
 *         This value is not currently used by the application.
 *
 * \param r  Return value.  red component of the diffuse reflectivity
 * \param g  Return value.  green component of the diffuse reflectivity
 * \param b  Return value.  blue component of the diffuse reflectivity
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  ka(), ks()
 */
inline TDF::TdfStatus TdfTextureMaterial::kd( float& r, float& g, float& b ) const
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_kd( vData, &r, &g, &b ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::ks
 */
/*
 * \brief  Retrieves the specular reflectivity of the texture material
 *         This value is not currently used by the application.
 *
 * \param r  Return value.  red component of the specular reflectivity
 * \param g  Return value.  green component of the specular reflectivity
 * \param b  Return value.  blue component of the specular reflectivity
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  ka(), kd()
 */
inline TDF::TdfStatus TdfTextureMaterial::ks( float& r, float& g, float& b ) const
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_ks( vData, &r, &g, &b ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::tf
 */
/*
 * \brief  Retrieves the transmission filter for the texture material.
 *         This value is not currently used by the application.
 *
 * \param r  Return value.  red component of the atmosphere.
 * \param g  Return value.  green component of the atmosphere.
 * \param b  Return value.  blue component of the atmosphere.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 *
 * \sa  ka(), kd(), ks()
 */
inline TDF::TdfStatus TdfTextureMaterial::tf( float& r, float& g, float& b ) const
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_tf( vData, &r, &g, &b ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::illum
 */
/*
 * \brief  Retrieves the illumination model for the texture material
 *         This value is not currently used by the application.
 *
 * \param illum  Return value.  illumination model enumeration. Refer to
 *               the specification for the mtl file to see a definition of
 *               what the different illumination model numbers mean.  This
 *               value can range from 0-10.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 */
inline TDF::TdfStatus TdfTextureMaterial::illum( int& illum ) const
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_illum( vData, &illum ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::dissolve
 */
/*
 * \brief  Retrieves the dissolve for the texture material
 *         This value is not currently used by the application.
 *
 * \param d  Return value.  The amount this material dissolves into the
 *           background.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 */
inline TDF::TdfStatus TdfTextureMaterial::dissolve( float& d ) const
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_dissolve( vData, &d ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::ns
 */
/*
 * \brief  Retrieves the specular exponent for the texture material
 *         This value is not currently used by the application.
 *
 * \param ns  Return value.  The specular exponent.  This defines
 *            the focus of the specular highlight. Values may range
 *            from 0 to 1000.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 */
inline TDF::TdfStatus TdfTextureMaterial::ns( float& ns ) const
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_ns( vData, &ns ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::sharpness
 */
/*
 * \brief  Retrieves the sharpness of the reflections from the texture
 *         material.  This value is not currently used by the application.
 *
 * \param sharpness  Return value.  The sharpness value.  Defines the
 *                   sharpness of the reflections from the local reflection
 *                   map. The sharpness can be a value from 0 to 1000.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 */
inline TDF::TdfStatus TdfTextureMaterial::sharpness( int& sharpness ) const
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_sharpness( vData, &sharpness ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::ni
 */
/*
 * \brief  Retrieves the optical density for the texture material.
 *         This value is not currently used by the application.
 *
 * \param ni  Return value.  The optical density for the material surface.
 *            The value can range from 0.001 to 10.  A value of 1.0 means
 *            light does not bend as it passes through the object. Increasing
 *            the optical density increases the amount of bending.
 *
 * \return  Returns TDF::Success upon successful completion.
 *          Other return values indicate a failure occurred.
 */
inline TDF::TdfStatus TdfTextureMaterial::ni( float& ni ) const
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_ni( vData, &ni ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::mapKd
 */
/*!
 * \brief  Retrieves the image file used for the texture map.
 *
 * \return  Returns the name of the image file used by the
 *          texture material.
 */
inline const char* TdfTextureMaterial::mapKd() const
{
  return TdfTextureMaterial_mapKd( vData );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::rgb
 */
/*!
 * \brief  Retrieves the rgb value from the image used by the texture
 *         material.
 *
 * \param u  The u coordinate value used to index into the image.
 *           Values should range from 0 to 1.
 * \param v  The v coordinate value used to index into the image.
 *           Values should range from 0 to 1.
 *
 * \if CppDoc
 *   \param r  Return value.  The red value (from 0-255) of the color at the
 *             specified u,v coordinate.
 *   \param g  Return value.  The green value  (from 0-255) of the color at
 *             the specified u,v coordinate.
 *   \param b  Return value.  The blue value  (from 0-255)of the color at the
               specified u,v coordinate.

 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [r,g,b]
 *           - r: The red value (from 0-255) of the color at the
 *                specified u,v coordinate.
 *           - g: The green value  (from 0-255) of the color at
 *                the specified u,v coordinate.
 *           - b: The blue value  (from 0-255)of the color at the
                  specified u,v coordinate.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfTextureMaterial::rgb( float u, float v, int& r, int& g, int& b ) const
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_rgb( vData, u, v, &r, &g, &b ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::surfaceProperty
 */
/*!
 * \brief   Returns a surface property given an index
 *
 *   \param index  Index into texture material surface property list
 *
 * \if CppDoc
 *   \param r              Return value.  The red value (from 0-255) of the color.
 *   \param g              Return value.  The green value  (from 0-255) of the color.
 *   \param b              Return value.  The blue value  (from 0-255)of the color.
 *   \param surfOrPaintID  Return value.  The surface condition ID or paint ID.
 *   \param paintUsed      Return value.  Whether or not the specified ID is a paint.
 *
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \return Returns list [r, g, b, surfOrPaintID, paintUsed]
 *           - r:             The red value (from 0-255) of the color.
 *           - g:             The green value  (from 0-255) of the color.
 *           - b:             The blue value  (from 0-255)of the color.
 *           - surfOrPaintID: The surface condition ID or paint ID.
 *           - paintUsed:     Whether or not the specified ID is a paint.
 *
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfTextureMaterial::surfaceProperty( int index,
                                                           int& r,
                                                           int& g,
                                                           int& b,
                                                           int& surfOrPaintID,
                                                           bool& paintUsed ) const
{
  int paintUsedP = 0;
  int status =
    TdfTextureMaterial_surfaceProperty( vData, index, &r, &g, &b, &surfOrPaintID, &paintUsedP );
  paintUsed = TaiIntToBool( paintUsedP );
  return static_cast<TDF::TdfStatus>( status );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::changeSurfaceProperty
 */
/*!
 * \brief  Replaces a surface property at the given index
 *
 * \param index  Index into texture material surface property list
 * \param surfOrPaintID  The surface condition ID or paint ID
 * \param paintUsed      Whether or not the specified ID is a paint
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfTextureMaterial::changeSurfaceProperty( int index,
                                                                 int surfOrPaintID,
                                                                 bool paintUsed )
{
  return static_cast<TDF::TdfStatus>(
    TdfTextureMaterial_changeSurfaceProperty( vData,
                                              index,
                                              surfOrPaintID,
                                              TaiBoolToInt( paintUsed ) ) );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::surfacePropertyCount
 */
/*!
 * \brief  Returns the number of surface properties
 *
 * \return  Returns the number of surface properties
 */
inline int TdfTextureMaterial::surfacePropertyCount() const
{
  return TdfTextureMaterial_surfacePropertyCount( vData );
}

/*----------------------------------------------------------------------
 *  TdfTextureMaterial::clearSurfaceProperties
 */
/*!
 * \brief  Clears the surface properties associated with this
 *         texture material
 *
 * \if CppDoc
 *   \return  Returns TDF::Success upon successful completion.
 *            Other return values indicate a failure occurred.
 *
 * \elseif PyDoc
 *   \throw Exception Exception raised on failure.
 *
 * \endif
 */
inline TDF::TdfStatus TdfTextureMaterial::clearSurfaceProperties()
{
  return static_cast<TDF::TdfStatus>( TdfTextureMaterial_clearSurfaceProperties( vData ) );
}

inline void TdfTextureMaterial::setInternalData( const TextureMaterialData& textureMtl )
{
  TdfTextureMaterial_setInternalData( vData, &textureMtl );
}

inline const TextureMaterialData& TdfTextureMaterial::internalData() const
{
  return *TdfTextureMaterial_internalData( vData );
}

/*--------------------------------------------------------------------
  public global variable references
  --------------------------------------------------------------------*/
/*--------------------------------------------------------------------
  public function prototypes
  --------------------------------------------------------------------*/

#endif     /* end #ifndef TAI_TDF_TEXTURE_MATERIAL_H */
/** @} */  // end of modelgroup
/*--------------------------------------------------------------------
  End of file - don't put anything beyond the above #endif
  --------------------------------------------------------------------*/

/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreHlmsPbsDatablock.h>

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#include "pluginglueOGRENEXT_COgreNextMaterialExtension.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMATERIALEXTENSION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextHlmsPbs;

/**
 *  What the materials of large surfaces have in common (COgreNextLayeredSurface, COgreNextFlowSurface): a datablock of the PBS of GUCEF whose surface is
 *  made by a piece file of this module, its values in the parameter buffer, and maps that lie on the world from above.
 *
 *  Because the PBS draws the surface, all lights, shadows, decals, fog, occlusion and virtual textures of the other materials work on it.
 *
 *  Changes of values are in the picture of the next frame. Changes of textures and of what is on need Apply(), which selects the shaders.
 *
 *  The meshes need normals and a set of texture coordinates with four values, as those of COgreNextDynamicMesh have.
 *
 *  Release(), or the destructor, comes before the datablock, the textures or the HLMS go.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextSurfaceMaterial
{
    public:

    static const UInt32 UserValueCount = 4;

    virtual ~COgreNextSurfaceMaterial();

    /** Takes the surface out of the datablock */
    void Release( void );

    bool IsCreated( void ) const;

    Ogre::HlmsPbsDatablock* GetDatablock( void ) const;

    /** Makes the changes of the textures and of the parts that are on */
    void Apply( void );

    /** The rectangle of the world that the maps cover */
    void SetMapArea( Float32 x, Float32 z, Float32 sizeX, Float32 sizeZ );

    /** Whether the vertices come from the place that the offsets of the mesh tell: the first user value of the object record goes from 0, the place at
     *  the offset, to 1, that of the mesh. For an object that changes its shape, in shadow maps too */
    void SetTransition( bool isOn );

    /** Text of the application behind that of the surface, in the pixel shader. It can change the variables gucefSurfaceBaseColor, gucefSurfaceRoughness,
     *  gucefSurfaceEmissive, gucefSurfaceNormal, gucefSurfaceOpacity and the others of a material graph, and read gucefWorldPos, gucefNormal, gucefMapUv,
     *  gucefVertexValues and the values of SetUserValue() with GUCEF_SURFACE_VALUE( n ), n from GetUserValueIndex() on. Of the macro language
     *  it can use @insertpiece and @value. */
    void SetCode( const CORE::CString& code );

    void SetUserValue( UInt32 index, const Float32 values[ 4 ] );

    /** The number for GUCEF_SURFACE_VALUE() of the first user value */
    virtual UInt32 GetUserValueIndex( void ) const = 0;

    /** A texture array for the text of SetCode(), which names it and its sampler with @insertpiece( GetUserTexturePiece() ) */
    void SetUserTexture( Ogre::TextureGpu* texture, bool isFiltered );

    virtual const char* GetUserTexturePiece( void ) const = 0;

    protected:

    /** How a texture is read */
    enum ESampling
    {
        SAMPLING_MAP = 0,       /**< lies on the world once: the border goes on beyond it */
        SAMPLING_POINT_MAP,     /**< the same without a filter */
        SAMPLING_PICTURE        /**< repeats, with an anisotropic filter */
    };

    COgreNextSurfaceMaterial( const char* codePiece );

    /** Makes the values, all 0. False when the parameter buffer is full */
    bool CreateValues( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, UInt32 valueCount, CORE::CString& problem );

    void SetValue( UInt32 index, Float32 x, Float32 y, Float32 z, Float32 w );

    /** One of the four components of a value */
    void SetComponent( UInt32 index, UInt32 component, Float32 value );

    void SetColour( UInt32 index, const Float32 colour[ 3 ] );

    Float32 GetComponent( UInt32 index, UInt32 component ) const;

    /** Puts a texture array into a slot of the datablock, NULL for none. False with an error in the log when it is no array */
    bool SetTextureOfSlot( Ogre::PbsTextureTypes slot, Ogre::TextureGpu* texture, ESampling sampling );

    Ogre::TextureGpu* GetTextureOfSlot( Ogre::PbsTextureTypes slot ) const;

    static bool IsSigned( const Ogre::TextureGpu* texture );

    /** The properties of the surface for the shaders */
    virtual void AddProperties( COgreNextMaterialExtension& extension ) const = 0;

    private:

    typedef GUCEF::vector< Float32 > TFloatVector;

    void WriteValue( UInt32 index );

    COgreNextSurfaceMaterial( const COgreNextSurfaceMaterial& src );              /**< not implemented */
    COgreNextSurfaceMaterial& operator=( const COgreNextSurfaceMaterial& src );   /**< not implemented */

    private:

    COgreNextHlmsPbs* m_hlms;
    Ogre::HlmsPbsDatablock* m_datablock;
    const char* m_codePiece;
    UInt32 m_offset;
    TFloatVector m_values;
    CORE::CString m_code;
    bool m_hasTransition;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSURFACEMATERIAL_H ? */

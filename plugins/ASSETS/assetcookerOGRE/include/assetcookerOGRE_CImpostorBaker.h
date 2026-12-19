/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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


#ifndef GUCEF_ASSETCOOKER_OGRE_CIMPOSTORBAKER_H
#define GUCEF_ASSETCOOKER_OGRE_CIMPOSTORBAKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORMATH_H
#include "pluginglueOGRE_CImpostorMath.h"
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORMATH_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORMATH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CIMPOSTORDEFINITION_H
#include "pluginglueOGRE_CImpostorDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CIMPOSTORDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CIMPOSTORDEFINITION_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRE_MACROS_H
#include "assetcookerOGRE_macros.h"
#define GUCEF_ASSETCOOKER_OGRE_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Bakes the impostor atlases of a mesh (the layout of pluginglueOGRE CImpostorMath and CImpostorDefinition): for every
 *  frame direction of the grid the mesh is seen along that direction in an orthographic view of the square through the
 *  centre with the half size 'radius', and the frame holds per texel the base colour and coverage (albedo atlas) and the
 *  normal and depth (normal atlas).
 *
 *  The view is evaluated on the CPU, deterministically: every texel casts a ray along -direction at the triangles of the
 *  mesh (the bounding volume hierarchy of gucefGEOMETRY), the nearest accepted hit shades the texel. Back faces of a
 *  single sided surface and texels of a masked surface below the alpha cutoff do not stop the ray. The base colour is the
 *  bilinear sample of the base colour image (taken as sRGB) at the interpolated texture coordinates 0 times the base colour
 *  factor, written to the albedo atlas as sRGB; the normal is the interpolated vertex normal turned by the normal image in
 *  the tangent frame of the vertex tangents (else of the texture coordinates of the triangle), flipped on the back face of
 *  a double sided surface. The colour and normal of uncovered texels are copied from covered texels nearby ('dilation'
 *  texels at most) inside their frame, so bilinear sampling at the silhouette does not darken; their coverage stays 0.
 *
 *  Texture coordinates follow the material as glTF defines it: every texture has its UV set (0 to 3), its KHR_texture_transform
 *  (uv' = T * R * S * uv, tiling 0 taken as 1) and its wrap modes. The vertex colours (COLOR_0) multiply the base colour when the
 *  surface asks for it. Alpha blended surfaces are composited front to back along the ray: the colour of a texel is the
 *  composite colour, its coverage the accumulated opacity, and the normal and depth are those of the layer that contributes
 *  most (a stack of translucent layers has no single surface); the result is marked 'blended', which the impostor material
 *  has to draw with alpha blending and without depth write, as the material of the surface does. A ray stops at the first
 *  opaque or masked hit.
 *
 *  Refused (Bake returns false and names the sub mesh): a surface with emission. The atlases carry base colour, coverage, normal
 *  and depth; a lit impostor scales the base colour with the light, so an emission that adds to the lit colour has no channel.
 */
class GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP CImpostorBaker
{
    public:

    /** Straight RGBA8 pixels, row 0 at the top */
    struct GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP SImage
    {
        UInt32 width;
        UInt32 height;
        GUCEF::vector< UInt8 > rgba;

        SImage( void );
        bool IsEmpty( void ) const;
    };

    /** How an image is looked up: the UV set, the KHR_texture_transform and the wrap modes of the texture */
    struct GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP SMap
    {
        enum EWrap { WRAP_CLAMP = 0, WRAP_REPEAT, WRAP_MIRROR };

        UInt32 uvSet;                       /**< 0 to 3 */
        bool hasTransform;
        Float32 offset[ 2 ];
        Float32 tiling[ 2 ];
        Float32 rotation;                   /**< radians */
        EWrap wrapS;
        EWrap wrapT;

        SMap( void );

        /** The texture coordinates after the transform */
        void Transform( Float32& u, Float32& v ) const;
    };

    /** What the sub mesh of the same index is shaded with */
    struct GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP SSurface
    {
        SImage baseColour;                  /**< empty: only the factor */
        SMap baseColourMap;
        SImage normal;                      /**< empty: the vertex normals */
        SMap normalMap;
        Float32 baseColourFactor[ 4 ];      /**< linear RGBA */
        Float32 normalScale;
        bool alphaMasked;                   /**< coverage from the alpha below the cutoff is 0 */
        bool alphaBlended;                  /**< composited along the ray */
        Float32 alphaCutoff;
        bool doubleSided;
        bool useVertexColours;              /**< the vertex colours of the sub mesh multiply the base colour and alpha */
        bool hasEmission;                   /**< emission cannot be carried: Bake refuses the surface */

        SSurface( void );
    };
    typedef GUCEF::vector< SSurface > TSurfaceVector;

    struct GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP SSettings
    {
        UInt32 framesPerSide;               /**< frames per side of the grid, at least 1 */
        UInt32 atlasSize;                   /**< texels per side of both atlases: a multiple of the frames per side */
        PLUGINGLUE::OGRE::CImpostorMath::TMapping mapping;
        UInt32 dilation;                    /**< the number of texels that colour reaches into the uncovered area */
        bool hasSphere;                     /**< centre and radius are given, else the bounding sphere of the box of the mesh is used */
        PLUGINGLUE::OGRE::CImpostorMath::TVector3 centre;
        Float32 radius;

        SSettings( void );
    };

    struct GUCEF_ASSETCOOKER_OGRE_EXPORT_CPP SResult
    {
        UInt32 framesPerSide;
        UInt32 atlasSize;
        PLUGINGLUE::OGRE::CImpostorMath::TMapping mapping;
        PLUGINGLUE::OGRE::CImpostorMath::TVector3 centre;
        Float32 radius;
        bool blended;                           /**< a surface is alpha blended: the coverage is fractional, the material blends */
        GUCEF::vector< UInt8 > albedoAlpha;     /**< atlasSize^2 RGBA8: sRGB colour, linear coverage */
        GUCEF::vector< UInt8 > normalDepth;     /**< atlasSize^2 RGBA8: 0.5 + 0.5 normal, 0.5 + 0.5 dot( p - centre, d ) / radius */

        SResult( void );
    };

    CImpostorBaker( void );

    ~CImpostorBaker();

    /**
     *  Bakes the atlases of a mesh; 'surfaces' holds one entry per sub mesh (a missing entry is a white opaque single sided
     *  surface). False, with the reason in 'problem', for a mesh without triangles, a size that is not a multiple of the
     *  frames per side or a bounding sphere of radius 0.
     */
    bool Bake( const ASSETCONVERTER::CAssetMesh& mesh, const TSurfaceVector& surfaces, const SSettings& settings, SResult& result, CORE::CString& problem );

    /** The definition document of a result: names of the two atlas resources, alpha cutoff 0.5 (0 for a blended result) */
    static PLUGINGLUE::OGRE::CImpostorDefinition MakeDefinition( const SResult& result, const CORE::CString& name, const CORE::CString& albedoAlphaResource, const CORE::CString& normalDepthResource );

    /** The two atlases as DDS files (RGBA8 sRGB for the albedo atlas, RGBA8 for the normal atlas) */
    static bool WriteAtlases( const SResult& result, CORE::CDynamicBuffer& albedoAlpha, CORE::CDynamicBuffer& normalDepth );

    /** The atlases back from DDS files; false when a file is no RGBA8 texture of a square size */
    static bool ReadAtlas( const CORE::CDynamicBuffer& file, UInt32& size, GUCEF::vector< UInt8 >& rgba );

    /**
     *  The material script of the impostor level: lit with the normal atlas when the definition has one, else unlit; 'blended' draws it
     *  with alpha blending and without depth write. Both sides are drawn: the square that the shader makes has no fixed winding.
     */
    static CORE::CString MakeMaterialScript( const CORE::CString& materialName, const CORE::CString& definitionResource, bool lit, bool blended = false );

};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRE_CIMPOSTORBAKER_H ? */

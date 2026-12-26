/*
 *  assetcookerOGRECOMMON: Bakes the atlases of the impostor of a mesh on the CPU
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


#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORBAKER_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORBAKER_H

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

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#include "AssetConverterLib_CMaterialSurfaceSampler.h"
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

#ifndef GUCEF_SFX_CIMPOSTORMATH_H
#include "gucefSFX_CImpostorMath.h"
#define GUCEF_SFX_CIMPOSTORMATH_H
#endif /* GUCEF_SFX_CIMPOSTORMATH_H ? */

#ifndef GUCEF_SFX_CIMPOSTORDEFINITION_H
#include "gucefSFX_CImpostorDefinition.h"
#define GUCEF_SFX_CIMPOSTORDEFINITION_H
#endif /* GUCEF_SFX_CIMPOSTORDEFINITION_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Bakes the impostor atlases of a mesh (the layout of SFX::CImpostorMath and SFX::CImpostorDefinition): for every
 *  frame direction of the grid the mesh is seen along that direction in an orthographic view of the square through the
 *  centre with the half size 'radius', and the frame holds per texel the base colour and coverage (albedo atlas) and the
 *  normal and depth (normal atlas).
 *
 *  The view is evaluated on the CPU, deterministically: every texel casts a ray along -direction at the triangles of the
 *  mesh (the bounding volume hierarchy of gucefGEOMETRY), the nearest accepted hit shades the texel. Back faces of a
 *  single sided surface and texels of a masked surface below the alpha cutoff do not stop the ray. The colour, the opacity and the
 *  normal of a hit are those of ASSETCONVERTER::CMaterialSurfaceSampler, read from the largest picture. The colour is written to the
 *  albedo atlas as sRGB; the normal is flipped on the back face of a double sided surface. The colour and normal of uncovered texels
 *  are copied from covered texels nearby ('dilation' texels at most) inside their frame, so bilinear sampling at the silhouette does
 *  not darken; their coverage stays 0.
 *
 *  Alpha blended surfaces are composited front to back along the ray: the colour of a texel is the composite colour, its coverage the
 *  accumulated opacity, and the normal and depth are those of the layer that contributes most (a stack of translucent layers has no
 *  single surface); the result is marked 'blended', which the impostor material has to draw with alpha blending and without depth
 *  write, as the material of the surface does. A ray stops at the first
 *  opaque or masked hit.
 *
 *  Refused (Bake returns false and names the sub mesh): a surface with emission. The atlases carry base colour, coverage, normal
 *  and depth; a lit impostor scales the base colour with the light, so an emission that adds to the lit colour has no channel.
 */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CImpostorBaker
{
    public:

    typedef GUCEF::vector< IMAGE::TPixelMapPtr > TPixelMapPtrVector;

    class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP SSettings
    {
        public:

        UInt32 framesPerSide;               /**< frames per side of the grid, at least 1 */
        UInt32 atlasSize;                   /**< texels per side of both atlases: a multiple of the frames per side */
        SFX::CImpostorMath::TMapping mapping;
        UInt32 dilation;                    /**< the number of texels that colour reaches into the uncovered area */
        bool hasSphere;                     /**< centre and radius are given, else the sphere around the middle of the box that has all vertices is used */
        SFX::CImpostorMath::TVector3 centre;
        Float32 radius;

        SSettings( void );
    };

    class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP SResult
    {
        public:

        UInt32 framesPerSide;
        UInt32 atlasSize;
        SFX::CImpostorMath::TMapping mapping;
        SFX::CImpostorMath::TVector3 centre;
        Float32 radius;
        bool blended;                           /**< a surface is alpha blended: the coverage is fractional, the material blends */
        GUCEF::vector< UInt8 > albedoAlpha;     /**< atlasSize^2 RGBA8: sRGB colour, linear coverage */
        GUCEF::vector< UInt8 > normalDepth;     /**< atlasSize^2 RGBA8: 0.5 + 0.5 normal, 0.5 + 0.5 dot( p - centre, d ) / radius */

        SResult( void );
    };

    CImpostorBaker( void );

    ~CImpostorBaker();

    /**
     *  The maps that a sampler needs for a bake: the EMaps bits of ASSETCONVERTER::CMaterialSurfaceSampler::SetMesh(). A bake uses no
     *  mipmaps of the pictures
     */
    static const UInt32 SurfaceMaps = ASSETCONVERTER::CMaterialSurfaceSampler::MAP_COLOUR | ASSETCONVERTER::CMaterialSurfaceSampler::MAP_NORMAL;

    /**
     *  Bakes the atlases of the mesh of the sampler. False, with the reason in 'problem', for a sampler without a mesh with triangles, a
     *  size that is not a multiple of the frames per side or a bounding sphere of radius 0.
     */
    bool Bake( const ASSETCONVERTER::CMaterialSurfaceSampler& surfaces, const SSettings& settings, SResult& result, CORE::CString& problem );

    /**
     *  The box that stands for the mesh (the body of SFX::CImpostorDefinition), from the points of the surface that the frames see: their mean,
     *  sizes in the proportion of their spread, and as much of the view covered as the mean of the frames. False when nothing is covered
     */
    static bool MeasureBody( const SResult& result, SFX::CImpostorMath::TVector3& centre, SFX::CImpostorMath::TVector3& halfSize, SFX::CImpostorMath::TVector3& linearColour );

    /** The definition document of a result: names of the two atlas resources, alpha cutoff 0.5 (0 for a blended result), the body */
    static SFX::CImpostorDefinition MakeDefinition( const SResult& result, const CORE::CString& name, const CORE::CString& albedoAlphaResource, const CORE::CString& normalDepthResource );

    /**
     *  The number of levels that an atlas can have, 1 for none below the atlas: every level halves the frames exactly, so that no
     *  texel mixes two frames, and the frames of the last level have at least SmallestFrame texels per side. The shader
     *  (GUCEF_Impostor_Level) follows the same rule
     */
    static UInt32 GetLevelCount( UInt32 atlasSize, UInt32 framesPerSide );

    static const UInt32 SmallestFrame = 16;

    /**
     *  The levels of both atlases, the atlases first. The colour is averaged in linear light and the normals as vectors, both
     *  weighted by the coverage. For a result that is not blended the coverage of a level is scaled so that as much of it is
     *  above the cutoff as of the atlas
     */
    static bool MakeLevels( const SResult& result, UInt32 levelCount, TPixelMapPtrVector& albedoAlpha, TPixelMapPtrVector& normalDepth );

    /** The two atlases with one level as DDS files (RGBA8 sRGB for the albedo atlas, RGBA8 for the normal atlas) */
    static bool WriteAtlases( const SResult& result, CORE::CDynamicBuffer& albedoAlpha, CORE::CDynamicBuffer& normalDepth );

    /** The levels of an atlas as a DDS file of RGBA8 */
    static bool WriteLevels( const TPixelMapPtrVector& levels, bool isSrgb, CORE::CDynamicBuffer& file );

    /** The atlases back from DDS files; false when a file is no RGBA8 texture of a square size */
    static bool ReadAtlas( const CORE::CDynamicBuffer& file, UInt32& size, GUCEF::vector< UInt8 >& rgba );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CIMPOSTORBAKER_H ? */

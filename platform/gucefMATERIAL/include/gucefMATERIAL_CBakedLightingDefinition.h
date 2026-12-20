/*
 *  gucefMATERIAL: The baked lighting of a scene: lightmap pages, the placed meshes that sample them, reflection probes,
 *  light probe fields and the bake modes of lights, the data of a ".gupbake.<codec>" file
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

#ifndef GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H
#define GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H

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

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_MATERIAL_MACROS_H
#include "gucefMATERIAL_macros.h"
#define GUCEF_MATERIAL_MACROS_H
#endif /* GUCEF_MATERIAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace MATERIAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The baked lighting of a cooked scene. Stored as "<scene>.gupbake.<codec>" ("format": "gupbake"): the data store codec
 *  is the last extension of the file name; a name that ends in ".gupbake" is read as JSON. The arrays of the probe fields
 *  and the per instance lightmap biases are in the binary companion file (CBakedLightingData, "probesFile"), which the
 *  entries here address by byte offset and length.
 *
 *  - Nodes, instance batches and lights are named as the scene file names them; textures and cubes are resource names.
 *  - Lightmap coordinates: uv' = uv * scaleBias.xy + scaleBias.zw in the uv space of the cooked mesh (v down).
 *  - 'sourceBasis' (row major 3x3) maps a direction of the source frame ('sourceAxes', the frame of the lightmap
 *    directionality and of the probe coefficients) to the scene frame: d_scene = M d_source.
 *  - Distances are scene units.
 *
 *  The nested classes are value types with public members: they are the entries of the file.
 */
class GUCEF_MATERIAL_PUBLIC_CPP CBakedLightingDefinition : public CORE::CIDataNodeSerializable
{
    public:

    static const char* const FormatName;        /**< "gupbake" */
    static const UInt32 FormatVersion = 1;
    static const char* const FileExtension;     /**< "gupbake": the first of the two extensions, the codec is the second */
    static const char* const DefaultCodec;      /**< "json": the codec of a file name that ends in the format extension */

    /** How the texels of a lightmap page encode the light */
    enum ELightmapEncoding
    {
        LIGHTMAPENCODING_UNREAL_HQ = 0      ,   /**< Unreal high quality: two coefficient textures stacked vertically, log luminance */
        LIGHTMAPENCODING_UNREAL_LQ          ,   /**< Unreal low quality: two coefficient textures stacked vertically */
        LIGHTMAPENCODING_LINEAR             ,   /**< linear HDR irradiance (Unity, GUCEF bakes) */
        LIGHTMAPENCODING_LINEAR_DIRECTIONAL ,   /**< linear HDR irradiance with a dominant direction map, see CPage::direction */
        LIGHTMAPENCODING_SHADOW_DISTANCE_FIELD, /**< Unreal stationary light shadow map: a signed distance per channel */
        LIGHTMAPENCODING_SHADOWMASK         ,   /**< Unity shadow mask: the occlusion per channel */

        LIGHTMAPENCODING_COUNT
    };

    enum EReflectionShape
    {
        REFLECTIONSHAPE_SPHERE = 0  ,
        REFLECTIONSHAPE_BOX         ,

        REFLECTIONSHAPE_COUNT
    };

    /** Which roughness each mip of a prefiltered cube holds */
    enum EMipConvention
    {
        MIPCONVENTION_UNREAL = 0    ,
        MIPCONVENTION_UNITY         ,
        MIPCONVENTION_FILAMENT      ,

        MIPCONVENTION_COUNT
    };

    enum EBakeMode
    {
        BAKEMODE_REALTIME = 0       ,   /**< drawn at run time on everything */
        BAKEMODE_MIXED              ,   /**< indirect light baked, direct light at run time masked by a shadow map channel */
        BAKEMODE_BAKED              ,   /**< entirely in the lightmaps: not drawn on lightmapped objects */

        BAKEMODE_COUNT
    };

    enum EProbeFieldKind
    {
        PROBEFIELDKIND_TETRAHEDRA = 0   ,   /**< Unity: probes at positions, tetrahedralised */
        PROBEFIELDKIND_BRICKS           ,   /**< Unreal volumetric lightmap */
        PROBEFIELDKIND_SAMPLES          ,   /**< Unreal indirect lighting cache samples with a radius */
        PROBEFIELDKIND_GRID             ,   /**< a regular grid (GUCEF bakes) */

        PROBEFIELDKIND_COUNT
    };

    /** A lightmap page: the texture of the light and the textures that go with it */
    class GUCEF_MATERIAL_PUBLIC_CPP CPage
    {
        public:

        ELightmapEncoding encoding;
        CORE::CString texture;              /**< resource name */
        CORE::CString direction;            /**< dominant direction map: the light along a normal n is the texel of the light times
                                                 ( n . ( rgb - 0.5 ) x directionScale + 0.5 ) / alpha; empty: none */
        Float32 directionScale;             /**< 1: the direction maps of Unity, 2: vectors up to the length 1 */
        CORE::CString skyOcclusion;         /**< the bent normal ( rgb x 2 - 1 ) and the visibility ( alpha ) of the sky, for a sky light that
                                                 is not in the light of the page; empty: none */
        CORE::CString aoMask;               /**< red: how much of the light from around is free, 1 for all of it. It lowers the light that is
                                                 not baked: ambient light, reflections, the baked specular light; empty: none */
        UInt32 width;
        UInt32 height;

        CPage( void );
    };
    typedef GUCEF::vector< CPage > TPageVector;

    /** The baked lighting of one placed mesh (a scene node with entities) or of one instance batch */
    class GUCEF_MATERIAL_PUBLIC_CPP CBinding
    {
        public:

        CORE::CString node;                 /**< the scene node; empty for an instance batch */
        CORE::CString batch;                /**< the instance batch; empty for a node */
        UInt32 lod;                         /**< the mesh level of detail the data belongs to */
        UInt32 uvSet;                       /**< the texture coordinate set of the lightmap coordinate */
        Int32 page;                         /**< index into the pages; -1: no lightmap */
        Float32 scaleBias[ 4 ];
        Float32 coefficientScale[ 4 ][ 4 ]; /**< Unreal: the decode of the coefficient texels; else 1 */
        Float32 coefficientAdd[ 4 ][ 4 ];   /**< Unreal: the decode of the coefficient texels; else 0 */
        Int32 shadowPage;                   /**< index into the pages; -1: no shadow map */
        Float32 shadowScaleBias[ 4 ];
        CORE::CString channelLights[ 4 ];   /**< the light node per shadow map channel; empty: the channel is not used */
        Float32 invPenumbra[ 4 ];           /**< per shadow map channel */
        UInt32 instanceBiasesOffset;        /**< byte offset of the block of instance biases in the probes file; 0: none */
        UInt32 instanceBiasesLength;        /**< byte length of that block */
        bool usesProbes;                    /**< no valid lightmap: the probe field lights the mesh */

        CBinding( void );

        /** Whether the coefficients are those of a page without coefficients: scale 1, add 0 */
        bool HasIdentityCoefficients( void ) const;
    };
    typedef GUCEF::vector< CBinding > TBindingVector;

    /** A baked reflection probe: a prefiltered cube at a node and the volume in which it applies */
    class GUCEF_MATERIAL_PUBLIC_CPP CReflectionProbe
    {
        public:

        CORE::CString node;
        EReflectionShape shape;
        Float32 radius;                     /**< sphere: the influence radius */
        Float32 box[ 3 ];                   /**< box: full size along the axes of the node */
        Float32 offset[ 3 ];                /**< box: the centre relative to the node, in the frame of the node */
        Float32 blend;                      /**< blend distance (Unity) or box transition distance (Unreal) */
        bool boxProjection;
        Float32 captureOffset[ 3 ];         /**< where the cube was captured relative to the node, in the frame of the node */
        Float32 intensity;
        Float32 averageBrightness;
        Int32 priority;                     /**< Unity importance */
        CORE::CString cube;                 /**< resource name of the cube texture */
        EMipConvention mips;

        CReflectionProbe( void );
    };
    typedef GUCEF::vector< CReflectionProbe > TReflectionProbeVector;

    /** A light probe field: its kind and where its block is in the probes file */
    class GUCEF_MATERIAL_PUBLIC_CPP CProbeField
    {
        public:

        EProbeFieldKind kind;
        UInt32 offset;                      /**< byte offset of the block in the probes file */
        UInt32 length;                      /**< byte length of the block */

        CProbeField( void );
    };
    typedef GUCEF::vector< CProbeField > TProbeFieldVector;

    /** How the baked lighting treats a light of the scene */
    class GUCEF_MATERIAL_PUBLIC_CPP CLight
    {
        public:

        CORE::CString node;
        EBakeMode bakeMode;
        Int32 shadowChannel;                /**< shadow map channel of a mixed light; -1: none */

        CLight( void );
    };
    typedef GUCEF::vector< CLight > TLightVector;

    CORE::CString source;                   /**< "unreal", "unity" or "gucef" */
    CORE::CString sourceAxes;               /**< "unreal", "unity" or "scene" */
    Float32 sourceBasis[ 9 ];               /**< row major, source frame to scene frame; identity by default */
    CORE::CString probesFile;               /**< resource name of the ".gupprobes" file; empty: none */
    TPageVector pages;
    TBindingVector bindings;
    TReflectionProbeVector reflectionProbes;
    TProbeFieldVector probeFields;
    TLightVector lights;
    Float32 reflectionIntensity;            /**< factor of all reflection probes; 1 */
    Float32 directionalSpecular;            /**< factor of the specular light of the dominant direction of the lightmaps; 1, 0 for none */

    CBakedLightingDefinition( void );
    CBakedLightingDefinition( const CBakedLightingDefinition& src );
    virtual ~CBakedLightingDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CBakedLightingDefinition& operator=( const CBakedLightingDefinition& src );

    /** Whether the definition holds anything: pages, bindings, reflection probes or probe fields */
    bool IsEmpty( void ) const;

    /**
     *  Bindings of exactly one node or batch, page indices within the pages, finite numbers, page sizes above 0 for pages
     *  with a texture, probes with a node and a cube, positive radius and box sizes, an orthonormal source basis,
     *  lights with a node and a shadow channel below 4
     */
    bool Validate( CORE::CString& problem ) const;

    /** The light entry of a node; NULL when there is none */
    const CLight* FindLight( const CORE::CString& node ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    static const char* EncodingToString( ELightmapEncoding encoding );
    static bool StringToEncoding( const CORE::CString& text, ELightmapEncoding& encoding );
    static const char* ShapeToString( EReflectionShape shape );
    static bool StringToShape( const CORE::CString& text, EReflectionShape& shape );
    static const char* MipConventionToString( EMipConvention mips );
    static bool StringToMipConvention( const CORE::CString& text, EMipConvention& mips );
    static const char* BakeModeToString( EBakeMode mode );
    static bool StringToBakeMode( const CORE::CString& text, EBakeMode& mode );
    static const char* ProbeFieldKindToString( EProbeFieldKind kind );
    static bool StringToProbeFieldKind( const CORE::CString& text, EProbeFieldKind& kind );

    /** The data store codec of a file name: its last extension; DefaultCodec for a name that ends in ".gupbake" or has no extension */
    static CORE::CString GetCodecOfFileName( const CORE::CString& fileName );

    /** Reads a ".gupbake.<codec>" (or ".gupbake") file at a VFS path with the codec of its name and validates it */
    static bool Load( const CORE::CString& vfsPath, CBakedLightingDefinition& out, CORE::CString& problem );

    /** The same for a definition that is read from an access, with the codec of 'fileName' (the resource name, for example) */
    static bool Load( CORE::CIOAccess& access, const CORE::CString& fileName, CBakedLightingDefinition& out, CORE::CString& problem );

    /** Writes the definition to a VFS path with the codec of its name; false for an invalid definition */
    static bool Save( const CORE::CString& vfsPath, const CBakedLightingDefinition& definition, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MATERIAL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_MATERIAL_CBAKEDLIGHTINGDEFINITION_H ? */

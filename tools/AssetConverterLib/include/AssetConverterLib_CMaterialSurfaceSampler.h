/*
 *  AssetConverterLib: reads what the materials of a mesh show at a point of its surface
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

#ifndef ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H
#define ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

#ifndef ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H
#include "AssetConverterLib_CAssetTextureReference.h"
#define ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETTEXTUREREFERENCE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CAssetScene;
class CConversionReport;

/**
 *  Reads what the materials of a mesh show at a point of its surface: colour, opacity, normal, roughness, metalness, occlusion and
 *  emission, in linear values. For everything that sees a mesh by rays on the processor: a bake from mesh to mesh, impostors, the
 *  comparison of two meshes.
 *
 *  Textures are read as glTF defines them: each has its set of texture coordinates, its KHR_texture_transform (uv' = T * R * S * uv,
 *  a tiling of 0 taken as 1) and its wrap modes. The colour and the emission are sRGB, the rest is linear. The vertex colours multiply
 *  the base colour when the surface asks for it.
 *
 *  The pictures are read bilinearly. A footprint above that of a texel also uses their mipmaps, made in linear light, with normals of
 *  unit length and the colour of surfaces with opacity weighted by it; the texels per unit of a triangle come from its texture
 *  coordinates. A normal picture whose blue is 0 everywhere has two channels (as BC5 is decoded): its z follows from x and y.
 *
 *  Set up with SetMesh() for a mesh of a scene, or piece by piece with AddPicture(), AddSurface() and SetGeometry(). The functions that
 *  read the surface can be called by many threads at once after that, and do not allocate.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CMaterialSurfaceSampler
{
    public:

    /** The pictures that SetMesh() reads */
    enum EMaps
    {
        MAP_COLOUR = 1,                     /**< the colour with the opacity */
        MAP_NORMAL = 2,
        MAP_ROUGHNESS_METALNESS = 4,
        MAP_OCCLUSION = 8,
        MAP_EMISSION = 16,
        MAP_ALL = 31
    };

    /** How a picture is looked up */
    class ASSETCONVERTERLIB_PUBLIC_CPP CMap
    {
        public:

        Int32 picture;                      /**< the index that AddPicture() gave, -1 for none */
        UInt32 uvSet;
        bool hasTransform;                  /**< whether offset, tiling and rotation apply */
        Float32 offset[ 2 ];
        Float32 tiling[ 2 ];
        Float32 rotation;                   /**< radians */
        IMAGE::TWrapMode wrapS;
        IMAGE::TWrapMode wrapT;

        CMap( void );

        /** The texture coordinates after the transform */
        void Transform( Float32& u, Float32& v ) const;
    };

    /** What a submesh is shaded with. The factors are linear and multiply the pictures */
    class ASSETCONVERTERLIB_PUBLIC_CPP CSurface
    {
        public:

        CMap baseColour;                    /**< RGB colour in sRGB, A opacity */
        CMap metallicRoughness;             /**< G roughness, B metalness */
        CMap normal;                        /**< RGB x, y and z, green up */
        CMap occlusion;                     /**< R */
        CMap emission;                      /**< RGB in sRGB */
        Float32 baseColourFactor[ 4 ];
        Float32 roughnessFactor;
        Float32 metalnessFactor;
        Float32 normalScale;                /**< of x and y */
        Float32 occlusionStrength;
        Float32 emissionFactor[ 3 ];        /**< with the strength of the emission */
        TAlphaMode alphaMode;
        Float32 alphaCutoff;
        bool doubleSided;
        bool useVertexColours;              /**< the vertex colours multiply the base colour and the opacity */

        /** White, opaque, single sided, roughness and metalness 1 */
        CSurface( void );
    };

    /** A point of the surface */
    class ASSETCONVERTERLIB_PUBLIC_CPP CHit
    {
        public:

        UInt32 subMesh;
        UInt32 triangle;                    /**< of the submesh */
        Float32 u;                          /**< the weight of the second corner of the triangle */
        Float32 v;                          /**< the weight of the third corner; the first has 1 - u - v */
        Float32 footprint;                  /**< the side of the area that the sample stands for, in units of the mesh: it chooses the mipmap of the pictures. 0 reads the largest one */

        CHit( void );
    };

    /** What the surface shows there. The values are the products of factors, pictures and vertex colours, not limited to 0..1 */
    class ASSETCONVERTERLIB_PUBLIC_CPP CSample
    {
        public:

        Float32 colour[ 3 ];
        Float32 opacity;                    /**< of the material before a cutoff; 1 for an opaque one */
        MATH::TFloat32Vector3D normal;      /**< of unit length in the space of the mesh, on the front side of the triangle */
        Float32 roughness;                  /**< perceptual */
        Float32 metalness;
        Float32 occlusion;                  /**< 1: nothing is occluded */
        Float32 emission[ 3 ];

        CSample( void );
    };

    CMaterialSurfaceSampler( void );

    ~CMaterialSurfaceSampler();

    /** Without mesh, surfaces and pictures. Whether mipmaps are used stays as it is */
    void Clear( void );

    /**
     *  Whether surfaces get the mipmaps of their pictures (default true). Without, every footprint reads the largest picture, and the time
     *  and memory of the mipmaps are saved. For the surfaces that are added after it
     */
    void SetUsesMipmaps( bool usesMipmaps );
    bool GetUsesMipmaps( void ) const;

    /**
     *  Replaces what there is by a mesh and the materials and pictures that its submeshes use in the scene. The mesh does not have to be one
     *  of the scene, only its material indices count; it has to stay alive and unchanged while the sampler is used. The operations of a
     *  texture are applied to its sources. A picture that cannot be read is a warning in the report, and the surface is without it; a texture
     *  that is marked missing is left out without one. An unlit material has only its colour and opacity.
     *
     *  Pictures that were read are kept for the next mesh, until Clear().
     *
     *  @param maps the EMaps bits of the pictures to read. The factors of the surfaces are set for all
     *  @return false, with the reason in 'problem' and without mesh and surfaces, for a mesh without triangles or a material that has no fixed
     *          surface (a material graph, a decal, a cube texture, a set of texture coordinates that no mesh has)
     */
    bool SetMesh( const CAssetScene& scene, const CAssetMesh& mesh, CConversionReport& report, CORE::CString& problem, UInt32 maps = MAP_ALL );

    /**
     *  Adds a picture of 1, 3 or 4 channels of 8 bits; one channel counts as grey. It is shared, not copied, and has to stay unchanged.
     *  Its index, -1 when it is not supported
     */
    Int32 AddPicture( const IMAGE::TPixelMapPtr& picture );

    /**
     *  Reads a further texture whose channels are data, for SampleData(). 'map' has no picture afterwards when it cannot be read, which is a warning in the report.
     *  Like SetMesh() it is not for use while others read
     *  @return false, with the reason, for a texture that has no fixed place on a mesh
     */
    bool AddDataMap( const CAssetScene& scene, const CORE::CString& materialName, const CAssetTextureReference& reference, CMap& map, CConversionReport& report, CORE::CString& problem );

    /** Adds the surface of the next submesh, after the pictures it uses. A submesh without one has the default surface */
    void AddSurface( const CSurface& surface );

    /** The triangles to read from; the mesh has to stay alive and unchanged while the sampler is used. False for a mesh without triangles */
    bool SetGeometry( const CAssetMesh& mesh );

    UInt32 GetSurfaceCount( void ) const;

    /** The size of the picture with the index of a CMap; false when there is no such picture */
    bool GetPictureSize( Int32 picture, UInt32& width, UInt32& height ) const;

    /** The surface of a submesh, the default surface when it has none */
    const CSurface& GetSurface( UInt32 subMesh ) const;

    /** The mesh that is read from, GUCEF_NULL without one */
    const CAssetMesh* GetMesh( void ) const;

    /** Reads the surface; false, with 'sample' unchanged, when there is no such triangle */
    bool Sample( const CHit& hit, CSample& sample ) const;

    /** Only the colour and the opacity of Sample(), as RGBA: enough to know whether a ray goes on behind the hit */
    bool SampleColour( const CHit& hit, Float32 colour[ 4 ] ) const;

    /** The channels of a map of AddDataMap() at the hit, as they are in the picture; false, with 'value' unchanged, without a picture or texture coordinates */
    bool SampleData( const CHit& hit, const CMap& map, Float32 value[ 4 ] ) const;

    /** Only the normal of Sample() */
    bool SampleNormal( const CHit& hit, MATH::TFloat32Vector3D& normal ) const;

    /** The unit normal of the plane of a triangle on its front side, +Y for a triangle without an area; false when there is no such triangle */
    bool GetFaceNormal( UInt32 subMesh, UInt32 triangle, MATH::TFloat32Vector3D& normal ) const;

    private:

    /** What the mipmaps of a picture are made for */
    enum EUse
    {
        USE_COLOUR = 0,
        USE_COLOUR_WITH_OPACITY,
        USE_NORMAL,
        USE_DATA,
        USE_COUNT
    };

    /** The texels of one size of a picture */
    class ASSETCONVERTERLIB_PUBLIC_CPP CLevel
    {
        public:

        IMAGE::TPixelMapPtr picture;
        const UInt8* texels;
        UInt32 width;
        UInt32 height;
        UInt32 channels;

        CLevel( void );
        explicit CLevel( const IMAGE::TPixelMapPtr& map );
    };
    typedef GUCEF::vector< CLevel > TLevelVector;

    class ASSETCONVERTERLIB_PUBLIC_CPP CPicture
    {
        public:

        CLevel largest;
        TLevelVector mipmaps[ USE_COUNT ];  /**< below the largest one, empty for a use without them */
        bool hasZ;                          /**< false: the third channel holds nothing, the z of a normal follows from the other two */

        CPicture( void );
    };

    /** A triangle with what a hit in it needs */
    class ASSETCONVERTERLIB_PUBLIC_CPP CCorners
    {
        public:

        const CAssetSubMesh* subMesh;
        UInt32 vertexCount;
        UInt32 vertex[ 3 ];
        Float32 weight[ 3 ];
        MATH::TFloat32Vector3D edge1;
        MATH::TFloat32Vector3D edge2;

        CCorners( void );

        MATH::TFloat32Vector3D GetFaceNormal( void ) const;

        /** The interpolated texture coordinates of a set; false when the submesh has none */
        bool GetUv( UInt32 set, Float32& u, Float32& v ) const;
    };

    typedef GUCEF::vector< CSurface > TSurfaceVector;
    typedef GUCEF::vector< CPicture > TPictureVector;
    typedef GUCEF::map< CORE::CString, Int32 > TPictureIndexMap;

    bool GetCorners( UInt32 subMesh, UInt32 triangle, CCorners& corners ) const;
    bool GetCorners( const CHit& hit, CCorners& corners ) const;

    void ReadColour( const CSurface& surface, const CCorners& corners, Float32 footprint, Float32 colour[ 4 ] ) const;
    void ReadNormal( const CSurface& surface, const CCorners& corners, Float32 footprint, MATH::TFloat32Vector3D& normal ) const;

    /** The value of a map as RGBA, the colours linear; false, with 'value' unchanged, without a picture or texture coordinates */
    bool ReadMap( const CMap& map, EUse use, const CCorners& corners, Float32 footprint, Float32 value[ 4 ] ) const;

    /** The bilinear value of a level at texture coordinates */
    void ReadLevel( const CLevel& level, const CMap& map, bool isColour, Float32 u, Float32 v, Float32 value[ 4 ] ) const;

    /** Makes the mipmaps of the picture of a map */
    void PrepareMap( const CMap& map, EUse use );

    /** Sets a map from a slot of a material; false, with the reason, when the slot has no fixed surface */
    bool LoadMap( const CAssetScene& scene, const CORE::CString& materialName, const CAssetTextureReference& reference, bool isWanted, CMap& map, CConversionReport& report, CORE::CString& problem );

    /** The surface of a submesh; false, with the reason, when its material has no fixed surface */
    bool LoadSurface( const CAssetScene& scene, const CAssetSubMesh& subMesh, UInt32 index, UInt32 maps, CSurface& surface, CConversionReport& report, CORE::CString& problem );

    CMaterialSurfaceSampler( const CMaterialSurfaceSampler& src );              /**< not implemented */
    CMaterialSurfaceSampler& operator=( const CMaterialSurfaceSampler& src );   /**< not implemented */

    TSurfaceVector m_surfaces;
    CSurface m_defaultSurface;
    TPictureVector m_pictures;
    TPictureIndexMap m_readPictures;        /**< by sources and operations: the pictures that SetMesh() read */
    const CAssetMesh* m_mesh;
    bool m_usesMipmaps;
    Float32 m_linear[ 256 ];                /**< the linear values of the sRGB bytes */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMATERIALSURFACESAMPLER_H ? */

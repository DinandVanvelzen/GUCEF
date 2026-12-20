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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "Compositor/OgreCompositorWorkspaceListener.h"
#include "OgreTextureGpu.h"

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H
#include "pluginglueOGRENEXT_COgreNextVirtualTextureVolume.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTVIRTUALTEXTUREVOLUME_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre {

class CompositorPassSceneDef;

}

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class COgreNextHlmsPbs;
class COgreNextMaterialExtension;

/**
 *  Runtime virtual textures: the surface of the ground, or of whatever else lies in a box, seen from above and kept in textures that other materials read at
 *  the place of their pixels. A mesh that stands on the ground can take its colour, its normal and its roughness that way.
 *
 *  There are up to MaxVolumes boxes at once (COgreNextVirtualTextureVolume), each with levels around the camera. A box has a surface, its height, or both: texture arrays with
 *  a layer for each level:
 *
 *    - the base colour in sRGB with the coverage
 *    - the normal (x and z in the box), the roughness and the metalness
 *    - the height in the box from 0 to 1 with 16 bits, and the coverage
 *
 *  Update() moves the levels to the camera. The texels that come in are drawn at the start of the next frame of the compositor, each strip into a texture of its own and
 *  from there to its place, so that a camera that moves slowly costs little. What is drawn are the objects of the render queues below EndQueue whose visibility flags match
 *  SetVisibilityMask(), with the shaders of their own materials, material graphs included: only the output differs. Transparent
 *  materials and those that sample a virtual texture are left out by the shaders. Objects of another HLMS than the PBS of GUCEF have no such output, so
 *  the visibility mask has to leave them out.
 *
 *  A datablock samples a volume when its extension says so (SetSampling()). Behind the graph and the textures of the material the piece multiplies the
 *  base colour, and replaces the normal and roughness and metalness, each as far as the texture covers the place. Its values are variables that
 *  the later pieces of the datablock can read:
 *
 *    - float4 gucefRvtBaseColour: the linear base colour and the coverage
 *    - float3 gucefRvtNormal: the normal in the world
 *    - float2 gucefRvtRoughnessMetallic
 *    - float2 gucefRvtHeight: the height in the world (y) and its coverage
 *
 *  Decals lie below the virtual texture.
 *
 *  The layers have mipmaps (SetMipCount()), made from each strip that is drawn: a texel of a mipmap belongs to one strip, so nothing beside the strip is touched.
 *  A pixel takes the finest level around it whose mipmaps reach the size of the pixel on the ground, with an anisotropic filter.
 *
 *  With SetCompressed() the surface is kept in blocks that the graphics card encodes strip by strip: the colour in BC7 and the normal, roughness and metalness in BC5. The texture of the
 *  normals then has two layers for each level: first those of the normals, behind them those of the roughness and the metalness. The height is never compressed. The
 *  render systems that copy integer texels into blocks are OpenGL from 4.3 on and Vulkan; on others, or without the formats, the textures stay uncompressed.
 *  The levels move in larger steps with mipmaps and blocks, see COgreNextVirtualTextureVolume::SetGranularity().
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextRuntimeVirtualTexture : public COgreNextHlmsPassFeature ,
                                                                            private Ogre::CompositorWorkspaceListener
{
    public:

    static const Int32 Order = 400;

    enum ELimits
    {
        MaxVolumes = 2,
        EndQueue = 200      /**< the render queues of the sky and of what is drawn on the picture come later */
    };

    enum EMipmaps
    {
        MaxMipCount = 6,
        DefaultMipCount = 4,    /**< down to an eighth of the resolution, where the next levels take over */
        MaxAnisotropy = 4
    };

    enum ESampling
    {
        SAMPLE_BASE_COLOUR = 1,
        SAMPLE_NORMAL = 2,
        SAMPLE_ROUGHNESS_METALLIC = 4
    };

    COgreNextRuntimeVirtualTexture( void );

    virtual ~COgreNextRuntimeVirtualTexture();

    /** Before volumes are added. The feature is in the list of 'hlms' until Destroy() */
    bool Create( COgreNextHlmsPbs& hlms, Ogre::SceneManager* sceneManager, CORE::CString& problem );

    void Destroy( void );

    bool IsCreated( void ) const;

    /** The number of mipmaps of the volumes that are added after it, 1 for the full size only. A small resolution has fewer */
    void SetMipCount( UInt32 mipCount );

    UInt32 GetMipCount( void ) const;

    /** Whether the volumes that are added after it have compressed surfaces: true by default, without an effect where IsCompressionSupported() is false */
    void SetCompressed( bool isCompressed );

    bool IsCompressed( void ) const;

    /** Whether the render system can fill compressed textures from the graphics card. With a render system only */
    static bool IsCompressionSupported( void );

    /** The size in bytes of the textures of a volume; those that the strips are drawn into are in 'working' */
    UInt64 GetTextureSize( UInt32 volume, UInt64& working ) const;

    /** Adds a box with its levels; 'name' is unique. False with the reason when there are MaxVolumes already or the textures cannot be made */
    bool AddVolume( const CORE::CString& name, const COgreNextVirtualTextureVolume& volume, bool hasSurface, bool hasHeight, CORE::CString& problem );

    UInt32 GetVolumeCount( void ) const;

    /** The index of a volume for SetSampling(), -1 when there is none of the name */
    Int32 FindVolume( const CORE::CString& name ) const;

    /** To place it anew or to mark parts of it as changed. The number of levels and their resolution stay. 'index' is below GetVolumeCount() */
    COgreNextVirtualTextureVolume& GetVolume( UInt32 index );

    /** The objects that are drawn into the textures: all by default */
    void SetVisibilityMask( UInt32 mask );

    UInt32 GetVisibilityMask( void ) const;

    /** Without it the materials are drawn as if they sampled nothing. True by default */
    void SetActive( bool isActive );

    bool IsActive( void ) const;

    /** Moves the levels to the camera, at most 'maxLevels' of each volume. What came in is drawn in the next frame */
    void Update( const Ogre::Vector3& camera, UInt32 maxLevels = COgreNextVirtualTextureVolume::MaxLevels );

    /** The number of texels that were drawn since Create() */
    UInt64 GetDrawnTexelCount( void ) const;

    /** Why the last drawing failed, empty when it did not */
    const CORE::CString& GetProblem( void ) const;

    /** NULL when the volume has no such texture. Whether the first two are compressed is in their pixel formats */
    Ogre::TextureGpu* GetColourTexture( UInt32 volume ) const;
    Ogre::TextureGpu* GetNormalTexture( UInt32 volume ) const;
    Ogre::TextureGpu* GetHeightTexture( UInt32 volume ) const;

    /** Lets the material of an extension sample a volume; 'parts' has the values of ESampling to apply, 0 for the variables only. A negative index takes it away */
    static void SetSampling( COgreNextMaterialExtension& extension, Int32 volume, UInt32 parts );

    /** Whether a datablock samples a volume */
    static bool HasSamplers( const COgreNextHlmsPbs& hlms );

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum EOutput
    {
        OUTPUT_COLOUR = 0,
        OUTPUT_NORMAL,
        OUTPUT_HEIGHT,
        OUTPUT_COUNT
    };

    /** The parts of a surface in compressed blocks */
    enum EBlocks
    {
        BLOCKS_COLOUR = 0,
        BLOCKS_NORMAL,
        BLOCKS_ROUGHNESS_METALLIC,
        BLOCKS_COUNT
    };

    typedef GUCEF::vector< Ogre::CompositorPassDef* > TPassVector;

    /** A volume with its textures: 'textures' has the levels, 'targets' what a strip is drawn into with its mipmaps, 'blocks' those with a texel for each block */
    class CVolume
    {
        public:

        CVolume( void );

        CORE::CString name;
        CORE::CString workspaceName;
        COgreNextVirtualTextureVolume volume;
        Ogre::TextureGpu* textures[ OUTPUT_COUNT ];
        Ogre::TextureGpu* targets[ OUTPUT_COUNT ][ MaxMipCount ];
        Ogre::TextureGpu* blocks[ BLOCKS_COUNT ][ MaxMipCount ];
        Ogre::TextureGpu* depth;
        UInt32 mipCount;
        bool isCompressed;
        UInt32 stripSize;
        TPassVector passes;
        Ogre::CompositorWorkspace* workspace;
        COgreNextVirtualTextureVolume::TRegionVector regions;
    };

    bool CreateMaterials( CORE::CString& problem );
    void SetDetail( CVolume& volume, UInt32 mipCount, bool isCompressed ) const;
    void CreateTextures( CVolume& volume, bool hasSurface, bool hasHeight );
    void CreateWorkspace( CVolume& volume, UInt32 index );
    void DestroyVolume( CVolume& volume );
    void DrawRegion( CVolume& volume, const COgreNextVirtualTextureVolume::CRegion& region );
    static void CopyRegion( CVolume& volume, const COgreNextVirtualTextureVolume::CRegion& region );
    static void CopyPart( Ogre::TextureGpu* source, Ogre::TextureGpu* target, UInt32 blockSize, UInt32 mip, UInt32 slice, const UInt32 from[ 2 ], const UInt32 to[ 2 ], const UInt32 size[ 2 ] );

    virtual void allWorkspacesBeginUpdate( void ) GUCEF_VIRTUAL_OVERRIDE;

    COgreNextRuntimeVirtualTexture( const COgreNextRuntimeVirtualTexture& src );              /**< not implemented */
    COgreNextRuntimeVirtualTexture& operator=( const COgreNextRuntimeVirtualTexture& src );   /**< not implemented */

    private:

    COgreNextHlmsPbs* m_hlms;
    Ogre::SceneManager* m_sceneManager;
    Ogre::Camera* m_camera;
    const Ogre::HlmsSamplerblock* m_samplerblock;
    CVolume m_volumes[ MaxVolumes ];
    UInt32 m_volumeCount;
    UInt32 m_visibilityMask;
    UInt32 m_mipCount;
    bool m_isCompressed;
    CORE::CString m_materialNames[ BLOCKS_COUNT + 1 ];
    bool m_isActive;
    UInt64 m_drawnTexels;
    CORE::CString m_problem;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTRUNTIMEVIRTUALTEXTURE_H ? */

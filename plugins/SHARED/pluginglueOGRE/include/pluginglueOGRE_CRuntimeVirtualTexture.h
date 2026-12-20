/*
 *  pluginglueOGRE: The runtime virtual texture of a volume: world height and a clipmap of the terrain surface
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H
#define GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreTexture.h"
#include "OgreMatrix4.h"
#include "OgreVector.h"
#include "OgreQuaternion.h"
#include "OgreMaterialManager.h"

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#include "pluginglueOGRE_CTerrainDefinition.h"
#define GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTERRAINDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace Ogre { class SceneManager; class Camera; class SceneNode; class MultiRenderTarget; class Viewport; }

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The runtime virtual texture of one volume, as Unreal's RuntimeVirtualTextureVolume: a box with its corner at 'corner',
 *  turned by 'orientation' and 'size' long along its local axes. The volume coordinates of a world point are
 *  ( u, h, v ) = the local position divided by the size: u along the local x axis, h along the local y axis (up), v along
 *  the local z axis; the volume holds 0..1 on each.
 *
 *  World height (Unreal's WorldHeight material type): BuildWorldHeight() writes the heights of a terrain into a texture of
 *  16 bit unsigned normalised texels over the volume (h of the terrain surface, 0 outside the terrain), one texel per terrain
 *  vertex: texel i along u lies at u = i / ( n - 1 ), so on a volume that lines up with the terrain grid every texel is a
 *  vertex. GetHeightTextureTransform() gives the scale and offset from ( u, v ) to the texture coordinate.
 *
 *  Surface (Unreal's BaseColor_Normal_Roughness and BaseColor_Normal_Specular): CreateClipmap() makes a camera centred
 *  clipmap of 'levelCount' square levels of 'resolution' texels, level l 'firstLevelSide' x 2^l metres wide in the volume's
 *  local x and z (default: the last level covers the volume). The levels are drawn from above with an orthographic camera
 *  of the volume in the material scheme GetSchemeName(): the terrain materials of CGupTerrainMaterialGenerator have a
 *  technique for it (CGupTerrainSurface in "virtual_texture" mode), every other material draws nothing in it. Two
 *  render targets at once (multiple render targets): the albedo texture (RGB the base colour, A the coverage: 1 where a
 *  surface was drawn, 0 elsewhere) and the normal texture (RG the world normal x and z as 0.5 + 0.5 n, B the roughness, A the
 *  metallic); the levels lie side by side in one atlas per texture. A level is drawn again when the camera moved its centre
 *  by an eighth of its width (the centres snap to that step) or when Invalidate() marked it; Update() draws those.
 *  The atlases have mipmaps (SetMipCount()): each level is then drawn into textures of its own and copied into the atlases, whose
 *  mipmaps the render system makes. The resolution of a level is a multiple of the texels of its smallest mipmap, so the levels
 *  do not mix. The atlases are not compressed: the render systems have no copy from a render target into compressed blocks.
 *  A render system without 2 multiple render targets has no surface clipmap (CreateClipmap() fails with the reason).
 *
 *  CVirtualTextureSampleSubRenderState samples it by the name of the volume (Find()). Use from the render thread.
 *  While it has a clipmap it is a listener of the material manager for its scheme (handleSchemeNotFound()).
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CRuntimeVirtualTexture : public Ogre::MaterialManager::Listener
{
    public:

    typedef GUCEF::vector< Ogre::Vector4 > TVector4Vector;

    enum EMipmaps
    {
        MaxMipCount = 6,
        DefaultMipCount = 4,    /**< down to an eighth of the resolution, where the next levels take over */
        SmallestMipSide = 4     /**< texels along the smallest mipmap of a level */
    };

    /** The material scheme in which the surface of a volume is drawn: "GucefVirtualTexture" */
    static const Ogre::String& GetSchemeName( void );

    /** The volume of the name 'name'; NULL when there is none */
    static CRuntimeVirtualTexture* Find( const CORE::CString& name );

    /** A volume of the name 'name' (unique among the volumes that exist at once) */
    explicit CRuntimeVirtualTexture( const CORE::CString& name );

    virtual ~CRuntimeVirtualTexture() GUCEF_VIRTUAL_OVERRIDE;

    const CORE::CString& GetName( void ) const;

    void SetVolume( const Ogre::Vector3& corner, const Ogre::Quaternion& orientation, const Ogre::Vector3& size );

    const Ogre::Vector3& GetCorner( void ) const;
    const Ogre::Quaternion& GetOrientation( void ) const;
    const Ogre::Vector3& GetSize( void ) const;

    /** The matrix from world space to the volume coordinates ( u, h, v ) */
    const Ogre::Matrix4& GetWorldToVolume( void ) const;

    /** The matrix from the volume coordinates to world space */
    const Ogre::Matrix4& GetVolumeToWorld( void ) const;

    /** The volume coordinates ( u, h, v ) of a world position */
    Ogre::Vector3 GetVolumeCoordinates( const Ogre::Vector3& world ) const;

    /**
     *  The height of the terrain of 'definition' with the heights 'samples' (the corner of its grid with the smallest
     *  column and row at 'origin', as CTerrainBuilder::Build() places it) at world ( x, z ): bilinear between the 4 samples
     *  around it. False outside the grid.
     */
    static bool SampleTerrainHeight( const CTerrainDefinition& definition   ,
                                     const GUCEF::vector< UInt16 >& samples ,
                                     const Ogre::Vector3& origin            ,
                                     Float32 x                              ,
                                     Float32 z                              ,
                                     Float32& height                        );

    /**
     *  The heights texels of the volume for a terrain (see the class): columns along u and rows along v, row 0 at v = 0,
     *  values 0..65535 for h 0..1 (clamped). Without a GPU.
     */
    bool ComputeWorldHeight( const CTerrainDefinition& definition   ,
                             const GUCEF::vector< UInt16 >& samples ,
                             const Ogre::Vector3& origin            ,
                             UInt32& columns                        ,
                             UInt32& rows                           ,
                             GUCEF::vector< UInt16 >& texels        ) const;

    /** Makes (or rewrites) the world height texture of the volume from a terrain in 'resourceGroup' */
    bool BuildWorldHeight( const CTerrainDefinition& definition   ,
                           const GUCEF::vector< UInt16 >& samples ,
                           const Ogre::Vector3& origin            ,
                           const CORE::CString& resourceGroup     ,
                           CORE::CString& problem                 );

    /** The world height texture; empty before BuildWorldHeight() */
    const Ogre::TexturePtr& GetHeightTexture( void ) const;

    /** The scale (x, y) and offset (z, w) from ( u, v ) to the texture coordinate of the height texture */
    const Ogre::Vector4& GetHeightTextureTransform( void ) const;

    /** Whether the render system can draw the surface clipmap (2 or more multiple render targets) */
    static bool IsClipmapSupported( void );

    /** Whether the render system makes the mipmaps of a texture on the graphics card when a part of it is copied into it */
    static bool AreMipmapsSupported( void );

    /** The number of mipmaps of the clipmaps that are made after it, 1 for the full size only; DefaultMipCount by default */
    void SetMipCount( UInt32 mipCount );

    /** The number of mipmaps of the clipmap, which is smaller than that of SetMipCount() for a small resolution, for one that cannot be
     *  halved so often and without AreMipmapsSupported(); that of SetMipCount() without a clipmap */
    UInt32 GetMipCount( void ) const;

    /**
     *  Makes the surface clipmap in 'sceneManager' (textures in 'resourceGroup'): 'levelCount' levels (1 or more) of
     *  'resolution' texels, level 0 'firstLevelSide' metres wide (0: the largest horizontal size of the volume / 2^(levels-1)).
     *  The levels are drawn by the next Update(). Enables the scheme technique of the terrain materials.
     */
    bool CreateClipmap( Ogre::SceneManager& sceneManager           ,
                        UInt32 levelCount                          ,
                        UInt32 resolution                          ,
                        Float32 firstLevelSide                     ,
                        const CORE::CString& resourceGroup         ,
                        CORE::CString& problem                     );

    /** Removes the clipmap (also done by the destructor) */
    void DestroyClipmap( void );

    bool HasClipmap( void ) const;

    UInt32 GetLevelCount( void ) const;
    UInt32 GetResolution( void ) const;
    Float32 GetLevelSide( UInt32 level ) const;

    /** The albedo atlas and the normal atlas (see the class); empty without a clipmap */
    const Ogre::TexturePtr& GetAlbedoTexture( void ) const;
    const Ogre::TexturePtr& GetNormalTexture( void ) const;

    /**
     *  Moves the clipmap to the camera at the world position 'camera' and draws the levels whose centre moved or that were
     *  invalidated, at most 'maxLevels' of them (the finest first; the rest at a later Update()). Returns the number drawn.
     */
    UInt32 Update( const Ogre::Vector3& camera, UInt32 maxLevels = 0xFFFFFFFF );

    /** Marks every level to be drawn again (the surface beneath changed) */
    void Invalidate( void );

    /** Marks the levels that overlap the world box ( minimum, maximum ) to be drawn again */
    void Invalidate( const Ogre::Vector3& minimum, const Ogre::Vector3& maximum );

    /** The number of level draws since the clipmap was made */
    UInt32 GetLevelDrawCount( void ) const;

    /** The rectangles of the levels in the volume coordinates: ( u, v ) of the smallest corner and 1 / width along u and v */
    const TVector4Vector& GetLevelRectangles( void ) const;

    /** The placement of the levels in the atlases: offset (x, y) and scale (z, w) of the texture coordinate */
    const TVector4Vector& GetLevelAtlas( void ) const;

    /** The edge of a level in its own half width (1 texel, below which the level is used), the blend band toward the next level, half a
     *  texel of a level and the number of the smallest mipmap */
    Ogre::Vector4 GetSampleParameters( void ) const;

    /**
     *  The square of 'side' metres of a level along one horizontal axis of a volume of 'volumeSize' metres: the camera at
     *  'camera' (metres from the corner of the volume) snapped to 'snap' metres, the square kept inside the volume, or
     *  centred on it when it is as wide or wider. Returns the smallest coordinate of the square.
     */
    static Float32 ComputeLevelStart( Float32 camera, Float32 side, Float32 volumeSize, Float32 snap );

    /**
     *  The level of the clipmap that the sample shader takes for the volume coordinates ( u, v ), as GUCEF_VT_SelectLevel of
     *  GucefVirtualTexture.glsl: the finest level whose rectangle holds the point more than 'edge' (fraction of the half width)
     *  inside its border (the last level: up to its border); 'blend' 0..1 toward the next level within 'band' of that border. Returns 'count' when no level
     *  holds the point. With mipmaps ('smallestMip' above 0) a level is passed over while 'footprint', the side of the pixel in
     *  texels of the first level, is larger than a texel of its smallest mipmap, and 'edge' grows with the footprint.
     */
    static UInt32 SelectLevel( const Ogre::Vector4* rectangles, UInt32 count, Float32 u, Float32 v, Float32 edge, Float32 band, Float32& blend, Float32 footprint = 0.0f, UInt32 smallestMip = 0 );

    /** For the scheme GetSchemeName(): a technique without passes, so a material without a technique of the scheme draws nothing */
    virtual Ogre::Technique* handleSchemeNotFound( unsigned short schemeIndex         ,
                                                   const Ogre::String& schemeName     ,
                                                   Ogre::Material* originalMaterial   ,
                                                   unsigned short lodIndex            ,
                                                   const Ogre::Renderable* renderable ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    void UpdateTransform( void );
    void ComputeLevelRectangle( UInt32 level, const Ogre::Vector3& cameraLocal, Ogre::Vector4& rectangle ) const;
    void DrawLevel( UInt32 level );

    CRuntimeVirtualTexture( const CRuntimeVirtualTexture& src );                 /**< not implemented */
    CRuntimeVirtualTexture& operator=( const CRuntimeVirtualTexture& src );      /**< not implemented */

    private:

    CORE::CString m_name;
    Ogre::Vector3 m_corner;
    Ogre::Quaternion m_orientation;
    Ogre::Vector3 m_size;
    Ogre::Matrix4 m_worldToVolume;
    Ogre::Matrix4 m_volumeToWorld;
    Ogre::TexturePtr m_heightTexture;
    Ogre::Vector4 m_heightTransform;
    Ogre::SceneManager* m_sceneManager;
    Ogre::TexturePtr m_albedoTexture;
    Ogre::TexturePtr m_normalTexture;
    Ogre::TexturePtr m_levelAlbedo;         /**< what a level is drawn into before it goes to the atlas; empty without mipmaps */
    Ogre::TexturePtr m_levelNormal;
    Ogre::MultiRenderTarget* m_target;
    Ogre::Camera* m_camera;
    Ogre::SceneNode* m_cameraNode;
    GUCEF::vector< Ogre::Viewport* > m_viewports;
    UInt32 m_levelCount;
    UInt32 m_resolution;
    UInt32 m_wantedMipCount;
    UInt32 m_mipCount;
    Float32 m_firstLevelSide;
    TVector4Vector m_levelRectangles;
    TVector4Vector m_levelAtlas;
    GUCEF::vector< bool > m_levelDirty;
    UInt32 m_drawCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CRUNTIMEVIRTUALTEXTURE_H ? */

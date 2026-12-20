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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATERIAL_CSCREENSPACESETTINGS_H
#include "gucefMATERIAL_CScreenSpaceSettings.h"
#define GUCEF_MATERIAL_CSCREENSPACESETTINGS_H
#endif /* GUCEF_MATERIAL_CSCREENSPACESETTINGS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#include "OgreMaterial.h"
#include "OgreMatrix4.h"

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

/**
 *  The screen space effects of the look of a scene (MATERIAL::CScreenSpaceSettings) in a node of the compositor: ambient occlusion, reflections,
 *  depth of field and motion blur, with the formulas of CScreenSpaceCompositor of pluginglueOGRE (GucefPostProcess.any). They work on the depth of
 *  the opaque scene, which a pass without colours draws before the scene.
 *
 *  The ambient occlusion and the reflections are in the materials (GucefScreenSpace_piece_all.any): the occlusion lowers the light from around and not that of
 *  light sources, and a reflection takes the place of the light from around in the specular light, with the reflectance and the roughness of the material in place
 *  of CScreenSpaceSettings::ssrReflectance. It shows the picture of the last frame. The depth of field and the motion blur are passes on the picture.
 *
 *  The class also gives the material graphs the depth, the colour and the materials of the opaque scene. The materials are in a texture of their own, which a
 *  pass of the scene draws between SetIsDrawingSurfaces( true ) and SetIsDrawingSurfaces( false ): base colour, metalness, roughness, reflectance and normal of
 *  the materials of the PBS. Objects of other materials have a black surface there.
 *
 *  Create() makes the materials. The owner of the node adds the textures and the passes, tells with SetPart() what a pass of the scene reads, and calls
 *  Update() before the passes. The camera of the motion blur and of the reflections is that of Update(); NoteDrawn() keeps it for the next frame.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextScreenSpace : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 1200;

    /** What the materials of a pass read */
    enum EPart
    {
        PART_DEPTH = 1,         /**< the depth of the opaque scene, for the graphs and the reflections */
        PART_OCCLUSION = 2,
        PART_REFLECTION = 4,    /**< with PART_DEPTH */
        PART_COLOUR = 8,        /**< the colour of the opaque scene, for the graphs */
        PART_SURFACE = 16       /**< the materials of the opaque scene, for the graphs */
    };

    static const char* const DepthTextureName;          /**< the depth buffer of the pass without colours */
    static const char* const ViewDepthTextureName;      /**< the distance to the plane of the camera in metres */
    static const char* const OcclusionTextureName;
    static const char* const HistoryTextureName;
    static const char* const ColourTextureName;
    static const char* const SurfaceTextureName;        /**< the materials of the opaque scene, with DepthTextureName as its depth buffer */
    static const char* const TemporaryTextureName;      /**< of the format of the scene, for the passes that read and write it */

    COgreNextScreenSpace( void );

    virtual ~COgreNextScreenSpace();

    /** Makes the materials of all passes, whose names start with 'name'. False with the reason */
    bool Create( const CORE::CString& name, CORE::CString& problem );

    void Release( void );

    bool IsCreated( void ) const;

    /** Adds the textures that 'settings' needs to a node; the depth and the temporary texture are always there */
    void AddTextures( Ogre::CompositorNodeDef& node, const MATERIAL::CScreenSpaceSettings& settings, bool withColour, bool withSurface ) const;

    /** The view depth of DepthTextureName, and the ambient occlusion when it is on */
    void AddDepthPasses( Ogre::CompositorNodeDef& node, const MATERIAL::CScreenSpaceSettings& settings ) const;

    void AddCopy( Ogre::CompositorNodeDef& node, const char* target, const char* source ) const;

    /** The depth of field and the motion blur on 'scene' */
    void AddLensPasses( Ogre::CompositorNodeDef& node, const MATERIAL::CScreenSpaceSettings& settings, const char* scene ) const;

    /** The textures of the node that the features read, after the workspace is made and before each frame */
    void SetTextures( Ogre::CompositorNode* node );

    /** Gives the passes their constants */
    void Update( const Ogre::Camera& camera, const MATERIAL::CScreenSpaceSettings& settings, UInt32 width, UInt32 height );

    /** After a frame: the next one reflects and blurs from this one */
    void NoteDrawn( bool hasHistory );

    /** Without a last frame: nothing is reflected or blurred in the next one */
    void ForgetHistory( void );

    /** The bits of EPart that the passes read from this call on, 0 at first */
    void SetPart( UInt32 parts );

    /** The passes from this call on draw the materials for SurfaceTextureName instead of the picture */
    void SetIsDrawingSurfaces( bool isDrawing );

    /** The colour that SurfaceTextureName is cleared with: a black surface that is rough and no metal */
    static Ogre::ColourValue GetEmptySurface( void );

    /** P22 and P23 for the depth buffer of a camera, and the depth of the background: the view depth is P23 / ( depth + P22 ) */
    static Ogre::Vector4 GetDepthParams( const Ogre::Camera& camera );

    /** P00, P11, P02 and P12 of the projection */
    static Ogre::Vector4 GetProjectionParams( const Ogre::Camera& camera );

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum EMaterial
    {
        MATERIAL_VIEWDEPTH = 0,
        MATERIAL_OCCLUSION,
        MATERIAL_OCCLUSIONBLUR,
        MATERIAL_COPY,
        MATERIAL_DEPTHOFFIELD,
        MATERIAL_MOTIONBLUR,

        MATERIAL_COUNT
    };

    static const UInt32 TextureCount = 5;

    CORE::CString GetMaterialName( UInt32 material ) const;
    void SetConstant( UInt32 material, const char* name, const Ogre::Vector4& value ) const;

    COgreNextScreenSpace( const COgreNextScreenSpace& src );              /**< not implemented */
    COgreNextScreenSpace& operator=( const COgreNextScreenSpace& src );   /**< not implemented */

    private:

    CORE::CString m_name;
    Ogre::MaterialPtr m_materials[ MATERIAL_COUNT ];
    Ogre::TextureGpu* m_textures[ TextureCount ];                   /**< in the order of the bits of EPart */
    const Ogre::HlmsSamplerblock* m_samplerblocks[ 2 ];             /**< the nearest texel, bilinear */
    MATERIAL::CScreenSpaceSettings m_settings;
    Ogre::Vector4 m_size;
    Ogre::Vector4 m_projection;
    Ogre::Matrix4 m_viewProjection;
    Ogre::Matrix4 m_previousViewProjection;
    Ogre::Matrix4 m_toPrevious;                                     /**< from the view space of the frame to the clip space of the last one */
    bool m_hasPrevious;
    bool m_hasHistory;
    UInt32 m_parts;
    bool m_isDrawingSurfaces;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCREENSPACE_H ? */

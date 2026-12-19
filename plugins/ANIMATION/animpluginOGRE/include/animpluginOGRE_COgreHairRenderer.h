/*
 *  animpluginOGRE: draws the strands of a groom that a COgreHairAttacher moves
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRENDERER_H
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMovableObject.h"
#include "OgreMaterial.h"

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#include "animpluginOGRE_COgreHairAttacher.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRATTACHER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGREHAIRGROUPRENDERABLE_H
#include "animpluginOGRE_COgreHairGroupRenderable.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGREHAIRGROUPRENDERABLE_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRGROUPRENDERABLE_H ? */

namespace Ogre { class Entity; class SubEntity; }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Draws the strands that a bound COgreHairAttacher holds: one COgreHairGroupRenderable per group of the groom, attached to the scene node of
 *  the entity the groom is bound to (the points are in the space of the entity), each with the material of its group. The attacher must
 *  stay bound and outlive the renderer.
 *
 *  Materials. The material of the group is the one named by the group (CHairStrandsDefinition::SGroup::material, looked up in any resource
 *  group). Its first pass is given the sub render states that draw hair when it has none of them: PLUGINGLUE::OGRE::CHairRibbonSubRenderState (the
 *  ribbon facing the camera; the shadow caster material of it is made too) and PLUGINGLUE::OGRE::CHairLightingSubRenderState (the hair shading with its
 *  default parameters), through the run time shader system; a material script that has them in its rtshader_system section keeps its
 *  own parameters. A group without material, or with a name that no material has, gets the default hair material "GucefHair/<groom>/<group>"
 *  (cull none, white diffuse colour when the strands carry colours, else brown (0.4, 0.25, 0.12); the error log names the missing material).
 *  Without a running run time shader system nothing is drawn and Create() fails.
 *
 *  Update() writes the buffers of every group renderable when the revision of the attacher changed (a pose update, a level of detail), so a frame
 *  that did not move the strands writes nothing. With automatic levels of detail (the default) the level is chosen by the camera that
 *  renders (the LOD camera of it, so a shadow camera does not change it): COgreHairAttacher::UpdateLod() runs when the first group renderable is
 *  prepared for a camera. A level without strands leaves the groups empty and draws nothing.
 *
 *  The baked texture: the definition names a texture ('bakedTexture') that replaces the strands from the level 'bakedTextureMinLod' on, and a
 *  submesh of the bind mesh ('bindSubMesh'). From that level on the sub entity of the entity at that index draws a copy of its material (the
 *  name of the material, the texture and "/gucefHairBaked") whose first pass has the baked texture as an extra texture unit, alpha blended over the colour
 *  of the units before it (the standard texturing of the shader generator; a material whose colour comes from a material graph does not take it
 *  and the error log says so). A lower level restores the material. The strands are not hidden at those levels: the levels of the definition
 *  decide which strands are drawn (visible, curve decimation). A texture that does not exist is refused by name in the error log and the
 *  material is not changed.
 *
 *  Not thread safe: use it from the thread that renders.
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreHairRenderer : public Ogre::MovableObject::Listener
{
    public:

    COgreHairRenderer( void );

    virtual ~COgreHairRenderer();

    /**
     *  Makes the group renderables for the bound attacher on the node of the entity and writes the strands of its current level. False, with the
     *  reason in 'problem', for an attacher that is not bound, an entity without scene node, no running run time shader system or a
     *  material that cannot be made; nothing is left then. Allocates
     */
    bool Create( Ogre::Entity& entity, COgreHairAttacher& attacher, CORE::CString& problem );

    /** Removes the group renderables and puts the material of the baked texture sub entity back */
    void Destroy( void );

    bool IsCreated( void ) const;

    /** Writes the buffers of the groups when the revision of the attacher changed since the last time, and shows or removes the baked texture for the level; false when not created */
    bool Update( void );

    /** Whether the level is chosen by the camera that renders (default true) */
    void SetAutoLod( bool isAuto );
    bool IsAutoLod( void ) const;

    UInt32 GetGroupCount( void ) const;

    /** The renderable of a group; NULL for an index that does not exist */
    COgreHairGroupRenderable* GetGroupRenderable( UInt32 index ) const;

    /** The material that draws a group */
    Ogre::MaterialPtr GetGroupMaterial( UInt32 index ) const;

    /** The times the buffers of the groups were written, over all groups */
    UInt32 GetWriteCount( void ) const;

    /** Whether the sub entity of the bind submesh draws the material with the baked texture */
    bool IsBakedTextureShown( void ) const;

    /** The name of the copy of 'material' that has the baked texture 'texture': "<material>/<texture>/gucefHairBaked" */
    static CORE::CString GetBakedMaterialName( const CORE::CString& material, const CORE::CString& texture );

    virtual bool objectRendering( const Ogre::MovableObject* object, const Ogre::Camera* camera ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreHairRenderer( const COgreHairRenderer& src );              /**< not implemented */
    COgreHairRenderer& operator=( const COgreHairRenderer& src );   /**< not implemented */

    Ogre::MaterialPtr PrepareMaterial( UInt32 group, CORE::CString& problem );
    bool RefreshGroups( CORE::CString& problem );
    void UpdateBakedTexture( void );

    typedef GUCEF::vector< COgreHairGroupRenderable* > TRenderableVector;

    private:

    Ogre::Entity* m_entity;
    COgreHairAttacher* m_attacher;
    TRenderableVector m_renderables;
    UInt32 m_revision;
    bool m_hasWritten;
    bool m_isAutoLod;
    bool m_isBakedShown;
    bool m_isBakedRefused;                      /**< the texture of the definition does not exist: logged once */
    Ogre::MaterialPtr m_originalMaterial;       /**< of the sub entity of the baked texture, while it shows the baked one */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGREHAIRRENDERER_H ? */

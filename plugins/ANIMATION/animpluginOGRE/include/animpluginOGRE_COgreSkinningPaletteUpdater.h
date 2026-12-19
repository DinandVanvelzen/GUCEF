/*
 *  animpluginOGRE: Fills the bone matrix palette of a skinned entity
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

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKINNINGPALETTEUPDATER_H
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKINNINGPALETTEUPDATER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreMovableObject.h"
#include "OgreMatrix4.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CSKINNINGPALETTETEXTURE_H
#include "pluginglueOGRE_CSkinningPaletteTexture.h"
#define GUCEF_PLUGINGLUE_OGRE_CSKINNINGPALETTETEXTURE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSKINNINGPALETTETEXTURE_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#include "animpluginOGRE_macros.h"
#define GUCEF_ANIMPLUGIN_OGRE_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_MACROS_H ? */

namespace Ogre { class Entity; }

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
 *  Gives an entity a block of the palette texture (one matrix per bone of its skeleton, indexed by bone handle) and keeps
 *  the matrices of the block those of the skeleton instance of the entity: Update() takes the animation of the entity
 *  (Ogre animation states and the bones that gucefANIMATION poses) to the bone matrices (derived transform of the bone
 *  times the inverse of its bind pose, in the space of the entity), writes them in the block and uploads the rows that
 *  changed. The SubEntities of the entity and of its manual LOD entities get the base of the block
 *  (CGucefSkinningSubRenderState::SetPaletteBase()) so GUCEF_Skinning finds it.
 *
 *  The updater is the listener of the entity: the matrices are updated every time the entity is about to render (once per
 *  camera). An entity can have one listener, so Bind() refuses an entity that has one already. Update() can also be called
 *  directly. The entity is not skinned in software by Ogre as long as its materials have GUCEF_Skinning in the technique
 *  of the scheme that renders it.
 *
 *  GUCEF_Skinning runs in the viewports of the schemes of the shader generator only. While the shader generator runs, Bind()
 *  refuses an entity with a material that has no technique of its scheme (the log names the material), and the entity is not
 *  drawn in a viewport on another material scheme (objectRendering reads the active scheme of the material manager and
 *  returns false, the log names the scheme once): software skinning there would read the vertex layout of GUCEF_Skinning as
 *  garbage.
 *
 *  Bind() makes the shadow caster of the skinned materials of the entity (the default caster of Ogre does not skin), so the
 *  entity casts the shadow of its posed shape.
 *
 *  Not thread safe: use it from the thread that renders. The palette and the entity must outlive the binding (Unbind()
 *  or the destructor give the block back).
 */
class GUCEF_ANIMPLUGIN_OGRE_EXPORT_CPP COgreSkinningPaletteUpdater : public Ogre::MovableObject::Listener
{
    public:

    COgreSkinningPaletteUpdater( void );

    virtual ~COgreSkinningPaletteUpdater();

    /** Takes a block for the bones of the skeleton of the entity and listens to the entity. False (with the reason in the log) for an entity without skeleton, a skeleton above CSkinningLayout::MaxBones bones, a full palette or an entity that has a listener */
    bool Bind( Ogre::Entity* entity, PLUGINGLUE::OGRE::CSkinningPaletteTexture& palette );

    /** Gives the block back and takes the bindings off the SubEntities */
    void Unbind( void );

    bool IsBound( void ) const;

    /** The slot of the first matrix of the block */
    UInt32 GetBase( void ) const;

    UInt32 GetBoneCount( void ) const;

    /** The last material scheme of a viewport that the entity was not drawn in (objectRendering() refused it); empty when none */
    const CORE::CString& GetRefusedScheme( void ) const;

    /** Writes the current matrices of the bones in the block and uploads them; false when not bound or the upload fails */
    bool Update( void );

    virtual bool objectRendering( const Ogre::MovableObject* object, const Ogre::Camera* camera ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    COgreSkinningPaletteUpdater( const COgreSkinningPaletteUpdater& src );
    COgreSkinningPaletteUpdater& operator=( const COgreSkinningPaletteUpdater& src );

    void SetBindings( Ogre::Entity& entity, bool isSet );

    /** Makes the skinned shadow caster of the materials of the entity and of its manual LOD levels (CGucefSkinningSubRenderState::EnsureShadowCaster()) */
    static void EnsureShadowCasters( Ogre::Entity& entity );

    /** True when the scheme is one of the shader generator, the only ones where GUCEF_Skinning runs */
    static bool IsSchemeSkinning( const Ogre::String& scheme );

    /** False, with the material named in 'problem', when the shader generator runs and a material of the entity has no technique in its scheme */
    static bool HasShaderGeneratorTechniques( Ogre::Entity& entity, CORE::CString& problem );

    Ogre::Entity* m_entity;
    PLUGINGLUE::OGRE::CSkinningPaletteTexture* m_palette;
    UInt32 m_base;
    UInt32 m_boneCount;
    GUCEF::vector< Ogre::Affine3 > m_matrices;
    CORE::CString m_refusedScheme;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ANIMPLUGINOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKINNINGPALETTEUPDATER_H ? */

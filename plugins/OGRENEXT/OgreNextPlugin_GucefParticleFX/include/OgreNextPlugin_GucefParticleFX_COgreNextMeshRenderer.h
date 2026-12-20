/*
 *  OgreNextPlugin_GucefParticleFX: OgreNext plugin with the particle affectors and renderers of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHRENDERER_H
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHRENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "OgreParticleSystemRenderer.h"
#include "OgreMesh2.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H
#include "OgrePlugin_GucefParticleFX_CMeshParticleTransform.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H
#include "OgrePlugin_GucefParticleFX_CSpriteSheetAnimation.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CSPRITESHEETANIMATION_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHPARTICLEBATCH_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextMeshParticleBatch.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHPARTICLEBATCH_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHPARTICLEBATCH_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H
#include "OgreNextPlugin_GucefParticleFX_macros.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_MACROS_H ? */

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
 *  Particle system renderer "gucef_mesh": every particle is drawn as a mesh, with the parameters of the renderer of that name of
 *  OgrePlugin_GucefParticleFX (see its README). The meshes of the entries are chosen by weight per particle; one draw per submesh
 *  of an entry has all the particles that show it (COgreNextMeshParticleBatch). The size convention: the width of a particle is
 *  reference_size times its size factor; the height is not used.
 *
 *  The materials are names of datablocks: those of the entry, else the overrides, else those of the submeshes, else that of the particle
 *  system. The colour of a particle multiplies the diffuse of its datablock; its alpha shows with a datablock that blends or tests it.
 *
 *  The particles of this engine have no texture coordinate index: without sub_uv_frames_per_life the frame of a sprite sheet comes from the
 *  parameters of a texture animation (texcoord_start, texcoord_count, duration, start_phase, ..., see
 *  COgreNextSpriteSheetRenderer). A sheet that blends its frames shows the nearest one.
 */
class GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP COgreNextMeshRenderer : public Ogre::ParticleSystemRenderer
{
    public:

    static const Ogre::String TypeName;     /**< "gucef_mesh" */

    COgreNextMeshRenderer( void );

    virtual ~COgreNextMeshRenderer() GUCEF_VIRTUAL_OVERRIDE;

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void _updateRenderQueue( Ogre::RenderQueue* queue                           ,
                                     Ogre::Camera* camera                               ,
                                     const Ogre::Camera* lodCamera                      ,
                                     Ogre::list< Ogre::Particle* >::type& currentParticles ,
                                     bool cullIndividually                              ,
                                     Ogre::RenderableArray& outRenderables              ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _setDatablock( Ogre::HlmsDatablock* datablock ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _setMaterialName( const Ogre::String& matName, const Ogre::String& resourceGroup ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyCurrentCamera( const Ogre::Camera* camera, const Ogre::Camera* lodCamera ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyAttached( Ogre::Node* parent ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyParticleQuota( size_t quota ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void _notifyDefaultDimensions( Ogre::Real width, Ogre::Real height ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void setRenderQueueGroup( Ogre::uint8 queueId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void setRenderQueueSubGroup( Ogre::uint8 subGroupId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void setKeepParticlesInLocalSpace( bool keepLocal ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::SortMode _getSortMode( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The settings the script made. The meshes are taken again at the next update */
    SMeshParticleSettings& GetSettings( void );
    const SMeshParticleSettings& GetSettings( void ) const;

    /** Parses the value of the parameter "mesh" and adds the entry; false when it does not parse */
    bool AddMeshEntry( const Ogre::String& value );

    /** The texture animation that chooses the frames of a sprite sheet */
    CSpriteSheetAnimation& GetAnimation( void );
    const CSpriteSheetAnimation& GetAnimation( void ) const;

    /** The number of particles the last update drew and the number it left out by the camera distances */
    Ogre::uint32 GetDrawnCount( void ) const;
    Ogre::uint32 GetCulledCount( void ) const;

    private:

    typedef GUCEF::vector< COgreNextMeshParticleBatch* > TBatchVector;

    /** What one particle draws and the key it is sorted by; particles with the same key keep their order */
    class CDraw
    {
        public:

        float key;
        Ogre::uint32 order;
        Ogre::ColourValue colour;
        SMeshParticleResult result;

        bool operator<( const CDraw& other ) const { return key < other.key || ( key == other.key && order < other.order ); }
    };
    typedef GUCEF::vector< CDraw > TDrawVector;

    /** The transforms of the particles that are drawn into m_draws, sorted */
    void ComputeDraws( const Ogre::Camera* camera, const Ogre::list< Ogre::Particle* >::type& particles );

    /** The batches of the submeshes of an entry, empty when its mesh cannot be used */
    const TBatchVector& GetBatches( Ogre::uint32 entry );

    void ClearBatches( void );

    COgreNextMeshRenderer( const COgreNextMeshRenderer& src );              /**< not implemented */
    COgreNextMeshRenderer& operator=( const COgreNextMeshRenderer& src );   /**< not implemented */

    private:

    SMeshParticleSettings m_settings;
    CSpriteSheetAnimation m_animation;
    Ogre::IdString m_datablock;     /**< of the particle system */
    Ogre::uint8 m_subGroup;
    Ogre::String m_group;
    Ogre::Node* m_parent;
    bool m_keepLocal;
    float m_defaultWidth;
    GUCEF::vector< TBatchVector > m_batches;    /**< per entry */
    GUCEF::vector< bool > m_isPrepared;         /**< per entry */
    TDrawVector m_draws;                        /**< of the last update, kept for its memory */
    Ogre::uint32 m_drawn;
    Ogre::uint32 m_culled;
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

#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTMESHRENDERER_H ? */

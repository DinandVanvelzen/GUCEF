/*
 *  OgrePlugin_GucefParticleFX: GUCEF particle affectors and renderers for Ogre's ParticleFX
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

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERER_H
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#include "OgreParticleSystemRenderer.h"
#include "OgreRenderQueue.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H
#include "OgrePlugin_GucefParticleFX_CMeshParticleTransform.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLETRANSFORM_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLEBATCH_H
#include "OgrePlugin_GucefParticleFX_CMeshParticleBatch.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLEBATCH_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLEBATCH_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H
#include "OgrePlugin_GucefParticleFX_macros.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/


/**
 *  Particle system renderer "gucef_mesh": every particle is drawn as a mesh. The meshes of the entries are chosen by
 *  weight per particle; the transform of a particle (see CMeshParticleTransform) and its colour go to per instance
 *  vertex data, so one draw call per submesh of an entry draws all the particles that show it. The particle size
 *  convention: mWidth = referenceSize * f, f the overall size factor of the particle; mHeight is not used.
 *
 *  Parameters (all optional but mesh):
 *    reference_size <D>
 *    mesh <file.mesh> [<weight>] [scale x y z] [rotation w x y z] [pivot x y z] [materials <m0> <m1> ...]   (repeatable)
 *    material_override <material>  |  material_override_per_submesh <m0> <m1> ...
 *    facing default|velocity|camera_position|camera_plane    facing_axis x y z    up_axis x y z
 *    locked_axis x y z local|world
 *    scale_min x y z    scale_max x y z    scale_uniform true|false
 *    start_rotation_min x y z    start_rotation_max x y z    rotation_rate_min x y z    rotation_rate_max x y z
 *    rotation_order xyz|xzy|yxz|yzx|zxy|zyx
 *    sub_uv <columns> <rows> [blend]    sub_uv_frames_per_life <n>    sub_uv_start <frame>    sub_uv_frame_count <n>
 *    sort none|view_depth|age_ascending|age_descending    max_camera_distance <m>    min_camera_distance <m>    lod_level <n>
 *
 *  A mesh whose vertices leave no texture coordinate sets for the instance data (t + 5 or 6 <= 8), that cannot be loaded or
 *  that the render system cannot copy per particle is logged once and not drawn.
 */
class GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_EXPORT_CPP CMeshParticleRenderer : public Ogre::ParticleSystemRenderer
{
    public:

    static const Ogre::String TypeName;

    CMeshParticleRenderer( const Ogre::String& name );
    virtual ~CMeshParticleRenderer();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void _updateRenderQueue( Ogre::RenderQueue* queue, std::vector< Ogre::Particle* >& currentParticles, bool cullIndividually ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void _setMaterial( Ogre::MaterialPtr& material ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void _notifyCurrentCamera( Ogre::Camera* camera ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void _notifyAttached( Ogre::Node* parent, bool isTagPoint = false ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void _notifyParticleQuota( size_t quota ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void _notifyDefaultDimensions( Ogre::Real width, Ogre::Real height ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void setRenderQueueGroup( Ogre::uint8 queueId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void setRenderQueueGroupAndPriority( Ogre::uint8 queueId, Ogre::ushort priority ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void setKeepParticlesInLocalSpace( bool keepLocal ) GUCEF_VIRTUAL_OVERRIDE;
    virtual Ogre::SortMode _getSortMode( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables = false ) GUCEF_VIRTUAL_OVERRIDE;

    /** The settings the script made */
    SMeshParticleSettings& GetSettings( void );
    const SMeshParticleSettings& GetSettings( void ) const;

    /** Parses the value of the parameter "mesh" and adds the entry; false when it does not parse */
    bool AddMeshEntry( const Ogre::String& value );

    /** Draws without instance data: the mesh is copied per particle. Drops the batches that exist */
    void SetForceCpuExpansion( bool force );

    /** Where the meshes and materials are looked up when the system has no material */
    void SetResourceGroup( const Ogre::String& group );

    /** The batches of the last queue update, with at least one particle */
    size_t GetBatchCount( void ) const;
    const CMeshParticleBatch* GetBatch( size_t index ) const;

    /** The number of particles the last update drew and the number it left out by the camera distances */
    unsigned int GetDrawnCount( void ) const;
    unsigned int GetCulledCount( void ) const;

    /** The number of materials of the entries that were refused: no mesh, no room for the instance data */
    unsigned int GetRefusedEntryCount( void ) const;

    private:

    CMeshParticleRenderer( const CMeshParticleRenderer& src );
    CMeshParticleRenderer& operator=( const CMeshParticleRenderer& src );

    struct SEntryState;
    bool PrepareEntry( unsigned int entry );
    void ClearBatches( void );

    SMeshParticleSettings m_settings;
    bool m_forceCpu;
    Ogre::String m_group;
    Ogre::MaterialPtr m_systemMaterial;
    Ogre::Camera* m_camera;
    Ogre::Node* m_parent;
    bool m_keepLocal;
    Ogre::uint8 m_queueGroup;
    Ogre::ushort m_queuePriority;
    bool m_hasPriority;
    GUCEF::vector< SEntryState* > m_entries;
    GUCEF::vector< CMeshParticleBatch* > m_active;
    unsigned int m_drawn;
    unsigned int m_culled;
    unsigned int m_refused;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CMESHPARTICLERENDERER_H ? */

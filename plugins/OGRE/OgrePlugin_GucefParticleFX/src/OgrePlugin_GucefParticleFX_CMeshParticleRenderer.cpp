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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>
#include <sstream>

#include "Ogre.h"
#include "OgreParticle.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTMESHPARTICLEPARAMETERS_H
#include "OgrePlugin_GucefParticleFX_CTMeshParticleParameters.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTMESHPARTICLEPARAMETERS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTMESHPARTICLEPARAMETERS_H ? */

#include "OgrePlugin_GucefParticleFX_CMeshParticleRenderer.h"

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
//      UTILITIES                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

inline float
AgeOf( const Ogre::Particle* particle )
{
    return particle->mTotalTimeToLive - particle->mTimeToLive;
}

/** What one particle draws: its record and the key it is sorted by */
struct SDraw
{
    float key;
    unsigned int entry;
    unsigned int colour;
    SMeshParticleResult result;
};

bool
SortDraw( const SDraw& a, const SDraw& b )
{
    return a.key < b.key;
}

}


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

struct CMeshParticleRenderer::SEntryState
{
    Ogre::MeshPtr mesh;
    GUCEF::vector< CMeshParticleBatch* > batches;     /**< per submesh */
    bool isPrepared;
    bool isRefused;

    SEntryState( void ) : mesh(), batches(), isPrepared( false ), isRefused( false ) {}
    ~SEntryState() { for ( size_t i=0; i<batches.size(); ++i ) OGRE_DELETE batches[ i ]; }
};

/*-------------------------------------------------------------------------*/

const Ogre::String CMeshParticleRenderer::TypeName = "gucef_mesh";

/*-------------------------------------------------------------------------*/

CMeshParticleRenderer::CMeshParticleRenderer( const Ogre::String& /* name */ )
    : Ogre::ParticleSystemRenderer()
    , m_settings()
    , m_forceCpu( false )
    , m_group( Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME )
    , m_systemMaterial()
    , m_camera( GUCEF_NULL )
    , m_parent( GUCEF_NULL )
    , m_keepLocal( false )
    , m_queueGroup( Ogre::RENDER_QUEUE_MAIN )
    , m_queuePriority( 100 )
    , m_hasPriority( false )
    , m_entries()
    , m_active()
    , m_drawn( 0 )
    , m_culled( 0 )
    , m_refused( 0 )
{GUCEF_TRACE;

    if ( createParamDictionary( "GucefMeshRenderer" ) )
    {
        CTMeshParticleParameters< CMeshParticleRenderer >::AddTo( *getParamDictionary() );
    }
}

/*-------------------------------------------------------------------------*/

CMeshParticleRenderer::~CMeshParticleRenderer()
{GUCEF_TRACE;

    ClearBatches();
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::ClearBatches( void )
{GUCEF_TRACE;

    m_active.clear();
    for ( size_t i=0; i<m_entries.size(); ++i )
        OGRE_DELETE m_entries[ i ];
    m_entries.clear();
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CMeshParticleRenderer::getType( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

SMeshParticleSettings&
CMeshParticleRenderer::GetSettings( void )
{GUCEF_TRACE;

    // the settings changed: the meshes and batches are made again at the next update
    ClearBatches();
    return m_settings;
}

/*-------------------------------------------------------------------------*/

const SMeshParticleSettings&
CMeshParticleRenderer::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleRenderer::AddMeshEntry( const Ogre::String& value )
{GUCEF_TRACE;

    SMeshParticleEntry entry;
    if ( !entry.Parse( value ) )
        return false;
    ClearBatches();
    m_settings.entries.push_back( entry );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::SetForceCpuExpansion( bool force )
{GUCEF_TRACE;

    if ( force != m_forceCpu )
        ClearBatches();
    m_forceCpu = force;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::SetResourceGroup( const Ogre::String& group )
{GUCEF_TRACE;

    m_group = group;
}

/*-------------------------------------------------------------------------*/

bool
CMeshParticleRenderer::PrepareEntry( unsigned int entry )
{GUCEF_TRACE;

    if ( m_entries.size() < m_settings.entries.size() )
    {
        const size_t before = m_entries.size();
        m_entries.resize( m_settings.entries.size(), GUCEF_NULL );
        for ( size_t i=before; i<m_entries.size(); ++i )
            m_entries[ i ] = OGRE_NEW SEntryState();
    }
    SEntryState& state = *m_entries[ entry ];
    if ( state.isPrepared )
        return !state.isRefused;
    state.isPrepared = true;
    state.isRefused = true;

    const SMeshParticleEntry& description = m_settings.entries[ entry ];
    try
    {
        const bool isCpu = m_forceCpu || ( GUCEF_NULL != Ogre::Root::getSingletonPtr() && GUCEF_NULL != Ogre::Root::getSingleton().getRenderSystem() &&
                           !Ogre::Root::getSingleton().getRenderSystem()->getCapabilities()->hasCapability( Ogre::RSC_VERTEX_BUFFER_INSTANCE_DATA ) );
        Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
        state.mesh = meshes.getByName( description.mesh, m_group );
        if ( !state.mesh && isCpu )
        {
            // the copies per particle are made from the vertex data: the buffers are kept readable
            state.mesh = meshes.create( description.mesh, Ogre::ResourceGroupManager::getSingleton().findGroupContainingResource( description.mesh ) );
            state.mesh->setVertexBufferPolicy( Ogre::HBU_GPU_ONLY, true );
            state.mesh->setIndexBufferPolicy( Ogre::HBU_GPU_ONLY, true );
        }
        if ( !state.mesh )
        {
            // the file is in the group that holds it, which need not be the group of the material of the system
            Ogre::String group = m_group;
            Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
            if ( group == Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME || !groups.resourceExists( group, description.mesh ) )
                group = groups.findGroupContainingResource( description.mesh );
            state.mesh = meshes.load( description.mesh, group );
        }
        else
            state.mesh->load();
        if ( !state.mesh )
            return false;

        const unsigned int texCoord = CMeshParticleBatch::GetFirstFreeTexCoord( *state.mesh );
        if ( !CMeshParticleBatch::FitsTexCoords( texCoord, m_settings.subUvBlend ) )
        {
            ++m_refused;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the mesh " << description.mesh << " uses " << texCoord << " texture coordinate sets: the instance data of a particle needs "
                << ( m_settings.subUvBlend ? 6 : 5 ) << " more and there are 8 in all; the mesh is not drawn" );
            return false;
        }
        for ( unsigned int s=0; s<state.mesh->getNumSubMeshes(); ++s )
        {
            CMeshParticleBatch* batch = OGRE_NEW CMeshParticleBatch( state.mesh, s, m_settings.lodLevel, texCoord, m_settings.subUvBlend, m_forceCpu );
            state.batches.push_back( batch );
            if ( !batch->IsValid() )
            {
                ++m_refused;
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: submesh " << s << " of " << description.mesh << " cannot be drawn per particle" );
                continue;
            }
            Ogre::MaterialPtr material;
            const Ogre::SubMesh* subMesh = state.mesh->getSubMesh( s );
            Ogre::String name;
            if ( s < description.materials.size() )
                name = description.materials[ s ];
            if ( name.empty() && m_settings.overrideMaterials.size() == 1 )
                name = m_settings.overrideMaterials[ 0 ];
            else
            if ( name.empty() && !m_settings.overrideMaterials.empty() )
                name = m_settings.overrideMaterials[ std::min< size_t >( s, m_settings.overrideMaterials.size() - 1 ) ];
            if ( name.empty() )
                name = subMesh->getMaterialName();
            if ( !name.empty() )
            {
                material = Ogre::MaterialManager::getSingleton().getByName( name, m_group );
                if ( !material )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the material " << name << " of submesh " << s << " of " << description.mesh << " does not exist" );
            }
            if ( !material )
                material = m_systemMaterial;
            batch->SetMaterialPtr( material );
        }
        state.isRefused = false;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        ++m_refused;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the mesh " << description.mesh << " cannot be used: " << e.getDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_updateRenderQueue( Ogre::RenderQueue* queue, std::vector< Ogre::Particle* >& currentParticles, bool /* cullIndividually */ )
{GUCEF_TRACE;

    m_active.clear();
    m_drawn = 0;
    m_culled = 0;
    if ( m_settings.entries.empty() || currentParticles.empty() )
        return;

    // the camera and the locked axis in the space of the particles
    SMeshParticleSettings localSettings;
    const SMeshParticleSettings* settings = &m_settings;
    Ogre::Vector3 cameraPosition = GUCEF_NULL != m_camera ? m_camera->getDerivedPosition() : Ogre::Vector3::ZERO;
    Ogre::Vector3 cameraForward = GUCEF_NULL != m_camera ? m_camera->getDerivedDirection() : -Ogre::Vector3::UNIT_Z;
    if ( GUCEF_NULL != m_parent )
    {
        if ( m_keepLocal )
        {
            cameraPosition = m_parent->convertWorldToLocalPosition( cameraPosition );
            cameraForward = m_parent->convertWorldToLocalDirection( cameraForward, true );
            if ( m_settings.lockedAxisEnabled && m_settings.lockedAxisWorld )
            {
                localSettings = m_settings;
                localSettings.lockedAxis = m_parent->convertWorldToLocalDirection( m_settings.lockedAxis, true );
                settings = &localSettings;
            }
        }
        else if ( m_settings.lockedAxisEnabled && !m_settings.lockedAxisWorld )
        {
            localSettings = m_settings;
            localSettings.lockedAxis = m_parent->convertLocalToWorldDirection( m_settings.lockedAxis, true );
            settings = &localSettings;
        }
    }

    GUCEF::vector< SDraw > draws;
    draws.reserve( currentParticles.size() );
    Ogre::Vector3 centre = Ogre::Vector3::ZERO;
    for ( size_t i=0; i<currentParticles.size(); ++i )
    {
        const Ogre::Particle* particle = currentParticles[ i ];
        const float distance = ( particle->mPosition - cameraPosition ).length();
        if ( ( m_settings.maxCameraDistance > 0.0f && distance > m_settings.maxCameraDistance ) ||
             ( m_settings.minCameraDistance > 0.0f && distance < m_settings.minCameraDistance ) )
        {
            ++m_culled;
            continue;
        }
        SMeshParticleInput input;
        input.position = particle->mPosition;
        input.direction = particle->mDirection;
        input.width = particle->mWidth;
        input.age = AgeOf( particle );
        input.totalLife = particle->mTotalTimeToLive;
        input.texcoordIndex = particle->mTexcoordIndex;
        input.cameraPosition = cameraPosition;
        input.cameraForward = cameraForward;
        input.SetRandomsOf( particle );
        SDraw draw;
        CMeshParticleTransform::Compute( *settings, input, draw.result );
        draw.entry = draw.result.entry;
        draw.colour = particle->mColour;
        switch ( m_settings.sort )
        {
            case MESHSORT_VIEW_DEPTH: draw.key = -distance; break;
            case MESHSORT_AGE_ASCENDING: draw.key = input.age; break;
            case MESHSORT_AGE_DESCENDING: draw.key = -input.age; break;
            default: draw.key = 0.0f; break;
        }
        centre += particle->mPosition;
        draws.push_back( draw );
    }
    if ( draws.empty() )
        return;
    if ( MESHSORT_NONE != m_settings.sort )
        std::stable_sort( draws.begin(), draws.end(), SortDraw );
    centre /= (float) draws.size();
    if ( m_keepLocal && GUCEF_NULL != m_parent )
        centre = m_parent->convertLocalToWorldPosition( centre );

    // the batches of the entries that are drawn
    GUCEF::vector< bool > isUsed( m_settings.entries.size(), false );
    for ( size_t i=0; i<draws.size(); ++i )
        isUsed[ draws[ i ].entry ] = true;
    for ( unsigned int e=0; e<m_settings.entries.size(); ++e )
    {
        if ( !isUsed[ e ] || !PrepareEntry( e ) )
        {
            isUsed[ e ] = false;
            continue;
        }
        const SEntryState& state = *m_entries[ e ];
        for ( size_t b=0; b<state.batches.size(); ++b )
            if ( state.batches[ b ]->IsValid() )
            {
                state.batches[ b ]->Begin();
                state.batches[ b ]->SetSpace( m_parent, m_keepLocal );
                state.batches[ b ]->SetViewCentre( centre );
            }
    }
    for ( size_t i=0; i<draws.size(); ++i )
    {
        const SDraw& draw = draws[ i ];
        if ( !isUsed[ draw.entry ] )
            continue;
        const SEntryState& state = *m_entries[ draw.entry ];
        for ( size_t b=0; b<state.batches.size(); ++b )
            if ( state.batches[ b ]->IsValid() )
                state.batches[ b ]->Add( draw.result.rows, draw.result.uvRect, draw.result.blend, draw.colour );
        ++m_drawn;
    }
    for ( unsigned int e=0; e<m_settings.entries.size(); ++e )
    {
        if ( !isUsed[ e ] )
            continue;
        const SEntryState& state = *m_entries[ e ];
        for ( size_t b=0; b<state.batches.size(); ++b )
        {
            CMeshParticleBatch* batch = state.batches[ b ];
            if ( !batch->IsValid() )
                continue;
            batch->End();
            if ( !batch->IsValid() || 0 == batch->GetInstanceCount() )
                continue;
            m_active.push_back( batch );
            if ( m_hasPriority )
                queue->addRenderable( batch, m_queueGroup, m_queuePriority );
            else
                queue->addRenderable( batch, m_queueGroup );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_setMaterial( Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    m_systemMaterial = material;
    if ( material )
        m_group = material->getGroup();
    ClearBatches();
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_notifyCurrentCamera( Ogre::Camera* camera )
{GUCEF_TRACE;

    m_camera = camera;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_notifyAttached( Ogre::Node* parent, bool /* isTagPoint */ )
{GUCEF_TRACE;

    m_parent = parent;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_notifyParticleQuota( size_t /* quota */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::_notifyDefaultDimensions( Ogre::Real /* width */, Ogre::Real /* height */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::setRenderQueueGroup( Ogre::uint8 queueId )
{GUCEF_TRACE;

    m_queueGroup = queueId;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::setRenderQueueGroupAndPriority( Ogre::uint8 queueId, Ogre::ushort priority )
{GUCEF_TRACE;

    m_queueGroup = queueId;
    m_queuePriority = priority;
    m_hasPriority = true;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::setKeepParticlesInLocalSpace( bool keepLocal )
{GUCEF_TRACE;

    m_keepLocal = keepLocal;
}

/*-------------------------------------------------------------------------*/

Ogre::SortMode
CMeshParticleRenderer::_getSortMode( void ) const
{GUCEF_TRACE;

    return Ogre::SM_DISTANCE;
}

/*-------------------------------------------------------------------------*/

void
CMeshParticleRenderer::visitRenderables( Ogre::Renderable::Visitor* visitor, bool /* debugRenderables */ )
{GUCEF_TRACE;

    for ( size_t e=0; e<m_entries.size(); ++e )
        for ( size_t b=0; b<m_entries[ e ]->batches.size(); ++b )
            visitor->visit( m_entries[ e ]->batches[ b ], 0, false );
}

/*-------------------------------------------------------------------------*/

size_t
CMeshParticleRenderer::GetBatchCount( void ) const
{GUCEF_TRACE;

    return m_active.size();
}

/*-------------------------------------------------------------------------*/

const CMeshParticleBatch*
CMeshParticleRenderer::GetBatch( size_t index ) const
{GUCEF_TRACE;

    return index < m_active.size() ? m_active[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

unsigned int
CMeshParticleRenderer::GetDrawnCount( void ) const
{GUCEF_TRACE;

    return m_drawn;
}

/*-------------------------------------------------------------------------*/

unsigned int
CMeshParticleRenderer::GetCulledCount( void ) const
{GUCEF_TRACE;

    return m_culled;
}

/*-------------------------------------------------------------------------*/

unsigned int
CMeshParticleRenderer::GetRefusedEntryCount( void ) const
{GUCEF_TRACE;

    return m_refused;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

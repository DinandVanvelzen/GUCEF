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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>

#include "OgreRoot.h"
#include "OgreCamera.h"
#include "OgreException.h"
#include "OgreHlmsManager.h"
#include "OgreHlmsDatablock.h"
#include "OgreMeshManager2.h"
#include "OgreParticle.h"
#include "OgreResourceGroupManager.h"
#include "OgreSubMesh2.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTMESHPARTICLEPARAMETERS_H
#include "OgrePlugin_GucefParticleFX_CTMeshParticleParameters.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTMESHPARTICLEPARAMETERS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTMESHPARTICLEPARAMETERS_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTSPRITESHEETPARAMETERS_H
#include "OgrePlugin_GucefParticleFX_CTSpriteSheetParameters.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTSPRITESHEETPARAMETERS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTSPRITESHEETPARAMETERS_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#include "OgrePlugin_GucefParticleFX_CParticleAffectors.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H ? */

#include "OgreNextPlugin_GucefParticleFX_COgreNextMeshRenderer.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const unsigned int SaltFrame = 0x46524D45;
const unsigned int SaltRow = 0x524F5753;
const unsigned int SaltCurve = 0x43555256;

/** The matrix of a particle followed by 'after' */
void
AppendTransform( const Ogre::Matrix4& after, SMeshParticleResult& result )
{GUCEF_TRACE;

    const Ogre::Matrix4 before( result.rows[ 0 ], result.rows[ 1 ], result.rows[ 2 ], result.rows[ 3 ],
                                result.rows[ 4 ], result.rows[ 5 ], result.rows[ 6 ], result.rows[ 7 ],
                                result.rows[ 8 ], result.rows[ 9 ], result.rows[ 10 ], result.rows[ 11 ],
                                0.0f, 0.0f, 0.0f, 1.0f );
    const Ogre::Matrix4 both = after.concatenateAffine( before );
    for ( unsigned int r=0; r<3; ++r )
        for ( unsigned int c=0; c<4; ++c )
            result.rows[ r * 4 + c ] = both[ r ][ c ];
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String COgreNextMeshRenderer::TypeName = "gucef_mesh";

/*-------------------------------------------------------------------------*/

COgreNextMeshRenderer::COgreNextMeshRenderer( void )
    : Ogre::ParticleSystemRenderer()
    , m_settings()
    , m_animation()
    , m_datablock()
    , m_subGroup( 0 )
    , m_group( Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME )
    , m_parent( GUCEF_NULL )
    , m_keepLocal( false )
    , m_defaultWidth( 1.0f )
    , m_batches()
    , m_isPrepared()
    , m_draws()
    , m_drawn( 0 )
    , m_culled( 0 )
{GUCEF_TRACE;

    if ( createParamDictionary( "GucefMeshRenderer" ) )
    {
        CTMeshParticleParameters< COgreNextMeshRenderer >::AddTo( *getParamDictionary() );
        CTSpriteSheetParameters< COgreNextMeshRenderer >::AddTo( *getParamDictionary() );
    }
}

/*-------------------------------------------------------------------------*/

COgreNextMeshRenderer::~COgreNextMeshRenderer()
{GUCEF_TRACE;

    ClearBatches();
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::ClearBatches( void )
{GUCEF_TRACE;

    for ( size_t e=0; e<m_batches.size(); ++e )
        for ( size_t b=0; b<m_batches[ e ].size(); ++b )
            OGRE_DELETE m_batches[ e ][ b ];
    m_batches.clear();
    m_isPrepared.clear();
}

/*-------------------------------------------------------------------------*/

const COgreNextMeshRenderer::TBatchVector&
COgreNextMeshRenderer::GetBatches( Ogre::uint32 entry )
{GUCEF_TRACE;

    m_batches.resize( m_settings.entries.size() );
    m_isPrepared.resize( m_settings.entries.size(), false );
    TBatchVector& batches = m_batches[ entry ];
    if ( m_isPrepared[ entry ] )
        return batches;
    m_isPrepared[ entry ] = true;       // a mesh that fails is not tried at every update

    const SMeshParticleEntry& description = m_settings.entries[ entry ];
    try
    {
        // the file is in the group that holds it, which need not be the group of the material of the system
        Ogre::MeshManager& meshes = Ogre::MeshManager::getSingleton();
        Ogre::MeshPtr mesh = meshes.getByName( description.mesh, m_group );
        if ( !mesh )
        {
            Ogre::ResourceGroupManager& groups = Ogre::ResourceGroupManager::getSingleton();
            Ogre::String group = m_group;
            if ( group == Ogre::ResourceGroupManager::AUTODETECT_RESOURCE_GROUP_NAME || !groups.resourceExists( group, description.mesh ) )
                group = groups.findGroupContainingResource( description.mesh );
            mesh = meshes.load( description.mesh, group );
        }
        mesh->load();
        Ogre::HlmsManager* hlmsManager = Ogre::Root::getSingleton().getHlmsManager();
        for ( Ogre::uint32 s=0; s<mesh->getNumSubMeshes(); ++s )
        {
            COgreNextMeshParticleBatch* batch = OGRE_NEW COgreNextMeshParticleBatch();
            if ( !batch->Load( *mesh, s, m_settings.lodLevel ) )
            {
                OGRE_DELETE batch;
                continue;
            }
            batches.push_back( batch );
            Ogre::String name;
            if ( s < description.materials.size() )
                name = description.materials[ s ];
            if ( name.empty() && !m_settings.overrideMaterials.empty() )
                name = m_settings.overrideMaterials[ std::min< size_t >( s, m_settings.overrideMaterials.size() - 1 ) ];
            if ( name.empty() )
                name = mesh->getSubMesh( s )->getMaterialName();
            Ogre::HlmsDatablock* datablock = name.empty() ? GUCEF_NULL : hlmsManager->getDatablockNoDefault( name );
            if ( GUCEF_NULL == datablock && !name.empty() )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the material " << name << " of submesh " << s << " of " << description.mesh << " does not exist" );
            if ( GUCEF_NULL == datablock )
                datablock = hlmsManager->getDatablockNoDefault( m_datablock );
            batch->setDatablock( GUCEF_NULL != datablock ? datablock : hlmsManager->getDefaultDatablock() );
            batch->setRenderQueueSubGroup( m_subGroup );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "gucef_mesh: the mesh " << description.mesh << " cannot be used: " << e.getDescription() );
        for ( size_t b=0; b<batches.size(); ++b )
            OGRE_DELETE batches[ b ];
        batches.clear();
    }
    return batches;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextMeshRenderer::getType( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::ComputeDraws( const Ogre::Camera* camera, const Ogre::list< Ogre::Particle* >::type& particles )
{GUCEF_TRACE;

    // the camera and the locked axis in the space of the particles
    Ogre::Vector3 cameraPosition = GUCEF_NULL != camera ? camera->getDerivedPosition() : Ogre::Vector3::ZERO;
    Ogre::Vector3 cameraForward = GUCEF_NULL != camera ? camera->getDerivedDirection() : Ogre::Vector3::NEGATIVE_UNIT_Z;
    const Ogre::Matrix4 toLocal = m_parent->_getFullTransform().inverseAffine();
    const Ogre::Quaternion orientation = m_parent->_getDerivedOrientation();
    const Ogre::Vector3 lockedAxis = m_settings.lockedAxis;
    if ( m_keepLocal )
    {
        cameraPosition = toLocal.transformAffine( cameraPosition );
        cameraForward = orientation.Inverse() * cameraForward;
        if ( m_settings.lockedAxisWorld )
            m_settings.lockedAxis = orientation.Inverse() * lockedAxis;
    }
    else
    if ( !m_settings.lockedAxisWorld )
        m_settings.lockedAxis = orientation * lockedAxis;

    m_draws.clear();
    CDraw draw;
    draw.order = 0;
    for ( Ogre::list< Ogre::Particle* >::type::const_iterator i=particles.begin(); i!=particles.end(); ++i )
    {
        const Ogre::Particle* particle = (*i);
        const float distance = ( particle->mPosition - cameraPosition ).length();
        if ( ( m_settings.maxCameraDistance > 0.0f && distance > m_settings.maxCameraDistance ) || ( m_settings.minCameraDistance > 0.0f && distance < m_settings.minCameraDistance ) )
        {
            ++m_culled;
            continue;
        }
        SMeshParticleInput input;
        input.position = particle->mPosition;
        input.direction = particle->mDirection;
        input.width = particle->hasOwnDimensions() ? particle->getOwnWidth() : m_defaultWidth;
        input.age = particle->mTotalTimeToLive - particle->mTimeToLive;
        input.totalLife = particle->mTotalTimeToLive;
        input.cameraPosition = cameraPosition;
        input.cameraForward = cameraForward;
        input.SetRandomsOf( particle );
        if ( m_settings.subUvFramesPerLife <= 0.0f && m_settings.subUvColumns * m_settings.subUvRows > 1 )
            input.texcoordIndex = m_animation.GetCell( input.totalLife > 0.0f ? input.age / input.totalLife : 0.0f, input.totalLife, CParticleAffectorUtils::RandomOf( particle, SaltFrame ),
                                                       CParticleAffectorUtils::RandomOf( particle, SaltRow ), CParticleAffectorUtils::RandomOf( particle, SaltCurve ), m_settings.subUvRows, m_settings.subUvColumns );
        CMeshParticleTransform::Compute( m_settings, input, draw.result );
        if ( m_settings.subUvBlend && draw.result.blend[ 2 ] >= 0.5f )
        {
            draw.result.uvRect[ 0 ] = draw.result.blend[ 0 ];
            draw.result.uvRect[ 1 ] = draw.result.blend[ 1 ];
        }
        // the shaders take the vertices from the space of the node of the system to the world
        if ( !m_keepLocal )
            AppendTransform( toLocal, draw.result );
        draw.colour = particle->mColour;
        switch ( m_settings.sort )
        {
            case MESHSORT_VIEW_DEPTH: draw.key = -distance; break;
            case MESHSORT_AGE_ASCENDING: draw.key = input.age; break;
            case MESHSORT_AGE_DESCENDING: draw.key = -input.age; break;
            default: draw.key = 0.0f; break;
        }
        m_draws.push_back( draw );
        ++draw.order;
    }
    m_settings.lockedAxis = lockedAxis;
    if ( MESHSORT_NONE != m_settings.sort )
        std::sort( m_draws.begin(), m_draws.end() );
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::_updateRenderQueue( Ogre::RenderQueue* /* queue */                     ,
                                           Ogre::Camera* camera                               ,
                                           const Ogre::Camera* /* lodCamera */                ,
                                           Ogre::list< Ogre::Particle* >::type& currentParticles ,
                                           bool /* cullIndividually */                        ,
                                           Ogre::RenderableArray& outRenderables              )
{GUCEF_TRACE;

    outRenderables.clear();
    m_drawn = 0;
    m_culled = 0;
    if ( m_settings.entries.empty() || currentParticles.empty() || GUCEF_NULL == m_parent )
        return;

    ComputeDraws( camera, currentParticles );
    for ( Ogre::uint32 e=0; e<m_settings.entries.size(); ++e )
    {
        Ogre::uint32 count = 0;
        for ( size_t d=0; d<m_draws.size(); ++d )
            if ( m_draws[ d ].result.entry == e )
                ++count;
        if ( 0 == count )
            continue;
        const TBatchVector& batches = GetBatches( e );
        for ( size_t b=0; b<batches.size(); ++b )
        {
            batches[ b ]->Begin( m_parent );
            for ( size_t d=0; d<m_draws.size(); ++d )
                if ( m_draws[ d ].result.entry == e )
                    batches[ b ]->Add( m_draws[ d ].result, m_draws[ d ].colour );
            if ( batches[ b ]->End() )
                outRenderables.push_back( batches[ b ] );
        }
        if ( !batches.empty() )
            m_drawn += count;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::_setDatablock( Ogre::HlmsDatablock* datablock )
{GUCEF_TRACE;

    ClearBatches();
    m_datablock = GUCEF_NULL != datablock ? datablock->getName() : Ogre::IdString();
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::_setMaterialName( const Ogre::String& matName, const Ogre::String& resourceGroup )
{GUCEF_TRACE;

    ClearBatches();
    m_group = resourceGroup;
    m_datablock = matName;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::_notifyCurrentCamera( const Ogre::Camera* /* camera */, const Ogre::Camera* /* lodCamera */ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::_notifyAttached( Ogre::Node* parent )
{GUCEF_TRACE;

    m_parent = parent;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::_notifyParticleQuota( size_t /* quota */ )
{GUCEF_TRACE;

    // the buffers grow with the particles that are drawn
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::_notifyDefaultDimensions( Ogre::Real width, Ogre::Real /* height */ )
{GUCEF_TRACE;

    m_defaultWidth = width;
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::setRenderQueueGroup( Ogre::uint8 /* queueId */ )
{GUCEF_TRACE;

    // the renderables are drawn in the group of the particle system
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::setRenderQueueSubGroup( Ogre::uint8 subGroupId )
{GUCEF_TRACE;

    m_subGroup = subGroupId;
    for ( size_t e=0; e<m_batches.size(); ++e )
        for ( size_t b=0; b<m_batches[ e ].size(); ++b )
            m_batches[ e ][ b ]->setRenderQueueSubGroup( subGroupId );
}

/*-------------------------------------------------------------------------*/

void
COgreNextMeshRenderer::setKeepParticlesInLocalSpace( bool keepLocal )
{GUCEF_TRACE;

    m_keepLocal = keepLocal;
}

/*-------------------------------------------------------------------------*/

Ogre::SortMode
COgreNextMeshRenderer::_getSortMode( void ) const
{GUCEF_TRACE;

    return Ogre::SM_DISTANCE;
}

/*-------------------------------------------------------------------------*/

SMeshParticleSettings&
COgreNextMeshRenderer::GetSettings( void )
{GUCEF_TRACE;

    ClearBatches();
    return m_settings;
}

/*-------------------------------------------------------------------------*/

const SMeshParticleSettings&
COgreNextMeshRenderer::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextMeshRenderer::AddMeshEntry( const Ogre::String& value )
{GUCEF_TRACE;

    SMeshParticleEntry entry;
    if ( !entry.Parse( value ) )
        return false;
    ClearBatches();
    m_settings.entries.push_back( entry );
    return true;
}

/*-------------------------------------------------------------------------*/

CSpriteSheetAnimation&
COgreNextMeshRenderer::GetAnimation( void )
{GUCEF_TRACE;

    return m_animation;
}

/*-------------------------------------------------------------------------*/

const CSpriteSheetAnimation&
COgreNextMeshRenderer::GetAnimation( void ) const
{GUCEF_TRACE;

    return m_animation;
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextMeshRenderer::GetDrawnCount( void ) const
{GUCEF_TRACE;

    return m_drawn;
}

/*-------------------------------------------------------------------------*/

Ogre::uint32
COgreNextMeshRenderer::GetCulledCount( void ) const
{GUCEF_TRACE;

    return m_culled;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

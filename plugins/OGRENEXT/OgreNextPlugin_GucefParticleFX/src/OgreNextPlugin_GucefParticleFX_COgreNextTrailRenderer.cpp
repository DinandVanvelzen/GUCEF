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

#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreParticle.h"
#include "OgreId.h"
#include "OgreStringConverter.h"
#include "Math/Array/OgreObjectMemoryManager.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#include "OgrePlugin_GucefParticleFX_CTParameter.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#include "OgrePlugin_GucefParticleFX_CParticleAffectors.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H ? */

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextTrailRenderer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTTRAILRENDERER_H ? */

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

Ogre::String GetLifetime( const COgreNextTrailRenderer& r ) { return Ogre::StringConverter::toString( r.GetTrailLifetime() ); }
void SetLifetime( COgreNextTrailRenderer& r, const Ogre::String& v ) { r.SetTrailLifetime( Ogre::StringConverter::parseReal( v, 1.0f ) ); }
Ogre::String GetMinVertexDistance( const COgreNextTrailRenderer& r ) { return Ogre::StringConverter::toString( r.GetMinVertexDistance() ); }
void SetMinVertexDistance( COgreNextTrailRenderer& r, const Ogre::String& v ) { r.SetMinVertexDistance( Ogre::StringConverter::parseReal( v, 0.2f ) ); }
Ogre::String GetMaxElements( const COgreNextTrailRenderer& r ) { return Ogre::StringConverter::toString( r.GetMaxElements() ); }
void SetMaxElements( COgreNextTrailRenderer& r, const Ogre::String& v ) { const int n = Ogre::StringConverter::parseInt( v, 40 ); r.SetMaxElements( n > 2 ? (size_t) n : 2 ); }
Ogre::String GetWidthKeys( const COgreNextTrailRenderer& r ) { return CParticleAffectorUtils::KeysToString( r.GetWidthKeys() ); }
void SetWidthKeys( COgreNextTrailRenderer& r, const Ogre::String& v ) { if ( !CParticleAffectorUtils::ParseKeys( v, 1, r.GetWidthKeys() ) ) r.GetWidthKeys().clear(); }
Ogre::String GetColourKeys( const COgreNextTrailRenderer& r ) { return CParticleAffectorUtils::KeysToString( r.GetColourKeys() ); }
void SetColourKeys( COgreNextTrailRenderer& r, const Ogre::String& v ) { if ( !CParticleAffectorUtils::ParseKeys( v, 4, r.GetColourKeys() ) ) r.GetColourKeys().clear(); }
Ogre::String GetInheritColour( const COgreNextTrailRenderer& r ) { return Ogre::StringConverter::toString( r.GetInheritColour() ); }
void SetInheritColour( COgreNextTrailRenderer& r, const Ogre::String& v ) { r.SetInheritColour( Ogre::StringConverter::parseBool( v, true ) ); }

CTParameter< COgreNextTrailRenderer > g_lifetime( GetLifetime, SetLifetime );
CTParameter< COgreNextTrailRenderer > g_minVertexDistance( GetMinVertexDistance, SetMinVertexDistance );
CTParameter< COgreNextTrailRenderer > g_maxElements( GetMaxElements, SetMaxElements );
CTParameter< COgreNextTrailRenderer > g_widthKeys( GetWidthKeys, SetWidthKeys );
CTParameter< COgreNextTrailRenderer > g_colourKeys( GetColourKeys, SetColourKeys );
CTParameter< COgreNextTrailRenderer > g_inheritColour( GetInheritColour, SetInheritColour );

/** The age of a particle in seconds */
inline float
AgeOf( const Ogre::Particle* particle )
{
    return particle->mTotalTimeToLive - particle->mTimeToLive;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String COgreNextTrailRenderer::TypeName = "gucef_trail";

/*-------------------------------------------------------------------------*/

COgreNextTrailRenderer::COgreNextTrailRenderer( Ogre::SceneManager* sceneManager, Ogre::ObjectMemoryManager* memoryManager )
    : Ogre::ParticleSystemRenderer()
    , m_chain( GUCEF_NULL )
    , m_parent( GUCEF_NULL )
    , m_keepLocal( false )
    , m_defaultWidth( 1.0f )
    , m_quota( 1 )
    , m_trailLifetime( 1.0f )
    , m_minVertexDistance( 0.2f )
    , m_maxElements( 40 )
    , m_widthKeys()
    , m_colourKeys()
    , m_inheritColour( true )
    , m_trails()
{GUCEF_TRACE;

    if ( createParamDictionary( "GucefTrailRenderer" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "trail_lifetime", "how long a position stays in the trail: a fraction of the lifetime of the particle", Ogre::PT_REAL ), &g_lifetime );
        dictionary->addParameter( Ogre::ParameterDef( "min_vertex_distance", "the distance a particle moves before its position is kept", Ogre::PT_REAL ), &g_minVertexDistance );
        dictionary->addParameter( Ogre::ParameterDef( "max_elements", "the positions of a trail at most", Ogre::PT_INT ), &g_maxElements );
        dictionary->addParameter( Ogre::ParameterDef( "width_keys", "t w ...: the width along the trail (0 at the particle, 1 at the end) times that of the particle", Ogre::PT_STRING ), &g_widthKeys );
        dictionary->addParameter( Ogre::ParameterDef( "colour_keys", "t r g b a ...: the colour along the trail (0 at the particle, 1 at the end)", Ogre::PT_STRING ), &g_colourKeys );
        dictionary->addParameter( Ogre::ParameterDef( "inherit_colour", "whether the colour of the particle multiplies the colour of the trail", Ogre::PT_BOOL ), &g_inheritColour );
    }

    // like the billboard set of the billboard renderer, the chain is never an object of the scene: it is attached to the node of the particle system only
    m_chain = OGRE_NEW Ogre::v1::BillboardChain( Ogre::Id::generateNewId< Ogre::MovableObject >(), memoryManager, sceneManager, m_maxElements + 1, 1, true, true, true );
    m_chain->setTextureCoordDirection( Ogre::v1::BillboardChain::TCD_U );
    m_chain->setOtherTextureCoordRange( 0.0f, 1.0f );
    m_chain->_notifyAttached( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

COgreNextTrailRenderer::~COgreNextTrailRenderer()
{GUCEF_TRACE;

    m_chain->_notifyAttached( GUCEF_NULL );
    OGRE_DELETE m_chain;
    m_chain = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextTrailRenderer::getType( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::UpdateTrails( const Ogre::list< Ogre::Particle* >::type& particles )
{GUCEF_TRACE;

    for ( TTrailMap::iterator t = m_trails.begin(); t != m_trails.end(); ++t )
        (*t).second.seen = false;

    const float minDistanceSquared = m_minVertexDistance * m_minVertexDistance;
    for ( Ogre::list< Ogre::Particle* >::type::const_iterator p = particles.begin(); p != particles.end(); ++p )
    {
        const Ogre::Particle* particle = *p;
        const float age = AgeOf( particle );
        STrail& trail = m_trails[ particle ];
        // the particles are pooled: one that is younger than it was, or has another lifetime, is a new particle
        if ( trail.positions.empty() || age < trail.lastAge || trail.totalLife != particle->mTotalTimeToLive )
        {
            trail.positions.clear();
            trail.ages.clear();
            trail.totalLife = particle->mTotalTimeToLive;
            trail.positions.push_back( particle->mPosition );
            trail.ages.push_back( age );
        }
        else
        if ( trail.positions.back().squaredDistance( particle->mPosition ) >= minDistanceSquared )
        {
            trail.positions.push_back( particle->mPosition );
            trail.ages.push_back( age );
        }
        trail.lastAge = age;
        trail.seen = true;

        // what is older than the lifetime of the trail goes, and what is more than the chain holds
        const float span = m_trailLifetime * particle->mTotalTimeToLive;
        size_t drop = 0;
        while ( trail.positions.size() - drop > 1 && age - trail.ages[ drop ] > span )
            ++drop;
        if ( trail.positions.size() - drop > m_maxElements )
            drop = trail.positions.size() - m_maxElements;
        if ( drop > 0 )
        {
            trail.positions.erase( trail.positions.begin(), trail.positions.begin() + drop );
            trail.ages.erase( trail.ages.begin(), trail.ages.begin() + drop );
        }
    }

    // the trails of the particles that are gone go with them
    TTrailMap::iterator t = m_trails.begin();
    while ( t != m_trails.end() )
    {
        if ( (*t).second.seen )
            ++t;
        else
            m_trails.erase( t++ );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::ResizeChain( void )
{GUCEF_TRACE;

    if ( m_chain->getNumberOfChains() != m_quota )
        m_chain->setNumberOfChains( m_quota );
    // the positions and the particle at the head
    if ( m_chain->getMaxChainElements() != m_maxElements + 1 )
        m_chain->setMaxChainElements( m_maxElements + 1 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::_updateRenderQueue( Ogre::RenderQueue* queue                           ,
                                            Ogre::Camera* camera                               ,
                                            const Ogre::Camera* lodCamera                      ,
                                            Ogre::list< Ogre::Particle* >::type& currentParticles ,
                                            bool /* cullIndividually */                        ,
                                            Ogre::RenderableArray& outRenderables              )
{GUCEF_TRACE;

    UpdateTrails( currentParticles );

    ResizeChain();
    m_chain->clearAllChains();
    outRenderables.clear();
    if ( GUCEF_NULL == m_parent )
        return;

    size_t chain = 0;
    float width[ 1 ];
    float colour[ 4 ];
    for ( Ogre::list< Ogre::Particle* >::type::const_iterator p = currentParticles.begin(); p != currentParticles.end() && chain < m_quota; ++p )
    {
        const Ogre::Particle* particle = *p;
        TTrailMap::const_iterator found = m_trails.find( particle );
        if ( found == m_trails.end() || (*found).second.positions.empty() )
            continue;
        const GUCEF::vector< Ogre::Vector3 >& points = (*found).second.positions;
        // the particle is the head, then the kept positions from the newest; one that is where the particle is now is left out
        const bool headKept = points.back().squaredDistance( particle->mPosition ) < 1e-12f;
        const size_t count = points.size() + ( headKept ? 0 : 1 );
        if ( count < 2 )
            continue;
        const float particleWidth = particle->getOwnWidth() > 0.0f ? particle->getOwnWidth() : (float) m_defaultWidth;
        const Ogre::ColourValue particleColour = m_inheritColour ? particle->mColour : Ogre::ColourValue::White;

        // addChainElement puts an element at the head: from the end of the trail to the particle. Element i counts from the particle.
        for ( size_t n=count; n>0; --n )
        {
            const size_t i = n - 1;
            const Ogre::Vector3& source = ( headKept || i > 0 ) ? points[ points.size() - 1 - ( headKept ? i : i - 1 ) ] : particle->mPosition;
            const float along = (float) i / (float) ( count - 1 );
            CParticleAffectorUtils::Evaluate( m_widthKeys, 1, along, width );
            CParticleAffectorUtils::Evaluate( m_colourKeys, 4, along, colour );
            const Ogre::ColourValue tint( colour[ 0 ] * particleColour.r, colour[ 1 ] * particleColour.g, colour[ 2 ] * particleColour.b, colour[ 3 ] * particleColour.a );
            // the chain draws in the space of its node: particles in world space go to that space
            const Ogre::Vector3 position = m_keepLocal ? source : m_parent->convertWorldToLocalPosition( source );
            m_chain->addChainElement( chain, Ogre::v1::BillboardChain::Element( position, particleWidth * width[ 0 ], along, tint, Ogre::Quaternion::IDENTITY ) );
        }
        ++chain;
    }
    if ( 0 == chain )
        return;
    // the bounds, which the queue sorts transparent renderables by: the chain makes them when they are asked for
    m_chain->getBoundingBox();
    m_chain->_updateRenderQueue( queue, camera, lodCamera );
    outRenderables.push_back( m_chain );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::_setDatablock( Ogre::HlmsDatablock* datablock )
{GUCEF_TRACE;

    m_chain->setDatablock( datablock );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::_setMaterialName( const Ogre::String& matName, const Ogre::String& resourceGroup )
{GUCEF_TRACE;

    m_chain->setMaterialName( matName, resourceGroup );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::_notifyCurrentCamera( const Ogre::Camera* /* camera */, const Ogre::Camera* /* lodCamera */ )
{GUCEF_TRACE;

    // the chain takes the camera of the frame that is rendering when its vertices are made
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::_notifyAttached( Ogre::Node* parent )
{GUCEF_TRACE;

    m_parent = parent;
    m_chain->_notifyAttached( GUCEF_NULL );
    if ( GUCEF_NULL != parent )
        m_chain->_notifyAttached( parent );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::_notifyParticleQuota( size_t quota )
{GUCEF_TRACE;

    m_quota = quota > 1 ? quota : 1;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::_notifyDefaultDimensions( Ogre::Real width, Ogre::Real /* height */ )
{GUCEF_TRACE;

    m_defaultWidth = width;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::setRenderQueueGroup( Ogre::uint8 queueId )
{GUCEF_TRACE;

    m_chain->setRenderQueueGroup( queueId );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::setRenderQueueSubGroup( Ogre::uint8 subGroupId )
{GUCEF_TRACE;

    m_chain->setRenderQueueSubGroup( subGroupId );
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::setKeepParticlesInLocalSpace( bool keepLocal )
{GUCEF_TRACE;

    m_keepLocal = keepLocal;
}

/*-------------------------------------------------------------------------*/

Ogre::SortMode
COgreNextTrailRenderer::_getSortMode( void ) const
{GUCEF_TRACE;

    return Ogre::SM_DISTANCE;
}

/*-------------------------------------------------------------------------*/

size_t
COgreNextTrailRenderer::GetTrailPointCount( const Ogre::Particle* particle ) const
{GUCEF_TRACE;

    TTrailMap::const_iterator found = m_trails.find( particle );
    return found != m_trails.end() ? (*found).second.positions.size() : 0;
}

/*-------------------------------------------------------------------------*/

size_t
COgreNextTrailRenderer::GetTrailCount( void ) const
{GUCEF_TRACE;

    return m_trails.size();
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::SetTrailLifetime( float value )
{GUCEF_TRACE;

    m_trailLifetime = value;
}

/*-------------------------------------------------------------------------*/

float
COgreNextTrailRenderer::GetTrailLifetime( void ) const
{GUCEF_TRACE;

    return m_trailLifetime;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::SetMinVertexDistance( float value )
{GUCEF_TRACE;

    m_minVertexDistance = value;
}

/*-------------------------------------------------------------------------*/

float
COgreNextTrailRenderer::GetMinVertexDistance( void ) const
{GUCEF_TRACE;

    return m_minVertexDistance;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::SetMaxElements( size_t value )
{GUCEF_TRACE;

    m_maxElements = value;
}

/*-------------------------------------------------------------------------*/

size_t
COgreNextTrailRenderer::GetMaxElements( void ) const
{GUCEF_TRACE;

    return m_maxElements;
}

/*-------------------------------------------------------------------------*/

void
COgreNextTrailRenderer::SetInheritColour( bool value )
{GUCEF_TRACE;

    m_inheritColour = value;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextTrailRenderer::GetInheritColour( void ) const
{GUCEF_TRACE;

    return m_inheritColour;
}

/*-------------------------------------------------------------------------*/

std::vector< float >&
COgreNextTrailRenderer::GetWidthKeys( void )
{GUCEF_TRACE;

    return m_widthKeys;
}

/*-------------------------------------------------------------------------*/

const std::vector< float >&
COgreNextTrailRenderer::GetWidthKeys( void ) const
{GUCEF_TRACE;

    return m_widthKeys;
}

/*-------------------------------------------------------------------------*/

std::vector< float >&
COgreNextTrailRenderer::GetColourKeys( void )
{GUCEF_TRACE;

    return m_colourKeys;
}

/*-------------------------------------------------------------------------*/

const std::vector< float >&
COgreNextTrailRenderer::GetColourKeys( void ) const
{GUCEF_TRACE;

    return m_colourKeys;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

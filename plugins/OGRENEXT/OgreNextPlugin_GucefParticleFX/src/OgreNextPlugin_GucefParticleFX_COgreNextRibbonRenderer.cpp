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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H
#include "OgreNextPlugin_GucefParticleFX_COgreNextRibbonRenderer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFPARTICLEFX_COGRENEXTRIBBONRENDERER_H ? */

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

Ogre::String GetUvMode( const COgreNextRibbonRenderer& r ) { return r.GetUvByIndex() ? "index" : "age"; }
void SetUvMode( COgreNextRibbonRenderer& r, const Ogre::String& v ) { r.SetUvByIndex( "index" == v ); }
Ogre::String GetUvTiling( const COgreNextRibbonRenderer& r ) { return Ogre::StringConverter::toString( r.GetUvTiling() ); }
void SetUvTiling( COgreNextRibbonRenderer& r, const Ogre::String& v ) { r.SetUvTiling( Ogre::StringConverter::parseReal( v, 1.0f ) ); }
CTParameter< COgreNextRibbonRenderer > g_uvMode( GetUvMode, SetUvMode );
CTParameter< COgreNextRibbonRenderer > g_uvTiling( GetUvTiling, SetUvTiling );

/** The age of a particle in seconds */
inline float
AgeOf( const Ogre::Particle* particle )
{
    return particle->mTotalTimeToLive - particle->mTimeToLive;
}

/** Orders particles from the youngest to the oldest */
class CYoungestFirst
{
    public:

    bool operator()( const Ogre::Particle* a, const Ogre::Particle* b ) const
    {
        return AgeOf( a ) < AgeOf( b );
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String COgreNextRibbonRenderer::TypeName = "gucef_ribbon";

/*-------------------------------------------------------------------------*/

COgreNextRibbonRenderer::COgreNextRibbonRenderer( Ogre::SceneManager* sceneManager, Ogre::ObjectMemoryManager* memoryManager )
    : Ogre::ParticleSystemRenderer()
    , m_chain( GUCEF_NULL )
    , m_parent( GUCEF_NULL )
    , m_keepLocal( false )
    , m_uvByIndex( false )
    , m_uvTiling( 1.0f )
    , m_defaultWidth( 1.0f )
    , m_sorted()
    , m_texCoords()
{GUCEF_TRACE;

    if ( createParamDictionary( "GucefRibbonRenderer" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "uv_mode", "age: the texture runs along the strip by the normalised age; index: evenly over the particles", Ogre::PT_STRING ), &g_uvMode );
        dictionary->addParameter( Ogre::ParameterDef( "uv_tiling", "the repeats of the texture along the strip", Ogre::PT_REAL ), &g_uvTiling );
    }

    // like the billboard set of the billboard renderer, the chain is never an object of the scene: it is attached to the node of the particle system only
    m_chain = OGRE_NEW Ogre::v1::BillboardChain( Ogre::Id::generateNewId< Ogre::MovableObject >(), memoryManager, sceneManager, 20, 1, true, true, true );
    m_chain->setTextureCoordDirection( Ogre::v1::BillboardChain::TCD_U );
    m_chain->setOtherTextureCoordRange( 0.0f, 1.0f );
    m_chain->_notifyAttached( GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

COgreNextRibbonRenderer::~COgreNextRibbonRenderer()
{GUCEF_TRACE;

    m_chain->_notifyAttached( GUCEF_NULL );
    OGRE_DELETE m_chain;
    m_chain = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
COgreNextRibbonRenderer::getType( void ) const
{GUCEF_TRACE;

    return TypeName;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::_updateRenderQueue( Ogre::RenderQueue* queue                           ,
                                             Ogre::Camera* camera                               ,
                                             const Ogre::Camera* lodCamera                      ,
                                             Ogre::list< Ogre::Particle* >::type& currentParticles ,
                                             bool /* cullIndividually */                        ,
                                             Ogre::RenderableArray& outRenderables              )
{GUCEF_TRACE;

    m_chain->clearAllChains();
    m_texCoords.clear();
    outRenderables.clear();
    if ( currentParticles.size() < 2 || GUCEF_NULL == m_parent )
        return;

    // the youngest first: the head of the strip
    m_sorted.assign( currentParticles.begin(), currentParticles.end() );
    std::stable_sort( m_sorted.begin(), m_sorted.end(), CYoungestFirst() );
    if ( m_sorted.size() > m_chain->getMaxChainElements() )
        m_chain->setMaxChainElements( m_sorted.size() );

    const float youngest = AgeOf( m_sorted.front() );
    const float oldest = AgeOf( m_sorted.back() );
    const float span = oldest > youngest ? oldest - youngest : 0.0f;
    const size_t count = m_sorted.size();
    m_texCoords.resize( count );
    for ( size_t i=0; i<count; ++i )
    {
        float along = 0.0f;
        if ( m_uvByIndex || span <= 0.0f )
            along = (float) i / (float) ( count - 1 );
        else
            along = ( AgeOf( m_sorted[ i ] ) - youngest ) / span;
        m_texCoords[ i ] = along * m_uvTiling;
    }

    // addChainElement puts an element at the head: from the tail to the head
    for ( size_t n=count; n>0; --n )
    {
        const Ogre::Particle* particle = m_sorted[ n-1 ];
        // the chain draws in the space of its node: particles in world space go to that space
        const Ogre::Vector3 position = m_keepLocal ? particle->mPosition : m_parent->convertWorldToLocalPosition( particle->mPosition );
        const float width = particle->getOwnWidth() > 0.0f ? particle->getOwnWidth() : (float) m_defaultWidth;
        m_chain->addChainElement( 0, Ogre::v1::BillboardChain::Element( position, width, m_texCoords[ n-1 ], particle->mColour, Ogre::Quaternion::IDENTITY ) );
    }
    // the bounds, which the queue sorts transparent renderables by: the chain makes them when they are asked for
    m_chain->getBoundingBox();
    m_chain->_updateRenderQueue( queue, camera, lodCamera );
    outRenderables.push_back( m_chain );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::_setDatablock( Ogre::HlmsDatablock* datablock )
{GUCEF_TRACE;

    m_chain->setDatablock( datablock );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::_setMaterialName( const Ogre::String& matName, const Ogre::String& resourceGroup )
{GUCEF_TRACE;

    m_chain->setMaterialName( matName, resourceGroup );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::_notifyCurrentCamera( const Ogre::Camera* /* camera */, const Ogre::Camera* /* lodCamera */ )
{GUCEF_TRACE;

    // the chain takes the camera of the frame that is rendering when its vertices are made
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::_notifyAttached( Ogre::Node* parent )
{GUCEF_TRACE;

    m_parent = parent;
    m_chain->_notifyAttached( GUCEF_NULL );
    if ( GUCEF_NULL != parent )
        m_chain->_notifyAttached( parent );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::_notifyParticleQuota( size_t quota )
{GUCEF_TRACE;

    m_chain->setMaxChainElements( quota > 2 ? quota : 2 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::_notifyDefaultDimensions( Ogre::Real width, Ogre::Real /* height */ )
{GUCEF_TRACE;

    m_defaultWidth = width;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::setRenderQueueGroup( Ogre::uint8 queueId )
{GUCEF_TRACE;

    m_chain->setRenderQueueGroup( queueId );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::setRenderQueueSubGroup( Ogre::uint8 subGroupId )
{GUCEF_TRACE;

    m_chain->setRenderQueueSubGroup( subGroupId );
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::setKeepParticlesInLocalSpace( bool keepLocal )
{GUCEF_TRACE;

    m_keepLocal = keepLocal;
}

/*-------------------------------------------------------------------------*/

Ogre::SortMode
COgreNextRibbonRenderer::_getSortMode( void ) const
{GUCEF_TRACE;

    return Ogre::SM_DISTANCE;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::SetUvByIndex( bool uvByIndex )
{GUCEF_TRACE;

    m_uvByIndex = uvByIndex;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextRibbonRenderer::GetUvByIndex( void ) const
{GUCEF_TRACE;

    return m_uvByIndex;
}

/*-------------------------------------------------------------------------*/

void
COgreNextRibbonRenderer::SetUvTiling( float uvTiling )
{GUCEF_TRACE;

    m_uvTiling = uvTiling;
}

/*-------------------------------------------------------------------------*/

float
COgreNextRibbonRenderer::GetUvTiling( void ) const
{GUCEF_TRACE;

    return m_uvTiling;
}

/*-------------------------------------------------------------------------*/

size_t
COgreNextRibbonRenderer::GetElementCount( void ) const
{GUCEF_TRACE;

    return m_texCoords.size();
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< float >&
COgreNextRibbonRenderer::GetTexCoords( void ) const
{GUCEF_TRACE;

    return m_texCoords;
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

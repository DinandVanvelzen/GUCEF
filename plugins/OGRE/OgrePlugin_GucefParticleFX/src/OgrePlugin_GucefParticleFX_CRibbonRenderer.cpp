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
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>

#include "Ogre.h"
#include "OgreParticle.h"
#include "OgreStringConverter.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#include "OgrePlugin_GucefParticleFX_CTParameter.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H ? */

#include "OgrePlugin_GucefParticleFX_CRibbonRenderer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Ogre::String GetUvMode( const CRibbonRenderer& r ) { return r.uvByIndex ? "index" : "age"; }
void SetUvMode( CRibbonRenderer& r, const Ogre::String& v ) { r.uvByIndex = ( "index" == v ); }
Ogre::String GetUvTiling( const CRibbonRenderer& r ) { return Ogre::StringConverter::toString( r.uvTiling ); }
void SetUvTiling( CRibbonRenderer& r, const Ogre::String& v ) { r.uvTiling = Ogre::StringConverter::parseReal( v, 1.0f ); }
CTParameter< CRibbonRenderer > g_uvMode( GetUvMode, SetUvMode );
CTParameter< CRibbonRenderer > g_uvTiling( GetUvTiling, SetUvTiling );

/** The age of a particle in seconds */
inline float
AgeOf( const Ogre::Particle* particle )
{
    return particle->mTotalTimeToLive - particle->mTimeToLive;
}

inline Ogre::ColourValue
ColourOf( const Ogre::Particle* particle )
{
    Ogre::ColourValue colour;
    #if OGRE_ENDIAN == OGRE_ENDIAN_BIG
    colour.setAsRGBA( particle->mColour );
    #else
    colour.setAsABGR( particle->mColour );
    #endif
    return colour;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String CRibbonRenderer::TypeName = "gucef_ribbon";

/*-------------------------------------------------------------------------*/

CRibbonRenderer::CRibbonRenderer( const Ogre::String& name )
    : Ogre::ParticleSystemRenderer()
    , uvByIndex( false )
    , uvTiling( 1.0f )
    , m_chain( GUCEF_NULL )
    , m_parent( GUCEF_NULL )
    , m_keepLocal( false )
    , m_defaultWidth( 1.0f )
    , m_sorted()
    , m_texCoords()
{
    if ( createParamDictionary( "GucefRibbonRenderer" ) )
    {
        Ogre::ParamDictionary* dictionary = getParamDictionary();
        dictionary->addParameter( Ogre::ParameterDef( "uv_mode", "age: the texture runs along the strip by the normalised age; index: evenly over the particles", Ogre::PT_STRING ), &g_uvMode );
        dictionary->addParameter( Ogre::ParameterDef( "uv_tiling", "the repeats of the texture along the strip", Ogre::PT_REAL ), &g_uvTiling );
    }
    m_chain = OGRE_NEW Ogre::BillboardChain( name + "/GucefRibbon", 20, 1, true, true, true );
    m_chain->setTextureCoordDirection( Ogre::BillboardChain::TCD_U );
    m_chain->setOtherTextureCoordRange( 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

CRibbonRenderer::~CRibbonRenderer()
{
    // the chain is not an object of the node: it is detached here, or its destructor detaches it from the node
    m_chain->_notifyAttached( GUCEF_NULL );
    OGRE_DELETE m_chain;
    m_chain = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CRibbonRenderer::getType( void ) const
{
    return TypeName;
}

/*-------------------------------------------------------------------------*/

void
CRibbonRenderer::_updateRenderQueue( Ogre::RenderQueue* queue, std::vector< Ogre::Particle* >& currentParticles, bool /* cullIndividually */ )
{
    // detached while it is filled: the chain asks its node for an update on every change
    m_chain->_notifyAttached( GUCEF_NULL );
    m_chain->clearAllChains();
    m_texCoords.clear();
    if ( currentParticles.size() < 2 || GUCEF_NULL == m_parent )
        return;

    // the youngest first: the head of the strip
    m_sorted.assign( currentParticles.begin(), currentParticles.end() );
    std::stable_sort( m_sorted.begin(), m_sorted.end(), []( const Ogre::Particle* a, const Ogre::Particle* b ) { return AgeOf( a ) < AgeOf( b ); } );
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
        if ( uvByIndex || span <= 0.0f )
            along = (float) i / (float) ( count - 1 );
        else
            along = ( AgeOf( m_sorted[ i ] ) - youngest ) / span;
        m_texCoords[ i ] = along * uvTiling;
    }

    // addChainElement puts an element at the head: from the tail to the head
    for ( size_t n=count; n>0; --n )
    {
        const Ogre::Particle* particle = m_sorted[ n-1 ];
        // the chain draws in the space of its node: particles in world space go to that space
        const Ogre::Vector3 position = m_keepLocal ? particle->mPosition : m_parent->convertWorldToLocalPosition( particle->mPosition );
        const float width = particle->getOwnWidth() > 0.0f ? particle->getOwnWidth() : (float) m_defaultWidth;
        m_chain->addChainElement( 0, Ogre::BillboardChain::Element( position, width, m_texCoords[ n-1 ], ColourOf( particle ), Ogre::Quaternion::IDENTITY ) );
    }
    // attached for the render: the vertices are made in the space of the node when the chain is drawn
    m_chain->_notifyAttached( m_parent );
    // the bounds, which the queue sorts transparent renderables by: the chain makes them when they are asked for
    m_chain->getBoundingBox();
    m_chain->_updateRenderQueue( queue );
}

/*-------------------------------------------------------------------------*/

void
CRibbonRenderer::_setMaterial( Ogre::MaterialPtr& material )
{
    if ( material )
        m_chain->setMaterialName( material->getName(), material->getGroup() );
}

/*-------------------------------------------------------------------------*/

void
CRibbonRenderer::_notifyCurrentCamera( Ogre::Camera* camera )
{
    m_chain->_notifyCurrentCamera( camera );
}

/*-------------------------------------------------------------------------*/

void
CRibbonRenderer::_notifyAttached( Ogre::Node* parent, bool isTagPoint )
{
    m_parent = parent;
    m_chain->_notifyAttached( GUCEF_NULL );
    if ( GUCEF_NULL != parent )
        m_chain->_notifyAttached( parent, isTagPoint );
}

/*-------------------------------------------------------------------------*/

void
CRibbonRenderer::_notifyParticleQuota( size_t quota )
{
    m_chain->setMaxChainElements( quota > 2 ? quota : 2 );
}

/*-------------------------------------------------------------------------*/

void
CRibbonRenderer::_notifyDefaultDimensions( Ogre::Real width, Ogre::Real /* height */ )
{
    m_defaultWidth = width;
}

/*-------------------------------------------------------------------------*/

void
CRibbonRenderer::setRenderQueueGroup( Ogre::uint8 queueId )
{
    m_chain->setRenderQueueGroup( queueId );
}

/*-------------------------------------------------------------------------*/

void
CRibbonRenderer::setRenderQueueGroupAndPriority( Ogre::uint8 queueId, Ogre::ushort priority )
{
    m_chain->setRenderQueueGroupAndPriority( queueId, priority );
}

/*-------------------------------------------------------------------------*/

void
CRibbonRenderer::setKeepParticlesInLocalSpace( bool keepLocal )
{
    m_keepLocal = keepLocal;
}

/*-------------------------------------------------------------------------*/

Ogre::SortMode
CRibbonRenderer::_getSortMode( void ) const
{
    return Ogre::SM_DISTANCE;
}

/*-------------------------------------------------------------------------*/

void
CRibbonRenderer::visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables )
{
    m_chain->visitRenderables( visitor, debugRenderables );
}

/*-------------------------------------------------------------------------*/

size_t
CRibbonRenderer::GetElementCount( void ) const
{
    return m_texCoords.size();
}

/*-------------------------------------------------------------------------*/

const std::vector< float >&
CRibbonRenderer::GetTexCoords( void ) const
{
    return m_texCoords;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CRibbonRendererFactory::getType( void ) const
{
    return CRibbonRenderer::TypeName;
}

/*-------------------------------------------------------------------------*/

Ogre::ParticleSystemRenderer*
CRibbonRendererFactory::createInstance( const Ogre::String& name )
{
    return OGRE_NEW CRibbonRenderer( name );
}

/*-------------------------------------------------------------------------*/

void
CRibbonRendererFactory::destroyInstance( Ogre::ParticleSystemRenderer* renderer )
{
    OGRE_DELETE renderer;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

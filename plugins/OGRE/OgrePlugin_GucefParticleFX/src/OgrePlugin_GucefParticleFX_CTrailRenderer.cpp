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

#include "Ogre.h"
#include "OgreParticle.h"
#include "OgreStringConverter.h"

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#include "OgrePlugin_GucefParticleFX_CTParameter.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CTPARAMETER_H ? */

#ifndef GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#include "OgrePlugin_GucefParticleFX_CParticleAffectors.h"
#define GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H
#endif /* GUCEF_OGREPLUGIN_GUCEFPARTICLEFX_CPARTICLEAFFECTORS_H ? */

#include "OgrePlugin_GucefParticleFX_CTrailRenderer.h"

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

Ogre::String GetLifetime( const CTrailRenderer& r ) { return Ogre::StringConverter::toString( r.trailLifetime ); }
void SetLifetime( CTrailRenderer& r, const Ogre::String& v ) { r.trailLifetime = Ogre::StringConverter::parseReal( v, 1.0f ); }
Ogre::String GetMinVertexDistance( const CTrailRenderer& r ) { return Ogre::StringConverter::toString( r.minVertexDistance ); }
void SetMinVertexDistance( CTrailRenderer& r, const Ogre::String& v ) { r.minVertexDistance = Ogre::StringConverter::parseReal( v, 0.2f ); }
Ogre::String GetMaxElements( const CTrailRenderer& r ) { return Ogre::StringConverter::toString( r.maxElements ); }
void SetMaxElements( CTrailRenderer& r, const Ogre::String& v ) { const int n = Ogre::StringConverter::parseInt( v, 40 ); r.maxElements = n > 2 ? (size_t) n : 2; }
Ogre::String GetWidthKeys( const CTrailRenderer& r ) { return CParticleAffectorUtils::KeysToString( r.widthKeys ); }
void SetWidthKeys( CTrailRenderer& r, const Ogre::String& v ) { if ( !CParticleAffectorUtils::ParseKeys( v, 1, r.widthKeys ) ) r.widthKeys.clear(); }
Ogre::String GetColourKeys( const CTrailRenderer& r ) { return CParticleAffectorUtils::KeysToString( r.colourKeys ); }
void SetColourKeys( CTrailRenderer& r, const Ogre::String& v ) { if ( !CParticleAffectorUtils::ParseKeys( v, 4, r.colourKeys ) ) r.colourKeys.clear(); }
Ogre::String GetInheritColour( const CTrailRenderer& r ) { return Ogre::StringConverter::toString( r.inheritColour ); }
void SetInheritColour( CTrailRenderer& r, const Ogre::String& v ) { r.inheritColour = Ogre::StringConverter::parseBool( v, true ); }

CTParameter< CTrailRenderer > g_lifetime( GetLifetime, SetLifetime );
CTParameter< CTrailRenderer > g_minVertexDistance( GetMinVertexDistance, SetMinVertexDistance );
CTParameter< CTrailRenderer > g_maxElements( GetMaxElements, SetMaxElements );
CTParameter< CTrailRenderer > g_widthKeys( GetWidthKeys, SetWidthKeys );
CTParameter< CTrailRenderer > g_colourKeys( GetColourKeys, SetColourKeys );
CTParameter< CTrailRenderer > g_inheritColour( GetInheritColour, SetInheritColour );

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

const Ogre::String CTrailRenderer::TypeName = "gucef_trail";

/*-------------------------------------------------------------------------*/

CTrailRenderer::CTrailRenderer( const Ogre::String& name )
    : Ogre::ParticleSystemRenderer()
    , trailLifetime( 1.0f )
    , minVertexDistance( 0.2f )
    , maxElements( 40 )
    , widthKeys()
    , colourKeys()
    , inheritColour( true )
    , m_chain( GUCEF_NULL )
    , m_parent( GUCEF_NULL )
    , m_keepLocal( false )
    , m_defaultWidth( 1.0f )
    , m_quota( 1 )
    , m_trails()
    , m_strip()
{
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
    m_chain = OGRE_NEW Ogre::BillboardChain( name + "/GucefTrail", maxElements + 1, 1, true, true, true );
    m_chain->setTextureCoordDirection( Ogre::BillboardChain::TCD_U );
    m_chain->setOtherTextureCoordRange( 0.0f, 1.0f );
}

/*-------------------------------------------------------------------------*/

CTrailRenderer::~CTrailRenderer()
{
    // the chain is not an object of the node: it is detached here, or its destructor detaches it from the node
    m_chain->_notifyAttached( GUCEF_NULL );
    OGRE_DELETE m_chain;
    m_chain = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTrailRenderer::getType( void ) const
{
    return TypeName;
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::UpdateTrails( const std::vector< Ogre::Particle* >& particles )
{
    m_trails.Begin();
    for ( size_t p=0; p<particles.size(); ++p )
        m_trails.Update( *particles[ p ], minVertexDistance, trailLifetime, maxElements );
    m_trails.End();
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::ResizeChain( void )
{
    if ( m_chain->getNumberOfChains() != m_quota )
        m_chain->setNumberOfChains( m_quota );
    // the positions and the particle at the head
    if ( m_chain->getMaxChainElements() != maxElements + 1 )
        m_chain->setMaxChainElements( maxElements + 1 );
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::_updateRenderQueue( Ogre::RenderQueue* queue, std::vector< Ogre::Particle* >& currentParticles, bool /* cullIndividually */ )
{
    UpdateTrails( currentParticles );

    // detached while it is filled: the chain asks its node for an update on every change
    m_chain->_notifyAttached( GUCEF_NULL );
    ResizeChain();
    m_chain->clearAllChains();
    if ( GUCEF_NULL == m_parent )
        return;

    size_t chain = 0;
    float width[ 1 ];
    float colour[ 4 ];
    for ( size_t p=0; p<currentParticles.size() && chain<m_quota; ++p )
    {
        const Ogre::Particle* particle = currentParticles[ p ];
        if ( !m_trails.GetStrip( *particle, m_strip ) )
            continue;
        const size_t count = m_strip.size();
        const float particleWidth = particle->getOwnWidth() > 0.0f ? particle->getOwnWidth() : (float) m_defaultWidth;
        const Ogre::ColourValue particleColour = inheritColour ? ColourOf( particle ) : Ogre::ColourValue::White;

        // addChainElement puts an element at the head: from the end of the trail to the particle
        for ( size_t n=count; n>0; --n )
        {
            const size_t i = n - 1;
            const Ogre::Vector3& source = m_strip[ i ];
            const float along = (float) i / (float) ( count - 1 );
            CParticleAffectorUtils::Evaluate( widthKeys, 1, along, width );
            CParticleAffectorUtils::Evaluate( colourKeys, 4, along, colour );
            const Ogre::ColourValue tint( colour[ 0 ] * particleColour.r, colour[ 1 ] * particleColour.g, colour[ 2 ] * particleColour.b, colour[ 3 ] * particleColour.a );
            // the chain draws in the space of its node: particles in world space go to that space
            const Ogre::Vector3 position = m_keepLocal ? source : m_parent->convertWorldToLocalPosition( source );
            m_chain->addChainElement( chain, Ogre::BillboardChain::Element( position, particleWidth * width[ 0 ], along, tint, Ogre::Quaternion::IDENTITY ) );
        }
        ++chain;
    }
    if ( 0 == chain )
        return;
    // attached for the render: the vertices are made in the space of the node when the chain is drawn
    m_chain->_notifyAttached( m_parent );
    // the bounds, which the queue sorts transparent renderables by: the chain makes them when they are asked for
    m_chain->getBoundingBox();
    m_chain->_updateRenderQueue( queue );
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::_setMaterial( Ogre::MaterialPtr& material )
{
    if ( material )
        m_chain->setMaterialName( material->getName(), material->getGroup() );
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::_notifyCurrentCamera( Ogre::Camera* camera )
{
    m_chain->_notifyCurrentCamera( camera );
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::_notifyAttached( Ogre::Node* parent, bool isTagPoint )
{
    m_parent = parent;
    m_chain->_notifyAttached( GUCEF_NULL );
    if ( GUCEF_NULL != parent )
        m_chain->_notifyAttached( parent, isTagPoint );
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::_notifyParticleQuota( size_t quota )
{
    m_quota = quota > 1 ? quota : 1;
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::_notifyDefaultDimensions( Ogre::Real width, Ogre::Real /* height */ )
{
    m_defaultWidth = width;
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::setRenderQueueGroup( Ogre::uint8 queueId )
{
    m_chain->setRenderQueueGroup( queueId );
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::setRenderQueueGroupAndPriority( Ogre::uint8 queueId, Ogre::ushort priority )
{
    m_chain->setRenderQueueGroupAndPriority( queueId, priority );
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::setKeepParticlesInLocalSpace( bool keepLocal )
{
    m_keepLocal = keepLocal;
}

/*-------------------------------------------------------------------------*/

Ogre::SortMode
CTrailRenderer::_getSortMode( void ) const
{
    return Ogre::SM_DISTANCE;
}

/*-------------------------------------------------------------------------*/

void
CTrailRenderer::visitRenderables( Ogre::Renderable::Visitor* visitor, bool debugRenderables )
{
    m_chain->visitRenderables( visitor, debugRenderables );
}

/*-------------------------------------------------------------------------*/

const Ogre::String&
CTrailRendererFactory::getType( void ) const
{
    return CTrailRenderer::TypeName;
}

/*-------------------------------------------------------------------------*/

Ogre::ParticleSystemRenderer*
CTrailRendererFactory::createInstance( const Ogre::String& name )
{
    return OGRE_NEW CTrailRenderer( name );
}

/*-------------------------------------------------------------------------*/

void
CTrailRendererFactory::destroyInstance( Ogre::ParticleSystemRenderer* renderer )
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

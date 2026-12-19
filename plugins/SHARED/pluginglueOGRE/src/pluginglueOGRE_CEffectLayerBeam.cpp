/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#include <math.h>

#include "OgreSceneNode.h"
#include "OgreBillboardChain.h"
#include "OgreException.h"

#ifndef GUCEF_MATH_COPENSIMPLEX2NOISE_H
#include "gucefMATH_COpenSimplex2Noise.h"
#define GUCEF_MATH_COPENSIMPLEX2NOISE_H
#endif /* GUCEF_MATH_COPENSIMPLEX2NOISE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CEffectPlayerImpl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A jittering beam: one BillboardChain through the attach point and the hop points of the frame (the first
 *  beamMaxHops of them). Every hop has beamSegments + 1 chain elements, so the chain holds (segments + 1) x hops
 *  elements, the end points of a hop (which hops share, as two elements) exactly on the points. The elements between
 *  them are moved sideways by beamJitter x seeded noise, in the two directions perpendicular to the hop (two noise
 *  channels), the noise sampled at (segment, floor(layer age x beamJitterRate)): a function of the layer age and the
 *  seed alone, so a play with a start age shows what stepping to that age shows. The elements are chain element 0 at the
 *  last point to element N-1 at the attach point. The chain is cleared and refilled every step, and in world space: its
 *  node stays at the origin. Without hop points (no target) nothing is drawn.
 */
class CEffectBeamLayer : public CIEffectLayerInstance
{
    public:

    explicit CEffectBeamLayer( const SFX::SEffectLayer& layer )
        : CIEffectLayerInstance( layer )
        , m_object()
        , m_chain( GUCEF_NULL )
        , m_noise()
        , m_points()
        , m_fade()
    {GUCEF_TRACE;
    }

    virtual ~CEffectBeamLayer() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool Start( SEffectLayerServices& services, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Reset();
        m_object = services.pools->Acquire( EFFECTPOOLEDKIND_BILLBOARDCHAIN, ResolveEffectMaterial( m_layer.material ) );
        if ( m_object.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectBeamLayer: The chain of the layer \"" << m_layer.name << "\" cannot be made" );
            return false;
        }
        m_chain = static_cast< OgreV1::BillboardChain* >( m_object->GetObject() );
        m_noise.Seed( frame.seed );

        const size_t elements = (size_t) ( GetSegments() + 1 ) * (size_t) GetMaxHops();
        if ( m_chain->getMaxChainElements() != elements )
            m_chain->setMaxChainElements( elements );
        m_chain->clearAllChains();
        return true;
    }

    virtual void Update( SEffectLayerServices& /*services*/, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_chain )
            return;

        const Float32 fade = m_fade.Step( frame );
        const Float32 alpha = m_layer.GetAlphaAt( frame.layerNormalizedTime ) * fade;

        m_points.clear();
        m_points.push_back( frame.position );
        if ( GUCEF_NULL != frame.beamPoints )
        {
            const UInt32 maxHops = GetMaxHops();
            for ( size_t i=0; i<frame.beamPoints->size() && i<(size_t) maxHops; ++i )
                m_points.push_back( (*frame.beamPoints)[ i ] );
        }

        m_chain->clearAllChains();
        if ( m_points.size() < 2 || frame.culled || frame.lodReduced || !( alpha > 0.0f ) )
        {
            m_chain->setVisible( false );
            return;
        }

        Float32 width = m_layer.GetSizeAt( frame.layerNormalizedTime );
        if ( m_layer.scaleWithTarget )
            width *= frame.targetRadius;
        const Ogre::ColourValue colour( m_layer.colour.r, m_layer.colour.g, m_layer.colour.b, m_layer.colour.a * alpha );
        const Float32 cell = floorf( frame.layerAge * m_layer.beamJitterRate );
        const UInt32 segments = GetSegments();

        for ( size_t h=0; h+1<m_points.size(); ++h )
        {
            const Ogre::Vector3& from = m_points[ h ];
            const Ogre::Vector3 delta = m_points[ h + 1 ] - from;
            const Float32 length = delta.length();
            Ogre::Vector3 direction = length > 1e-6f ? delta / length : Ogre::Vector3::UNIT_X;
            Ogre::Vector3 first = direction.crossProduct( Ogre::Vector3::UNIT_Y );
            if ( first.squaredLength() < 1e-6f )
                first = direction.crossProduct( Ogre::Vector3::UNIT_X );
            first.normalise();
            Ogre::Vector3 second = direction.crossProduct( first );
            second.normalise();

            for ( UInt32 s=0; s<=segments; ++s )
            {
                const Float32 t = (Float32) s / (Float32) segments;
                Ogre::Vector3 position = from + delta * t;
                if ( s > 0 && s < segments && m_layer.beamJitter != 0.0f )
                {
                    const Float32 index = (Float32) ( (UInt32) h * segments + s ) * 1.37f + 0.31f;
                    const Float32 sideA = m_noise.Noise3D( index, cell * 0.93f + 0.5f, 0.0f );
                    const Float32 sideB = m_noise.Noise3D( index, cell * 0.93f + 0.5f, 17.5f );
                    position += ( first * sideA + second * sideB ) * m_layer.beamJitter;
                }
                m_chain->addChainElement( 0, OgreV1::BillboardChain::Element( position, width, t, colour, Ogre::Quaternion::IDENTITY ) );
            }
        }
        CEffectLine::UpdateBounds( *m_chain );
        m_chain->setVisible( true );
    }

    virtual void BeginFadeOut( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Begin();
    }

    virtual bool IsDone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL == m_chain || m_fade.IsDone();
    }

    virtual void Stop( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // parked by the free list when the reference goes: chains cleared, hidden
        m_chain = GUCEF_NULL;
        m_object.Unlink();
    }

    private:

    UInt32 GetSegments( void ) const
    {GUCEF_TRACE;

        return m_layer.beamSegments > 0 ? m_layer.beamSegments : 1;
    }

    UInt32 GetMaxHops( void ) const
    {GUCEF_TRACE;

        return m_layer.beamMaxHops > 0 ? m_layer.beamMaxHops : 1;
    }

    TEffectPooledObjectPtr m_object;
    OgreV1::BillboardChain* m_chain;
    MATH::COpenSimplex2Noise m_noise;
    GUCEF::vector< Ogre::Vector3 > m_points;
    SEffectLayerFade m_fade;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateBeamLayer( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    return GUCEF_NEW CEffectBeamLayer( layer );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

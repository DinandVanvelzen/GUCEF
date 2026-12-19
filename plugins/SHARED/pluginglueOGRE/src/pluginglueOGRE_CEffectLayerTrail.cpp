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
#include "OgreRibbonTrail.h"
#include "OgreException.h"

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
 *  A ribbon behind the attach point: an Ogre::RibbonTrail of trailElements elements over trailLength world units.
 *
 *  A RibbonTrail tracks a node and writes its geometry in world space, relative to the node it is attached to; the node
 *  it is attached to has to stand still. The layer therefore holds two pooled objects: the trail, whose own node stays
 *  at the origin, and an anchor (a pooled, never shown light, with its own node), which is placed at the attach
 *  position every step and tracked by the trail (addNode at Start, removeNode at Stop). The geometry is in world space
 *  whatever the worldSpace flag says.
 *
 *  Time: Ogre advances a trail's fading through a controller on the frame time (RibbonTrail::_timeUpdate), which is
 *  not tied to the effect's age. The layer never sets a colour or width change, so that controller is never made; the
 *  colours of the elements are written by the layer every step instead, as the layer colour times the alpha, the fade
 *  and a linear falloff along the trail (the head full, the tail 0). The node is moved and its listener run by the
 *  layer every step, so the trail follows the stepping of the player and not the frames of Ogre. A play
 *  with a start age places the node at the current attach position only: the history of the trail starts there.
 *
 *  A fading stop keeps the trail where it is (the anchor no longer moves) and fades it out.
 */
class CEffectTrailLayer : public CIEffectLayerInstance
{
    public:

    explicit CEffectTrailLayer( const SFX::SEffectLayer& layer )
        : CIEffectLayerInstance( layer )
        , m_trailObject()
        , m_anchorObject()
        , m_trail( GUCEF_NULL )
        , m_anchor( GUCEF_NULL )
        , m_tracking( false )
        , m_fade()
    {GUCEF_TRACE;
    }

    virtual ~CEffectTrailLayer() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool Start( SEffectLayerServices& services, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Reset();
        m_trailObject = services.pools->Acquire( EFFECTPOOLEDKIND_RIBBONTRAIL, ResolveEffectMaterial( m_layer.material ) );
        m_anchorObject = services.pools->Acquire( EFFECTPOOLEDKIND_LIGHT, "gucef/effects/trail_anchor" );
        if ( m_trailObject.IsNULL() || m_anchorObject.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectTrailLayer: The trail of the layer \"" << m_layer.name << "\" cannot be made" );
            m_trailObject.Unlink();
            m_anchorObject.Unlink();
            return false;
        }
        m_trail = static_cast< OgreV1::RibbonTrail* >( m_trailObject->GetObject() );
        m_anchor = m_anchorObject->GetNode();

        try
        {
            const size_t elements = m_layer.trailElements > 1 ? (size_t) m_layer.trailElements : 2;
            if ( m_trail->getMaxChainElements() != elements )
                m_trail->setMaxChainElements( elements );
            m_trail->setTrailLength( m_layer.trailLength > 0.0f ? m_layer.trailLength : 2.0f );
            m_trail->setInitialWidth( 0, GetWidth( frame ) );
            m_trail->setInitialColour( 0, MakeColour( 1.0f ) );

            // the pool shows the objects it hands out
            m_anchorObject->GetObject()->setVisible( false );
            m_anchor->setPosition( frame.position );
            // the trail takes positions into the space of its own node
            CEffectLine::UpdateTrackedNode( *m_trailObject->GetNode() );
            CEffectLine::UpdateTrackedNode( *m_anchor );
            m_trail->addNode( m_anchor );
            m_tracking = true;
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectTrailLayer: The trail of the layer \"" << m_layer.name << "\" cannot be set up: " << e.getDescription() );
            Release();
            return false;
        }
        return true;
    }

    virtual void Update( SEffectLayerServices& /*services*/, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_trail )
            return;

        const Float32 fade = m_fade.Step( frame );
        const Float32 alpha = m_layer.GetAlphaAt( frame.layerNormalizedTime ) * fade;

        if ( !m_fade.begun )
        {
            // the node moves and the trail follows it now: the trail takes the node's derived position in its listener
            m_anchor->setPosition( frame.position );
            CEffectLine::UpdateTrackedNode( *m_trailObject->GetNode() );
            CEffectLine::UpdateTrackedNode( *m_anchor );
        }

        const Float32 width = GetWidth( frame );
        const size_t count = m_trail->getNumChainElements( 0 );
        for ( size_t i=0; i<count; ++i )
        {
            OgreV1::BillboardChain::Element element = m_trail->getChainElement( 0, i );
            element.width = width;
            element.colour = MakeColour( alpha * ( 1.0f - (Float32) i / (Float32) count ) );
            m_trail->updateChainElement( 0, i, element );
        }
        CEffectLine::UpdateBounds( *m_trail );
        m_trail->setVisible( !( frame.culled || frame.lodReduced ) && alpha > 0.0f );
    }

    virtual void BeginFadeOut( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Begin();
    }

    virtual bool IsDone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL == m_trail || m_fade.IsDone();
    }

    virtual void Stop( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        Release();
    }

    private:

    Float32 GetWidth( const SEffectLayerFrame& frame ) const
    {GUCEF_TRACE;

        Float32 width = m_layer.GetSizeAt( frame.layerNormalizedTime );
        if ( m_layer.scaleWithTarget )
            width *= frame.targetRadius;
        return width > 0.0f ? width : 0.0f;
    }

    /** The layer colour with its alpha times 'alpha' */
    Ogre::ColourValue MakeColour( Float32 alpha ) const
    {GUCEF_TRACE;

        return Ogre::ColourValue( m_layer.colour.r, m_layer.colour.g, m_layer.colour.b, m_layer.colour.a * alpha );
    }

    /** The trail stops tracking the anchor (clearing itself), then both objects are parked by the free lists */
    void Release( void )
    {GUCEF_TRACE;

        if ( m_tracking && GUCEF_NULL != m_trail && GUCEF_NULL != m_anchor )
        {
            try
            {
                m_trail->removeNode( m_anchor );
            }
            catch ( const Ogre::Exception& e )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectTrailLayer: The trail cannot release its node: " << e.getDescription() );
            }
        }
        m_tracking = false;
        m_trail = GUCEF_NULL;
        m_anchor = GUCEF_NULL;
        m_trailObject.Unlink();
        m_anchorObject.Unlink();
    }

    TEffectPooledObjectPtr m_trailObject;
    TEffectPooledObjectPtr m_anchorObject;
    OgreV1::RibbonTrail* m_trail;
    Ogre::SceneNode* m_anchor;
    bool m_tracking;
    SEffectLayerFade m_fade;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateTrailLayer( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    return GUCEF_NEW CEffectTrailLayer( layer );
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

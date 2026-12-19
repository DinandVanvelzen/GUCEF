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

#include "OgreSceneNode.h"
#include "OgreBillboardSet.h"
#include "OgreBillboard.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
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
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
ResolveEffectMaterial( const CORE::CString& name )
{GUCEF_TRACE;

    const char* const fallbackName = "gucef/effects/decal_fallback";
    Ogre::MaterialManager* manager = Ogre::MaterialManager::getSingletonPtr();
    if ( GUCEF_NULL == manager )
        return name;

    try
    {
        if ( !name.IsNULLOrEmpty() && manager->resourceExists( name.STL_String() ) )
            return name;

        if ( !manager->resourceExists( fallbackName ) )
        {
            Ogre::MaterialPtr material = manager->create( fallbackName, Ogre::RGN_INTERNAL );
            Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
            pass->setLightingEnabled( false );
            pass->setVertexColourTracking( Ogre::TVC_DIFFUSE );
            pass->setSceneBlending( Ogre::SBT_TRANSPARENT_ALPHA );
            pass->setDepthWriteEnabled( false );
            pass->setDepthBias( 1.0f, 1.0f );
            pass->setCullingMode( Ogre::CULL_NONE );
        }
        if ( !name.IsNULLOrEmpty() )
        {
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "EffectLayer: The material \"" << name << "\" does not exist, the fallback material is used" );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectLayer: The fallback material cannot be made: " << e.getDescription() );
    }
    return fallbackName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A flat quad on the ground: a BillboardSet of type BBT_PERPENDICULAR_COMMON with the common direction +Y and the up
 *  vector +Z, so the quad lies in the XZ plane with its normal up. The billboard is as large as the set's default
 *  dimensions: 2 x the radius. The radius is the play radius (decalUsePlayRadius) times the scale curve, or the size
 *  with its curve (times the target's radius when scaleWithTarget). The quad hangs 0.02 x the radius (at least 0.01)
 *  above the ground height under the attach point. With a fill material a second quad of the same shape, a little
 *  higher, has the radius of the fill curve (over layer time) times the decal radius: the filling telegraph ring.
 *  Materials that do not exist are replaced by the fallback material (ResolveEffectMaterial).
 */
class CEffectGroundDecalLayer : public CIEffectLayerInstance
{
    public:

    explicit CEffectGroundDecalLayer( const SFX::SEffectLayer& layer )
        : CIEffectLayerInstance( layer )
        , m_decal()
        , m_fill()
        , m_decalSet( GUCEF_NULL )
        , m_fillSet( GUCEF_NULL )
        , m_decalBoard( GUCEF_NULL )
        , m_fillBoard( GUCEF_NULL )
        , m_fade()
    {GUCEF_TRACE;
    }

    virtual ~CEffectGroundDecalLayer() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool Start( SEffectLayerServices& services, const SEffectLayerFrame& /*frame*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Reset();
        m_decal = services.pools->Acquire( EFFECTPOOLEDKIND_BILLBOARDSET, ResolveEffectMaterial( m_layer.material ) );
        if ( m_decal.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectGroundDecalLayer: The decal quad of the layer \"" << m_layer.name << "\" cannot be made" );
            return false;
        }
        m_decalSet = static_cast< Ogre::BillboardSet* >( m_decal->GetObject() );
        m_decalBoard = SetUp( *m_decalSet );

        if ( !m_layer.fillMaterial.IsNULLOrEmpty() )
        {
            m_fill = services.pools->Acquire( EFFECTPOOLEDKIND_BILLBOARDSET, ResolveEffectMaterial( m_layer.fillMaterial ) );
            if ( m_fill.IsNULL() )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectGroundDecalLayer: The fill quad of the layer \"" << m_layer.name << "\" cannot be made" );
                m_decal.Unlink();
                m_decalSet = GUCEF_NULL;
                m_decalBoard = GUCEF_NULL;
                return false;
            }
            m_fillSet = static_cast< Ogre::BillboardSet* >( m_fill->GetObject() );
            m_fillBoard = SetUp( *m_fillSet );
        }
        return true;
    }

    virtual void Update( SEffectLayerServices& /*services*/, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_decalSet )
            return;

        const Float32 fade = m_fade.Step( frame );
        const Float32 alpha = m_layer.GetAlphaAt( frame.layerNormalizedTime ) * fade;
        const bool shown = !( frame.culled || frame.lodReduced ) && alpha > 0.0f;

        Float32 radius = 0.0f;
        if ( m_layer.decalUsePlayRadius )
        {
            radius = frame.playRadius;
            if ( m_layer.scaleCurve.GetPointCount() > 0 )
                radius *= m_layer.scaleCurve.Evaluate( frame.layerNormalizedTime );
        }
        else
        {
            radius = m_layer.GetSizeAt( frame.layerNormalizedTime );
            if ( m_layer.scaleWithTarget )
                radius *= frame.targetRadius;
        }
        if ( radius < 0.0f )
            radius = 0.0f;

        const Ogre::ColourValue colour( m_layer.colour.r, m_layer.colour.g, m_layer.colour.b, m_layer.colour.a * alpha );
        const Float32 lift = radius * 0.02f > 0.01f ? radius * 0.02f : 0.01f;
        const Ogre::Quaternion yaw( Ogre::Radian( frame.orientation.getYaw() ), Ogre::Vector3::UNIT_Y );

        Place( *m_decal, *m_decalSet, m_decalBoard, frame.position.x, frame.groundHeight + lift, frame.position.z, yaw, radius, colour, shown );
        if ( GUCEF_NULL != m_fillSet )
        {
            Float32 fill = 1.0f;
            if ( m_layer.fillCurve.GetPointCount() > 0 )
                fill = m_layer.fillCurve.Evaluate( frame.layerNormalizedTime );
            if ( fill < 0.0f ) fill = 0.0f;
            if ( fill > 1.0f ) fill = 1.0f;
            Place( *m_fill, *m_fillSet, m_fillBoard, frame.position.x, frame.groundHeight + lift * 2.0f, frame.position.z, yaw, radius * fill, colour, shown && fill > 0.0f );
        }
    }

    virtual void BeginFadeOut( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Begin();
    }

    virtual bool IsDone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL == m_decalSet || m_fade.IsDone();
    }

    virtual void Stop( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // parked by the free list when the references go: billboards removed, hidden
        m_decalSet = GUCEF_NULL;
        m_fillSet = GUCEF_NULL;
        m_decalBoard = GUCEF_NULL;
        m_fillBoard = GUCEF_NULL;
        m_decal.Unlink();
        m_fill.Unlink();
    }

    private:

    /** Pooled sets keep what their last user set: everything is set here, and the single billboard made */
    static Ogre::Billboard* SetUp( Ogre::BillboardSet& set )
    {GUCEF_TRACE;

        set.clear();
        set.setBillboardType( Ogre::BBT_PERPENDICULAR_COMMON );
        set.setBillboardOrigin( Ogre::BBO_CENTER );
        set.setCommonDirection( Ogre::Vector3::UNIT_Y );
        set.setCommonUpVector( Ogre::Vector3::UNIT_Z );
        set.setDefaultDimensions( 1.0f, 1.0f );
        return set.createBillboard( Ogre::Vector3::ZERO, Ogre::ColourValue::White );
    }

    static void Place( CEffectPooledObject& object, Ogre::BillboardSet& set, Ogre::Billboard* board, Float32 x, Float32 y, Float32 z,
                       const Ogre::Quaternion& orientation, Float32 radius, const Ogre::ColourValue& colour, bool visible )
    {GUCEF_TRACE;

        Ogre::SceneNode* node = object.GetNode();
        node->setPosition( x, y, z );
        node->setOrientation( orientation );
        set.setDefaultDimensions( radius * 2.0f, radius * 2.0f );
        board->setColour( colour );
        set.setVisible( visible );
    }

    TEffectPooledObjectPtr m_decal;
    TEffectPooledObjectPtr m_fill;
    Ogre::BillboardSet* m_decalSet;
    Ogre::BillboardSet* m_fillSet;
    Ogre::Billboard* m_decalBoard;
    Ogre::Billboard* m_fillBoard;
    SEffectLayerFade m_fade;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateGroundDecalLayer( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    return GUCEF_NEW CEffectGroundDecalLayer( layer );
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

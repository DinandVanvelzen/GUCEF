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
#include "OgreException.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CEffectPlayerImpl.h"

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #include "OgreItem.h"
#else
  #include "OgreEntity.h"
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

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
 *  A mesh around the target (ice block, shield bubble, cage): a pooled entity per mesh on the attach transform, scaled
 *  by the size (with its curve) times the target's radius when scaleWithTarget. A material of the layer replaces the
 *  materials of the sub meshes. The alpha (colour alpha x alpha curve x fade) is quantized to AlphaSteps; below the full
 *  alpha every material is replaced by its clone of that step (CEffectLine::MakeFadedClone: its opacity scaled, blended, no depth
 *  write), made once per (material, step) and kept in the material manager by name. The entity is hidden when culled
 *  or beyond the LOD distance.
 */
class CEffectMeshShellLayer : public CIEffectLayerInstance
{
    public:

    explicit CEffectMeshShellLayer( const SFX::SEffectLayer& layer )
        : CIEffectLayerInstance( layer )
        , m_object()
        , m_entity( GUCEF_NULL )
        , m_queueGroup( 0 )
        , m_node( GUCEF_NULL )
        , m_step( -1 )
        , m_fade()
    {GUCEF_TRACE;
    }

    virtual ~CEffectMeshShellLayer() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool Start( SEffectLayerServices& services, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Reset();
        m_object = services.pools->Acquire( EFFECTPOOLEDKIND_ENTITY, m_layer.mesh );
        if ( m_object.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectMeshShellLayer: The entity of the mesh \"" << m_layer.mesh << "\" cannot be made" );
            return false;
        }
        m_entity = static_cast< TEffectEntity* >( m_object->GetObject() );
        m_node = m_object->GetNode();
        m_queueGroup = (UInt8) m_entity->getRenderQueueGroup();
        m_step = -1;
        Place( frame );
        return true;
    }

    virtual void Update( SEffectLayerServices& /*services*/, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_entity )
            return;
        Place( frame );
    }

    virtual void BeginFadeOut( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Begin();
    }

    virtual bool IsDone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL == m_entity || m_fade.IsDone();
    }

    virtual void Stop( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_entity )
            m_entity->setRenderQueueGroup( m_queueGroup );
        m_entity = GUCEF_NULL;
        m_node = GUCEF_NULL;
        m_object.Unlink();
    }

    private:

    enum { AlphaSteps = 8 };

    void Place( const SEffectLayerFrame& frame )
    {GUCEF_TRACE;

        m_node->setPosition( frame.position );
        m_node->setOrientation( frame.orientation );
        Float32 scale = m_layer.GetSizeAt( frame.layerNormalizedTime );
        if ( m_layer.scaleWithTarget )
            scale *= frame.targetRadius;
        if ( scale < 0.0f )
            scale = 0.0f;
        m_node->setScale( scale, scale, scale );

        Float32 alpha = m_layer.colour.a * m_layer.GetAlphaAt( frame.layerNormalizedTime ) * m_fade.Step( frame );
        if ( alpha < 0.0f ) alpha = 0.0f;
        if ( alpha > 1.0f ) alpha = 1.0f;
        const int step = (int) ( alpha * (Float32) AlphaSteps + 0.5f );
        if ( step != m_step )
        {
            m_step = step;
            ApplyMaterials( step );
        }
        m_entity->setVisible( !( frame.culled || frame.lodReduced ) && step > 0 );
    }

    /** The materials of the sub entities for an alpha step: the originals or the layer's material, cloned for steps below full */
    void ApplyMaterials( int step )
    {GUCEF_TRACE;

        try
        {
            CEffectLine::CMaterial replacement;
            replacement.SetName( m_layer.material );
            const bool replaced = CEffectLine::HasMaterial( replacement );
            const bool blended = step > 0 && step < (int) AlphaSteps;

            for ( UInt32 s=0; s<CEffectLine::GetSubEntityCount( *m_entity ); ++s )
            {
                TEffectSubEntity* sub = CEffectLine::GetSubEntity( *m_entity, s );
                CEffectLine::CMaterial material;
                if ( replaced )
                    material = replacement;
                else
                    CEffectLine::GetMeshMaterial( *sub, material );

                CEffectLine::CMaterial clone;
                if ( !( blended && GetClone( material, step, clone ) && CEffectLine::SetMaterial( *sub, clone ) ) )
                    CEffectLine::SetMaterial( *sub, material );
            }
            // the pool keeps the entity for shells of any opacity
            m_entity->setRenderQueueGroup( blended ? CEffectLine::GetBlendedQueueGroup( m_queueGroup ) : m_queueGroup );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectMeshShellLayer: The materials of the shell \"" << m_layer.name << "\" cannot be set: " << e.getDescription() );
        }
    }

    /** The clone of a material for an alpha step, made on first use; false when the original does not exist */
    static bool GetClone( const CEffectLine::CMaterial& original, int step, CEffectLine::CMaterial& clone )
    {GUCEF_TRACE;

        clone.SetName( "gupvfxshell/" + original.GetName() + "#a" + CORE::Int32ToString( step ) );
        clone.SetGroup( original.GetGroup() );
        return CEffectLine::HasMaterial( clone ) || CEffectLine::MakeFadedClone( original, (Float32) step / (Float32) AlphaSteps, clone );
    }

    TEffectPooledObjectPtr m_object;
    TEffectEntity* m_entity;
    UInt8 m_queueGroup;                 /**< where the pooled entity is drawn when it does not blend */
    Ogre::SceneNode* m_node;
    int m_step;
    SEffectLayerFade m_fade;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateMeshShellLayer( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    return GUCEF_NEW CEffectMeshShellLayer( layer );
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

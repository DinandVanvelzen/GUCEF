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
#include <stdio.h>

#include "OgreSceneNode.h"
#include "OgreEntity.h"
#include "OgreSubEntity.h"
#include "OgreSubMesh.h"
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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A mesh around the target (ice block, shield bubble, cage): a pooled entity per mesh on the attach transform, scaled
 *  by the size (with its curve) times the target's radius when scaleWithTarget. A material of the layer replaces the
 *  materials of the sub meshes. The alpha (colour alpha x alpha curve x fade) is quantized to AlphaSteps; below the full
 *  alpha every material is replaced by its clone of that step (the diffuse alpha of its passes scaled, blended, no depth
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
        m_entity = static_cast< Ogre::Entity* >( m_object->GetObject() );
        m_node = m_object->GetNode();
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
            for ( unsigned int s=0; s<m_entity->getNumSubEntities(); ++s )
            {
                Ogre::SubEntity* sub = m_entity->getSubEntity( s );
                Ogre::String name = sub->getSubMesh()->getMaterialName();
                if ( !m_layer.material.IsNULLOrEmpty() && Ogre::MaterialManager::getSingleton().resourceExists( m_layer.material.STL_String() ) )
                    name = m_layer.material.STL_String();
                if ( step >= (int) AlphaSteps || step <= 0 )
                    sub->setMaterialName( name );
                else
                {
                    Ogre::MaterialPtr clone = GetClone( name, step );
                    if ( clone )
                        sub->setMaterial( clone );
                    else
                        sub->setMaterialName( name );
                }
            }
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectMeshShellLayer: The materials of the shell \"" << m_layer.name << "\" cannot be set: " << e.getDescription() );
        }
    }

    static Ogre::MaterialPtr GetClone( const Ogre::String& name, int step )
    {GUCEF_TRACE;

        Ogre::MaterialManager& manager = Ogre::MaterialManager::getSingleton();
        char suffix[ 16 ];
        snprintf( suffix, sizeof( suffix ), "#a%d", step );
        const Ogre::String cloneName = Ogre::String( "gupvfxshell/" ) + name + suffix;

        Ogre::MaterialPtr original = manager.getByName( name );
        if ( !original )
            return Ogre::MaterialPtr();
        Ogre::MaterialPtr existing = manager.getByName( cloneName, original->getGroup() );
        if ( existing )
            return existing;

        Ogre::MaterialPtr clone = original->clone( cloneName, original->getGroup() );
        // the techniques of other schemes (the shader generator's) were made for the original: the resolver makes them for the clone
        for ( int t=(int) clone->getNumTechniques() - 1; t>=0; --t )
            if ( clone->getTechnique( (unsigned short) t )->getSchemeName() != Ogre::MaterialManager::DEFAULT_SCHEME_NAME )
                clone->removeTechnique( (unsigned short) t );

        const Float32 alpha = (Float32) step / (Float32) AlphaSteps;
        for ( unsigned short t=0; t<clone->getNumTechniques(); ++t )
        {
            Ogre::Technique* technique = clone->getTechnique( t );
            for ( unsigned short p=0; p<technique->getNumPasses(); ++p )
            {
                Ogre::Pass* pass = technique->getPass( p );
                Ogre::ColourValue diffuse = pass->getDiffuse();
                diffuse.a *= alpha;
                pass->setDiffuse( diffuse );
                pass->setSceneBlending( Ogre::SBT_TRANSPARENT_ALPHA );
                pass->setDepthWriteEnabled( false );
            }
        }
        clone->load();
        return clone;
    }

    TEffectPooledObjectPtr m_object;
    Ogre::Entity* m_entity;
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

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

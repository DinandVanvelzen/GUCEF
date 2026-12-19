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
#include "OgreLight.h"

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
 *  A point light at the attach position. The diffuse (and specular) colour is the layer colour times the alpha curve,
 *  the fade and the flicker; the flicker is 1 - lightFlicker x (0.5 + 0.5 x noise), the noise seeded noise sampled at
 *  layer age x lightFlickerRate, so it is a function of the age alone. The range comes from lightRange
 *  (Ogre::Light::setAttenuation with the usual constant, linear and quadratic terms for it, CEffectLine::SetUpPointLight). A light counts 1 for the
 *  budget; one that is culled or beyond the LOD distance is off and counts 0, lights being the first thing LOD drops.
 */
class CEffectLightLayer : public CIEffectLayerInstance
{
    public:

    explicit CEffectLightLayer( const SFX::SEffectLayer& layer )
        : CIEffectLayerInstance( layer )
        , m_object()
        , m_light( GUCEF_NULL )
        , m_noise()
        , m_on( true )
        , m_fade()
    {GUCEF_TRACE;
    }

    virtual ~CEffectLightLayer() GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
    }

    virtual bool Start( SEffectLayerServices& services, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Reset();
        m_object = services.pools->Acquire( EFFECTPOOLEDKIND_LIGHT, CORE::CString::Empty );
        if ( m_object.IsNULL() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EffectLightLayer: The light of the layer \"" << m_layer.name << "\" cannot be made" );
            return false;
        }
        m_light = static_cast< Ogre::Light* >( m_object->GetObject() );
        m_noise.Seed( frame.seed );

        CEffectLine::PrepareLights( *services.scene->GetSceneManager() );
        CEffectLine::SetUpPointLight( *m_light, m_layer.lightRange > 0.001f ? m_layer.lightRange : 0.001f );
        m_on = true;
        return true;
    }

    virtual void Update( SEffectLayerServices& /*services*/, const SEffectLayerFrame& frame ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( GUCEF_NULL == m_light )
            return;

        m_object->GetNode()->setPosition( frame.position );

        Float32 flicker = 1.0f;
        if ( m_layer.lightFlicker > 0.0f )
            flicker = 1.0f - m_layer.lightFlicker * ( 0.5f + 0.5f * m_noise.Noise2D( frame.layerAge * m_layer.lightFlickerRate, 0.37f ) );

        const Float32 intensity = m_layer.GetAlphaAt( frame.layerNormalizedTime ) * m_fade.Step( frame ) * flicker * m_layer.colour.a;
        const Ogre::ColourValue colour( m_layer.colour.r * intensity, m_layer.colour.g * intensity, m_layer.colour.b * intensity, 1.0f );
        m_light->setDiffuseColour( colour );
        m_light->setSpecularColour( colour );

        m_on = !( frame.culled || frame.lodReduced ) && intensity > 0.0f;
        m_light->setVisible( m_on );
    }

    virtual void BeginFadeOut( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_fade.Begin();
    }

    virtual bool IsDone( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL == m_light || m_fade.IsDone();
    }

    virtual void Stop( SEffectLayerServices& /*services*/ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_light = GUCEF_NULL;
        m_object.Unlink();
    }

    virtual UInt32 GetLightCount( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return m_on ? 1 : 0;
    }

    private:

    TEffectPooledObjectPtr m_object;
    Ogre::Light* m_light;
    MATH::COpenSimplex2Noise m_noise;
    bool m_on;
    SEffectLayerFade m_fade;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIEffectLayerInstance*
CreateLightLayer( const SFX::SEffectLayer& layer )
{GUCEF_TRACE;

    return GUCEF_NEW CEffectLightLayer( layer );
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

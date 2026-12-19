/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#include "OgreLight.h"
#include "OgreSceneManager.h"
#include "Compositor/OgreCompositorShadowNode.h"

#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const COgreNextHlmsPassFeature::PassFeaturesProperty = "gucef_pass_features";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextHlmsPassFeature::COgreNextHlmsPassFeature( Int32 order )
    : m_order( order )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextHlmsPassFeature::~COgreNextHlmsPassFeature()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
COgreNextHlmsPassFeature::GetOrder( void ) const
{GUCEF_TRACE;

    return m_order;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPassFeature::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextHlmsPassFeature::GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPassFeature::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPassFeature::BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextHlmsPassFeature::GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const
{GUCEF_TRACE;

    return 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHlmsPassFeature::WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextHlmsPassFeature::GetDirectionalLights( const Ogre::CompositorShadowNode* shadowNode, Ogre::SceneManager& sceneManager, const Ogre::Light** lights, UInt32 maxCount )
{GUCEF_TRACE;

    const Ogre::LightArray& global = sceneManager.getGlobalLightList().lights;
    const Ogre::LightClosestArray* casters = GUCEF_NULL != shadowNode ? &shadowNode->getShadowCastingLights() : GUCEF_NULL;
    UInt32 count = 0;
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        const size_t lightCount = 0 != pass ? global.size() : ( GUCEF_NULL != casters ? casters->size() : 0 );
        for ( size_t i=0; i<lightCount && count<maxCount; ++i )
        {
            const Ogre::Light* light = 0 != pass ? global[ i ] : (*casters)[ i ].light;
            if ( GUCEF_NULL == light || Ogre::Light::LT_DIRECTIONAL != light->getType() )
                continue;
            if ( 0 != pass && GUCEF_NULL != casters && shadowNode->getAffectedLightsBitSet()[ i ] )
                continue;
            lights[ count++ ] = light;
        }
    }
    return count;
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

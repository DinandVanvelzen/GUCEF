/*
 *  pluginglueOGRE: the hardware skinning of the shader generator for the applications of GUCEF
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

#include "OgreMaterialManager.h"
#include "OgrePass.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreResourceGroupManager.h"
#include "OgreRoot.h"
#include "OgreShaderExHardwareSkinning.h"
#include "OgreShaderGenerator.h"
#include "OgreStringConverter.h"
#include "OgreTechnique.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "pluginglueOGRE_CHardwareSkinningSetup.h"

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The constants that a vertex program needs besides the bones: with the 256 constants of the least capable hardware 70 bones remain */
const UInt32 OtherVertexConstants = 46;

/** The rows of the matrix of a bone, a constant each */
const UInt32 ConstantsPerBone = 3;

const char* const OgreShadowCaster = "Ogre/TextureShadowCaster";
const char* const ShadowCasterPrefix = "GUCEF/SkinnedShadowCaster";

}

const UInt32 CHardwareSkinningSetup::MaxInfluences;
const UInt32 CHardwareSkinningSetup::MaxBones;
const UInt32 CHardwareSkinningSetup::DefaultBoneLimit;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHardwareSkinningSetup::CHardwareSkinningSetup( void )
    : m_boneLimit( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHardwareSkinningSetup::~CHardwareSkinningSetup()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CHardwareSkinningSetup::GetBoneLimitOf( const Ogre::RenderSystem& renderSystem )
{GUCEF_TRACE;

    const Ogre::RenderSystemCapabilities* capabilities = renderSystem.getCapabilities();
    const UInt32 constants = GUCEF_NULL == capabilities ? 0 : (UInt32) capabilities->getConstantFloatCount( Ogre::GPT_VERTEX_PROGRAM );
    if ( constants <= OtherVertexConstants + ConstantsPerBone )
        return DefaultBoneLimit;
    return std::min( ( constants - OtherVertexConstants ) / ConstantsPerBone, (UInt32) MaxBones );
}

/*-------------------------------------------------------------------------*/

bool
CHardwareSkinningSetup::Install( Ogre::RTShader::ShaderGenerator& generator, UInt32 boneLimit )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    const Ogre::RenderSystem* renderSystem = Ogre::Root::getSingleton().getRenderSystem();
    if ( 0 == boneLimit && GUCEF_NULL != renderSystem )
        boneLimit = GetBoneLimitOf( *renderSystem );
    m_boneLimit = std::min( std::max( boneLimit, (UInt32) 1 ), (UInt32) MaxBones );
    HardwareSkinningFactory::setMaxCalculableBoneCount( (Ogre::ushort) m_boneLimit );

    try
    {
        Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
        Ogre::MaterialPtr source = materials.getByName( OgreShadowCaster, Ogre::RGN_INTERNAL );
        if ( !source )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CHardwareSkinningSetup: The material " << OgreShadowCaster
                << " is not there: meshes that the GPU skins cast the shadow of their binding pose" );
            return false;
        }
        for ( UInt32 i=0; i<MaxInfluences; ++i )
        {
            const Ogre::String name = ShadowCasterPrefix + Ogre::StringConverter::toString( i + 1 );
            Ogre::MaterialPtr caster = materials.getByName( name, Ogre::RGN_INTERNAL );
            if ( !caster )
                caster = source->clone( name, Ogre::RGN_INTERNAL );
            caster->load();
            RenderState* state = GUCEF_NULL;
            if ( generator.createShaderBasedTechnique( *caster, Ogre::MaterialManager::DEFAULT_SCHEME_NAME, Ogre::MSN_SHADERGEN ) )
                state = generator.getRenderState( Ogre::MSN_SHADERGEN, *caster, 0 );
            if ( GUCEF_NULL == state )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CHardwareSkinningSetup: The shader generator makes no technique of the shadow caster " << name );
                materials.remove( caster );
                return false;
            }
            SubRenderState* skinning = generator.createSubRenderState( SRS_HARDWARE_SKINNING );
            skinning->setParameter( "type", "linear" );
            skinning->setParameter( "max_bone_count", Ogre::StringConverter::toString( m_boneLimit ) );
            skinning->setParameter( "weight_count", Ogre::StringConverter::toString( i + 1 ) );
            state->addTemplateSubRenderState( skinning );
            m_shadowCasters[ i ] = caster;
        }
        HardwareSkinningFactory::setCustomShadowCasterMaterials( ST_LINEAR, m_shadowCasters[ 0 ], m_shadowCasters[ 1 ], m_shadowCasters[ 2 ], m_shadowCasters[ 3 ] );
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "CHardwareSkinningSetup: Materials with up to " << m_boneLimit << " bones per sub mesh are skinned by the GPU" );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CHardwareSkinningSetup: The shadow casters cannot be made: " << e.getFullDescription() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CHardwareSkinningSetup::InstallDisabled( void )
{GUCEF_TRACE;

    Uninstall();
    Ogre::RTShader::HardwareSkinningFactory::setMaxCalculableBoneCount( 0 );
}

/*-------------------------------------------------------------------------*/

void
CHardwareSkinningSetup::Uninstall( void )
{GUCEF_TRACE;

    using namespace Ogre::RTShader;

    // the factory holds the materials in static variables, which outlive the material manager
    const Ogre::MaterialPtr none;
    HardwareSkinningFactory::setCustomShadowCasterMaterials( ST_LINEAR, none, none, none, none );
    HardwareSkinningFactory::setMaxCalculableBoneCount( (Ogre::ushort) DefaultBoneLimit );
    Ogre::MaterialManager* materials = Ogre::MaterialManager::getSingletonPtr();
    for ( UInt32 i=0; i<MaxInfluences; ++i )
    {
        if ( GUCEF_NULL != materials && m_shadowCasters[ i ] )
            materials->remove( m_shadowCasters[ i ] );
        m_shadowCasters[ i ].reset();
    }
    m_boneLimit = 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CHardwareSkinningSetup::GetBoneLimit( void ) const
{GUCEF_TRACE;

    return m_boneLimit;
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
CHardwareSkinningSetup::GetShadowCaster( UInt32 influences ) const
{GUCEF_TRACE;

    return 0 == influences || influences > MaxInfluences ? Ogre::MaterialPtr() : m_shadowCasters[ influences - 1 ];
}

/*-------------------------------------------------------------------------*/

void
CHardwareSkinningSetup::SetShadowCasterDepthBias( Float32 constantBias, Float32 slopeScaleBias )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<MaxInfluences; ++i )
    {
        if ( !m_shadowCasters[ i ] )
            continue;
        const Ogre::Material::Techniques& techniques = m_shadowCasters[ i ]->getTechniques();
        for ( size_t t=0; t<techniques.size(); ++t )
            for ( unsigned short p=0; p<techniques[ t ]->getNumPasses(); ++p )
                techniques[ t ]->getPass( p )->setDepthBias( constantBias, slopeScaleBias );
    }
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

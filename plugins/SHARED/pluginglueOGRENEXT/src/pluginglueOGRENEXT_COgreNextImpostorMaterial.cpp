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

#include "OgreHlmsPbsDatablock.h"
#include "OgreRenderSystem.h"
#include "OgreResourceGroupManager.h"
#include "OgreTextureFilters.h"
#include "OgreTextureGpuManager.h"

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_SFX_CIMPOSTORDEFINITION_H
#include "gucefSFX_CImpostorDefinition.h"
#define GUCEF_SFX_CIMPOSTORDEFINITION_H
#endif /* GUCEF_SFX_CIMPOSTORDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H
#include "pluginglueOGRENEXT_COgreNextImpostorMaterial.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTIMPOSTORMATERIAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#include "pluginglueOGRENEXT_COgreNextSceneExtras.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENEEXTRAS_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Ogre::TextureGpu*
GetAtlas( Ogre::TextureGpuManager& manager, const CORE::CString& name, const CORE::CString& resourceGroup, bool isColour )
{GUCEF_TRACE;

    const CORE::CString alias = name + ( isColour ? "#srgb" : "#linear" );
    return manager.createOrRetrieveTexture( name.STL_String(), alias.STL_String(), Ogre::GpuPageOutStrategy::Discard, Ogre::TextureFlags::AutomaticBatching | ( isColour ? Ogre::TextureFlags::PrefersLoadingFromFileAsSRGB : 0 ),
                                            Ogre::TextureTypes::Type2D, resourceGroup.STL_String(), Ogre::TextureFilter::TypeGenerateDefaultMipmaps );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
COgreNextImpostorMaterial::Apply( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, const SFX::CImpostorDefinition& definition, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !definition.IsValid( problem ) )
        return false;
    const CORE::CString names[ 2 ] = { definition.GetAlbedoAlphaTexture(), definition.GetNormalDepthTexture() };
    const Ogre::PbsTextureTypes slots[ 2 ] = { Ogre::PBSM_DIFFUSE, Ogre::PBSM_DETAIL0 };
    Ogre::TextureGpu* atlases[ 2 ] = { GUCEF_NULL, GUCEF_NULL };
    for ( UInt32 a=0; a<2; ++a )
    {
        if ( names[ a ].IsNULLOrEmpty() )
            continue;
        if ( !Ogre::ResourceGroupManager::getSingleton().resourceExists( resourceGroup.STL_String(), names[ a ].STL_String() ) )
        {
            problem = "the impostor " + definition.GetName() + " has no atlas: there is no file " + names[ a ];
            return false;
        }
        atlases[ a ] = GetAtlas( *hlms.getRenderSystem()->getTextureGpuManager(), names[ a ], resourceGroup, 0 == a );
    }
    UInt32 size = definition.GetAtlasSize();
    if ( 0 == size )
    {
        atlases[ 0 ]->scheduleTransitionTo( Ogre::GpuResidency::Resident );
        atlases[ 0 ]->waitForMetadata();
        size = atlases[ 0 ]->getWidth();
    }

    Ogre::HlmsSamplerblock sampler;
    sampler.mU = sampler.mV = sampler.mW = Ogre::TAM_CLAMP;
    sampler.setFiltering( Ogre::TFO_TRILINEAR );
    for ( UInt32 a=0; a<2; ++a )
    {
        datablock.setTexture( slots[ a ], atlases[ a ], &sampler );
        datablock.setTextureUvSource( slots[ a ], 0 );
    }
    const SFX::CImpostorMath::TVector3& centre = definition.GetCentre();
    datablock.setUserValue( 0, Ogre::Vector4( centre.x, centre.y, centre.z, definition.GetRadius() ) );
    datablock.setUserValue( 1, Ogre::Vector4( (Ogre::Real) definition.GetFramesPerSide(), SFX::CImpostorMath::MAPPING_OCTAHEDRAL == definition.GetMapping() ? 1.0f : 0.0f, definition.GetAlphaCutoff(),
                                              (Ogre::Real) size / ( (Ogre::Real) definition.GetFramesPerSide() * 2.0f * definition.GetRadius() ) ) );
    // shadow maps have the texture and the values of a material only when it has holes
    const bool isBlended = Ogre::HlmsPbsDatablock::None != datablock.getTransparencyMode();
    datablock.setAlphaTest( Ogre::CMPF_GREATER_EQUAL, isBlended );
    datablock.setTwoSidedLighting( false );
    Ogre::HlmsMacroblock macroblock = *datablock.getMacroblock();
    macroblock.mCullMode = Ogre::CULL_NONE;
    datablock.setMacroblock( macroblock );

    COgreNextMaterialExtension extension;
    extension.SetProperty( "gucef_impostor", 1 );
    extension.SetProperty( "gucef_impostor_lit", GUCEF_NULL != atlases[ 1 ] ? 1 : 0 );
    if ( definition.HasBody() )
    {
        const SFX::CImpostorMath::TVector3& bodyCentre = definition.GetBodyCentre();
        const SFX::CImpostorMath::TVector3& halfSize = definition.GetBodyHalfSize();
        const SFX::CImpostorMath::TVector3& colour = definition.GetBodyColour();
        extension.SetBody( Ogre::Vector3( bodyCentre.x, bodyCentre.y, bodyCentre.z ), Ogre::Vector3( halfSize.x, halfSize.y, halfSize.z ), Ogre::ColourValue( colour.x, colour.y, colour.z ) );
    }
    hlms.SetMaterialExtension( datablock, extension );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextImpostorMaterial::Apply( COgreNextHlmsPbs& hlms, Ogre::HlmsPbsDatablock& datablock, const CORE::CString& definitionResource, const CORE::CString& resourceGroup, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CDataNode document;
    SFX::CImpostorDefinition definition;
    return COgreNextSceneExtras::ReadDocument( definitionResource, resourceGroup, document, problem ) && definition.Deserialize( document, problem ) && Apply( hlms, datablock, definition, resourceGroup, problem );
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

/*
 *  pluginglueOGRENEXT: the aerial perspective of the atmosphere of a sky on the materials of a pass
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

#include "OgreHlmsManager.h"
#include "OgreHlmsSamplerblock.h"
#include "OgreRoot.h"
#include "CommandBuffer/OgreCbTexture.h"
#include "CommandBuffer/OgreCommandBuffer.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H
#include "pluginglueOGRENEXT_COgreNextSkyAtmosphere.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSKYATMOSPHERE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTAERIALPERSPECTIVE_H
#include "pluginglueOGRENEXT_COgreNextAerialPerspective.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTAERIALPERSPECTIVE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTAERIALPERSPECTIVE_H ? */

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

const char* const AerialProperty = "gucef_aerial_perspective";
const char* const AerialTextureName = "gucefAerialTable";
const UInt32 PassVectorCount = 2;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextAerialPerspective::COgreNextAerialPerspective( void )
    : COgreNextHlmsPassFeature( Order )
    , m_atmosphere( GUCEF_NULL )
    , m_samplerblock( GUCEF_NULL )
    , m_isActive( true )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        m_illuminance[ i ] = 1.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextAerialPerspective::~COgreNextAerialPerspective()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

void
COgreNextAerialPerspective::Release( void )
{GUCEF_TRACE;

    m_atmosphere = GUCEF_NULL;
    if ( GUCEF_NULL != m_samplerblock )
        Ogre::Root::getSingleton().getHlmsManager()->destroySamplerblock( m_samplerblock );
    m_samplerblock = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextAerialPerspective::SetAtmosphere( const COgreNextSkyAtmosphere* atmosphere )
{GUCEF_TRACE;

    m_atmosphere = atmosphere;
    if ( GUCEF_NULL != m_atmosphere && GUCEF_NULL == m_samplerblock )
    {
        Ogre::HlmsSamplerblock samplerblock;
        samplerblock.setFiltering( Ogre::TFO_BILINEAR );
        samplerblock.setAddressingMode( Ogre::TAM_CLAMP );
        m_samplerblock = Ogre::Root::getSingleton().getHlmsManager()->getSamplerblock( samplerblock );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreNextAerialPerspective::SetSunIlluminance( const Float32 illuminance[ 3 ], Float32 transmittance )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        m_illuminance[ i ] = illuminance[ i ];
    m_illuminance[ 3 ] = transmittance;
}

/*-------------------------------------------------------------------------*/

void
COgreNextAerialPerspective::SetActive( bool isActive )
{GUCEF_TRACE;

    m_isActive = isActive;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextAerialPerspective::IsActive( void ) const
{GUCEF_TRACE;

    return m_isActive && GUCEF_NULL != m_atmosphere && 0 < m_atmosphere->GetDrawCount() && m_atmosphere->GetAtmosphere().aerialPerspectiveScale > 0.0f;
}

/*-------------------------------------------------------------------------*/

void
COgreNextAerialPerspective::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( casterPass || !IsActive() )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( AerialProperty, 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextAerialPerspective::GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool ) const
{GUCEF_TRACE;

    return 0 != Ogre::Hlms::getProperty( properties, AerialProperty ) ? 1 : 0;
}

/*-------------------------------------------------------------------------*/

void
COgreNextAerialPerspective::SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool, Int32 firstSlot )
{GUCEF_TRACE;

    if ( 0 != Ogre::Hlms::getProperty( properties, AerialProperty ) )
        hlms._setTextureReg( Ogre::PixelShader, AerialTextureName, firstSlot );
}

/*-------------------------------------------------------------------------*/

void
COgreNextAerialPerspective::BindTextures( Ogre::CommandBuffer& commandBuffer, bool, UInt32 firstSlot )
{GUCEF_TRACE;

    *commandBuffer.addCommand< Ogre::CbTexture >() = Ogre::CbTexture( (Ogre::uint16) firstSlot, m_atmosphere->GetTable( COgreNextSkyAtmosphere::TABLE_AERIAL_PERSPECTIVE ), m_samplerblock );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextAerialPerspective::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return casterPass || !IsActive() ? 0 : PassVectorCount * 4 * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextAerialPerspective::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager&, Float32* data )
{GUCEF_TRACE;

    const MATERIAL::CSceneLookDefinition::SSky& sky = m_atmosphere->GetAtmosphere();
    data[ 0 ] = COgreNextSkyAtmosphere::DefaultAerialPerspectiveDistance;
    data[ 1 ] = sky.aerialPerspectiveStart;
    data[ 2 ] = sky.aerialPerspectiveScale;
    data[ 3 ] = 0.0f;
    for ( UInt32 i=0; i<4; ++i )
        data[ 4 + i ] = m_illuminance[ i ];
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

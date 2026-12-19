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

#include <math.h>
#include <string.h>

#include "OgreCamera.h"
#include "OgreDecal.h"
#include "OgreHlms.h"
#include "OgreNode.h"
#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreTimer.h"

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#include "pluginglueOGRENEXT_COgreNextDecals.h"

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const Int32 COgreNextDecals::Order;
const UInt32 COgreNextDecals::MaxDecals;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 FlagTransparent = 64;
const UInt32 FlagMultiplies = 128;
const UInt32 FlagIgnoresAlpha = 256;
const UInt32 LayerFactor = 512;

/*-------------------------------------------------------------------------*/

UInt64
GetMilliseconds( void )
{GUCEF_TRACE;

    return (UInt64) Ogre::Root::getSingleton().getTimer()->getMilliseconds();
}

/*-------------------------------------------------------------------------*/

Float32
Saturate( Float32 value )
{GUCEF_TRACE;

    return value < 0.0f ? 0.0f : ( value > 1.0f ? 1.0f : value );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextDecals::CSettings::CSettings( void )
    : sortOrder( 0 )
    , opacity( 1.0f )
    , startAngle( 180.0f )
    , endAngle( 180.0f )
    , drawDistance( 0.0f )
    , fadeScale( 1.0f )
    , fadeScreenSize( 0.0f )
    , fadeStartDelay( 0.0f )
    , fadeDuration( 0.0f )
    , affects( AFFECTS_ALL )
    , layers( 0xFF )
    , affectsTransparent( true )
    , multiplies( false )
    , ignoresAlphaDiffuse( false )
{GUCEF_TRACE;

    uvScale[ 0 ] = uvScale[ 1 ] = 1.0f;
    uvOffset[ 0 ] = uvOffset[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

COgreNextDecals::CEntry::CEntry( void )
    : decal( GUCEF_NULL )
    , settings()
    , startMilliseconds( 0 )
{GUCEF_TRACE;}

/*-------------------------------------------------------------------------*/

COgreNextDecals::COgreNextDecals( COgreNextHlmsPbs& hlms )
    : COgreNextHlmsPassFeature( Order )
    , m_hlms( &hlms )
    , m_entries()
{GUCEF_TRACE;}

/*-------------------------------------------------------------------------*/

COgreNextDecals::~COgreNextDecals()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDecals::GetCapacity( void ) const
{GUCEF_TRACE;

    UInt32 capacity = 16;
    while ( capacity < m_entries.size() )
        capacity *= 4;
    return capacity;
}

/*-------------------------------------------------------------------------*/

size_t
COgreNextDecals::Find( const Ogre::Decal& decal ) const
{GUCEF_TRACE;

    // the number says where it is, unless the decal is another one
    const size_t number = decal.mIgnoreDiffuseAlpha >> 1;
    return number > 0 && number <= m_entries.size() && m_entries[ number - 1 ].decal == &decal ? number - 1 : m_entries.size();
}

/*-------------------------------------------------------------------------*/

void
COgreNextDecals::WriteNumbers( size_t first )
{GUCEF_TRACE;

    for ( size_t i=first; i<m_entries.size(); ++i )
        m_entries[ i ].decal->mIgnoreDiffuseAlpha = (Ogre::uint16) ( ( ( i + 1 ) << 1 ) | ( m_entries[ i ].settings.ignoresAlphaDiffuse ? 1 : 0 ) );
}

/*-------------------------------------------------------------------------*/

bool
COgreNextDecals::Set( Ogre::Decal& decal, const CSettings& settings )
{GUCEF_TRACE;

    CEntry entry;
    entry.decal = &decal;
    entry.settings = settings;
    entry.startMilliseconds = GetMilliseconds();
    const size_t known = Find( decal );
    if ( known < m_entries.size() )
    {
        if ( m_entries[ known ].settings.sortOrder == settings.sortOrder )
        {
            entry.startMilliseconds = m_entries[ known ].startMilliseconds;
            m_entries[ known ] = entry;
            WriteNumbers( known );
            return true;
        }
        Remove( decal );
    }
    if ( m_entries.size() >= MaxDecals )
        return false;
    if ( m_entries.empty() )
        m_hlms->GetListener().AddFeature( *this );
    size_t at = m_entries.size();
    while ( at > 0 && m_entries[ at - 1 ].settings.sortOrder > settings.sortOrder )
        --at;
    m_entries.insert( m_entries.begin() + at, entry );
    WriteNumbers( at );
    return true;
}

/*-------------------------------------------------------------------------*/

const COgreNextDecals::CSettings*
COgreNextDecals::Get( const Ogre::Decal& decal ) const
{GUCEF_TRACE;

    const size_t index = Find( decal );
    return index < m_entries.size() ? &m_entries[ index ].settings : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDecals::Remove( Ogre::Decal& decal )
{GUCEF_TRACE;

    const size_t index = Find( decal );
    if ( index >= m_entries.size() )
        return;
    decal.mIgnoreDiffuseAlpha &= 1;
    m_entries.erase( m_entries.begin() + index );
    WriteNumbers( index );
    if ( m_entries.empty() )
        m_hlms->GetListener().RemoveFeature( *this );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDecals::Clear( void )
{GUCEF_TRACE;

    if ( m_entries.empty() )
        return;
    m_entries.clear();
    m_hlms->GetListener().RemoveFeature( *this );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDecals::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextDecals::GetFade( const CSettings& settings, Float32 distance, Float32 radius, Float32 tangentHalfFov, Float32 seconds )
{GUCEF_TRACE;

    Float32 fade = 1.0f;
    if ( settings.drawDistance > 0.0f )
    {
        const Float32 start = settings.drawDistance * Saturate( settings.fadeScale );
        fade *= settings.drawDistance > start ? Saturate( ( settings.drawDistance - distance ) / ( settings.drawDistance - start ) ) : ( distance < settings.drawDistance ? 1.0f : 0.0f );
    }
    if ( settings.fadeScreenSize > 0.0f && distance > 0.0f )
        fade *= Saturate( ( radius / ( distance * tangentHalfFov ) - 0.5f * settings.fadeScreenSize ) / ( 0.5f * settings.fadeScreenSize ) );
    if ( settings.fadeDuration > 0.0f )
        fade *= 1.0f - Saturate( ( seconds - settings.fadeStartDelay ) / settings.fadeDuration );
    return fade;
}

/*-------------------------------------------------------------------------*/

void
COgreNextDecals::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( casterPass || m_entries.empty() )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( "gucef_object_data", 1 );
    hlms._setProperty( "gucef_decals", (Ogre::int32) GetCapacity() );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextDecals::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return casterPass || m_entries.empty() ? 0 : 2 * GetCapacity() * 4 * (UInt32) sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextDecals::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager& sceneManager, Float32* data )
{GUCEF_TRACE;

    const Ogre::Camera* camera = sceneManager.getCamerasInProgress().renderingCamera;
    const Ogre::Vector3 eye = camera->getDerivedPosition();
    const Float32 tangent = (Float32) Ogre::Math::Tan( camera->getFOVy() * 0.5f );
    const UInt64 now = GetMilliseconds();
    for ( size_t i=0; i<m_entries.size(); ++i, data+=8 )
    {
        const CEntry& entry = m_entries[ i ];
        const CSettings& settings = entry.settings;
        Float32 fade = 1.0f;
        const Ogre::Node* node = entry.decal->getParentNode();
        if ( GUCEF_NULL != node && ( settings.drawDistance > 0.0f || settings.fadeScreenSize > 0.0f || settings.fadeDuration > 0.0f ) )
            fade = GetFade( settings, (Float32) node->_getDerivedPosition().distance( eye ), 0.5f * (Float32) node->_getDerivedScale().length(), tangent, (Float32) ( now - entry.startMilliseconds ) * 0.001f );
        data[ 0 ] = settings.opacity * fade;
        data[ 1 ] = settings.startAngle;
        data[ 2 ] = settings.endAngle;
        data[ 3 ] = (Float32) ( ( settings.affects & AFFECTS_ALL ) | ( settings.affectsTransparent ? FlagTransparent : 0 ) | ( settings.multiplies ? FlagMultiplies : 0 ) |
                                ( settings.ignoresAlphaDiffuse ? FlagIgnoresAlpha : 0 ) | ( ( settings.layers & 0xFF ) * LayerFactor ) );
        data[ 4 ] = settings.uvScale[ 0 ];
        data[ 5 ] = settings.uvScale[ 1 ];
        data[ 6 ] = settings.uvOffset[ 0 ];
        data[ 7 ] = settings.uvOffset[ 1 ];
    }
    memset( data, 0, ( GetCapacity() - m_entries.size() ) * 8 * sizeof( Float32 ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

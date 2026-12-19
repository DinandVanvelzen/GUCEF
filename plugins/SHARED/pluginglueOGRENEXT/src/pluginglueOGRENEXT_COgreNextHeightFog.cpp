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

#include "OgreHlms.h"

#include "pluginglueOGRENEXT_COgreNextHeightFog.h"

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

const UInt32 PassVectorCount = 5;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextHeightFog::COgreNextHeightFog( void )
    : COgreNextHlmsPassFeature( Order )
    , m_fog()
    , m_sunTransmittance( 1.0f )
    , m_isActive( true )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextHeightFog::~COgreNextHeightFog()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
COgreNextHeightFog::SetFog( const MATERIAL::CSceneLookDefinition::SFog& fog )
{GUCEF_TRACE;

    m_fog = fog;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHeightFog::SetSunTransmittance( Float32 transmittance )
{GUCEF_TRACE;

    m_sunTransmittance = transmittance;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHeightFog::SetActive( bool isActive )
{GUCEF_TRACE;

    m_isActive = isActive;
}

/*-------------------------------------------------------------------------*/

bool
COgreNextHeightFog::IsActive( void ) const
{GUCEF_TRACE;

    return m_isActive && MATERIAL::CSceneLookDefinition::FOGMODE_NONE != m_fog.mode;
}

/*-------------------------------------------------------------------------*/

void
COgreNextHeightFog::SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& )
{GUCEF_TRACE;

    if ( casterPass || !IsActive() )
        return;
    hlms._setProperty( PassFeaturesProperty, 1 );
    hlms._setProperty( "gucef_height_fog", 1 );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextHeightFog::GetPassDataSize( const Ogre::CompositorShadowNode*, bool casterPass, bool, Ogre::SceneManager& ) const
{GUCEF_TRACE;

    return casterPass || !IsActive() ? 0 : PassVectorCount * 4 * sizeof( Float32 );
}

/*-------------------------------------------------------------------------*/

void
COgreNextHeightFog::WritePassData( const Ogre::CompositorShadowNode*, bool, bool, Ogre::SceneManager&, Float32* data )
{GUCEF_TRACE;

    data[ 0 ] = m_fog.density;
    data[ 1 ] = m_fog.heightFalloff;
    data[ 2 ] = m_fog.height;
    data[ 3 ] = MATERIAL::CSceneLookDefinition::FOGMODE_EXP == m_fog.mode ? 1.0f : ( MATERIAL::CSceneLookDefinition::FOGMODE_EXP2 == m_fog.mode ? 2.0f : 3.0f );
    data[ 4 ] = m_fog.start;
    data[ 5 ] = m_fog.end;
    data[ 6 ] = m_fog.maxOpacity;
    data[ 7 ] = m_fog.cutoffDistance;
    data[ 8 ] = m_fog.directionalStart;
    data[ 9 ] = m_fog.secondDensity;
    data[ 10 ] = m_fog.secondHeightFalloff;
    data[ 11 ] = m_fog.height + m_fog.secondHeightOffset;
    for ( UInt32 i=0; i<3; ++i )
    {
        data[ 12 + i ] = m_fog.colour[ i ];
        data[ 16 + i ] = m_fog.directionalInscattering[ i ];
    }
    data[ 15 ] = m_sunTransmittance;
    data[ 19 ] = m_fog.directionalExponent;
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

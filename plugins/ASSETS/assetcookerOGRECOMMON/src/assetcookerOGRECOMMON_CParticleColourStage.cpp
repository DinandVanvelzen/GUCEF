/*
 *  assetcookerOGRECOMMON: what the cookers of the Ogre lines share: names, script writers and tables without Ogre itself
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLECOLOURSTAGE_H
#include "assetcookerOGRECOMMON_CParticleColourStage.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLECOLOURSTAGE_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CPARTICLECOLOURSTAGE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CParticleColourStage::CParticleColourStage( void )
    : m_time( 0.0f )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        m_colour[ i ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CParticleColourStage::SetTime( Float32 time )
{GUCEF_TRACE;

    m_time = time;
}

/*-------------------------------------------------------------------------*/

Float32
CParticleColourStage::GetTime( void ) const
{GUCEF_TRACE;

    return m_time;
}

/*-------------------------------------------------------------------------*/

void
CParticleColourStage::SetClampedColour( const Float32 rgba[ 4 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<4; ++i )
        m_colour[ i ] = rgba[ i ] < 0.0f ? 0.0f : ( rgba[ i ] > 1.0f ? 1.0f : rgba[ i ] );
}

/*-------------------------------------------------------------------------*/

const Float32*
CParticleColourStage::GetColour( void ) const
{GUCEF_TRACE;

    return m_colour;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

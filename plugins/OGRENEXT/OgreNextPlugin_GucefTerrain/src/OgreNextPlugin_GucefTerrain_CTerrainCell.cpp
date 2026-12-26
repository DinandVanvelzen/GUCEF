/*
 *  OgreNextPlugin_GucefTerrain: OgreNext plugin with the terrain renderer of GUCEF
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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINCELL_H
#include "OgreNextPlugin_GucefTerrain_CTerrainCell.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINCELL_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINCELL_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTerrainCell::CTerrainCell( void )
    : m_x( 0 )
    , m_z( 0 )
    , m_level( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTerrainCell::CTerrainCell( Int32 x, Int32 z, UInt32 level )
    : m_x( x )
    , m_z( z )
    , m_level( level )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
CTerrainCell::GetX( void ) const
{GUCEF_TRACE;

    return m_x;
}

/*-------------------------------------------------------------------------*/

Int32
CTerrainCell::GetZ( void ) const
{GUCEF_TRACE;

    return m_z;
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainCell::GetLevel( void ) const
{GUCEF_TRACE;

    return m_level;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCell::operator==( const CTerrainCell& other ) const
{GUCEF_TRACE;

    return m_x == other.m_x && m_z == other.m_z && m_level == other.m_level;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainCell::operator!=( const CTerrainCell& other ) const
{GUCEF_TRACE;

    return !( *this == other );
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

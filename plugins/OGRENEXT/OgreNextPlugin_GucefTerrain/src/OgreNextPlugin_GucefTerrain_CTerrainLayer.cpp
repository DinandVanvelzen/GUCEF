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

#ifndef GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLAYER_H
#include "OgreNextPlugin_GucefTerrain_CTerrainLayer.h"
#define GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLAYER_H
#endif /* GUCEF_OGRENEXTPLUGIN_GUCEFTERRAIN_CTERRAINLAYER_H ? */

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

CTerrainLayer::CTerrainLayer( void )
    : m_repeatX( 1.0f )
    , m_repeatZ( 1.0f )
    , m_offsetX( 0.0f )
    , m_offsetZ( 0.0f )
    , m_rotation( 0.0f )
    , m_blending( BLENDING_WEIGHT )
    , m_transition( 0.0f )
    , m_slice( 0 )
    , m_hasSurface( false )
    , m_normalStrength( 1.0f )
    , m_graph( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTerrainLayer::SetRepeat( Float32 x, Float32 z )
{GUCEF_TRACE;

    m_repeatX = x;
    m_repeatZ = z;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainLayer::GetRepeatX( void ) const
{GUCEF_TRACE;

    return m_repeatX;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainLayer::GetRepeatZ( void ) const
{GUCEF_TRACE;

    return m_repeatZ;
}

/*-------------------------------------------------------------------------*/

void
CTerrainLayer::SetOffset( Float32 x, Float32 z )
{GUCEF_TRACE;

    m_offsetX = x;
    m_offsetZ = z;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainLayer::GetOffsetX( void ) const
{GUCEF_TRACE;

    return m_offsetX;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainLayer::GetOffsetZ( void ) const
{GUCEF_TRACE;

    return m_offsetZ;
}

/*-------------------------------------------------------------------------*/

void
CTerrainLayer::SetRotation( Float32 radians )
{GUCEF_TRACE;

    m_rotation = radians;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainLayer::GetRotation( void ) const
{GUCEF_TRACE;

    return m_rotation;
}

/*-------------------------------------------------------------------------*/

void
CTerrainLayer::SetBlending( EBlending blending, Float32 transition )
{GUCEF_TRACE;

    m_blending = blending;
    m_transition = transition;
}

/*-------------------------------------------------------------------------*/

CTerrainLayer::EBlending
CTerrainLayer::GetBlending( void ) const
{GUCEF_TRACE;

    return m_blending;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainLayer::GetTransition( void ) const
{GUCEF_TRACE;

    return m_transition;
}

/*-------------------------------------------------------------------------*/

void
CTerrainLayer::SetSlice( UInt32 slice )
{GUCEF_TRACE;

    m_slice = slice;
}

/*-------------------------------------------------------------------------*/

UInt32
CTerrainLayer::GetSlice( void ) const
{GUCEF_TRACE;

    return m_slice;
}

/*-------------------------------------------------------------------------*/

void
CTerrainLayer::SetHasSurface( bool hasSurface )
{GUCEF_TRACE;

    m_hasSurface = hasSurface;
}

/*-------------------------------------------------------------------------*/

bool
CTerrainLayer::HasSurface( void ) const
{GUCEF_TRACE;

    return m_hasSurface;
}

/*-------------------------------------------------------------------------*/

void
CTerrainLayer::SetNormalStrength( Float32 strength )
{GUCEF_TRACE;

    m_normalStrength = strength;
}

/*-------------------------------------------------------------------------*/

Float32
CTerrainLayer::GetNormalStrength( void ) const
{GUCEF_TRACE;

    return m_normalStrength;
}

/*-------------------------------------------------------------------------*/

void
CTerrainLayer::SetGraph( Int32 graph )
{GUCEF_TRACE;

    m_graph = graph;
}

/*-------------------------------------------------------------------------*/

Int32
CTerrainLayer::GetGraph( void ) const
{GUCEF_TRACE;

    return m_graph;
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

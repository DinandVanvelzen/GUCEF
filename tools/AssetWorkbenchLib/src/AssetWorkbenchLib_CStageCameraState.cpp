/*
 *  AssetWorkbenchLib: the pose and the projection of the camera of one view of a stage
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

#include "AssetWorkbenchLib_CStageCameraState.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStageCameraState::CStageCameraState( void )
    : m_position()
    , m_orientation()
    , m_projection( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE )
    , m_fieldOfViewDegrees( 0.0f )
    , m_orthoHeight( 0.0f )
    , m_nearClip( 0.0f )
    , m_farClip( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const MATH::CTVector3D< Float32 >&
CStageCameraState::GetPosition( void ) const
{GUCEF_TRACE;

    return m_position;
}

/*-------------------------------------------------------------------------*/

void
CStageCameraState::SetPosition( const MATH::CTVector3D< Float32 >& value )
{GUCEF_TRACE;

    m_position = value;
}

/*-------------------------------------------------------------------------*/

const MATH::CTQuaternion< Float32 >&
CStageCameraState::GetOrientation( void ) const
{GUCEF_TRACE;

    return m_orientation;
}

/*-------------------------------------------------------------------------*/

void
CStageCameraState::SetOrientation( const MATH::CTQuaternion< Float32 >& value )
{GUCEF_TRACE;

    m_orientation = value;
}

/*-------------------------------------------------------------------------*/

CWorkbenchViewLayout::EProjection
CStageCameraState::GetProjection( void ) const
{GUCEF_TRACE;

    return m_projection;
}

/*-------------------------------------------------------------------------*/

void
CStageCameraState::SetProjection( CWorkbenchViewLayout::EProjection value )
{GUCEF_TRACE;

    m_projection = value;
}

/*-------------------------------------------------------------------------*/

Float32
CStageCameraState::GetFieldOfViewDegrees( void ) const
{GUCEF_TRACE;

    return m_fieldOfViewDegrees;
}

/*-------------------------------------------------------------------------*/

void
CStageCameraState::SetFieldOfViewDegrees( Float32 value )
{GUCEF_TRACE;

    m_fieldOfViewDegrees = value;
}

/*-------------------------------------------------------------------------*/

Float32
CStageCameraState::GetOrthoHeight( void ) const
{GUCEF_TRACE;

    return m_orthoHeight;
}

/*-------------------------------------------------------------------------*/

void
CStageCameraState::SetOrthoHeight( Float32 value )
{GUCEF_TRACE;

    m_orthoHeight = value;
}

/*-------------------------------------------------------------------------*/

Float32
CStageCameraState::GetNearClip( void ) const
{GUCEF_TRACE;

    return m_nearClip;
}

/*-------------------------------------------------------------------------*/

void
CStageCameraState::SetNearClip( Float32 value )
{GUCEF_TRACE;

    m_nearClip = value;
}

/*-------------------------------------------------------------------------*/

Float32
CStageCameraState::GetFarClip( void ) const
{GUCEF_TRACE;

    return m_farClip;
}

/*-------------------------------------------------------------------------*/

void
CStageCameraState::SetFarClip( Float32 value )
{GUCEF_TRACE;

    m_farClip = value;
}

/*-------------------------------------------------------------------------*/

bool
CStageCameraState::operator==( const CStageCameraState& other ) const
{GUCEF_TRACE;

    return m_position == other.m_position &&
           m_orientation == other.m_orientation &&
           m_projection == other.m_projection &&
           m_fieldOfViewDegrees == other.m_fieldOfViewDegrees &&
           m_orthoHeight == other.m_orthoHeight &&
           m_nearClip == other.m_nearClip &&
           m_farClip == other.m_farClip;
}

/*-------------------------------------------------------------------------*/

bool
CStageCameraState::operator!=( const CStageCameraState& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

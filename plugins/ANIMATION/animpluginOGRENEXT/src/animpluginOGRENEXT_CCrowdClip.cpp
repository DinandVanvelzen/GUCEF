/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#include "animpluginOGRENEXT_CCrowdClip.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CCrowdClip::CCrowdClip( void )
    : m_name()
    , m_firstFrame( 0 )
    , m_intervalCount( 1 )
    , m_duration( 1.0f )
    , m_isLooped( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CCrowdClip::CCrowdClip( const CORE::CString& name, UInt32 firstFrame, UInt32 intervalCount, Float32 duration, bool isLooped )
    : m_name( name )
    , m_firstFrame( firstFrame )
    , m_intervalCount( intervalCount > 0 ? intervalCount : 1 )
    , m_duration( duration > 0.0f ? duration : 1.0f )
    , m_isLooped( isLooped )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CCrowdClip::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

UInt32
CCrowdClip::GetFirstFrame( void ) const
{GUCEF_TRACE;

    return m_firstFrame;
}

/*-------------------------------------------------------------------------*/

UInt32
CCrowdClip::GetIntervalCount( void ) const
{GUCEF_TRACE;

    return m_intervalCount;
}

/*-------------------------------------------------------------------------*/

Float32
CCrowdClip::GetDuration( void ) const
{GUCEF_TRACE;

    return m_duration;
}

/*-------------------------------------------------------------------------*/

bool
CCrowdClip::IsLooped( void ) const
{GUCEF_TRACE;

    return m_isLooped;
}

/*-------------------------------------------------------------------------*/

Float32
CCrowdClip::GetClipTime( Float32 time ) const
{GUCEF_TRACE;

    if ( m_isLooped )
    {
        const Float32 rest = fmodf( time, m_duration );
        return rest < 0.0f ? rest + m_duration : rest;
    }
    return time < 0.0f ? 0.0f : ( time > m_duration ? m_duration : time );
}

/*-------------------------------------------------------------------------*/

Float32
CCrowdClip::GetFrame( Float32 clipTime ) const
{GUCEF_TRACE;

    // a little before the last frame, so that the frame behind it is one of the clip too
    const Float32 last = (Float32) m_intervalCount - 1.0f / 256.0f;
    const Float32 frame = clipTime * (Float32) m_intervalCount / m_duration;
    return (Float32) m_firstFrame + ( frame < 0.0f ? 0.0f : ( frame > last ? last : frame ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  assetcookerOGRECOMMON: the keys of a bone in a clip of the plan of a skeleton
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

#include "assetcookerOGRECOMMON_CSkeletonPlanTrack.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkeletonPlanTrack::CSkeletonPlanTrack( UInt32 bone )
    : m_bone( bone )
    , m_times()
    , m_offsets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonPlanTrack::GetBone( void ) const
{GUCEF_TRACE;

    return m_bone;
}

/*-------------------------------------------------------------------------*/

UInt32
CSkeletonPlanTrack::GetKeyCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_times.size();
}

/*-------------------------------------------------------------------------*/

Float32
CSkeletonPlanTrack::GetKeyTime( UInt32 key ) const
{GUCEF_TRACE;

    return m_times[ key ];
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Transform3D&
CSkeletonPlanTrack::GetKey( UInt32 key ) const
{GUCEF_TRACE;

    return m_offsets[ key ];
}

/*-------------------------------------------------------------------------*/

void
CSkeletonPlanTrack::AddKey( Float32 time, const MATH::TFloat32Transform3D& offset )
{GUCEF_TRACE;

    m_times.push_back( time );
    m_offsets.push_back( offset );
}

/*-------------------------------------------------------------------------*/

void
CSkeletonPlanTrack::KeepKeys( const GUCEF::vector< UInt32 >& keys )
{GUCEF_TRACE;

    GUCEF::vector< Float32 > times;
    GUCEF::vector< MATH::TFloat32Transform3D > offsets;
    times.reserve( keys.size() );
    offsets.reserve( keys.size() );
    for ( size_t k=0; k<keys.size(); ++k )
    {
        times.push_back( m_times[ keys[ k ] ] );
        offsets.push_back( m_offsets[ keys[ k ] ] );
    }
    m_times.swap( times );
    m_offsets.swap( offsets );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

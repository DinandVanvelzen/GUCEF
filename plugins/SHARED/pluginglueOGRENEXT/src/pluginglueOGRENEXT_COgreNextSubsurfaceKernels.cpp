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

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACEKERNELS_H
#include "pluginglueOGRENEXT_COgreNextSubsurfaceKernels.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACEKERNELS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSUBSURFACEKERNELS_H ? */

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

// the share of the energy of the widest colour that the kernel reaches
const Float32 KernelRange = 0.99f;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextSubsurfaceKernels::COgreNextSubsurfaceKernels( void )
    : m_profiles()
{GUCEF_TRACE;

    memset( m_values, 0, sizeof( m_values ) );
}

/*-------------------------------------------------------------------------*/

COgreNextSubsurfaceKernels::~COgreNextSubsurfaceKernels()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSubsurfaceKernels::GetSlot( const MATERIAL::CSubsurfaceProfile& profile )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_profiles.size(); ++i )
        if ( m_profiles[ i ].HasSameValues( profile ) )
            return (UInt32) i + 1;
    if ( m_profiles.size() >= MaxProfiles )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreNextSubsurfaceKernels: there is no room for the kernel of the subsurface profile " << profile.name << ": its materials are lit without the blur" );
        return 0;
    }
    Float32 offsets[ SampleCount ];
    Float32 weights[ SampleCount * 3 ];
    if ( !profile.BuildSeparableKernel( ( SampleCount + 1 ) / 2, KernelRange, offsets, weights ) )
        return 0;
    Float32* values = m_values + m_profiles.size() * SampleCount * 4;
    for ( UInt32 s=0; s<SampleCount; ++s )
    {
        for ( UInt32 c=0; c<3; ++c )
            values[ s * 4 + c ] = weights[ s * 3 + c ];
        values[ s * 4 + 3 ] = offsets[ s ];
    }
    m_profiles.push_back( profile );
    return (UInt32) m_profiles.size();
}

/*-------------------------------------------------------------------------*/

UInt32
COgreNextSubsurfaceKernels::GetProfileCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_profiles.size();
}

/*-------------------------------------------------------------------------*/

const Float32*
COgreNextSubsurfaceKernels::GetValues( void ) const
{GUCEF_TRACE;

    return m_values;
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

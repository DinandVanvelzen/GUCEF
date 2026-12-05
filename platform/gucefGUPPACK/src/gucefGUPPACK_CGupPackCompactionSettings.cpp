/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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

#include "gucefGUPPACK_CGupPackCompactionSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGupPackCompactionSettings::CGupPackCompactionSettings( void )
    : m_update()
    , m_mode( GUPPACK_COMPACT_AUTO )
    , m_builder()
    , m_entryDefaults()
    , m_overrideChunking( false )
    , m_overrideCompression( false )
    , m_overrideProtection( false )
    , m_overrideLayout( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackCompactionSettings::~CGupPackCompactionSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CGupPackUpdateSettings&
CGupPackCompactionSettings::GetUpdate( void ) const
{GUCEF_TRACE;

    return m_update;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionSettings::SetUpdate( const CGupPackUpdateSettings& value )
{GUCEF_TRACE;

    m_update = value;
}

/*-------------------------------------------------------------------------*/

EGupPackCompactionMode
CGupPackCompactionSettings::GetMode( void ) const
{GUCEF_TRACE;

    return m_mode;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionSettings::SetMode( EGupPackCompactionMode value )
{GUCEF_TRACE;

    m_mode = value;
}

/*-------------------------------------------------------------------------*/

const CGupPackBuilderSettings&
CGupPackCompactionSettings::GetBuilder( void ) const
{GUCEF_TRACE;

    return m_builder;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionSettings::SetBuilder( const CGupPackBuilderSettings& value )
{GUCEF_TRACE;

    m_builder = value;
}

/*-------------------------------------------------------------------------*/

const CGupPackEntrySettings&
CGupPackCompactionSettings::GetEntryDefaults( void ) const
{GUCEF_TRACE;

    return m_entryDefaults;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionSettings::SetEntryDefaults( const CGupPackEntrySettings& value )
{GUCEF_TRACE;

    m_entryDefaults = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCompactionSettings::GetOverrideChunking( void ) const
{GUCEF_TRACE;

    return m_overrideChunking;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionSettings::SetOverrideChunking( bool value )
{GUCEF_TRACE;

    m_overrideChunking = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCompactionSettings::GetOverrideCompression( void ) const
{GUCEF_TRACE;

    return m_overrideCompression;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionSettings::SetOverrideCompression( bool value )
{GUCEF_TRACE;

    m_overrideCompression = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCompactionSettings::GetOverrideProtection( void ) const
{GUCEF_TRACE;

    return m_overrideProtection;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionSettings::SetOverrideProtection( bool value )
{GUCEF_TRACE;

    m_overrideProtection = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackCompactionSettings::GetOverrideLayout( void ) const
{GUCEF_TRACE;

    return m_overrideLayout;
}

/*-------------------------------------------------------------------------*/

void
CGupPackCompactionSettings::SetOverrideLayout( bool value )
{GUCEF_TRACE;

    m_overrideLayout = value;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

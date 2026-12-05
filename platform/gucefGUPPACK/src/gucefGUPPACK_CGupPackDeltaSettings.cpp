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

#include <string.h>

#include "gucefGUPPACK_CGupPackDeltaSettings.h"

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

CGupPackDeltaSettings::CGupPackDeltaSettings( void )
    : m_builder()
    , m_entryDefaults()
    , m_baseGeneration( 0 )
    , m_resultGeneration( 0 )
    , m_inheritFromBase( true )
    , m_embedResultIndex( true )
    , m_compareModificationTimes( false )
    , m_useWorkers( true )
    , m_creatorTool( "guppack delta" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackDeltaSettings::CGupPackDeltaSettings( const CGupPackDeltaSettings& src )
    : m_builder( src.m_builder )
    , m_entryDefaults( src.m_entryDefaults )
    , m_baseGeneration( src.m_baseGeneration )
    , m_resultGeneration( src.m_resultGeneration )
    , m_inheritFromBase( src.m_inheritFromBase )
    , m_embedResultIndex( src.m_embedResultIndex )
    , m_compareModificationTimes( src.m_compareModificationTimes )
    , m_useWorkers( src.m_useWorkers )
    , m_creatorTool( src.m_creatorTool )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CGupPackDeltaSettings&
CGupPackDeltaSettings::operator=( const CGupPackDeltaSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_builder = src.m_builder;
        m_entryDefaults = src.m_entryDefaults;
        m_baseGeneration = src.m_baseGeneration;
        m_resultGeneration = src.m_resultGeneration;
        m_inheritFromBase = src.m_inheritFromBase;
        m_embedResultIndex = src.m_embedResultIndex;
        m_compareModificationTimes = src.m_compareModificationTimes;
        m_useWorkers = src.m_useWorkers;
        m_creatorTool = src.m_creatorTool;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaSettings::~CGupPackDeltaSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CGupPackBuilderSettings&
CGupPackDeltaSettings::GetBuilder( void ) const
{GUCEF_TRACE;

    return m_builder;
}

/*-------------------------------------------------------------------------*/

CGupPackBuilderSettings&
CGupPackDeltaSettings::GetBuilder( void )
{GUCEF_TRACE;

    return m_builder;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaSettings::SetBuilder( const CGupPackBuilderSettings& value )
{GUCEF_TRACE;

    m_builder = value;
}

/*-------------------------------------------------------------------------*/

const CGupPackEntrySettings&
CGupPackDeltaSettings::GetEntryDefaults( void ) const
{GUCEF_TRACE;

    return m_entryDefaults;
}

/*-------------------------------------------------------------------------*/

CGupPackEntrySettings&
CGupPackDeltaSettings::GetEntryDefaults( void )
{GUCEF_TRACE;

    return m_entryDefaults;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaSettings::SetEntryDefaults( const CGupPackEntrySettings& value )
{GUCEF_TRACE;

    m_entryDefaults = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaSettings::GetBaseGeneration( void ) const
{GUCEF_TRACE;

    return m_baseGeneration;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaSettings::SetBaseGeneration( UInt64 value )
{GUCEF_TRACE;

    m_baseGeneration = value;
}

/*-------------------------------------------------------------------------*/

UInt64
CGupPackDeltaSettings::GetResultGeneration( void ) const
{GUCEF_TRACE;

    return m_resultGeneration;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaSettings::SetResultGeneration( UInt64 value )
{GUCEF_TRACE;

    m_resultGeneration = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaSettings::GetInheritFromBase( void ) const
{GUCEF_TRACE;

    return m_inheritFromBase;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaSettings::SetInheritFromBase( bool value )
{GUCEF_TRACE;

    m_inheritFromBase = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaSettings::GetEmbedResultIndex( void ) const
{GUCEF_TRACE;

    return m_embedResultIndex;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaSettings::SetEmbedResultIndex( bool value )
{GUCEF_TRACE;

    m_embedResultIndex = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaSettings::GetCompareModificationTimes( void ) const
{GUCEF_TRACE;

    return m_compareModificationTimes;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaSettings::SetCompareModificationTimes( bool value )
{GUCEF_TRACE;

    m_compareModificationTimes = value;
}

/*-------------------------------------------------------------------------*/

bool
CGupPackDeltaSettings::GetUseWorkers( void ) const
{GUCEF_TRACE;

    return m_useWorkers;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaSettings::SetUseWorkers( bool value )
{GUCEF_TRACE;

    m_useWorkers = value;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CGupPackDeltaSettings::GetCreatorTool( void ) const
{GUCEF_TRACE;

    return m_creatorTool;
}

/*-------------------------------------------------------------------------*/

void
CGupPackDeltaSettings::SetCreatorTool( const CORE::CString& value )
{GUCEF_TRACE;

    m_creatorTool = value;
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

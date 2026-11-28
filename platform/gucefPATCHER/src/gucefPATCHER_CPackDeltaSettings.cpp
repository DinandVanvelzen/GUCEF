/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefPATCHER_CPackDeltaSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

const UInt32 CPackDeltaSettings::DefaultMaxChainLength;
const UInt32 CPackDeltaSettings::DefaultMaxChainPercentOfBase;
const UInt64 CPackDeltaSettings::DefaultMinimumBaseBytes;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackDeltaSettings::CPackDeltaSettings( void )
    : CORE::CIConfigurable()
    , enabled( false )
    , maxChainLength( DefaultMaxChainLength )
    , maxChainPercentOfBase( DefaultMaxChainPercentOfBase )
    , minimumBaseBytes( DefaultMinimumBaseBytes )
    , recoverAtStart( true )
    , maintainAfterUpdate( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaSettings::CPackDeltaSettings( const CPackDeltaSettings& src )
    : CORE::CIConfigurable( src )
    , enabled( src.enabled )
    , maxChainLength( src.maxChainLength )
    , maxChainPercentOfBase( src.maxChainPercentOfBase )
    , minimumBaseBytes( src.minimumBaseBytes )
    , recoverAtStart( src.recoverAtStart )
    , maintainAfterUpdate( src.maintainAfterUpdate )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaSettings::~CPackDeltaSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaSettings&
CPackDeltaSettings::operator=( const CPackDeltaSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        enabled = src.enabled;
        maxChainLength = src.maxChainLength;
        maxChainPercentOfBase = src.maxChainPercentOfBase;
        minimumBaseBytes = src.minimumBaseBytes;
        recoverAtStart = src.recoverAtStart;
        maintainAfterUpdate = src.maintainAfterUpdate;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaSettings::operator==( const CPackDeltaSettings& other ) const
{GUCEF_TRACE;

    return enabled == other.enabled && maxChainLength == other.maxChainLength && maxChainPercentOfBase == other.maxChainPercentOfBase &&
           minimumBaseBytes == other.minimumBaseBytes && recoverAtStart == other.recoverAtStart && maintainAfterUpdate == other.maintainAfterUpdate;
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaSettings::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( maxChainLength < 1 || maxChainLength > 64 )
        problem = "maxChainLength is from 1 to 64";
    else
    if ( maxChainPercentOfBase < 1 || maxChainPercentOfBase > 100 )
        problem = "maxChainPercentOfBase is from 1 to 100";
    return problem.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    config.SetAttribute( "enabled", enabled );
    config.SetAttribute( "maxChainLength", maxChainLength );
    config.SetAttribute( "maxChainPercentOfBase", maxChainPercentOfBase );
    config.SetAttribute( "minimumBaseBytes", minimumBaseBytes );
    config.SetAttribute( "recoverAtStart", recoverAtStart );
    config.SetAttribute( "maintainAfterUpdate", maintainAfterUpdate );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    enabled = config.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( enabled, true );
    maxChainLength = config.GetAttributeValueOrChildValueByName( "maxChainLength" ).AsUInt32( maxChainLength, true );
    maxChainPercentOfBase = config.GetAttributeValueOrChildValueByName( "maxChainPercentOfBase" ).AsUInt32( maxChainPercentOfBase, true );
    minimumBaseBytes = config.GetAttributeValueOrChildValueByName( "minimumBaseBytes" ).AsUInt64( minimumBaseBytes, true );
    recoverAtStart = config.GetAttributeValueOrChildValueByName( "recoverAtStart" ).AsBool( recoverAtStart, true );
    maintainAfterUpdate = config.GetAttributeValueOrChildValueByName( "maintainAfterUpdate" ).AsBool( maintainAfterUpdate, true );
    CORE::CString problem;
    return IsValid( problem );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackDeltaSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CPackDeltaSettings";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

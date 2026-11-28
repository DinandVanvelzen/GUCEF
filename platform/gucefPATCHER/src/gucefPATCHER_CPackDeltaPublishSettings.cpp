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

#ifndef GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#include "gucefPATCHER_CReleaseDocumentRules.h"
#define GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H
#endif /* GUCEF_PATCHER_CRELEASEDOCUMENTRULES_H ? */

#include "gucefPATCHER_CPackDeltaPublishSettings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

const UInt32 CPackDeltaPublishSettings::DefaultWindow;
const UInt32 CPackDeltaPublishSettings::DefaultMaxLinkPercentOfPack;
const UInt32 CPackDeltaPublishSettings::MaxWindow;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackDeltaPublishSettings::CPackDeltaPublishSettings( void )
    : CORE::CIConfigurable()
    , enabled( false )
    , kind( "guppack" )
    , extensions()
    , window( DefaultWindow )
    , maxLinkPercentOfPack( DefaultMaxLinkPercentOfPack )
    , scratchPath()
{GUCEF_TRACE;

    extensions.insert( "guppack" );
}

/*-------------------------------------------------------------------------*/

CPackDeltaPublishSettings::CPackDeltaPublishSettings( const CPackDeltaPublishSettings& src )
    : CORE::CIConfigurable( src )
    , enabled( src.enabled )
    , kind( src.kind )
    , extensions( src.extensions )
    , window( src.window )
    , maxLinkPercentOfPack( src.maxLinkPercentOfPack )
    , scratchPath( src.scratchPath )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaPublishSettings::~CPackDeltaPublishSettings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackDeltaPublishSettings&
CPackDeltaPublishSettings::operator=( const CPackDeltaPublishSettings& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIConfigurable::operator=( src );
        enabled = src.enabled;
        kind = src.kind;
        extensions = src.extensions;
        window = src.window;
        maxLinkPercentOfPack = src.maxLinkPercentOfPack;
        scratchPath = src.scratchPath;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaPublishSettings::IsPackFile( const CORE::CString& path ) const
{GUCEF_TRACE;

    const Int32 slash = path.HasChar( '/', false );
    const CORE::CString name = slash < 0 ? path : path.CutChars( (UInt32) slash + 1, true );
    const Int32 dot = name.HasChar( '.', false );
    if ( dot <= 0 )
        return false;
    const CORE::CString extension = name.CutChars( (UInt32) dot + 1, true ).Lowercase();
    return extensions.find( extension ) != extensions.end();
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaPublishSettings::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( !enabled )
        return true;
    if ( !CReleaseDocumentRules::IsIdentifier( kind ) )
        problem = "the kind of the pack deltas \"" + kind + "\" is not an identifier";
    else
    if ( extensions.empty() )
        problem = "the pack deltas have no file extensions";
    else
    if ( window < 1 || window > MaxWindow )
        problem = "the window of the pack deltas is from 1 to " + CORE::ToString( MaxWindow );
    else
    if ( maxLinkPercentOfPack < 1 || maxLinkPercentOfPack > 100 )
        problem = "the largest link of the pack deltas is from 1 to 100 percent of the pack";
    else
    if ( scratchPath.IsNULLOrEmpty() )
        problem = "the pack deltas need a scratch directory";
    return problem.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaPublishSettings::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    config.SetAttribute( "enabled", enabled );
    config.SetAttribute( "kind", kind );
    CORE::CString::StringVector list;
    for ( CORE::CString::StringSet::const_iterator i = extensions.begin(); i != extensions.end(); ++i )
        list.push_back( (*i) );
    if ( !config.SetValuesOfChildByName( "extensions", list ) )
        return false;
    config.SetAttribute( "window", window );
    config.SetAttribute( "maxLinkPercentOfPack", maxLinkPercentOfPack );
    config.SetAttribute( "scratchPath", scratchPath );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackDeltaPublishSettings::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    enabled = config.GetAttributeValueOrChildValueByName( "enabled" ).AsBool( enabled, true );
    kind = config.GetAttributeValueOrChildValueByName( "kind" ).AsString( kind, true );
    CORE::CString::StringVector list;
    if ( config.GetStringListByName( "extensions", list, ',' ) )
    {
        extensions.clear();
        for ( size_t i=0; i<list.size(); ++i )
            extensions.insert( list[ i ].Lowercase() );
    }
    window = config.GetAttributeValueOrChildValueByName( "window" ).AsUInt32( window, true );
    maxLinkPercentOfPack = config.GetAttributeValueOrChildValueByName( "maxLinkPercentOfPack" ).AsUInt32( maxLinkPercentOfPack, true );
    scratchPath = config.GetAttributeValueOrChildValueByName( "scratchPath" ).AsString( scratchPath, true );
    CORE::CString problem;
    return IsValid( problem );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPackDeltaPublishSettings::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CPackDeltaPublishSettings";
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

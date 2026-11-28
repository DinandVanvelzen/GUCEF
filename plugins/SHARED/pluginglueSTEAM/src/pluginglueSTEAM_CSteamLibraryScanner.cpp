/*
 *  pluginglueSTEAM: Library that detects the Steam client, its libraries and the games installed through it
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

#ifndef GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#include "pluginglueSTEAM_CSystemSteamHostView.h"
#define GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSYSTEMSTEAMHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_CSTEAMKEYVALUES_H
#include "pluginglueSTEAM_CSteamKeyValues.h"
#define GUCEF_PLUGINGLUE_STEAM_CSTEAMKEYVALUES_H
#endif /* GUCEF_PLUGINGLUE_STEAM_CSTEAMKEYVALUES_H ? */

#ifndef GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#include "pluginglueSTEAM_TextUtils.h"
#define GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_STEAM_TEXTUTILS_H ? */

#include "pluginglueSTEAM_CSteamLibraryScanner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace AUTHPLUGIN {
namespace STEAM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CSteamLibraryScanner::MaxFileBytes;
const UInt32 CSteamLibraryScanner::MaxLibraries;
const UInt32 CSteamLibraryScanner::MaxManifestsPerLibrary;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSteamLibraryScanner::CSteamLibraryScanner( const ISteamHostView* view )
    : m_view( view )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_view )
        m_view = &CSystemSteamHostView::Instance();
}

/*-------------------------------------------------------------------------*/

CSteamLibraryScanner::~CSteamLibraryScanner()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSteamLibraryScanner::SetHostView( const ISteamHostView* view )
{GUCEF_TRACE;

    m_view = GUCEF_NULL != view ? view : &CSystemSteamHostView::Instance();
}

/*-------------------------------------------------------------------------*/

bool
CSteamLibraryScanner::FoldCase( void ) const
{GUCEF_TRACE;

    return STEAMHOST_WINDOWS == m_view->GetPlatform() || STEAMHOST_MACOS == m_view->GetPlatform();
}

/*-------------------------------------------------------------------------*/

bool
CSteamLibraryScanner::ParseLibraryFolders( const CORE::CString& text, CORE::CString::StringVector& folders )
{GUCEF_TRACE;

    folders.clear();
    CSteamKeyValues values;
    values.Parse( text );

    CSteamKeyValues::TIndex root = values.FindChild( CSteamKeyValues::RootIndex, "libraryfolders" );
    if ( CSteamKeyValues::NoIndex == root || !values.IsBlock( root ) )
        return false;

    CSteamKeyValues::TIndexVector children;
    values.GetChildren( root, children );
    for ( size_t i=0; i<children.size() && folders.size() < MaxLibraries; ++i )
    {
        const CSteamKeyValues::TIndex entry = children[ i ];

        // only the entries that are numbered are libraries: the old layout also keeps statistics in this block
        UInt64 number = 0;
        if ( !ParseDecimal( values.GetKey( entry ), number ) )
            continue;

        CORE::CString path;
        if ( values.IsBlock( entry ) )
            path = values.GetChildValue( entry, "path" );
        else
            path = values.GetValue( entry );
        if ( !path.IsNULLOrEmpty() )
            folders.push_back( path );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSteamLibraryScanner::GetLibraryFolders( const CORE::CString& clientFolder, CORE::CString::StringVector& libraries ) const
{GUCEF_TRACE;

    libraries.clear();
    if ( clientFolder.IsNULLOrEmpty() )
        return false;

    CORE::CString::StringVector candidates;
    candidates.push_back( clientFolder );

    CORE::CString::StringVector files;
    files.push_back( JoinPath( JoinPath( clientFolder, "steamapps" ), "libraryfolders.vdf" ) );
    files.push_back( JoinPath( JoinPath( clientFolder, "config" ), "libraryfolders.vdf" ) );
    CORE::CString content;
    for ( size_t f=0; f<files.size(); ++f )
    {
        CORE::CString::StringVector listed;
        if ( m_view->ReadTextFile( files[ f ], MaxFileBytes, content ) && ParseLibraryFolders( content, listed ) )
        {
            for ( size_t i=0; i<listed.size(); ++i )
                candidates.push_back( listed[ i ] );
        }
    }

    const bool foldCase = FoldCase();
    CORE::CString::StringVector seen;
    for ( size_t i=0; i<candidates.size() && libraries.size() < MaxLibraries; ++i )
    {
        const CORE::CString key = NormalizeFolder( candidates[ i ], foldCase );
        bool duplicate = false;
        for ( size_t s=0; s<seen.size(); ++s )
        {
            if ( seen[ s ] == key )
            {
                duplicate = true;
                break;
            }
        }
        if ( duplicate || !m_view->DirectoryExists( JoinPath( candidates[ i ], "steamapps" ) ) )
            continue;
        seen.push_back( key );
        libraries.push_back( candidates[ i ] );
    }
    return !libraries.empty();
}

/*-------------------------------------------------------------------------*/

bool
CSteamLibraryScanner::ReadManifest( const CORE::CString& library, const CORE::CString& fileName, CSteamAppManifest& manifest ) const
{GUCEF_TRACE;

    CORE::CString content;
    if ( !m_view->ReadTextFile( JoinPath( JoinPath( library, "steamapps" ), fileName ), CSteamAppManifest::MaxFileBytes, content ) )
        return false;
    manifest.Clear();
    manifest.libraryFolder = library;
    return manifest.Parse( content );
}

/*-------------------------------------------------------------------------*/

bool
CSteamLibraryScanner::FindApp( const CORE::CString& clientFolder, UInt32 appId, CSteamAppManifest& manifest ) const
{GUCEF_TRACE;

    manifest.Clear();
    if ( 0 == appId )
        return false;

    CORE::CString::StringVector libraries;
    GetLibraryFolders( clientFolder, libraries );
    const CORE::CString fileName = CSteamAppManifest::MakeFileName( appId );
    for ( size_t i=0; i<libraries.size(); ++i )
    {
        if ( ReadManifest( libraries[ i ], fileName, manifest ) && manifest.appId == appId )
            return true;
    }
    manifest.Clear();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSteamLibraryScanner::GetInstalledApps( const CORE::CString& clientFolder, TSteamAppManifestVector& manifests ) const
{GUCEF_TRACE;

    manifests.clear();
    CORE::CString::StringVector libraries;
    GetLibraryFolders( clientFolder, libraries );
    for ( size_t i=0; i<libraries.size(); ++i )
    {
        CORE::CString::StringVector names;
        if ( !m_view->ListDirectory( JoinPath( libraries[ i ], "steamapps" ), names ) )
            continue;
        UInt32 read = 0;
        for ( size_t n=0; n<names.size() && read < MaxManifestsPerLibrary; ++n )
        {
            UInt32 appId = 0;
            if ( !CSteamAppManifest::ParseFileName( names[ n ], appId ) )
                continue;
            ++read;
            CSteamAppManifest manifest;
            // a manifest that has another id than its file name is not read
            if ( ReadManifest( libraries[ i ], names[ n ], manifest ) && manifest.appId == appId )
                manifests.push_back( manifest );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CSteamLibraryScanner::FindAppByInstallPath( const CORE::CString& clientFolder, const CORE::CString& installPath, CSteamAppManifest& manifest ) const
{GUCEF_TRACE;

    manifest.Clear();
    if ( installPath.IsNULLOrEmpty() )
        return false;

    const bool foldCase = FoldCase();
    const CORE::CString wanted = NormalizeFolder( installPath, foldCase );

    TSteamAppManifestVector manifests;
    GetInstalledApps( clientFolder, manifests );
    for ( size_t i=0; i<manifests.size(); ++i )
    {
        const CORE::CString appPath = NormalizeFolder( manifests[ i ].GetInstallPath(), foldCase );
        if ( appPath.IsNULLOrEmpty() )
            continue;
        // the path itself, or a folder below it
        const char* wantedChars = wanted.C_String();
        const size_t appBytes = strlen( appPath.C_String() );
        if ( strlen( wantedChars ) >= appBytes && 0 == strncmp( wantedChars, appPath.C_String(), appBytes ) &&
             ( '\0' == wantedChars[ appBytes ] || '/' == wantedChars[ appBytes ] ) )
        {
            manifest = manifests[ i ];
            return true;
        }
    }
    return false;
}


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace STEAM */
}; /* namespace AUTHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

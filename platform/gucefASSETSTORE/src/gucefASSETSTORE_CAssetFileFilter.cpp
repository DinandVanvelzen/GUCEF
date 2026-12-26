/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefASSETSTORE_CAssetFileFilter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

const UInt32 CAssetFileFilter::MaxPatterns = 16;
const UInt32 CAssetFileFilter::MaxPatternBytes = 128;
const UInt32 CAssetFileFilter::MaxValues = 100;
const UInt32 CAssetFileFilter::MaxValueBytes = 128;
const UInt32 CAssetFileFilter::MaxDirectoryBytes = 1024;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
CheckValues( const CORE::CString::StringSet& values, UInt32 maxCount, UInt32 maxBytes, const char* what, CORE::CString& message )
{GUCEF_TRACE;

    if ( values.size() > maxCount )
    {
        message = CORE::CString( "too many " ) + what + ": at most " + CORE::ToString( maxCount );
        return false;
    }
    for ( CORE::CString::StringSet::const_iterator i=values.begin(); i!=values.end(); ++i )
    {
        if ( (*i).ByteSize() > maxBytes + 1 )
        {
            message = CORE::CString( "one of the " ) + what + " is too long: at most " + CORE::ToString( maxBytes ) + " bytes";
            return false;
        }
    }
    return true;
}

CORE::CString
TrimDirectory( const CORE::CString& directory )
{GUCEF_TRACE;

    CORE::CString result = directory.ReplaceChar( '\\', '/' );
    while ( !result.IsNULLOrEmpty() && '/' == result.C_String()[ 0 ] )
        result = result.CutChars( 1, true );
    while ( !result.IsNULLOrEmpty() && '/' == result.C_String()[ result.ByteSize()-2 ] )
        result = result.CutChars( 1, false );
    return result;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetFileFilter::CAssetFileFilter( void )
    : packIds()
    , limitToPacks( false )
    , assetIds()
    , limitToAssets( false )
    , directory()
    , namePatterns()
    , patternsOnPath( false )
    , extensions()
    , minSizeBytes( -1 )
    , maxSizeBytes( -1 )
    , roles()
    , digests()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetFileFilter::~CAssetFileFilter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetFileFilter::Validate( CORE::CString& message ) const
{GUCEF_TRACE;

    if ( !CheckValues( namePatterns, MaxPatterns, MaxPatternBytes, "file name patterns", message ) ||
         !CheckValues( extensions, MaxValues, MaxValueBytes, "file extensions", message ) ||
         !CheckValues( roles, MaxValues, MaxValueBytes, "file roles", message ) ||
         !CheckValues( digests, MaxValues, MaxValueBytes, "file digests", message ) )
        return false;
    if ( directory.ByteSize() > MaxDirectoryBytes + 1 )
    {
        message = "the directory is too long: at most " + CORE::ToString( MaxDirectoryBytes ) + " bytes";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetFileFilter::MatchesNothing( void ) const
{GUCEF_TRACE;

    return ( limitToPacks && packIds.empty() ) || ( limitToAssets && assetIds.empty() ) ||
           ( minSizeBytes >= 0 && maxSizeBytes >= 0 && minSizeBytes > maxSizeBytes );
}

/*-------------------------------------------------------------------------*/

void
CAssetFileFilter::AddPredicates( CORE::CDataTableQuery& query ) const
{GUCEF_TRACE;

    if ( minSizeBytes >= 0 || maxSizeBytes >= 0 )
        query.WhereRange( "size_bytes", minSizeBytes >= 0 ? CORE::CVariant( minSizeBytes ) : CORE::CVariant::Empty, true,
                          maxSizeBytes >= 0 ? CORE::CVariant( maxSizeBytes ) : CORE::CVariant::Empty, true );
    if ( !roles.empty() )
    {
        CORE::CVariant::VariantVector values;
        for ( CORE::CString::StringSet::const_iterator i=roles.begin(); i!=roles.end(); ++i )
            values.push_back( CORE::CVariant( (*i) ) );
        query.WhereIn( "role", values );
    }
    if ( !digests.empty() )
    {
        CORE::CVariant::VariantVector values;
        for ( CORE::CString::StringSet::const_iterator i=digests.begin(); i!=digests.end(); ++i )
            values.push_back( CORE::CVariant( (*i).Lowercase() ) );
        query.WhereIn( "digest", values );
    }
    const CORE::CString below = TrimDirectory( directory );
    if ( !below.IsNULLOrEmpty() )
    {
        // every text that starts with the directory and a separator: from "dir/" up to the character after '/'
        query.WhereRange( "path", CORE::CVariant( below + "/" ), true, CORE::CVariant( below + "0" ), false );
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetFileFilter::MatchesPath( const CORE::CString& path ) const
{GUCEF_TRACE;

    const CORE::CString below = directory.IsNULLOrEmpty() ? directory : TrimDirectory( directory );
    if ( !below.IsNULLOrEmpty() && 0 != path.HasSubstr( below + "/", true ) )
        return false;
    if ( namePatterns.empty() && extensions.empty() )
        return true;
    CORE::CString name;
    GetFileName( path, name );
    if ( !namePatterns.empty() && !VFS::CVFS::FilterValidation( patternsOnPath ? path : name, namePatterns ) )
        return false;
    if ( extensions.empty() )
        return true;
    const Int32 dot = name.HasChar( '.', false );
    if ( dot < 0 )
        return false;
    const CORE::CString extension = name.CutChars( (UInt32) dot + 1, true ).Lowercase();
    for ( CORE::CString::StringSet::const_iterator i=extensions.begin(); i!=extensions.end(); ++i )
    {
        const CORE::CString wanted = (*i).Lowercase();
        if ( wanted == extension || wanted == "." + extension )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CAssetFileFilter::GetFileName( const CORE::CString& path, CORE::CString& name )
{GUCEF_TRACE;

    const char* text = path.C_String();
    const UInt32 length = path.IsNULLOrEmpty() ? 0 : path.ByteSize()-1;
    UInt32 start = length;
    while ( start > 0 && '/' != text[ start-1 ] && '\\' != text[ start-1 ] )
        --start;
    if ( start == length )
        name.Clear();
    else
        name.Set( text + start, length - start + 1 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

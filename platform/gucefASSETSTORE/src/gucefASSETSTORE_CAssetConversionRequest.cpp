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

#ifndef GUCEF_CORE_CGLOBPATTERN_H
#include "gucefCORE_CGlobPattern.h"
#define GUCEF_CORE_CGLOBPATTERN_H
#endif /* GUCEF_CORE_CGLOBPATTERN_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#include "gucefASSETSTORE_CAssetTargetTable.h"
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */

#include "gucefASSETSTORE_CAssetConversionRequest.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetConversionRequest::CAssetConversionRequest( void )
    : pack()
    , sourceVfsPath()
    , sourcePrefix()
    , convertedVfsFolder()
    , convertedPathPrefix()
    , cookedVfsFolder()
    , cookedPathPrefix()
    , cookedResourcePath()
    , targetEntries()
    , observer( GUCEF_NULL )
    , reconvert( false )
    , assetGlobs()
    , cookOnly( false )
    , noCook( false )
    , cookTargets()
    , keepPartialResult( false )
    , reportVfsPath()
    , maxThreads( 0 )
    , threadPoolName()
    , bypassLicence( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetConversionRequest::~CAssetConversionRequest()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetConversionRequest::GetTargetEntries( TAssetConversionTargetEntryVector& entries ) const
{GUCEF_TRACE;

    entries = targetEntries;
    if ( entries.empty() && !cookedVfsFolder.IsNULLOrEmpty() )
        entries.push_back( CAssetConversionTargetEntry( CAssetTargetTable::DefaultTargetId, cookedVfsFolder, cookedPathPrefix, cookedResourcePath ) );
}

/*-------------------------------------------------------------------------*/

bool
CAssetConversionRequest::FindTargetEntry( const CORE::CString& targetId, CAssetConversionTargetEntry& entry ) const
{GUCEF_TRACE;

    TAssetConversionTargetEntryVector entries;
    GetTargetEntries( entries );
    for ( size_t e=0; e<entries.size(); ++e )
    {
        if ( entries[ e ].targetId == targetId )
        {
            entry = entries[ e ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetConversionRequest::GetSourceRelativePath( const CAssetRecord& asset ) const
{GUCEF_TRACE;

    CORE::CString relative = asset.m_originalPath.ReplaceChar( '\\', '/' );
    if ( !sourcePrefix.IsNULLOrEmpty() )
    {
        if ( 0 != relative.HasSubstr( sourcePrefix, true ) )
            return CORE::CString::Empty;
        relative = relative.CutChars( sourcePrefix.Length(), true );
    }
    return relative;
}

/*-------------------------------------------------------------------------*/

bool
CAssetConversionRequest::IsInScope( const CORE::CString& sourceRelativePath ) const
{GUCEF_TRACE;

    return IsInScope( assetGlobs, sourceRelativePath );
}

/*-------------------------------------------------------------------------*/

bool
CAssetConversionRequest::IsInScope( const CORE::CString::StringVector& globs, const CORE::CString& sourceRelativePath )
{GUCEF_TRACE;

    if ( globs.empty() )
        return true;
    const CORE::CString path = sourceRelativePath.ReplaceChar( '\\', '/' );
    for ( size_t i=0; i<globs.size(); ++i )
    {
        const CORE::CString glob = globs[ i ].ReplaceChar( '\\', '/' );
        if ( glob.Equals( path, false ) || CORE::CGlobPattern::IsMatch( glob, path, false ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

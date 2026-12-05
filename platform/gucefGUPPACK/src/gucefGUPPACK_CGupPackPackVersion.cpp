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

#ifndef GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#include "gucefGUPPACK_CGupPackPackRootSource.h"
#define GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_CGUPPACKPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKINDEX_H
#include "gucefGUPPACK_CGupPackIndex.h"
#define GUCEF_GUPPACK_CGUPPACKINDEX_H
#endif /* GUCEF_GUPPACK_CGUPPACKINDEX_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#include "gucefGUPPACK_CGupPackRootVersion.h"
#define GUCEF_GUPPACK_CGUPPACKROOTVERSION_H
#endif /* GUCEF_GUPPACK_CGUPPACKROOTVERSION_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#include "gucefGUPPACK_CGupPackContentDigester.h"
#define GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H
#endif /* GUCEF_GUPPACK_CGUPPACKCONTENTDIGESTER_H ? */

#include "gucefGUPPACK_CGupPackPackVersion.h"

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

bool
CGupPackPackVersion::Resolve( const TGupPackReaderPtr& reader   ,
                              const CORE::CString& description  ,
                              bool useWorkers                   ,
                              CGupPackVersionId& id             ,
                              CORE::CString& error              )
{GUCEF_TRACE;

    if ( reader.IsNULL() )
    {
        error = "There is no pack";
        return false;
    }

    // a signed pack is identified by its signed root, whether or not its names can be listed
    UInt8 rootDigest[ 32 ];
    const CGupPackIndex& index = reader->GetIndex();
    if ( index.GetRootDigest( rootDigest ) )
    {
        id.SetPackId( index.GetHeader().packId );
        id.SetTitleId( index.GetHeader().titleId );
        id.SetGeneration( index.GetHeader().generation );
        id.SetKind( GUPPACK_VERSION_SIGNED_ROOT );
        id.SetDigest( rootDigest );
        return true;
    }

    CGupPackPackRootSource root( reader, description );
    IGupPackRootSource::TEntryVector entries;
    CGupPackContentDigester digester( root, useWorkers );
    CGupPackVersionId fallback;
    if ( !root.Enumerate( entries ) )
    {
        error = "The entries of the pack cannot be listed: " + root.GetErrorMessage();
        return false;
    }
    return CGupPackRootVersion::Resolve( root, entries, digester, fallback, id, error );
}

/*-------------------------------------------------------------------------*/

bool
CGupPackPackVersion::ResolveCatalog( const TGupPackReaderPtr& reader   ,
                                     const CORE::CString& description  ,
                                     bool useWorkers                   ,
                                     CGupPackVersionId& id             ,
                                     CORE::CString& error              )
{GUCEF_TRACE;

    if ( reader.IsNULL() )
    {
        error = "There is no pack";
        return false;
    }
    CGupPackPackRootSource root( reader, description );
    IGupPackRootSource::TEntryVector entries;
    CGupPackContentDigester digester( root, useWorkers );
    if ( !root.Enumerate( entries ) )
    {
        error = "The entries of the pack cannot be listed: " + root.GetErrorMessage();
        return false;
    }
    GUCEF::vector< CORE::CString > files;
    for ( size_t i = 0; i < entries.size(); ++i )
        if ( !entries[ i ].GetDirectory() )
            files.push_back( entries[ i ].GetPath() );
    if ( !digester.Compute( files ) )
    {
        error = digester.GetErrorMessage();
        return false;
    }
    UInt8 digest[ 32 ];
    if ( !CGupPackRootVersion::ComputeCatalogDigest( entries, digester, digest, error ) )
        return false;
    id.SetPackId( reader->GetIndex().GetHeader().packId );
    id.SetTitleId( reader->GetIndex().GetHeader().titleId );
    id.SetGeneration( reader->GetIndex().GetHeader().generation );
    id.SetKind( GUPPACK_VERSION_CONTENT_CATALOG );
    id.SetDigest( digest );
    return true;
}

/*-------------------------------------------------------------------------*/

CGupPackDeltaReader::EBaseCheck
CGupPackPackVersion::Match( const CGupPackDeltaReader& delta ,
                            const TGupPackReaderPtr& reader  ,
                            const CORE::CString& description ,
                            bool useWorkers                  ,
                            CGupPackVersionId& identity      ,
                            CORE::CString& reason            )
{GUCEF_TRACE;

    if ( !Resolve( reader, description, useWorkers, identity, reason ) )
        return CGupPackDeltaReader::BASE_UNKNOWN;
    CGupPackDeltaReader::EBaseCheck check = delta.CheckBase( identity );
    if ( check == CGupPackDeltaReader::BASE_OK )
        return check;
    delta.CheckBase( identity, reason );

    // a delta that names its base by the content catalog applies to a pack that is signed when its content is that one
    if ( delta.GetBaseVersion().GetKind() == GUPPACK_VERSION_CONTENT_CATALOG && identity.GetKind() == GUPPACK_VERSION_SIGNED_ROOT )
    {
        CGupPackVersionId catalog;
        CORE::CString error;
        if ( ResolveCatalog( reader, description, useWorkers, catalog, error ) )
        {
            CORE::CString catalogReason;
            const CGupPackDeltaReader::EBaseCheck catalogCheck = delta.CheckBase( catalog );
            if ( catalogCheck == CGupPackDeltaReader::BASE_OK )
            {
                identity = catalog;
                reason.Clear();
                return catalogCheck;
            }
            delta.CheckBase( catalog, catalogReason );
            identity = catalog;
            reason = catalogReason;
            return catalogCheck;
        }
    }
    return check;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

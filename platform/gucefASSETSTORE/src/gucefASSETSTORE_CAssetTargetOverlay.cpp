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

#include <string.h>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETCONVERSIONREQUEST_H
#include "gucefASSETSTORE_CAssetConversionRequest.h"
#define GUCEF_ASSETSTORE_CASSETCONVERSIONREQUEST_H
#endif /* GUCEF_ASSETSTORE_CASSETCONVERSIONREQUEST_H ? */

#include "gucefASSETSTORE_CAssetTargetOverlay.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetTargetOverlay::ProblemTargetBaseChanged = "TARGET_BASE_CHANGED";
const CORE::CString CAssetTargetOverlay::ProblemScriptNameMismatch = "SCRIPT_NAME_MISMATCH";
const CORE::CString CAssetTargetOverlay::ReasonBaseChanged = "base-changed";
const CORE::CString CAssetTargetOverlay::ReasonBaseMissing = "base-missing";
const CORE::CString CAssetTargetOverlay::ReasonNoBaseDigest = "no-base-digest";
const CORE::CString CAssetTargetOverlay::ReasonCookWritesFile = "cook-writes-file";
const CORE::CString CAssetTargetOverlay::ReasonCookerMismatch = "cooker-mismatch";
const CORE::CString CAssetTargetOverlay::ReasonScriptNameMismatch = "script-name-mismatch";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsBlank( char c )
{
    return ' ' == c || '\t' == c || '\r' == c;
}

/** The SHA-256 of a file; empty when it cannot be read */
CORE::CString
DigestOf( const CORE::CString& vfsPath )
{
    CORE::CString digest;
    if ( !CAssetDigest::ComputeVfsFileDigest( vfsPath, CAssetDigest::Sha256, digest ) )
        digest.Clear();
    return digest;
}

void
AddWithheld( CORE::CDataNode& withheld, const CAssetRevision& revision, const CAssetRevisionEntry& entry, const CORE::CString& reason,
             Int64 cookCookerVersion, const CORE::CString& cookedDigest )
{
    CORE::CDataNode* node = withheld.AddChild( "entry", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == node )
        return;
    node->SetAttribute( "assetId", revision.assetId );
    node->SetAttribute( "assetPath", revision.assetPath );
    node->SetAttribute( "revision", revision.revision );
    node->SetAttribute( "entry", entry.GetEntryKey() );
    node->SetAttribute( "kind", entry.kind );
    node->SetAttribute( "reason", reason );
    node->SetAttribute( "cookerVersion", entry.cookerVersion );
    node->SetAttribute( "cookCookerVersion", cookCookerVersion );
    node->SetAttribute( "baseDigest", entry.baseDigest );
    node->SetAttribute( "cookedDigest", cookedDigest );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetTargetOverlay::CAssetTargetOverlay( const CAssetRevisionMaterializer& revisions )
    : m_revisions( revisions )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CAssetTargetOverlay::ReadScriptNames( const CORE::CString& text, CORE::CString::StringSet& names )
{GUCEF_TRACE;

    names.clear();
    const char* chars = text.C_String();
    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    UInt32 i = 0;
    while ( i < bytes )
    {
        // one line: blanks, "material", blanks, the name up to a blank, '{' or ':'
        UInt32 end = i;
        while ( end < bytes && '\n' != chars[ end ] )
            ++end;
        UInt32 p = i;
        while ( p < end && IsBlank( chars[ p ] ) )
            ++p;
        const UInt32 keywordBytes = 8;
        if ( p + keywordBytes < end && 0 == memcmp( chars + p, "material", keywordBytes ) && IsBlank( chars[ p + keywordBytes ] ) )
        {
            p += keywordBytes;
            while ( p < end && IsBlank( chars[ p ] ) )
                ++p;
            UInt32 nameStart = p;
            UInt32 nameEnd = p;
            if ( p < end && '"' == chars[ p ] )
            {
                nameStart = ++p;
                while ( p < end && '"' != chars[ p ] )
                    ++p;
                nameEnd = p;
            }
            else
            {
                while ( p < end && !IsBlank( chars[ p ] ) && '{' != chars[ p ] && ':' != chars[ p ] )
                    ++p;
                nameEnd = p;
            }
            if ( nameEnd > nameStart )
                names.insert( CORE::CString( chars + nameStart, nameEnd - nameStart ) );
        }
        i = end + 1;
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetTargetOverlay::HaveSameScriptNames( const CORE::CString& baseText, const CORE::CString& entryText, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    CORE::CString::StringSet baseNames;
    CORE::CString::StringSet entryNames;
    ReadScriptNames( baseText, baseNames );
    ReadScriptNames( entryText, entryNames );
    if ( baseNames == entryNames )
        return true;
    CORE::CString missing;
    for ( CORE::CString::StringSet::const_iterator n=baseNames.begin(); n!=baseNames.end(); ++n )
        if ( entryNames.end() == entryNames.find( (*n) ) )
            missing += ( missing.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( ", " ) ) + (*n);
    CORE::CString extra;
    for ( CORE::CString::StringSet::const_iterator n=entryNames.begin(); n!=entryNames.end(); ++n )
        if ( baseNames.end() == baseNames.find( (*n) ) )
            extra += ( extra.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( ", " ) ) + (*n);
    problem = "the material scripts of the entry are not those of its base: missing [" + missing + "], added [" + extra + "]";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAssetTargetOverlay::IsScript( const CAssetRevisionEntry& entry ) const
{GUCEF_TRACE;

    return entry.relativePath.EndsWith( ".material" );
}

/*-------------------------------------------------------------------------*/

bool
CAssetTargetOverlay::ReadText( const CORE::CString& vfsPath, CORE::CString& text ) const
{GUCEF_TRACE;

    text.Clear();
    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) )
        return false;
    if ( bytes.GetDataSize() > 0 )
        text = CORE::CString( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetTargetOverlay::Apply( const CORE::CString& targetId                  ,
                            const CORE::CString& cookedFolder              ,
                            const CORE::CString::StringVector& assetGlobs  ,
                            Int64 cookCookerVersion                        ,
                            CORE::CDataNode& report                        ,
                            CORE::CString::StringSet& needsReview          ,
                            CORE::CString::StringSet& reviewed             ,
                            CORE::CString& problem                         ) const
{GUCEF_TRACE;

    problem.Clear();
    report.Clear();
    report.SetName( "overlay" );
    report.SetNodeType( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode withheldEntries( "withheldEntries", GUCEF_DATATYPE_ARRAY );
    UInt32 applied = 0;
    UInt32 withheld = 0;
    UInt32 removed = 0;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CAssetTarget* target = m_revisions.GetTargets().Find( targetId );
    const TRevisionVector& all = m_revisions.GetAllRevisions();

    CORE::CString::StringMap assets;
    m_revisions.GetAssets( assets );
    for ( CORE::CString::StringMap::const_iterator a=assets.begin(); a!=assets.end(); ++a )
    {
        const CORE::CString& assetId = (*a).first;
        const CORE::CString& assetPath = (*a).second;
        if ( !CAssetConversionRequest::IsInScope( assetGlobs, assetPath ) )
            continue;
        bool assetWithheld = false;
        CORE::CString::StringSet wanted;
        const CAssetRevision* current = m_revisions.FindCurrent( assetId );
        if ( GUCEF_NULL != current )
        {
            for ( size_t e=0; e<current->entries.size(); ++e )
            {
                const CAssetRevisionEntry& entry = current->entries[ e ];
                if ( !entry.IsTargetEntry() || entry.targetId != targetId || entry.removes )
                    continue;
                CORE::CString tierPath;
                const TAssetStoreStatus resolved = m_revisions.GetTierPath( assetPath, entry, tierPath, problem );
                if ( ASSETSTORE_STATUS_OK != resolved )
                    return resolved;
                wanted.insert( tierPath );
                const CORE::CString path = CPackStorageLayout::Join( cookedFolder, tierPath );
                const bool exists = vfs.FileExists( path );
                const CORE::CString cookedDigest = exists ? DigestOf( path ) : CORE::CString::Empty;
                const CAssetAdjustmentKind* kind = m_revisions.GetKinds().Find( entry.kind );

                CORE::CString reason;
                if ( GUCEF_NULL == target || GUCEF_NULL == kind || entry.cookerId != target->cookerId )
                    reason = ReasonCookerMismatch;
                else
                if ( exists && CAssetDigest::AreEqual( cookedDigest, entry.sha256 ) )
                {
                    // the file has the content of the entry already
                    ++applied;
                    continue;
                }
                else
                if ( entry.baseDigest.IsNULLOrEmpty() )
                {
                    if ( !kind->addsFiles )
                        reason = ReasonNoBaseDigest;
                    else
                    if ( exists )
                        reason = ReasonCookWritesFile;
                }
                else
                if ( !exists )
                    reason = ReasonBaseMissing;
                else
                if ( !CAssetDigest::AreEqual( cookedDigest, entry.baseDigest ) )
                    reason = ReasonBaseChanged;
                else
                if ( IsScript( entry ) )
                {
                    CORE::CString baseText;
                    CORE::CString entryText;
                    CORE::CString difference;
                    if ( !ReadText( path, baseText ) || !ReadText( m_revisions.GetStore().GetObjectPath( entry.sha256 ), entryText ) ||
                         !HaveSameScriptNames( baseText, entryText, difference ) )
                        reason = ReasonScriptNameMismatch;
                }

                if ( !reason.IsNULLOrEmpty() )
                {
                    AddWithheld( withheldEntries, *current, entry, reason, cookCookerVersion, cookedDigest );
                    ++withheld;
                    assetWithheld = true;
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetTargetOverlay: The entry " << entry.GetEntryKey() << " of revision " << current->revision << " of " <<
                                       assetPath << " is withheld (" << reason << "), the cooker version of the entry is " << entry.cookerVersion << ", of the cook " << cookCookerVersion );
                    continue;
                }
                const TAssetStoreStatus status = m_revisions.PlaceObject( entry.sha256, entry.sizeBytes, path, problem );
                if ( ASSETSTORE_STATUS_OK != status )
                    return status;
                ++applied;
            }
        }

        // a file an earlier revision added and the current one does not have goes while it has the content of that entry
        for ( size_t r=0; r<all.size(); ++r )
        {
            if ( all[ r ].assetId != assetId || ( GUCEF_NULL != current && all[ r ].revision == current->revision ) )
                continue;
            for ( size_t e=0; e<all[ r ].entries.size(); ++e )
            {
                const CAssetRevisionEntry& entry = all[ r ].entries[ e ];
                if ( !entry.IsTargetEntry() || entry.targetId != targetId || entry.removes || !entry.baseDigest.IsNULLOrEmpty() )
                    continue;
                CORE::CString tierPath;
                if ( ASSETSTORE_STATUS_OK != m_revisions.GetTierPath( assetPath, entry, tierPath, problem ) || wanted.end() != wanted.find( tierPath ) )
                    continue;
                const CORE::CString path = CPackStorageLayout::Join( cookedFolder, tierPath );
                if ( vfs.FileExists( path ) && CAssetDigest::AreEqual( DigestOf( path ), entry.sha256 ) && vfs.DeleteFile( path, false ) )
                    ++removed;
            }
        }
        problem.Clear();

        if ( assetWithheld )
            needsReview.insert( assetId );
        else
            reviewed.insert( assetId );
    }

    report.SetAttribute( "target", targetId );
    report.SetAttribute( "applied", applied );
    report.SetAttribute( "withheld", withheld );
    report.SetAttribute( "removed", removed );
    report.SetAttribute( "cookerVersion", cookCookerVersion );
    if ( withheld > 0 )
        report.AddChild( withheldEntries );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetTargetOverlay::CheckBases( const TRevisionVector& revisions           ,
                                 const CORE::CString& targetId              ,
                                 const CORE::CString& cookedFolder          ,
                                 CORE::CString& problemCode                 ,
                                 CORE::CString& problem                     ) const
{GUCEF_TRACE;

    problemCode.Clear();
    problem.Clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( size_t r=0; r<revisions.size(); ++r )
    {
        const CAssetRevision& revision = revisions[ r ];
        for ( size_t e=0; e<revision.entries.size(); ++e )
        {
            const CAssetRevisionEntry& entry = revision.entries[ e ];
            if ( !entry.IsTargetEntry() || entry.targetId != targetId || entry.removes )
                continue;
            CORE::CString tierPath;
            const TAssetStoreStatus resolved = m_revisions.GetTierPath( revision.assetPath, entry, tierPath, problem );
            if ( ASSETSTORE_STATUS_OK != resolved )
                return resolved;
            const CORE::CString path = CPackStorageLayout::Join( cookedFolder, tierPath );
            const bool exists = vfs.FileExists( path );
            if ( entry.baseDigest.IsNULLOrEmpty() )
            {
                const CAssetAdjustmentKind* kind = m_revisions.GetKinds().Find( entry.kind );
                if ( GUCEF_NULL != kind && kind->addsFiles && !exists )
                    continue;
                problemCode = ProblemTargetBaseChanged;
                problem = "the entry " + entry.GetEntryKey() + " of " + revision.assetPath + " adds a file the cook writes, or has no base digest";
                return ASSETSTORE_STATUS_FAILED;
            }
            if ( !exists || !CAssetDigest::AreEqual( DigestOf( path ), entry.baseDigest ) )
            {
                problemCode = ProblemTargetBaseChanged;
                problem = "the cooked file of the entry " + entry.GetEntryKey() + " of " + revision.assetPath + " is not the base the entry was made for";
                return ASSETSTORE_STATUS_FAILED;
            }
            if ( !IsScript( entry ) )
                continue;
            CORE::CString baseText;
            CORE::CString entryText;
            const CORE::CString objectPath = m_revisions.GetStore().GetObjectPath( entry.sha256 );
            if ( !ReadText( path, baseText ) || !ReadText( objectPath, entryText ) || !HaveSameScriptNames( baseText, entryText, problem ) )
            {
                problemCode = ProblemScriptNameMismatch;
                if ( problem.IsNULLOrEmpty() )
                    problem = "the material script of the entry " + entry.GetEntryKey() + " or its base cannot be read";
                return ASSETSTORE_STATUS_INVALID_ARGUMENT;
            }
        }
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

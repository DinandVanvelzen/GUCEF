/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestPatcherUtils.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherTest {

using namespace GUCEF;
using namespace GUCEF::PATCHER;

const char* BinaryCodec = "dnc";
const char* JsonCodec = "json";

/*-------------------------------------------------------------------------*/

bool
LoadTestPlugin( const CORE::CString& pluginName )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName;
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName;
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    #endif

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( firstPluginPath, "test", true ) )
        return true;
    return pluginControl.AddPluginFromDir( secondPluginPath, "test", true );
}

/*-------------------------------------------------------------------------*/

bool
IsCodecAvailable( const char* codecName )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
IsSignatureCodecAvailable( void )
{GUCEF_TRACE;

    return DRN::CDRNCrypto::IsSignatureAvailable();
}

/*-------------------------------------------------------------------------*/

CORE::CString
Sha256Hex( const void* data, UInt32 size )
{GUCEF_TRACE;

    UInt8 digest[ DRN::CDRNCrypto::HashSize ];
    DRN::CDRNCrypto::Sha256( data, size, digest );
    return CORE::ConvertBytesToLowerHexString( digest, DRN::CDRNCrypto::HashSize );
}

/*-------------------------------------------------------------------------*/

CORE::CString
Sha256Hex( const CORE::CString& text )
{GUCEF_TRACE;

    return Sha256Hex( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
}

/*-------------------------------------------------------------------------*/

CReleaseFileEntry
MakeEntry( const CORE::CString& path, const CORE::CString& content, bool executable )
{GUCEF_TRACE;

    CReleaseFileEntry entry;
    entry.path = path;
    entry.size = content.ByteSize() > 0 ? content.ByteSize() - 1 : 0;
    entry.sha256 = Sha256Hex( content );
    entry.merkleRoot = Sha256Hex( "merkle:" + content );
    entry.blob = entry.sha256;
    entry.encoding = CReleaseFileEntry::EncodingIdentity;
    entry.storedSize = entry.size;
    entry.executable = executable;
    return entry;
}

/*-------------------------------------------------------------------------*/

CReleaseManifest
MakeManifest( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence )
{GUCEF_TRACE;

    CReleaseManifest manifest;
    manifest.product = product;
    manifest.channel = channel;
    manifest.sequence = sequence;
    manifest.version = "1.0." + CORE::ToString( sequence );
    manifest.createdUtc = 1764000000000ULL + sequence;
    manifest.expiresUtc = 0;
    return manifest;
}

/*-------------------------------------------------------------------------*/

CReleaseComponent&
AddComponent( CReleaseManifest& manifest, const CORE::CString& name, const CORE::CString& ownership, bool optional )
{GUCEF_TRACE;

    CReleaseComponent component;
    component.name = name;
    component.ownership = ownership;
    component.optional = optional;
    manifest.components.push_back( component );
    return manifest.components.back();
}

/*-------------------------------------------------------------------------*/

bool
ToBytes( const CORE::CIDataNodeSerializable& serializable, const char* codecName, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
        return false;
    CORE::CDataNode root;
    CORE::CDataNodeSerializableSettings settings;
    if ( !serializable.Serialize( root, settings ) )
        return false;
    bytes.Clear( true );
    CORE::CDynamicBufferAccess access( bytes );
    return codec->StoreDataTree( &root, &access );
}

/*-------------------------------------------------------------------------*/

bool
FromBytes( const void* bytes, UInt32 size, const char* codecName, CORE::CIDataNodeSerializable& serializable )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) || codec.IsNULL() )
        return false;
    CORE::CDynamicBuffer buffer;
    if ( size > 0 )
        buffer.Append( bytes, size );
    CORE::CDynamicBufferAccess access( buffer );
    CORE::CDataNode root;
    if ( !codec->BuildDataTree( &root, &access ) )
        return false;
    CORE::CDataNodeSerializableSettings settings;
    return serializable.Deserialize( root, settings );
}

/*-------------------------------------------------------------------------*/

CInstallState::SFileRecord
MakeRecord( const CORE::CString& path, const CORE::CString& digest, const CORE::CString& component, bool executable, UInt64 size, UInt64 modifiedUtc )
{GUCEF_TRACE;

    CInstallState::SFileRecord record;
    record.path = path;
    record.size = size;
    record.modifiedUtc = modifiedUtc;
    record.sha256 = digest;
    record.verifiedAtUtc = 1764000000000ULL;
    record.component = component;
    record.executable = executable;
    return record;
}

/*-------------------------------------------------------------------------*/

CReleasePlanner::TScanResultVector
ScanDisk( const TDisk& disk )
{GUCEF_TRACE;

    CReleasePlanner::TScanResultVector scans;
    TDisk::const_iterator i = disk.begin();
    while ( i != disk.end() )
    {
        scans.push_back( CReleasePlanner::SScanResult( (*i).first, true, 1, (*i).second ) );
        ++i;
    }
    return scans;
}

/*-------------------------------------------------------------------------*/

/** Whether a file is where a directory of the path is, or below the path */
static bool
IsBlocked( const TDisk& disk, const CORE::CString& path, CORE::CString& blocker )
{GUCEF_TRACE;

    const char* chars = path.C_String();
    UInt32 length = path.ByteSize() - 1;
    for ( UInt32 i=0; i<length; ++i )
    {
        if ( '/' != chars[ i ] )
            continue;
        CORE::CString ancestor;
        ancestor.Set( chars, i );
        if ( disk.find( ancestor ) != disk.end() )
        {
            blocker = ancestor;
            return true;
        }
    }
    CORE::CString below = path + "/";
    TDisk::const_iterator d = disk.lower_bound( below );
    if ( d != disk.end() && 0 == strncmp( (*d).first.C_String(), below.C_String(), length + 1 ) )
    {
        blocker = (*d).first;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
SimulatePlan( const CReleasePlanner::SPlan& plan                    ,
              const CInstallState& installState                     ,
              const CReleasePlanner::SPolicy& policy                ,
              const CReleasePlanner::TKnownDigestMap& knownDigests  ,
              const TDisk& before                                   ,
              TDisk& after                                          ,
              CORE::CString& error                                  )
{GUCEF_TRACE;

    const CReleasePlanner::TOperationVector& operations = plan.operations;

    // the order: phases, and paths within a phase
    for ( size_t i=1; i<operations.size(); ++i )
    {
        UInt32 previous = CReleasePlanner::GetApplyPhase( operations[ i-1 ].type );
        UInt32 current = CReleasePlanner::GetApplyPhase( operations[ i ].type );
        if ( previous > current || ( previous == current && CReleaseDocumentRules::ComparePaths( operations[ i-1 ].path, operations[ i ].path ) >= 0 ) )
        {
            error = "out of order at " + operations[ i ].path;
            return false;
        }
    }

    // preparation: staged content from the disk as it is
    TDisk staged;
    TDisk fetched;
    for ( size_t i=0; i<operations.size(); ++i )
        if ( CReleasePlanner::OPERATION_FETCH == operations[ i ].type )
            fetched[ operations[ i ].path ] = operations[ i ].entry.sha256;
    for ( size_t i=0; i<operations.size(); ++i )
    {
        const CReleasePlanner::SOperation& op = operations[ i ];
        if ( CReleasePlanner::OPERATION_FETCH == op.type )
            staged[ op.path ] = op.entry.sha256;
        else
        if ( CReleasePlanner::OPERATION_LOCAL_COPY == op.type )
        {
            bool ok = false;
            if ( CReleasePlanner::SOURCE_INSTALL == op.sourceKind )
            {
                TDisk::const_iterator s = before.find( op.sourcePath );
                ok = s != before.end() && (*s).second == op.entry.sha256;
            }
            else
            if ( CReleasePlanner::SOURCE_KNOWN_LOCAL == op.sourceKind )
            {
                CReleasePlanner::TKnownDigestMap::const_iterator k = knownDigests.find( op.entry.sha256 );
                ok = k != knownDigests.end() && (*k).second == op.sourcePath;
            }
            else
            if ( CReleasePlanner::SOURCE_STAGED_FETCH == op.sourceKind )
            {
                TDisk::const_iterator f = fetched.find( op.sourcePath );
                ok = f != fetched.end() && (*f).second == op.entry.sha256;
            }
            if ( !ok )
            {
                error = "local copy without the content at its source: " + op.path + " from " + op.sourcePath;
                return false;
            }
            staged[ op.path ] = op.entry.sha256;
        }
    }

    // the apply step
    after = before;
    for ( size_t i=0; i<operations.size(); ++i )
    {
        const CReleasePlanner::SOperation& op = operations[ i ];
        CORE::CString blocker;
        switch ( op.type )
        {
            case CReleasePlanner::OPERATION_MOVE:
            {
                const CInstallState::SFileRecord* record = installState.FindFile( op.sourcePath );
                TDisk::iterator s = after.find( op.sourcePath );
                if ( GUCEF_NULL == record || policy.protectedComponents.count( record->component ) > 0 )
                {
                    error = "move of a file that is not the product's to move: " + op.sourcePath;
                    return false;
                }
                if ( s == after.end() || (*s).second != op.entry.sha256 )
                {
                    error = "move from a file without the content: " + op.sourcePath;
                    return false;
                }
                if ( IsBlocked( after, op.path, blocker ) )
                {
                    error = "move into a blocked path: " + op.path + " by " + blocker;
                    return false;
                }
                after.erase( s );
                after[ op.path ] = op.entry.sha256;
                break;
            }
            case CReleasePlanner::OPERATION_DELETE:
            {
                const CInstallState::SFileRecord* record = installState.FindFile( op.path );
                if ( GUCEF_NULL == record || policy.protectedComponents.count( record->component ) > 0 )
                {
                    error = "delete of a file that is not the product's to delete: " + op.path;
                    return false;
                }
                after.erase( op.path );
                break;
            }
            case CReleasePlanner::OPERATION_FETCH:
            case CReleasePlanner::OPERATION_LOCAL_COPY:
            {
                if ( IsBlocked( after, op.path, blocker ) )
                {
                    error = "placement into a blocked path: " + op.path + " by " + blocker;
                    return false;
                }
                after[ op.path ] = staged[ op.path ];
                break;
            }
            case CReleasePlanner::OPERATION_SET_ATTRIBUTES:
            case CReleasePlanner::OPERATION_KEEP:
            {
                TDisk::const_iterator f = after.find( op.path );
                if ( f == after.end() || (*f).second != op.entry.sha256 )
                {
                    error = "keep or set attributes of a file without the target content: " + op.path;
                    return false;
                }
                break;
            }
            default:
            {
                error = "unknown operation";
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
DiskMatchesTarget( const TDisk& disk, const CReleaseManifest& target, const CReleasePlanner::SPlan& plan,
                   const CReleasePlanner::SPolicy& policy, CORE::CString& error )
{GUCEF_TRACE;

    for ( size_t c=0; c<target.components.size(); ++c )
    {
        const CReleaseComponent& component = target.components[ c ];
        if ( policy.IsComponentLeftOut( component ) )
            continue;
        for ( size_t f=0; f<component.files.size(); ++f )
        {
            const CReleaseFileEntry& entry = component.files[ f ];
            bool conflicted = false;
            for ( size_t i=0; i<plan.conflicts.size() && !conflicted; ++i )
                conflicted = plan.conflicts[ i ].path == entry.path;
            if ( conflicted )
                continue;
            TDisk::const_iterator d = disk.find( entry.path );
            if ( d == disk.end() || (*d).second != entry.sha256 )
            {
                error = "the target file is not there after the plan: " + entry.path;
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CReleasePlanner::SOperation*
FindOperation( const CReleasePlanner::SPlan& plan, const CORE::CString& path, CReleasePlanner::TOperationType type )
{GUCEF_TRACE;

    for ( size_t i=0; i<plan.operations.size(); ++i )
        if ( plan.operations[ i ].path == path && plan.operations[ i ].type == type )
            return &plan.operations[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CountOperations( const CReleasePlanner::SPlan& plan, CReleasePlanner::TOperationType type )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<plan.operations.size(); ++i )
        if ( plan.operations[ i ].type == type )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
HasConflict( const CReleasePlanner::SPlan& plan, const CORE::CString& path, CReleasePlanner::TIssueKind kind )
{GUCEF_TRACE;

    for ( size_t i=0; i<plan.conflicts.size(); ++i )
        if ( plan.conflicts[ i ].path == path && plan.conflicts[ i ].kind == kind )
            return true;
    return false;
}

} /* namespace PatcherTest */

/*-------------------------------------------------------------------------*/

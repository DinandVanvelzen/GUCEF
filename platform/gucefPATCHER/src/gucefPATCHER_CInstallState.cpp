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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CInstallState.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CInstallState::FormatName = "gucef-patcher-installstate-v1";
const UInt32 CInstallState::MaxAttributes;
const UInt32 CInstallState::MaxBadSequences;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CInstallState::SFileRecord::SFileRecord( void )
    : path()
    , size( 0 )
    , modifiedUtc( 0 )
    , sha256()
    , verifiedAtUtc( 0 )
    , component()
    , executable( false )
    , attributes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CInstallState::SFileRecord::operator==( const SFileRecord& other ) const
{GUCEF_TRACE;

    return path == other.path                       &&
           size == other.size                       &&
           modifiedUtc == other.modifiedUtc         &&
           sha256 == other.sha256                   &&
           verifiedAtUtc == other.verifiedAtUtc     &&
           component == other.component             &&
           executable == other.executable           &&
           attributes == other.attributes;
}

/*-------------------------------------------------------------------------*/

CInstallState::CInstallState( void )
    : CORE::CIDataNodeSerializable()
    , format( FormatName )
    , product()
    , channel()
    , sequence( 0 )
    , version()
    , manifestSha256()
    , externalOrigin()
    , externalFingerprint()
    , m_files()
    , m_acceptedSequences()
    , m_badSequences()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallState::CInstallState( const CInstallState& src )
    : CORE::CIDataNodeSerializable( src )
    , format( src.format )
    , product( src.product )
    , channel( src.channel )
    , sequence( src.sequence )
    , version( src.version )
    , manifestSha256( src.manifestSha256 )
    , externalOrigin( src.externalOrigin )
    , externalFingerprint( src.externalFingerprint )
    , m_files( src.m_files )
    , m_acceptedSequences( src.m_acceptedSequences )
    , m_badSequences( src.m_badSequences )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallState::~CInstallState()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CInstallState&
CInstallState::operator=( const CInstallState& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        format = src.format;
        product = src.product;
        channel = src.channel;
        sequence = src.sequence;
        version = src.version;
        manifestSha256 = src.manifestSha256;
        externalOrigin = src.externalOrigin;
        externalFingerprint = src.externalFingerprint;
        m_files = src.m_files;
        m_acceptedSequences = src.m_acceptedSequences;
        m_badSequences = src.m_badSequences;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::operator==( const CInstallState& other ) const
{GUCEF_TRACE;

    return format == other.format                           &&
           product == other.product                         &&
           channel == other.channel                         &&
           sequence == other.sequence                       &&
           version == other.version                         &&
           manifestSha256 == other.manifestSha256           &&
           externalOrigin == other.externalOrigin           &&
           externalFingerprint == other.externalFingerprint &&
           m_files == other.m_files                         &&
           m_acceptedSequences == other.m_acceptedSequences &&
           m_badSequences == other.m_badSequences;
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::HasInstalledRelease( void ) const
{GUCEF_TRACE;

    return 0 != sequence;
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::IsExternal( void ) const
{GUCEF_TRACE;

    return !externalOrigin.IsNULLOrEmpty() && 0 == sequence;
}

/*-------------------------------------------------------------------------*/

void
CInstallState::ClearInstalledRelease( void )
{GUCEF_TRACE;

    product.Clear();
    channel.Clear();
    sequence = 0;
    version.Clear();
    manifestSha256.Clear();
    externalOrigin.Clear();
    externalFingerprint.Clear();
    m_files.clear();
}

/*-------------------------------------------------------------------------*/

void
CInstallState::SetExternal( const CORE::CString& origin, const CORE::CString& fingerprint )
{GUCEF_TRACE;

    ClearInstalledRelease();
    externalOrigin = origin;
    externalFingerprint = fingerprint;
}

/*-------------------------------------------------------------------------*/

void
CInstallState::SetFile( const SFileRecord& record )
{GUCEF_TRACE;

    m_files[ record.path ] = record;
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::RemoveFile( const CORE::CString& path )
{GUCEF_TRACE;

    return m_files.erase( path ) > 0;
}

/*-------------------------------------------------------------------------*/

const CInstallState::SFileRecord*
CInstallState::FindFile( const CORE::CString& path ) const
{GUCEF_TRACE;

    TFileRecordMap::const_iterator i = m_files.find( path );
    if ( i == m_files.end() )
        return GUCEF_NULL;
    return &(*i).second;
}

/*-------------------------------------------------------------------------*/

const CInstallState::TFileRecordMap&
CInstallState::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

void
CInstallState::ClearFiles( void )
{GUCEF_TRACE;

    m_files.clear();
}

/*-------------------------------------------------------------------------*/

UInt64
CInstallState::GetHighestAcceptedSequence( const CORE::CString& productName, const CORE::CString& channelName ) const
{GUCEF_TRACE;

    TSequenceMap::const_iterator i = m_acceptedSequences.find( TProductChannel( productName, channelName ) );
    UInt64 highest = i == m_acceptedSequences.end() ? 0 : (*i).second;

    // the installed release was accepted, whether or not it was recorded separately
    if ( productName == product && channelName == channel && sequence > highest )
        highest = sequence;
    return highest;
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::RecordAcceptedSequence( const CORE::CString& productName, const CORE::CString& channelName, UInt64 acceptedSequence )
{GUCEF_TRACE;

    if ( acceptedSequence < GetHighestAcceptedSequence( productName, channelName ) )
        return false;
    m_acceptedSequences[ TProductChannel( productName, channelName ) ] = acceptedSequence;

    // a bad sequence at or below an accepted one is refused by the anti-rollback rule from now on
    TBadSequenceMap::iterator bad = m_badSequences.find( TProductChannel( productName, channelName ) );
    if ( bad != m_badSequences.end() )
    {
        TSequenceSet& sequences = (*bad).second;
        sequences.erase( sequences.begin(), sequences.upper_bound( acceptedSequence ) );
        if ( sequences.empty() )
            m_badSequences.erase( bad );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CInstallState::TSequenceMap&
CInstallState::GetAcceptedSequences( void ) const
{GUCEF_TRACE;

    return m_acceptedSequences;
}

/*-------------------------------------------------------------------------*/

CInstallState::TSequenceVerdict
CInstallState::AcceptsSequence( const CORE::CString& productName, const CORE::CString& channelName, UInt64 candidate ) const
{GUCEF_TRACE;

    UInt64 highest = GetHighestAcceptedSequence( productName, channelName );
    if ( candidate > highest )
        return SEQUENCE_NEWER;
    if ( candidate == highest )
        return SEQUENCE_ALREADY_INSTALLED;
    return SEQUENCE_ROLLBACK;
}

/*-------------------------------------------------------------------------*/

CInstallState::TSequenceVerdict
CInstallState::AcceptsSequence( UInt64 candidate ) const
{GUCEF_TRACE;

    return AcceptsSequence( product, channel, candidate );
}

/*-------------------------------------------------------------------------*/

const char*
CInstallState::SequenceVerdictToString( TSequenceVerdict verdict )
{GUCEF_TRACE;

    switch ( verdict )
    {
        case SEQUENCE_NEWER:                return "newer";
        case SEQUENCE_ALREADY_INSTALLED:    return "already installed";
        case SEQUENCE_ROLLBACK:             return "rollback";
        default:                            return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::RecordBadSequence( const CORE::CString& productName, const CORE::CString& channelName, UInt64 badSequence )
{GUCEF_TRACE;

    if ( 0 == badSequence || badSequence <= GetHighestAcceptedSequence( productName, channelName ) )
        return false;
    TSequenceSet& sequences = m_badSequences[ TProductChannel( productName, channelName ) ];
    sequences.insert( badSequence );
    while ( sequences.size() > MaxBadSequences )
        sequences.erase( sequences.begin() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::IsSequenceBad( const CORE::CString& productName, const CORE::CString& channelName, UInt64 candidate ) const
{GUCEF_TRACE;

    TBadSequenceMap::const_iterator i = m_badSequences.find( TProductChannel( productName, channelName ) );
    return i != m_badSequences.end() && (*i).second.find( candidate ) != (*i).second.end();
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::IsSequenceBad( UInt64 candidate ) const
{GUCEF_TRACE;

    return IsSequenceBad( product, channel, candidate );
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::ClearBadSequence( const CORE::CString& productName, const CORE::CString& channelName, UInt64 badSequence )
{GUCEF_TRACE;

    TBadSequenceMap::iterator i = m_badSequences.find( TProductChannel( productName, channelName ) );
    if ( i == m_badSequences.end() || 0 == (*i).second.erase( badSequence ) )
        return false;
    if ( (*i).second.empty() )
        m_badSequences.erase( i );
    return true;
}

/*-------------------------------------------------------------------------*/

const CInstallState::TBadSequenceMap&
CInstallState::GetBadSequences( void ) const
{GUCEF_TRACE;

    return m_badSequences;
}

/*-------------------------------------------------------------------------*/

void
CInstallState::Validate( CReleaseValidationReport& report ) const
{GUCEF_TRACE;

    if ( FormatName != format )
        report.Add( CReleaseValidationReport::ISSUE_UNKNOWN_FORMAT, "format", format );
    if ( !externalOrigin.IsNULLOrEmpty() )
    {
        if ( HasInstalledRelease() )
            report.Add( CReleaseValidationReport::ISSUE_BAD_TEXT, "externalOrigin", "an install the engine made has no external origin" );
        if ( !externalFingerprint.IsNULLOrEmpty() && !CORE::IsLowerHexDigest( externalFingerprint, CReleaseDocumentRules::DigestHexDigits ) )
            report.Add( CReleaseValidationReport::ISSUE_BAD_DIGEST, "externalFingerprint" );
    }
    if ( HasInstalledRelease() )
    {
        if ( !CReleaseDocumentRules::IsIdentifier( product ) )
            report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, "product", product );
        if ( !CReleaseDocumentRules::IsIdentifier( channel ) )
            report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, "channel", channel );
        if ( !CReleaseDocumentRules::IsDisplayText( version, CReleaseDocumentRules::MaxTextBytes, true ) )
            report.Add( CReleaseValidationReport::ISSUE_BAD_TEXT, "version" );
        if ( !CORE::IsLowerHexDigest( manifestSha256, CReleaseDocumentRules::DigestHexDigits ) )
            report.Add( CReleaseValidationReport::ISSUE_BAD_DIGEST, "manifestSha256" );
    }
    if ( m_files.size() > CReleaseDocumentRules::MaxFiles )
    {
        report.Add( CReleaseValidationReport::ISSUE_TOO_MANY_FILES, "files" );
        return;
    }

    TFileRecordMap::const_iterator i = m_files.begin();
    while ( i != m_files.end() )
    {
        const SFileRecord& record = (*i).second;
        CReleaseValidationReport::TIssueCode pathIssue = CReleaseDocumentRules::CheckRelativePath( record.path );
        if ( CReleaseValidationReport::ISSUE_NONE != pathIssue )
            report.Add( pathIssue, record.path );
        else
        if ( (*i).first != record.path )
            report.Add( CReleaseValidationReport::ISSUE_DUPLICATE_PATH, record.path, (*i).first );
        if ( !record.sha256.IsNULLOrEmpty() && !CORE::IsLowerHexDigest( record.sha256, CReleaseDocumentRules::DigestHexDigits ) )
            report.Add( CReleaseValidationReport::ISSUE_BAD_DIGEST, record.path );
        if ( !record.component.IsNULLOrEmpty() && !CReleaseDocumentRules::IsIdentifier( record.component ) )
            report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, record.path, "component" );
        if ( !CReleaseDocumentRules::AreValidAttributes( record.attributes, MaxAttributes ) )
            report.Add( CReleaseValidationReport::ISSUE_BAD_ATTRIBUTE, record.path );
        ++i;
    }

    TSequenceMap::const_iterator s = m_acceptedSequences.begin();
    while ( s != m_acceptedSequences.end() )
    {
        if ( !CReleaseDocumentRules::IsIdentifier( (*s).first.first ) || !CReleaseDocumentRules::IsIdentifier( (*s).first.second ) )
            report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, "acceptedSequences", (*s).first.first + "/" + (*s).first.second );
        ++s;
    }

    TBadSequenceMap::const_iterator b = m_badSequences.begin();
    while ( b != m_badSequences.end() )
    {
        if ( !CReleaseDocumentRules::IsIdentifier( (*b).first.first ) || !CReleaseDocumentRules::IsIdentifier( (*b).first.second ) )
            report.Add( CReleaseValidationReport::ISSUE_BAD_IDENTIFIER, "badSequences", (*b).first.first + "/" + (*b).first.second );
        ++b;
    }
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::IsValid( void ) const
{GUCEF_TRACE;

    CReleaseValidationReport report;
    Validate( report );
    return report.IsValid();
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::Serialize( CORE::CDataNode& domRootNode                        ,
                          const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "format", format );
    domRootNode.SetAttribute( "product", product );
    domRootNode.SetAttribute( "channel", channel );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "sequence", sequence );
    domRootNode.SetAttribute( "version", version );
    domRootNode.SetAttribute( "manifestSha256", manifestSha256 );
    // only for an adopted install: the state of an install of the engine has no such attributes
    if ( !externalOrigin.IsNULLOrEmpty() )
    {
        domRootNode.SetAttribute( "externalOrigin", externalOrigin );
        domRootNode.SetAttribute( "externalFingerprint", externalFingerprint );
    }

    CORE::CDataNode* fileList = domRootNode.AddChild( "files", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == fileList )
        return false;
    TFileRecordMap::const_iterator i = m_files.begin();
    while ( i != m_files.end() )
    {
        const SFileRecord& record = (*i).second;
        CORE::CDataNode* fileNode = fileList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == fileNode )
            return false;
        fileNode->SetAttribute( "path", record.path );
        CReleaseDocumentRules::WriteUInt64( *fileNode, "size", record.size );
        CReleaseDocumentRules::WriteUInt64( *fileNode, "modifiedUtc", record.modifiedUtc );
        fileNode->SetAttribute( "sha256", record.sha256 );
        CReleaseDocumentRules::WriteUInt64( *fileNode, "verifiedAtUtc", record.verifiedAtUtc );
        fileNode->SetAttribute( "component", record.component );
        fileNode->SetAttribute( "executable", record.executable );
        CReleaseDocumentRules::WriteStringMap( *fileNode, "attributes", record.attributes );
        ++i;
    }

    CORE::CDataNode* sequenceList = domRootNode.AddChild( "acceptedSequences", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == sequenceList )
        return false;
    TSequenceMap::const_iterator s = m_acceptedSequences.begin();
    while ( s != m_acceptedSequences.end() )
    {
        CORE::CDataNode* sequenceNode = sequenceList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == sequenceNode )
            return false;
        sequenceNode->SetAttribute( "product", (*s).first.first );
        sequenceNode->SetAttribute( "channel", (*s).first.second );
        CReleaseDocumentRules::WriteUInt64( *sequenceNode, "sequence", (*s).second );
        ++s;
    }

    // only when there are any: a state without bad sequences has no such list
    if ( !m_badSequences.empty() )
    {
        CORE::CDataNode* badList = domRootNode.AddChild( "badSequences", GUCEF_DATATYPE_ARRAY );
        if ( GUCEF_NULL == badList )
            return false;
        TBadSequenceMap::const_iterator b = m_badSequences.begin();
        while ( b != m_badSequences.end() )
        {
            TSequenceSet::const_iterator n = (*b).second.begin();
            while ( n != (*b).second.end() )
            {
                CORE::CDataNode* badNode = badList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                if ( GUCEF_NULL == badNode )
                    return false;
                badNode->SetAttribute( "product", (*b).first.first );
                badNode->SetAttribute( "channel", (*b).first.second );
                CReleaseDocumentRules::WriteUInt64( *badNode, "sequence", (*n) );
                ++n;
            }
            ++b;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CInstallState::Deserialize( const CORE::CDataNode& domRootNode                  ,
                            const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CInstallState state;
    state.format = CReleaseDocumentRules::ReadString( domRootNode, "format" );
    if ( FormatName != state.format )
        return false;
    state.product = CReleaseDocumentRules::ReadString( domRootNode, "product" );
    state.channel = CReleaseDocumentRules::ReadString( domRootNode, "channel" );
    state.version = CReleaseDocumentRules::ReadString( domRootNode, "version" );
    state.manifestSha256 = CReleaseDocumentRules::ReadString( domRootNode, "manifestSha256" );
    state.externalOrigin = CReleaseDocumentRules::ReadString( domRootNode, "externalOrigin" );
    state.externalFingerprint = CReleaseDocumentRules::ReadString( domRootNode, "externalFingerprint" );
    if ( !CReleaseDocumentRules::ReadUInt64( domRootNode, "sequence", false, 0, state.sequence ) )
        return false;

    const CORE::CDataNode* fileList = domRootNode.FindChild( "files" );
    if ( GUCEF_NULL != fileList )
    {
        if ( fileList->GetNrOfDirectChildNodes() > CReleaseDocumentRules::MaxFiles )
            return false;
        CORE::CDataNode::const_iterator i = fileList->ConstBegin();
        while ( i != fileList->ConstEnd() )
        {
            if ( GUCEF_NULL == (*i) )
                return false;
            const CORE::CDataNode& fileNode = *(*i);
            SFileRecord record;
            record.path = CReleaseDocumentRules::ReadString( fileNode, "path" );
            record.sha256 = CReleaseDocumentRules::ReadString( fileNode, "sha256" );
            record.component = CReleaseDocumentRules::ReadString( fileNode, "component" );
            if ( !CReleaseDocumentRules::ReadUInt64( fileNode, "size", true, 0, record.size )                   ||
                 !CReleaseDocumentRules::ReadUInt64( fileNode, "modifiedUtc", false, 0, record.modifiedUtc )    ||
                 !CReleaseDocumentRules::ReadUInt64( fileNode, "verifiedAtUtc", false, 0, record.verifiedAtUtc ) ||
                 !CReleaseDocumentRules::ReadBool( fileNode, "executable", false, record.executable )           ||
                 !CReleaseDocumentRules::ReadStringMap( fileNode, "attributes", MaxAttributes, record.attributes ) )
                return false;
            if ( state.m_files.find( record.path ) != state.m_files.end() )
                return false;   // one record per path
            state.m_files[ record.path ] = record;
            ++i;
        }
    }

    const CORE::CDataNode* sequenceList = domRootNode.FindChild( "acceptedSequences" );
    if ( GUCEF_NULL != sequenceList )
    {
        if ( sequenceList->GetNrOfDirectChildNodes() > CReleaseDocumentRules::MaxComponents )
            return false;
        CORE::CDataNode::const_iterator s = sequenceList->ConstBegin();
        while ( s != sequenceList->ConstEnd() )
        {
            if ( GUCEF_NULL == (*s) )
                return false;
            UInt64 accepted = 0;
            if ( !CReleaseDocumentRules::ReadUInt64( *(*s), "sequence", true, 0, accepted ) )
                return false;
            TProductChannel key( CReleaseDocumentRules::ReadString( *(*s), "product" ), CReleaseDocumentRules::ReadString( *(*s), "channel" ) );
            if ( state.m_acceptedSequences.find( key ) != state.m_acceptedSequences.end() )
                return false;
            state.m_acceptedSequences[ key ] = accepted;
            ++s;
        }
    }

    const CORE::CDataNode* badList = domRootNode.FindChild( "badSequences" );
    if ( GUCEF_NULL != badList )
    {
        if ( badList->GetNrOfDirectChildNodes() > CReleaseDocumentRules::MaxComponents * MaxBadSequences )
            return false;
        CORE::CDataNode::const_iterator b = badList->ConstBegin();
        while ( b != badList->ConstEnd() )
        {
            if ( GUCEF_NULL == (*b) )
                return false;
            UInt64 badSequence = 0;
            if ( !CReleaseDocumentRules::ReadUInt64( *(*b), "sequence", true, 0, badSequence ) || 0 == badSequence )
                return false;
            TProductChannel key( CReleaseDocumentRules::ReadString( *(*b), "product" ), CReleaseDocumentRules::ReadString( *(*b), "channel" ) );
            TSequenceSet& sequences = state.m_badSequences[ key ];
            if ( !sequences.insert( badSequence ).second || sequences.size() > MaxBadSequences )
                return false;
            ++b;
        }
    }
    *this = state;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CInstallState::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CInstallState( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CInstallState::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CInstallState";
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

/*
 *  gucefPATCHER: GUCEF module providing release distribution and update services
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefPATCHER_CApplyJournal.h"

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

const CORE::CString CApplyJournal::FormatName = "gucef-patcher-applyjournal-v1";
const CORE::CString CApplyJournal::ProgressFormatName = "gucef-patcher-applyprogress-v1";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
StringToPlanOperation( const CORE::CString& text, CReleasePlanner::TOperationType& type )
{GUCEF_TRACE;

    const CReleasePlanner::TOperationType all[] = { CReleasePlanner::OPERATION_KEEP, CReleasePlanner::OPERATION_FETCH,
                                                    CReleasePlanner::OPERATION_LOCAL_COPY, CReleasePlanner::OPERATION_MOVE,
                                                    CReleasePlanner::OPERATION_DELETE, CReleasePlanner::OPERATION_SET_ATTRIBUTES };
    for ( UInt32 i=0; i<sizeof( all ) / sizeof( all[ 0 ] ); ++i )
    {
        if ( text == CReleasePlanner::OperationTypeToString( all[ i ] ) )
        {
            type = all[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CApplyJournal::SOperation::SOperation( void )
    : action( ACTION_PLACE )
    , planOperation( CReleasePlanner::OPERATION_KEEP )
    , path()
    , sourcePath()
    , stagePath()
    , backupPath()
    , linkTarget()
    , size( 0 )
    , executable( false )
    , hadFile( false )
    , hasPreviousExecutable( false )
    , previousExecutable( false )
    , done( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::SOperation::operator==( const SOperation& other ) const
{GUCEF_TRACE;

    return action == other.action                               &&
           planOperation == other.planOperation                 &&
           path == other.path                                   &&
           sourcePath == other.sourcePath                       &&
           stagePath == other.stagePath                         &&
           backupPath == other.backupPath                       &&
           linkTarget == other.linkTarget                       &&
           size == other.size                                   &&
           executable == other.executable                       &&
           hadFile == other.hadFile                             &&
           hasPreviousExecutable == other.hasPreviousExecutable &&
           previousExecutable == other.previousExecutable       &&
           done == other.done;
}

/*-------------------------------------------------------------------------*/

CApplyJournal::CApplyJournal( void )
    : CORE::CIDataNodeSerializable()
    , format( FormatName )
    , applyId()
    , product()
    , channel()
    , targetSequence( 0 )
    , previousSequence( 0 )
    , mode( MODE_IN_PLACE )
    , createdUtc( 0 )
    , stageDir()
    , backupDir()
    , operations()
    , directoriesAtBegin()
    , phase( PHASE_STAGED )
    , revision( 0 )
    , cursor( 0 )
    , rollbackCursor( 0 )
    , commitStateSha256()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CApplyJournal::CApplyJournal( const CApplyJournal& src )
    : CORE::CIDataNodeSerializable( src )
    , format( src.format )
    , applyId( src.applyId )
    , product( src.product )
    , channel( src.channel )
    , targetSequence( src.targetSequence )
    , previousSequence( src.previousSequence )
    , mode( src.mode )
    , createdUtc( src.createdUtc )
    , stageDir( src.stageDir )
    , backupDir( src.backupDir )
    , operations( src.operations )
    , directoriesAtBegin( src.directoriesAtBegin )
    , phase( src.phase )
    , revision( src.revision )
    , cursor( src.cursor )
    , rollbackCursor( src.rollbackCursor )
    , commitStateSha256( src.commitStateSha256 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CApplyJournal::~CApplyJournal()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CApplyJournal&
CApplyJournal::operator=( const CApplyJournal& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        format = src.format;
        applyId = src.applyId;
        product = src.product;
        channel = src.channel;
        targetSequence = src.targetSequence;
        previousSequence = src.previousSequence;
        mode = src.mode;
        createdUtc = src.createdUtc;
        stageDir = src.stageDir;
        backupDir = src.backupDir;
        operations = src.operations;
        directoriesAtBegin = src.directoriesAtBegin;
        phase = src.phase;
        revision = src.revision;
        cursor = src.cursor;
        rollbackCursor = src.rollbackCursor;
        commitStateSha256 = src.commitStateSha256;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::operator==( const CApplyJournal& other ) const
{GUCEF_TRACE;

    return format == other.format                           &&
           applyId == other.applyId                         &&
           product == other.product                         &&
           channel == other.channel                         &&
           targetSequence == other.targetSequence           &&
           previousSequence == other.previousSequence       &&
           mode == other.mode                               &&
           createdUtc == other.createdUtc                   &&
           stageDir == other.stageDir                       &&
           backupDir == other.backupDir                     &&
           operations == other.operations                   &&
           directoriesAtBegin == other.directoriesAtBegin   &&
           phase == other.phase                             &&
           revision == other.revision                       &&
           cursor == other.cursor                           &&
           rollbackCursor == other.rollbackCursor           &&
           commitStateSha256 == other.commitStateSha256;
}

/*-------------------------------------------------------------------------*/

void
CApplyJournal::Clear( void )
{GUCEF_TRACE;

    *this = CApplyJournal();
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::IsOperationDone( UInt32 index ) const
{GUCEF_TRACE;

    return index < operations.size() && operations[ index ].done;
}

/*-------------------------------------------------------------------------*/

void
CApplyJournal::UpdateDoneFlags( void )
{GUCEF_TRACE;

    // while applying the action at the cursor is in progress; a rollback takes back the actions from its cursor up
    UInt32 doneCount = cursor;
    if ( PHASE_STAGED == phase || PHASE_ROLLED_BACK == phase )
        doneCount = 0;
    else
    if ( PHASE_ROLLING_BACK == phase && rollbackCursor < doneCount )
        doneCount = rollbackCursor;
    if ( doneCount > (UInt32) operations.size() )
        doneCount = (UInt32) operations.size();
    for ( UInt32 i=0; i<(UInt32) operations.size(); ++i )
        operations[ i ].done = i < doneCount;
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::SerializeProgress( CORE::CDataNode& domRootNode ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "format", ProgressFormatName );
    domRootNode.SetAttribute( "applyId", applyId );
    domRootNode.SetAttribute( "phase", PhaseToString( phase ) );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "revision", revision );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "cursor", cursor );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "rollbackCursor", rollbackCursor );
    domRootNode.SetAttribute( "commitStateSha256", commitStateSha256 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::DeserializeProgress( const CORE::CDataNode& domRootNode )
{GUCEF_TRACE;

    if ( ProgressFormatName != CReleaseDocumentRules::ReadString( domRootNode, "format" ) )
        return false;
    if ( applyId != CReleaseDocumentRules::ReadString( domRootNode, "applyId" ) )
        return false;

    TPhase readPhase = PHASE_STAGED;
    UInt64 readRevision = 0;
    UInt64 readCursor = 0;
    UInt64 readRollbackCursor = 0;
    if ( !StringToPhase( CReleaseDocumentRules::ReadString( domRootNode, "phase" ), readPhase )                    ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "revision", true, 0, readRevision )                      ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "cursor", true, 0, readCursor )                          ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "rollbackCursor", false, 0, readRollbackCursor )          ||
         readCursor > operations.size() || readRollbackCursor > operations.size() )
        return false;
    const CORE::CString readCommitSha = CReleaseDocumentRules::ReadString( domRootNode, "commitStateSha256" );
    if ( !readCommitSha.IsNULLOrEmpty() && !CORE::IsLowerHexDigest( readCommitSha, CReleaseDocumentRules::DigestHexDigits ) )
        return false;

    phase = readPhase;
    revision = readRevision;
    cursor = (UInt32) readCursor;
    rollbackCursor = (UInt32) readRollbackCursor;
    commitStateSha256 = readCommitSha;
    UpdateDoneFlags();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::Store( VFS::CVFS& vfs, const CORE::CString& journalPath, const CORE::CString& codecName ) const
{GUCEF_TRACE;

    return CVfsDocumentFile::StoreAtomically( vfs, journalPath, *this, codecName );
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::StoreProgress( VFS::CVFS& vfs, const CORE::CString& progressPath, const CORE::CString& codecName ) const
{GUCEF_TRACE;

    CORE::CDataNode root;
    if ( !SerializeProgress( root ) )
        return false;
    return CVfsDocumentFile::StoreNodeAtomically( vfs, progressPath, root, codecName );
}

/*-------------------------------------------------------------------------*/

CVfsDocumentFile::TLoadResult
CApplyJournal::Load( VFS::CVFS& vfs                    ,
                     const CORE::CString& journalPath  ,
                     const CORE::CString& progressPath ,
                     const CORE::CString& codecName    )
{GUCEF_TRACE;

    CApplyJournal journal;
    CVfsDocumentFile::TLoadResult result = CVfsDocumentFile::Load( vfs, journalPath, codecName, journal );
    if ( CVfsDocumentFile::LOAD_OK != result )
        return result;

    CORE::CDataNode progressRoot;
    if ( CVfsDocumentFile::LOAD_OK == CVfsDocumentFile::LoadNode( vfs, progressPath, codecName, progressRoot ) )
    {
        CApplyJournal withProgress( journal );
        if ( withProgress.DeserializeProgress( progressRoot ) && withProgress.revision > journal.revision )
            journal = withProgress;
        else
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "ApplyJournal: The progress document \"" << progressPath <<
                "\" does not belong to the journal or is not newer, the journal stands alone" );
        }
    }
    *this = journal;
    return CVfsDocumentFile::LOAD_OK;
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::Serialize( CORE::CDataNode& domRootNode                        ,
                          const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "format", format );
    domRootNode.SetAttribute( "applyId", applyId );
    domRootNode.SetAttribute( "product", product );
    domRootNode.SetAttribute( "channel", channel );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "targetSequence", targetSequence );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "previousSequence", previousSequence );
    domRootNode.SetAttribute( "mode", ModeToString( mode ) );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "createdUtc", createdUtc );
    domRootNode.SetAttribute( "stageDir", stageDir );
    domRootNode.SetAttribute( "backupDir", backupDir );
    domRootNode.SetAttribute( "phase", PhaseToString( phase ) );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "revision", revision );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "cursor", cursor );
    CReleaseDocumentRules::WriteUInt64( domRootNode, "rollbackCursor", rollbackCursor );
    domRootNode.SetAttribute( "commitStateSha256", commitStateSha256 );

    CORE::CDataNode* operationList = domRootNode.AddChild( "operations", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == operationList )
        return false;
    TOperationVector::const_iterator i = operations.begin();
    while ( i != operations.end() )
    {
        const SOperation& operation = (*i);
        CORE::CDataNode* node = operationList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node )
            return false;
        node->SetAttribute( "action", ActionToString( operation.action ) );
        node->SetAttribute( "planOperation", CReleasePlanner::OperationTypeToString( operation.planOperation ) );
        node->SetAttribute( "path", operation.path );
        if ( !operation.sourcePath.IsNULLOrEmpty() )
            node->SetAttribute( "sourcePath", operation.sourcePath );
        if ( !operation.stagePath.IsNULLOrEmpty() )
            node->SetAttribute( "stagePath", operation.stagePath );
        if ( !operation.backupPath.IsNULLOrEmpty() )
            node->SetAttribute( "backupPath", operation.backupPath );
        if ( !operation.linkTarget.IsNULLOrEmpty() )
            node->SetAttribute( "linkTarget", operation.linkTarget );
        CReleaseDocumentRules::WriteUInt64( *node, "size", operation.size );
        node->SetAttribute( "executable", operation.executable );
        node->SetAttribute( "hadFile", operation.hadFile );
        node->SetAttribute( "hasPreviousExecutable", operation.hasPreviousExecutable );
        node->SetAttribute( "previousExecutable", operation.previousExecutable );
        node->SetAttribute( "done", operation.done );
        ++i;
    }

    CORE::CDataNode* directoryList = domRootNode.AddChild( "directoriesAtBegin", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == directoryList )
        return false;
    TDirectoryStateMap::const_iterator d = directoriesAtBegin.begin();
    while ( d != directoriesAtBegin.end() )
    {
        CORE::CDataNode* node = directoryList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == node )
            return false;
        node->SetAttribute( "path", (*d).first );
        node->SetAttribute( "existed", (*d).second );
        ++d;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::Deserialize( const CORE::CDataNode& domRootNode                  ,
                            const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CApplyJournal journal;
    journal.format = CReleaseDocumentRules::ReadString( domRootNode, "format" );
    if ( FormatName != journal.format )
        return false;
    journal.applyId = CReleaseDocumentRules::ReadString( domRootNode, "applyId" );
    journal.product = CReleaseDocumentRules::ReadString( domRootNode, "product" );
    journal.channel = CReleaseDocumentRules::ReadString( domRootNode, "channel" );
    journal.stageDir = CReleaseDocumentRules::ReadString( domRootNode, "stageDir" );
    journal.backupDir = CReleaseDocumentRules::ReadString( domRootNode, "backupDir" );
    journal.commitStateSha256 = CReleaseDocumentRules::ReadString( domRootNode, "commitStateSha256" );
    UInt64 readCursor = 0;
    UInt64 readRollbackCursor = 0;
    if ( journal.applyId.IsNULLOrEmpty()                                                                          ||
         !StringToMode( CReleaseDocumentRules::ReadString( domRootNode, "mode" ), journal.mode )                  ||
         !StringToPhase( CReleaseDocumentRules::ReadString( domRootNode, "phase" ), journal.phase )               ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "targetSequence", true, 0, journal.targetSequence )     ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "previousSequence", false, 0, journal.previousSequence ) ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "createdUtc", false, 0, journal.createdUtc )            ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "revision", true, 0, journal.revision )                 ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "cursor", true, 0, readCursor )                         ||
         !CReleaseDocumentRules::ReadUInt64( domRootNode, "rollbackCursor", false, 0, readRollbackCursor ) )
        return false;
    if ( !journal.commitStateSha256.IsNULLOrEmpty() &&
         !CORE::IsLowerHexDigest( journal.commitStateSha256, CReleaseDocumentRules::DigestHexDigits ) )
        return false;

    const CORE::CDataNode* operationList = domRootNode.FindChild( "operations" );
    if ( GUCEF_NULL != operationList )
    {
        if ( operationList->GetNrOfDirectChildNodes() > 2 * CReleaseDocumentRules::MaxFiles + 2 )
            return false;
        CORE::CDataNode::const_iterator i = operationList->ConstBegin();
        while ( i != operationList->ConstEnd() )
        {
            if ( GUCEF_NULL == (*i) )
                return false;
            const CORE::CDataNode& node = *(*i);
            SOperation operation;
            operation.path = CReleaseDocumentRules::ReadString( node, "path" );
            operation.sourcePath = CReleaseDocumentRules::ReadString( node, "sourcePath" );
            operation.stagePath = CReleaseDocumentRules::ReadString( node, "stagePath" );
            operation.backupPath = CReleaseDocumentRules::ReadString( node, "backupPath" );
            operation.linkTarget = CReleaseDocumentRules::ReadString( node, "linkTarget" );
            if ( !StringToAction( CReleaseDocumentRules::ReadString( node, "action" ), operation.action )                      ||
                 !StringToPlanOperation( CReleaseDocumentRules::ReadString( node, "planOperation" ), operation.planOperation ) ||
                 !CReleaseDocumentRules::ReadUInt64( node, "size", false, 0, operation.size )                                  ||
                 !CReleaseDocumentRules::ReadBool( node, "executable", false, operation.executable )                           ||
                 !CReleaseDocumentRules::ReadBool( node, "hadFile", false, operation.hadFile )                                 ||
                 !CReleaseDocumentRules::ReadBool( node, "hasPreviousExecutable", false, operation.hasPreviousExecutable )     ||
                 !CReleaseDocumentRules::ReadBool( node, "previousExecutable", false, operation.previousExecutable )           ||
                 !CReleaseDocumentRules::ReadBool( node, "done", false, operation.done ) )
                return false;
            journal.operations.push_back( operation );
            ++i;
        }
    }
    if ( readCursor > journal.operations.size() || readRollbackCursor > journal.operations.size() )
        return false;
    journal.cursor = (UInt32) readCursor;
    journal.rollbackCursor = (UInt32) readRollbackCursor;

    const CORE::CDataNode* directoryList = domRootNode.FindChild( "directoriesAtBegin" );
    if ( GUCEF_NULL != directoryList )
    {
        CORE::CDataNode::const_iterator d = directoryList->ConstBegin();
        while ( d != directoryList->ConstEnd() )
        {
            if ( GUCEF_NULL == (*d) )
                return false;
            bool existed = false;
            const CORE::CString path = CReleaseDocumentRules::ReadString( *(*d), "path" );
            if ( path.IsNULLOrEmpty() || !CReleaseDocumentRules::ReadBool( *(*d), "existed", false, existed ) )
                return false;
            journal.directoriesAtBegin[ path ] = existed;
            ++d;
        }
    }

    *this = journal;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CApplyJournal::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CApplyJournal( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CApplyJournal::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PATCHER::CApplyJournal";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

const char*
CApplyJournal::PhaseToString( TPhase phase )
{GUCEF_TRACE;

    switch ( phase )
    {
        case PHASE_STAGED:          return "staged";
        case PHASE_APPLYING:        return "applying";
        case PHASE_APPLIED:         return "applied";
        case PHASE_COMMITTED:       return "committed";
        case PHASE_ROLLING_BACK:    return "rollingBack";
        case PHASE_ROLLED_BACK:     return "rolledBack";
        default:                    return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::StringToPhase( const CORE::CString& text, TPhase& phase )
{GUCEF_TRACE;

    const TPhase all[] = { PHASE_STAGED, PHASE_APPLYING, PHASE_APPLIED, PHASE_COMMITTED, PHASE_ROLLING_BACK, PHASE_ROLLED_BACK };
    for ( UInt32 i=0; i<sizeof( all ) / sizeof( all[ 0 ] ); ++i )
    {
        if ( text == PhaseToString( all[ i ] ) )
        {
            phase = all[ i ];
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CApplyJournal::ModeToString( TMode mode )
{GUCEF_TRACE;

    switch ( mode )
    {
        case MODE_IN_PLACE:         return "inPlace";
        case MODE_SIDE_BY_SIDE:     return "sideBySide";
        default:                    return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::StringToMode( const CORE::CString& text, TMode& mode )
{GUCEF_TRACE;

    if ( text == ModeToString( MODE_IN_PLACE ) )
    {
        mode = MODE_IN_PLACE;
        return true;
    }
    if ( text == ModeToString( MODE_SIDE_BY_SIDE ) )
    {
        mode = MODE_SIDE_BY_SIDE;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const char*
CApplyJournal::ActionToString( TAction action )
{GUCEF_TRACE;

    switch ( action )
    {
        case ACTION_MOVE:               return "move";
        case ACTION_DELETE:             return "delete";
        case ACTION_PLACE:              return "place";
        case ACTION_SET_ATTRIBUTES:     return "setAttributes";
        case ACTION_RETIRE_CURRENT:     return "retireCurrent";
        case ACTION_ACTIVATE_STAGE:     return "activateStage";
        default:                        return "unknown";
    }
}

/*-------------------------------------------------------------------------*/

bool
CApplyJournal::StringToAction( const CORE::CString& text, TAction& action )
{GUCEF_TRACE;

    const TAction all[] = { ACTION_MOVE, ACTION_DELETE, ACTION_PLACE, ACTION_SET_ATTRIBUTES, ACTION_RETIRE_CURRENT, ACTION_ACTIVATE_STAGE };
    for ( UInt32 i=0; i<sizeof( all ) / sizeof( all[ 0 ] ); ++i )
    {
        if ( text == ActionToString( all[ i ] ) )
        {
            action = all[ i ];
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

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

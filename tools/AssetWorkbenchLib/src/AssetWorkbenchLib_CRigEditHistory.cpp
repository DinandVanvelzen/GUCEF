/*
 *  AssetWorkbenchLib: the operations of a rig edit session, with undo and redo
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

#ifndef ASSETCONVERTERLIB_CRIGEDITAPPLIER_H
#include "AssetConverterLib_CRigEditApplier.h"
#define ASSETCONVERTERLIB_CRIGEDITAPPLIER_H
#endif /* ASSETCONVERTERLIB_CRIGEDITAPPLIER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#include "AssetWorkbenchLib_CRigEditHistory.h"

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CRigEditHistory::UserAuthor = "user";
const CORE::CString CRigEditHistory::AgentAuthorPrefix = "agent:";

/*-------------------------------------------------------------------------*/

namespace {

MT::CTAtomic< UInt32 > g_stepSerial( 0 );

UInt64
NextSerial( void )
{
    return (UInt64) ++g_stepSerial;
}

}

/*-------------------------------------------------------------------------*/

CRigEditHistory::CRigEditHistory( void )
    : m_base()
    , m_header()
    , m_sets( GUCEF_DATATYPE_OBJECT )
    , m_checkFingerprints( true )
    , m_operations()
    , m_authors()
    , m_serials()
    , m_checkpoints()
    , m_cursor( 0 )
    , m_savedCursor( 0 )
    , m_savedValid( true )
    , m_lastReapplied( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigEditHistory::~CRigEditHistory()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigEditHistory::Clear( void )
{GUCEF_TRACE;

    m_base = ASSETCONVERTER::CAssetScene();
    m_header.Clear();
    m_sets = CORE::CDataNode( GUCEF_DATATYPE_OBJECT );
    m_sets.SetName( "weightSets" );
    m_checkFingerprints = true;
    m_operations.clear();
    m_authors.clear();
    m_serials.clear();
    m_checkpoints.clear();
    m_cursor = 0;
    m_savedCursor = 0;
    m_savedValid = true;
    m_lastReapplied = 0;
}

/*-------------------------------------------------------------------------*/

void
CRigEditHistory::Capture( const ASSETCONVERTER::CAssetScene& scene, UInt32 cursor, SRigState& state )
{GUCEF_TRACE;

    state.nodes = scene.m_nodes;
    state.rootNodes = scene.m_rootNodes;
    state.skins = scene.m_skins;
    state.joints.clear();
    state.weights.clear();
    state.influences.clear();
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size(); ++s )
        {
            const ASSETCONVERTER::CAssetSubMesh& subMesh = scene.m_meshes[ m ].subMeshes[ s ];
            state.joints.push_back( subMesh.m_joints );
            state.weights.push_back( subMesh.m_weights );
            state.influences.push_back( subMesh.m_influencesPerVertex );
        }
    }
    state.rig = scene.m_rig;
    state.cursor = cursor;
}

/*-------------------------------------------------------------------------*/

void
CRigEditHistory::Restore( const SRigState& state, ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    scene.m_nodes = state.nodes;
    scene.m_rootNodes = state.rootNodes;
    scene.m_skins = state.skins;
    size_t k = 0;
    for ( size_t m=0; m<scene.m_meshes.size(); ++m )
    {
        for ( size_t s=0; s<scene.m_meshes[ m ].subMeshes.size() && k<state.joints.size(); ++s, ++k )
        {
            ASSETCONVERTER::CAssetSubMesh& subMesh = scene.m_meshes[ m ].subMeshes[ s ];
            subMesh.m_joints = state.joints[ k ];
            subMesh.m_weights = state.weights[ k ];
            subMesh.m_influencesPerVertex = state.influences[ k ];
        }
    }
    scene.m_rig = state.rig;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::Reset( const ASSETCONVERTER::CAssetScene& base, const ASSETCONVERTER::CRigEditDocument& document, ASSETCONVERTER::CAssetScene& scene, CORE::CString& problem )
{GUCEF_TRACE;

    Clear();
    m_base = base;
    // the header: the document without its operations
    CORE::CDataNode header( document.GetTree() );
    header.DelChild( "operations" );
    header.AddChild( "operations", GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNode* sets = document.GetTree().FindChild( "weightSets" );
    if ( GUCEF_NULL != sets )
        m_sets = *sets;
    header.DelChild( "weightSets" );
    header.AddChild( "weightSets", GUCEF_DATATYPE_OBJECT );
    if ( !m_header.SetTree( header, problem ) )
    {
        Clear();
        return false;
    }
    for ( UInt32 i=0; i<document.GetOperationCount(); ++i )
    {
        m_operations.push_back( *document.GetOperation( i ) );
        m_authors.push_back( UserAuthor );
        m_serials.push_back( NextSerial() );
    }
    // the geometry of the source does not change in a session: fingerprints that match the base once need not be taken again
    // by every application (on a big mesh they take longer than the application itself)
    m_checkFingerprints = !MatchesFingerprints( m_header, m_base );

    scene = m_base;
    SRigState start;
    Capture( scene, 0, start );
    m_checkpoints.push_back( start );
    // the operations of the document apply, those the applier skips included: the document is applied as the converter applies it
    CORE::CString message;
    // a range never ends inside a group: one applier applies a group, as at its commit
    UInt32 i = 0;
    while ( i < (UInt32) m_operations.size() )
    {
        UInt32 end = i + CheckpointInterval < (UInt32) m_operations.size() ? i + CheckpointInterval : (UInt32) m_operations.size();
        bool large = false;
        for ( UInt32 o=i; o<end && !large; ++o )
        {
            if ( IsLargeOperation( o ) )
            {
                large = true;
                end = o + 1;
            }
        }
        while ( !IsStepBoundary( end ) )
            ++end;
        ApplyRange( i, end, scene, message );
        if ( end < (UInt32) m_operations.size() || large )
        {
            SRigState state;
            Capture( scene, end, state );
            m_checkpoints.push_back( state );
        }
        i = end;
    }
    m_cursor = (UInt32) m_operations.size();
    m_savedCursor = m_cursor;
    m_savedValid = true;
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::ApplyRange( UInt32 from, UInt32 to, ASSETCONVERTER::CAssetScene& scene, CORE::CString& message ) const
{GUCEF_TRACE;

    if ( from >= to )
        return true;
    // a document of just these operations and the weight sets they name
    ASSETCONVERTER::CRigEditDocument document;
    CORE::CDataNode tree( m_header.GetTree() );
    BuildTree( from, to, tree );
    CORE::CDataNode* base = m_checkFingerprints ? GUCEF_NULL : tree.FindChild( "base" );
    if ( GUCEF_NULL != base )
        base->DelChild( "subMeshes" );
    CORE::CString problem;
    if ( !document.SetTree( tree, problem ) )
    {
        message = problem;
        return false;
    }
    ASSETCONVERTER::CConversionReport report;
    report.SelectAsset( "rigedit" );
    ASSETCONVERTER::CRigEditApplier applier;
    if ( !applier.Begin( document, scene, report ) )
    {
        message = "the document cannot be applied to the scene";
        return false;
    }
    bool all = true;
    for ( UInt32 i=0; i<document.GetOperationCount(); ++i )
        all = applier.ApplyOperation( *document.GetOperation( i ) ) && all;
    applier.Finish();
    if ( !all )
    {
        const CORE::CDataNode& outcomes = applier.GetOutcomes();
        for ( const CORE::CDataNode* outcome = outcomes.GetFirstChild(); GUCEF_NULL != outcome; outcome = outcome->GetNext() )
            if ( "skipped" == outcome->GetAttributeValueOrChildValueByName( "outcome" ).AsString() )
                message = outcome->GetAttributeValueOrChildValueByName( "message" ).AsString();
    }
    return all;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditHistory::GetNextId( void ) const
{GUCEF_TRACE;

    UInt32 next = 1;
    for ( size_t i=0; i<m_operations.size(); ++i )
    {
        const UInt32 id = m_operations[ i ].GetAttributeValueOrChildValueByName( "id" ).AsUInt32( 0 );
        if ( id >= next )
            next = id + 1;
    }
    return next;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::IsStepBoundary( UInt32 cursor ) const
{GUCEF_TRACE;

    if ( 0 == cursor || cursor >= (UInt32) m_operations.size() )
        return true;
    const CORE::CString before = m_operations[ cursor - 1 ].GetAttributeValueOrChildValueByName( "group" ).AsString();
    if ( before.IsNULLOrEmpty() )
        return true;
    return before != m_operations[ cursor ].GetAttributeValueOrChildValueByName( "group" ).AsString();
}

/*-------------------------------------------------------------------------*/

size_t
CRigEditHistory::FindCheckpoint( UInt32 cursor ) const
{GUCEF_TRACE;

    size_t best = 0;
    for ( size_t i=0; i<m_checkpoints.size(); ++i )
        if ( m_checkpoints[ i ].cursor <= cursor && m_checkpoints[ i ].cursor >= m_checkpoints[ best ].cursor )
            best = i;
    return best;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::IsLargeOperation( UInt32 index ) const
{GUCEF_TRACE;

    const CORE::CString key = m_operations[ index ].GetAttributeValueOrChildValueByName( "result" ).AsString();
    if ( key.IsNULLOrEmpty() )
        return false;
    const CORE::CDataNode* set = m_sets.FindChild( key );
    // the vertices are base64 text of four bytes each: more than five characters per vertex
    return GUCEF_NULL != set && set->GetAttributeValueOrChildValueByName( "vertices" ).AsString().ByteSize() > (UInt32) LargeStepVertices * 5;
}

/*-------------------------------------------------------------------------*/

void
CRigEditHistory::DropCheckpointsAfter( UInt32 cursor )
{GUCEF_TRACE;

    while ( m_checkpoints.size() > 1 && m_checkpoints.back().cursor > cursor )
        m_checkpoints.pop_back();
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::Commit( const CORE::CDataNode& operation, ASSETCONVERTER::CAssetScene& scene, CORE::CString& message, const CORE::CString& author )
{GUCEF_TRACE;

    TOperationVector operations;
    operations.push_back( operation );
    return CommitGroup( operations, TWeightSetPtrVector(), scene, message, author );
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::CommitGroup( const TOperationVector& operations, const TWeightSetPtrVector& weightSets, ASSETCONVERTER::CAssetScene& scene, CORE::CString& message,
                              const CORE::CString& author )
{GUCEF_TRACE;

    message.Clear();
    if ( m_checkpoints.empty() )
    {
        message = "there is no rig edit session";
        return false;
    }
    if ( operations.empty() )
    {
        message = "there is no operation";
        return false;
    }
    if ( !weightSets.empty() && weightSets.size() != operations.size() )
    {
        message = "the weight sets do not match the operations";
        return false;
    }
    // what was undone goes: a new operation after an undo drops the operations after the cursor
    if ( m_cursor < (UInt32) m_operations.size() )
    {
        for ( size_t i=m_cursor; i<m_operations.size(); ++i )
        {
            const CORE::CString result = m_operations[ i ].GetAttributeValueOrChildValueByName( "result" ).AsString();
            if ( !result.IsNULLOrEmpty() )
                m_sets.DelChild( result );
        }
        m_operations.resize( m_cursor );
        m_authors.resize( m_cursor );
        m_serials.resize( m_cursor );
        DropCheckpointsAfter( m_cursor );
        if ( m_savedCursor > m_cursor )
            m_savedValid = false;
    }
    const UInt32 firstId = GetNextId();
    CORE::CString::StringVector addedSets;
    for ( size_t i=0; i<operations.size(); ++i )
    {
        CORE::CDataNode op( operations[ i ] );
        const UInt32 id = firstId + (UInt32) i;
        op.SetAttribute( "id", id );
        if ( operations.size() > 1 )
            op.SetAttribute( "group", firstId );
        if ( !weightSets.empty() && GUCEF_NULL != weightSets[ i ] )
        {
            const CORE::CString key = "w" + CORE::UInt32ToString( id );
            m_sets.DelChild( key );
            weightSets[ i ]->Serialize( *m_sets.AddChild( key, GUCEF_DATATYPE_OBJECT ) );
            addedSets.push_back( key );
            op.SetAttribute( "result", key );
        }
        m_operations.push_back( op );
        m_authors.push_back( author.IsNULLOrEmpty() ? UserAuthor : author );
        m_serials.push_back( NextSerial() );
    }
    const UInt32 count = (UInt32) operations.size();
    if ( !ApplyRange( m_cursor, m_cursor + count, scene, message ) )
    {
        // the applier can have changed the scene part way: back to the state at the cursor from the nearest checkpoint
        m_operations.resize( m_cursor );
        m_authors.resize( m_cursor );
        m_serials.resize( m_cursor );
        for ( size_t i=0; i<addedSets.size(); ++i )
            m_sets.DelChild( addedSets[ i ] );
        MoveTo( m_cursor, scene );
        if ( message.IsNULLOrEmpty() )
            message = "the operation was skipped";
        return false;
    }
    m_cursor += count;
    bool large = false;
    for ( UInt32 i=m_cursor - count; i<m_cursor && !large; ++i )
        large = IsLargeOperation( i );
    if ( large || m_cursor - m_checkpoints[ FindCheckpoint( m_cursor ) ].cursor >= CheckpointInterval )
    {
        SRigState checkpoint;
        Capture( scene, m_cursor, checkpoint );
        m_checkpoints.push_back( checkpoint );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::JoinSteps( UInt64 firstSerial )
{GUCEF_TRACE;

    UInt32 first = 0;
    while ( first < m_cursor && m_serials[ first ] != firstSerial )
        ++first;
    if ( first >= m_cursor || !IsStepBoundary( first ) )
        return false;
    for ( UInt32 i=first + 1; i<m_cursor; ++i )
        if ( m_authors[ i ] != m_authors[ first ] )
            return false;
    if ( first + 1 == m_cursor )
        return true;
    const UInt32 group = m_operations[ first ].GetAttributeValueOrChildValueByName( "id" ).AsUInt32( 0 );
    for ( UInt32 i=first; i<m_cursor; ++i )
        m_operations[ i ].SetAttribute( "group", group );
    // a checkpoint inside the step is no state an undo or redo can stop at
    size_t kept = 0;
    for ( size_t c=0; c<m_checkpoints.size(); ++c )
    {
        if ( m_checkpoints[ c ].cursor > first && m_checkpoints[ c ].cursor < m_cursor )
            continue;
        if ( kept != c )
            m_checkpoints[ kept ] = m_checkpoints[ c ];
        ++kept;
    }
    m_checkpoints.resize( kept );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditHistory::MoveTo( UInt32 cursor, ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    // the nearest checkpoint at or before the cursor, then the operations after it
    const size_t best = FindCheckpoint( cursor );
    Restore( m_checkpoints[ best ], scene );
    CORE::CString message;
    ApplyRange( m_checkpoints[ best ].cursor, cursor, scene, message );
    m_lastReapplied = cursor - m_checkpoints[ best ].cursor;
    // a checkpoint for the state reached by a redo past an interval
    if ( 0 == cursor % CheckpointInterval && cursor > 0 && m_checkpoints[ best ].cursor != cursor && IsStepBoundary( cursor ) )
    {
        SRigState checkpoint;
        Capture( scene, cursor, checkpoint );
        m_checkpoints.push_back( checkpoint );
    }
    m_cursor = cursor;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::Undo( ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    if ( !CanUndo() )
        return false;
    // a group goes back whole
    UInt32 cursor = m_cursor - 1;
    while ( !IsStepBoundary( cursor ) )
        --cursor;
    MoveTo( cursor, scene );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::Redo( ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    if ( !CanRedo() )
        return false;
    UInt32 cursor = m_cursor + 1;
    while ( !IsStepBoundary( cursor ) )
        ++cursor;
    MoveTo( cursor, scene );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::CanUndo( void ) const
{GUCEF_TRACE;

    return m_cursor > 0 && !m_checkpoints.empty();
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::CanRedo( void ) const
{GUCEF_TRACE;

    return m_cursor < (UInt32) m_operations.size() && !m_checkpoints.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditHistory::GetCursor( void ) const
{GUCEF_TRACE;

    return m_cursor;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditHistory::GetOperationCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_operations.size();
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
CRigEditHistory::GetOperation( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_operations.size() ? &m_operations[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditHistory::GetAuthor( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_authors.size() ? m_authors[ index ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt64
CRigEditHistory::GetSerial( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_serials.size() ? m_serials[ index ] : 0;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::IsApplied( UInt64 serial ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_cursor && i<(UInt32) m_serials.size(); ++i )
        if ( m_serials[ i ] == serial )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditHistory::GetUndoAuthor( void ) const
{GUCEF_TRACE;

    return CanUndo() ? GetAuthor( m_cursor - 1 ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRigEditHistory::GetRedoAuthor( void ) const
{GUCEF_TRACE;

    return CanRedo() ? GetAuthor( m_cursor ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::IsAgentAuthor( const CORE::CString& author )
{GUCEF_TRACE;

    return author.StartsWith( AgentAuthorPrefix );
}

/*-------------------------------------------------------------------------*/

void
CRigEditHistory::GetDocument( ASSETCONVERTER::CRigEditDocument& document ) const
{GUCEF_TRACE;

    // the operations that apply, and only the weight sets they name
    CORE::CDataNode tree( m_header.GetTree() );
    BuildTree( 0, m_cursor, tree );
    CORE::CString problem;
    if ( !document.SetTree( tree, problem ) )
        document = m_header;
}

/*-------------------------------------------------------------------------*/

void
CRigEditHistory::MarkSaved( void )
{GUCEF_TRACE;

    m_savedCursor = m_cursor;
    m_savedValid = true;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::IsModified( void ) const
{GUCEF_TRACE;

    return !m_savedValid || m_savedCursor != m_cursor;
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditHistory::GetCheckpointCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_checkpoints.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CRigEditHistory::GetLastReapplyCount( void ) const
{GUCEF_TRACE;

    return m_lastReapplied;
}

/*-------------------------------------------------------------------------*/

const ASSETCONVERTER::CAssetScene&
CRigEditHistory::GetBaseScene( void ) const
{GUCEF_TRACE;

    return m_base;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::MatchesFingerprints( const ASSETCONVERTER::CRigEditDocument& header, const ASSETCONVERTER::CAssetScene& scene )
{GUCEF_TRACE;

    const CORE::CDataNode* base = header.GetBase();
    const CORE::CDataNode* subMeshes = GUCEF_NULL != base ? base->FindChild( "subMeshes" ) : GUCEF_NULL;
    if ( GUCEF_NULL == subMeshes )
        return true;
    for ( const CORE::CDataNode* entry = subMeshes->GetFirstChild(); GUCEF_NULL != entry; entry = entry->GetNext() )
    {
        const UInt32 mesh = entry->GetAttributeValueOrChildValueByName( "mesh" ).AsUInt32( 0 );
        const UInt32 subMesh = entry->GetAttributeValueOrChildValueByName( "subMesh" ).AsUInt32( 0 );
        if ( mesh >= (UInt32) scene.m_meshes.size() || subMesh >= (UInt32) scene.m_meshes[ mesh ].subMeshes.size() )
            return false;
        const ASSETCONVERTER::CAssetSubMesh& current = scene.m_meshes[ mesh ].subMeshes[ subMesh ];
        const CORE::CString hash = entry->GetAttributeValueOrChildValueByName( "positionHash" ).AsString();
        if ( current.GetVertexCount() != entry->GetAttributeValueOrChildValueByName( "vertexCount" ).AsUInt32( 0 ) ||
             ( !hash.IsNULLOrEmpty() && hash != ASSETCONVERTER::CRigEditDocument::ComputePositionHash( current ) ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditHistory::BuildTree( UInt32 from, UInt32 to, CORE::CDataNode& tree ) const
{GUCEF_TRACE;

    CORE::CDataNode* operations = tree.FindOrAddChild( "operations", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* sets = tree.FindOrAddChild( "weightSets", GUCEF_DATATYPE_OBJECT );
    for ( UInt32 i=from; i<to && i<(UInt32) m_operations.size(); ++i )
    {
        operations->AddChild( m_operations[ i ] );
        const CORE::CString result = m_operations[ i ].GetAttributeValueOrChildValueByName( "result" ).AsString();
        if ( result.IsNULLOrEmpty() || GUCEF_NULL != sets->FindChild( result ) )
            continue;
        const CORE::CDataNode* set = m_sets.FindChild( result );
        if ( GUCEF_NULL != set )
            sets->AddChild( *set );
    }
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::IsWeightOperation( const CORE::CDataNode& operation )
{GUCEF_TRACE;

    const CORE::CString kind = operation.GetAttributeValueOrChildValueByName( "op" ).AsString();
    return kind == ASSETCONVERTER::CRigEditDocument::OpAutoWeights || kind == ASSETCONVERTER::CRigEditDocument::OpPaintWeights ||
           kind == ASSETCONVERTER::CRigEditDocument::OpSetWeights;
}

/*-------------------------------------------------------------------------*/

bool
CRigEditHistory::Compact( ASSETCONVERTER::CRigEditDocument& document, UInt32& mergedAway, CORE::CString& problem )
{GUCEF_TRACE;

    mergedAway = 0;
    const UInt32 count = document.GetOperationCount();
    CORE::CDataNode tree( document.GetTree() );
    tree.DelChild( "operations" );
    tree.DelChild( "weightSets" );
    CORE::CDataNode* operations = tree.AddChild( "operations", GUCEF_DATATYPE_ARRAY );
    CORE::CDataNode* sets = tree.AddChild( "weightSets", GUCEF_DATATYPE_OBJECT );

    typedef GUCEF::vector< ASSETCONVERTER::CRigEditWeightSet > TSetVector;
    typedef GUCEF::vector< CORE::CString::StringVector > TKeyVector;

    UInt32 i = 0;
    while ( i < count )
    {
        const CORE::CDataNode& first = *document.GetOperation( i );
        UInt32 end = i + 1;
        if ( IsWeightOperation( first ) )
            while ( end < count && IsWeightOperation( *document.GetOperation( end ) ) )
                ++end;
        // the operations of the run by submesh, in the order the submeshes appear
        GUCEF::vector< TUInt32Pair > subMeshes;
        GUCEF::vector< GUCEF::vector< UInt32 > > members;
        GUCEF::vector< TSetVector > read;
        for ( UInt32 o=i; o<end; ++o )
        {
            const CORE::CDataNode& op = *document.GetOperation( o );
            ASSETCONVERTER::CRigEditWeightSet set;
            const CORE::CString key = op.GetAttributeValueOrChildValueByName( "result" ).AsString();
            if ( end - i < 2 )
                break;
            if ( !document.GetWeightSet( key, set, problem ) )
                return false;
            size_t m = 0;
            while ( m < subMeshes.size() && !( subMeshes[ m ].first == set.mesh && subMeshes[ m ].second == set.subMesh ) )
                ++m;
            if ( m == subMeshes.size() )
            {
                subMeshes.push_back( TUInt32Pair( set.mesh, set.subMesh ) );
                members.push_back( GUCEF::vector< UInt32 >() );
                read.push_back( TSetVector() );
            }
            members[ m ].push_back( o );
            read[ m ].push_back( set );
        }
        if ( end - i < 2 )
        {
            // an operation on its own stays as it is
            for ( UInt32 o=i; o<end; ++o )
            {
                const CORE::CDataNode& op = *document.GetOperation( o );
                operations->AddChild( op );
                const CORE::CString key = op.GetAttributeValueOrChildValueByName( "result" ).AsString();
                const CORE::CDataNode* source = key.IsNULLOrEmpty() ? GUCEF_NULL : document.GetTree().FindChild( "weightSets" );
                source = GUCEF_NULL == source ? GUCEF_NULL : source->FindChild( key );
                if ( GUCEF_NULL != source && GUCEF_NULL == sets->FindChild( key ) )
                    sets->AddChild( *source );
            }
            i = end;
            continue;
        }
        for ( size_t m=0; m<subMeshes.size(); ++m )
        {
            const CORE::CDataNode& op = *document.GetOperation( members[ m ][ 0 ] );
            const CORE::CString key = op.GetAttributeValueOrChildValueByName( "result" ).AsString();
            if ( 1 == members[ m ].size() )
            {
                operations->AddChild( op );
                read[ m ][ 0 ].Serialize( *sets->AddChild( key, GUCEF_DATATYPE_OBJECT ) );
                continue;
            }
            ASSETCONVERTER::CRigEditWeightSet merged;
            MergeWeightSets( read[ m ], merged );
            CORE::CDataNode result( GUCEF_DATATYPE_OBJECT );
            result.SetName( op.GetName() );
            result.SetAttribute( "id", op.GetAttributeValueOrChildValueByName( "id" ).AsString() );
            result.SetAttribute( "op", ASSETCONVERTER::CRigEditDocument::OpSetWeights );
            const CORE::CString group = op.GetAttributeValueOrChildValueByName( "group" ).AsString();
            if ( !group.IsNULLOrEmpty() )
                result.SetAttribute( "group", group );
            result.SetAttribute( "result", key );
            operations->AddChild( result );
            merged.Serialize( *sets->AddChild( key, GUCEF_DATATYPE_OBJECT ) );
            mergedAway += (UInt32) members[ m ].size() - 1;
        }
        i = end;
    }
    if ( 0 == mergedAway )
        return true;
    ASSETCONVERTER::CRigEditDocument compacted;
    if ( !compacted.SetTree( tree, problem ) )
    {
        mergedAway = 0;
        return false;
    }
    document = compacted;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigEditHistory::MergeWeightSets( const GUCEF::vector< ASSETCONVERTER::CRigEditWeightSet >& sets, ASSETCONVERTER::CRigEditWeightSet& merged )
{GUCEF_TRACE;

    // per vertex: the set and the place in it that has its last values
    typedef GUCEF::map< UInt32, TUInt32Pair > TLastMap;
    TLastMap last;
    UInt32 influences = 0;
    bool positions = true;
    for ( size_t s=0; s<sets.size(); ++s )
    {
        for ( size_t v=0; v<sets[ s ].vertices.size(); ++v )
            last[ sets[ s ].vertices[ v ] ] = TUInt32Pair( (UInt32) s, (UInt32) v );
        influences = sets[ s ].influences > influences ? sets[ s ].influences : influences;
        positions = positions && sets[ s ].HasPositions();
    }
    merged = ASSETCONVERTER::CRigEditWeightSet();
    merged.mesh = sets[ 0 ].mesh;
    merged.subMesh = sets[ 0 ].subMesh;
    merged.influences = influences;
    GUCEF::map< CORE::CString, UInt16 > table;
    for ( TLastMap::const_iterator i=last.begin(); i!=last.end(); ++i )
    {
        const ASSETCONVERTER::CRigEditWeightSet& source = sets[ i->second.first ];
        const size_t at = i->second.second;
        merged.vertices.push_back( i->first );
        for ( UInt32 k=0; k<influences; ++k )
        {
            if ( k >= source.influences || !( source.weights[ at * source.influences + k ] > 0.0f ) )
            {
                merged.joints.push_back( 0 );
                merged.weights.push_back( 0.0f );
                continue;
            }
            const CORE::CString& bone = source.boneTable[ source.joints[ at * source.influences + k ] ];
            GUCEF::map< CORE::CString, UInt16 >::const_iterator known = table.find( bone );
            UInt16 index = 0;
            if ( known == table.end() )
            {
                index = (UInt16) merged.boneTable.size();
                merged.boneTable.push_back( bone );
                table[ bone ] = index;
            }
            else
                index = known->second;
            merged.joints.push_back( index );
            merged.weights.push_back( source.weights[ at * source.influences + k ] );
        }
        if ( positions )
            merged.positions.insert( merged.positions.end(), source.positions.begin() + at * 3, source.positions.begin() + at * 3 + 3 );
    }
    // a set whose vertices carry no weight at all still names a bone
    if ( merged.boneTable.empty() && !sets[ 0 ].boneTable.empty() )
        merged.boneTable.push_back( sets[ 0 ].boneTable[ 0 ] );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

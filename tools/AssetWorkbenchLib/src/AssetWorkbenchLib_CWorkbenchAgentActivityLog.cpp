/*
 *  AssetWorkbenchLib: the calls of agents as the person sees them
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#include "AssetWorkbenchLib_CWorkbenchAgentActivityLog.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Text( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

CORE::CString
CleanText( const CORE::CDataNode& node, const char* name )
{
    return CWorkbenchAgentActivityLog::CleanName( Text( node, name ) );
}

/** The entries of a list of names, cleaned; at most 'limit' */
CORE::CString::StringVector
Names( const CORE::CDataNode& node, const char* name, UInt32 limit = 64 )
{
    CORE::CString::StringVector names;
    const CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL == list )
        return names;
    for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd() && names.size() < limit; ++i )
        names.push_back( CWorkbenchAgentActivityLog::CleanName( (*i)->GetValue().AsString( CORE::CString::Empty, true ) ) );
    return names;
}

CORE::CString
Join( const CORE::CString::StringVector& names, size_t limit = 6 )
{
    CORE::CString text;
    for ( size_t i=0; i<names.size() && i<limit; ++i )
        text += ( 0 == i ? CORE::CString::Empty : CORE::CString( ", " ) ) + names[ i ];
    if ( names.size() > limit )
        text += " and " + CORE::UInt32ToString( (UInt32) ( names.size() - limit ) ) + " more";
    return text;
}

void
Touched( CWorkbenchAgentActivityLog::SEntry* entry, const CORE::CString& joint )
{
    if ( GUCEF_NULL == entry || joint.IsNULLOrEmpty() )
        return;
    for ( size_t i=0; i<entry->joints.size(); ++i )
        if ( entry->joints[ i ] == joint )
            return;
    if ( entry->joints.size() < 64 )
        entry->joints.push_back( joint );
}

CORE::CString
DescribeRigOperation( const CORE::CDataNode& operation, CWorkbenchAgentActivityLog::SEntry* entry )
{
    const CORE::CString op = Text( operation, "op" );
    if ( "add_bone" == op )
    {
        Touched( entry, CleanText( operation, "name" ) );
        return "add bone " + CleanText( operation, "name" ) + " under " + CleanText( operation, "parent" );
    }
    if ( "add_chain" == op )
    {
        const CORE::CString name = CleanText( operation, "name" );
        const UInt32 count = operation.GetAttributeValueOrChildValueByName( "count" ).AsUInt32( 0, true );
        for ( UInt32 i=1; i<=count && i<=32; ++i )
            Touched( entry, name + ( i < 10 ? "_0" : "_" ) + CORE::UInt32ToString( i ) );
        return "add chain " + name + " (" + CORE::UInt32ToString( count ) + " bones from " + CleanText( operation, "from" ) + ")" +
               ( operation.GetAttributeValueOrChildValueByName( "autoWeights" ).AsBool( true, true ) ? CORE::CString( " with automatic weights" ) : CORE::CString::Empty );
    }
    if ( "insert_bone" == op )
    {
        Touched( entry, CleanText( operation, "bone" ) );
        return "split bone " + CleanText( operation, "bone" );
    }
    if ( "delete_bone" == op )
        return "delete bone " + CleanText( operation, "bone" );
    if ( "rename_bone" == op )
    {
        Touched( entry, CleanText( operation, "to" ) );
        return "rename bone " + CleanText( operation, "from" ) + " to " + CleanText( operation, "to" );
    }
    if ( "reparent_bone" == op )
    {
        Touched( entry, CleanText( operation, "bone" ) );
        const CORE::CString parent = CleanText( operation, "parent" );
        return "move bone " + CleanText( operation, "bone" ) + ( parent.IsNULLOrEmpty() ? CORE::CString( " to the root" ) : " under " + parent );
    }
    if ( "set_bind" == op )
    {
        Touched( entry, CleanText( operation, "bone" ) );
        return "change the bind pose of " + CleanText( operation, "bone" );
    }
    if ( "set_role" == op )
    {
        Touched( entry, CleanText( operation, "bone" ) );
        return "set the role of " + CleanText( operation, "bone" ) + " to " + CleanText( operation, "role" );
    }
    if ( "mirror" == op )
    {
        const CORE::CString::StringVector bones = Names( operation, "bones" );
        for ( size_t i=0; i<bones.size(); ++i )
            Touched( entry, bones[ i ] );
        return "mirror " + Join( bones );
    }
    if ( "auto_weights" == op )
    {
        const CORE::CString::StringVector bones = Names( operation, "targets" );
        for ( size_t i=0; i<bones.size(); ++i )
            Touched( entry, bones[ i ] );
        return "automatic weights for " + Join( bones );
    }
    return CWorkbenchAgentActivityLog::CleanName( op );
}

CORE::CString
Change( const CORE::CString& tool, const CORE::CDataNode& arguments, CWorkbenchAgentActivityLog::SEntry* entry )
{
    if ( "rig_edit" == tool )
    {
        CORE::CString text;
        const CORE::CDataNode* operations = arguments.FindChild( "operations" );
        UInt32 shown = 0, total = 0;
        if ( GUCEF_NULL != operations )
        {
            for ( CORE::CDataNode::const_iterator i = operations->ConstBegin(); i != operations->ConstEnd(); ++i, ++total )
            {
                const CORE::CString line = DescribeRigOperation( *(*i), entry );
                if ( shown >= 8 )
                    continue;
                text += ( 0 == shown ? CORE::CString::Empty : CORE::CString( "; " ) ) + line;
                ++shown;
            }
        }
        if ( total > shown )
            text += "; and " + CORE::UInt32ToString( total - shown ) + " more";
        if ( GUCEF_NULL != entry )
            entry->mode = "rigging";
        return text;
    }
    if ( "rig_undo" == tool || "rig_redo" == tool )
    {
        if ( GUCEF_NULL != entry )
            entry->mode = "rigging";
        const UInt32 steps = arguments.GetAttributeValueOrChildValueByName( "steps" ).AsUInt32( 1, true );
        return CORE::CString( "rig_undo" == tool ? "undo " : "redo " ) + CORE::UInt32ToString( steps ) + ( 1 == steps ? " rig step" : " rig steps" );
    }
    if ( "rig_save" == tool )
        return "save the rig edits to the working copy";
    if ( "rig_mapping_set" == tool )
    {
        CORE::CString::StringVector roles;
        const CORE::CDataNode* entries = arguments.FindChild( "entries" );
        if ( GUCEF_NULL != entries )
        {
            for ( CORE::CDataNode::const_iterator i = entries->ConstBegin(); i != entries->ConstEnd() && roles.size() < 64; ++i )
            {
                roles.push_back( CleanText( *(*i), "role" ) + " = " + CleanText( *(*i), "bone" ) );
                Touched( entry, CleanText( *(*i), "bone" ) );
            }
        }
        if ( GUCEF_NULL != entry )
            entry->mode = "animator";
        CORE::CString text = arguments.GetAttributeValueOrChildValueByName( "acceptProposal" ).AsBool( false, true ) ? CORE::CString( "use the proposed rig mapping" ) : CORE::CString( "change the rig mapping" );
        if ( !roles.empty() )
            text += ": " + Join( roles );
        if ( arguments.GetAttributeValueOrChildValueByName( "save" ).AsBool( false, true ) )
            text += "; save it to the working copy";
        return text;
    }
    if ( "clip_generate" == tool || "clip_retarget" == tool || "clip_edit" == tool || "clip_save" == tool )
    {
        if ( GUCEF_NULL != entry )
        {
            entry->mode = "animator";
            entry->clip = "authored";
        }
        if ( "clip_generate" == tool )
            return "make a new draft clip with the generator " + CleanText( arguments, "generator" );
        if ( "clip_retarget" == tool )
            return "make a new draft clip from " + CleanText( arguments, "clip" );
        if ( "clip_save" == tool )
            return "save the draft clip " + CleanText( arguments, "name" ) + " to the clip library of the working copy";
        CORE::CString::StringVector commands;
        const CORE::CDataNode* list = arguments.FindChild( "commands" );
        if ( GUCEF_NULL != list )
        {
            for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd() && commands.size() < 64; ++i )
            {
                const CORE::CString bone = CleanText( *(*i), "bone" );
                commands.push_back( CleanText( *(*i), "op" ) + ( bone.IsNULLOrEmpty() ? CORE::CString::Empty : " " + bone ) );
                Touched( entry, bone );
            }
        }
        return "edit the draft clip: " + Join( commands );
    }
    if ( "asset_open" == tool )
    {
        const CORE::CString id = CleanText( arguments, "storeAssetId" );
        return "open the store asset " + ( id.IsNULLOrEmpty() ? CleanText( arguments, "assetPath" ) + " of the pack " + CleanText( arguments, "storePackId" ) : id );
    }
    if ( "mesh_reduce" == tool )
        return "reduce the triangles of the open model";
    if ( "mode_set" == tool )
    {
        if ( GUCEF_NULL != entry )
            entry->mode = CleanText( arguments, "mode" );
        return "switch to the mode " + CleanText( arguments, "mode" );
    }
    if ( "selection_set" == tool )
    {
        const CORE::CString::StringVector joints = Names( arguments, "joints" );
        for ( size_t i=0; i<joints.size(); ++i )
            Touched( entry, joints[ i ] );
        const CORE::CString clip = CleanText( arguments, "clip" );
        if ( GUCEF_NULL != entry && !clip.IsNULLOrEmpty() )
            entry->clip = Text( arguments, "clip" );
        CORE::CString text = joints.empty() ? CORE::CString( "change the selection" ) : "select " + Join( joints );
        if ( !clip.IsNULLOrEmpty() )
            text += "; show the clip " + clip;
        return text;
    }
    if ( "changes_discard" == tool )
        return "discard changes of the working copy of " + CleanText( arguments, "storeAssetId" );
    if ( "changes_rebase" == tool && arguments.GetAttributeValueOrChildValueByName( "apply" ).AsBool( false, true ) )
        return "rebase the working copy of " + CleanText( arguments, "storeAssetId" );
    if ( "revision_publish" == tool && arguments.GetAttributeValueOrChildValueByName( "apply" ).AsBool( false, true ) )
        return "publish new revisions";
    return CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchAgentActivityLog::SEntry::SEntry( void )
    : serial( 0 )
    , timeUtc()
    , key()
    , clientName()
    , tool()
    , arguments()
    , outcome()
    , change()
    , durationMs( 0 )
    , running( false )
    , failed( false )
    , mode()
    , joints()
    , clip()
    , assetPath()
    , rigStep( 0 )
    , clipStep( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentActivityLog::SEntry::CanShow( void ) const
{GUCEF_TRACE;

    return !joints.empty() || !clip.IsNULLOrEmpty() || !mode.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAgentActivityLog::SEntry::CanUndo( void ) const
{GUCEF_TRACE;

    return 0 != rigStep || 0 != clipStep;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentActivityLog::CWorkbenchAgentActivityLog( void )
    : m_entries()
    , m_nextSerial( 0 )
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentActivityLog::~CWorkbenchAgentActivityLog()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentActivityLog::MakeKey( UInt64 channelId, const CORE::CString& requestId )
{GUCEF_TRACE;

    return CORE::ToString( channelId ) + "/" + requestId;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentActivityLog::SEntry&
CWorkbenchAgentActivityLog::Add( const CORE::CString& key )
{GUCEF_TRACE;

    if ( m_entries.size() >= (size_t) MaxEntries )
        m_entries.erase( m_entries.begin() );
    SEntry entry;
    entry.serial = ++m_nextSerial;
    entry.timeUtc = CORE::CDateTime::NowUTCDateTime();
    entry.key = key;
    m_entries.push_back( entry );
    ++m_revision;
    return m_entries.back();
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentActivityLog::SEntry*
CWorkbenchAgentActivityLog::Find( const CORE::CString& key )
{GUCEF_TRACE;

    if ( key.IsNULLOrEmpty() )
        return GUCEF_NULL;
    for ( size_t i=m_entries.size(); i>0; --i )
        if ( m_entries[ i-1 ].key == key )
            return &m_entries[ i-1 ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAgentActivityLog::SEntry&
CWorkbenchAgentActivityLog::GetOrAdd( const CORE::CString& key )
{GUCEF_TRACE;

    SEntry* entry = Find( key );
    return GUCEF_NULL != entry ? *entry : Add( key );
}

/*-------------------------------------------------------------------------*/

const CWorkbenchAgentActivityLog::SEntry*
CWorkbenchAgentActivityLog::FindSerial( UInt32 serial ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_entries.size(); ++i )
        if ( m_entries[ i ].serial == serial )
            return &m_entries[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchAgentActivityLog::GetCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_entries.size();
}

/*-------------------------------------------------------------------------*/

const CWorkbenchAgentActivityLog::SEntry&
CWorkbenchAgentActivityLog::GetAt( UInt32 index ) const
{GUCEF_TRACE;

    return m_entries[ m_entries.size() - 1 - (size_t) index ];
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityLog::Clear( void )
{GUCEF_TRACE;

    m_entries.clear();
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchAgentActivityLog::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityLog::Touch( void )
{GUCEF_TRACE;

    ++m_revision;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentActivityLog::CleanName( const CORE::CString& name )
{GUCEF_TRACE;

    const char* bytes = name.C_String();
    const UInt32 size = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    CORE::CString clean;
    UInt32 characters = 0;
    UInt32 start = 0;
    for ( UInt32 i=0; i<=size; ++i )
    {
        const bool atEnd = i == size;
        const unsigned char c = atEnd ? 0 : (unsigned char) bytes[ i ];
        const bool control = !atEnd && ( c < 0x20 || 0x7F == c );
        const bool firstByte = !atEnd && !CORE::CUtf8String::IsContinuationByte( (char) c );
        if ( !atEnd && !control && !( firstByte && characters >= MaxNameCharacters ) )
        {
            if ( firstByte )
                ++characters;
            continue;
        }
        if ( i > start )
            clean.Append( bytes + start, i - start );
        if ( !atEnd && !control )
            return clean + "...";
        start = i + 1;
    }
    return clean;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAgentActivityLog::DescribeChange( const CORE::CString& tool, const CORE::CDataNode& arguments )
{GUCEF_TRACE;

    return Change( tool, arguments, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAgentActivityLog::Describe( const CORE::CString& tool, const CORE::CDataNode& arguments, SEntry& entry )
{GUCEF_TRACE;

    entry.joints.clear();
    entry.change = Change( tool, arguments, &entry );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

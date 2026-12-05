/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include <math.h>

#include "gucefANIMATION_CSetSyncMarkerCommand.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSetSyncMarkerCommand::CSetSyncMarkerCommand( const CAnimationClipEditor::SMarker& added )
    : CIAnimationEditCommand()
    , m_operation( OPERATION_ADD )
    , m_index( 0 )
    , m_value( added )
    , m_done( false )
    , m_before()
    , m_changeFrom( 0.0f )
    , m_changeTo( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSetSyncMarkerCommand::CSetSyncMarkerCommand( UInt32 index, const CAnimationClipEditor::SMarker& replacement )
    : CIAnimationEditCommand()
    , m_operation( OPERATION_REPLACE )
    , m_index( index )
    , m_value( replacement )
    , m_done( false )
    , m_before()
    , m_changeFrom( 0.0f )
    , m_changeTo( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSetSyncMarkerCommand::CSetSyncMarkerCommand( UInt32 index )
    : CIAnimationEditCommand()
    , m_operation( OPERATION_DELETE )
    , m_index( index )
    , m_value()
    , m_done( false )
    , m_before()
    , m_changeFrom( 0.0f )
    , m_changeTo( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSetSyncMarkerCommand::~CSetSyncMarkerCommand()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CSetSyncMarkerCommand::Do( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    CAnimationClipEditor::TMarkerVector& list = editor.GetMarkers();
    if ( OPERATION_DELETE != m_operation && ( !( m_value.time >= 0.0f && m_value.time <= 1.0e9f ) || m_value.name.IsNULLOrEmpty() ) )
        return false;
    if ( OPERATION_ADD != m_operation && m_index >= list.size() )
        return false;

    m_before = list;
    switch ( m_operation )
    {
        case OPERATION_ADD:
            m_changeFrom = m_changeTo = m_value.time;
            list.push_back( m_value );
            break;
        case OPERATION_REPLACE:
            m_changeFrom = list[ m_index ].time < m_value.time ? list[ m_index ].time : m_value.time;
            m_changeTo = list[ m_index ].time < m_value.time ? m_value.time : list[ m_index ].time;
            list[ m_index ] = m_value;
            break;
        default:
            m_changeFrom = m_changeTo = list[ m_index ].time;
            list.erase( list.begin() + m_index );
            break;
    }
    editor.SortEventsAndMarkers();
    m_done = true;
    editor.NoteChange( CORE::CString::Empty, m_changeFrom, m_changeTo );
    editor.NoteInfoChange();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSetSyncMarkerCommand::Undo( CAnimationClipEditor& editor )
{GUCEF_TRACE;

    if ( !m_done )
        return false;
    editor.GetMarkers() = m_before;
    editor.NoteChange( CORE::CString::Empty, m_changeFrom, m_changeTo );
    editor.NoteInfoChange();
    m_done = false;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSetSyncMarkerCommand::GetDescription( void ) const
{GUCEF_TRACE;

    switch ( m_operation )
    {
        case OPERATION_ADD: return "Add the sync marker " + m_value.name + " at " + CORE::ToString( m_value.time );
        case OPERATION_REPLACE: return "Change sync marker " + CORE::ToString( m_index ) + " to " + m_value.name + " at " + CORE::ToString( m_value.time );
        default: return "Delete sync marker " + CORE::ToString( m_index );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

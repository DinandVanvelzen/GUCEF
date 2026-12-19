/*
 *  assetpluginBLEND: An action of slots, layers and strips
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
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "assetpluginBLEND_CBlendSlottedAction.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The names that the arrays and fields have in the generations of the layered actions: the slots of 4.4 and later, the bindings of the 4.2 build */
static const char* const SlotArrays[] = { "slot_array", "binding_array" };
static const char* const SlotCounts[] = { "slot_array_num", "binding_array_num" };
static const char* const SlotHandles[] = { "slot_handle", "binding_handle", "action_slot_handle" };
static const char* const SlotNames[] = { "identifier", "name" };

const char*
FirstField( const CBlendStructView& view, const char* const* names, size_t count )
{
    for ( size_t n=0; n<count; ++n )
        if ( view.Has( names[ n ] ) )
            return names[ n ];
    return GUCEF_NULL;
}

UInt32
CountOf( const CBlendStructView& view, const char* field )
{
    const Int64 count = view.GetInt( field );
    return count > 0 && count < 0x100000 ? (UInt32) count : 0;
}

}

/*-------------------------------------------------------------------------*/

CBlendSlottedAction::CSlot::CSlot( void )
    : m_handle( -1 )
    , m_identifier()
{GUCEF_TRACE;

}

CBlendSlottedAction::CSlot::CSlot( Int64 handle, const CORE::CString& identifier )
    : m_handle( handle )
    , m_identifier( identifier )
{GUCEF_TRACE;

}

Int64 CBlendSlottedAction::CSlot::GetHandle( void ) const { return m_handle; }
const CORE::CString& CBlendSlottedAction::CSlot::GetIdentifier( void ) const { return m_identifier; }

CORE::CString
CBlendSlottedAction::CSlot::GetIdCode( void ) const
{GUCEF_TRACE;

    return m_identifier.Length() >= 2 ? CORE::CString( m_identifier.C_String(), 2 ) : CORE::CString::Empty;
}

CORE::CString
CBlendSlottedAction::CSlot::GetIdName( void ) const
{GUCEF_TRACE;

    return m_identifier.Length() > 2 ? CORE::CString( m_identifier.C_String() + 2 ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CBlendSlottedAction::CBlendSlottedAction( const CBlendStructView& action )
    : m_action( action )
    , m_slots()
    , m_isSlotted( false )
{GUCEF_TRACE;

    if ( !action.IsValid() )
        return;
    const char* const array = FirstField( action, SlotArrays, sizeof( SlotArrays ) / sizeof( SlotArrays[ 0 ] ) );
    if ( GUCEF_NULL == array )
        return;
    m_isSlotted = true;
    const char* const countField = FirstField( action, SlotCounts, sizeof( SlotCounts ) / sizeof( SlotCounts[ 0 ] ) );
    const UInt32 count = GUCEF_NULL == countField ? 0 : CountOf( action, countField );
    CBlendStructView::TViewVector slots;
    if ( count > 0 )
        action.GetPointerArray( array, count, slots );
    for ( size_t s=0; s<slots.size(); ++s )
    {
        const char* const nameField = FirstField( slots[ s ], SlotNames, sizeof( SlotNames ) / sizeof( SlotNames[ 0 ] ) );
        m_slots.push_back( CSlot( slots[ s ].GetInt( "handle", -1 ), GUCEF_NULL == nameField ? CORE::CString::Empty : slots[ s ].GetString( nameField ) ) );
    }
}

/*-------------------------------------------------------------------------*/

bool CBlendSlottedAction::IsSlotted( void ) const { return m_isSlotted; }
UInt32 CBlendSlottedAction::GetSlotCount( void ) const { return (UInt32) m_slots.size(); }
const CBlendSlottedAction::CSlot& CBlendSlottedAction::GetSlot( UInt32 index ) const { return m_slots[ index < m_slots.size() ? index : 0 ]; }

const CBlendSlottedAction::CSlot*
CBlendSlottedAction::FindSlot( Int64 handle ) const
{GUCEF_TRACE;

    for ( size_t s=0; s<m_slots.size(); ++s )
        if ( m_slots[ s ].GetHandle() == handle )
            return &m_slots[ s ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CBlendSlottedAction::GetFCurves( Int64 slotHandle, CBlendStructView::TViewVector& curves ) const
{GUCEF_TRACE;

    if ( !m_isSlotted )
        return;
    CBlendStructView::TViewVector layers, data;
    m_action.GetPointerArray( "layer_array", CountOf( m_action, "layer_array_num" ), layers );
    m_action.GetPointerArray( "strip_keyframe_data_array", CountOf( m_action, "strip_keyframe_data_array_num" ), data );
    for ( size_t l=0; l<layers.size(); ++l )
    {
        CBlendStructView::TViewVector strips;
        layers[ l ].GetPointerArray( "strip_array", CountOf( layers[ l ], "strip_array_num" ), strips );
        for ( size_t s=0; s<strips.size(); ++s )
        {
            const Int64 index = strips[ s ].GetInt( "data_index", -1 );
            if ( index < 0 || (size_t) index >= data.size() )
                continue;
            CBlendStructView::TViewVector bags;
            data[ (size_t) index ].GetPointerArray( "channelbag_array", CountOf( data[ (size_t) index ], "channelbag_array_num" ), bags );
            for ( size_t b=0; b<bags.size(); ++b )
            {
                const char* const handleField = FirstField( bags[ b ], SlotHandles, sizeof( SlotHandles ) / sizeof( SlotHandles[ 0 ] ) );
                if ( GUCEF_NULL == handleField || bags[ b ].GetInt( handleField, -1 ) != slotHandle )
                    continue;
                bags[ b ].GetPointerArray( "fcurve_array", CountOf( bags[ b ], "fcurve_array_num" ), curves );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

Int64
CBlendSlottedAction::GetAssignedSlot( const CBlendStructView& animationData )
{GUCEF_TRACE;

    const char* const field = FirstField( animationData, SlotHandles, sizeof( SlotHandles ) / sizeof( SlotHandles[ 0 ] ) );
    return GUCEF_NULL == field ? -1 : animationData.GetInt( field, -1 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

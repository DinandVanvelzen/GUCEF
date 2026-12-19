/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#include "gucefGUI_CMenuModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The compass directions in the row order of the compass keys: NW N NE, W E, SW S SE */
const CMenuItem::ECompassDirection KeyRowOrder[ 8 ] =
{
    CMenuItem::COMPASS_NW, CMenuItem::COMPASS_N, CMenuItem::COMPASS_NE,
    CMenuItem::COMPASS_W, CMenuItem::COMPASS_E,
    CMenuItem::COMPASS_SW, CMenuItem::COMPASS_S, CMenuItem::COMPASS_SE
};

bool
CanHaveOpeningFocus( const CMenuItem& item )
{
    return item.IsEnabled() && !item.IsConsequential() && CMenuItem::ROLE_CLOSE != item.GetRole();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMenuModel::CMenuModel( void )
    : m_items()
    , m_subject()
    , m_subjectDetail()
    , m_subjectIcon()
    , m_openingFocusId()
    , m_itemCount( 0 )
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMenuModel::SetSubject( const CString& subject )
{GUCEF_TRACE;

    m_subject = subject;
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuModel::GetSubject( void ) const
{GUCEF_TRACE;

    return m_subject;
}

/*-------------------------------------------------------------------------*/

void
CMenuModel::SetSubjectDetail( const CString& detail )
{GUCEF_TRACE;

    m_subjectDetail = detail;
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuModel::GetSubjectDetail( void ) const
{GUCEF_TRACE;

    return m_subjectDetail;
}

/*-------------------------------------------------------------------------*/

void
CMenuModel::SetSubjectIcon( const CString& iconName )
{GUCEF_TRACE;

    m_subjectIcon = iconName;
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuModel::GetSubjectIcon( void ) const
{GUCEF_TRACE;

    return m_subjectIcon;
}

/*-------------------------------------------------------------------------*/

void
CMenuModel::Clear( void )
{GUCEF_TRACE;

    // the items stay in the storage, so a refill of the same size reuses their texts
    m_itemCount = 0;
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

CMenuItem&
CMenuModel::AddItem( const CMenuItem& item )
{GUCEF_TRACE;

    if ( m_itemCount < (UInt32) m_items.size() )
        m_items[ m_itemCount ] = item;
    else
        m_items.push_back( item );
    ++m_itemCount;
    ++m_revision;
    return m_items[ m_itemCount - 1 ];
}

/*-------------------------------------------------------------------------*/

bool
CMenuModel::RemoveItem( UInt32 index )
{GUCEF_TRACE;

    if ( index >= m_itemCount )
        return false;
    // the items after it move up by assignment, so the storage of the vector stays as it is
    for ( UInt32 i=index; i+1<m_itemCount; ++i )
        m_items[ i ] = m_items[ i+1 ];
    --m_itemCount;
    ++m_revision;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMenuModel::GetItemCount( void ) const
{GUCEF_TRACE;

    return m_itemCount;
}

/*-------------------------------------------------------------------------*/

const CMenuItem&
CMenuModel::GetItem( UInt32 index ) const
{GUCEF_TRACE;

    return m_items[ index ];
}

/*-------------------------------------------------------------------------*/

bool
CMenuModel::SetItem( UInt32 index, const CMenuItem& item )
{GUCEF_TRACE;

    if ( index >= m_itemCount )
        return false;
    m_items[ index ] = item;
    ++m_revision;
    return true;
}

/*-------------------------------------------------------------------------*/

CMenuItem*
CMenuModel::FindItem( const CString& id )
{GUCEF_TRACE;

    const Int32 index = FindItemIndex( id );
    if ( index < 0 )
        return GUCEF_NULL;
    ++m_revision;
    return &m_items[ (UInt32) index ];
}

/*-------------------------------------------------------------------------*/

const CMenuItem*
CMenuModel::FindItem( const CString& id ) const
{GUCEF_TRACE;

    const Int32 index = FindItemIndex( id );
    return index < 0 ? GUCEF_NULL : &m_items[ (UInt32) index ];
}

/*-------------------------------------------------------------------------*/

Int32
CMenuModel::FindItemIndex( const CString& id ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_itemCount; ++i )
        if ( m_items[ i ].GetId() == id )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CMenuModel::FindItemByDirection( CMenuItem::ECompassDirection direction ) const
{GUCEF_TRACE;

    if ( CMenuItem::COMPASS_AUTO == direction )
        return -1;
    for ( UInt32 i=0; i<m_itemCount; ++i )
        if ( m_items[ i ].GetDirection() == direction )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CMenuModel::GetPrimaryIndex( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<m_itemCount; ++i )
        if ( CMenuItem::ROLE_PRIMARY == m_items[ i ].GetRole() )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CMenuModel::SetOpeningFocusId( const CString& itemId )
{GUCEF_TRACE;

    m_openingFocusId = itemId;
    ++m_revision;
}

/*-------------------------------------------------------------------------*/

const CString&
CMenuModel::GetOpeningFocusId( void ) const
{GUCEF_TRACE;

    return m_openingFocusId;
}

/*-------------------------------------------------------------------------*/

Int32
CMenuModel::GetOpeningFocusIndex( void ) const
{GUCEF_TRACE;

    if ( !m_openingFocusId.IsNULLOrEmpty() )
    {
        const Int32 index = FindItemIndex( m_openingFocusId );
        if ( index >= 0 && CanHaveOpeningFocus( m_items[ (UInt32) index ] ) )
            return index;
    }
    const Int32 primary = GetPrimaryIndex();
    if ( primary >= 0 && CanHaveOpeningFocus( m_items[ (UInt32) primary ] ) )
        return primary;
    for ( UInt32 d=CMenuItem::COMPASS_N; d<=CMenuItem::COMPASS_NW; ++d )
    {
        const Int32 index = FindItemByDirection( (CMenuItem::ECompassDirection) d );
        if ( index >= 0 && CanHaveOpeningFocus( m_items[ (UInt32) index ] ) )
            return index;
    }
    for ( UInt32 i=0; i<m_itemCount; ++i )
        if ( CMenuItem::COMPASS_AUTO == m_items[ i ].GetDirection() && CanHaveOpeningFocus( m_items[ i ] ) )
            return (Int32) i;
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CMenuModel::GetListOrder( TIndexVector& order ) const
{GUCEF_TRACE;

    order.clear();
    const Int32 primary = GetPrimaryIndex();
    if ( primary >= 0 )
        order.push_back( (UInt32) primary );
    for ( UInt32 k=0; k<8; ++k )
    {
        const Int32 index = FindItemByDirection( KeyRowOrder[ k ] );
        if ( index >= 0 && index != primary )
            order.push_back( (UInt32) index );
    }
    for ( UInt32 i=0; i<m_itemCount; ++i )
        if ( CMenuItem::COMPASS_AUTO == m_items[ i ].GetDirection() && (Int32) i != primary )
            order.push_back( i );
}

/*-------------------------------------------------------------------------*/

bool
CMenuModel::Validate( CString& problem ) const
{GUCEF_TRACE;

    bool directions = false;
    Int32 primary = -1;
    for ( UInt32 i=0; i<m_itemCount; ++i )
    {
        const CMenuItem& item = m_items[ i ];
        if ( CMenuItem::COMPASS_AUTO != item.GetDirection() )
        {
            directions = true;
            for ( UInt32 j=i+1; j<m_itemCount; ++j )
            {
                if ( m_items[ j ].GetDirection() == item.GetDirection() )
                {
                    problem = "The items " + item.GetId() + " and " + m_items[ j ].GetId() + " have the same direction " + CMenuItem::GetDirectionName( item.GetDirection() );
                    return false;
                }
            }
        }
        if ( CMenuItem::ROLE_PRIMARY == item.GetRole() )
        {
            if ( primary >= 0 )
            {
                problem = "The items " + m_items[ (UInt32) primary ].GetId() + " and " + item.GetId() + " are both primary";
                return false;
            }
            primary = (Int32) i;
        }
    }
    if ( directions && m_itemCount > 8 )
    {
        problem = "A model with compass directions has more than eight items";
        return false;
    }
    problem.Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMenuModel::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CMenuModel::FromContextMenuItems( const TContextMenuItemVector& items )
{GUCEF_TRACE;

    Clear();
    bool separator = false;
    for ( UInt32 i=0; i<(UInt32) items.size(); ++i )
    {
        const CContextMenuItem& source = items[ i ];
        if ( source.separator )
        {
            separator = true;
            continue;
        }
        CMenuItem item( source.id, source.text );
        item.SetShortcutText( source.shortcut );
        item.SetEnabled( source.enabled );
        item.SetSeparatorBefore( separator && m_itemCount > 0 );
        separator = false;
        AddItem( item );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

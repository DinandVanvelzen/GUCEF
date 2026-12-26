/*
 *  gucefVECTORGFX: a document of elements that changes by operations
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEID_H
#include "gucefVECTORGFX_CSceneId.h"
#define GUCEF_VECTORGFX_CSCENEID_H
#endif /* GUCEF_VECTORGFX_CSCENEID_H ? */

#ifndef GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H
#include "gucefVECTORGFX_CISceneDocumentListener.h"
#define GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H
#endif /* GUCEF_VECTORGFX_CISCENEDOCUMENTLISTENER_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEOPERATION_H
#include "gucefVECTORGFX_CSceneOperation.h"
#define GUCEF_VECTORGFX_CSCENEOPERATION_H
#endif /* GUCEF_VECTORGFX_CSCENEOPERATION_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#include "gucefVECTORGFX_CSceneProperties.h"
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEORDERKEY_H
#include "gucefVECTORGFX_CSceneOrderKey.h"
#define GUCEF_VECTORGFX_CSCENEORDERKEY_H
#endif /* GUCEF_VECTORGFX_CSCENEORDERKEY_H ? */

#include "gucefVECTORGFX_CSceneDocument.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const GUCEF::set< UInt64 > NoIds;

/*-------------------------------------------------------------------------*/

/** Orders siblings by their keys, then by their ids */
class CSiblingLess
{
    public:

    explicit CSiblingLess( const TSceneElementMap& elements )
        : m_elements( &elements )
    {
    }

    bool operator()( UInt64 a, UInt64 b ) const
    {
        return CSceneOrderKey::Compare( (*m_elements->find( a )).second.GetOrder(), a, (*m_elements->find( b )).second.GetOrder(), b ) < 0;
    }

    private:

    const TSceneElementMap* m_elements;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** The element that a source, a target or a tie names */
UInt64
GetReferredId( const CSceneValue& value )
{
    UInt64 id = 0;
    if ( GUCEF_NULL != value.GetNode() )
        CSceneId::FromText( value.GetNode()->GetAttributeValue( "element" ).AsString(), id );
    else
        CSceneId::FromText( value.GetText(), id );
    return id;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

bool
IsReference( const CORE::CString& name )
{
    return name == CSceneProperties::Source || name == CSceneProperties::Target || name == CSceneProperties::TiedTo;
}

/*-------------------------------------------------------------------------*/

}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CSceneDocument::CSceneDocument( void )
    : m_elements()
    , m_hidden()
    , m_created()
    , m_deleted()
    , m_stamps()
    , m_cutParents()
    , m_children()
    , m_referrers()
    , m_keys()
    , m_fileMembers()
    , m_drawingOrder()
    , m_drawingOrderValid( false )
    , m_needsRebuild( false )
    , m_listeners()
    , m_clientId( 1 )
    , m_nextCounter( 1 )
    , m_clock( 0 )
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSceneDocument::~CSceneDocument()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::SetClientId( UInt32 clientId )
{GUCEF_TRACE;

    m_clientId = clientId;
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneDocument::GetClientId( void ) const
{GUCEF_TRACE;

    return m_clientId;
}

/*-------------------------------------------------------------------------*/

UInt64
CSceneDocument::MakeElementId( void )
{GUCEF_TRACE;

    return CSceneId::Make( m_clientId, m_nextCounter++ );
}

/*-------------------------------------------------------------------------*/

UInt64
CSceneDocument::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::Stamp( CSceneOperation& operation )
{GUCEF_TRACE;

    operation.SetClientId( m_clientId );
    operation.SetClock( ++m_clock );
    operation.SetBaseRevision( m_revision );
    operation.SetOperationId( CSceneId::Make( m_clientId, operation.GetClock() ) );
    for ( size_t i=0; i<operation.GetOperations().size(); ++i )
        Stamp( operation.GetOperations()[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::WouldExist( UInt64 id, const GUCEF::map< UInt64, UInt64 >& parents, const GUCEF::set< UInt64 >& deleted ) const
{GUCEF_TRACE;

    while ( 0 != id )
    {
        if ( deleted.end() != deleted.find( id ) )
            return false;
        GUCEF::map< UInt64, UInt64 >::const_iterator changed = parents.find( id );
        if ( changed != parents.end() )
        {
            id = (*changed).second;
            continue;
        }
        const CSceneElement* element = FindElement( id );
        if ( GUCEF_NULL == element )
            return false;
        id = element->GetParentId();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::Validate( const CSceneOperation& operation, GUCEF::map< UInt64, UInt64 >& parents, GUCEF::set< UInt64 >& deleted, CORE::CString& reason ) const
{GUCEF_TRACE;

    switch ( operation.GetType() )
    {
        case SCENEOPERATIONTYPE_CREATE:
        {
            if ( operation.GetElements().empty() )
            {
                reason = "There is no element to create";
                return false;
            }
            for ( size_t i=0; i<operation.GetElements().size(); ++i )
            {
                const CSceneElement& element = operation.GetElements()[ i ];
                const UInt64 id = element.GetId();
                if ( 0 == id )
                {
                    reason = "An element needs an id";
                    return false;
                }
                const bool known = parents.end() != parents.find( id ) || GUCEF_NULL != FindElement( id );
                if ( known && WouldExist( id, parents, deleted ) )
                {
                    reason = "The element " + CSceneId::ToText( id ) + " exists already";
                    return false;
                }
                if ( element.GetParentId() == id || !WouldExist( element.GetParentId(), parents, deleted ) )
                {
                    reason = "The parent of the element " + CSceneId::ToText( id ) + " does not exist";
                    return false;
                }
                for ( TScenePropertyMap::const_iterator n = element.GetProperties().begin(); n != element.GetProperties().end(); ++n )
                {
                    if ( !(*n).second.IsValid() )
                    {
                        reason = "The value of \"" + (*n).first + "\" is no finite number";
                        return false;
                    }
                }
                deleted.erase( id );
                parents[ id ] = element.GetParentId();
            }
            return true;
        }
        case SCENEOPERATIONTYPE_SET:
        {
            if ( operation.GetProperty().IsNULLOrEmpty() || !operation.GetValue().IsValid() )
            {
                reason = "The value of \"" + operation.GetProperty() + "\" cannot be set";
                return false;
            }
            if ( 0 == operation.GetElementId() || !WouldExist( operation.GetElementId(), parents, deleted ) )
            {
                reason = "The element " + CSceneId::ToText( operation.GetElementId() ) + " does not exist";
                return false;
            }
            if ( operation.GetProperty() == CSceneProperties::Parent )
            {
                UInt64 parentId = 0;
                if ( !operation.GetValue().GetText().IsNULLOrEmpty() && !CSceneId::FromText( operation.GetValue().GetText(), parentId ) )
                {
                    reason = "The parent is no id";
                    return false;
                }
                if ( !WouldExist( parentId, parents, deleted ) )
                {
                    reason = "The parent " + CSceneId::ToText( parentId ) + " does not exist";
                    return false;
                }
                for ( UInt64 id = parentId; 0 != id; )
                {
                    if ( id == operation.GetElementId() )
                    {
                        reason = "An element cannot be below itself";
                        return false;
                    }
                    GUCEF::map< UInt64, UInt64 >::const_iterator changed = parents.find( id );
                    id = changed != parents.end() ? (*changed).second : FindElement( id )->GetParentId();
                }
                parents[ operation.GetElementId() ] = parentId;
            }
            return true;
        }
        case SCENEOPERATIONTYPE_DELETE:
        {
            if ( 0 == operation.GetElementId() || !WouldExist( operation.GetElementId(), parents, deleted ) )
            {
                reason = "The element " + CSceneId::ToText( operation.GetElementId() ) + " does not exist";
                return false;
            }
            deleted.insert( operation.GetElementId() );
            return true;
        }
        case SCENEOPERATIONTYPE_BATCH:
        {
            for ( size_t i=0; i<operation.GetOperations().size(); ++i )
                if ( !Validate( operation.GetOperations()[ i ], parents, deleted, reason ) )
                    return false;
            return true;
        }
        default:
        {
            reason = "The operation is not known";
            return false;
        }
    }
}

/*-------------------------------------------------------------------------*/

CSceneElement*
CSceneDocument::FindRecord( UInt64 id )
{GUCEF_TRACE;

    TSceneElementMap::iterator i = m_elements.find( id );
    if ( i != m_elements.end() )
        return &(*i).second;
    i = m_hidden.find( id );
    return i != m_hidden.end() ? &(*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::IndexProperty( UInt64 id, const CORE::CString& name, const CSceneValue& value, bool add )
{GUCEF_TRACE;

    if ( name == CSceneProperties::ApplicationKey )
    {
        const CORE::CString key = value.GetText();
        if ( key.IsNULLOrEmpty() )
            return;
        if ( add )
        {
            m_keys[ key ].insert( id );
        }
        else
        {
            TSceneKeyMap::iterator i = m_keys.find( key );
            if ( i != m_keys.end() )
            {
                (*i).second.erase( id );
                if ( (*i).second.empty() )
                    m_keys.erase( i );
            }
        }
    }
    else
    if ( IsReference( name ) )
    {
        const UInt64 referred = GetReferredId( value );
        if ( 0 == referred )
            return;
        if ( add )
        {
            m_referrers[ referred ].insert( id );
        }
        else
        {
            TSceneIdSetMap::iterator i = m_referrers.find( referred );
            if ( i == m_referrers.end() )
                return;
            // another property of the element can name the same one
            const CSceneElement* element = FindElement( id );
            const CORE::CString* names[ 3 ] = { &CSceneProperties::Source, &CSceneProperties::Target, &CSceneProperties::TiedTo };
            for ( UInt32 n=0; GUCEF_NULL != element && n<3; ++n )
            {
                const CSceneValue* other = *names[ n ] == name ? GUCEF_NULL : element->FindProperty( *names[ n ] );
                if ( GUCEF_NULL != other && GetReferredId( *other ) == referred )
                    return;
            }
            (*i).second.erase( id );
            if ( (*i).second.empty() )
                m_referrers.erase( i );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::IndexElement( const CSceneElement& element, bool add )
{GUCEF_TRACE;

    const UInt64 id = element.GetId();
    if ( add )
        m_children[ element.GetParentId() ].insert( id );
    else
        m_children[ element.GetParentId() ].erase( id );

    const TScenePropertyMap& properties = element.GetProperties();
    for ( TScenePropertyMap::const_iterator i = properties.begin(); i != properties.end(); ++i )
    {
        if ( add || !IsReference( (*i).first ) )
        {
            IndexProperty( id, (*i).first, (*i).second, add );
        }
        else
        {
            TSceneIdSetMap::iterator referrers = m_referrers.find( GetReferredId( (*i).second ) );
            if ( referrers != m_referrers.end() )
            {
                (*referrers).second.erase( id );
                if ( (*referrers).second.empty() )
                    m_referrers.erase( referrers );
            }
        }
    }
    m_drawingOrderValid = false;
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::MergeSet( UInt64 id, const CORE::CString& name, const CSceneValue& value, const TSceneStamp& stamp )
{GUCEF_TRACE;

    TScenePropertyStampMap& stamps = m_stamps[ id ];
    TScenePropertyStampMap::iterator known = stamps.find( name );
    if ( known != stamps.end() && !( (*known).second < stamp ) )
        return false;
    stamps[ name ] = stamp;

    TSceneElementMap::iterator visible = m_elements.find( id );
    if ( visible == m_elements.end() )
    {
        TSceneElementMap::iterator hidden = m_hidden.find( id );
        if ( hidden == m_hidden.end() )
            hidden = m_hidden.insert( std::pair< const UInt64, CSceneElement >( id, CSceneElement( id ) ) ).first;
        (*hidden).second.SetProperty( name, value );
        return true;
    }

    CSceneElement& element = (*visible).second;
    if ( name == CSceneProperties::Parent )
    {
        m_cutParents.erase( id );
        m_children[ element.GetParentId() ].erase( id );
        element.SetProperty( name, value );
        m_children[ element.GetParentId() ].insert( id );
        m_drawingOrderValid = false;
        return true;
    }
    if ( name == CSceneProperties::Order || name == CSceneProperties::Layer )
        m_drawingOrderValid = false;
    const CSceneValue* previous = element.FindProperty( name );
    if ( GUCEF_NULL != previous )
        IndexProperty( id, name, *previous, false );
    element.SetProperty( name, value );
    IndexProperty( id, name, value, true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::MergeCreate( const CSceneElement& element, const TSceneStamp& stamp )
{GUCEF_TRACE;

    const UInt64 id = element.GetId();
    bool changed = false;
    TSceneStampMap::iterator created = m_created.find( id );
    if ( created == m_created.end() || (*created).second < stamp )
    {
        m_created[ id ] = stamp;
        CSceneElement* record = FindRecord( id );
        if ( GUCEF_NULL == record )
            record = &(*m_hidden.insert( std::pair< const UInt64, CSceneElement >( id, CSceneElement( id ) ) ).first).second;
        record->SetTypeId( element.GetTypeId() );
        record->SetTypeVersion( element.GetTypeVersion() );
        changed = true;
    }
    for ( TScenePropertyMap::const_iterator i = element.GetProperties().begin(); i != element.GetProperties().end(); ++i )
        if ( MergeSet( id, (*i).first, (*i).second, stamp ) )
            changed = true;
    // ids of this client go on behind those it has made in another session
    if ( CSceneId::GetClientId( id ) == m_clientId && CSceneId::GetCounter( id ) >= m_nextCounter )
        m_nextCounter = CSceneId::GetCounter( id ) + 1;
    return changed;
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::IsAlive( UInt64 id ) const
{GUCEF_TRACE;

    TSceneStampMap::const_iterator created = m_created.find( id );
    if ( created == m_created.end() )
        return false;
    TSceneStampMap::const_iterator deleted = m_deleted.find( id );
    return deleted == m_deleted.end() || (*deleted).second < (*created).second;
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::Show( UInt64 id )
{GUCEF_TRACE;

    TSceneElementMap::iterator i = m_hidden.find( id );
    if ( i == m_hidden.end() )
        return;
    const CSceneElement& element = (*m_elements.insert( std::pair< const UInt64, CSceneElement >( id, (*i).second ) ).first).second;
    m_hidden.erase( i );
    IndexElement( element, true );
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::Hide( UInt64 id )
{GUCEF_TRACE;

    TSceneElementMap::iterator i = m_elements.find( id );
    if ( i == m_elements.end() )
        return;
    IndexElement( (*i).second, false );
    m_hidden.insert( std::pair< const UInt64, CSceneElement >( id, (*i).second ) );
    m_elements.erase( i );
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::RebuildVisible( void )
{GUCEF_TRACE;

    m_needsRebuild = false;
    for ( GUCEF::map< UInt64, CSceneValue >::const_iterator i = m_cutParents.begin(); i != m_cutParents.end(); ++i )
    {
        TSceneElementMap::iterator element = m_elements.find( (*i).first );
        if ( element == m_elements.end() )
            continue;
        m_children[ 0 ].erase( (*i).first );
        (*element).second.SetProperty( CSceneProperties::Parent, (*i).second );
        m_children[ (*element).second.GetParentId() ].insert( (*i).first );
    }
    m_cutParents.clear();

    GUCEF::map< UInt64, bool > shown;
    shown[ 0 ] = true;
    GUCEF::set< UInt64 > cuts;
    GUCEF::vector< UInt64 > path;
    GUCEF::set< UInt64 > onPath;
    for ( TSceneStampMap::const_iterator i = m_created.begin(); i != m_created.end(); ++i )
    {
        path.clear();
        onPath.clear();
        UInt64 id = (*i).first;
        bool isShown = false;
        for ( ;; )
        {
            GUCEF::map< UInt64, bool >::const_iterator known = shown.find( id );
            if ( known != shown.end() )
            {
                isShown = (*known).second;
                break;
            }
            if ( onPath.end() != onPath.find( id ) )
            {
                // the path runs in a circle from its first visit of the element
                size_t first = 0;
                while ( path[ first ] != id )
                    ++first;
                cuts.insert( *std::min_element( path.begin() + first, path.end() ) );
                isShown = true;
                break;
            }
            const CSceneElement* element = IsAlive( id ) ? FindRecord( id ) : GUCEF_NULL;
            if ( GUCEF_NULL == element )
            {
                shown[ id ] = false;
                break;
            }
            path.push_back( id );
            onPath.insert( id );
            id = element->GetParentId();
        }
        for ( size_t n=0; n<path.size(); ++n )
            shown[ path[ n ] ] = isShown;
    }
    for ( GUCEF::map< UInt64, bool >::const_iterator i = shown.begin(); i != shown.end(); ++i )
    {
        if ( 0 == (*i).first )
            continue;
        if ( (*i).second )
            Show( (*i).first );
        else
            Hide( (*i).first );
    }
    for ( GUCEF::set< UInt64 >::const_iterator i = cuts.begin(); i != cuts.end(); ++i )
    {
        CSceneElement& element = (*m_elements.find( *i )).second;
        m_cutParents[ *i ] = *element.FindProperty( CSceneProperties::Parent );
        m_children[ element.GetParentId() ].erase( *i );
        element.SetProperty( CSceneProperties::Parent, CSceneValue() );
        m_children[ 0 ].insert( *i );
    }
    m_drawingOrderValid = false;
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::Execute( CSceneOperation& operation, bool isRemote )
{GUCEF_TRACE;

    const TSceneStamp stamp( operation.GetClock(), operation.GetClientId() );
    switch ( operation.GetType() )
    {
        case SCENEOPERATIONTYPE_CREATE:
        {
            bool changed = false;
            for ( size_t i=0; i<operation.GetElements().size(); ++i )
            {
                const UInt64 id = operation.GetElements()[ i ].GetId();
                if ( 0 == id )
                    continue;
                if ( MergeCreate( operation.GetElements()[ i ], stamp ) )
                    changed = true;
                if ( isRemote )
                    continue;
                Show( id );
                // what another author put below it while it was gone
                bool found = true;
                while ( found && !m_hidden.empty() )
                {
                    found = false;
                    for ( TSceneElementMap::const_iterator n = m_hidden.begin(); n != m_hidden.end(); ++n )
                    {
                        const UInt64 parentId = (*n).second.GetParentId();
                        if ( 0 != parentId && IsAlive( (*n).first ) && ( parentId == id || IsDescendant( parentId, id ) ) )
                        {
                            Show( (*n).first );
                            found = true;
                            break;
                        }
                    }
                }
            }
            m_needsRebuild = m_needsRebuild || isRemote;
            return changed;
        }
        case SCENEOPERATIONTYPE_SET:
        {
            const CSceneElement* element = FindRecord( operation.GetElementId() );
            const CSceneValue* previous = GUCEF_NULL != element ? element->FindProperty( operation.GetProperty() ) : GUCEF_NULL;
            operation.SetPreviousValue( GUCEF_NULL != previous ? *previous : CSceneValue() );
            if ( operation.GetProperty() == CSceneProperties::Parent )
                m_needsRebuild = m_needsRebuild || isRemote || !m_cutParents.empty();
            return MergeSet( operation.GetElementId(), operation.GetProperty(), operation.GetValue(), stamp );
        }
        case SCENEOPERATIONTYPE_DELETE:
        {
            TSceneStampMap::iterator deleted = m_deleted.find( operation.GetElementId() );
            if ( deleted != m_deleted.end() && !( (*deleted).second < stamp ) )
                return false;
            const bool wasAlive = IsAlive( operation.GetElementId() );
            m_deleted[ operation.GetElementId() ] = stamp;
            if ( isRemote )
            {
                m_needsRebuild = true;
                return wasAlive && !IsAlive( operation.GetElementId() );
            }
            GUCEF::vector< UInt64 > ids;
            ids.push_back( operation.GetElementId() );
            GetDescendants( operation.GetElementId(), ids );
            operation.GetElements().clear();
            for ( size_t i=0; i<ids.size(); ++i )
                operation.GetElements().push_back( *FindElement( ids[ i ] ) );
            for ( size_t i=ids.size(); i>0; --i )
                Hide( ids[ i-1 ] );
            return true;
        }
        default:
        {
            bool changed = false;
            TSceneOperationList kept;
            for ( size_t i=0; i<operation.GetOperations().size(); ++i )
            {
                if ( Execute( operation.GetOperations()[ i ], isRemote ) )
                {
                    changed = true;
                    if ( isRemote )
                        kept.push_back( operation.GetOperations()[ i ] );
                }
            }
            if ( isRemote )
                operation.GetOperations().swap( kept );
            return changed;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::NotifyApplied( const CSceneOperation& operation, bool isUndo )
{GUCEF_TRACE;

    const TSceneDocumentListenerVector listeners( m_listeners );
    for ( size_t i=0; i<listeners.size(); ++i )
        listeners[ i ]->OnOperationApplied( *this, operation, isUndo );
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::NotifyReset( void )
{GUCEF_TRACE;

    const TSceneDocumentListenerVector listeners( m_listeners );
    for ( size_t i=0; i<listeners.size(); ++i )
        listeners[ i ]->OnDocumentReset( *this );
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::Apply( const CSceneOperation& operation, CSceneOperation& applied, CORE::CString& reason, bool isUndo )
{GUCEF_TRACE;

    GUCEF::map< UInt64, UInt64 > parents;
    GUCEF::set< UInt64 > deleted;
    if ( !Validate( operation, parents, deleted, reason ) )
        return false;
    applied = operation;
    Stamp( applied );
    const bool changed = Execute( applied, false );
    if ( m_needsRebuild )
        RebuildVisible();
    if ( changed )
    {
        ++m_revision;
        NotifyApplied( applied, isUndo );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::ApplyRemote( const CSceneOperation& operation, CSceneOperation& applied, CORE::CString& reason )
{GUCEF_TRACE;

    if ( 0 == operation.GetClientId() || 0 == operation.GetClock() )
    {
        reason = "An operation of another author needs its client and its clock";
        return false;
    }
    applied = operation;
    GUCEF::vector< const CSceneOperation* > open( 1, &operation );
    while ( !open.empty() )
    {
        const CSceneOperation* current = open.back();
        open.pop_back();
        if ( current->GetClock() > m_clock )
            m_clock = current->GetClock();
        for ( size_t i=0; i<current->GetOperations().size(); ++i )
            open.push_back( &current->GetOperations()[ i ] );
    }
    const bool changed = Execute( applied, true );
    if ( m_needsRebuild )
        RebuildVisible();
    if ( changed )
    {
        ++m_revision;
        NotifyApplied( applied, false );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::MakeInverse( const CSceneOperation& applied, CSceneOperation& inverse )
{GUCEF_TRACE;

    CSceneOperation result;
    result.SetLabel( applied.GetLabel() );
    switch ( applied.GetType() )
    {
        case SCENEOPERATIONTYPE_CREATE:
        {
            for ( size_t i=applied.GetElements().size(); i>0; --i )
            {
                // an element below another one of these goes with it
                const UInt64 parentId = applied.GetElements()[ i-1 ].GetParentId();
                bool below = false;
                for ( size_t n=0; !below && 0 != parentId && n<applied.GetElements().size(); ++n )
                    below = applied.GetElements()[ n ].GetId() == parentId;
                if ( !below )
                    result.GetOperations().push_back( CSceneOperation::MakeDelete( applied.GetElements()[ i-1 ].GetId() ) );
            }
            break;
        }
        case SCENEOPERATIONTYPE_SET:
        {
            result = CSceneOperation::MakeSet( applied.GetElementId(), applied.GetProperty(), applied.GetPreviousValue() );
            result.SetPreviousValue( applied.GetValue() );
            result.SetLabel( applied.GetLabel() );
            break;
        }
        case SCENEOPERATIONTYPE_DELETE:
        {
            if ( applied.GetElements().empty() )
                return false;
            result = CSceneOperation::MakeCreate( applied.GetElements()[ 0 ] );
            result.SetElements( applied.GetElements() );
            result.SetLabel( applied.GetLabel() );
            break;
        }
        default:
        {
            for ( size_t i=applied.GetOperations().size(); i>0; --i )
            {
                CSceneOperation part;
                if ( !MakeInverse( applied.GetOperations()[ i-1 ], part ) )
                    return false;
                result.GetOperations().push_back( part );
            }
            break;
        }
    }
    inverse = result;
    return true;
}

/*-------------------------------------------------------------------------*/

const CSceneElement*
CSceneDocument::FindElement( UInt64 id ) const
{GUCEF_TRACE;

    TSceneElementMap::const_iterator i = m_elements.find( id );
    return i == m_elements.end() ? GUCEF_NULL : &(*i).second;
}

/*-------------------------------------------------------------------------*/

const CSceneElement*
CSceneDocument::FindElementByKey( const CORE::CString& applicationKey ) const
{GUCEF_TRACE;

    TSceneKeyMap::const_iterator i = m_keys.find( applicationKey );
    return i == m_keys.end() ? GUCEF_NULL : FindElement( *(*i).second.begin() );
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::GetChildren( UInt64 parentId, GUCEF::vector< UInt64 >& ids ) const
{GUCEF_TRACE;

    ids.clear();
    TSceneIdSetMap::const_iterator i = m_children.find( parentId );
    if ( i == m_children.end() )
        return;
    ids.assign( (*i).second.begin(), (*i).second.end() );
    std::sort( ids.begin(), ids.end(), CSiblingLess( m_elements ) );
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< UInt64 >&
CSceneDocument::GetDrawingOrder( void ) const
{GUCEF_TRACE;

    if ( m_drawingOrderValid )
        return m_drawingOrder;
    m_drawingOrder.clear();
    m_drawingOrder.reserve( m_elements.size() );

    GUCEF::vector< UInt64 > top;
    GetChildren( 0, top );
    // an element at the top goes to the layer it names; what names none, or one that is not there, is at the back
    GUCEF::map< UInt64, size_t > placeOfLayer;
    GUCEF::vector< GUCEF::vector< UInt64 > > byLayer( 1 );
    GUCEF::vector< UInt64 > layerIds( top.size(), 0 );
    for ( size_t i=0; i<top.size(); ++i )
    {
        const CSceneValue* layer = FindElement( top[ i ] )->FindProperty( CSceneProperties::Layer );
        if ( GUCEF_NULL != layer && CSceneId::FromText( layer->GetText(), layerIds[ i ] ) )
            placeOfLayer[ layerIds[ i ] ] = 0;
    }
    for ( size_t i=0; i<top.size(); ++i )
    {
        GUCEF::map< UInt64, size_t >::iterator place = placeOfLayer.find( top[ i ] );
        if ( place != placeOfLayer.end() )
        {
            (*place).second = byLayer.size();
            byLayer.push_back( GUCEF::vector< UInt64 >() );
        }
    }
    for ( size_t i=0; i<top.size(); ++i )
        byLayer[ 0 == layerIds[ i ] ? 0 : placeOfLayer[ layerIds[ i ] ] ].push_back( top[ i ] );

    for ( size_t i=0; i<byLayer.size(); ++i )
    {
        for ( size_t n=0; n<byLayer[ i ].size(); ++n )
        {
            m_drawingOrder.push_back( byLayer[ i ][ n ] );
            GetDescendants( byLayer[ i ][ n ], m_drawingOrder );
        }
    }
    m_drawingOrderValid = true;
    return m_drawingOrder;
}

/*-------------------------------------------------------------------------*/

const GUCEF::set< UInt64 >&
CSceneDocument::GetReferrers( UInt64 id ) const
{GUCEF_TRACE;

    TSceneIdSetMap::const_iterator i = m_referrers.find( id );
    return i == m_referrers.end() ? NoIds : (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::IsDescendant( UInt64 id, UInt64 ancestorId ) const
{GUCEF_TRACE;

    const CSceneElement* element = FindElement( id );
    while ( GUCEF_NULL != element && 0 != element->GetParentId() )
    {
        if ( element->GetParentId() == ancestorId )
            return true;
        element = FindElement( element->GetParentId() );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::GetDescendants( UInt64 id, GUCEF::vector< UInt64 >& ids ) const
{GUCEF_TRACE;

    TSceneIdSetMap::const_iterator found = m_children.find( id );
    if ( found == m_children.end() || (*found).second.empty() )
        return;
    GUCEF::vector< UInt64 > open;
    GUCEF::vector< UInt64 > children;
    GetChildren( id, children );
    open.assign( children.rbegin(), children.rend() );
    while ( !open.empty() )
    {
        const UInt64 current = open.back();
        open.pop_back();
        ids.push_back( current );
        found = m_children.find( current );
        if ( found == m_children.end() || (*found).second.empty() )
            continue;
        GetChildren( current, children );
        open.insert( open.end(), children.rbegin(), children.rend() );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CSceneDocument::MakeOrderAtEnd( UInt64 parentId ) const
{GUCEF_TRACE;

    CORE::CString last;
    TSceneIdSetMap::const_iterator found = m_children.find( parentId );
    if ( found != m_children.end() )
    {
        for ( GUCEF::set< UInt64 >::const_iterator i = (*found).second.begin(); i != (*found).second.end(); ++i )
        {
            const CORE::CString& order = FindElement( *i )->GetOrder();
            if ( CSceneOrderKey::Compare( last, 0, order, 0 ) < 0 )
                last = order;
        }
    }
    return CSceneOrderKey::Between( last, CORE::CString() );
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::GetElementIds( GUCEF::vector< UInt64 >& ids ) const
{GUCEF_TRACE;

    ids.clear();
    ids.reserve( m_elements.size() );
    for ( TSceneElementMap::const_iterator i = m_elements.begin(); i != m_elements.end(); ++i )
        ids.push_back( (*i).first );
}

/*-------------------------------------------------------------------------*/

UInt32
CSceneDocument::GetElementCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_elements.size();
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::GetAbsolutePosition( UInt64 id, Float64& x, Float64& y ) const
{GUCEF_TRACE;

    const CSceneElement* element = FindElement( id );
    if ( GUCEF_NULL == element )
        return false;
    x = 0.0;
    y = 0.0;
    while ( GUCEF_NULL != element )
    {
        Float64 partX = 0.0;
        Float64 partY = 0.0;
        if ( element->GetPosition( partX, partY ) )
        {
            x += partX;
            y += partY;
        }
        element = 0 != element->GetParentId() ? FindElement( element->GetParentId() ) : GUCEF_NULL;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::ClearElements( void )
{GUCEF_TRACE;

    m_elements.clear();
    m_hidden.clear();
    m_created.clear();
    m_deleted.clear();
    m_stamps.clear();
    m_cutParents.clear();
    m_children.clear();
    m_referrers.clear();
    m_keys.clear();
    m_fileMembers = CORE::CDataNode();
    m_drawingOrder.clear();
    m_drawingOrderValid = false;
    m_needsRebuild = false;
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::Clear( void )
{GUCEF_TRACE;

    ClearElements();
    ++m_revision;
    NotifyReset();
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::Reset( const TSceneElementVector& elements, const CORE::CDataNode& fileMembers, CORE::CString& reason )
{GUCEF_TRACE;

    GUCEF::set< UInt64 > ids;
    for ( size_t i=0; i<elements.size(); ++i )
    {
        if ( 0 == elements[ i ].GetId() || !ids.insert( elements[ i ].GetId() ).second )
        {
            reason = "The id " + CSceneId::ToText( elements[ i ].GetId() ) + " is there twice or is none";
            return false;
        }
    }
    ClearElements();
    m_fileMembers = fileMembers;
    ++m_clock;
    const TSceneStamp stamp( m_clock, m_clientId );
    for ( size_t i=0; i<elements.size(); ++i )
    {
        MergeCreate( elements[ i ], stamp );
        const UInt64 parentId = elements[ i ].GetParentId();
        if ( 0 != parentId && ids.end() == ids.find( parentId ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "SceneDocument: The parent of the element " << CSceneId::ToText( elements[ i ].GetId() ) << " does not exist, the element is put at the top" );
            FindRecord( elements[ i ].GetId() )->SetProperty( CSceneProperties::Parent, CSceneValue() );
        }
    }
    RebuildVisible();
    m_cutParents.clear();
    ++m_revision;
    NotifyReset();
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CSceneDocument::GetFileMembers( void ) const
{GUCEF_TRACE;

    return m_fileMembers;
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::CopyFrom( const CSceneDocument& src )
{GUCEF_TRACE;

    if ( &src == this )
        return;
    m_elements = src.m_elements;
    m_hidden = src.m_hidden;
    m_created = src.m_created;
    m_deleted = src.m_deleted;
    m_stamps = src.m_stamps;
    m_cutParents = src.m_cutParents;
    m_children = src.m_children;
    m_referrers = src.m_referrers;
    m_keys = src.m_keys;
    m_fileMembers = src.m_fileMembers;
    m_drawingOrder.clear();
    m_drawingOrderValid = false;
    m_needsRebuild = src.m_needsRebuild;
    m_clientId = src.m_clientId;
    m_nextCounter = src.m_nextCounter;
    m_clock = src.m_clock;
    m_revision = src.m_revision;
}

/*-------------------------------------------------------------------------*/

bool
CSceneDocument::IsEqual( const CSceneDocument& other ) const
{GUCEF_TRACE;

    if ( m_elements.size() != other.m_elements.size() )
        return false;
    TSceneElementMap::const_iterator a = m_elements.begin();
    TSceneElementMap::const_iterator b = other.m_elements.begin();
    for ( ; a != m_elements.end(); ++a, ++b )
    {
        const CSceneElement& first = (*a).second;
        const CSceneElement& second = (*b).second;
        if ( first.GetId() != second.GetId() || first.GetTypeId() != second.GetTypeId() ||
             first.GetTypeVersion() != second.GetTypeVersion() || first.GetProperties().size() != second.GetProperties().size() )
            return false;
        TScenePropertyMap::const_iterator n = first.GetProperties().begin();
        TScenePropertyMap::const_iterator m = second.GetProperties().begin();
        for ( ; n != first.GetProperties().end(); ++n, ++m )
            if ( (*n).first != (*m).first || (*n).second != (*m).second )
                return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::AddListener( CISceneDocumentListener* listener )
{GUCEF_TRACE;

    if ( GUCEF_NULL != listener )
        m_listeners.push_back( listener );
}

/*-------------------------------------------------------------------------*/

void
CSceneDocument::RemoveListener( CISceneDocumentListener* listener )
{GUCEF_TRACE;

    for ( TSceneDocumentListenerVector::iterator i = m_listeners.begin(); i != m_listeners.end(); ++i )
    {
        if ( *i == listener )
        {
            m_listeners.erase( i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

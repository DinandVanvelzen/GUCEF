/*
 *  AssetWorkbenchLib: the asset context of the workbench: what every mode works on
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

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#include "AssetWorkbenchLib_CWorkbenchAssetContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CWorkbenchAssetContext::AssetChangingEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchAssetContext::AssetChangingEvent";
const CORE::CEvent CWorkbenchAssetContext::AssetChangedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchAssetContext::AssetChangedEvent";
const CORE::CEvent CWorkbenchAssetContext::LoadStateChangedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchAssetContext::LoadStateChangedEvent";
const CORE::CEvent CWorkbenchAssetContext::DirtyStateChangedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchAssetContext::DirtyStateChangedEvent";
const CORE::CEvent CWorkbenchAssetContext::RecentAssetsChangedEvent = "GUCEF::ASSETWORKBENCH::CWorkbenchAssetContext::RecentAssetsChangedEvent";

const CORE::CString CWorkbenchAssetContext::RecentAssetsNodeName = "RecentAssets";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::RegisterEvents( void )
{GUCEF_TRACE;

    AssetChangingEvent.Initialize();
    AssetChangedEvent.Initialize();
    LoadStateChangedEvent.Initialize();
    DirtyStateChangedEvent.Initialize();
    RecentAssetsChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAssetContext::DocumentToString( EDocument document )
{GUCEF_TRACE;

    switch ( document )
    {
        case DOCUMENT_RIG: return "rig";
        case DOCUMENT_CLIP: return "clip";
        default: return CORE::CString::Empty;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWorkbenchAssetContext::LoadStateToString( ELoadState state )
{GUCEF_TRACE;

    switch ( state )
    {
        case LOADSTATE_LOADING: return "loading";
        case LOADSTATE_LOADED: return "loaded";
        case LOADSTATE_FAILED: return "failed";
        default: return "none";
    }
}

/*-------------------------------------------------------------------------*/

CWorkbenchAssetContext::CWorkbenchAssetContext( void )
    : CORE::CObservingNotifier()
    , m_shownPath()
    , m_shownKind( ASSETKIND_OTHER )
    , m_sourceDescription()
    , m_cookedPath()
    , m_loadState( LOADSTATE_NONE )
    , m_loadProblem()
    , m_recent()
    , m_asking( false )
    , m_vetoed( false )
    , m_pendingPath()
    , m_vetoReason()
{GUCEF_TRACE;

    RegisterEvents();
    for ( UInt32 i=0; i<(UInt32) DOCUMENT_COUNT; ++i )
        m_dirty[ i ] = false;
}

/*-------------------------------------------------------------------------*/

CWorkbenchAssetContext::~CWorkbenchAssetContext()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetContext::RequestChange( const CORE::CString& nextPath )
{GUCEF_TRACE;

    // a request within a request (an observer that opens something itself) is answered by the outer one
    if ( m_asking )
        return false;
    m_asking = true;
    m_vetoed = false;
    m_vetoReason.Clear();
    m_pendingPath = nextPath;
    CORE::TCloneableString next( nextPath );
    NotifyObservers( AssetChangingEvent, &next );
    m_asking = false;
    m_pendingPath.Clear();
    if ( m_vetoed )
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchAssetContext: The change to " << nextPath << " waits: " << m_vetoReason );
    return !m_vetoed;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::VetoChange( const CORE::CString& reason )
{GUCEF_TRACE;

    if ( !m_asking )
        return;
    m_vetoed = true;
    if ( m_vetoReason.IsNULLOrEmpty() )
        m_vetoReason = reason;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetContext::IsAskingChange( void ) const
{GUCEF_TRACE;

    return m_asking;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAssetContext::GetPendingPath( void ) const
{GUCEF_TRACE;

    return m_pendingPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAssetContext::GetVetoReason( void ) const
{GUCEF_TRACE;

    return m_vetoReason;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::SetShown( const CORE::CString& vfsPath, EAssetKind kind, bool addRecent )
{GUCEF_TRACE;

    const bool changed = vfsPath != m_shownPath || kind != m_shownKind;
    m_shownPath = vfsPath;
    m_shownKind = kind;
    if ( addRecent && !vfsPath.IsNULLOrEmpty() )
        AddRecentAsset( vfsPath );
    if ( changed )
        NotifyChanged();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::SetShownKind( EAssetKind kind )
{GUCEF_TRACE;

    if ( kind == m_shownKind )
        return;
    m_shownKind = kind;
    if ( !m_shownPath.IsNULLOrEmpty() )
        NotifyChanged();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::ClearShown( bool notify )
{GUCEF_TRACE;

    const bool changed = !m_shownPath.IsNULLOrEmpty() || ASSETKIND_OTHER != m_shownKind;
    m_shownPath.Clear();
    m_shownKind = ASSETKIND_OTHER;
    m_sourceDescription.Clear();
    m_cookedPath.Clear();
    if ( notify && changed )
        NotifyChanged();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAssetContext::GetShownPath( void ) const
{GUCEF_TRACE;

    return m_shownPath;
}

/*-------------------------------------------------------------------------*/

EAssetKind
CWorkbenchAssetContext::GetShownKind( void ) const
{GUCEF_TRACE;

    return m_shownKind;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetContext::HasShown( void ) const
{GUCEF_TRACE;

    return !m_shownPath.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::SetSource( const CORE::CString& description, const CORE::CString& cookedPath )
{GUCEF_TRACE;

    m_sourceDescription = description;
    m_cookedPath = cookedPath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAssetContext::GetSourceDescription( void ) const
{GUCEF_TRACE;

    return m_sourceDescription;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAssetContext::GetCookedPath( void ) const
{GUCEF_TRACE;

    return m_cookedPath;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::SetLoadState( ELoadState state, const CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CString newProblem = LOADSTATE_FAILED == state ? problem : CORE::CString::Empty;
    if ( state == m_loadState && newProblem == m_loadProblem )
        return;
    m_loadState = state;
    m_loadProblem = newProblem;
    NotifyObservers( LoadStateChangedEvent );
}

/*-------------------------------------------------------------------------*/

CWorkbenchAssetContext::ELoadState
CWorkbenchAssetContext::GetLoadState( void ) const
{GUCEF_TRACE;

    return m_loadState;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAssetContext::GetLoadProblem( void ) const
{GUCEF_TRACE;

    return m_loadProblem;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::SetDirty( EDocument document, bool dirty )
{GUCEF_TRACE;

    if ( document < 0 || document >= DOCUMENT_COUNT || m_dirty[ document ] == dirty )
        return;
    m_dirty[ document ] = dirty;
    NotifyObservers( DirtyStateChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetContext::IsDirty( EDocument document ) const
{GUCEF_TRACE;

    return document >= 0 && document < DOCUMENT_COUNT && m_dirty[ document ];
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetContext::IsAnyDirty( void ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) DOCUMENT_COUNT; ++i )
        if ( m_dirty[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::AddRecentAsset( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( vfsPath.IsNULLOrEmpty() || ( !m_recent.empty() && m_recent[ 0 ] == vfsPath ) )
        return;
    for ( CORE::CString::StringVector::iterator i=m_recent.begin(); i!=m_recent.end(); ++i )
    {
        if ( (*i) == vfsPath )
        {
            m_recent.erase( i );
            break;
        }
    }
    m_recent.insert( m_recent.begin(), vfsPath );
    if ( m_recent.size() > (size_t) MaxRecentAssets )
        m_recent.resize( (size_t) MaxRecentAssets );
    NotifyObservers( RecentAssetsChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetContext::RemoveRecentAsset( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    for ( CORE::CString::StringVector::iterator i=m_recent.begin(); i!=m_recent.end(); ++i )
    {
        if ( (*i) == vfsPath )
        {
            m_recent.erase( i );
            NotifyObservers( RecentAssetsChangedEvent );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::ClearRecentAssets( void )
{GUCEF_TRACE;

    if ( m_recent.empty() )
        return;
    m_recent.clear();
    NotifyObservers( RecentAssetsChangedEvent );
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CWorkbenchAssetContext::GetRecentAssets( void ) const
{GUCEF_TRACE;

    return m_recent;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetContext::SaveRecentAssets( CORE::CDataNode& section ) const
{GUCEF_TRACE;

    section.DelChild( RecentAssetsNodeName );
    return section.SetValuesOfChildByName( RecentAssetsNodeName, m_recent );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAssetContext::LoadRecentAssets( const CORE::CDataNode& section )
{GUCEF_TRACE;

    CORE::CString::StringVector stored;
    const bool found = section.GetValuesOfChildByName( RecentAssetsNodeName, stored );
    CORE::CString::StringVector loaded;
    for ( size_t i=0; i<stored.size() && loaded.size() < (size_t) MaxRecentAssets; ++i )
    {
        bool duplicate = stored[ i ].IsNULLOrEmpty();
        for ( size_t l=0; l<loaded.size() && !duplicate; ++l )
            duplicate = loaded[ l ] == stored[ i ];
        if ( !duplicate )
            loaded.push_back( stored[ i ] );
    }
    if ( loaded != m_recent )
    {
        m_recent = loaded;
        NotifyObservers( RecentAssetsChangedEvent );
    }
    return found;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAssetContext::NotifyChanged( void )
{GUCEF_TRACE;

    CORE::TCloneableString path( m_shownPath );
    NotifyObservers( AssetChangedEvent, &path );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAssetContext::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchAssetContext";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHASSETCONTEXT_H
#define ASSETWORKBENCHLIB_CWORKBENCHASSETCONTEXT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What every mode (workspace) of the workbench works on: the asset that is shown (its VFS path,
 *  its kind and its source: the cooked output or the quick look), its load state, the documents of it that hold edits that are
 *  not saved (the rig edits, the clip being authored), and the assets opened lately (newest first, MaxRecentAssets of them).
 *  The context is not a mode: the modes observe it.
 *
 *  Changing the asset is asked first (RequestChange()): AssetChangingEvent carries the next path, and an observer that holds
 *  edits that are not saved answers by VetoChange() within that notification (it asks its own question; the change is made
 *  again once the user answered). The presenter sets what is shown (SetShown()) once it is shown.
 *
 *  Events:
 *      AssetChangingEvent          TCloneableString: the VFS path that is about to be shown; VetoChange() refuses it
 *      AssetChangedEvent           TCloneableString: the VFS path that is shown now, empty when nothing is
 *      LoadStateChangedEvent       no data: GetLoadState() says something else
 *      DirtyStateChangedEvent      no data: a document became dirty or clean (IsDirty())
 *      RecentAssetsChangedEvent    no data: GetRecentAssets() changed
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAssetContext : public CORE::CObservingNotifier
{
    public:

    static const CORE::CEvent AssetChangingEvent;
    static const CORE::CEvent AssetChangedEvent;
    static const CORE::CEvent LoadStateChangedEvent;
    static const CORE::CEvent DirtyStateChangedEvent;
    static const CORE::CEvent RecentAssetsChangedEvent;

    static void RegisterEvents( void );

    enum ELoadState
    {
        LOADSTATE_NONE = 0  ,   /**< nothing is being opened, nothing failed */
        LOADSTATE_LOADING   ,   /**< an asset is being opened */
        LOADSTATE_LOADED    ,   /**< the asset is shown */
        LOADSTATE_FAILED        /**< the last open failed: GetLoadProblem() */
    };

    /** The documents of an asset that hold edits */
    enum EDocument
    {
        DOCUMENT_RIG = 0    ,   /**< the rig edits (rig edit session) */
        DOCUMENT_CLIP       ,   /**< the clip being authored */

        DOCUMENT_COUNT
    };

    enum EDefaults
    {
        MaxRecentAssets = 12    /**< the assets opened lately that are kept */
    };

    static const CORE::CString RecentAssetsNodeName;    /**< "RecentAssets": the node SaveRecentAssets() writes */

    /** "rig", "clip" */
    static CORE::CString DocumentToString( EDocument document );

    /** "none", "loading", "loaded", "failed" */
    static CORE::CString LoadStateToString( ELoadState state );

    CWorkbenchAssetContext( void );

    virtual ~CWorkbenchAssetContext() GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  Changing the asset
     */

    /** Asks the observers whether the asset may change to 'nextPath' (AssetChangingEvent); false when one vetoed */
    bool RequestChange( const CORE::CString& nextPath );

    /** Within AssetChangingEvent: refuses the change, with the reason (what holds the asset) */
    void VetoChange( const CORE::CString& reason );

    /** Whether AssetChangingEvent is being told now */
    bool IsAskingChange( void ) const;

    /** The path RequestChange() is asking about, empty outside it */
    const CORE::CString& GetPendingPath( void ) const;

    /** The reason of the last veto, empty when the last request was not vetoed */
    const CORE::CString& GetVetoReason( void ) const;

    /*
     *  What is shown
     */

    /** The asset is shown now (AssetChangedEvent when the path or the kind changed); 'addRecent' puts it first in the recent assets */
    void SetShown( const CORE::CString& vfsPath, EAssetKind kind, bool addRecent = false );

    /** The kind of what is shown changed (a folder that turned out to be a pack, a picture that is a texture) */
    void SetShownKind( EAssetKind kind );

    /** Nothing is shown any more; 'notify': AssetChangedEvent with an empty path (not when the next asset follows at once) */
    void ClearShown( bool notify );

    const CORE::CString& GetShownPath( void ) const;

    EAssetKind GetShownKind( void ) const;

    bool HasShown( void ) const;

    /** Where what is shown comes from: the cooked output or the quick look of the original, as a short text; and the cooked file */
    void SetSource( const CORE::CString& description, const CORE::CString& cookedPath );

    const CORE::CString& GetSourceDescription( void ) const;

    const CORE::CString& GetCookedPath( void ) const;

    /*
     *  The load state
     */

    /** LoadStateChangedEvent when it changed; 'problem' for LOADSTATE_FAILED */
    void SetLoadState( ELoadState state, const CORE::CString& problem = CORE::CString::Empty );

    ELoadState GetLoadState( void ) const;

    const CORE::CString& GetLoadProblem( void ) const;

    /*
     *  Documents with edits that are not saved
     */

    /** DirtyStateChangedEvent when it changed */
    void SetDirty( EDocument document, bool dirty );

    bool IsDirty( EDocument document ) const;

    bool IsAnyDirty( void ) const;

    /*
     *  The assets opened lately
     */

    /** Puts the VFS path first (once); the oldest beyond MaxRecentAssets go */
    void AddRecentAsset( const CORE::CString& vfsPath );

    bool RemoveRecentAsset( const CORE::CString& vfsPath );

    void ClearRecentAssets( void );

    /** Newest first */
    const CORE::CString::StringVector& GetRecentAssets( void ) const;

    /** Writes the recent assets as the child RecentAssetsNodeName of the section (replacing it) */
    bool SaveRecentAssets( CORE::CDataNode& section ) const;

    /** Reads what SaveRecentAssets() wrote; false when the section has none */
    bool LoadRecentAssets( const CORE::CDataNode& section );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CWorkbenchAssetContext( const CWorkbenchAssetContext& src );
    CWorkbenchAssetContext& operator=( const CWorkbenchAssetContext& src );

    void NotifyChanged( void );

    private:

    CORE::CString m_shownPath;
    EAssetKind m_shownKind;
    CORE::CString m_sourceDescription;
    CORE::CString m_cookedPath;
    ELoadState m_loadState;
    CORE::CString m_loadProblem;
    bool m_dirty[ DOCUMENT_COUNT ];
    CORE::CString::StringVector m_recent;
    bool m_asking;
    bool m_vetoed;
    CORE::CString m_pendingPath;
    CORE::CString m_vetoReason;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHASSETCONTEXT_H ? */

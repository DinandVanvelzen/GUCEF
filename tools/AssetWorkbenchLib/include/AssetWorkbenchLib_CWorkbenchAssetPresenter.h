/*
 *  AssetWorkbenchLib: the presenter of the workbench: opens an asset into the stage and fills the views and the inspector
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHASSETPRESENTER_H
#define ASSETWORKBENCHLIB_CWORKBENCHASSETPRESENTER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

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
 *  Opens an asset into the stage of the workbench and fills what the views and the inspector show of it: the open of a model,
 *  scene, material, texture, skeleton or particle effect (synchronous, or on a thread of a pool with the views made in pieces
 *  per frame), the cooked output of a model, the presentation of a pack (showcase, scene, effects,
 *  summary) with its jobs, the summary of a folder, the automatic thumbnails, the resource view of a pack and its index.
 *
 *  The shell owns the presenter and the widgets; the presenter owns the views of the content of the stage (material, texture,
 *  scene, particles, showcase) and the state of what is presented. What is shown is kept in the asset context of the shell
 *  (CWorkbenchAssetContext), which the workspaces (modes) observe.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchAssetPresenter : public CORE::CObservingNotifier
{
    public:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchAssetPresenter > TEventCallback;

    explicit CWorkbenchAssetPresenter( CWorkbenchShell& shell );

    virtual ~CWorkbenchAssetPresenter() GUCEF_VIRTUAL_OVERRIDE;

    /** Subscribes to the loaders once the shell built its window (CWorkbenchShell::Initialize()) */
    void Initialize( void );

    /** Lets go of the subscriptions (CWorkbenchShell::Shutdown()); the shell cancels the loaders itself */
    void Shutdown( void );

    /** Follows the bulk conversion: a conversion that ends for what is shown shows it again */
    void ObserveBulkConversion( CBulkConversionController& controller );

    /**
     *  Shows an asset of the mounts in the view that suits its kind; false when it cannot be shown (the reason is in the report).
     *  The synchronous form, on the calling thread: for the command line and the tests. The interface uses OpenAssetAsync()
     */
    bool OpenAsset( const CORE::CString& vfsPath );

    /**
     *  The asynchronous form of OpenAsset(): the file is read, decoded and imported on a thread of a pool (CAssetLoader), and the views
     *  are made on the thread of the renderer in pieces within a budget per frame (Update()), so the interface keeps drawing. The
     *  previous asset stays shown until the new one is ready. Opening something else meanwhile drops this result; the activity service
     *  shows the operation (label: the name of the asset) when it takes longer than the threshold, with a cancel button. The future
     *  is that of the preparation task; the asset is shown when IsOpening() is false again (LoadFinished of GetLoader())
     */
    CORE::CFutureResult OpenAssetAsync( const CORE::CString& vfsPath );

    /** The field of view that every view starts with, in degrees */
    static Float32 GetDefaultFieldOfView( void );

    /**
     *  Shows another file of the model that is shown in its place: a changed copy of it, with the camera as it is; the asset that is
     *  shown stays the model. 'sourceText' is what the inspector says of it. An empty path shows the model itself again. False when the file cannot be
     *  shown: the model itself is shown then, when it still can be. 'scene' is what CSourceModelReader::Read() gives for the file that is to be
     *  shown, or NULL: it is used on a backend that shows source models that way, instead of reading the file here
     */
    bool ShowModelVariant( const CORE::CString& vfsPath, const CORE::CString& sourceText, const ASSETCONVERTER::CAssetScene* scene = GUCEF_NULL );

    /** Whether the shown model came from its cooked output */
    bool IsCookedShown( void ) const;

    /** Ends the asset that is being opened: nothing of it is shown, the previous asset stays */
    void CancelOpening( void );

    /** What is shown stays: something else that is still loading (the presentation of its pack) is not shown when it is ready */
    void KeepShown( void );

    /** Takes what is shown away */
    void CloseAsset( void );

    /**
     *  Shows what a folder of the VFS is in the inspector: a recognised pack (Unity, Godot or Unreal project, MetaHuman package, model pack) with
     *  its engine, version, the files per kind, the size and the entry points. A folder that is no pack is shown only when nothing is open.
     *  False when it shows nothing. A folder that holds archive files is read on a thread of a pool, with the activity indicator, as
     *  listing what is inside them takes time: true then says that it was started (IsReadingFolderSummary()).
     */
    bool ShowFolderSummary( const CORE::CString& vfsFolder );

    /** Whether the summary of a folder is being read on a thread of a pool */
    bool IsReadingFolderSummary( void ) const;

    const CAssetPackSummary& GetPackSummary( void ) const;

    /** Whether a pack that is opened shows its presentation: the command line override when there is one, else the preference (on by default) */
    bool IsPackPresentationEnabled( void ) const;

    /** Switches the preference; it is kept (PreferencesChangedEvent) */
    void SetPackPresentationEnabled( bool enabled );

    /** What the command line says for this run: -1 nothing, 0 off, 1 on; it is not kept */
    void SetPackPresentationOverride( Int32 value );

    Int32 GetPackPresentationOverride( void ) const;

    /** The kind of presentation for the packs of this run (the command line): used when the user did not choose one; not kept. Empty for none */
    void SetPresentationKindOverride( const CORE::CString& kindId );

    /** The presentation of the pack at a VFS folder, as an open does: nothing happens when the presentation is switched off and the request is no explicit one. False when the folder is no recognised pack or nothing was started */
    bool OpenPack( const CORE::CString& vfsFolder, bool explicitRequest );

    /** Shows the presentation of a kind (CPackPresentation::GetKindId(), empty for the remembered choice or the default); a kind that was named is the choice of the user and is remembered */
    bool ShowPackPresentation( const CORE::CString& vfsFolder, const CORE::CString& kindId, bool userChoice );

    /** Forgets the choice for the pack that is shown and shows its default */
    bool ResetPackPresentation( void );

    bool HasPackPresentation( void ) const;

    const CPackPresentation& GetPackPresentation( void ) const;

    /** The kinds that the selector offers for the pack that is shown */
    const GUCEF::vector< CPackPresentation::EKind >& GetOfferedPresentations( void ) const;

    /** The VFS folder of the pack that was opened last */
    const CORE::CString& GetPackRoot( void ) const;

    /** The key of the pack in the settings: its place on the disk */
    CORE::CString GetPackKey( const CORE::CString& vfsFolder ) const;

    CShowcaseView& GetShowcase( void );

    /**
     *  What a click on the 3D view at this point of its surface does while a showcase is shown: the model whose ground cell the
     *  ray of the camera comes down in is selected and the inspector says what it is. The index of that model; -1 for none (the
     *  selection is cleared), and when no showcase or no perspective view is at that point (the selection stays)
     */
    Int32 PickShowcaseModel( Int32 surfaceX, Int32 surfaceY );

    /** Where the conversions of presentations are kept (a folder of the disk) */
    const CORE::CString& GetPackCacheFolder( void ) const;

    /** Loads more models into the showcase (48 more than before); false when the pack has no more */
    bool LoadMoreOfPresentation( void );

    /** Switches the automatic thumbnails (the preference and the store); kept like the other preferences */
    void SetAutomaticThumbnailsEnabled( bool enabled );

    /** Whether a model, scene or pack with current cooked output shows that (on by default); the preference, kept like the others */
    bool IsCookedOutputPreferred( void ) const;

    void SetCookedOutputPreferred( bool preferred );

    /** The source of the model, scene or pack that is shown, as the inspector says it ("cooked Ogre v1 output (gucef-ogre3d)", "quick look: ..."); empty when nothing of that kind is shown */
    CORE::CString GetShownSourceDescription( void ) const;

    /** What the cooked output of the shown asset or pack is (absent, stale, current); an absent output with no reason when nothing was looked for */
    const CCookedOutputResolver::SCookedOutput& GetShownCookedOutput( void ) const;

    /** The line the console command source prints: what is shown, from where, what the cooked output is, and the setting */
    CORE::CString GetSourceReport( void ) const;

    /**
     *  Convert for Ogre: starts the conversion of what is shown into cooked Ogre output (gucef-ogre3d) as a job, and switches the view
     *  to that output when it is done. A pack or asset of the primary store is a convert_pack job of the asset store service (the bulk
     *  conversion, scope the shown asset or the pack); a pack of a local source with an importer is converted into the cache folder as
     *  a request of the loader. False, with the reason in the report, when there is nothing to convert or no way to do it
     *
     *  'cookTarget' is the target to cook for; empty is the target of the window. A pack of a local source is cooked for the target
     *  of the window only
     */
    bool ConvertForOgre( const CORE::CString& cookTarget = CORE::CString::Empty );

    /** Whether Convert for Ogre was started and the view still waits for its result */
    bool IsConvertForOgrePending( void ) const;

    /** The automatic thumbnails: the renders of presentations that the content browser shows when there is no thumbnail of a better kind */
    CAutoThumbnailStore& GetAutoThumbnails( void );

    /** Takes a render of the 3D view now as the automatic thumbnail of the pack or model that is shown; false when it is not worthwhile or switched off */
    bool CaptureAutoThumbnail( void );

    /** Deletes the automatic thumbnails; the number deleted */
    UInt32 ClearAutoThumbnails( void );

    /** Switches the preference; it is kept (PreferencesChangedEvent) */
    void SetOpenPacksInResourceView( bool enabled );

    /** What the command line says for this run (--resource-view, --files-view): -1 nothing, 0 files, 1 resources; it is not kept */
    void SetResourceViewOverride( Int32 value );

    Int32 GetResourceViewOverride( void ) const;

    /** The folder of the resource view the browser goes to once the index of the next pack that is opened is shown (the command line: --resource-path); not kept */
    void SetResourceViewStartPath( const CORE::CString& path );

    /** Whether the content browser shows the resource view now */
    bool IsResourceViewShown( void ) const;

    /** Switches the content browser between the files and the resources of the pack; the choice is kept */
    void ShowResourceView( bool shown );

    /** The file system the resource view shows: the index of the pack that was indexed last */
    CResourceViewFileSystemAccess& GetResourceView( void );

    /** The VFS folder of the pack the resource view shows */
    const CORE::CString& GetResourceViewPack( void ) const;

    /** Gets the index of the pack at the VFS folder in the background (read when fresh, built when missing or stale) and shows it in the resource view; 'redo' forces the build. False when nothing was started */
    bool StartPackIndex( const CORE::CString& vfsFolder, bool redo );

    /** Builds the index of the pack that the resource view shows again (the Re-index action); false without such a pack */
    bool ReIndexPack( void );

    /** Whether an index is being got now */
    bool IsIndexing( void ) const;

    CAssetLoader& GetIndexLoader( void );

    /** What the last index job did: the work gate's decision and the counters */
    const ASSETCONVERTER::CPackIndexRunResult& GetLastIndexResult( void ) const;

    /** The resource a path of the resource view names, as the inspector shows it; false for a folder or a path of the files */
    bool GetResourceOfPath( const CORE::CString& browserPath, ASSETCONVERTER::CPackIndexResource& resource ) const;

    /** Called by the index job on the thread of the renderer: shows the index */
    void ApplyPackIndex( const CORE::CString& vfsFolder, ASSETCONVERTER::CPackIndexDocument& document, const ASSETCONVERTER::CPackIndexRunResult& result );

    bool ShowMaterial( const CORE::CString& vfsPath );

    bool ShowScene( const CORE::CString& vfsPath );

    bool ShowSkeleton( const CORE::CString& vfsPath );

    bool ShowParticles( const CORE::CString& vfsPath );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CWorkbenchShell;
    friend class CPackPresentationJob;
    friend class CPackIndexJob;
    class COpenJob;
    friend class COpenJob;
    class CPackSummaryJob;
    friend class CPackSummaryJob;

    void UnloadViews( void );
    bool ShowModel( const CORE::CString& vfsPath );
    /** 'scene' is the model as a scene for a backend that shows it built in memory (CSourceModelReader), NULL to read it here */
    bool ShowModelLoad( const CORE::CString& vfsPath, CIStagePreparedModel* prepared, const ASSETCONVERTER::CAssetScene* scene );
    void ShowModelFinish( void );
    bool ProbeCooked( const CORE::CString& vfsPath, CCookedOutputResolver::SCookedOutput& cooked ) const;
    void NoteSource( const CORE::CString& vfsPath, const CCookedOutputResolver::SCookedOutput& cooked, bool probed, bool usedCooked );
    bool ShowCooked( const CCookedOutputResolver::SCookedOutput& cooked, CIStagePreparedModel* prepared, bool& isScene );
    void OnBulkNotification( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    bool ReopenShown( const CORE::CString& path );
    bool ShowTexture( const CORE::CString& vfsPath );
    void ShowTextureFinish( void );
    bool ShowOther( EAssetKind kind, const CORE::CString& vfsPath );
    void FinishOpen( EAssetKind kind, const CORE::CString& vfsPath, bool shown );
    void OnLoadFinished( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void StartParticleClip( void );
    void FinishPackPresentation( const CPackPresentation& presentation );
    void FinishShowcase( void );
    void ApplyPresentationCamera( const CPackPresentation& presentation );
    /**
     *  A mesh of Ogre opened as it is (a cooked file of the rig edit cache or of a store, opened from its folder): its material scripts
     *  beside it are parsed, and the folder its pictures are named from (the folder of the cook profile, an ancestor of the mesh) is a
     *  place of the resource group, as ShowCooked() does it for a cooked file that it found itself
     */
    void PrepareNativeMesh( const CORE::CString& path, const CORE::CString& group, const CORE::CString& relative );
    void ApplyPresentationView( const CORE::CString& presetName );
    /** Frames the box that the running effect filled, so that a small flame fills 40 percent of every view; nothing when no effect is shown */
    void FrameEffectExtent( void );
    void PlayFirstClip( void );
    void AppendPresentationInspector( CORE::CDataNode& data ) const;
    void AddPresentationToggle( GUI::CViewportForm::TToggleVector& toggles );
    void ReleaseConversion( void );
    void KeepConversion( const CPackAssetConverter::SRequest& request );
    bool StartPackPresentation( const CORE::CString& vfsFolder, const CORE::CString& requestedId, bool userChoice, CPackPresentation::EKind failedKind, const CORE::CString& failedReason );
    /** The presentation of the pack that m_packSummary was read from */
    bool BeginPackPresentation( const CORE::CString& root, const CORE::CString& requestedId, bool userChoice, CPackPresentation::EKind failedKind, const CORE::CString& failedReason );
    /** Puts m_packSummary into the inspector, when the folder is a pack or nothing else is shown */
    bool PresentFolderSummary( void );
    /** What a summary that was read on a thread of a pool is for */
    void OnPackSummaryRead( CPackSummaryJob& job );
    void UpdateAutoThumbnailCapture( UInt32 deltaInMs );
    /** The VFS path of what a path of the current root of the browser names: that of the resource in the resource view, the path itself elsewhere */
    CORE::CString ResolveBrowserPath( const CORE::CString& path ) const;
    void ShowResourceFolderSummary( const CORE::CString& path );
    void AppendResourceInspector( CORE::CDataNode& data ) const;

    CWorkbenchAssetPresenter( void );
    CWorkbenchAssetPresenter( const CWorkbenchAssetPresenter& src );
    CWorkbenchAssetPresenter& operator=( const CWorkbenchAssetPresenter& src );

    private:

    CWorkbenchShell& m_shell;
    CAssetPackSummary m_packSummary;
    CMaterialView m_material;
    CTextureView m_texture;
    CSceneView m_scene;
    CIStageParticlePreview* m_particles;
    bool m_particleClip;
    UInt32 m_particleTimeInMs;
    UInt32 m_particleInspectorMs;
    CCookedOutputResolver::SCookedOutput m_knownCooked;     /**< the cooked output of a model that was located and compared already: the next open of that model takes it as it is */
    CORE::CString m_knownCookedFor;
    bool m_openStepFailed;
    CORE::CString m_openingPath;
    CShowcaseView m_showcase;
    Int32 m_presentationOverride;
    CPackPresentation m_presentation;
    bool m_hasPresentation;
    CORE::CString m_packRoot;
    CORE::CString m_packKey;
    CORE::CString m_packSource;
    GUCEF::vector< CPackPresentation::EKind > m_offered;
    bool m_presentationJobActive;
    CPackPresentation::EKind m_presentationJobKind;
    UInt32 m_presentationRetries;
    UInt32 m_presentationMaxAssets;
    UInt32 m_autoCaptureFrames;
    CAutoThumbnailStore m_autoThumbnails;
    UInt32 m_autoCaptureCountdownInMs;
    bool m_autoCapturePending;
    CORE::CString m_autoCaptureKey;
    UInt64 m_presentationStartTick;
    CORE::CString m_kindOverride;
    CPackAssetConverter::SRequest m_conversion;
    bool m_hasConversion;
    CAssetLoader m_indexLoader;
    CAssetLoader m_folderSummaryLoader;             /**< reads the folder whose summary the inspector is to show */
    CAssetLoader m_presentationSummaryLoader;       /**< reads the pack that is to be presented */
    Int32 m_resourceViewOverride;
    CORE::CString m_indexingFolder;
    bool m_indexAutoSwitch;
    ASSETCONVERTER::CPackIndexRunResult m_lastIndexResult;
    CORE::CString m_resourceStartPath;
    CORE::CString m_sourceText;
    CORE::CString m_ownSourceText;                  /**< the source text of the model itself while a variant of it is shown */
    bool m_showsVariant;
    bool m_shownIsCooked;                           /**< the shown model came from its cooked output */
    CCookedOutputResolver::SCookedOutput m_cooked;
    bool m_hasCooked;
    CORE::CString m_cookedFor;
    bool m_cookPending;
    CORE::CString m_cookPendingPath;
    bool m_cookForPresentation;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHASSETPRESENTER_H ? */

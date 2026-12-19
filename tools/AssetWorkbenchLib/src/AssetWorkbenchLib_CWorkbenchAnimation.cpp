/*
 *  AssetWorkbenchLib: the animation of the model in the workbench: panel, rig mapping, clip library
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

#include <algorithm>

#include <math.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CTIMELINEFORM_H
#include "gucefGUI_CTimelineForm.h"
#define GUCEF_GUI_CTIMELINEFORM_H
#endif /* GUCEF_GUI_CTIMELINEFORM_H ? */

#ifndef GUCEF_GUI_CREPORTVIEWFORM_H
#include "gucefGUI_CReportViewForm.h"
#define GUCEF_GUI_CREPORTVIEWFORM_H
#endif /* GUCEF_GUI_CREPORTVIEWFORM_H ? */

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#include "AssetConverterLib_CAssetSkeletonBuilder.h"
#define ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H
#endif /* ASSETCONVERTERLIB_CASSETSKELETONBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#include "AssetConverterLib_CRigMappingLookup.h"
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#include "AssetConverterLib_CRigEditDocument.h"
#define ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CRIGEDITDOCUMENT_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#include "AssetConverterLib_CAuthoredClips.h"
#define ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDCLIPS_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H
#include "AssetWorkbenchLib_CPackAssetConverter.h"
#define ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H
#endif /* ASSETWORKBENCHLIB_CPACKASSETCONVERTER_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#include "AssetWorkbenchLib_CWorkbenchShell.h"
#define ASSETWORKBENCHLIB_CWORKBENCHSHELL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHSHELL_H ? */

#ifndef ASSETWORKBENCHLIB_CJOINTEDITTOOL_H
#include "AssetWorkbenchLib_CJointEditTool.h"
#define ASSETWORKBENCHLIB_CJOINTEDITTOOL_H
#endif /* ASSETWORKBENCHLIB_CJOINTEDITTOOL_H ? */

#ifndef ASSETWORKBENCHLIB_CRIGSELECTION_H
#include "AssetWorkbenchLib_CRigSelection.h"
#define ASSETWORKBENCHLIB_CRIGSELECTION_H
#endif /* ASSETWORKBENCHLIB_CRIGSELECTION_H ? */

#include "AssetWorkbenchLib_CWorkbenchAnimation.h"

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

const char* const CWorkbenchAnimation::LibraryMountPoint = "wbpw_cliplibrary";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 StatusIntervalInMs = 250;
const char* const PanelBackground = "24,26,32,225";

GUI::CWidget*
MakeHost( GUI::CGUIContext& context, const char* name, GUI::CWidget* parent, const char* position, const char* size )
{
    GUI::CWidget* host = context.CreateWidget( "Panel", name, parent );
    if ( GUCEF_NULL == host )
        return GUCEF_NULL;
    host->SetProperty( GUI::EWidgetProperty_Position, position );
    host->SetProperty( GUI::EWidgetProperty_Size, size );
    host->SetProperty( GUI::EWidgetProperty_BackgroundColour, PanelBackground );
    host->SetVisibility( false );
    return host;
}

/**
 *  A scrolling body in a host: the form is built in the body, which is as high as the host and never less than the form needs, so
 *  a short 3D view scrolls the form instead of squeezing it
 */
GUI::CWidget*
MakeScrollBody( GUI::CGUIContext& context, GUI::CWidget* host, const char* name, Int32 minimumHeight )
{
    if ( GUCEF_NULL == host )
        return GUCEF_NULL;
    GUI::CWidget* scroll = context.CreateWidget( "ScrollPanel", CORE::CString( name ) + "Scroll", host );
    if ( GUCEF_NULL == scroll )
        return GUCEF_NULL;
    scroll->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    scroll->SetProperty( GUI::EWidgetProperty_Size, "1,0 1,0" );
    GUI::CWidget* body = context.CreateWidget( "Panel", name, scroll );
    if ( GUCEF_NULL == body )
        return GUCEF_NULL;
    body->SetProperty( GUI::EWidgetProperty_Position, "0,0 0,0" );
    body->SetProperty( GUI::EWidgetProperty_Size, "1,0 0," + CORE::Int32ToString( minimumHeight ) );
    body->SetProperty( GUI::EWidgetProperty_BackgroundColour, "0,0,0,0" );
    return body;
}

/** The body as high as its host, at least the minimum */
void
FitScrollBody( GUI::CWidget* host, GUI::CWidget* body, Int32 minimumHeight )
{
    if ( GUCEF_NULL == host || GUCEF_NULL == body || !host->IsVisible() )
        return;
    Int32 height = host->GetRect().height;
    if ( height < minimumHeight )
        height = minimumHeight;
    if ( body->GetRect().height != height )
        body->SetProperty( GUI::EWidgetProperty_Size, "1,0 0," + CORE::Int32ToString( height ) );
}

/** The heights the mapping form and the clip library need: their fixed rows and four rows of their lists */
const Int32 MappingFormMinimumHeight = 360;
const Int32 LibraryFormMinimumHeight = 400;

CORE::CString
OneDecimal( Float32 value )
{
    const Int32 tenths = (Int32) ( value * 10.0f + ( value < 0.0f ? -0.5f : 0.5f ) );
    const Int32 rest = tenths < 0 ? -( tenths % 10 ) : tenths % 10;
    return ( tenths < 0 && tenths > -10 ? CORE::CString( "-0" ) : CORE::Int32ToString( tenths / 10 ) ) + "." + CORE::Int32ToString( rest );
}

/** A name as a file name: letters, digits, '-' and '_', the rest '_' */
CORE::CString
FileNameOf( const CORE::CString& name )
{
    CORE::CString file;
    const char* c = name.C_String();
    for ( UInt32 i=0; i<name.ByteSize()-1; ++i )
    {
        const char ch = c[ i ];
        const bool keep = ( ch >= 'a' && ch <= 'z' ) || ( ch >= 'A' && ch <= 'Z' ) || ( ch >= '0' && ch <= '9' ) || '-' == ch || '_' == ch;
        file += keep ? ch : '_';
    }
    return file.IsNULLOrEmpty() ? CORE::CString( "clip" ) : file;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWorkbenchAnimation::CWorkbenchAnimation( CWorkbenchShell& shell )
    : CORE::CObservingNotifier()
    , m_shell( shell )
    , m_context( GUCEF_NULL )
    , m_panelHost( GUCEF_NULL )
    , m_mappingHost( GUCEF_NULL )
    , m_libraryHost( GUCEF_NULL )
    , m_authoringHost( GUCEF_NULL )
    , m_morphHost( GUCEF_NULL )
    , m_homeHost( GUCEF_NULL )
    , m_mappingBody( GUCEF_NULL )
    , m_libraryBody( GUCEF_NULL )
    , m_panel( GUCEF_NULL )
    , m_mappingForm( GUCEF_NULL )
    , m_libraryForm( GUCEF_NULL )
    , m_authoringForm( GUCEF_NULL )
    , m_morphForm( GUCEF_NULL )
    , m_morphNames()
    , m_morphValues()
    , m_authoring()
    , m_clipDialog( GUCEF_NULL )
    , m_clipPendingOpen()
    , m_clipPendingQuit( false )
    , m_timelineSubscribed( false )
    , m_shownClipLength( 0 )
    , m_shownClipName()
    , m_keyTracks()
    , m_keyTimes()
    , m_shownSettings()
    , m_clipPendingAction()
    , m_framedSource( -1 )
    , m_authoredShown( false )
    , m_authoredTimeInMs( 0 )
    , m_sceneSession( GUCEF_NULL )
    , m_library()
    , m_cacheFolder()
    , m_libraryMounted( false )
    , m_panelWanted( true )
    , m_savePending( false )
    , m_lastStatusTick( 0 )
    , m_top( 8 )
    , m_shownSkeleton( GUCEF_NULL )
    , m_shownSerial( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWorkbenchAnimation::~CWorkbenchAnimation()
{GUCEF_TRACE;

    Shutdown();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWorkbenchAnimation::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CWorkbenchAnimation";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::Build( GUI::CGUIContext& context, GUI::CWidget* viewportHost, const CORE::CString& cacheFolder )
{GUCEF_TRACE;

    // built already, or partly: Shutdown() first
    if ( GUCEF_NULL != m_panel )
        return false;

    if ( GUCEF_NULL == viewportHost )
        return false;
    m_context = &context;
    m_cacheFolder = cacheFolder;
    // the panel at the left of the 3D view, the mapping form and the library at its right (where the chain panel is), above the banner
    m_homeHost = viewportHost;
    m_panelHost = MakeHost( context, "AnimationPanelHost", viewportHost, "0,8 0,8", "0,300 1,-44" );
    m_mappingHost = MakeHost( context, "RigMappingHost", viewportHost, "1,-468 0,8", "0,460 1,-44" );
    m_libraryHost = MakeHost( context, "ClipLibraryHost", viewportHost, "1,-528 0,8", "0,520 1,-44" );
    m_authoringHost = MakeHost( context, "ClipAuthoringHost", viewportHost, "1,-388 0,8", "0,380 1,-44" );
    m_morphHost = MakeHost( context, "MorphWeightsHost", viewportHost, "1,-328 0,8", "0,320 1,-44" );
    if ( GUCEF_NULL == m_panelHost || GUCEF_NULL == m_mappingHost || GUCEF_NULL == m_libraryHost || GUCEF_NULL == m_authoringHost || GUCEF_NULL == m_morphHost )
        return false;
    m_panel = GUCEF_NEW CAnimationPanelForm( &context );
    m_mappingForm = GUCEF_NEW CRigMappingForm( &context );
    m_libraryForm = GUCEF_NEW CClipLibraryForm( &context );
    m_authoringForm = GUCEF_NEW CClipAuthoringForm( &context );
    m_morphForm = GUCEF_NEW CMorphWeightsForm( &context );
    m_mappingBody = MakeScrollBody( context, m_mappingHost, "RigMappingBody", MappingFormMinimumHeight );
    m_libraryBody = MakeScrollBody( context, m_libraryHost, "ClipLibraryBody", LibraryFormMinimumHeight );
    if ( !m_panel->Build( m_panelHost ) || !m_mappingForm->Build( m_mappingBody ) || !m_libraryForm->Build( m_libraryBody ) || !m_authoringForm->Build( m_authoringHost ) || !m_morphForm->Build( m_morphHost ) )
        return false;
    TEventCallback morphCallback( this, &CWorkbenchAnimation::OnMorphFormEvent );
    SubscribeTo( m_morphForm, CMorphWeightsForm::WeightChangedEvent, morphCallback );
    SubscribeTo( m_morphForm, CMorphWeightsForm::ResetRequestedEvent, morphCallback );
    SubscribeTo( m_morphForm, CMorphWeightsForm::CloseRequestedEvent, morphCallback );
    TEventCallback authoringCallback( this, &CWorkbenchAnimation::OnAuthoringFormEvent );
    SubscribeTo( m_authoringForm, CClipAuthoringForm::ActionRequestedEvent, authoringCallback );
    TEventCallback changedCallback( this, &CWorkbenchAnimation::OnAuthoringChanged );
    SubscribeTo( &m_authoring, CClipAuthoring::ChangedEvent, changedCallback );
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL != timeline )
    {
        TEventCallback keysCallback( this, &CWorkbenchAnimation::OnTimelineKeysEvent );
        SubscribeTo( timeline, GUI::CTimelineForm::KeysMoveRequestedEvent, keysCallback );
        SubscribeTo( timeline, GUI::CTimelineForm::KeysDeleteRequestedEvent, keysCallback );
        SubscribeTo( timeline, GUI::CTimelineForm::ClipSelectedEvent, keysCallback );
        SubscribeTo( timeline, GUI::CTimelineForm::TimeChangedEvent, keysCallback );
        m_timelineSubscribed = true;
    }
    TEventCallback panelCallback( this, &CWorkbenchAnimation::OnPanelEvent );
    SubscribeTo( m_panel, CAnimationPanelForm::ParameterChangedEvent, panelCallback );
    SubscribeTo( m_panel, CAnimationPanelForm::TriggerPressedEvent, panelCallback );
    SubscribeTo( m_panel, CAnimationPanelForm::RootMotionChangedEvent, panelCallback );
    SubscribeTo( m_panel, CAnimationPanelForm::LayerClipChangedEvent, panelCallback );
    SubscribeTo( m_panel, CAnimationPanelForm::ActionRequestedEvent, panelCallback );
    TEventCallback mappingCallback( this, &CWorkbenchAnimation::OnMappingFormEvent );
    SubscribeTo( m_mappingForm, CRigMappingForm::MappingChangedEvent, mappingCallback );
    SubscribeTo( m_mappingForm, CRigMappingForm::SaveRequestedEvent, mappingCallback );
    SubscribeTo( m_mappingForm, CRigMappingForm::RevertRequestedEvent, mappingCallback );
    SubscribeTo( m_mappingForm, CRigMappingForm::CloseRequestedEvent, mappingCallback );
    TEventCallback libraryCallback( this, &CWorkbenchAnimation::OnLibraryFormEvent );
    SubscribeTo( m_libraryForm, CClipLibraryForm::PreviewRequestedEvent, libraryCallback );
    SubscribeTo( m_libraryForm, CClipLibraryForm::RescanRequestedEvent, libraryCallback );
    SubscribeTo( m_libraryForm, CClipLibraryForm::CloseRequestedEvent, libraryCallback );
    SubscribeTo( m_libraryForm, CClipLibraryForm::EditRequestedEvent, libraryCallback );
    m_libraryForm->SetLibrary( &m_library );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::Shutdown( void )
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_authoring.Close();
    GUCEF_DELETE m_clipDialog;
    m_clipDialog = GUCEF_NULL;
    GUCEF_DELETE m_authoringForm;
    m_authoringForm = GUCEF_NULL;
    m_authoringHost = GUCEF_NULL;
    GUCEF_DELETE m_morphForm;
    m_morphForm = GUCEF_NULL;
    m_morphHost = GUCEF_NULL;
    m_mappingBody = GUCEF_NULL;
    m_libraryBody = GUCEF_NULL;
    if ( GUCEF_NULL != m_sceneSession )
    {
        m_sceneSession->End();
        GUCEF_DELETE m_sceneSession;
        m_sceneSession = GUCEF_NULL;
    }
    GUCEF_DELETE m_panel;
    m_panel = GUCEF_NULL;
    GUCEF_DELETE m_mappingForm;
    m_mappingForm = GUCEF_NULL;
    GUCEF_DELETE m_libraryForm;
    m_libraryForm = GUCEF_NULL;
    m_panelHost = GUCEF_NULL;
    m_mappingHost = GUCEF_NULL;
    m_libraryHost = GUCEF_NULL;
    m_context = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::PlaceForms( Int32 top )
{GUCEF_TRACE;

    if ( top == m_top || GUCEF_NULL == m_panelHost )
        return;
    m_top = top;
    // above the banner of the rig edit at the bottom of the view
    const CORE::CString y = "0," + CORE::Int32ToString( top );
    const CORE::CString height = "1," + CORE::Int32ToString( -( top + 36 ) );
    // a host a mode docked elsewhere keeps the place the mode gave it
    GUI::CWidget* hosts[] = { m_panelHost, m_mappingHost, m_libraryHost, m_authoringHost, m_morphHost };
    const char* const x[] = { "0,8 ", "1,-468 ", "1,-528 ", "1,-388 ", "1,-328 " };
    const char* const width[] = { "0,300 ", "0,460 ", "0,520 ", "0,380 ", "0,320 " };
    for ( UInt32 i=0; i<5; ++i )
    {
        if ( hosts[ i ]->GetParentWidget() != m_homeHost )
            continue;
        hosts[ i ]->SetProperty( GUI::EWidgetProperty_Position, CORE::CString( x[ i ] ) + y );
        hosts[ i ]->SetProperty( GUI::EWidgetProperty_Size, CORE::CString( width[ i ] ) + height );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::Report( bool ok, const CORE::CString& message, const CORE::CString& details )
{GUCEF_TRACE;

    GUI::CReportViewForm* report = m_shell.GetReport();
    if ( GUCEF_NULL != report )
        report->AddEntry( ok ? GUI::CReportViewForm::SEVERITY_INFO : GUI::CReportViewForm::SEVERITY_WARNING, m_shell.GetShownPath(), message, details );
    if ( ok )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchAnimation: " << message << ": " << details );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchAnimation: " << message << ": " << details );
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::Update( void )
{GUCEF_TRACE;

    // a model with another skeleton is shown (another model, or the same one as a rig edit builds it), or none
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const void* skeleton = ASSETKIND_MODEL == m_shell.GetShownKind() && animator.IsAttached() ? (const void*) animator.GetSkeleton().GetPointerAlways() : GUCEF_NULL;
    if ( skeleton != m_shownSkeleton || ( GUCEF_NULL != skeleton && animator.GetAttachSerial() != m_shownSerial ) )
    {
        m_shownSkeleton = skeleton;
        m_shownSerial = animator.GetAttachSerial();
        if ( GUCEF_NULL != skeleton )
            OnModelShown();
        else
            OnModelClosed();
    }

    // a session that read the scene for a save ends outside its own event
    if ( GUCEF_NULL != m_sceneSession )
    {
        m_sceneSession->Update();
        if ( !m_savePending && !m_sceneSession->IsLoading() )
        {
            m_sceneSession->End();
            GUCEF_DELETE m_sceneSession;
            m_sceneSession = GUCEF_NULL;
        }
    }
    UpdateVisibility();
    // a model with morph targets can have their weights set by hand; the form follows what plays
    const CModelView& model = m_shell.GetModelView();
    const bool morphs = ASSETKIND_MODEL == m_shell.GetShownKind() && model.HasMorphWeights();
    if ( GUCEF_NULL != m_panel )
        m_panel->SetMorphWeightsAvailable( morphs );
    if ( IsMorphWeightsFormShown() )
    {
        if ( morphs )
            ShowMorphWeights();
        else
            CloseMorphWeightsForm();
    }
    FitScrollBody( m_mappingHost, m_mappingBody, MappingFormMinimumHeight );
    FitScrollBody( m_libraryHost, m_libraryBody, LibraryFormMinimumHeight );
    const UInt64 now = MT::PrecisionTickCount();
    if ( IsPanelShown() && ( now - m_lastStatusTick ) * 1000 >= (UInt64) StatusIntervalInMs * MT::PrecisionTimerResolution() )
    {
        m_lastStatusTick = now;
        ShowPanelStatus();
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::IsBusy( void ) const
{GUCEF_TRACE;

    return m_savePending;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnModelShown( void )
{GUCEF_TRACE;

    CloseMappingForm();
    CloseLibraryForm();
    CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    // the clip being authored stays with its model (rebuilt for a joint edit); another model ends it
    if ( m_authoring.IsOpen() )
    {
        if ( m_authoring.GetModelPath() == m_shell.GetShownPath() && animator.IsAttached() )
        {
            const bool shown = m_authoredShown;
            const UInt32 time = m_authoredTimeInMs;
            // the rebuilt skeleton (the cooker's) may differ by a bone that is not keyed: the keys go by bone name
            m_authoring.SetSkeleton( animator.GetSkeleton() );
            m_shownClipLength = 0;
            OnAuthoringChanged( &m_authoring, CClipAuthoring::ChangedEvent, GUCEF_NULL );
            CORE::CString problem;
            GUI::CTimelineForm* timeline = m_shell.GetTimeline();
            if ( shown && animator.GetAuthoredIndex() >= 0 )
            {
                if ( !Play( animator.GetSources()[ animator.GetAuthoredIndex() ].name, problem ) )
                    Say( false, "The clip cannot be shown on the rebuilt model: " + problem );
                else
                if ( GUCEF_NULL != timeline )
                {
                    timeline->Pause();
                    timeline->SetTime( time );
                }
            }
        }
        else
        {
            if ( m_authoring.IsModified() )
                Report( false, "Clip changes dropped", "The clip " + m_authoring.GetEditor().GetInfo().name + " of " + m_authoring.GetModelPath() + " was not saved before another model opened" );
            CloseClip();
        }
    }
    if ( animator.IsAttached() )
    {
        CORE::CString vfsPath, location;
        if ( GetMappingDocument( vfsPath, location ) && GetMappingReadPath( vfsPath ) )
        {
            CORE::CString problem;
            if ( LoadMapping( problem ) )
                Report( true, "Rig mapping read", location + ": " + animator.DescribeMapping() );
            else
                Report( false, "The rig mapping cannot be used", problem );
        }
        // after the mapping, which role space clips are played through
        m_assetClipKey.Clear();
        RefreshAssetClips();
    }
    UpdateVisibility();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnModelClosed( void )
{GUCEF_TRACE;

    CloseMappingForm();
    CloseLibraryForm();
    // a model that goes for a moment (rebuilt for a joint edit) keeps its clip; OnModelShown() decides
    UpdateVisibility();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnSourceSelected( void )
{GUCEF_TRACE;

    ShowPanelSource();
    UpdateVisibility();
    ShowKeyTracks();
    // a source that starts: the whole model in view
    const Int32 selected = m_shell.GetModelView().GetAnimator().GetSelected();
    if ( selected >= 0 && selected != m_framedSource )
        FrameModelIfCut();
    m_framedSource = selected;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::FrameModelIfCut( void )
{GUCEF_TRACE;

    CModelView& model = m_shell.GetModelView();
    CIWorkbenchStage& stage = m_shell.GetStage();
    CStageCameraState camera;
    UInt32 left = 0, top = 0, width = 0, height = 0;
    if ( !model.IsLoaded() || ASSETKIND_MODEL != m_shell.GetShownKind() || !stage.GetViewCamera( 0, camera ) || !stage.GetViewRect( 0, left, top, width, height ) ||
         0 == width || 0 == height || CWorkbenchViewLayout::PROJECTION_PERSPECTIVE != camera.GetProjection() )
        return;
    GEOMETRY::CTAxisAlignedBox3D< Float32 > box;
    stage.GetContentBounds( box );
    if ( box.IsEmpty() )
        return;
    // the corners of the box in the space of the camera, which looks down its negative z axis
    const MATH::CTQuaternion< Float32 > toCamera = camera.GetOrientation().Conjugate();
    const Float32 tanHalf = tanf( camera.GetFieldOfViewDegrees() * 0.5f * 0.017453292f );
    const Float32 aspect = (Float32) width / (Float32) height;
    for ( UInt32 c=0; c<8; ++c )
    {
        const GEOMETRY::CTAxisAlignedBox3D< Float32 >::TPoint corner = box.GetCorner( c );
        const MATH::CTVector3D< Float32 > local = toCamera * ( MATH::CTVector3D< Float32 >( corner.x, corner.y, corner.z ) - camera.GetPosition() );
        const Float32 depth = -local.z;
        const bool visible = depth >= camera.GetNearClip() && depth <= camera.GetFarClip() &&
                             fabsf( local.y ) <= depth * tanHalf && fabsf( local.x ) <= depth * tanHalf * aspect;
        if ( visible )
            continue;
        // a part of the model is out of view (a joint was framed close up): the whole model
        model.FrameInController( m_shell.GetController() );
        m_shell.GetStage().MarkDirty();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchAnimation: The model was partly out of view when its animation started: framed as a whole" );
        return;
    }
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::UpdateVisibility( void )
{GUCEF_TRACE;

    // over the 3D view while something plays and it is wanted; docked by a mode it is always there (the mode shows its page)
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    // a model without a skeleton has the panel for its morph targets
    const bool plays = animator.IsAttached() ? animator.GetSelected() >= 0 : m_shell.GetModelView().HasMorphWeights();
    const bool shown = IsDocked( m_panelHost ) || ( m_panelWanted && ASSETKIND_MODEL == m_shell.GetShownKind() && plays );
    if ( GUCEF_NULL != m_panelHost && shown != m_panelHost->IsVisible() )
        m_panelHost->SetVisibility( shown );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::IsDocked( const GUI::CWidget* host ) const
{GUCEF_TRACE;

    return GUCEF_NULL != host && GUCEF_NULL != m_homeHost && host->GetParentWidget() != m_homeHost;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::ShowPanelSource( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_panel )
        return;
    const CModelView& model = m_shell.GetModelView();
    const CModelAnimator& animator = model.GetAnimator();
    if ( !animator.IsAttached() )
    {
        // no skeleton: the pose animations of the mesh play on its morph targets
        const Int32 clip = model.GetSelectedClip();
        if ( model.HasMorphClips() && clip >= 0 && clip < (Int32) model.GetClips().size() )
            m_panel->SetSource( model.GetClips()[ clip ].name, "a pose animation of the mesh: it sets the weights of the morph targets" );
        else
            m_panel->SetSource( "Morph targets", model.HasMorphClips() ? "Choose a pose animation in the list of the time line, or set the weights by hand" : "Set the weights by hand" );
        m_panel->SetParameters( GUCEF_NULL );
        m_panel->SetLayerClips( CORE::CString::StringVector(), CORE::CString::Empty, false );
        return;
    }
    const Int32 selected = animator.GetSelected();
    if ( selected < 0 || selected >= (Int32) animator.GetSources().size() )
    {
        m_panel->SetSource( "Animation", IsDocked( m_panelHost ) ? "Choose a clip, motion or graph in the Clips panel" : "Choose an animation in the list of the time line" );
        m_panel->SetParameters( GUCEF_NULL );
        m_panel->SetLayerClips( CORE::CString::StringVector(), CORE::CString::Empty, false );
        return;
    }
    const CModelAnimator::SSource& source = animator.GetSources()[ selected ];
    m_panel->SetSource( source.name, source.description );
    m_panel->SetParameters( animator.GetParameters() );
    m_panel->SetRootMotionMode( (Int32) animator.GetRootMotionMode() );
    CORE::CString::StringVector motions;
    for ( UInt32 m=0; m<ANIMATION::CHumanoidPlaceholderClips::GetMotionCount(); ++m )
        motions.push_back( ANIMATION::CHumanoidPlaceholderClips::GetMotionName( m ) );
    m_panel->SetLayerClips( motions, animator.GetLayerClip(), animator.HasLayerClip() );
    ShowPanelStatus();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::ShowPanelStatus( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_panel )
        return;
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( !animator.IsAttached() )
    {
        m_panel->SetStatus( CORE::UInt32ToString( m_shell.GetModelView().GetMorphApplier().GetWeightCount() ) + " morph targets" );
        return;
    }
    if ( GUCEF_NULL != animator.GetParameters() )
        m_panel->ShowValues( *animator.GetParameters() );
    CORE::CString status = "Mapping: " + animator.DescribeMapping();
    if ( ANIMATION::ROOTMOTIONMODE_IN_PLACE != animator.GetRootMotionMode() )
    {
        const ANIMATION::SRootMotionSample root = animator.GetRootMotionTotal();
        status += "\nRoot moved x " + OneDecimal( root.x ) + ", z " + OneDecimal( root.z ) + " m, turned " + OneDecimal( root.yaw * 57.29578f ) + " degrees";
    }
    const CORE::CString::StringVector& events = animator.GetEventLog();
    if ( !events.empty() )
        status += "\nEvent: " + events.back();
    m_panel->SetStatus( status );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::Play( const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    CModelView& model = m_shell.GetModelView();
    CModelAnimator& animator = model.GetAnimator();
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || !animator.IsAttached() )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    Int32 index = -1;
    if ( !name.Equals( "none", false ) && "-1" != name )
    {
        index = animator.FindSource( name );
        if ( index < 0 )
        {
            problem = "there is no animation " + name + " (anim list shows them)";
            return false;
        }
    }
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL != timeline && timeline->GetSelectedClip() != index )
        timeline->SelectClip( index );
    else
    {
        model.SelectClip( index );
        OnSourceSelected();
    }
    if ( animator.GetSelected() != index )
    {
        problem = "the animation cannot be played on this skeleton (the report says why)";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::RefreshTimeline( void )
{GUCEF_TRACE;

    CModelView& model = m_shell.GetModelView();
    model.RefreshClips();
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL == timeline || ASSETKIND_MODEL != m_shell.GetShownKind() )
        return;
    const Int32 selected = model.GetAnimator().GetSelected();
    const UInt32 time = timeline->GetTime();
    const bool playing = timeline->IsPlaying();
    GUI::CTimelineForm::TClipVector clips;
    const CModelView::TClipVector& modelClips = model.GetClips();
    for ( size_t i=0; i<modelClips.size(); ++i )
        clips.push_back( GUI::CTimelineForm::TClip( modelClips[ i ].name, modelClips[ i ].lengthInMs ) );
    // the list changes without a selection event: what plays stays selected
    timeline->SetClips( clips );
    if ( selected >= 0 )
    {
        timeline->SelectClip( selected );
        // what plays goes on at its time
        timeline->SetTime( time );
        if ( playing )
            timeline->Play();
    }
    OnSourceSelected();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::SetPanelWanted( bool wanted )
{GUCEF_TRACE;

    m_panelWanted = wanted;
    UpdateVisibility();
}

/*-------------------------------------------------------------------------*/

bool CWorkbenchAnimation::IsPanelWanted( void ) const { return m_panelWanted; }
bool CWorkbenchAnimation::IsPanelShown( void ) const { return GUCEF_NULL != m_panelHost && m_panelHost->IsVisible(); }
CAnimationPanelForm* CWorkbenchAnimation::GetPanel( void ) const { return m_panel; }
GUI::CWidget* CWorkbenchAnimation::GetPanelHost( void ) const { return m_panelHost; }
GUI::CWidget* CWorkbenchAnimation::GetMappingHost( void ) const { return m_mappingHost; }
GUI::CWidget* CWorkbenchAnimation::GetLibraryHost( void ) const { return m_libraryHost; }
GUI::CWidget* CWorkbenchAnimation::GetAuthoringHost( void ) const { return m_authoringHost; }
GUI::CWidget* CWorkbenchAnimation::GetMorphWeightsHost( void ) const { return m_morphHost; }
bool CWorkbenchAnimation::IsMorphWeightsFormShown( void ) const { return GUCEF_NULL != m_morphHost && m_morphHost->IsVisible(); }
CMorphWeightsForm* CWorkbenchAnimation::GetMorphWeightsForm( void ) const { return m_morphForm; }
bool CWorkbenchAnimation::IsMappingFormShown( void ) const { return GUCEF_NULL != m_mappingHost && m_mappingHost->IsVisible(); }
CRigMappingForm* CWorkbenchAnimation::GetMappingForm( void ) const { return m_mappingForm; }
bool CWorkbenchAnimation::IsLibraryFormShown( void ) const { return GUCEF_NULL != m_libraryHost && m_libraryHost->IsVisible(); }
CClipLibraryForm* CWorkbenchAnimation::GetLibraryForm( void ) const { return m_libraryForm; }
ANIMATION::CAnimationClipLibrary& CWorkbenchAnimation::GetLibrary( void ) { return m_library; }

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnPanelEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CModelView& model = m_shell.GetModelView();
    CModelAnimator& animator = model.GetAnimator();
    const CORE::TCloneableString* text = static_cast< const CORE::TCloneableString* >( eventData );
    CORE::CString problem;
    if ( CAnimationPanelForm::ParameterChangedEvent == eventId && GUCEF_NULL != text )
    {
        const CORE::CString& data = text->GetData();
        const Int32 equals = data.HasChar( '=', true );
        if ( equals > 0 && !animator.SetParameter( data.SubstrFromRange( 0, (UInt32) equals ), data.SubstrFromRange( (UInt32) equals + 1, data.Length() ), problem ) )
            Report( false, "The parameter cannot be set", problem );
    }
    else
    if ( CAnimationPanelForm::TriggerPressedEvent == eventId && GUCEF_NULL != text )
    {
        if ( !animator.SetParameter( text->GetData(), "fire", problem ) )
            Report( false, "The trigger cannot be fired", problem );
    }
    else
    if ( CAnimationPanelForm::RootMotionChangedEvent == eventId )
    {
        const CORE::TCloneableInt32* mode = static_cast< const CORE::TCloneableInt32* >( eventData );
        if ( GUCEF_NULL != mode )
            animator.SetRootMotionMode( (ANIMATION::TRootMotionMode) mode->GetData() );
    }
    else
    if ( CAnimationPanelForm::LayerClipChangedEvent == eventId && GUCEF_NULL != text )
    {
        if ( !animator.SetLayerClip( text->GetData(), problem ) )
            Report( false, "The layer clip cannot be changed", problem );
    }
    else
    if ( CAnimationPanelForm::ActionRequestedEvent == eventId && GUCEF_NULL != text )
    {
        const bool done = "map" == text->GetData() ? OpenMappingForm( problem ) : ( "morph" == text->GetData() ? OpenMorphWeightsForm( problem ) : OpenLibraryForm( problem ) );
        if ( !done )
            Report( false, "The form cannot be opened", problem );
        return;
    }
    // a paused view shows the change at once
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL != timeline && !timeline->IsPlaying() )
        model.SetClipTime( (UInt32) ( animator.GetTime() * 1000.0 + 0.5 ), false );
    ShowPanelStatus();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::OpenMappingForm( CORE::CString& problem )
{GUCEF_TRACE;

    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( GUCEF_NULL == m_mappingForm || ASSETKIND_MODEL != m_shell.GetShownKind() || !animator.IsAttached() )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    // the forms share the place over the 3D view: one at a time there; a form a mode docked stays
    if ( !IsDocked( m_libraryHost ) )
        CloseLibraryForm();
    if ( !IsDocked( m_authoringHost ) )
        CloseAuthoringForm();
    CloseMorphWeightsForm();
    m_mappingForm->SetData( *animator.GetSkeleton(), animator.GetProposal(), animator.GetMapping().IsNULL() ? animator.GetProposal().mapping : *animator.GetMapping() );
    CORE::CString vfsPath, location;
    m_mappingForm->SetDocument( GetMappingDocument( vfsPath, location ) ? location : CORE::CString::Empty );
    m_mappingForm->SetStatus( "Select a role to change its bone" );
    m_mappingHost->SetVisibility( true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::CloseMappingForm( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_mappingHost )
        m_mappingHost->SetVisibility( false );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnMappingFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    CORE::CString problem;
    if ( CRigMappingForm::MappingChangedEvent == eventId )
    {
        if ( !animator.SetMapping( m_mappingForm->GetMapping(), problem ) )
            m_mappingForm->SetStatus( "Not in use yet: " + problem );
        else
            RefreshTimeline();
    }
    else
    if ( CRigMappingForm::SaveRequestedEvent == eventId )
    {
        if ( !SaveMapping( problem ) )
            m_mappingForm->SetStatus( problem );
    }
    else
    if ( CRigMappingForm::RevertRequestedEvent == eventId )
    {
        CORE::CString ignored;
        const ANIMATION::CRigMapping original = animator.GetProposal().mapping;
        if ( !LoadMapping( ignored ) )
            animator.SetMapping( original, ignored );
        RefreshTimeline();
        OpenMappingForm( ignored );
        m_mappingForm->SetStatus( "Back to the mapping as it was read or proposed" );
    }
    else
    if ( CRigMappingForm::CloseRequestedEvent == eventId )
        CloseMappingForm();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::GetMappingDocument( CORE::CString& vfsPath, CORE::CString& location ) const
{GUCEF_TRACE;

    CRigEditSession::SPlace place;
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || !m_shell.GetRigEditPlace( m_shell.GetShownPath(), place ) )
        return false;
    const CORE::CString& suffix = ASSETCONVERTER::CRigEditDocument::FileSuffix;
    if ( !place.documentVfsPath.EndsWith( suffix ) )
        return false;
    vfsPath = place.documentVfsPath.SubstrFromRange( 0, place.documentVfsPath.Length() - suffix.Length() ) + ASSETCONVERTER::CRigMappingLookup::FileSuffix;
    location = place.documentLocation.EndsWith( suffix ) ? place.documentLocation.SubstrFromRange( 0, place.documentLocation.Length() - suffix.Length() ) + ASSETCONVERTER::CRigMappingLookup::FileSuffix
                                                         : vfsPath;
    if ( place.quickLook )
        CPackAssetConverter::Mount( place.cookRequest );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::GetMappingReadPath( CORE::CString& vfsPath ) const
{GUCEF_TRACE;

    CORE::CString location;
    if ( !GetMappingDocument( vfsPath, location ) )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.FileExists( vfsPath ) )
        return true;
    // a store asset whose working copy has no mapping: the mapping of the service
    CRigEditSession::SPlace place;
    const CORE::CString& suffix = ASSETCONVERTER::CRigEditDocument::FileSuffix;
    if ( !m_shell.GetRigEditPlace( m_shell.GetShownPath(), place ) || !place.baseDocumentVfsPath.EndsWith( suffix ) )
        return false;
    vfsPath = place.baseDocumentVfsPath.SubstrFromRange( 0, place.baseDocumentVfsPath.Length() - suffix.Length() ) + ASSETCONVERTER::CRigMappingLookup::FileSuffix;
    return vfs.FileExists( vfsPath );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::LoadMapping( CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString vfsPath, location;
    if ( !GetMappingDocument( vfsPath, location ) )
    {
        problem = "the model has no place for a mapping file";
        return false;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer buffer;
    if ( !GetMappingReadPath( vfsPath ) || !vfs.LoadFile( buffer, vfsPath, "rb" ) )
    {
        problem = "there is no mapping file " + location;
        return false;
    }
    CORE::CDynamicBufferAccess access( buffer );
    ANIMATION::CRigMapping mapping;
    const ANIMATION::CRigMappingJsonCodec codec;
    if ( !codec.ReadRigMapping( access, mapping ) )
    {
        problem = "the file " + location + " is not a rig mapping";
        return false;
    }
    return SetMapping( mapping, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::SetMapping( const ANIMATION::CRigMapping& mapping, CORE::CString& problem )
{GUCEF_TRACE;

    CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || !animator.IsAttached() )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    if ( !animator.SetMapping( mapping, problem ) )
        return false;
    RefreshTimeline();
    // the form shows what is in use, so that its save writes this mapping
    if ( IsMappingFormShown() && GUCEF_NULL != m_mappingForm && !animator.GetMapping().IsNULL() )
        m_mappingForm->SetData( *animator.GetSkeleton(), animator.GetProposal(), *animator.GetMapping() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::SaveMapping( CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString vfsPath, location;
    if ( !GetMappingDocument( vfsPath, location ) )
    {
        problem = "the model has no place for a mapping file";
        return false;
    }
    if ( m_shell.GetModelView().GetAnimator().GetMapping().IsNULL() && !IsMappingFormShown() )
    {
        problem = "there is no mapping to save";
        return false;
    }
    // the converter names the skeleton by the hash of its own skeleton: the scene of the model, as the converter reads it
    CRigEditSession& session = m_shell.GetRigEditSession();
    if ( session.IsActive() )
        return WriteMapping( session.GetScene(), problem );
    if ( m_savePending )
        return true;
    CRigEditSession::SPlace place;
    m_shell.GetRigEditPlace( m_shell.GetShownPath(), place );
    if ( GUCEF_NULL == m_sceneSession )
    {
        m_sceneSession = GUCEF_NEW CRigEditSession( &m_shell.GetActivityService() );
        TEventCallback callback( this, &CWorkbenchAnimation::OnSceneLoaded );
        SubscribeTo( m_sceneSession, CRigEditSession::LoadedEvent, callback );
    }
    if ( !m_sceneSession->Begin( place, CRigEditSession::MODE_POSE ) )
    {
        problem = "the model cannot be read for its skeleton: " + m_sceneSession->GetProblem();
        return false;
    }
    m_savePending = true;
    if ( GUCEF_NULL != m_mappingForm )
        m_mappingForm->SetStatus( "Reading the skeleton of the model as the converter does, then writing " + location );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnSceneLoaded( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( !m_savePending || GUCEF_NULL == m_sceneSession )
        return;
    m_savePending = false;
    CORE::CString problem;
    if ( !m_sceneSession->IsActive() )
        problem = "the model cannot be read for its skeleton: " + m_sceneSession->GetProblem();
    else
        WriteMapping( m_sceneSession->GetScene(), problem );
    if ( !problem.IsNULLOrEmpty() && !m_sceneSession->IsActive() )
        Report( false, "The rig mapping cannot be saved", problem );
    if ( !problem.IsNULLOrEmpty() && GUCEF_NULL != m_mappingForm )
        m_mappingForm->SetStatus( problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::WriteMapping( const ASSETCONVERTER::CAssetScene& scene, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString vfsPath, location;
    if ( !GetMappingDocument( vfsPath, location ) )
    {
        problem = "the model has no place for a mapping file";
        return false;
    }
    ASSETCONVERTER::CAssetSkeletonBuilder::TSkinGroupVector groups;
    ASSETCONVERTER::CAssetSkeletonBuilder::GroupSkins( scene, groups );
    ANIMATION::CSkeletonDefinition skeleton;
    ASSETCONVERTER::CAssetSkeletonBuilder::TJointVector joints;
    CRigEditSession::SPlace place;
    m_shell.GetRigEditPlace( m_shell.GetShownPath(), place );
    if ( groups.empty() || !ASSETCONVERTER::CAssetSkeletonBuilder::Build( scene, groups[ 0 ], place.assetPath, skeleton, joints, GUCEF_NULL ) )
    {
        problem = "the converter finds no skeleton in the model";
        Report( false, "The rig mapping cannot be saved", problem );
        return false;
    }
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    ANIMATION::CRigMapping mapping = IsMappingFormShown() ? m_mappingForm->GetMapping() : *animator.GetMapping();
    mapping.SetSkeleton( skeleton );
    mapping.skeletonPath = place.assetPath;
    ANIMATION::CRigMapping::TStringVector problems;
    const ANIMATION::CRigProfileRegistry& profiles = ANIMATION::CAnimationGlobal::Instance()->GetRigProfileRegistry();
    if ( !mapping.ValidateAgainst( profiles, skeleton, &problems ) )
    {
        problem = "the mapping does not fit the skeleton the converter makes";
        for ( size_t i=0; i<problems.size() && i<3; ++i )
            problem += ( 0 == i ? CORE::CString( ": " ) : CORE::CString( "; " ) ) + problems[ i ];
        Report( false, "The rig mapping cannot be saved", problem );
        return false;
    }
    // the corrections of the reference pose are those of the converter's skeleton
    mapping.referenceCorrections.clear();
    ANIMATION::CReferencePoseSolver().Solve( skeleton, profiles, mapping );

    CORE::CDynamicBuffer buffer( 4096, true );
    CORE::CDynamicBufferAccess access( buffer );
    const ANIMATION::CRigMappingJsonCodec codec;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !codec.WriteRigMapping( mapping, access ) )
        problem = "the mapping cannot be written as JSON";
    else
    if ( !place.servicePath.IsNULLOrEmpty() )
    {
        // a store asset: into its working copy, recorded for the publication
        CORE::CString written;
        CORE::CString reason;
        if ( !m_shell.GetChangeSet()->StoreFile( place.serviceKey, place.servicePath, place.assetPath, "rig-mapping", CORE::CString::Empty, CORE::CString::Empty,
                                                 buffer, written, reason ) )
            problem = "the file " + location + " cannot be written: " + reason;
    }
    else
    {
        vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( vfsPath ) );
        if ( !vfs.StoreAsFile( vfsPath, buffer, 0, true ) )
            problem = "the file " + location + " cannot be written";
    }
    if ( !problem.IsNULLOrEmpty() )
    {
        Report( false, "The rig mapping cannot be saved", problem );
        return false;
    }
    const CORE::CString message = "Saved " + location + " (skeleton hash " + CORE::UInt64ToString( skeleton.GetContentHash() ) + "); the converter uses it at the next conversion";
    Report( true, "Rig mapping saved", message );
    if ( GUCEF_NULL != m_mappingForm )
        m_mappingForm->SetStatus( message );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::RefreshAssetClips( void )
{GUCEF_TRACE;

    CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( !animator.IsAttached() )
        return;

    // per file name of a clip its VFS path and where it is from
    GUCEF::map< CORE::CString, CORE::CString > files;
    GUCEF::map< CORE::CString, bool > unpublished;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CRigEditSession::SPlace place;
    const CORE::CString& documentSuffix = ASSETCONVERTER::CRigEditDocument::FileSuffix;
    if ( ASSETKIND_MODEL == m_shell.GetShownKind() && m_shell.GetRigEditPlace( m_shell.GetShownPath(), place ) && !place.quickLook )
    {
        const CORE::CString document = place.baseDocumentVfsPath.IsNULLOrEmpty() ? place.documentVfsPath : place.baseDocumentVfsPath;
        if ( document.EndsWith( documentSuffix ) )
        {
            const CORE::CString folder = document.SubstrFromRange( 0, document.Length() - documentSuffix.Length() ) + ASSETCONVERTER::CAuthoredClips::FolderSuffix;
            if ( vfs.DirExists( folder ) )
            {
                VFS::CVFS::TStringVector found;
                vfs.GetFileList( found, folder, false, true, "*" + ASSETCONVERTER::CAuthoredClips::ClipSuffix, GUCEF_UINT32MAX );
                for ( size_t f=0; f<found.size(); ++f )
                {
                    const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( found[ f ] );
                    if ( name.EndsWith( ASSETCONVERTER::CAuthoredClips::ClipSuffix ) && files.size() < ASSETCONVERTER::CAuthoredClips::MaxClips )
                        files[ name ] = ASSETCONVERTER::CVfsPaths::Join( folder, name );
                }
            }
        }

        // the working copy: what is not published yet over what is, without what it removes
        CAssetWorkingCopy copy;
        if ( !place.servicePath.IsNULLOrEmpty() && m_shell.GetChangeSet()->IsOpen() && m_shell.GetChangeSet()->GetCopy( place.serviceKey, place.servicePath, copy ) )
        {
            CAssetWorkingCopy::TChangeVector changes;
            copy.GetChanges( changes );
            for ( size_t c=0; c<changes.size(); ++c )
                if ( "clip" == changes[ c ].kind && CAssetWorkingCopy::ChangeRemoved == changes[ c ].change )
                    files.erase( ASSETCONVERTER::CVfsPaths::NameOf( changes[ c ].relativePath ) );
            for ( size_t e=0; e<copy.files.size(); ++e )
            {
                const ASSETSTORE::CAssetRevisionEntry& entry = copy.files[ e ].entry;
                if ( "clip" != entry.kind || entry.removes )
                    continue;
                const CORE::CString path = m_shell.GetChangeSet()->GetWorkingFilePath( place.serviceKey, place.servicePath, entry.GetEntryKey() );
                if ( path.IsNULLOrEmpty() || !vfs.FileExists( "/" + path ) )
                    continue;
                const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( entry.relativePath );
                bool changed = false;
                for ( size_t c=0; c<changes.size() && !changed; ++c )
                    changed = changes[ c ].entryKey == entry.GetEntryKey();
                if ( changed || files.end() == files.find( name ) )
                {
                    files[ name ] = "/" + path;
                    unpublished[ name ] = changed;
                }
            }
        }
    }

    CORE::CString key;
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator f=files.begin(); f!=files.end(); ++f )
    {
        const CORE::CString meta = ASSETCONVERTER::CVfsPaths::WithoutExtension( (*f).second ) + ASSETCONVERTER::CAuthoredClips::MetaSuffix;
        key += (*f).second + "|" + ASSETCONVERTER::CContentHash::HashFile( (*f).second ) + "|" +
               ( vfs.FileExists( meta ) ? ASSETCONVERTER::CContentHash::HashFile( meta ) : CORE::CString::Empty ) + "\n";
    }
    if ( key == m_assetClipKey )
        return;
    m_assetClipKey = key;

    CModelAnimator::TSourceVector clips;
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator f=files.begin(); f!=files.end(); ++f )
    {
        CModelAnimator::SSource source;
        CORE::CString problem;
        if ( !ASSETCONVERTER::CAuthoredClips::LoadClip( (*f).second, source.clip, problem ) )
        {
            Report( false, "A clip of the asset cannot be read", (*f).second + ": " + problem );
            continue;
        }
        source.origin = (*f).second;
        source.description = unpublished[ (*f).first ] ? "a clip of the asset in its working copy, not published yet" : "a published clip of the asset";
        clips.push_back( source );
    }
    animator.SetAssetClips( clips );
    RefreshTimeline();
    if ( !clips.empty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchAnimation: " << (UInt32) clips.size() << " authored clip(s) of " << m_shell.GetShownPath() );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::MountLibrary( void )
{GUCEF_TRACE;

    if ( m_libraryMounted )
        return true;
    if ( m_cacheFolder.IsNULLOrEmpty() )
        return false;
    CPackAssetConverter::SRequest request;
    request.id = "cliplibrary";
    request.cacheFolder = CORE::CombinePath( m_cacheFolder, "cliplibrary" );
    if ( !CPackAssetConverter::Mount( request ) )
        return false;
    m_libraryMounted = true;
    m_library.AddRoot( LibraryMountPoint );
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.MountModuleData( "gucefANIMATION" );
    if ( vfs.DirExists( "gucefANIMATION/clips" ) )
        m_library.AddRoot( "gucefANIMATION/clips" );
    if ( vfs.DirExists( "gucefANIMATION/tagvocabularies" ) )
        m_library.LoadTagVocabulariesFromVfsPath( "gucefANIMATION/tagvocabularies" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::RescanLibrary( CORE::CString& report )
{GUCEF_TRACE;

    MountLibrary();
    CORE::CString::StringVector problems;
    UInt32 read = 0;
    const bool ok = m_library.Rescan( &problems, &read );
    CORE::CString::StringVector roots;
    m_library.ObtainRoots( roots );
    report = CORE::UInt32ToString( m_library.GetClipCount() ) + " clips in";
    for ( size_t r=0; r<roots.size(); ++r )
        report += CORE::CString( 0 == r ? " " : ", " ) + roots[ r ];
    report += "; " + CORE::UInt32ToString( read ) + " files read";
    for ( size_t p=0; p<problems.size() && p<3; ++p )
        report += "; " + problems[ p ];
    if ( GUCEF_NULL != m_libraryForm )
        m_libraryForm->Refresh();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::OpenLibraryForm( CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_libraryForm || !MountLibrary() )
    {
        problem = "the clip library cannot be opened";
        return false;
    }
    if ( !IsDocked( m_mappingHost ) )
        CloseMappingForm();
    if ( !IsDocked( m_authoringHost ) )
        CloseAuthoringForm();
    CloseMorphWeightsForm();
    CORE::CString report;
    RescanLibrary( report );
    // what the model can play first: the profiles of its mapping
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    m_libraryForm->SetFilter( !animator.GetMapping().IsNULL() && !animator.GetMapping()->bindings.empty() ? animator.GetMapping()->bindings[ 0 ].profileId : CORE::CString::Empty,
                              CORE::CString::Empty, CORE::CString::Empty );
    m_libraryHost->SetVisibility( true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::CloseLibraryForm( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_libraryHost )
        m_libraryHost->SetVisibility( false );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::OpenMorphWeightsForm( CORE::CString& problem )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_morphForm || ASSETKIND_MODEL != m_shell.GetShownKind() || !m_shell.GetModelView().HasMorphWeights() )
    {
        problem = "no model with morph targets is shown";
        return false;
    }
    // the forms share the place over the 3D view: one at a time there; a form a mode docked stays
    if ( !IsDocked( m_mappingHost ) )
        CloseMappingForm();
    if ( !IsDocked( m_libraryHost ) )
        CloseLibraryForm();
    if ( !IsDocked( m_authoringHost ) )
        CloseAuthoringForm();
    ShowMorphWeights();
    m_morphHost->SetVisibility( true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::CloseMorphWeightsForm( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_morphHost )
        m_morphHost->SetVisibility( false );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::ShowMorphWeights( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_morphForm )
        return;
    const CModelView& model = m_shell.GetModelView();
    const CIStageMorphWeights& applier = model.GetMorphApplier();
    m_morphNames.clear();
    m_morphValues.clear();
    for ( UInt32 w=0; w<applier.GetWeightCount(); ++w )
    {
        m_morphNames.push_back( applier.GetWeightName( w ) );
        m_morphValues.push_back( applier.GetWeight( w ) );
    }
    m_morphForm->SetWeights( m_morphNames, m_morphValues );
    // a clip that plays sets the weights at every time of the time line: they are not for the hand then
    const GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    const bool playing = GUCEF_NULL != timeline && timeline->IsPlaying() && model.IsMorphClipActive();
    m_morphForm->SetEditable( !playing, playing ? "The clip that plays sets the weights: pause it to set them by hand" : "A clip that is selected sets the weights again at its next time" );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnMorphFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CModelView& model = m_shell.GetModelView();
    if ( CMorphWeightsForm::WeightChangedEvent == eventId )
    {
        const CORE::TCloneableString* text = static_cast< const CORE::TCloneableString* >( eventData );
        if ( GUCEF_NULL == text )
            return;
        const CORE::CString& data = text->GetData();
        const Int32 equals = data.HasChar( '=', true );
        if ( equals > 0 )
            model.SetMorphWeight( data.SubstrFromRange( 0, (UInt32) equals ), CORE::StringToFloat( data.SubstrFromRange( (UInt32) equals + 1, data.Length() ) ) );
    }
    else
    if ( CMorphWeightsForm::ResetRequestedEvent == eventId )
    {
        model.ResetMorphWeights();
        ShowMorphWeights();
    }
    else
    if ( CMorphWeightsForm::CloseRequestedEvent == eventId )
        CloseMorphWeightsForm();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnLibraryFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( CClipLibraryForm::PreviewRequestedEvent == eventId )
    {
        const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
        if ( GUCEF_NULL != path && !PreviewLibraryClip( path->GetData(), problem ) )
            m_libraryForm->SetStatus( problem );
    }
    else
    if ( CClipLibraryForm::RescanRequestedEvent == eventId )
    {
        CORE::CString report;
        RescanLibrary( report );
        m_libraryForm->SetStatus( report );
    }
    else
    if ( CClipLibraryForm::CloseRequestedEvent == eventId )
        CloseLibraryForm();
    else
    if ( CClipLibraryForm::EditRequestedEvent == eventId )
    {
        const CORE::TCloneableString* path = static_cast< const CORE::TCloneableString* >( eventData );
        if ( GUCEF_NULL != path && !RunAuthoringAction( "edit:" + path->GetData() ) )
            m_libraryForm->SetStatus( "The copy cannot be edited: " + ( GUCEF_NULL != m_authoringForm ? m_authoringForm->GetStatus() : CORE::CString::Empty ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::PreviewLibraryClip( const CORE::CString& vfsPath, CORE::CString& problem )
{GUCEF_TRACE;

    CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || !animator.IsAttached() )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    ANIMATION::TAnimationClipPtr clip;
    CORE::CString reason;
    if ( !ANIMATION::CAnimationResourceLoader().LoadClip( vfsPath, clip, &reason ) )
    {
        problem = "the clip cannot be read: " + reason;
        return false;
    }
    // the clips of the other profiles of a set saved together: the same name, role space, the same folder of the library
    CModelAnimator::TClipPtrVector companions;
    if ( ANIMATION::ANIMATIONCLIPSPACE_ROLE == clip->GetInfo().space )
    {
        ANIMATION::CAnimationClipLibrary::TEntryVector entries;
        m_library.Query( CORE::CString::Empty, CORE::CString::Empty, ANIMATION::CAnimationClipLibrary::QUERYFLAG_ROLE_SPACE, CORE::CString::Empty, entries );
        const CORE::CString folder = ASSETCONVERTER::CVfsPaths::FolderOf( ASSETCONVERTER::CVfsPaths::FolderOf( vfsPath ) );
        for ( size_t e=0; e<entries.size(); ++e )
        {
            const ANIMATION::CAnimationClipLibraryEntry& entry = *entries[ e ];
            if ( entry.path == vfsPath || entry.info.profileId == clip->GetInfo().profileId || !entry.info.name.Equals( clip->GetInfo().name, false ) ||
                 ASSETCONVERTER::CVfsPaths::FolderOf( ASSETCONVERTER::CVfsPaths::FolderOf( entry.path ) ) != folder )
                continue;
            ANIMATION::TAnimationClipPtr companion;
            if ( ANIMATION::CAnimationResourceLoader().LoadClip( entry.path, companion, &reason ) )
                companions.push_back( companion );
        }
    }
    Int32 index = -1;
    if ( !animator.AddLibraryClip( vfsPath, clip, index, problem, &companions ) )
        return false;
    RefreshTimeline();
    const CORE::CString name = animator.GetSources()[ index ].name;
    if ( !Play( name, problem ) )
        return false;
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL != timeline )
    {
        timeline->SetLooping( true );
        timeline->Play();
    }
    if ( GUCEF_NULL != m_libraryForm )
        m_libraryForm->SetStatus( "Plays " + name + ( ANIMATION::ANIMATIONCLIPSPACE_ROLE == clip->GetInfo().space ? ", retargeted from " + clip->GetInfo().profileId : CORE::CString::Empty ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::WritePlaceholders( const CORE::CString& vfsFolder, CORE::CString::StringVector& written, CORE::CString& problem )
{GUCEF_TRACE;

    written.clear();
    CORE::CString folder = vfsFolder;
    if ( folder.IsNULLOrEmpty() )
    {
        if ( !MountLibrary() )
        {
            problem = "the library folder of the workbench cache cannot be mounted";
            return false;
        }
        folder = LibraryMountPoint;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const ANIMATION::CGucAnimBinaryCodec codec;
    for ( UInt32 m=0; m<ANIMATION::CHumanoidPlaceholderClips::GetMotionCount(); ++m )
    {
        ANIMATION::CAnimationClip clip;
        CORE::CDynamicBuffer buffer( 4096, true );
        CORE::CString reason;
        const CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( folder, ANIMATION::CHumanoidPlaceholderClips::GetLibraryPath( m ) );
        if ( !ANIMATION::CHumanoidPlaceholderClips::Build( m, clip ) || !codec.WriteClipToBuffer( clip, buffer, reason ) )
        {
            problem = CORE::CString( "the placeholder " ) + ANIMATION::CHumanoidPlaceholderClips::GetMotionName( m ) + " cannot be made: " + reason;
            return false;
        }
        vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
        if ( !vfs.StoreAsFile( path, buffer, 0, true ) )
        {
            problem = "the file " + path + " cannot be written";
            return false;
        }
        written.push_back( path );
    }
    CORE::CString report;
    RescanLibrary( report );
    return true;
}

/*-------------------------------------------------------------------------*/

CClipAuthoring& CWorkbenchAnimation::GetAuthoring( void ) { return m_authoring; }
CClipAuthoringForm* CWorkbenchAnimation::GetAuthoringForm( void ) const { return m_authoringForm; }
bool CWorkbenchAnimation::IsAuthoringFormShown( void ) const { return GUCEF_NULL != m_authoringHost && m_authoringHost->IsVisible(); }
bool CWorkbenchAnimation::IsClipModified( void ) const { return m_authoring.IsModified(); }

/*-------------------------------------------------------------------------*/

Float32
CWorkbenchAnimation::GetTimelineTime( void ) const
{GUCEF_TRACE;

    const GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    return GUCEF_NULL != timeline ? 0.001f * (Float32) timeline->GetTime() : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::Say( bool ok, const CORE::CString& message )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_authoringForm )
        m_authoringForm->SetStatus( message );
    if ( ok )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchAnimation: " << message );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "CWorkbenchAnimation: " << message );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::OpenAuthoringForm( CORE::CString& problem )
{GUCEF_TRACE;

    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( GUCEF_NULL == m_authoringForm || ASSETKIND_MODEL != m_shell.GetShownKind() || !animator.IsAttached() )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    if ( !IsDocked( m_mappingHost ) )
        CloseMappingForm();
    if ( !IsDocked( m_libraryHost ) )
        CloseLibraryForm();
    CloseMorphWeightsForm();
    m_shownSettings.Clear();
    ShowAuthoringState();
    m_authoringHost->SetVisibility( true );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::CloseAuthoringForm( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_authoringHost )
        m_authoringHost->SetVisibility( false );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::StartAuthoring( CORE::CString& problem )
{GUCEF_TRACE;

    m_authoring.SetModelPath( m_shell.GetShownPath() );
    if ( !OpenAuthoringForm( problem ) )
        return false;
    // the clip plays on the time line, paused at its start, with its key tracks
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const Int32 index = animator.GetAuthoredIndex();
    if ( index < 0 || !Play( animator.GetSources()[ index ].name, problem ) )
        return false;
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL != timeline )
    {
        timeline->Pause();
        timeline->SetTime( 0 );
    }
    ShowKeyTracks();
    Say( true, "Authoring " + m_authoring.GetEditor().GetInfo().name + ": pose the model (Skeleton: Pose and the gizmo), then Key posed at the time of the time line" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::NewClip( const CORE::CString& name, Float32 duration, CORE::CString& problem )
{GUCEF_TRACE;

    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || !animator.IsAttached() )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    if ( !m_authoring.New( animator.GetSkeleton(), name, duration, problem ) )
        return false;
    return StartAuthoring( problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::EditCopyOfSource( const CORE::CString& source, const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || !animator.IsAttached() )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    const Int32 index = source.IsNULLOrEmpty() ? animator.GetSelected() : animator.FindSource( source );
    if ( index < 0 )
    {
        problem = source.IsNULLOrEmpty() ? CORE::CString( "nothing plays: choose a clip on the time line first" ) : "there is no animation " + source + " (anim list shows them)";
        return false;
    }
    const CModelAnimator::SSource& from = animator.GetSources()[ index ];
    if ( from.clip.IsNULL() )
    {
        problem = from.name + " is a graph or procedural motion, not a clip: only clips can be copied";
        return false;
    }
    const ANIMATION::TAnimationClipPtr clip = from.clip;
    if ( !m_authoring.EditCopy( *clip, animator.GetSkeleton(), animator.GetMapping(), name, problem ) )
        return false;
    return StartAuthoring( problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::EditCopyOfLibraryClip( const CORE::CString& vfsPath, const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || !animator.IsAttached() )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    ANIMATION::TAnimationClipPtr clip;
    CORE::CString reason;
    if ( !ANIMATION::CAnimationResourceLoader().LoadClip( vfsPath, clip, &reason ) )
    {
        problem = "the clip cannot be read: " + reason;
        return false;
    }
    if ( !m_authoring.EditCopy( *clip, animator.GetSkeleton(), animator.GetMapping(), name, problem ) )
        return false;
    return StartAuthoring( problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::EditCopyOfClip( const ANIMATION::CAnimationClip& clip, const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    if ( ASSETKIND_MODEL != m_shell.GetShownKind() || !animator.IsAttached() )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    if ( !m_authoring.EditCopy( clip, animator.GetSkeleton(), animator.GetMapping(), name, problem ) )
        return false;
    return StartAuthoring( problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::KeyPose( bool allBones, const CORE::CString::StringVector& bones, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_authoring.IsOpen() )
    {
        problem = "no clip is being authored (anim clip new)";
        return false;
    }
    ANIMATION::CPose pose;
    if ( !m_shell.GetModelView().GetAnimator().ReadDisplayedPose( pose ) )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    CORE::CString::StringVector keyed = bones;
    if ( !allBones && keyed.empty() )
    {
        // the joints posed with the gizmo and the selected joints
        m_shell.GetJointEditTool().GetPosedBones( keyed );
        const CORE::CString::StringVector& selected = m_shell.GetRigSelection().GetSelected();
        for ( size_t i=0; i<selected.size(); ++i )
            if ( keyed.end() == std::find( keyed.begin(), keyed.end(), selected[ i ] ) && m_authoring.GetSkeleton()->FindBone( selected[ i ] ) >= 0 )
                keyed.push_back( selected[ i ] );
    }
    if ( allBones )
        keyed.clear();
    const Float32 time = GetTimelineTime();
    if ( !m_authoring.KeyPose( pose, keyed, time, problem ) )
        return false;
    m_shell.GetJointEditTool().ForgetPosedBones();
    Say( true, "Keyed " + ( keyed.empty() ? CORE::CString( "all bones" ) : CORE::UInt32ToString( (UInt32) keyed.size() ) + ( 1 == keyed.size() ? " bone (" + keyed[ 0 ] + ")" : CORE::CString( " bones" ) ) ) +
               " at " + CORE::FloatToString( time ) + " s" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::CopyPose( CORE::CString& problem )
{GUCEF_TRACE;

    ANIMATION::CPose pose;
    if ( !m_shell.GetModelView().GetAnimator().ReadDisplayedPose( pose ) )
    {
        problem = "no model with a skeleton is shown";
        return false;
    }
    m_authoring.CopyPose( pose );
    Say( true, "Copied the pose the model shows at " + CORE::FloatToString( GetTimelineTime() ) + " s" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::PastePose( CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_authoring.PastePose( CORE::CString::StringVector(), GetTimelineTime(), problem ) )
        return false;
    Say( true, "Pasted the pose at " + CORE::FloatToString( GetTimelineTime() ) + " s" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::GetSelectedKeyIds( CClipAuthoring::TKeyIdVector& keys ) const
{GUCEF_TRACE;

    keys.clear();
    const GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL == timeline )
        return;
    const GUI::CTimelineForm::TKeyRefVector& selected = timeline->GetSelectedKeys();
    for ( size_t i=0; i<selected.size(); ++i )
    {
        const GUI::CTimelineForm::TKeyRef& ref = selected[ i ];
        if ( ref.track >= m_keyTracks.size() || ref.key >= m_keyTimes[ ref.track ].size() || m_keyTracks[ ref.track ].target.IsNULLOrEmpty() )
            continue;
        keys.push_back( CClipAuthoring::SKeyId( m_keyTracks[ ref.track ].target, m_keyTracks[ ref.track ].channel, m_keyTimes[ ref.track ][ ref.key ] ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::DeleteSelectedKeys( CORE::CString& problem )
{GUCEF_TRACE;

    CClipAuthoring::TKeyIdVector keys;
    GetSelectedKeyIds( keys );
    // the events of the events row, from the last so the indices hold
    GUCEF::vector< UInt32 > events;
    const GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL != timeline )
    {
        const GUI::CTimelineForm::TKeyRefVector& selected = timeline->GetSelectedKeys();
        for ( size_t i=0; i<selected.size(); ++i )
            if ( selected[ i ].track < m_keyTracks.size() && m_keyTracks[ selected[ i ].track ].target.IsNULLOrEmpty() )
                events.push_back( selected[ i ].key );
    }
    if ( keys.empty() && events.empty() )
    {
        problem = "no keys are selected on the time line";
        return false;
    }
    if ( !keys.empty() && !m_authoring.RemoveKeys( keys, problem ) )
        return false;
    std::sort( events.begin(), events.end() );
    for ( size_t e=events.size(); e>0; --e )
        if ( !m_authoring.RemoveEvent( events[ e-1 ], problem ) )
            return false;
    Say( true, "Deleted " + CORE::UInt32ToString( (UInt32) keys.size() ) + " keys" + ( events.empty() ? CORE::CString::Empty : " and " + CORE::UInt32ToString( (UInt32) events.size() ) + " events" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::MoveSelectedKeys( Float32 offset, CORE::CString& problem )
{GUCEF_TRACE;

    CClipAuthoring::TKeyIdVector keys;
    GetSelectedKeyIds( keys );
    if ( keys.empty() )
    {
        problem = "no keys are selected on the time line";
        return false;
    }
    if ( !m_authoring.MoveKeys( keys, offset, problem ) )
        return false;
    Say( true, "Moved " + CORE::UInt32ToString( (UInt32) keys.size() ) + " keys by " + CORE::FloatToString( offset ) + " s" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::EaseSelectedKeys( const CORE::CString& ease, CORE::CString& problem )
{GUCEF_TRACE;

    CClipAuthoring::TKeyIdVector keys;
    GetSelectedKeyIds( keys );
    if ( !m_authoring.SetEase( keys, ease, problem ) )
        return false;
    Say( true, "Eased " + CORE::UInt32ToString( (UInt32) keys.size() ) + " keys: " + ease );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CWorkbenchAnimation::SelectKeys( Float32 from, Float32 to, const CORE::CString& track )
{GUCEF_TRACE;

    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL == timeline )
        return 0;
    timeline->ClearKeySelection();
    const GUI::CTimelineForm::TKeyTrackVector& tracks = timeline->GetKeyTracks();
    const UInt32 fromInMs = from > 0.0f ? (UInt32) ( from * 1000.0f + 0.5f ) : 0;
    const UInt32 toInMs = to > 0.0f ? (UInt32) ( to * 1000.0f + 0.5f ) : 0;
    UInt32 count = 0;
    for ( UInt32 t=0; t<(UInt32) tracks.size(); ++t )
        if ( track.IsNULLOrEmpty() || tracks[ t ].name.Lowercase().HasSubstr( track.Lowercase() ) >= 0 )
            count = timeline->SelectKeysInRange( fromInMs, toInMs, (Int32) t, true );
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::Mirror( bool wholeClip, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_authoring.IsOpen() )
    {
        problem = "no clip is being authored (anim clip new)";
        return false;
    }
    const Float32 time = GetTimelineTime();
    const Float32 from = wholeClip ? 0.0f : time;
    const Float32 to = wholeClip ? m_authoring.GetEditor().GetInfo().duration : time;
    if ( !m_authoring.Mirror( from, to, m_shell.GetModelView().GetAnimator().GetMapping(), problem ) )
        return false;
    Say( true, wholeClip ? CORE::CString( "Mirrored the clip" ) : "Mirrored the pose at " + CORE::FloatToString( time ) + " s" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::AddEvent( const CORE::CString& name, CORE::CString& problem )
{GUCEF_TRACE;

    return AddEvent( name, CORE::CString::Empty, 0, problem );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::AddEvent( const CORE::CString& name, const CORE::CString& stringValue, Int32 intValue, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_authoring.AddEvent( GetTimelineTime(), name, stringValue, intValue, problem ) )
        return false;
    Say( true, "Event " + name + ( stringValue.IsNULLOrEmpty() ? CORE::CString::Empty : " (" + stringValue + ")" ) + " at " + CORE::FloatToString( GetTimelineTime() ) + " s" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::SetClipSettings( const CORE::CString& name, Float32 duration, bool loop, const CORE::CString::StringVector& tags, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !m_authoring.SetInfo( name, duration, loop, tags, problem ) )
        return false;
    Say( true, "The clip is " + name + ", " + CORE::FloatToString( duration ) + " s" + ( loop ? ", loops" : ", plays once" ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::UndoClip( void )
{GUCEF_TRACE;

    const CORE::CString what = m_authoring.GetUndoDescription();
    if ( !m_authoring.Undo() )
        return false;
    Say( true, "Undone: " + what );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::RedoClip( void )
{GUCEF_TRACE;

    const CORE::CString what = m_authoring.GetRedoDescription();
    if ( !m_authoring.Redo() )
        return false;
    Say( true, "Redone: " + what );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::SaveClip( CORE::CString::StringVector& written, CORE::CString& problem )
{GUCEF_TRACE;

    written.clear();
    if ( !m_authoring.IsOpen() )
    {
        problem = "no clip is being authored";
        return false;
    }
    if ( !MountLibrary() )
    {
        problem = "the library folder of the workbench cache cannot be mounted";
        return false;
    }
    CClipAuthoring::TClipVector clips;
    CORE::CString::StringVector kinds;
    if ( !m_authoring.MakeClipsToSave( m_shell.GetModelView().GetAnimator().GetMapping(), clips, kinds, problem ) )
        return false;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const ANIMATION::CGucAnimBinaryCodec codec;
    for ( size_t c=0; c<clips.size(); ++c )
    {
        // authored/<profile or skeleton>/<name>.gucanim: the clips of a set share the name and the folder authored
        const CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( CORE::CString( LibraryMountPoint ),
                                   "authored/" + kinds[ c ] + "/" + FileNameOf( clips[ c ].GetInfo().name ) + ".gucanim" );
        CORE::CDynamicBuffer buffer( 4096, true );
        CORE::CString reason;
        if ( !codec.WriteClipToBuffer( clips[ c ], buffer, reason ) )
        {
            problem = "the " + kinds[ c ] + " clip cannot be written: " + reason;
            return false;
        }
        vfs.CreateDir( ASSETCONVERTER::CVfsPaths::FolderOf( path ) );
        if ( !vfs.StoreAsFile( path, buffer, 0, true ) )
        {
            problem = "the file " + path + " cannot be written";
            return false;
        }
        written.push_back( path );
    }
    // a clip made for a model of a store pack: the one in the space of its skeleton goes into the working copy of the model too,
    // as it is: a role space clip holds the part of one profile only
    CRigEditSession::SPlace place;
    if ( ASSETKIND_MODEL == m_shell.GetShownKind() && m_shell.GetRigEditPlace( m_shell.GetShownPath(), place ) && !place.servicePath.IsNULLOrEmpty() && !clips.empty() )
    {
        ANIMATION::CAnimationClip own;
        CORE::CDynamicBuffer buffer( 4096, true );
        CORE::CString reason;
        CORE::CString path;
        if ( !m_authoring.MakeSkeletonClip( own, reason ) || !codec.WriteClipToBuffer( own, buffer, reason ) ||
             !m_shell.GetChangeSet()->StoreFile( place.serviceKey, place.servicePath, place.assetPath, "clip", FileNameOf( own.GetInfo().name ),
                                                 CORE::CString::Empty, buffer, path, reason ) )
        {
            problem = "the clip cannot be written into the working copy of the model: " + reason;
            return false;
        }
        written.push_back( "/" + path );
    }
    m_authoring.SetSavedPaths( written );
    m_authoring.MarkSaved();
    CORE::CString report;
    RescanLibrary( report );
    RefreshAssetClips();
    CORE::CString message = "Saved " + m_authoring.GetEditor().GetInfo().name + " to the clip library:";
    for ( size_t w=0; w<written.size() && w<kinds.size(); ++w )
        message += ( 0 == w ? " " : ", " ) + written[ w ] + " (" + kinds[ w ] + ( "skeleton" == kinds[ w ] ? CORE::CString( " space" ) : CORE::CString( " role space" ) ) + ")";
    if ( written.size() > kinds.size() )
        message += "; for the working copy of the model: " + written.back();
    Report( true, "Clip saved", message );
    Say( true, message );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::CloseClip( void )
{GUCEF_TRACE;

    m_authoring.Close();
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::AskToSaveClip( const CORE::CString& pendingOpen, bool quit )
{GUCEF_TRACE;

    if ( !m_authoring.IsModified() || GUCEF_NULL == m_context )
        return false;
    if ( GUCEF_NULL == m_clipDialog )
    {
        m_clipDialog = GUCEF_NEW GUI::CMessageBoxForm( m_context );
        if ( !m_clipDialog->Build() )
        {
            GUCEF_DELETE m_clipDialog;
            m_clipDialog = GUCEF_NULL;
            return false;
        }
        TEventCallback callback( this, &CWorkbenchAnimation::OnClipDialogClosed );
        SubscribeTo( m_clipDialog, GUI::CMessageBoxForm::ClosedEvent, callback );
    }
    m_clipPendingOpen = pendingOpen;
    m_clipPendingQuit = quit;
    m_clipDialog->Open( "Clip not saved",
                        "The clip " + m_authoring.GetEditor().GetInfo().name + " has changes that are not saved.\n"
                        "Save it to the clip library?\n\nYes saves it, No drops the changes, Cancel keeps editing.",
                        GUI::CMessageBoxForm::MESSAGEBOXBUTTONS_YES_NO_CANCEL );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnClipDialogClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const GUI::CMessageBoxForm::EMessageBoxResult answer = m_clipDialog->GetResult();
    const CORE::CString open = m_clipPendingOpen;
    const bool quit = m_clipPendingQuit;
    const CORE::CString action = m_clipPendingAction;
    m_clipPendingOpen.Clear();
    m_clipPendingQuit = false;
    m_clipPendingAction.Clear();
    CORE::CString problem;
    if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES == answer )
    {
        CORE::CString::StringVector written;
        if ( !SaveClip( written, problem ) )
        {
            Report( false, "The clip is not saved", problem );
            Say( false, "The clip is not saved: " + problem );
            return;
        }
    }
    else
    if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO != answer )
    {
        // editing goes on
        return;
    }
    if ( GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO == answer )
        Report( true, "Clip changes dropped", m_authoring.GetEditor().GetInfo().name );
    // what waited goes on, without the clip
    if ( quit || !open.IsNULLOrEmpty() || "close" == action )
    {
        CloseClip();
        CloseAuthoringForm();
    }
    if ( quit )
        m_shell.ContinueQuit();
    else
    if ( !open.IsNULLOrEmpty() )
        m_shell.OpenAssetInteractive( open );
    else
    if ( !action.IsNULLOrEmpty() && "close" != action )
        RunAuthoringAction( action );
}

/*-------------------------------------------------------------------------*/

bool
CWorkbenchAnimation::RunAuthoringAction( const CORE::CString& action )
{GUCEF_TRACE;

    CORE::CString problem;
    bool done = true;
    if ( "new" == action || "copy" == action || "close" == action || action.StartsWith( "edit:" ) )
    {
        // a clip with changes is asked about first; the answer goes on with the action
        if ( m_authoring.IsModified() )
        {
            m_clipPendingAction = action;
            if ( AskToSaveClip( CORE::CString::Empty, false ) )
                return true;
            m_clipPendingAction.Clear();
        }
        if ( "new" == action )
            done = NewClip( "new clip", 2.0f, problem );
        else
        if ( "copy" == action )
            done = EditCopyOfSource( CORE::CString::Empty, CORE::CString::Empty, problem );
        else
        if ( "close" == action )
        {
            CloseClip();
            CloseAuthoringForm();
        }
        else
            done = EditCopyOfLibraryClip( action.SubstrFromRange( 5, action.Length() ), CORE::CString::Empty, problem );
    }
    else
    if ( "apply" == action )
    {
        CORE::CString name;
        Float32 duration = 0.0f;
        bool loop = false;
        CORE::CString::StringVector tags;
        if ( !m_authoringForm->GetClipSettings( name, duration, loop, tags ) )
        {
            problem = "the length is not a number of seconds above 0";
            done = false;
        }
        else
            done = SetClipSettings( name, duration, loop, tags, problem );
    }
    else
    if ( "key" == action || "keyall" == action )
        done = KeyPose( "keyall" == action, CORE::CString::StringVector(), problem );
    else
    if ( "deletekeys" == action )
        done = DeleteSelectedKeys( problem );
    else
    if ( "selectall" == action )
        Say( true, CORE::UInt32ToString( SelectKeys( 0.0f, 600.0f, CORE::CString::Empty ) ) + " keys selected" );
    else
    if ( "ease" == action )
        done = EaseSelectedKeys( m_authoringForm->GetEase(), problem );
    else
    if ( "copypose" == action )
        done = CopyPose( problem );
    else
    if ( "pastepose" == action )
        done = PastePose( problem );
    else
    if ( "mirrorpose" == action || "mirrorclip" == action )
        done = Mirror( "mirrorclip" == action, problem );
    else
    if ( "addevent" == action )
        done = AddEvent( m_authoringForm->GetEventName(), m_authoringForm->GetEventPayload(), m_authoringForm->GetEventSlot(), problem );
    else
    if ( "undo" == action )
        done = UndoClip();
    else
    if ( "redo" == action )
        done = RedoClip();
    else
    if ( "save" == action )
    {
        CORE::CString::StringVector written;
        done = SaveClip( written, problem );
    }
    else
    {
        problem = "there is no action " + action;
        done = false;
    }
    if ( !done && !problem.IsNULLOrEmpty() )
        Say( false, problem );
    return done;
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnAuthoringFormEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    const CORE::TCloneableString* action = static_cast< const CORE::TCloneableString* >( eventData );
    if ( GUCEF_NULL != action )
        RunAuthoringAction( action->GetData() );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnAuthoringChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CModelView& model = m_shell.GetModelView();
    CModelAnimator& animator = model.GetAnimator();
    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( m_authoring.IsOpen() && animator.IsAttached() )
    {
        Int32 index = -1;
        CORE::CString problem;
        if ( !animator.SetAuthoredClip( m_authoring.GetClip(), index, problem ) )
            Say( false, "The clip cannot be shown: " + problem );
        if ( index >= 0 )
        {
            const CModelAnimator::SSource& source = animator.GetSources()[ index ];
            if ( source.lengthInMs != m_shownClipLength || source.name != m_shownClipName )
            {
                // the time line lists its name and length
                m_shownClipLength = source.lengthInMs;
                m_shownClipName = source.name;
                RefreshTimeline();
            }
            else
            if ( animator.GetSelected() == index && GUCEF_NULL != timeline )
                model.SetClipTime( timeline->GetTime(), false );
        }
    }
    else
    if ( animator.GetAuthoredIndex() >= 0 )
    {
        animator.ClearAuthoredClip();
        m_shownClipLength = 0;
        m_shownClipName.Clear();
        RefreshTimeline();
    }
    ShowKeyTracks();
    ShowAuthoringState();
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::ShowKeyTracks( void )
{GUCEF_TRACE;

    GUI::CTimelineForm* timeline = m_shell.GetTimeline();
    if ( GUCEF_NULL == timeline )
        return;
    const CModelAnimator& animator = m_shell.GetModelView().GetAnimator();
    const Int32 authored = animator.GetAuthoredIndex();
    const bool shown = m_authoring.IsOpen() && authored >= 0 && timeline->GetSelectedClip() == authored && ASSETKIND_MODEL == m_shell.GetShownKind();
    // where the clip being authored is shown, to show it there again after the model is rebuilt (joint edit); while the model
    // goes the animator has no authored source, and a joint edit that starts stops what plays: then this stays as it was
    if ( authored >= 0 && animator.IsAttached() && timeline->GetSelectedClip() >= 0 )
    {
        m_authoredShown = shown;
        if ( shown )
            m_authoredTimeInMs = timeline->GetTime();
    }
    GUI::CTimelineForm::TKeyTrackVector tracks;
    m_keyTracks.clear();
    m_keyTimes.clear();
    if ( shown )
    {
        // the tracks with the most keys first (what was animated, ahead of the bones keyed once to hold their pose), else in their order
        const ANIMATION::CAnimationClipEditor& editor = m_authoring.GetEditor();
        GUCEF::vector< UInt32 > order;
        for ( UInt32 t=0; t<editor.GetTrackCount(); ++t )
            order.push_back( t );
        for ( size_t i=1; i<order.size(); ++i )
            for ( size_t j=i; j>0 && editor.GetTrack( order[ j ] ).keys.size() > editor.GetTrack( order[ j-1 ] ).keys.size(); --j )
            {
                const UInt32 swap = order[ j ];
                order[ j ] = order[ j-1 ];
                order[ j-1 ] = swap;
            }
        for ( size_t o=0; o<order.size(); ++o )
        {
            const ANIMATION::CAnimationClipEditor::STrack& track = editor.GetTrack( order[ o ] );
            if ( track.keys.empty() )
                continue;
            GUI::CTimelineForm::TKeyTrack row( track.target + " " + CClipAuthoring::GetChannelName( track.channel ) );
            GUCEF::vector< Float32 > times;
            for ( size_t k=0; k<track.keys.size(); ++k )
            {
                row.keyTimesInMs.push_back( (UInt32) ( track.keys[ k ].time * 1000.0f + 0.5f ) );
                times.push_back( track.keys[ k ].time );
            }
            tracks.push_back( row );
            m_keyTracks.push_back( CClipAuthoring::SKeyId( track.target, track.channel, 0.0f ) );
            m_keyTimes.push_back( times );
        }
        // the events as a row of their own (an empty target): they are selected and deleted as keys are
        const ANIMATION::CAnimationClipEditor::TEventVector& events = editor.GetEvents();
        if ( !events.empty() )
        {
            GUI::CTimelineForm::TKeyTrack row( "Events" );
            GUCEF::vector< Float32 > times;
            for ( size_t e=0; e<events.size(); ++e )
            {
                row.keyTimesInMs.push_back( (UInt32) ( events[ e ].time * 1000.0f + 0.5f ) );
                times.push_back( events[ e ].time );
            }
            tracks.push_back( row );
            m_keyTracks.push_back( CClipAuthoring::SKeyId() );
            m_keyTimes.push_back( times );
        }
    }
    timeline->SetKeyTracks( tracks );
    timeline->SetKeyTracksShown( shown );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::ShowAuthoringState( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_authoringForm )
        return;
    m_authoringForm->SetSummary( m_authoring.Describe() );
    m_authoringForm->SetState( m_authoring.IsOpen(), m_authoring.GetUndoDescription(), m_authoring.GetRedoDescription() );
    if ( !m_authoring.IsOpen() )
        return;
    // the fields follow the clip when its settings changed (an apply, undo, another clip), not while the user types
    const ANIMATION::CAnimationClipInfo& info = m_authoring.GetEditor().GetInfo();
    CORE::CString settings = info.name + "\n" + CORE::FloatToString( info.duration ) + "\n" + ( info.loop ? "1" : "0" );
    for ( size_t t=0; t<info.tags.size(); ++t )
        settings += "\n" + info.tags[ t ];
    if ( settings == m_shownSettings )
        return;
    m_shownSettings = settings;
    m_authoringForm->SetClipSettings( info.name, info.duration, info.loop, info.tags );
}

/*-------------------------------------------------------------------------*/

void
CWorkbenchAnimation::OnTimelineKeysEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CORE::CString problem;
    if ( GUI::CTimelineForm::KeysMoveRequestedEvent == eventId )
    {
        const CORE::TCloneableInt32* offset = static_cast< const CORE::TCloneableInt32* >( eventData );
        if ( GUCEF_NULL != offset && !MoveSelectedKeys( 0.001f * (Float32) offset->GetData(), problem ) )
            Say( false, problem );
    }
    else
    if ( GUI::CTimelineForm::KeysDeleteRequestedEvent == eventId )
    {
        if ( !DeleteSelectedKeys( problem ) )
            Say( false, problem );
    }
    else
    if ( GUI::CTimelineForm::ClipSelectedEvent == eventId )
        ShowKeyTracks();
    else
    if ( GUI::CTimelineForm::TimeChangedEvent == eventId )
    {
        const GUI::CTimelineForm* timeline = m_shell.GetTimeline();
        const Int32 authored = m_shell.GetModelView().GetAnimator().GetAuthoredIndex();
        if ( authored >= 0 && timeline->GetSelectedClip() == authored )
            m_authoredTimeInMs = timeline->GetTime();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#include <algorithm>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_INPUT_CINPUTGLOBAL_H
#include "gucefINPUT_CInputGlobal.h"
#define GUCEF_INPUT_CINPUTGLOBAL_H
#endif /* GUCEF_INPUT_CINPUTGLOBAL_H ? */

#ifndef GUCEF_INPUT_CINPUTCONTROLLER_H
#include "CInputController.h"
#define GUCEF_INPUT_CINPUTCONTROLLER_H
#endif /* GUCEF_INPUT_CINPUTCONTROLLER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_IMAGE_CIMAGE_H
#include "gucefIMAGE_CImage.h"
#define GUCEF_IMAGE_CIMAGE_H
#endif /* GUCEF_IMAGE_CIMAGE_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_GUI_CGUIGLOBAL_H
#include "gucefGUI_CGuiGlobal.h"
#define GUCEF_GUI_CGUIGLOBAL_H
#endif /* GUCEF_GUI_CGUIGLOBAL_H ? */

#ifndef GUCEF_GUI_CBITMAPFONTSTYLER_H
#include "gucefGUI_CBitmapFontStyler.h"
#define GUCEF_GUI_CBITMAPFONTSTYLER_H
#endif /* GUCEF_GUI_CBITMAPFONTSTYLER_H ? */

#ifndef GUCEF_GUI_CFONTRASTERIZERREGISTRY_H
#include "gucefGUI_CFontRasterizerRegistry.h"
#define GUCEF_GUI_CFONTRASTERIZERREGISTRY_H
#endif /* GUCEF_GUI_CFONTRASTERIZERREGISTRY_H ? */

#ifndef GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#include "gucefGUI_CWidgetTypeRegistry.h"
#define GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#endif /* GUCEF_GUI_CWIDGETTYPEREGISTRY_H ? */

#ifndef GUCEF_GUI_CGUIDRIVER_H
#include "gucefGUI_CGUIDriver.h"
#define GUCEF_GUI_CGUIDRIVER_H
#endif /* GUCEF_GUI_CGUIDRIVER_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_CONSCREENKEYBOARDFORM_H
#include "gucefGUI_COnScreenKeyboardForm.h"
#define GUCEF_GUI_CONSCREENKEYBOARDFORM_H
#endif /* GUCEF_GUI_CONSCREENKEYBOARDFORM_H ? */

#ifndef GUCEF_GUI_CSPLITTER_H
#include "gucefGUI_CSplitter.h"
#define GUCEF_GUI_CSPLITTER_H
#endif /* GUCEF_GUI_CSPLITTER_H ? */

#ifndef GUCEF_GUI_CSCALEDCANVAS_H
#include "gucefGUI_CScaledCanvas.h"
#define GUCEF_GUI_CSCALEDCANVAS_H
#endif /* GUCEF_GUI_CSCALEDCANVAS_H ? */

#ifndef GUCEF_GUI_CSPINNER_H
#include "gucefGUI_CSpinner.h"
#define GUCEF_GUI_CSPINNER_H
#endif /* GUCEF_GUI_CSPINNER_H ? */

#ifndef GUCEF_GUI_CSCALEBOX_H
#include "gucefGUI_CScaleBox.h"
#define GUCEF_GUI_CSCALEBOX_H
#endif /* GUCEF_GUI_CSCALEBOX_H ? */

#ifndef GUCEF_GUI_CLAYOUTSLOT_H
#include "gucefGUI_CLayoutSlot.h"
#define GUCEF_GUI_CLAYOUTSLOT_H
#endif /* GUCEF_GUI_CLAYOUTSLOT_H ? */

#ifndef GUCEF_GUI_CROUNDEDBOXDRAWING_H
#include "gucefGUI_CRoundedBoxDrawing.h"
#define GUCEF_GUI_CROUNDEDBOXDRAWING_H
#endif /* GUCEF_GUI_CROUNDEDBOXDRAWING_H ? */

#ifndef GUCEF_MATH_CTAFFINE2D_H
#include "gucefMATH_CTAffine2D.h"
#define GUCEF_MATH_CTAFFINE2D_H
#endif /* GUCEF_MATH_CTAFFINE2D_H ? */

#ifndef GUCEF_GUI_CFOLDABLEPANEL_H
#include "gucefGUI_CFoldablePanel.h"
#define GUCEF_GUI_CFOLDABLEPANEL_H
#endif /* GUCEF_GUI_CFOLDABLEPANEL_H ? */

#ifndef GUCEF_GUI_CTABCONTROL_H
#include "gucefGUI_CTabControl.h"
#define GUCEF_GUI_CTABCONTROL_H
#endif /* GUCEF_GUI_CTABCONTROL_H ? */

#ifndef GUCEF_GUI_CCAROUSEL_H
#include "gucefGUI_CCarousel.h"
#define GUCEF_GUI_CCAROUSEL_H
#endif /* GUCEF_GUI_CCAROUSEL_H ? */

#ifndef GUCEF_GUI_CGROUPBOX_H
#include "gucefGUI_CGroupBox.h"
#define GUCEF_GUI_CGROUPBOX_H
#endif /* GUCEF_GUI_CGROUPBOX_H ? */

#ifndef GUCEF_GUI_CSCROLLPANEL_H
#include "gucefGUI_CScrollPanel.h"
#define GUCEF_GUI_CSCROLLPANEL_H
#endif /* GUCEF_GUI_CSCROLLPANEL_H ? */

#ifndef GUCEF_GUI_CIDISPLAYTEXTTRANSFORM_H
#include "gucefGUI_CIDisplayTextTransform.h"
#define GUCEF_GUI_CIDISPLAYTEXTTRANSFORM_H
#endif /* GUCEF_GUI_CIDISPLAYTEXTTRANSFORM_H ? */

#ifndef GUCEF_GUI_CLAYOUTDEBUGOVERLAY_H
#include "gucefGUI_CLayoutDebugOverlay.h"
#define GUCEF_GUI_CLAYOUTDEBUGOVERLAY_H
#endif /* GUCEF_GUI_CLAYOUTDEBUGOVERLAY_H ? */

#include "gucefVECTORGFX_CDrawingLoader.h"
#include "gucefGUI_CSpriteImageCache.h"
#include "gucefGUI_CVectorSkin.h"
#include "gucefGUI_CImageSkin.h"
#include "gucefGUI_CIGuiInputPreview.h"
#include "gucefGUI_CGUIContext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CGUIContext::FrameStartedEvent = "GUCEF::GUI::CGUIContext::FrameStartedEvent";
const CORE::CEvent CGUIContext::FrameRenderedEvent = "GUCEF::GUI::CGUIContext::FrameRenderedEvent";
const CORE::CEvent CGUIContext::FormShownEvent = "GUCEF::GUI::CGUIContext::FormShownEvent";
const CORE::CEvent CGUIContext::FormHiddenEvent = "GUCEF::GUI::CGUIContext::FormHiddenEvent";

/** Two clicks within this time and distance make a double click */
static const UInt32 DOUBLECLICK_TIME_MS = 400;

/** A widget as the user action log names it: where it is in the tree and what it is */
static CString
DescribeWidget( const CWidget* widget )
{
    if ( GUCEF_NULL == widget )
        return "nothing";
    return widget->GetNamePath() + " (" + widget->GetClassTypeName() + ")";
}
static const Int32 DOUBLECLICK_DISTANCE = 4;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** relative * parent size + pixels * scale, rounded to the nearest whole pixel; the same as CUDim::Resolve() for a scale of 1 */
Int32
ResolveScaled( const CUDim& dim, Int32 parentSize, Float32 scale )
{
    const Float32 value = dim.GetRelativeValue() * (Float32) parentSize + (Float32) dim.GetPixelValue() * scale;
    return (Int32) ( value < 0.0f ? value - 0.5f : value + 0.5f );
}


UInt32
StateFromName( const CString& name )
{
    CString lower = name.Trim( true ).Trim( false ).Lowercase();
    if ( lower == "hover" || lower == "hovered" ) return CWidget::STATE_HOVERED;
    if ( lower == "pressed" ) return CWidget::STATE_PRESSED;
    if ( lower == "focused" || lower == "focus" ) return CWidget::STATE_FOCUSED;
    if ( lower == "disabled" ) return CWidget::STATE_DISABLED;
    if ( lower == "checked" ) return CWidget::STATE_CHECKED;
    return 0;
}

bool
HasStyleClass( const CWidget& widget, const CString& styleClass )
{
    // only what is set on the widget itself counts; the classes are separated by spaces, empty ones do not count
    CString classes;
    if ( !widget.GetExplicitProperty( EWidgetProperty_StyleClass, classes ) || classes.IsNULLOrEmpty() )
        return false;
    const UInt32 length = classes.Length();
    const UInt32 wanted = styleClass.Length();
    UInt32 start = 0;
    while ( start <= length )
    {
        UInt32 end = start;
        while ( end < length && ' ' != classes[ end ] )
            ++end;
        if ( end - start == wanted && 0 == strncmp( classes.C_String() + start, styleClass.C_String(), wanted ) )
            return true;
        start = end + 1;
    }
    return false;
}

Int32
Depth( const CWidget* widget )
{
    Int32 depth = 0;
    for ( const CWidget* p=widget->GetParentWidget(); GUCEF_NULL != p; p=p->GetParentWidget() )
        ++depth;
    return depth;
}

bool
IsDescendantOf( const CWidget* widget, const CWidget* ancestor )
{
    for ( const CWidget* p=widget; GUCEF_NULL != p; p=p->GetParentWidget() )
        if ( p == ancestor )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CGUIContext::SImageEntry::SImageEntry( void )
    : pixels()
    , revision( 0 )
    , density( 1 )
    , premultiplied( false )
    , parent()
    , subRect()
{
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::RegisterEvents( void )
{GUCEF_TRACE;

    FrameStartedEvent.Initialize();
    FrameRenderedEvent.Initialize();
    FormShownEvent.Initialize();
    FormHiddenEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CGUIContext::CGUIContext( CGUIDriver* driver, TWindowContextPtr windowContext )
    : CIGUIContext()
    , CORE::CObservingNotifier()
    , m_driver( driver )
    , m_windowContext( windowContext )
    , m_widgets()
    , m_forms()
    , m_roots()
    , m_modalRoots()
    , m_dirtyWidgets()
    , m_updateWidgets()
    , m_images()
    , m_textures()
    , m_effects()
    , m_effectRevision( 0 )
    , m_effectsEnabled( true )
    , m_gpuEffectsSupported( false )
    , m_gpuEffectsNote( "the driver does not draw effects on a GPU" )
    , m_vectorDrawings()
    , m_meshCache()
    , m_vectorRevision( 0 )
    , m_skins()
    , m_themeSkins()
    , m_fonts()
    , m_fontFiles()
    , m_fontVariants()
    , m_handlerCache()
    , m_theme()
    , m_themeStyles()
    , m_themeStateStyles()
    , m_themeIndex()
    , m_themeCustomIndex()
    , m_logicalWidth( 0 )
    , m_logicalHeight( 0 )
    , m_renderScale( 1 )
    , m_layer( 0 )
    , m_presentMode( PRESENTMODE_NEAREST )
    , m_presentFilter()
    , m_presentFilterParameters()
    , m_cursorImage()
    , m_cursorHotspotX( 0 )
    , m_cursorHotspotY( 0 )
    , m_cursorVisible( true )
    , m_pointerInPicture( true )
    , m_systemCursorShape( CURSORSHAPE_ARROW )
    , m_cursorShapeOverride( CURSORSHAPE_ARROW )
    , m_cursorShapeOverridden( false )
    , m_keyboardPassThrough( false )
    , m_pointerPassThrough( false )
    , m_adapterPointerEnabled( true )
    , m_previewConsumedButtons( 0 )
    , m_pointerX( 0 )
    , m_pointerY( 0 )
    , m_buttonStates( 0 )
    , m_userInputSerial( 0 )
    , m_modifiers( 0 )
    , m_hovered( GUCEF_NULL )
    , m_pressed( GUCEF_NULL )
    , m_pressedButton( MOUSEBUTTON_NONE )
    , m_pressedMoveCount( 0 )
    , m_focus( GUCEF_NULL )
    , m_softKeyboardFollowMode( SOFTKEYBOARDFOLLOW_AUTO )
    , m_softKeyboardWithHardwareKeyboard( false )
    , m_softKeyboardPreference()
    , m_builtinSoftKeyboard( GUCEF_NULL )
    , m_popup( GUCEF_NULL )
    , m_lastClickTarget( GUCEF_NULL )
    , m_lastClickTime( 0 )
    , m_lastClickX( 0 )
    , m_lastClickY( 0 )
    , m_clickCount( 0 )
    , m_timeInMs( 0 )
    , m_hoverStartTime( 0 )
    , m_lastRealTick( 0 )
    , m_uniqueCounter( 0 )
    , m_layoutDirty( true )
    , m_rootOrderDirty( false )
    , m_inFlush( false )
    , m_dispatchDepth( 0 )
    , m_pendingDestroy()
    , m_tooltips()
    , m_displayTextTransform( GUCEF_NULL )
    , m_layoutRevision( 0 )
    , m_layoutDebugOverlay( GUCEF_NULL )
    , m_inputPreviews()
    , m_spriteImages( GUCEF_NULL )
    , m_renderRotationReported( false )
{GUCEF_TRACE;

    m_layoutDebugOverlay = GUCEF_NEW CLayoutDebugOverlay();
    m_layoutDebugOverlay->ApplyEnvironment();
    RegisterVectorDrawing( CRoundedBoxDrawing::GetDrawingName(), CRoundedBoxDrawing::Create() );

    // the keyboard of gucefGUI first: it is themed and the same everywhere, the one of the operating system is the fallback
    m_softKeyboardPreference.push_back( SOFTKEYBOARD_BUILTIN );
    m_softKeyboardPreference.push_back( SOFTKEYBOARD_PLATFORM );

    RegisterEvents();
    if ( !m_windowContext.IsNULL() )
    {
        TEventCallback redrawCallback( this, &CGUIContext::OnWindowRedraw );
        SubscribeTo( m_windowContext.GetPointerAlways(), CWindowContext::WindowContextRedrawEvent, redrawCallback );
        TEventCallback sizeCallback( this, &CGUIContext::OnWindowSize );
        SubscribeTo( m_windowContext.GetPointerAlways(), CWindowContext::WindowContextSizeEvent, sizeCallback );
        TEventCallback activateCallback( this, &CGUIContext::OnWindowActivate );
        SubscribeTo( m_windowContext.GetPointerAlways(), CWindowContext::WindowContextActivateEvent, activateCallback );
        m_windowContext->RegisterGuiLayer( this );
    }
}

/*-------------------------------------------------------------------------*/

CGUIContext::~CGUIContext()
{GUCEF_TRACE;

    if ( !m_windowContext.IsNULL() )
        m_windowContext->UnregisterGuiLayer( this );
    UnsubscribeAllFromNotifier();
    DestroyAllWidgets();
    GUCEF_DELETE m_layoutDebugOverlay;
    m_layoutDebugOverlay = GUCEF_NULL;
    GUCEF_DELETE m_spriteImages;
    m_spriteImages = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::DestroyAllWidgets( void )
{GUCEF_TRACE;

    // forms first (they destroy their root widgets), then whatever is left, parents first
    TFormSet forms = m_forms;
    for ( TFormSet::iterator i=forms.begin(); i!=forms.end(); ++i )
        delete (*i);
    m_forms.clear();
    m_builtinSoftKeyboard = GUCEF_NULL;

    m_dispatchDepth = 0;
    ProcessPendingDestroys();
    while ( !m_widgets.empty() )
    {
        CWidget* widget = *m_widgets.begin();
        while ( GUCEF_NULL != widget->GetParentWidget() )
            widget = widget->GetParentWidget();
        DestroyWidget( widget );
    }
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::CreateWidget( const CString& widgetType, const CString& widgetName, CWidget* parent )
{GUCEF_TRACE;

    CWidgetTypeRegistry& registry = CGuiGlobal::Instance()->GetWidgetTypeRegistry();
    CWidget* widget = registry.CreateWidget( widgetType );
    if ( GUCEF_NULL == widget )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: Cannot create a widget of unknown type \"" << widgetType << "\"" );
        return GUCEF_NULL;
    }
    if ( GUCEF_NULL != parent && parent->m_context != this )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: Cannot create widget \"" << widgetName << "\" below a widget of another context" );
        delete widget;
        return GUCEF_NULL;
    }

    widget->m_widgetTypeName = widgetType;
    widget->m_resolvedType = GUCEF_NULL;
    widget->m_name = widgetName;
    widget->m_context = this;
    widget->m_handler = GetWidgetHandler( widgetType );
    if ( GUCEF_NULL == widget->m_handler )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: The driver has no handler for widget type \"" << widgetType << "\", widget \"" << widgetName << "\" will not be shown" );
    }
    m_widgets.insert( widget );

    if ( GUCEF_NULL != parent )
    {
        parent->m_children.push_back( widget );
        widget->m_parent = parent;
    }

    if ( GUCEF_NULL != widget->m_handler )
        widget->m_handler->CreateNative( *widget );

    // the native object starts at the values of every property
    widget->MarkAllPropertiesDirty();
    widget->m_stateDirty = true;
    widget->m_rectDirty = true;
    m_dirtyWidgets.insert( widget );
    m_layoutDirty = true;

    if ( GUCEF_NULL != parent )
        parent->OnChildrenChanged();
    return widget;
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::CreateWidget( const CString& widgetType )
{GUCEF_TRACE;

    return CreateWidget( widgetType, CString::Empty, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::DestroyWidget( CWidget* widget )
{GUCEF_TRACE;

    if ( GUCEF_NULL == widget || m_widgets.find( widget ) == m_widgets.end() )
        return;

    if ( m_dispatchDepth > 0 )
    {
        // an observer is still running for an event of this or another widget: take it out of
        // the tree now, delete it once the event is done
        for ( UInt32 i=0; i<(UInt32)m_pendingDestroy.size(); ++i )
            if ( m_pendingDestroy[ i ] == widget )
                return;
        ForgetInteraction( widget, true );
        if ( GUCEF_NULL == widget->m_parent )
            HideRoot( widget );
        else
        {
            widget->DetachFromParent();
            m_layoutDirty = true;
        }
        m_pendingDestroy.push_back( widget );
        return;
    }

    TWidgetVector children = widget->m_children;
    for ( UInt32 i=0; i<(UInt32)children.size(); ++i )
        DestroyWidget( children[ i ] );

    ForgetInteraction( widget, true );
    if ( GUCEF_NULL == widget->m_parent )
        HideRoot( widget );
    if ( GUCEF_NULL != widget->m_handler )
        widget->m_handler->DestroyNative( *widget );
    delete widget;
    m_layoutDirty = true;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::ProcessPendingDestroys( void )
{GUCEF_TRACE;

    if ( m_dispatchDepth > 0 )
        return;
    while ( !m_pendingDestroy.empty() )
    {
        TWidgetVector pending = m_pendingDestroy;
        m_pendingDestroy.clear();
        for ( UInt32 i=0; i<(UInt32)pending.size(); ++i )
            DestroyWidget( pending[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::ForgetInteraction( CWidget* widget, bool widgetIsIntact )
{GUCEF_TRACE;

    // the widget or one below it is going away: no hover, press, focus or popup may point into it
    if ( GUCEF_NULL != m_hovered && IsDescendantOf( m_hovered, widget ) )
        SetHovered( GUCEF_NULL );
    if ( GUCEF_NULL != m_pressed && IsDescendantOf( m_pressed, widget ) )
    {
        if ( widgetIsIntact )
        {
            CancelPointerCapture( "the widget is going away" );
        }
        else
        {
            m_pressed->SetStateFlag( CWidget::STATE_PRESSED, false );
            m_pressed = GUCEF_NULL;
        }
    }
    if ( GUCEF_NULL != m_focus && IsDescendantOf( m_focus, widget ) )
        SetFocus( GUCEF_NULL );
    if ( GUCEF_NULL != m_popup && IsDescendantOf( m_popup, widget ) )
        m_popup = GUCEF_NULL;
    if ( GUCEF_NULL != m_lastClickTarget && IsDescendantOf( m_lastClickTarget, widget ) )
        m_lastClickTarget = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CForm*
CGUIContext::CreateForm( const CString& formType )
{GUCEF_TRACE;

    CForm* form = GUCEF_NULL;
    if ( formType == "FormEx" )
        form = GUCEF_NEW CFormEx( this );
    else
    if ( formType == "Form" || formType.IsNULLOrEmpty() )
        form = GUCEF_NEW CForm( this );
    else
        return GUCEF_NULL;

    m_forms.insert( form );
    return form;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::DestroyForm( CForm* form )
{GUCEF_TRACE;

    if ( GUCEF_NULL == form )
        return;
    m_forms.erase( form );
    delete form;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::AdoptForm( CForm* form )
{GUCEF_TRACE;

    if ( GUCEF_NULL == form || ( GUCEF_NULL != form->GetContext() && this != form->GetContext() ) )
        return false;
    m_forms.insert( form );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::OwnsForm( const CForm* form ) const
{GUCEF_TRACE;

    return GUCEF_NULL != form && m_forms.find( const_cast< CForm* >( form ) ) != m_forms.end();
}

/*-------------------------------------------------------------------------*/

CGUIContext::TStringSet
CGUIContext::GetAvailableFormTypes( void )
{GUCEF_TRACE;

    TStringSet types;
    types.insert( "Form" );
    types.insert( "FormEx" );
    return types;
}

/*-------------------------------------------------------------------------*/

CGUIContext::TStringSet
CGUIContext::GetAvailableWidgetTypes( void )
{GUCEF_TRACE;

    TStringSet available;
    CWidgetTypeRegistry::TStringSet types = CGuiGlobal::Instance()->GetWidgetTypeRegistry().GetTypeNames();
    for ( CWidgetTypeRegistry::TStringSet::iterator i=types.begin(); i!=types.end(); ++i )
        if ( GUCEF_NULL != GetWidgetHandler( *i ) )
            available.insert( *i );
    return available;
}

/*-------------------------------------------------------------------------*/

CFormBackend*
CGUIContext::CreateFormBackend( void )
{GUCEF_TRACE;

    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::DestroyFormBackend( CFormBackend* formBackend )
{GUCEF_TRACE;

    delete formBackend;
}

/*-------------------------------------------------------------------------*/

CGUIDriver*
CGUIContext::GetDriver( void )
{GUCEF_TRACE;

    return m_driver;
}

/*-------------------------------------------------------------------------*/

CGUIContext::TWidgetSet
CGUIContext::GetOwnedWidgets( void )
{GUCEF_TRACE;

    return m_widgets;
}

/*-------------------------------------------------------------------------*/

CGUIContext::TFormSet
CGUIContext::GetOwnedForms( void )
{GUCEF_TRACE;

    return m_forms;
}

/*-------------------------------------------------------------------------*/

TWindowContextPtr
CGUIContext::GetWindowContext( void ) const
{GUCEF_TRACE;

    return m_windowContext;
}

/*-------------------------------------------------------------------------*/

const CGUIContext::TWidgetVector&
CGUIContext::GetRootWidgets( void ) const
{GUCEF_TRACE;

    return m_roots;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::ShowRoot( CWidget* root, bool modal )
{GUCEF_TRACE;

    if ( GUCEF_NULL == root || root->m_context != this || GUCEF_NULL != root->m_parent )
        return false;

    for ( TWidgetVector::iterator i=m_roots.begin(); i!=m_roots.end(); ++i )
    {
        if ( (*i) == root )
        {
            m_roots.erase( i );
            break;
        }
    }
    m_roots.push_back( root );
    if ( modal )
        m_modalRoots.insert( root );
    else
        m_modalRoots.erase( root );

    // a modal root takes the keyboard focus away from everything outside of it
    if ( modal && GUCEF_NULL != m_focus && !IsDescendantOf( m_focus, root ) )
        SetFocus( GUCEF_NULL );

    m_rootOrderDirty = true;
    m_layoutDirty = true;
    CORE::TCloneableString eventData( root->GetName() );
    NotifyObservers( FormShownEvent, &eventData );
    UpdatePointerTarget();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HideRoot( CWidget* root )
{GUCEF_TRACE;

    for ( TWidgetVector::iterator i=m_roots.begin(); i!=m_roots.end(); ++i )
    {
        if ( (*i) == root )
        {
            m_roots.erase( i );
            m_modalRoots.erase( root );
            if ( m_popup == root )
                m_popup = GUCEF_NULL;
            ForgetInteraction( root, true );
            m_rootOrderDirty = true;
            CORE::TCloneableString eventData( root->GetName() );
            NotifyObservers( FormHiddenEvent, &eventData );
            UpdatePointerTarget();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsModalRoot( const CWidget* root ) const
{GUCEF_TRACE;

    return m_modalRoots.find( const_cast< CWidget* >( root ) ) != m_modalRoots.end();
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsRootShown( const CWidget* root ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32)m_roots.size(); ++i )
        if ( m_roots[ i ] == root )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::GetModalRoot( void ) const
{GUCEF_TRACE;

    for ( Int32 i=(Int32)m_roots.size()-1; i>=0; --i )
        if ( m_modalRoots.find( m_roots[ i ] ) != m_modalRoots.end() && m_roots[ i ]->IsVisible() )
            return m_roots[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::ShowPopup( CWidget* popup, Int32 x, Int32 y )
{GUCEF_TRACE;

    if ( GUCEF_NULL == popup || GUCEF_NULL != popup->m_parent )
        return false;
    if ( GUCEF_NULL != m_popup && m_popup != popup )
        ClosePopup();

    popup->SetPosition( CUVector( CUDim( 0.0f, x ), CUDim( 0.0f, y ) ) );
    popup->SetVisibility( true );
    if ( !ShowRoot( popup, false ) )
        return false;
    m_popup = popup;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::ClosePopup( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_popup )
        return false;
    CWidget* popup = m_popup;
    m_popup = GUCEF_NULL;
    return HideRoot( popup );
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::GetPopup( void ) const
{GUCEF_TRACE;

    return m_popup;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterImage( const CString& alias, const IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    return RegisterImage( alias, pixels, 1 );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterImage( const CString& alias, const IMAGE::TPixelMapPtr& pixels, UInt32 density )
{GUCEF_TRACE;

    if ( alias.IsNULLOrEmpty() || pixels.IsNULL() || 0 == density )
        return false;

    IMAGE::TPixelMapPtr shared( pixels );
    if ( IMAGE::PSF_RGBA != shared->GetPixelStorageFormat() || GUCEF::DATATYPE_UINT8 != shared->GetPixelComponentDataType() )
    {
        // converted in place: the pixels are shared with the caller
        if ( !shared->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: Image \"" << alias << "\" cannot be converted to RGBA" );
            return false;
        }
    }
    return RegisterImageEntry( alias, pixels, density, false );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterImage( const CString& alias, const IMAGE::TPixelMapPtr& pixels, UInt32 density, bool premultiplied )
{GUCEF_TRACE;

    if ( !premultiplied )
        return RegisterImage( alias, pixels, density );
    if ( alias.IsNULLOrEmpty() || pixels.IsNULL() || 0 == density )
        return false;
    if ( IMAGE::PSF_RGBA != pixels->GetPixelStorageFormat() || GUCEF::DATATYPE_UINT8 != pixels->GetPixelComponentDataType() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: Premultiplied image \"" << alias << "\" is not RGBA with 8 bits per channel" );
        return false;
    }
    return RegisterImageEntry( alias, pixels, density, true );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterImageEntry( const CString& alias, const IMAGE::TPixelMapPtr& pixels, UInt32 density, bool premultiplied )
{GUCEF_TRACE;

    TImageEntry& entry = m_images[ alias ];
    entry.pixels = pixels;
    entry.density = density;
    entry.premultiplied = premultiplied;
    entry.parent.Clear();
    entry.subRect = CRect();
    ++entry.revision;

    // the parts of this image follow it
    for ( TImageMap::iterator i = m_images.begin(); i != m_images.end(); ++i )
    {
        if ( (*i).second.parent == alias )
        {
            (*i).second.pixels = pixels;
            (*i).second.density = density;
            (*i).second.premultiplied = premultiplied;
            ++(*i).second.revision;
        }
    }
    m_layoutDirty = true;
    OnImageChanged( alias );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterSubImage( const CString& alias, const CString& parentAlias, const CRect& pixelRect )
{GUCEF_TRACE;

    if ( alias.IsNULLOrEmpty() || alias == parentAlias )
        return false;
    TImageMap::const_iterator parent = m_images.find( parentAlias );
    if ( parent == m_images.end() || (*parent).second.pixels.IsNULL() || !(*parent).second.parent.IsNULLOrEmpty() )
        return false;
    const IMAGE::CPixelMap& pixels = *(*parent).second.pixels;
    const CRect all( 0, 0, (Int32) pixels.GetWidthInPixels(), (Int32) pixels.GetHeightInPixels() );
    if ( pixelRect.IsEmpty() || pixelRect.Intersection( all ) != pixelRect )
        return false;

    // an alias that is a parent of parts cannot become a part itself
    for ( TImageMap::const_iterator i = m_images.begin(); i != m_images.end(); ++i )
    {
        if ( (*i).second.parent == alias )
            return false;
    }

    TImageEntry& entry = m_images[ alias ];
    entry.pixels = (*parent).second.pixels;
    entry.density = (*parent).second.density;
    entry.premultiplied = (*parent).second.premultiplied;
    entry.parent = parentAlias;
    entry.subRect = pixelRect;
    ++entry.revision;
    m_layoutDirty = true;
    OnImageChanged( alias );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::GetImageSource( const CString& alias, CString& baseAlias, CRect& pixelRect ) const
{GUCEF_TRACE;

    TImageMap::const_iterator i = m_images.find( alias );
    if ( i == m_images.end() )
        return false;
    if ( (*i).second.parent.IsNULLOrEmpty() )
    {
        baseAlias = alias;
        pixelRect = CRect();
    }
    else
    {
        baseAlias = (*i).second.parent;
        pixelRect = (*i).second.subRect;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsImagePremultiplied( const CString& alias ) const
{GUCEF_TRACE;

    TImageMap::const_iterator i = m_images.find( alias );
    return i != m_images.end() && (*i).second.premultiplied;
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetImageDensity( const CString& alias ) const
{GUCEF_TRACE;

    TImageMap::const_iterator i = m_images.find( alias );
    return i == m_images.end() ? 1 : (*i).second.density;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::GetImageLogicalSize( const CString& reference, Int32& width, Int32& height )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr pixels;
    UInt32 revision = 0;
    if ( !ResolveImage( reference, pixels, revision ) || pixels.IsNULL() )
        return false;
    UInt32 density = GetImageDensity( reference );
    TImageMap::const_iterator part = m_images.find( reference );
    if ( part != m_images.end() && !(*part).second.parent.IsNULLOrEmpty() )
    {
        width = (Int32) ( (*part).second.subRect.width / density );
        height = (Int32) ( (*part).second.subRect.height / density );
        return true;
    }
    width = (Int32) ( pixels->GetWidthInPixels() / density );
    height = (Int32) ( pixels->GetHeightInPixels() / density );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterVectorDrawing( const CString& name, const VECTORGFX::TDrawingNoLockPtr& drawing, bool isPrivate )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || drawing.IsNULL() )
        return false;
    SVectorEntry& entry = m_vectorDrawings[ name ];
    entry.drawing = drawing;
    ++entry.revision;
    m_meshCache.Remove( name );
    if ( !isPrivate )
    {
        ++m_vectorRevision;
        MarkAllWidgetsDirty();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::LoadVectorDrawing( const CString& name, const CString& vfsPath )
{GUCEF_TRACE;

    VECTORGFX::TDrawingNoLockPtr drawing( GUCEF_NEW VECTORGFX::CDrawing() );
    if ( !VECTORGFX::CDrawingLoader::Load( vfsPath, *drawing ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: the vector drawing " << vfsPath << " could not be read" );
        return false;
    }
    return RegisterVectorDrawing( name, drawing );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::UnregisterVectorDrawing( const CString& name, bool isPrivate )
{GUCEF_TRACE;

    TVectorMap::iterator i = m_vectorDrawings.find( name );
    if ( i == m_vectorDrawings.end() )
        return false;
    m_vectorDrawings.erase( i );
    m_meshCache.Remove( name );
    if ( !isPrivate )
    {
        ++m_vectorRevision;
        MarkAllWidgetsDirty();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HasVectorDrawing( const CString& name ) const
{GUCEF_TRACE;

    return m_vectorDrawings.find( name ) != m_vectorDrawings.end();
}

/*-------------------------------------------------------------------------*/

VECTORGFX::TDrawingNoLockPtr
CGUIContext::GetVectorDrawing( const CString& name ) const
{GUCEF_TRACE;

    TVectorMap::const_iterator i = m_vectorDrawings.find( name );
    if ( i == m_vectorDrawings.end() )
        return VECTORGFX::TDrawingNoLockPtr();
    return (*i).second.drawing;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetVectorMeshBudget( UInt32 maxBytes )
{GUCEF_TRACE;

    m_meshCache.SetMaxBytes( maxBytes );
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetVectorMeshBudget( void ) const
{GUCEF_TRACE;

    return m_meshCache.GetMaxBytes();
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetVectorRevision( void ) const
{GUCEF_TRACE;

    return m_vectorRevision;
}

/*-------------------------------------------------------------------------*/

VECTORGFX::TTessellatedMeshNoLockPtr
CGUIContext::GetVectorMesh( const CString& drawing, const CString& parameters, CDrawSurface::EVectorFit fit, Int32 width, Int32 height )
{GUCEF_TRACE;

    TVectorMap::const_iterator found = m_vectorDrawings.find( drawing );
    if ( found == m_vectorDrawings.end() || width <= 0 || height <= 0 )
        return VECTORGFX::TTessellatedMeshNoLockPtr();
    const VECTORGFX::CDrawing& source = *(*found).second.drawing;

    // the parameters: 'name=value' pairs joined with ';', where a ';' or a backslash inside a value is written with a backslash before it
    VECTORGFX::CDrawingParameters values;
    if ( !parameters.IsNULLOrEmpty() )
    {
        const char* text = parameters.C_String();
        const UInt32 length = parameters.Length();
        CString name;
        CString value;
        bool inValue = false;
        for ( UInt32 i=0; i<=length; ++i )
        {
            const char c = i < length ? text[ i ] : ';';
            if ( ';' == c )
            {
                if ( inValue && !name.IsNULLOrEmpty() )
                    values.Set( name, value );
                name.Clear();
                value.Clear();
                inValue = false;
            }
            else
            if ( inValue )
            {
                if ( '\\' == c && i + 1 < length )
                    value += text[ ++i ];
                else
                    value += c;
            }
            else
            if ( '=' == c )
                inValue = true;
            else
                name += c;
        }
    }

    const Float64 scale = (Float64) m_renderScale;
    VECTORGFX::CAffine2D placement = VECTORGFX::CAffine2D::Scaling( scale, scale );
    if ( CDrawSurface::VECTORFIT_STRETCH == fit )
        placement = VECTORGFX::CDrawingRenderer::FitTransform( source.GetWidth(), source.GetHeight(), (Float64) width * scale, (Float64) height * scale, VECTORGFX::DRAWINGFIT_STRETCH );
    else
    if ( CDrawSurface::VECTORFIT_CONTAIN == fit )
        placement = VECTORGFX::CDrawingRenderer::FitTransform( source.GetWidth(), source.GetHeight(), (Float64) width * scale, (Float64) height * scale, VECTORGFX::DRAWINGFIT_CONTAIN );
    return m_meshCache.GetPlaced( drawing, (*found).second.revision, source, values, placement );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterSkin( const CString& name, const TSkinNoLockPtr& skin )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || skin.IsNULL() )
        return false;
    m_skins[ name ] = skin;
    MarkAllWidgetsDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::UnregisterSkin( const CString& name )
{GUCEF_TRACE;

    TSkinMap::iterator i = m_skins.find( name );
    if ( i == m_skins.end() )
        return false;
    m_skins.erase( i );
    MarkAllWidgetsDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

const CISkin*
CGUIContext::FindSkin( const CString& name ) const
{GUCEF_TRACE;

    TSkinMap::const_iterator i = m_skins.find( name );
    if ( i != m_skins.end() )
        return (*i).second.GetPointerAlways();
    i = m_themeSkins.find( name );
    if ( i != m_themeSkins.end() )
        return (*i).second.GetPointerAlways();
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::MarkAllWidgetsDirty( void )
{GUCEF_TRACE;

    for ( TWidgetSet::iterator i=m_widgets.begin(); i!=m_widgets.end(); ++i )
    {
        CWidget* widget = *i;
        widget->MarkAllPropertiesDirty();
        m_dirtyWidgets.insert( widget );
    }
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::CompileThemeSkin( const CORE::CDataNode& skinNode )
{GUCEF_TRACE;

    const CString name = skinNode.GetAttributeValue( "name" ).AsString();
    const CString kind = skinNode.GetAttributeValue( "kind" ).AsString();
    if ( name.IsNULLOrEmpty() )
        return;

    if ( kind == "vector" )
    {
        const CString drawing = skinNode.GetAttributeValue( "drawing" ).AsString();
        const CString file = skinNode.GetAttributeValue( "file" ).AsString();
        if ( !file.IsNULLOrEmpty() && !HasVectorDrawing( drawing ) )
            LoadVectorDrawing( drawing, file );
        const CString fitName = skinNode.GetAttributeValue( "fit" ).AsString();
        CDrawSurface::EVectorFit fit = CDrawSurface::VECTORFIT_UNITS;
        if ( fitName == "stretch" )
            fit = CDrawSurface::VECTORFIT_STRETCH;
        else
        if ( fitName == "contain" )
            fit = CDrawSurface::VECTORFIT_CONTAIN;
        CString parameters;
        for ( CORE::CDataNode::const_iterator p=skinNode.ConstBegin(); p!=skinNode.ConstEnd(); ++p )
        {
            if ( (*p)->GetName() != "Parameter" )
                continue;
            if ( !parameters.IsNULLOrEmpty() )
                parameters += ';';
            parameters += (*p)->GetAttributeValue( "name" ).AsString();
            parameters += '=';
            parameters += (*p)->GetAttributeValue( "value" ).AsString();
        }
        m_themeSkins[ name ] = TSkinNoLockPtr( GUCEF_NEW CVectorSkin( drawing, fit, parameters ) );
        return;
    }
    if ( kind == "image" )
    {
        CImageSkin* skin = GUCEF_NEW CImageSkin();
        skin->SetNormalImage( skinNode.GetAttributeValue( "normal" ).AsString() );
        skin->SetHoverImage( skinNode.GetAttributeValue( "hover" ).AsString() );
        skin->SetPressedImage( skinNode.GetAttributeValue( "pressed" ).AsString() );
        skin->SetDisabledImage( skinNode.GetAttributeValue( "disabled" ).AsString() );
        skin->SetFocusImage( skinNode.GetAttributeValue( "focus" ).AsString() );
        skin->SetCheckedImage( skinNode.GetAttributeValue( "checked" ).AsString() );
        CRect insets;
        if ( CRect::FromString( skinNode.GetAttributeValue( "insets" ).AsString(), insets ) )
            skin->SetInsets( insets );
        m_themeSkins[ name ] = TSkinNoLockPtr( skin );
        return;
    }
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: the skin " << name << " of the theme has the unknown kind \"" << kind << "\"" );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::UpdateImage( const CString& alias )
{GUCEF_TRACE;

    TImageMap::iterator i = m_images.find( alias );
    if ( i == m_images.end() )
        return false;
    if ( !(*i).second.parent.IsNULLOrEmpty() )
    {
        // the pixels of a part are those of the image it is part of
        const CString parent = (*i).second.parent;
        const CRect where = (*i).second.subRect;
        return UpdateImageRegion( parent, where );
    }
    if ( !(*i).second.pixels.IsNULL() && (*i).second.pixels->GetWidthInPixels() > 0 && (*i).second.pixels->GetHeightInPixels() > 0 )
    {
        // all of it as a region: drivers that can write into the texture they have do that, instead of making a new one
        return UpdateImageRegion( alias, CRect( 0, 0, (Int32) (*i).second.pixels->GetWidthInPixels(), (Int32) (*i).second.pixels->GetHeightInPixels() ) );
    }
    ++(*i).second.revision;
    OnImageChanged( alias );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::UpdateImageRegion( const CString& alias, const CRect& region )
{GUCEF_TRACE;

    TImageMap::iterator i = m_images.find( alias );
    if ( i == m_images.end() || (*i).second.pixels.IsNULL() )
        return false;
    if ( !(*i).second.parent.IsNULLOrEmpty() )
    {
        // a region of a part is a region of the image it is part of
        const CString parent = (*i).second.parent;
        const CRect where = (*i).second.subRect;
        const CRect inPart = region.Intersection( CRect( 0, 0, where.width, where.height ) );
        return !inPart.IsEmpty() && UpdateImageRegion( parent, CRect( inPart.left + where.left, inPart.top + where.top, inPart.width, inPart.height ) );
    }
    const IMAGE::CPixelMap& pixels = *(*i).second.pixels;
    const CRect clipped = region.Intersection( CRect( 0, 0, (Int32) pixels.GetWidthInPixels(), (Int32) pixels.GetHeightInPixels() ) );
    if ( clipped.IsEmpty() )
        return false;
    ++(*i).second.revision;
    OnImageRegionChanged( alias, clipped );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::UnregisterImage( const CString& alias )
{GUCEF_TRACE;

    if ( 0 == m_images.erase( alias ) )
        return false;
    OnImageChanged( alias );
    // the parts of an image go with it
    GUCEF::vector< CString > parts;
    for ( TImageMap::const_iterator i = m_images.begin(); i != m_images.end(); ++i )
    {
        if ( (*i).second.parent == alias )
            parts.push_back( (*i).first );
    }
    for ( size_t p=0; p<parts.size(); ++p )
    {
        m_images.erase( parts[ p ] );
        OnImageChanged( parts[ p ] );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HasImage( const CString& alias ) const
{GUCEF_TRACE;

    return m_images.find( alias ) != m_images.end();
}

/*-------------------------------------------------------------------------*/

CGUIContext::CTextureEntry::CTextureEntry( void )
    : m_description()
    , m_faces()
    , m_revision( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGUIContext::CTextureEntry::SetDescription( const CTextureDescription& description )
{GUCEF_TRACE;

    m_description = description;
}

/*-------------------------------------------------------------------------*/

const CTextureDescription&
CGUIContext::CTextureEntry::GetDescription( void ) const
{GUCEF_TRACE;

    return m_description;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::CTextureEntry::SetFaces( const TPixelMapVector& faces )
{GUCEF_TRACE;

    m_faces = faces;
}

/*-------------------------------------------------------------------------*/

const CGUIContext::CTextureEntry::TPixelMapVector&
CGUIContext::CTextureEntry::GetFaces( void ) const
{GUCEF_TRACE;

    return m_faces;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::CTextureEntry::SetRevision( UInt32 revision )
{GUCEF_TRACE;

    m_revision = revision;
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::CTextureEntry::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

CGUIContext::CEffectEntry::CEffectEntry( void )
    : m_effect()
    , m_cpuEffect( GUCEF_NULL )
    , m_revision( 0 )
    , m_failed( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGUIContext::CEffectEntry::SetEffect( const CGuiEffect& effect )
{GUCEF_TRACE;

    m_effect = effect;
}

/*-------------------------------------------------------------------------*/

const CGuiEffect&
CGUIContext::CEffectEntry::GetEffect( void ) const
{GUCEF_TRACE;

    return m_effect;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::CEffectEntry::SetCpuEffect( CICpuEffect* cpuEffect )
{GUCEF_TRACE;

    m_cpuEffect = cpuEffect;
}

/*-------------------------------------------------------------------------*/

CICpuEffect*
CGUIContext::CEffectEntry::GetCpuEffect( void ) const
{GUCEF_TRACE;

    return m_cpuEffect;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::CEffectEntry::SetRevision( UInt32 revision )
{GUCEF_TRACE;

    m_revision = revision;
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::CEffectEntry::GetRevision( void ) const
{GUCEF_TRACE;

    return m_revision;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::CEffectEntry::SetFailed( bool failed )
{GUCEF_TRACE;

    m_failed = failed;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::CEffectEntry::GetFailed( void ) const
{GUCEF_TRACE;

    return m_failed;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterTexture( const CString& alias, const CTextureDescription& description, const GUCEF::vector< IMAGE::TPixelMapPtr >& faces )
{GUCEF_TRACE;

    const size_t perLevel = CTextureDescription::TEXTURETYPE_CUBE == description.GetType() ? 6 : 1;
    const size_t levels = description.GetLevels() < 1 ? 1 : description.GetLevels();
    const size_t wanted = perLevel * levels;
    if ( alias.IsNULLOrEmpty() || faces.size() != wanted || levels > 16 )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: Texture \"" << alias << "\" needs " << (UInt32) wanted << " pictures, it has " << (UInt32) faces.size() );
        return false;
    }
    for ( size_t f=0; f<faces.size(); ++f )
    {
        IMAGE::TPixelMapPtr face = faces[ f ];
        if ( face.IsNULL() || 0 == face->GetWidthInPixels() || 0 == face->GetHeightInPixels() )
            return false;
        if ( IMAGE::PSF_RGBA != face->GetPixelStorageFormat() || GUCEF::DATATYPE_UINT8 != face->GetPixelComponentDataType() )
        {
            if ( !face->ConvertFormatTo( IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: Texture \"" << alias << "\" cannot be converted to RGBA" );
                return false;
            }
        }
        if ( perLevel == 6 && ( face->GetWidthInPixels() != face->GetHeightInPixels() || face->GetWidthInPixels() != faces[ f - f % 6 ]->GetWidthInPixels() ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: The faces of cube texture \"" << alias << "\" are not squares of one size" );
            return false;
        }
        const size_t level = f / perLevel;
        if ( level > 0 )
        {
            const IMAGE::TPixelMapPtr& top = faces[ 0 ];
            const UInt32 width = top->GetWidthInPixels() >> level, height = top->GetHeightInPixels() >> level;
            if ( face->GetWidthInPixels() != ( width < 1 ? 1 : width ) || face->GetHeightInPixels() != ( height < 1 ? 1 : height ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: Level " << (UInt32) level << " of texture \"" << alias << "\" is not half the size of the level before" );
                return false;
            }
        }
    }
    CTextureEntry& entry = m_textures[ alias ];
    entry.SetDescription( description );
    entry.SetFaces( faces );
    entry.SetRevision( entry.GetRevision() + 1 );
    OnTextureChanged( alias );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::UpdateTexture( const CString& alias )
{GUCEF_TRACE;

    TTextureMap::iterator i = m_textures.find( alias );
    if ( i == m_textures.end() )
        return false;
    (*i).second.SetRevision( (*i).second.GetRevision() + 1 );
    OnTextureChanged( alias );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::UnregisterTexture( const CString& alias )
{GUCEF_TRACE;

    if ( 0 == m_textures.erase( alias ) )
        return false;
    OnTextureChanged( alias );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HasTexture( const CString& alias ) const
{GUCEF_TRACE;

    return m_textures.find( alias ) != m_textures.end();
}

/*-------------------------------------------------------------------------*/

const CGUIContext::CTextureEntry*
CGUIContext::GetTexture( const CString& alias ) const
{GUCEF_TRACE;

    TTextureMap::const_iterator i = m_textures.find( alias );
    return i == m_textures.end() ? GUCEF_NULL : &(*i).second;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterEffect( const CGuiEffect& effect, CICpuEffect* cpuEffect )
{GUCEF_TRACE;

    if ( !effect.IsValid() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: Effect \"" << effect.GetName() << "\" is not valid: it needs a name and a source" );
        return false;
    }
    CEffectEntry& entry = m_effects[ effect.GetName() ];
    entry.SetEffect( effect );
    entry.SetCpuEffect( cpuEffect );
    entry.SetFailed( false );
    entry.SetRevision( ++m_effectRevision );
    OnEffectChanged( effect.GetName() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::UnregisterEffect( const CString& name )
{GUCEF_TRACE;

    if ( 0 == m_effects.erase( name ) )
        return false;
    ++m_effectRevision;
    OnEffectChanged( name );
    return true;
}

/*-------------------------------------------------------------------------*/

const CGuiEffect*
CGUIContext::GetEffect( const CString& name ) const
{GUCEF_TRACE;

    TEffectMap::const_iterator i = m_effects.find( name );
    return i == m_effects.end() ? GUCEF_NULL : &(*i).second.GetEffect();
}

/*-------------------------------------------------------------------------*/

CICpuEffect*
CGUIContext::GetCpuEffect( const CString& name ) const
{GUCEF_TRACE;

    TEffectMap::const_iterator i = m_effects.find( name );
    return i == m_effects.end() ? GUCEF_NULL : (*i).second.GetCpuEffect();
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetEffectRevision( const CString& name ) const
{GUCEF_TRACE;

    TEffectMap::const_iterator i = m_effects.find( name );
    return i == m_effects.end() ? 0 : (*i).second.GetRevision();
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetEffectsRevision( void ) const
{GUCEF_TRACE;

    return m_effectRevision;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsEffectAvailable( const CString& name ) const
{GUCEF_TRACE;

    TEffectMap::const_iterator i = m_effects.find( name );
    if ( i == m_effects.end() || (*i).second.GetFailed() )
        return false;
    if ( m_gpuEffectsSupported )
        return m_effectsEnabled;
    return GUCEF_NULL != (*i).second.GetCpuEffect();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetEffectsEnabled( bool enabled )
{GUCEF_TRACE;

    if ( m_effectsEnabled != enabled )
        ++m_effectRevision;
    m_effectsEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::GetEffectsEnabled( void ) const
{GUCEF_TRACE;

    return m_effectsEnabled;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::AreGpuEffectsSupported( void ) const
{GUCEF_TRACE;

    return m_gpuEffectsSupported;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetGpuEffectsSupported( bool supported, const CString& note )
{GUCEF_TRACE;

    m_gpuEffectsSupported = supported;
    m_gpuEffectsNote = note;
}

/*-------------------------------------------------------------------------*/

CString
CGUIContext::GetEffectSupportNote( void ) const
{GUCEF_TRACE;

    CString note = m_gpuEffectsNote;
    if ( m_gpuEffectsSupported && !m_effectsEnabled )
        note += "; effects are switched off for this context";
    for ( TEffectMap::const_iterator i = m_effects.begin(); i != m_effects.end(); ++i )
        if ( (*i).second.GetFailed() )
            note += "; effect \"" + (*i).first + "\" failed";
    return note;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::ReportEffectFailure( const CString& name, const CString& reason )
{GUCEF_TRACE;

    TEffectMap::iterator i = m_effects.find( name );
    if ( i == m_effects.end() || (*i).second.GetFailed() )
        return;
    (*i).second.SetFailed( true );
    ++m_effectRevision;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: Effect \"" << name << "\" cannot be drawn: " << reason );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::ResolveImage( const CString& reference, IMAGE::TPixelMapPtr& pixels, UInt32& revision )
{GUCEF_TRACE;

    if ( reference.IsNULLOrEmpty() )
        return false;

    TImageMap::iterator i = m_images.find( reference );
    if ( i != m_images.end() )
    {
        pixels = (*i).second.pixels;
        revision = (*i).second.revision;
        return true;
    }

    // not registered: a file in the VFS
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::TBasicVfsResourcePtr file = vfs.GetFile( reference );
    if ( file.IsNULL() || file->GetAccess().IsNULL() )
        return false;

    IMAGE::CImage image;
    CString imageType = CORE::ExtractFileExtention( reference ).Lowercase();
    if ( !image.Load( *file->GetAccess(), imageType ) || 0 == image.GetFrameCount() || image.GetFrame( 0 ).empty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: Cannot load image \"" << reference << "\"" );
        return false;
    }

    if ( !RegisterImage( reference, image.GetFrame( 0 )[ 0 ] ) )
        return false;
    TImageEntry& entry = m_images[ reference ];
    pixels = entry.pixels;
    revision = entry.revision;
    return true;
}

/*-------------------------------------------------------------------------*/

CSpriteImageCache&
CGUIContext::GetSpriteImages( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_spriteImages )
        m_spriteImages = GUCEF_NEW CSpriteImageCache( *this );
    return *m_spriteImages;
}

/*-------------------------------------------------------------------------*/

CString
CGUIContext::MakeUniqueImageAlias( const CString& prefix )
{GUCEF_TRACE;

    CString alias;
    do
    {
        alias = prefix + '#' + CORE::UInt32ToString( ++m_uniqueCounter );
    }
    while ( HasImage( alias ) );
    return alias;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterFont( const CString& name, const TBitmapFontPtr& font )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || font.IsNULL() )
        return false;
    m_fonts[ name ] = font;
    m_fontVariants.clear();
    m_layoutDirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterFont( const CString& name, const CString& fontPath, UInt32 pixelSize )
{GUCEF_TRACE;

    TBitmapFontPtr font = CGuiGlobal::Instance()->GetFontRasterizerRegistry().RasterizeFont( fontPath, pixelSize, CFontRasterizer::GetUiRanges() );
    return RegisterFont( name, font );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::UnregisterFont( const CString& name )
{GUCEF_TRACE;

    m_fontVariants.clear();
    return m_fonts.erase( name ) > 0;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::RegisterFontFile( const CString& name, const CString& path )
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() || path.IsNULLOrEmpty() )
        return false;
    m_fontFiles[ name ] = path;
    m_fontVariants.clear();
    m_layoutDirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::UnregisterFontFile( const CString& name )
{GUCEF_TRACE;

    m_fontVariants.clear();
    return m_fontFiles.erase( name ) > 0;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HasFontFile( const CString& name ) const
{GUCEF_TRACE;

    return m_fontFiles.find( name ) != m_fontFiles.end();
}

/*-------------------------------------------------------------------------*/

TBitmapFontPtr
CGUIContext::GetBitmapFont( const CString& name ) const
{GUCEF_TRACE;

    TFontMap::const_iterator i = m_fonts.find( name );
    if ( i != m_fonts.end() )
        return (*i).second;
    return ResolveFontVariant( name );
}

/*-------------------------------------------------------------------------*/

TBitmapFontPtr
CGUIContext::GetBitmapFont( const CString& name, UInt32 pixelSize ) const
{GUCEF_TRACE;

    if ( 0 == pixelSize || m_fontFiles.find( name ) == m_fontFiles.end() )
        return GetBitmapFont( name );
    CFontVariant variant;
    variant.baseName = name;
    variant.size = pixelSize;
    return ResolveFontVariant( variant.Format() );
}

/*-------------------------------------------------------------------------*/

TBitmapFontPtr
CGUIContext::FindFace( const CFontVariant& variant, UInt32 styleFlag ) const
{GUCEF_TRACE;

    // the face of a family is registered as "<Family> Bold", "<Family> Italic" or "<Family> Bold Italic"
    CString faceName = variant.baseName;
    if ( 0 != ( styleFlag & CFontVariant::STYLE_BOLD ) )
        faceName += " Bold";
    if ( 0 != ( styleFlag & CFontVariant::STYLE_ITALIC ) )
        faceName += " Italic";
    TFontMap::const_iterator bitmap = m_fonts.find( faceName );
    if ( bitmap != m_fonts.end() )
        return (*bitmap).second;
    if ( m_fontFiles.find( faceName ) == m_fontFiles.end() )
        return TBitmapFontPtr();
    CFontVariant face;
    face.baseName = faceName;
    face.size = variant.size;
    return ResolveFontVariant( face.FormatFont() );
}

/*-------------------------------------------------------------------------*/

TBitmapFontPtr
CGUIContext::ResolveFontVariant( const CString& name ) const
{GUCEF_TRACE;

    // most names are not known here at all (the font of a native driver): they cost no parsing
    if ( name.HasChar( '|' ) < 0 && m_fontFiles.find( name ) == m_fontFiles.end() )
        return TBitmapFontPtr();

    CFontVariant variant;
    const bool isVariant = CFontVariant::Parse( name, variant );
    if ( isVariant && variant.HasAutomaticFit() )
        variant.size = variant.fitMaximum;

    TFontMap::const_iterator plain = m_fonts.find( variant.baseName );
    TFontFileMap::const_iterator file = m_fontFiles.find( variant.baseName );
    if ( plain == m_fonts.end() && file == m_fontFiles.end() )
        return TBitmapFontPtr();

    // a font file that is asked for without a size is the font file at its default size: one entry for both ways to ask
    if ( plain == m_fonts.end() && 0 == variant.size )
        variant.size = DefaultFontFileSize;

    const CString key = variant.FormatFont();
    TFontMap::const_iterator cached = m_fontVariants.find( key );
    if ( cached != m_fontVariants.end() )
        return (*cached).second;

    if ( plain != m_fonts.end() && !variant.HasFontChanges() )
        return (*plain).second;

    const UInt32 scale = m_renderScale > 0 ? m_renderScale : 1;
    const UInt32 face = variant.style & ( CFontVariant::STYLE_BOLD | CFontVariant::STYLE_ITALIC );

    // the face of the family when it is registered as one ("<Family> Bold"): its glyphs are what they are
    TBitmapFontPtr font;
    if ( 0 != face )
        font = FindFace( variant, face );

    if ( font.IsNULL() && plain != m_fonts.end() )
    {
        font = (*plain).second;
    }
    else
    if ( font.IsNULL() )
    {
        // a font file: rasterized at the size of the variant in physical pixels, the metrics then become logical
        const UInt32 logicalSize = variant.size > 0 ? variant.size : DefaultFontFileSize;
        font = CGuiGlobal::Instance()->GetFontRasterizerRegistry().RasterizeFont( (*file).second, logicalSize * scale, CFontRasterizer::GetUiRanges() );
        if ( font.IsNULL() )
            return TBitmapFontPtr();
        if ( 0 != variant.letterSpacing )
            font = CBitmapFontStyler::WithSpacing( *font, variant.letterSpacing * (Int32) scale );
        if ( scale > 1 )
            font = CBitmapFontStyler::ToLogicalDensity( *font, scale );
        m_fontVariants[ key ] = font;
        return font;
    }

    if ( 0 != variant.letterSpacing )
        font = CBitmapFontStyler::WithSpacing( *font, variant.letterSpacing );
    m_fontVariants[ key ] = font;
    return font;
}

/*-------------------------------------------------------------------------*/

Int32
CGUIContext::GetLineHeight( const CString& fontName )
{GUCEF_TRACE;

    Int32 lineHeight = 16;
    TBitmapFontPtr font = GetBitmapFont( fontName );
    Int32 width = 0, height = 0;
    if ( !font.IsNULL() && font->GetLineHeight() > 0 )
        lineHeight = font->GetLineHeight();
    else
    if ( MeasureText( fontName, "Mg", 0, width, height ) && height > 0 )
        lineHeight = height;

    // the line spacing stress of the display text transform (pseudo-localisation) makes every line taller
    if ( GUCEF_NULL != m_displayTextTransform )
    {
        const Float32 spacing = m_displayTextTransform->GetLineSpacing();
        if ( spacing > 1.0f )
            lineHeight = (Int32) ( (Float32) lineHeight * spacing + 0.5f );
    }
    return lineHeight;
}

/*-------------------------------------------------------------------------*/

Int32
CGUIContext::GetMinimumLineHeight( const CString& fontName )
{GUCEF_TRACE;

    const Int32 lineHeight = GetLineHeight( fontName );
    return lineHeight - lineHeight / 8;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetDisplayTextTransform( CIDisplayTextTransform* transform )
{GUCEF_TRACE;

    if ( m_displayTextTransform == transform )
        return;
    m_displayTextTransform = transform;

    // what is shown changes everywhere: every widget is drawn again and laid out again (line heights may change)
    for ( TWidgetSet::iterator i=m_widgets.begin(); i!=m_widgets.end(); ++i )
        OnWidgetDirty( *i );
    InvalidateLayout();
}

/*-------------------------------------------------------------------------*/

CIDisplayTextTransform*
CGUIContext::GetDisplayTextTransform( void ) const
{GUCEF_TRACE;

    return m_displayTextTransform;
}

/*-------------------------------------------------------------------------*/

CString
CGUIContext::GetDisplayText( const CString& text )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_displayTextTransform || text.IsNULLOrEmpty() )
        return text;
    return m_displayTextTransform->TransformText( text );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::MeasureText( const CString& fontName, const CString& text, Int32 maxWidth, Int32& width, Int32& height )
{GUCEF_TRACE;

    TBitmapFontPtr font = GetBitmapFont( fontName );
    if ( font.IsNULL() )
    {
        width = 0;
        height = 0;
        return false;
    }
    font->MeasureText( text, maxWidth, width, height );
    return true;
}

/*-------------------------------------------------------------------------*/

CGUIContext::SThemeStyle::SThemeStyle( void )
    : type()
    , styleClass()
    , name()
    , hasState( false )
    , stateFlags()
    , properties()
{
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::CompileTheme( void )
{GUCEF_TRACE;

    m_themeStyles.clear();
    m_themeStateStyles.clear();
    m_themeCustomIndex.clear();
    m_themeSkins.clear();
    for ( UInt32 i=0; i<(UInt32)EWidgetProperty_Count; ++i )
        m_themeIndex[ i ].clear();

    for ( CORE::CDataNode::const_iterator s=m_theme.ConstBegin(); s!=m_theme.ConstEnd(); ++s )
    {
        const CORE::CDataNode* styleNode = (*s);
        if ( styleNode->GetName() == "Skin" )
        {
            CompileThemeSkin( *styleNode );
            continue;
        }
        if ( styleNode->GetName() != "Style" )
            continue;

        SThemeStyle style;
        style.type = styleNode->GetAttributeValue( "type" ).AsString();
        style.styleClass = styleNode->GetAttributeValue( "class" ).AsString();
        style.name = styleNode->GetAttributeValue( "name" ).AsString();
        CString states = styleNode->GetAttributeValue( "state" ).AsString();
        style.hasState = !states.IsNULLOrEmpty();
        if ( style.hasState )
        {
            CString::StringVector parts = states.ParseElements( ',', false );
            for ( UInt32 i=0; i<(UInt32)parts.size(); ++i )
                style.stateFlags.push_back( StateFromName( parts[ i ] ) );
        }
        for ( CORE::CDataNode::const_iterator p=styleNode->ConstBegin(); p!=styleNode->ConstEnd(); ++p )
        {
            const CORE::CDataNode* propertyNode = (*p);
            if ( propertyNode->GetName() != "Property" )
                continue;
            SThemeProperty property;
            property.name = propertyNode->GetAttributeValue( "name" ).AsString();
            property.property = StringToWidgetProperty( property.name );
            property.value.SetText( propertyNode->GetAttributeValue( "value" ).AsString() );
            property.value.ReadAll();
            style.properties.push_back( property );
        }

        // a style is in the index of a property once, with the last mention of the property in the style
        const UInt32 styleIndex = (UInt32) m_themeStyles.size();
        for ( UInt32 p=0; p<(UInt32)style.properties.size(); ++p )
        {
            TThemeIndexVector& index = EWidgetProperty_Unknown != style.properties[ p ].property ?
                                       m_themeIndex[ style.properties[ p ].property ] : m_themeCustomIndex[ style.properties[ p ].name ];
            if ( !index.empty() && index.back().style == styleIndex )
                index.back().property = p;
            else
            {
                SThemeIndexEntry entry;
                entry.style = styleIndex;
                entry.property = p;
                index.push_back( entry );
            }
        }
        if ( style.hasState )
            m_themeStateStyles.push_back( styleIndex );
        m_themeStyles.push_back( style );
    }
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::SetTheme( const CORE::CDataNode& theme )
{GUCEF_TRACE;

    m_theme = theme;
    m_layoutDirty = true;

    // the styles by the properties they set: the values of the widgets are asked for all the time (also by the hit test of every pointer move)
    CompileTheme();

    // every property of every widget may now have another value
    for ( TWidgetSet::iterator i=m_widgets.begin(); i!=m_widgets.end(); ++i )
    {
        CWidget* widget = *i;
        widget->MarkAllPropertiesDirty();
        m_dirtyWidgets.insert( widget );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode&
CGUIContext::GetTheme( void ) const
{GUCEF_TRACE;

    return m_theme;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::StyleMatches( const SThemeStyle& style, const CWidget& widget, bool ignoreState, Int32& score, UInt32& widgetState, bool& widgetStateKnown ) const
{GUCEF_TRACE;

    score = 0;
    if ( !style.type.IsNULLOrEmpty() )
    {
        const CResolvedWidgetType* widgetType = widget.GetResolvedType();
        if ( GUCEF_NULL == widgetType || !widgetType->IsA( style.type ) )
            return false;
        score += 1;
    }
    if ( !style.styleClass.IsNULLOrEmpty() )
    {
        if ( !HasStyleClass( widget, style.styleClass ) )
            return false;
        score += 100;
    }
    if ( !style.name.IsNULLOrEmpty() )
    {
        if ( widget.GetName() != style.name )
            return false;
        score += 10000;
    }
    if ( style.hasState )
    {
        if ( ignoreState )
            return true;
        if ( !widgetStateKnown )
        {
            widgetState = widget.GetState();
            widgetStateKnown = true;
        }
        for ( UInt32 i=0; i<(UInt32)style.stateFlags.size(); ++i )
        {
            UInt32 flag = style.stateFlags[ i ];
            if ( 0 == flag || 0 == ( widgetState & flag ) )
                return false;
            score += 10;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CWidgetPropertyValue*
CGUIContext::FindThemeValue( const CWidget& widget, const TThemeIndexVector& index ) const
{GUCEF_TRACE;

    // only the styles that set the property matter; of the styles that fit the widget equally well the last one wins
    const CWidgetPropertyValue* found = GUCEF_NULL;
    Int32 bestScore = -1;
    UInt32 widgetState = 0;
    bool widgetStateKnown = false;
    for ( UInt32 i=0; i<(UInt32)index.size(); ++i )
    {
        const SThemeStyle& style = m_themeStyles[ index[ i ].style ];
        Int32 score = 0;
        if ( !StyleMatches( style, widget, false, score, widgetState, widgetStateKnown ) || score < bestScore )
            continue;
        found = &style.properties[ index[ i ].property ].value;
        bestScore = score;
    }
    return found;
}

/*-------------------------------------------------------------------------*/

const CWidgetPropertyValue*
CGUIContext::FindThemeValue( const CWidget& widget, EWidgetProperty property ) const
{GUCEF_TRACE;

    if ( (UInt32) property >= (UInt32) EWidgetProperty_Count || m_themeIndex[ property ].empty() )
        return GUCEF_NULL;
    return FindThemeValue( widget, m_themeIndex[ property ] );
}

/*-------------------------------------------------------------------------*/

const CWidgetPropertyValue*
CGUIContext::FindThemeValue( const CWidget& widget, const CString& name ) const
{GUCEF_TRACE;

    EWidgetProperty property = StringToWidgetProperty( name );
    if ( EWidgetProperty_Unknown != property )
        return FindThemeValue( widget, property );
    TThemeCustomIndex::const_iterator indexed = m_themeCustomIndex.find( name );
    if ( indexed == m_themeCustomIndex.end() )
        return GUCEF_NULL;
    return FindThemeValue( widget, (*indexed).second );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::GetThemeProperty( const CWidget& widget, EWidgetProperty property, CString& value ) const
{GUCEF_TRACE;

    const CWidgetPropertyValue* found = FindThemeValue( widget, property );
    if ( GUCEF_NULL == found )
        return false;
    value = found->GetText();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::GetThemeProperty( const CWidget& widget, const CString& name, CString& value ) const
{GUCEF_TRACE;

    const CWidgetPropertyValue* found = FindThemeValue( widget, name );
    if ( GUCEF_NULL == found )
        return false;
    value = found->GetText();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::MarkThemeDependentDirty( CWidget& widget )
{GUCEF_TRACE;

    // the styles that select on a state: what they set may now be another value
    for ( UInt32 i=0; i<(UInt32)m_themeStateStyles.size(); ++i )
    {
        const SThemeStyle& style = m_themeStyles[ m_themeStateStyles[ i ] ];
        Int32 score = 0;
        UInt32 widgetState = 0;
        bool widgetStateKnown = false;
        if ( !StyleMatches( style, widget, true, score, widgetState, widgetStateKnown ) )
            continue;
        for ( UInt32 p=0; p<(UInt32)style.properties.size(); ++p )
        {
            if ( EWidgetProperty_Unknown != style.properties[ p ].property )
                widget.m_dirtyMask.Set( style.properties[ p ].property );
            else
                widget.m_dirtyCustomProperties.insert( style.properties[ p ].name );
        }
        m_dirtyWidgets.insert( &widget );
    }
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetLogicalResolution( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    m_logicalWidth = width;
    m_logicalHeight = height;
    m_layoutDirty = true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetLogicalWidth( void ) const
{GUCEF_TRACE;

    if ( 0 != m_logicalWidth || m_windowContext.IsNULL() )
        return m_logicalWidth;
    return m_windowContext->GetWidth();
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetLogicalHeight( void ) const
{GUCEF_TRACE;

    if ( 0 != m_logicalHeight || m_windowContext.IsNULL() )
        return m_logicalHeight;
    return m_windowContext->GetHeight();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetPresentMode( TPresentMode mode )
{GUCEF_TRACE;

    m_presentMode = mode;
}

/*-------------------------------------------------------------------------*/

TPresentMode
CGUIContext::GetPresentMode( void ) const
{GUCEF_TRACE;

    return m_presentMode;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetRenderScale( UInt32 scale )
{GUCEF_TRACE;

    m_renderScale = scale > 0 ? scale : 1;
    m_fontVariants.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetRenderScale( void ) const
{GUCEF_TRACE;

    return m_renderScale;
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetRenderWidth( void ) const
{GUCEF_TRACE;

    return GetLogicalWidth() * m_renderScale;
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetRenderHeight( void ) const
{GUCEF_TRACE;

    return GetLogicalHeight() * m_renderScale;
}

/*-------------------------------------------------------------------------*/

CGUIContext::TPresentFilterNames
CGUIContext::GetAvailablePresentFilters( void ) const
{GUCEF_TRACE;

    return TPresentFilterNames();
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::SetPresentFilter( const CString& filterName, const TPresentFilterParameters& parameters )
{GUCEF_TRACE;

    if ( !filterName.IsNULLOrEmpty() )
    {
        TPresentFilterNames available = GetAvailablePresentFilters();
        bool known = false;
        for ( UInt32 i=0; i<(UInt32)available.size() && !known; ++i )
            known = available[ i ] == filterName;
        if ( !known )
            return false;
    }
    m_presentFilter = filterName;
    m_presentFilterParameters = parameters;
    return true;
}

/*-------------------------------------------------------------------------*/

const CString&
CGUIContext::GetPresentFilter( void ) const
{GUCEF_TRACE;

    return m_presentFilter;
}

/*-------------------------------------------------------------------------*/

const CGUIContext::TPresentFilterParameters&
CGUIContext::GetPresentFilterParameters( void ) const
{GUCEF_TRACE;

    return m_presentFilterParameters;
}

/*-------------------------------------------------------------------------*/

CRect
CGUIContext::GetPresentRect( void ) const
{GUCEF_TRACE;

    if ( m_windowContext.IsNULL() )
        return CRect( 0, 0, (Int32) GetLogicalWidth(), (Int32) GetLogicalHeight() );
    return CalculatePresentRect( GetLogicalWidth(), GetLogicalHeight(), m_windowContext->GetWidth(), m_windowContext->GetHeight(), m_presentMode );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::WindowToLogical( Int32 windowX, Int32 windowY, Int32& x, Int32& y ) const
{GUCEF_TRACE;

    CRect present = GetPresentRect();
    if ( present.IsEmpty() )
    {
        x = windowX;
        y = windowY;
        return false;
    }
    x = (Int32) ( ( (Int64) ( windowX - present.left ) * (Int64) GetLogicalWidth() ) / present.width );
    y = (Int32) ( ( (Int64) ( windowY - present.top ) * (Int64) GetLogicalHeight() ) / present.height );
    return present.Contains( windowX, windowY );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetCursor( const CString& imageAlias, Int32 hotspotX, Int32 hotspotY )
{GUCEF_TRACE;

    m_cursorImage = imageAlias;
    m_cursorHotspotX = hotspotX;
    m_cursorHotspotY = hotspotY;

    // a picture of our own replaces the pointer of the system, while this layer takes the input
    if ( !m_windowContext.IsNULL() )
        m_windowContext->UpdateSystemCursor();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetCursorVisible( bool visible )
{GUCEF_TRACE;

    m_cursorVisible = visible;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsCursorVisible( void ) const
{GUCEF_TRACE;

    return m_cursorVisible;
}

/*-------------------------------------------------------------------------*/

const CString&
CGUIContext::GetCursorImage( void ) const
{GUCEF_TRACE;

    return m_cursorImage;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetSystemCursorShape( TCursorShape shape )
{GUCEF_TRACE;

    if ( shape == m_systemCursorShape )
        return;
    m_systemCursorShape = shape;

    // while an override is set the shape that is shown does not change
    if ( m_cursorShapeOverridden )
        return;

    // the window decides whether it is this layer that has the pointer, and asks its own driver only when the shape of that layer changes
    if ( !m_windowContext.IsNULL() )
        m_windowContext->UpdateSystemCursor();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetSystemCursorShapeOverride( TCursorShape shape )
{GUCEF_TRACE;

    if ( m_cursorShapeOverridden && shape == m_cursorShapeOverride )
        return;
    m_cursorShapeOverridden = true;
    m_cursorShapeOverride = shape;
    if ( !m_windowContext.IsNULL() )
        m_windowContext->UpdateSystemCursor();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::ClearSystemCursorShapeOverride( void )
{GUCEF_TRACE;

    if ( !m_cursorShapeOverridden )
        return;
    m_cursorShapeOverridden = false;
    if ( !m_windowContext.IsNULL() )
        m_windowContext->UpdateSystemCursor();
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsSystemCursorShapeOverridden( void ) const
{GUCEF_TRACE;

    return m_cursorShapeOverridden;
}

/*-------------------------------------------------------------------------*/

TCursorShape
CGUIContext::GetSystemCursorShape( void ) const
{GUCEF_TRACE;

    return m_cursorShapeOverridden ? m_cursorShapeOverride : m_systemCursorShape;
}

/*-------------------------------------------------------------------------*/

Int32
CGUIContext::GetCursorHotspotX( void ) const
{GUCEF_TRACE;

    return m_cursorHotspotX;
}

/*-------------------------------------------------------------------------*/

Int32
CGUIContext::GetCursorHotspotY( void ) const
{GUCEF_TRACE;

    return m_cursorHotspotY;
}

/*-------------------------------------------------------------------------*/

Int32
CGUIContext::GetPointerX( void ) const
{GUCEF_TRACE;

    return m_pointerX;
}

/*-------------------------------------------------------------------------*/

Int32
CGUIContext::GetPointerY( void ) const
{GUCEF_TRACE;

    return m_pointerY;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::DispatchPointer( CWidget* target, const CORE::CEvent& eventId, TMouseButton button, UInt32 clickCount )
{GUCEF_TRACE;

    CPointerEventData eventData;
    eventData.x = m_pointerX;
    eventData.y = m_pointerY;
    eventData.button = button;
    eventData.buttonStates = m_buttonStates;
    eventData.modifiers = m_modifiers;
    eventData.clickCount = clickCount;
    if ( !target->DispatchEvent( eventId, eventData ) )
        target->OnDefaultAction( eventId, eventData );
}

/*-------------------------------------------------------------------------*/

/**
 *  While observers run for an event the widgets they run for must not be deleted: a widget that is destroyed meanwhile is taken
 *  out of the tree and deleted when the outermost dispatch is done. This is the dispatch: the destruction of what waits is
 *  at the end of the scope, also when the dispatch returns early or an exception unwinds it
 */
class CGUIContext::CDispatchScope
{
    public:

    explicit CDispatchScope( CGUIContext& context )
        : m_context( context )
    {
        ++m_context.m_dispatchDepth;
    }

    ~CDispatchScope()
    {
        --m_context.m_dispatchDepth;
        m_context.ProcessPendingDestroys();
    }

    private:

    CDispatchScope( const CDispatchScope& src );
    CDispatchScope& operator=( const CDispatchScope& src );

    CGUIContext& m_context;
};

/*-------------------------------------------------------------------------*/

void
CGUIContext::CancelPointerCapture( const char* reason )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_pressed )
        return;

    CString cause = "cancelled";
    if ( GUCEF_NULL != reason )
        cause = reason;
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "GUI layer " << m_layer << ": the pointer capture of " << DescribeWidget( m_pressed ) << " is lost after "
                    << m_pressedMoveCount << " moves: " << cause );

    // the widget that was pressed loses the pointer without a release (the button state of the pointer is forgotten too)
    CWidget* pressed = m_pressed;
    TMouseButton button = m_pressedButton;
    m_pressed = GUCEF_NULL;
    m_pressedButton = MOUSEBUTTON_NONE;
    m_pressedMoveCount = 0;
    if ( MOUSEBUTTON_NONE != button )
        m_buttonStates &= ~( 1u << (UInt32) button );
    pressed->SetStateFlag( CWidget::STATE_PRESSED, false );

    CDispatchScope dispatchScope( *this );
    CPointerEventData eventData;
    eventData.x = m_pointerX;
    eventData.y = m_pointerY;
    eventData.button = button;
    eventData.buttonStates = m_buttonStates;
    eventData.modifiers = m_modifiers;
    pressed->DispatchDirectEvent( CWidget::MouseCaptureLostEvent, eventData );
    pressed->OnDefaultAction( CWidget::MouseCaptureLostEvent, eventData );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::InjectMouseMove( Int32 x, Int32 y )
{GUCEF_TRACE;

    // a pointer that moves is not at rest: the tooltip waits again (a move to the same place is no move)
    if ( x != m_pointerX || y != m_pointerY )
        m_tooltips.OnPointerMoved( m_timeInMs );

    if ( PreviewMouseMove( x, y ) && GUCEF_NULL == m_pressed )
    {
        // consumed: the widgets do not get it and none shows hover; the position is kept all the same
        m_pointerX = x;
        m_pointerY = y;
        ++m_dispatchDepth;
        SetHovered( GUCEF_NULL );
        --m_dispatchDepth;
        ProcessPendingDestroys();
        return;
    }

    FlushLayoutIfNeeded();
    m_pointerX = x;
    m_pointerY = y;

    ++m_dispatchDepth;
    // the hit test is the costly part of a move: once is enough, unless the handlers of a change of hover changed what is there
    CWidget* previousHover = m_hovered;
    CWidget* found = UpdatePointerTarget();
    CWidget* target = GUCEF_NULL != m_pressed ? m_pressed : ( previousHover != m_hovered ? HitTest( x, y ) : found );
    if ( GUCEF_NULL != m_pressed )
        ++m_pressedMoveCount;
    if ( GUCEF_NULL != target && AcceptsInput( target ) )
        DispatchPointer( target, CWidget::MouseMoveEvent, MOUSEBUTTON_NONE, 0 );
    --m_dispatchDepth;
    ProcessPendingDestroys();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::InjectMouseButton( TMouseButton button, bool down )
{GUCEF_TRACE;

    // a press hides the tooltip until the pointer moves again
    if ( down )
    {
        ++m_userInputSerial;
        m_tooltips.OnInputPressed();
    }

    const UInt32 bit = 1u << (UInt32) button;
    const bool consumed = PreviewMouseButton( button, down );
    if ( down )
    {
        if ( consumed )
        {
            // the press belongs to the preview, and so does its release; the context only keeps the state of the buttons
            m_previewConsumedButtons |= bit;
            m_buttonStates |= bit;
            return;
        }
        m_previewConsumedButtons &= ~bit;
    }
    else
    {
        // a press that is in progress always gets its release, so it never stays open
        const bool endsPress = GUCEF_NULL != m_pressed && button == m_pressedButton;
        if ( 0 != ( m_previewConsumedButtons & bit ) || ( consumed && !endsPress ) )
        {
            m_previewConsumedButtons &= ~bit;
            m_buttonStates &= ~bit;
            return;
        }
    }

    FlushLayoutIfNeeded();
    ++m_dispatchDepth;

    if ( down )
    {
        m_buttonStates |= bit;
        CWidget* target = HitTest( m_pointerX, m_pointerY );
        CString inputNote;
        if ( GUCEF_NULL != target && !AcceptsInput( target ) )
            inputNote = ", which takes no input";
        GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "GUI layer " << m_layer << ": mouse button " << (int) button << " down at " << m_pointerX << "," << m_pointerY
                        << " over " << DescribeWidget( target ) << inputNote );

        // a press outside the popup closes it and is used up by that
        if ( GUCEF_NULL != m_popup && ( GUCEF_NULL == target || !IsDescendantOf( target, m_popup ) ) )
        {
            ClosePopup();
            --m_dispatchDepth;
            ProcessPendingDestroys();
            return;
        }

        if ( GUCEF_NULL != target && AcceptsInput( target ) )
        {
            // the press gives the focus to the first focusable widget at or above the target, or clears it when clicking outside focusable controls
            CWidget* focusTarget = GUCEF_NULL;
            bool preservesFocus = false;
            for ( CWidget* w=target; GUCEF_NULL != w; w=w->m_parent )
            {
                if ( w->GetPreservesFocus() )
                    preservesFocus = true;
                if ( w->IsFocusable() )
                {
                    focusTarget = w;
                    break;
                }
            }
            if ( GUCEF_NULL != focusTarget )
                SetFocus( focusTarget );
            else if ( GUCEF_NULL != m_focus && !preservesFocus )
                SetFocus( GUCEF_NULL );

            if ( GUCEF_NULL == m_pressed )
            {
                m_pressed = target;
                m_pressedButton = button;
                m_pressedMoveCount = 0;
                target->SetStateFlag( CWidget::STATE_PRESSED, true );
            }
            DispatchPointer( target, CWidget::MouseDownEvent, button, 0 );
        }
    }
    else
    {
        m_buttonStates &= ~bit;
        if ( GUCEF_NULL != m_pressed && button == m_pressedButton )
        {
            CWidget* pressed = m_pressed;
            m_pressed = GUCEF_NULL;
            m_pressedButton = MOUSEBUTTON_NONE;
            GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "GUI layer " << m_layer << ": mouse button " << (int) button << " up at " << m_pointerX << "," << m_pointerY
                            << " after " << m_pressedMoveCount << " moves, pressed " << DescribeWidget( pressed ) );
            m_pressedMoveCount = 0;
            pressed->SetStateFlag( CWidget::STATE_PRESSED, false );
            DispatchPointer( pressed, CWidget::MouseUpEvent, button, 0 );

            // a click: released over the widget that was pressed (it may have gone away meanwhile)
            CWidget* hit = HitTest( m_pointerX, m_pointerY );
            if ( m_widgets.find( pressed ) != m_widgets.end() && GUCEF_NULL != hit && IsDescendantOf( hit, pressed ) && AcceptsInput( pressed ) )
            {
                Int32 dx = m_pointerX - m_lastClickX;
                Int32 dy = m_pointerY - m_lastClickY;
                if ( pressed == m_lastClickTarget && m_timeInMs - m_lastClickTime <= DOUBLECLICK_TIME_MS &&
                     dx >= -DOUBLECLICK_DISTANCE && dx <= DOUBLECLICK_DISTANCE && dy >= -DOUBLECLICK_DISTANCE && dy <= DOUBLECLICK_DISTANCE )
                {
                    m_clickCount = m_clickCount >= 3 ? 1 : m_clickCount + 1;
                }
                else
                {
                    m_clickCount = 1;
                }
                m_lastClickTarget = pressed;
                m_lastClickTime = m_timeInMs;
                m_lastClickX = m_pointerX;
                m_lastClickY = m_pointerY;

                UInt32 clickCount = m_clickCount;
                DispatchPointer( pressed, CWidget::MouseClickEvent, button, clickCount );
                if ( 2 == clickCount && m_widgets.find( pressed ) != m_widgets.end() )
                    DispatchPointer( pressed, CWidget::MouseDoubleClickEvent, button, clickCount );
                if ( 3 == clickCount && m_widgets.find( pressed ) != m_widgets.end() )
                    DispatchPointer( pressed, CWidget::MouseTripleClickEvent, button, clickCount );

                if ( MOUSEBUTTON_LEFT == button && m_widgets.find( pressed ) != m_widgets.end() && pressed->IsActivatable() )
                {
                    CRoutedEventData eventData;
                    if ( !pressed->DispatchEvent( CWidget::ActivatedEvent, eventData ) )
                        pressed->OnDefaultAction( CWidget::ActivatedEvent, eventData );
                }
            }
        }
        else
        {
            CWidget* target = HitTest( m_pointerX, m_pointerY );
            if ( GUCEF_NULL != target && AcceptsInput( target ) )
                DispatchPointer( target, CWidget::MouseUpEvent, button, 0 );
        }
    }

    UpdatePointerTarget();
    --m_dispatchDepth;
    ProcessPendingDestroys();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::InjectMouseWheel( Int32 delta )
{GUCEF_TRACE;

    // the wheel hides the tooltip until the pointer moves again
    if ( 0 != delta )
    {
        ++m_userInputSerial;
        m_tooltips.OnInputPressed();
    }

    if ( PreviewMouseWheel( delta ) )
        return;

    // no wheel turns this far in one event; the widgets multiply the notches into distances and add them to positions
    const Int32 maxDelta = 65536;
    if ( delta > maxDelta )
        delta = maxDelta;
    else
    if ( delta < -maxDelta )
        delta = -maxDelta;

    FlushLayoutIfNeeded();
    CWidget* target = HitTest( m_pointerX, m_pointerY );

    // a widget that takes no input (disabled, or in something disabled) does not stop the wheel: it goes to what it is in
    while ( GUCEF_NULL != target && !AcceptsInput( target ) )
        target = target->m_parent;
    if ( GUCEF_NULL == target || 0 == delta )
    {
        if ( 0 != delta )
            GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "GUI layer " << m_layer << ": wheel " << delta << " at " << m_pointerX << "," << m_pointerY << " over nothing that takes input" );
        return;
    }

    ++m_dispatchDepth;
    CWheelEventData eventData;
    eventData.x = m_pointerX;
    eventData.y = m_pointerY;
    eventData.delta = delta;
    eventData.modifiers = m_modifiers;
    CWidget* taker = GUCEF_NULL;
    if ( !target->DispatchEvent( CWidget::MouseWheelEvent, eventData ) )
    {
        // the first widget at or above the target that does something with the wheel (scrolling), one that has nothing to scroll leaves it to the next
        for ( CWidget* w=target; GUCEF_NULL != w; w=w->m_parent )
            if ( w->OnDefaultAction( CWidget::MouseWheelEvent, eventData ) )
            {
                taker = w;
                break;
            }
    }
    else
        taker = target;
    CString takerNote = ", not used by anything";
    if ( GUCEF_NULL != taker )
        takerNote = ", used by " + DescribeWidget( taker );
    GUCEF_USER_LOG( CORE::LOGLEVEL_NORMAL, "GUI layer " << m_layer << ": wheel " << delta << " at " << m_pointerX << "," << m_pointerY << " over " << DescribeWidget( target )
                    << takerNote );
    --m_dispatchDepth;
    ProcessPendingDestroys();
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::GetKeyboardTarget( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_focus )
        return m_focus;
    if ( GUCEF_NULL != m_popup )
        return m_popup;
    CWidget* modal = GetModalRoot();
    if ( GUCEF_NULL != modal )
        return modal;
    for ( Int32 i=(Int32)m_roots.size()-1; i>=0; --i )
        if ( m_roots[ i ]->IsVisible() )
            return m_roots[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::InjectKey( INPUT::KeyCode keyCode, bool down, UInt32 modifiers )
{GUCEF_TRACE;

    // a key hides the tooltip until the pointer moves again
    if ( down )
    {
        ++m_userInputSerial;
        m_tooltips.OnInputPressed();
    }

    if ( PreviewKey( keyCode, down, modifiers ) )
    {
        // consumed: the widgets do not get it, the modifiers held are kept all the same
        m_modifiers = modifiers;
        return;
    }

    FlushLayoutIfNeeded();
    m_modifiers = modifiers;
    CWidget* target = GetKeyboardTarget();
    if ( GUCEF_NULL == target )
        return;

    ++m_dispatchDepth;
    CKeyEventData eventData;
    eventData.keyCode = keyCode;
    eventData.modifiers = modifiers;
    const CORE::CEvent& eventId = down ? CWidget::KeyDownEvent : CWidget::KeyUpEvent;
    if ( !target->DispatchEvent( eventId, eventData ) && down && !target->OnDefaultAction( eventId, eventData ) )
    {
        // keys nobody wanted scroll the page they are on, else they become navigation
        bool shift = 0 != ( modifiers & INPUT::KEYMOD_SHIFT );
        if ( !ScrollPanelByKey( keyCode, modifiers ) ) switch ( keyCode )
        {
            case INPUT::KEYCODE_TAB: InjectNavigation( shift ? NAVIGATION_PREVIOUS : NAVIGATION_NEXT ); break;
            case INPUT::KEYCODE_UP: InjectNavigation( NAVIGATION_UP ); break;
            case INPUT::KEYCODE_DOWN: InjectNavigation( NAVIGATION_DOWN ); break;
            case INPUT::KEYCODE_LEFT: InjectNavigation( NAVIGATION_LEFT ); break;
            case INPUT::KEYCODE_RIGHT: InjectNavigation( NAVIGATION_RIGHT ); break;
            case INPUT::KEYCODE_RETURN:
            case INPUT::KEYCODE_NUMPADENTER: InjectNavigation( NAVIGATION_ACCEPT ); break;
            case INPUT::KEYCODE_ESCAPE: InjectNavigation( NAVIGATION_CANCEL ); break;
            default: break;
        }
    }
    --m_dispatchDepth;
    ProcessPendingDestroys();
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::ScrollPanelByKey( INPUT::KeyCode keyCode, UInt32 modifiers )
{GUCEF_TRACE;

    if ( 0 != ( modifiers & ( INPUT::KEYMOD_CTRL | INPUT::KEYMOD_ALT | INPUT::KEYMOD_META ) ) )
        return false;

    // the scroll panel around the focused widget, else the one below the pointer; the arrows are for moving the focus when there is one
    CWidget* start = m_focus;
    const bool lines = GUCEF_NULL == start;
    if ( GUCEF_NULL != start )
    {
        // a widget that types or picks has these keys for itself
        CWidgetTypeRegistry& registry = CGuiGlobal::Instance()->GetWidgetTypeRegistry();
        const CString& type = start->GetType();
        if ( registry.IsA( type, "Editbox" ) || registry.IsA( type, "Textbox" ) || registry.IsA( type, "Spinner" ) || registry.IsA( type, "Combobox" ) )
            return false;
    }
    else
    {
        start = HitTest( m_pointerX, m_pointerY );
    }
    for ( CWidget* w=start; GUCEF_NULL != w; w=w->m_parent )
    {
        CScrollPanel* scrollPanel = CWidget::ToScrollPanel( w );
        if ( GUCEF_NULL != scrollPanel && scrollPanel->IsScrollable() && AcceptsInput( scrollPanel ) )
            return scrollPanel->ScrollByKey( keyCode, lines );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::InjectText( const CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
        return;
    ++m_userInputSerial;
    if ( PreviewText( text ) )
        return;
    FlushLayoutIfNeeded();
    CWidget* target = GetKeyboardTarget();
    if ( GUCEF_NULL == target )
        return;

    ++m_dispatchDepth;
    CTextEventData eventData;
    eventData.text = text;
    if ( !target->DispatchEvent( CWidget::TextInputEvent, eventData ) )
        target->OnDefaultAction( CWidget::TextInputEvent, eventData );
    --m_dispatchDepth;
    ProcessPendingDestroys();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::InjectNavigation( TNavigation direction )
{GUCEF_TRACE;

    FlushLayoutIfNeeded();
    CWidget* target = GetKeyboardTarget();
    if ( GUCEF_NULL == target )
        return;

    ++m_dispatchDepth;
    CNavigationEventData eventData;
    eventData.direction = direction;
    if ( !target->DispatchEvent( CWidget::NavigationEvent, eventData ) && !target->OnDefaultAction( CWidget::NavigationEvent, eventData ) )
    {
        if ( NAVIGATION_ACCEPT == direction )
        {
            if ( GUCEF_NULL != m_focus && m_focus->IsActivatable() && AcceptsInput( m_focus ) )
            {
                CWidget* focus = m_focus;
                CRoutedEventData activated;
                if ( !focus->DispatchEvent( CWidget::ActivatedEvent, activated ) )
                    focus->OnDefaultAction( CWidget::ActivatedEvent, activated );
            }
        }
        else
        if ( NAVIGATION_CANCEL == direction )
        {
            if ( GUCEF_NULL != m_popup )
                ClosePopup();
        }
        else
        {
            Navigate( direction );
        }
    }
    --m_dispatchDepth;
    ProcessPendingDestroys();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::ProcessWindowMouseMove( Int32 windowX, Int32 windowY )
{GUCEF_TRACE;

    Int32 x = 0, y = 0;
    const bool inside = WindowToLogical( windowX, windowY, x, y );
    if ( inside != m_pointerInPicture )
    {
        // outside the picture (the bars around it) the picture of a cursor cannot be drawn: the pointer of the system shows there
        m_pointerInPicture = inside;
        if ( !m_windowContext.IsNULL() )
            m_windowContext->UpdateSystemCursor();
    }
    InjectMouseMove( x, y );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsPointerInsidePicture( void ) const
{GUCEF_TRACE;

    return m_pointerInPicture;
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::HitTestWidget( CWidget* widget, Int32 x, Int32 y ) const
{GUCEF_TRACE;

    if ( !widget->IsVisible() )
        return GUCEF_NULL;
    bool inside = widget->m_rect.Contains( x, y );
    if ( !inside && widget->GetBoolProperty( EWidgetProperty_Clip ) )
        return GUCEF_NULL;

    if ( widget->AreChildrenShown() )
    {
        for ( Int32 i=(Int32)widget->m_children.size()-1; i>=0; --i )
        {
            CWidget* hit = HitTestWidget( widget->m_children[ i ], x, y );
            if ( GUCEF_NULL != hit )
                return hit;
        }
    }
    if ( inside && !widget->GetBoolProperty( EWidgetProperty_InputTransparent ) )
        return widget;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::HitTest( Int32 x, Int32 y ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_popup )
    {
        CWidget* hit = HitTestWidget( m_popup, x, y );
        if ( GUCEF_NULL != hit )
            return hit;
    }

    CWidget* modal = GetModalRoot();
    if ( GUCEF_NULL != modal )
        return HitTestWidget( modal, x, y );

    for ( Int32 i=(Int32)m_roots.size()-1; i>=0; --i )
    {
        if ( m_roots[ i ] == m_popup )
            continue;
        CWidget* hit = HitTestWidget( m_roots[ i ], x, y );
        if ( GUCEF_NULL != hit )
            return hit;
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::AcceptsInput( const CWidget* widget ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == widget || !widget->IsEffectivelyVisible() || !widget->IsEffectivelyEnabled() )
        return false;
    const CWidget* root = widget;
    while ( GUCEF_NULL != root->m_parent )
        root = root->m_parent;
    if ( !IsRootShown( root ) )
        return false;
    CWidget* modal = GetModalRoot();
    return GUCEF_NULL == modal || root == modal || root == m_popup;
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::UpdatePointerTarget( void )
{GUCEF_TRACE;

    // a press that can no longer be released into the widget (it was disabled or hidden, a layer above took the input)
    if ( GUCEF_NULL != m_pressed )
    {
        const bool layerAbove = HasHigherLayerTakingPointerInput();
        if ( layerAbove || !AcceptsInput( m_pressed ) )
            CancelPointerCapture( layerAbove ? "a layer above takes the input" : "the widget takes no input any more" );
    }

    CWidget* found = HitTest( m_pointerX, m_pointerY );
    CWidget* hit = found;
    if ( GUCEF_NULL != hit && !AcceptsInput( hit ) )
        hit = GUCEF_NULL;
    if ( GUCEF_NULL != m_pressed && hit != m_pressed )
        hit = GUCEF_NULL;  // while a widget is pressed only that one shows hover
    SetHovered( hit );
    return found;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetHovered( CWidget* widget )
{GUCEF_TRACE;

    if ( widget == m_hovered )
        return;

    CWidget* old = m_hovered;
    m_hovered = widget;
    m_hoverStartTime = m_timeInMs;
    m_tooltips.OnHoverChanged( m_timeInMs );
    if ( GUCEF_NULL != old )
    {
        old->SetStateFlag( CWidget::STATE_HOVERED, false );
        CPointerEventData eventData;
        eventData.x = m_pointerX;
        eventData.y = m_pointerY;
        old->DispatchDirectEvent( CWidget::MouseFocusLostEvent, eventData );
        old->OnDefaultAction( CWidget::MouseFocusLostEvent, eventData );
    }
    if ( GUCEF_NULL != widget )
    {
        widget->SetStateFlag( CWidget::STATE_HOVERED, true );
        CPointerEventData eventData;
        eventData.x = m_pointerX;
        eventData.y = m_pointerY;
        widget->DispatchDirectEvent( CWidget::MouseFocusReceivedEvent, eventData );
        widget->OnDefaultAction( CWidget::MouseFocusReceivedEvent, eventData );
    }
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::GetFocus( void ) const
{GUCEF_TRACE;

    return m_focus;
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::GetHovered( void ) const
{GUCEF_TRACE;

    return m_hovered;
}

/*-------------------------------------------------------------------------*/

UInt64
CGUIContext::GetHoverDurationInMs( void ) const
{GUCEF_TRACE;

    return m_timeInMs - m_hoverStartTime;
}

/*-------------------------------------------------------------------------*/

CTooltipService&
CGUIContext::GetTooltipService( void )
{GUCEF_TRACE;

    return m_tooltips;
}

/*-------------------------------------------------------------------------*/

const CTooltipService&
CGUIContext::GetTooltipService( void ) const
{GUCEF_TRACE;

    return m_tooltips;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::SetFocus( CWidget* widget )
{GUCEF_TRACE;

    if ( widget == m_focus )
        return true;
    if ( GUCEF_NULL != widget && ( widget->m_context != this || !widget->IsFocusable() ) )
        return false;

    CWidget* old = m_focus;
    m_focus = widget;
    if ( GUCEF_NULL != old )
    {
        old->SetStateFlag( CWidget::STATE_FOCUSED, false );
        CFocusEventData eventData;
        eventData.other = widget;
        old->DispatchDirectEvent( CWidget::KeyboardFocusLostEvent, eventData );
        old->OnDefaultAction( CWidget::KeyboardFocusLostEvent, eventData );
    }
    if ( GUCEF_NULL != widget && widget == m_focus )
    {
        widget->SetStateFlag( CWidget::STATE_FOCUSED, true );
        CFocusEventData eventData;
        eventData.other = old;
        widget->DispatchDirectEvent( CWidget::KeyboardFocusReceivedEvent, eventData );
        widget->OnDefaultAction( CWidget::KeyboardFocusReceivedEvent, eventData );

        // containers that scroll show what got the focus
        if ( widget == m_focus )
        {
            FlushLayoutIfNeeded();
            for ( CWidget* ancestor=widget->m_parent; GUCEF_NULL != ancestor; ancestor=ancestor->m_parent )
                ancestor->OnDescendantFocusReceived( widget );
        }
    }

    // the on-screen keyboard follows the focus: shown for widgets the user can type in, hidden otherwise
    bool follows = SOFTKEYBOARDFOLLOW_ALWAYS == m_softKeyboardFollowMode;
    if ( SOFTKEYBOARDFOLLOW_AUTO == m_softKeyboardFollowMode )
        follows = !m_windowContext.IsNULL() && m_windowContext->HasSoftKeyboard();
    if ( follows )
    {
        if ( GUCEF_NULL == m_focus || m_focus->IsReadOnly() )
        {
            HideSoftKeyboard();
        }
        else
        if ( m_softKeyboardWithHardwareKeyboard || !INPUT::CInputGlobal::Instance()->GetInputController().HasHardwareKeyboard() )
        {
            bool spinnerStepClick = false;
            if ( 0 != m_buttonStates && m_focus->IsRegisteredAs( CSpinner::GetRegisteredTypeName() ) )
            {
                const CSpinner* spinner = static_cast< const CSpinner* >( m_focus );
                const CRect rect = spinner->GetRect();
                const CSpinner::EPart part = spinner->GetPartAt( m_pointerX - rect.left, m_pointerY - rect.top );
                spinnerStepClick = CSpinner::PART_UP == part || CSpinner::PART_DOWN == part || CSpinner::PART_MAX == part || CSpinner::PART_MIN == part;
            }
            if ( !spinnerStepClick )
                ShowSoftKeyboard();
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::ShowSoftKeyboard( void )
{GUCEF_TRACE;

    for ( TSoftKeyboardKindVector::const_iterator i = m_softKeyboardPreference.begin(); i != m_softKeyboardPreference.end(); ++i )
    {
        if ( SOFTKEYBOARD_BUILTIN == (*i) )
        {
            if ( GUCEF_NULL == m_builtinSoftKeyboard )
            {
                COnScreenKeyboardForm* keyboard = GUCEF_NEW COnScreenKeyboardForm( this );
                if ( !keyboard->Build() || !AdoptForm( keyboard ) )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: The built in on-screen keyboard could not be made" );
                    GUCEF_DELETE keyboard;
                    continue;
                }
                m_builtinSoftKeyboard = keyboard;
            }
            if ( !m_builtinSoftKeyboard->IsVisible() )
                m_builtinSoftKeyboard->Show();
            return true;
        }
        else
        if ( SOFTKEYBOARD_PLATFORM == (*i) )
        {
            if ( !m_windowContext.IsNULL() && m_windowContext->HasSoftKeyboard() && m_windowContext->ShowSoftKeyboard() )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HideSoftKeyboard( void )
{GUCEF_TRACE;

    bool hidden = false;
    if ( GUCEF_NULL != m_builtinSoftKeyboard && m_builtinSoftKeyboard->IsVisible() )
        hidden = m_builtinSoftKeyboard->Hide();
    if ( !m_windowContext.IsNULL() && m_windowContext->HasSoftKeyboard() && m_windowContext->HideSoftKeyboard() )
        hidden = true;
    return hidden;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetSoftKeyboardPreference( const TSoftKeyboardKindVector& preference )
{GUCEF_TRACE;

    m_softKeyboardPreference = preference;
}

/*-------------------------------------------------------------------------*/

const CGUIContext::TSoftKeyboardKindVector&
CGUIContext::GetSoftKeyboardPreference( void ) const
{GUCEF_TRACE;

    return m_softKeyboardPreference;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::SetSoftKeyboardPreference( const CString& preference )
{GUCEF_TRACE;

    TSoftKeyboardKindVector parsed;
    CString::StringVector names = preference.ParseElements( ';', false );
    for ( CString::StringVector::iterator i = names.begin(); i != names.end(); ++i )
    {
        const CString name = (*i).Trim( true ).Trim( false ).Lowercase();
        if ( name.IsNULLOrEmpty() )
            continue;
        if ( "builtin" == name )
            parsed.push_back( SOFTKEYBOARD_BUILTIN );
        else
        if ( "platform" == name )
            parsed.push_back( SOFTKEYBOARD_PLATFORM );
        else
            return false;
    }
    if ( parsed.empty() )
        return false;
    m_softKeyboardPreference = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CGUIContext::GetSoftKeyboardPreferenceAsString( void ) const
{GUCEF_TRACE;

    CString result;
    for ( TSoftKeyboardKindVector::const_iterator i = m_softKeyboardPreference.begin(); i != m_softKeyboardPreference.end(); ++i )
    {
        if ( !result.IsNULLOrEmpty() )
            result += ';';
        result += SOFTKEYBOARD_BUILTIN == (*i) ? "Builtin" : "Platform";
    }
    return result;
}

/*-------------------------------------------------------------------------*/

COnScreenKeyboardForm*
CGUIContext::GetBuiltinSoftKeyboard( void ) const
{GUCEF_TRACE;

    return m_builtinSoftKeyboard;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetSoftKeyboardFollowMode( TSoftKeyboardFollowMode mode )
{GUCEF_TRACE;

    m_softKeyboardFollowMode = mode;
}

/*-------------------------------------------------------------------------*/

TSoftKeyboardFollowMode
CGUIContext::GetSoftKeyboardFollowMode( void ) const
{GUCEF_TRACE;

    return m_softKeyboardFollowMode;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetSoftKeyboardWithHardwareKeyboard( bool show )
{GUCEF_TRACE;

    m_softKeyboardWithHardwareKeyboard = show;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::GetSoftKeyboardWithHardwareKeyboard( void ) const
{GUCEF_TRACE;

    return m_softKeyboardWithHardwareKeyboard;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::CollectFocusable( CWidget* widget, TWidgetVector& focusable ) const
{GUCEF_TRACE;

    if ( !widget->IsVisible() || !widget->IsEnabled() )
        return;
    if ( widget->IsFocusable() )
        focusable.push_back( widget );
    if ( !widget->AreChildrenShown() )
        return;
    for ( UInt32 i=0; i<(UInt32)widget->m_children.size(); ++i )
        CollectFocusable( widget->m_children[ i ], focusable );
}

/*-------------------------------------------------------------------------*/

CWidget*
CGUIContext::GetRootOf( CWidget* widget ) const
{GUCEF_TRACE;

    while ( GUCEF_NULL != widget && GUCEF_NULL != widget->m_parent )
        widget = widget->m_parent;
    return widget;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::Navigate( TNavigation direction )
{GUCEF_TRACE;

    FlushLayoutIfNeeded();

    // the scope: the popup, the modal root, the root of the focus, else the topmost root
    CWidget* scope = m_popup;
    if ( GUCEF_NULL == scope )
        scope = GetModalRoot();
    if ( GUCEF_NULL == scope && GUCEF_NULL != m_focus )
        scope = GetRootOf( m_focus );
    if ( GUCEF_NULL == scope && !m_roots.empty() )
        scope = m_roots.back();
    if ( GUCEF_NULL == scope )
        return false;

    TWidgetVector focusable;
    CollectFocusable( scope, focusable );
    if ( focusable.empty() )
        return false;

    // tab order: widgets with a TabIndex >= 0 by that index, then the rest in tree order
    TWidgetVector ordered;
    GUCEF::vector< std::pair< Int32, UInt32 > > indexed;
    for ( UInt32 i=0; i<(UInt32)focusable.size(); ++i )
    {
        Int32 tabIndex = focusable[ i ]->GetIntProperty( EWidgetProperty_TabIndex );
        if ( tabIndex >= 0 )
            indexed.push_back( std::pair< Int32, UInt32 >( tabIndex, i ) );
    }
    std::stable_sort( indexed.begin(), indexed.end() );
    for ( UInt32 i=0; i<(UInt32)indexed.size(); ++i )
        ordered.push_back( focusable[ indexed[ i ].second ] );
    for ( UInt32 i=0; i<(UInt32)focusable.size(); ++i )
        if ( focusable[ i ]->GetIntProperty( EWidgetProperty_TabIndex ) < 0 )
            ordered.push_back( focusable[ i ] );

    if ( GUCEF_NULL == m_focus || !IsDescendantOf( m_focus, scope ) )
        return SetFocus( NAVIGATION_PREVIOUS == direction ? ordered.back() : ordered.front() );

    Int32 current = -1;
    for ( UInt32 i=0; i<(UInt32)ordered.size(); ++i )
        if ( ordered[ i ] == m_focus )
            current = (Int32) i;

    if ( NAVIGATION_NEXT == direction || NAVIGATION_PREVIOUS == direction )
    {
        Int32 count = (Int32) ordered.size();
        Int32 next = NAVIGATION_NEXT == direction ? ( current + 1 ) % count : ( current - 1 + count ) % count;
        return SetFocus( ordered[ next ] );
    }

    // an explicit neighbour first
    const EWidgetProperty neighbourProperty = NAVIGATION_UP == direction ? EWidgetProperty_NavUp : NAVIGATION_DOWN == direction ? EWidgetProperty_NavDown :
                                              NAVIGATION_LEFT == direction ? EWidgetProperty_NavLeft : EWidgetProperty_NavRight;
    CString neighbourName = m_focus->GetProperty( neighbourProperty );
    if ( !neighbourName.IsNULLOrEmpty() )
    {
        CWidget* neighbour = scope->GetName() == neighbourName ? scope : scope->FindWidget( neighbourName );
        if ( GUCEF_NULL != neighbour && neighbour->IsFocusable() )
            return SetFocus( neighbour );
    }

    // else the nearest focusable widget in that direction, measured between centres; leaving the line costs double
    const CRect& from = m_focus->m_rect;
    Int32 fx = from.left + from.width / 2;
    Int32 fy = from.top + from.height / 2;
    CWidget* best = GUCEF_NULL;
    Int64 bestCost = 0;
    for ( UInt32 i=0; i<(UInt32)ordered.size(); ++i )
    {
        CWidget* candidate = ordered[ i ];
        if ( candidate == m_focus )
            continue;
        const CRect& to = candidate->m_rect;
        Int32 cx = to.left + to.width / 2;
        Int32 cy = to.top + to.height / 2;
        Int32 primary = 0;
        Int32 secondary = 0;
        switch ( direction )
        {
            case NAVIGATION_UP: primary = fy - cy; secondary = cx - fx; break;
            case NAVIGATION_DOWN: primary = cy - fy; secondary = cx - fx; break;
            case NAVIGATION_LEFT: primary = fx - cx; secondary = cy - fy; break;
            default: primary = cx - fx; secondary = cy - fy; break;
        }
        if ( primary <= 0 )
            continue;
        if ( secondary < 0 )
            secondary = -secondary;
        Int64 cost = (Int64) primary + 2 * (Int64) secondary;
        if ( GUCEF_NULL == best || cost < bestCost )
        {
            best = candidate;
            bestCost = cost;
        }
    }
    if ( GUCEF_NULL == best )
        return false;
    return SetFocus( best );
}

/*-------------------------------------------------------------------------*/

UInt64
CGUIContext::GetTimeInMs( void ) const
{GUCEF_TRACE;

    return m_timeInMs;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::RenderFrame( UInt32 deltaInMs )
{GUCEF_TRACE;

    m_timeInMs += deltaInMs;

    ++m_dispatchDepth;
    CORE::TCloneableUInt32 eventData( deltaInMs );
    NotifyObservers( FrameStartedEvent, &eventData );

    // widgets with time based behaviour: animations, video, the caret
    TWidgetVector updating;
    for ( TWidgetSet::iterator i=m_widgets.begin(); i!=m_widgets.end(); ++i )
    {
        if ( !(*i)->NeedsUpdate() )
            continue;

        // a widget in a part of another widget that is dormant (a slide that is not on screen) is not updated
        bool allowed = true;
        for ( const CWidget* ancestor=(*i)->m_parent; allowed && GUCEF_NULL != ancestor; ancestor=ancestor->m_parent )
            allowed = ancestor->AllowsUpdateOf( **i );
        if ( allowed )
            updating.push_back( *i );
    }
    for ( UInt32 i=0; i<(UInt32)updating.size(); ++i )
        if ( m_widgets.find( updating[ i ] ) != m_widgets.end() )
            updating[ i ]->OnUpdate( deltaInMs );
    --m_dispatchDepth;
    ProcessPendingDestroys();

    FlushChanges();
    UpdatePointerTarget();
    FlushChanges();
    OnRender();
    NotifyObservers( FrameRenderedEvent );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::FlushLayoutIfNeeded( void )
{GUCEF_TRACE;

    if ( m_layoutDirty && !m_inFlush )
        UpdateLayout();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::FlushChanges( void )
{GUCEF_TRACE;

    if ( m_inFlush )
        return;
    m_inFlush = true;

    if ( m_layoutDirty )
        UpdateLayout();

    // parents before children, so a native parent exists before its children are put in it
    UInt32 rounds = 0;
    while ( !m_dirtyWidgets.empty() && rounds++ < 8 )
    {
        TWidgetVector dirty( m_dirtyWidgets.begin(), m_dirtyWidgets.end() );
        m_dirtyWidgets.clear();
        GUCEF::vector< std::pair< Int32, CWidget* > > byDepth;
        for ( UInt32 i=0; i<(UInt32)dirty.size(); ++i )
            if ( m_widgets.find( dirty[ i ] ) != m_widgets.end() )
                byDepth.push_back( std::pair< Int32, CWidget* >( Depth( dirty[ i ] ), dirty[ i ] ) );
        std::stable_sort( byDepth.begin(), byDepth.end() );
        for ( UInt32 i=0; i<(UInt32)byDepth.size(); ++i )
            FlushWidget( *byDepth[ i ].second );
        if ( m_layoutDirty )
            UpdateLayout();
    }

    if ( m_rootOrderDirty )
    {
        m_rootOrderDirty = false;
        OnRootOrderChanged();
    }
    m_inFlush = false;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::FlushWidget( CWidget& widget )
{GUCEF_TRACE;

    CWidgetHandler* handler = widget.m_handler;
    CWidget::SPropertyMask dirtyMask = widget.m_dirtyMask;
    CWidget::TStringSet dirtyCustom;
    dirtyCustom.swap( widget.m_dirtyCustomProperties );
    widget.m_dirtyMask = CWidget::SPropertyMask();

    if ( GUCEF_NULL == handler )
    {
        widget.m_parentDirty = widget.m_stateDirty = widget.m_rectDirty = widget.m_childOrderDirty = false;
        return;
    }

    if ( widget.m_parentDirty )
    {
        widget.m_parentDirty = false;
        handler->ApplyParent( widget );
    }

    // the drivers take the names: the id turns into the name here, once per change; the order is that of the names (the ids are in it)
    CWidget::TStringSet::const_iterator custom = dirtyCustom.begin();
    if ( !dirtyMask.IsEmpty() || !dirtyCustom.empty() )
    {
        for ( UInt32 id=dirtyMask.NextSet( 1 ); id<(UInt32)EWidgetProperty_Count; id=dirtyMask.NextSet( id + 1 ) )
        {
            const EWidgetProperty property = (EWidgetProperty) id;
            const CString& name = WidgetPropertyToString( property );
            while ( custom != dirtyCustom.end() && (*custom) < name )
            {
                CString customValue = widget.GetPropertyRef( *custom );
                ApplyPropertyToHandler( widget, *handler, *custom, customValue );
                ++custom;
            }
            CString value = widget.GetPropertyRef( property );
            ApplyPropertyToHandler( widget, *handler, name, value );
        }
        while ( custom != dirtyCustom.end() )
        {
            CString customValue = widget.GetPropertyRef( *custom );
            ApplyPropertyToHandler( widget, *handler, *custom, customValue );
            ++custom;
        }
    }
    if ( widget.m_stateDirty )
    {
        widget.m_stateDirty = false;
        handler->ApplyState( widget );
    }
    if ( widget.m_rectDirty )
    {
        widget.m_rectDirty = false;
        handler->ApplyLayout( widget, widget.m_rect );
    }
    if ( widget.m_childOrderDirty )
    {
        widget.m_childOrderDirty = false;
        handler->ApplyChildOrder( widget );
    }
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::ApplyPropertyToHandler( CWidget& widget, CWidgetHandler& handler, const CString& name, const CString& value )
{GUCEF_TRACE;

    if ( !widget.m_applierOverrides.empty() )
    {
        CWidget::TApplierOverrideMap::iterator o = widget.m_applierOverrides.find( name );
        if ( o != widget.m_applierOverrides.end() && GUCEF_NULL != (*o).second )
        {
            (*o).second( handler, widget, value );
            return;
        }
    }
    handler.ApplyProperty( widget, name, value );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::InvalidateLayout( void )
{GUCEF_TRACE;

    m_layoutDirty = true;
}

/*-------------------------------------------------------------------------*/

UInt32
CGUIContext::GetLayoutRevision( void ) const
{GUCEF_TRACE;

    return m_layoutRevision;
}

/*-------------------------------------------------------------------------*/

CLayoutDebugOverlay&
CGUIContext::GetLayoutDebugOverlay( void )
{GUCEF_TRACE;

    return *m_layoutDebugOverlay;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::UpdateLayout( void )
{GUCEF_TRACE;

    m_layoutDirty = false;
    ++m_layoutRevision;
    CRect screen( 0, 0, (Int32) GetLogicalWidth(), (Int32) GetLogicalHeight() );
    for ( TWidgetSet::iterator i=m_widgets.begin(); i!=m_widgets.end(); ++i )
    {
        CWidget* widget = *i;
        if ( GUCEF_NULL == widget->m_parent )
            PlaceWidget( *widget, screen, false );
    }
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::ResolveSize( const CWidget& widget, const CRect& area, Int32& width, Int32& height ) const
{GUCEF_TRACE;

    CString sizeValue = widget.GetProperty( EWidgetProperty_Size );
    Int32 naturalWidth = 0, naturalHeight = 0;
    bool natural = sizeValue.IsNULLOrEmpty();
    if ( natural )
        widget.GetNaturalSize( naturalWidth, naturalHeight );

    if ( natural )
    {
        width = naturalWidth;
        height = naturalHeight;
        widget.AdjustSize( width, height, area );
        return;
    }
    CUVector size;
    CUVector::FromString( sizeValue, size );
    Float32 scaleX = 1.0f, scaleY = 1.0f;
    GetLayoutScale( widget, scaleX, scaleY );
    width = ResolveScaled( size.GetX(), area.width, scaleX );
    height = ResolveScaled( size.GetY(), area.height, scaleY );

    // a widget that sizes its height to its content (a group box) keeps the width of its Size
    if ( widget.GetBoolProperty( EWidgetProperty_AutoHeight ) && widget.GetNaturalSize( naturalWidth, naturalHeight ) )
        height = naturalHeight;

    // a single line of text is never given less than the height of its line (GetMinimumLineHeight(); a height with a pixel part; a purely
    // relative height follows its parent): its top stays for VAlign Top, its centre or bottom for Center and Bottom
    if ( 0 != size.GetY().GetPixelValue() && IsSingleLineTextWidget( widget ) )
    {
        const Int32 lineHeight = const_cast< CGUIContext* >( this )->GetMinimumLineHeight( widget.GetPropertyRef( EWidgetProperty_Font ) );
        if ( height < lineHeight )
            height = lineHeight;
    }
    widget.AdjustSize( width, height, area );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsSingleLineTextWidget( const CWidget& widget )
{GUCEF_TRACE;

    // the inputs always have a line of text; labels, buttons and check boxes when they have a text (an empty label can be a rule
    // or a spacer); a button that is a picture is the size of its picture
    if ( widget.IsRegisteredAs( "Editbox" ) || widget.IsRegisteredAs( "Combobox" ) || widget.IsRegisteredAs( "Spinner" ) )
        return true;
    if ( widget.IsRegisteredAs( "Label" ) )
        return !widget.GetBoolProperty( EWidgetProperty_WordWrap ) && !widget.GetPropertyRef( EWidgetProperty_Text ).IsNULLOrEmpty();
    if ( widget.IsRegisteredAs( "Button" ) )
        return !widget.GetPropertyRef( EWidgetProperty_Text ).IsNULLOrEmpty() && widget.GetPropertyRef( EWidgetProperty_NormalImage ).IsNULLOrEmpty();
    return false;
}

/*-------------------------------------------------------------------------*/

CRect
CGUIContext::ResolvePlacedRect( const CWidget& widget, const CRect& area ) const
{GUCEF_TRACE;

    Int32 width = 0, height = 0;
    ResolveSize( widget, area, width, height );

    // a size that is the part of a small parent less pixels can come out negative: there is nothing of the widget then
    if ( width < 0 )
        width = 0;
    if ( height < 0 )
        height = 0;

    Float32 scaleX = 1.0f, scaleY = 1.0f;
    GetLayoutScale( widget, scaleX, scaleY );
    CUVector position = widget.GetUVectorProperty( EWidgetProperty_Position );
    Int32 x = ResolveScaled( position.GetX(), area.width, scaleX );
    Int32 y = ResolveScaled( position.GetY(), area.height, scaleY );

    // the position may be the centre or far edge of the widget instead of its top left
    CString hAlign = widget.GetProperty( EWidgetProperty_HAlign );
    if ( hAlign == "Center" )
        x -= width / 2;
    else if ( hAlign == "Right" )
        x -= width;
    CString vAlign = widget.GetProperty( EWidgetProperty_VAlign );
    if ( vAlign == "Center" )
        y -= height / 2;
    else if ( vAlign == "Bottom" )
        y -= height;

    return CRect( area.left + x, area.top + y, width, height );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::PlaceWidget( CWidget& widget, const CRect& area, bool sizeFromArea )
{GUCEF_TRACE;

    CRect rect;
    if ( sizeFromArea )
        rect = area;
    else
        rect = ResolvePlacedRect( widget, area );

    widget.AdjustPlacement( rect, area, sizeFromArea );
    ApplyLayoutResult( widget, rect );
    LayoutChildren( widget );
    ApplyRenderTransform( widget );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::GetLayoutScale( const CWidget& widget, Float32& scaleX, Float32& scaleY ) const
{GUCEF_TRACE;

    scaleX = 1.0f;
    scaleY = 1.0f;
    for ( const CWidget* ancestor=widget.m_parent; GUCEF_NULL != ancestor; ancestor=ancestor->m_parent )
    {
        Float32 x = 1.0f, y = 1.0f;
        if ( ancestor->GetContentScale( x, y ) )
        {
            scaleX *= x;
            scaleY *= y;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::PlaceSlotChild( CWidget& child, const CRect& area, UInt32 defaultAlign )
{GUCEF_TRACE;

    Float32 scaleX = 1.0f, scaleY = 1.0f;
    GetLayoutScale( child, scaleX, scaleY );
    const CLayoutSlot slot( child, scaleX, scaleY );
    if ( !slot.IsSet() && CLayoutSlot::ALIGN_UNSET == (CLayoutSlot::EAlign) defaultAlign )
    {
        PlaceWidget( child, area, false );
        return;
    }

    // the room of the child is the area less the padding of its slot; an axis without an alignment keeps the Position and Size of the child
    const CRect room( area.left + slot.GetPaddingLeft(), area.top + slot.GetPaddingTop(),
                      area.width - slot.GetPaddingLeft() - slot.GetPaddingRight(), area.height - slot.GetPaddingTop() - slot.GetPaddingBottom() );
    const CRect own = ResolvePlacedRect( child, CRect( room.left, room.top, room.width < 0 ? 0 : room.width, room.height < 0 ? 0 : room.height ) );

    CLayoutSlot::EAlign horizontal = slot.GetHorizontalAlign();
    if ( CLayoutSlot::ALIGN_UNSET == horizontal )
        horizontal = (CLayoutSlot::EAlign) defaultAlign;
    CLayoutSlot::EAlign vertical = slot.GetVerticalAlign();
    if ( CLayoutSlot::ALIGN_UNSET == vertical )
        vertical = (CLayoutSlot::EAlign) defaultAlign;

    Int32 x = own.left, y = own.top, width = own.width, height = own.height;
    if ( CLayoutSlot::ALIGN_UNSET != horizontal )
        CLayoutSlot::AlignAxis( horizontal, room.left, room.width, 0, 0, own.width, x, width );
    if ( CLayoutSlot::ALIGN_UNSET != vertical )
        CLayoutSlot::AlignAxis( vertical, room.top, room.height, 0, 0, own.height, y, height );
    PlaceWidget( child, CRect( x, y, width, height ), true );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::LayoutBox( CWidget& widget, const CRect& content, bool horizontal )
{GUCEF_TRACE;

    Float32 boxScaleX = 1.0f, boxScaleY = 1.0f;
    GetLayoutScale( widget, boxScaleX, boxScaleY );
    const Int32 spacing = CLayoutSlot::ScaleLength( widget.GetIntProperty( EWidgetProperty_Spacing ), horizontal ? boxScaleX : boxScaleY );

    const UInt32 count = (UInt32) widget.m_children.size();
    GUCEF::vector< Int32 > widths( count, 0 );
    GUCEF::vector< Int32 > heights( count, 0 );
    GUCEF::vector< CLayoutSlot > slots( count );
    GUCEF::vector< bool > filling( count, false );
    Int32 used = 0;
    Float32 weightSum = 0.0f;
    UInt32 visibleCount = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        CWidget& child = *widget.m_children[ i ];
        Float32 scaleX = 1.0f, scaleY = 1.0f;
        GetLayoutScale( child, scaleX, scaleY );
        slots[ i ] = CLayoutSlot( child, scaleX, scaleY );
        ResolveSize( child, content, widths[ i ], heights[ i ] );
        if ( !child.IsVisible() )
            continue;
        ++visibleCount;
        filling[ i ] = slots[ i ].IsFilling();
        if ( filling[ i ] )
        {
            weightSum += slots[ i ].GetFill();
            continue;
        }
        used += horizontal ? widths[ i ] + slots[ i ].GetPaddingLeft() + slots[ i ].GetPaddingRight()
                           : heights[ i ] + slots[ i ].GetPaddingTop() + slots[ i ].GetPaddingBottom();
    }
    if ( visibleCount > 1 )
        used += (Int32) ( visibleCount - 1 ) * spacing;

    // the room that is left goes to the children with a weight, in proportion; the rounding is spread so the parts add up to the room
    Int32 remaining = ( horizontal ? content.width : content.height ) - used;
    if ( remaining < 0 )
        remaining = 0;
    Float32 weightSeen = 0.0f;
    Int32 given = 0;

    Int32 offset = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        CWidget& child = *widget.m_children[ i ];
        const CLayoutSlot& slot = slots[ i ];
        const bool visible = child.IsVisible();

        Int32 mainLength = horizontal ? widths[ i ] + slot.GetPaddingLeft() + slot.GetPaddingRight() : heights[ i ] + slot.GetPaddingTop() + slot.GetPaddingBottom();
        if ( visible && filling[ i ] )
        {
            weightSeen += slot.GetFill();
            const Int32 upTo = (Int32) ( (Float32) remaining * ( weightSeen / weightSum ) + 0.5f );
            mainLength = upTo - given;
            given = upTo;
        }

        // the cell of the child: along the box the part this child has, across it the whole content
        CRect cell;
        CLayoutSlot::EAlign mainAlign, crossAlign;
        Int32 mainBefore, mainAfter, crossBefore, crossAfter;
        if ( horizontal )
        {
            cell = CRect( content.left + offset, content.top, mainLength, content.height );
            mainAlign = slot.GetHorizontalAlign();
            crossAlign = slot.GetVerticalAlign();
            mainBefore = slot.GetPaddingLeft(); mainAfter = slot.GetPaddingRight();
            crossBefore = slot.GetPaddingTop(); crossAfter = slot.GetPaddingBottom();
        }
        else
        {
            cell = CRect( content.left, content.top + offset, content.width, mainLength );
            mainAlign = slot.GetVerticalAlign();
            crossAlign = slot.GetHorizontalAlign();
            mainBefore = slot.GetPaddingTop(); mainAfter = slot.GetPaddingBottom();
            crossBefore = slot.GetPaddingLeft(); crossAfter = slot.GetPaddingRight();
        }
        if ( CLayoutSlot::ALIGN_UNSET == mainAlign )
            mainAlign = filling[ i ] ? CLayoutSlot::ALIGN_FILL : CLayoutSlot::ALIGN_BEGIN;
        if ( CLayoutSlot::ALIGN_UNSET == crossAlign )
        {
            // the alignment a child of a box always had: its VAlign in a row, its HAlign in a column; at the start otherwise
            const CString legacy = child.GetProperty( horizontal ? EWidgetProperty_VAlign : EWidgetProperty_HAlign );
            crossAlign = legacy == "Center" ? CLayoutSlot::ALIGN_CENTER : ( legacy == "Bottom" || legacy == "Right" ? CLayoutSlot::ALIGN_END : CLayoutSlot::ALIGN_BEGIN );
        }

        Int32 mainStart = 0, mainSize = 0, crossStart = 0, crossSize = 0;
        if ( horizontal )
        {
            CLayoutSlot::AlignAxis( mainAlign, cell.left, cell.width, mainBefore, mainAfter, widths[ i ], mainStart, mainSize );
            CLayoutSlot::AlignAxis( crossAlign, cell.top, cell.height, crossBefore, crossAfter, heights[ i ], crossStart, crossSize );
            PlaceWidget( child, CRect( mainStart, crossStart, mainSize, crossSize ), true );
        }
        else
        {
            CLayoutSlot::AlignAxis( mainAlign, cell.top, cell.height, mainBefore, mainAfter, heights[ i ], mainStart, mainSize );
            CLayoutSlot::AlignAxis( crossAlign, cell.left, cell.width, crossBefore, crossAfter, widths[ i ], crossStart, crossSize );
            PlaceWidget( child, CRect( crossStart, mainStart, crossSize, mainSize ), true );
        }
        if ( visible )
            offset += mainLength + spacing;
    }
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::LayoutGrid( CWidget& widget, const CRect& content )
{GUCEF_TRACE;

    Float32 boxScaleX = 1.0f, boxScaleY = 1.0f;
    GetLayoutScale( widget, boxScaleX, boxScaleY );
    const Int32 spacing = CLayoutSlot::ScaleLength( widget.GetIntProperty( EWidgetProperty_Spacing ), boxScaleX );
    Int32 columns = widget.GetIntProperty( EWidgetProperty_Columns );
    if ( columns < 1 )
        columns = 1;

    // equal columns, each row as high as its highest child (with the padding of its slot)
    const Int32 cellWidth = ( content.width - ( columns - 1 ) * spacing ) / columns;
    Int32 y = content.top;
    UInt32 index = 0;
    TWidgetVector visible;
    for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
        if ( widget.m_children[ i ]->IsVisible() )
            visible.push_back( widget.m_children[ i ] );
        else
            PlaceWidget( *widget.m_children[ i ], CRect( content.left, content.top, 0, 0 ), true );
    while ( index < (UInt32) visible.size() )
    {
        Int32 rowHeight = 0;
        for ( Int32 c=0; c<columns && index + c < (UInt32) visible.size(); ++c )
        {
            Int32 w = 0, h = 0;
            ResolveSize( *visible[ index + c ], CRect( 0, 0, cellWidth, content.height ), w, h );
            Float32 scaleX = 1.0f, scaleY = 1.0f;
            GetLayoutScale( *visible[ index + c ], scaleX, scaleY );
            const CLayoutSlot slot( *visible[ index + c ], scaleX, scaleY );
            h += slot.GetPaddingTop() + slot.GetPaddingBottom();
            if ( h > rowHeight )
                rowHeight = h;
        }
        for ( Int32 c=0; c<columns && index < (UInt32) visible.size(); ++c, ++index )
        {
            CWidget& child = *visible[ index ];
            const CRect cell( content.left + c * ( cellWidth + spacing ), y, cellWidth, rowHeight );
            Float32 scaleX = 1.0f, scaleY = 1.0f;
            GetLayoutScale( child, scaleX, scaleY );
            const CLayoutSlot slot( child, scaleX, scaleY );
            if ( !slot.IsSet() )
            {
                PlaceWidget( child, cell, true );
                continue;
            }
            Int32 w = 0, h = 0;
            ResolveSize( child, cell, w, h );
            CLayoutSlot::EAlign horizontal = CLayoutSlot::ALIGN_UNSET == slot.GetHorizontalAlign() ? CLayoutSlot::ALIGN_FILL : slot.GetHorizontalAlign();
            CLayoutSlot::EAlign vertical = CLayoutSlot::ALIGN_UNSET == slot.GetVerticalAlign() ? CLayoutSlot::ALIGN_FILL : slot.GetVerticalAlign();
            Int32 x = 0, cy = 0, width = 0, height = 0;
            CLayoutSlot::AlignAxis( horizontal, cell.left, cell.width, slot.GetPaddingLeft(), slot.GetPaddingRight(), w, x, width );
            CLayoutSlot::AlignAxis( vertical, cell.top, cell.height, slot.GetPaddingTop(), slot.GetPaddingBottom(), h, cy, height );
            PlaceWidget( child, CRect( x, cy, width, height ), true );
        }
        y += rowHeight + spacing;
    }
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::LayoutScaleBox( CWidget& widget )
{GUCEF_TRACE;

    CScaleBox* box = CWidget::As< CScaleBox >( &widget );
    if ( GUCEF_NULL == box )
    {
        for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
            PlaceWidget( *widget.m_children[ i ], widget.m_rect, false );
        return;
    }

    // the content at its design size: the box does not scale while it is measured
    box->ResetContentScale();
    Int32 designWidth = 0, designHeight = 0;
    for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
    {
        if ( !widget.m_children[ i ]->IsVisible() )
            continue;
        Int32 w = 0, h = 0;
        ResolveSize( *widget.m_children[ i ], widget.m_rect, w, h );
        if ( w > designWidth ) designWidth = w;
        if ( h > designHeight ) designHeight = h;
    }
    box->UpdateContentScale( designWidth, designHeight );
    for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
        PlaceSlotChild( *widget.m_children[ i ], widget.m_rect, CLayoutSlot::ALIGN_CENTER );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::ApplyRenderTransform( CWidget& widget )
{GUCEF_TRACE;

    if ( !widget.HasProperty( EWidgetProperty_RenderTransform ) )
        return;
    const CString& text = widget.GetPropertyRef( EWidgetProperty_RenderTransform );
    if ( text.IsNULLOrEmpty() )
        return;

    // "tx,ty,sx,sy,shear,angle": a move, a scale, a shear and a rotation in degrees
    CString::StringVector parts = text.ParseElements( ',', false );
    Float32 values[ 6 ] = { 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f };
    for ( UInt32 i=0; i<6 && i<(UInt32)parts.size(); ++i )
        values[ i ] = CORE::StringToFloat( parts[ i ], values[ i ] );
    if ( 0.0f == values[ 0 ] && 0.0f == values[ 1 ] && 1.0f == values[ 2 ] && 1.0f == values[ 3 ] && 0.0f == values[ 4 ] && 0.0f == values[ 5 ] )
        return;
    if ( ( 0.0f != values[ 4 ] || 0.0f != values[ 5 ] ) && !m_renderRotationReported )
    {
        m_renderRotationReported = true;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "GUIContext: The shear and rotation of the RenderTransform of \"" << widget.GetNamePath() << "\" are not drawn: the drawing commands are upright rectangles; the move and the scale are applied" );
    }

    Float32 pivot[ 2 ] = { 0.5f, 0.5f };
    CString::StringVector pivotParts = widget.GetPropertyRef( EWidgetProperty_RenderPivot ).ParseElements( ',', false );
    for ( UInt32 i=0; i<2 && i<(UInt32)pivotParts.size(); ++i )
        pivot[ i ] = CORE::StringToFloat( pivotParts[ i ], pivot[ i ] );

    const CRect& rect = widget.m_rect;
    const Float32 pivotX = (Float32) rect.left + pivot[ 0 ] * (Float32) rect.width;
    const Float32 pivotY = (Float32) rect.top + pivot[ 1 ] * (Float32) rect.height;
    TransformSubtree( widget, pivotX, pivotY, values[ 2 ], values[ 3 ], values[ 0 ], values[ 1 ] );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::TransformSubtree( CWidget& widget, Float32 pivotX, Float32 pivotY, Float32 scaleX, Float32 scaleY, Float32 translateX, Float32 translateY )
{GUCEF_TRACE;

    // about the pivot: move the pivot to the origin, scale, move it back and then by the translation
    const MATH::CTAffine2D< Float32 > transform = MATH::CTAffine2D< Float32 >::Translation( pivotX + translateX, pivotY + translateY ).Multiply(
        MATH::CTAffine2D< Float32 >::Scaling( scaleX, scaleY ).Multiply( MATH::CTAffine2D< Float32 >::Translation( -pivotX, -pivotY ) ) );

    const CRect& rect = widget.m_rect;
    Float32 x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f;
    transform.Apply( (Float32) rect.left, (Float32) rect.top, x0, y0 );
    transform.Apply( (Float32) rect.Right(), (Float32) rect.Bottom(), x1, y1 );
    const Float32 left = x0 < x1 ? x0 : x1;
    const Float32 top = y0 < y1 ? y0 : y1;
    const Float32 width = x0 < x1 ? x1 - x0 : x0 - x1;
    const Float32 height = y0 < y1 ? y1 - y0 : y0 - y1;
    ApplyLayoutResult( widget, CRect( (Int32) ( left + 0.5f ), (Int32) ( top + 0.5f ), (Int32) ( width + 0.5f ), (Int32) ( height + 0.5f ) ) );
    for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
        TransformSubtree( *widget.m_children[ i ], pivotX, pivotY, scaleX, scaleY, translateX, translateY );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::ApplyLayoutResult( CWidget& widget, const CRect& rect )
{GUCEF_TRACE;

    if ( widget.m_rect == rect )
        return;
    widget.m_rect = rect;
    widget.m_rectDirty = true;
    m_dirtyWidgets.insert( &widget );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::ShiftSubtree( CWidget& widget, Int32 dy )
{GUCEF_TRACE;

    const CRect& rect = widget.m_rect;
    ApplyLayoutResult( widget, CRect( rect.left, rect.top + dy, rect.width, rect.height ) );
    for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
        ShiftSubtree( *widget.m_children[ i ], dy );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::LayoutScrollPanel( CScrollPanel& panel )
{GUCEF_TRACE;

    // the children are placed in the area of the column left of the scroll bar, moved up by the scroll position
    const CRect& rect = panel.m_rect;
    const CRect view = panel.GetViewportRect();
    Int32 viewWidth = view.width;
    Int32 viewHeight = rect.height < 0 ? 0 : rect.height;
    Int32 requested = panel.GetIntProperty( EWidgetProperty_ScrollPosition );
    Int32 scroll = requested < 0 ? 0 : requested;

    CRect area( rect.left + view.left, rect.top - scroll, viewWidth, viewHeight );
    Int32 bottom = rect.top - scroll;
    for ( UInt32 i=0; i<(UInt32)panel.m_children.size(); ++i )
    {
        CWidget& child = *panel.m_children[ i ];
        PlaceWidget( child, area, false );
        if ( child.IsVisible() && child.m_rect.Bottom() > bottom )
            bottom = child.m_rect.Bottom();
    }

    // the content from its top edge, as if it were not scrolled
    Int32 content = bottom - ( rect.top - scroll );
    if ( content > 0 )
        content += panel.GetIntProperty( EWidgetProperty_BottomPadding );
    panel.SetExtent( content, viewHeight );

    Int32 maxScroll = panel.GetMaxScrollPosition();
    if ( scroll > maxScroll )
    {
        // the content became smaller than what was scrolled out
        for ( UInt32 i=0; i<(UInt32)panel.m_children.size(); ++i )
            ShiftSubtree( *panel.m_children[ i ], scroll - maxScroll );
        scroll = maxScroll;
    }
    if ( scroll != requested )
        panel.SetIntProperty( EWidgetProperty_ScrollPosition, scroll );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::LayoutChildren( CWidget& widget )
{GUCEF_TRACE;

    // what a collapsed window hides is not laid out, it is when the window is expanded
    if ( !widget.AreChildrenShown() )
        return;

    CWidgetTypeRegistry& registry = CGuiGlobal::Instance()->GetWidgetTypeRegistry();
    const CString& type = widget.GetType();
    if ( registry.IsA( type, "ScrollPanel" ) )
    {
        CScrollPanel* scrollPanel = widget.AsScrollPanel();
        if ( GUCEF_NULL != scrollPanel )
        {
            LayoutScrollPanel( *scrollPanel );
            return;
        }
    }

    if ( registry.IsA( type, "Carousel" ) )
    {
        // the slides are in a widget of the carousel that cuts them off at the room they have; what else is below the carousel covers it
        CCarousel* carousel = CWidget::As< CCarousel >( &widget );
        if ( GUCEF_NULL != carousel )
        {
            carousel->OnLaidOut();
            for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
            {
                CWidget& child = *widget.m_children[ i ];
                if ( &child != carousel->GetViewportWidget() )
                {
                    PlaceWidget( child, widget.m_rect, false );
                    continue;
                }
                const CRect view = carousel->GetViewportRect();
                ApplyLayoutResult( child, CRect( widget.m_rect.left + view.left, widget.m_rect.top + view.top, view.width, view.height ) );
                for ( UInt32 s=0; s<(UInt32)child.m_children.size(); ++s )
                {
                    CWidget& slide = *child.m_children[ s ];
                    CRect slideArea;
                    if ( carousel->GetSlideAreaInContext( &slide, slideArea ) )
                        PlaceWidget( slide, slideArea, true );
                    else
                        PlaceWidget( slide, child.m_rect, false );
                }
            }
            return;
        }
    }

    if ( registry.IsA( type, "ScaledCanvas" ) )
    {
        // the factor follows the rectangle the canvas has now, the children are measured with it
        CScaledCanvas* canvas = CWidget::As< CScaledCanvas >( &widget );
        if ( GUCEF_NULL != canvas )
            canvas->UpdateScale();
    }

    if ( widget.m_children.empty() )
        return;
    bool hbox = registry.IsA( type, "HBox" );
    bool vbox = registry.IsA( type, "VBox" );
    bool grid = registry.IsA( type, "Grid" );
    bool margin = registry.IsA( type, "Margin" );

    if ( registry.IsA( type, "TabControl" ) )
    {
        // the pages fill the area below the tabs
        CTabControl* tabControl = CWidget::As< CTabControl >( &widget );
        Int32 header = GUCEF_NULL != tabControl ? tabControl->GetTabHeight() : widget.GetIntProperty( EWidgetProperty_TabHeight );
        CRect pages( widget.m_rect.left, widget.m_rect.top + header, widget.m_rect.width, widget.m_rect.height - header );
        if ( pages.height < 0 )
            pages.height = 0;
        for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
        {
            CWidget& child = *widget.m_children[ i ];
            if ( registry.IsA( child.GetType(), "TabContentPane" ) )
                PlaceWidget( child, pages, true );
            else
                PlaceWidget( child, widget.m_rect, false );
        }
        return;
    }

    if ( registry.IsA( type, "Splitter" ) )
    {
        // the first two children are the panes, on either side of the handle; any other child covers the splitter
        CSplitter* splitter = CWidget::As< CSplitter >( &widget );
        if ( GUCEF_NULL != splitter )
        {
            CRect firstArea, secondArea;
            splitter->GetPaneRects( firstArea, secondArea );
            for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
            {
                if ( 0 == i )
                    PlaceWidget( *widget.m_children[ i ], firstArea, true );
                else
                if ( 1 == i )
                    PlaceWidget( *widget.m_children[ i ], secondArea, true );
                else
                    PlaceWidget( *widget.m_children[ i ], widget.m_rect, false );
            }
            return;
        }
    }

    if ( registry.IsA( type, "FoldablePanel" ) )
    {
        // the children fill the area below the header
        CFoldablePanel* panel = CWidget::As< CFoldablePanel >( &widget );
        if ( GUCEF_NULL != panel )
        {
            const CRect content = panel->GetContentRect();
            for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
                PlaceWidget( *widget.m_children[ i ], content, false );
            return;
        }
    }

    if ( registry.IsA( type, "ScaleBox" ) )
    {
        LayoutScaleBox( widget );
        return;
    }

    if ( registry.IsA( type, "Overlay" ) || registry.IsA( type, "SizeBox" ) )
    {
        // the children are on top of each other in the area less the padding, each by its slot
        Float32 scaleX = 1.0f, scaleY = 1.0f;
        GetLayoutScale( widget, scaleX, scaleY );
        const Int32 inset = CLayoutSlot::ScaleLength( widget.GetIntProperty( EWidgetProperty_Padding ), scaleX );
        CRect area( widget.m_rect.left + inset, widget.m_rect.top + inset, widget.m_rect.width - 2*inset, widget.m_rect.height - 2*inset );
        if ( area.width < 0 ) area.width = 0;
        if ( area.height < 0 ) area.height = 0;
        for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
            PlaceSlotChild( *widget.m_children[ i ], area, CLayoutSlot::ALIGN_UNSET );
        return;
    }

    if ( !hbox && !vbox && !grid && !margin )
    {
        for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
            PlaceWidget( *widget.m_children[ i ], widget.m_rect, false );
        return;
    }

    // the containers: children are put in the content area (the rectangle less the padding)
    Float32 containerScaleX = 1.0f, containerScaleY = 1.0f;
    GetLayoutScale( widget, containerScaleX, containerScaleY );
    Int32 padding = CLayoutSlot::ScaleLength( widget.GetIntProperty( EWidgetProperty_Padding ), containerScaleX );
    CRect content( widget.m_rect.left + padding, widget.m_rect.top + padding, widget.m_rect.width - 2*padding, widget.m_rect.height - 2*padding );
    if ( registry.IsA( type, "GroupBox" ) )
    {
        // the caption is in the top line of the frame: the children start below it
        CGroupBox* groupBox = CWidget::As< CGroupBox >( &widget );
        Int32 caption = GUCEF_NULL != groupBox ? groupBox->GetCaptionHeight() : 0;
        content.top += caption;
        content.height -= caption;
    }
    if ( content.width < 0 ) content.width = 0;
    if ( content.height < 0 ) content.height = 0;

    if ( margin )
    {
        for ( UInt32 i=0; i<(UInt32)widget.m_children.size(); ++i )
            PlaceWidget( *widget.m_children[ i ], content, true );
        return;
    }

    if ( hbox || vbox )
    {
        LayoutBox( widget, content, hbox );
        return;
    }

    LayoutGrid( widget, content );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::CaptureFrame( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::CapturePresentedFrame( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    return false;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetLayer( Int32 layer )
{GUCEF_TRACE;

    m_layer = layer;
    if ( !m_windowContext.IsNULL() )
        m_windowContext->SortGuiLayers();
}

/*-------------------------------------------------------------------------*/

Int32
CGUIContext::GetLayer( void ) const
{GUCEF_TRACE;

    return m_layer;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsBottomLayer( void ) const
{GUCEF_TRACE;

    if ( m_windowContext.IsNULL() )
        return true;
    const CWindowContext::TGuiContextLayers& layers = m_windowContext->GetGuiLayers();
    return layers.empty() || layers.front() == this;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HasVisibleRoots( void ) const
{GUCEF_TRACE;

    for ( TWidgetVector::const_iterator i=m_roots.begin(); i!=m_roots.end(); ++i )
        if ( GUCEF_NULL != (*i) && (*i)->IsVisible() )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsTakingPointerInput( void ) const
{GUCEF_TRACE;

    return !m_pointerPassThrough && HasVisibleRoots();
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsTakingKeyboardInput( void ) const
{GUCEF_TRACE;

    return !m_keyboardPassThrough && HasVisibleRoots();
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetKeyboardInputPassThrough( bool passThrough )
{GUCEF_TRACE;

    m_keyboardPassThrough = passThrough;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsKeyboardInputPassThrough( void ) const
{GUCEF_TRACE;

    return m_keyboardPassThrough;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetPointerInputPassThrough( bool passThrough )
{GUCEF_TRACE;

    m_pointerPassThrough = passThrough;
    if ( !m_windowContext.IsNULL() )
        m_windowContext->UpdateSystemCursor();
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsPointerInputPassThrough( void ) const
{GUCEF_TRACE;

    return m_pointerPassThrough;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::SetPointerInputFromAdapterEnabled( bool enabled )
{GUCEF_TRACE;

    m_adapterPointerEnabled = enabled;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::IsPointerInputFromAdapterEnabled( void ) const
{GUCEF_TRACE;

    return m_adapterPointerEnabled;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HasHigherLayerHandlingPointerAtCursor( void ) const
{GUCEF_TRACE;

    if ( m_windowContext.IsNULL() )
        return false;
    const CWindowContext::TGuiContextLayers& layers = m_windowContext->GetGuiLayers();
    bool above = false;
    for ( CWindowContext::TGuiContextLayers::const_iterator i=layers.begin(); i!=layers.end(); ++i )
    {
        if ( (*i) == this )
            above = true;
        else
        if ( above && (*i)->IsPointerInputPassThrough() )
        {
            if ( GUCEF_NULL != (*i)->GetHovered() || GUCEF_NULL != (*i)->GetPopup() || GUCEF_NULL != (*i)->m_pressed )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HasHigherLayerTaking( bool pointer, bool keyboard ) const
{GUCEF_TRACE;

    if ( m_windowContext.IsNULL() )
        return false;
    const CWindowContext::TGuiContextLayers& layers = m_windowContext->GetGuiLayers();
    bool above = false;
    for ( CWindowContext::TGuiContextLayers::const_iterator i=layers.begin(); i!=layers.end(); ++i )
    {
        if ( (*i) == this )
            above = true;
        else
        if ( above && ( ( pointer && (*i)->IsTakingPointerInput() ) || ( keyboard && (*i)->IsTakingKeyboardInput() ) ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HasHigherLayerTakingPointerInput( void ) const
{GUCEF_TRACE;

    return HasHigherLayerTaking( true, false );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HasHigherLayerTakingKeyboardInput( void ) const
{GUCEF_TRACE;

    return HasHigherLayerTaking( false, true );
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::HasHigherLayerTakingInput( void ) const
{GUCEF_TRACE;

    return HasHigherLayerTaking( true, true );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::AddInputPreview( CIGuiInputPreview* preview )
{GUCEF_TRACE;

    if ( GUCEF_NULL == preview )
        return;
    for ( UInt32 i = 0; i < (UInt32) m_inputPreviews.size(); ++i )
    {
        if ( m_inputPreviews[ i ] == preview )
            return;
    }
    m_inputPreviews.push_back( preview );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::RemoveInputPreview( CIGuiInputPreview* preview )
{GUCEF_TRACE;

    if ( GUCEF_NULL == preview )
        return;
    for ( TInputPreviewVector::iterator i = m_inputPreviews.begin(); i != m_inputPreviews.end(); ++i )
    {
        if ( ( *i ) == preview )
        {
            m_inputPreviews.erase( i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::PreviewMouseMove( Int32 x, Int32 y )
{GUCEF_TRACE;

    if ( m_inputPreviews.empty() )
        return false;
    TInputPreviewVector snapshot = m_inputPreviews;
    for ( UInt32 i = 0; i < (UInt32) snapshot.size(); ++i )
    {
        CIGuiInputPreview* preview = snapshot[ i ];
        if ( std::find( m_inputPreviews.begin(), m_inputPreviews.end(), preview ) != m_inputPreviews.end() )
        {
            if ( preview->PreviewMouseMove( x, y ) )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::PreviewMouseButton( TMouseButton button, bool down )
{GUCEF_TRACE;

    if ( m_inputPreviews.empty() )
        return false;
    TInputPreviewVector snapshot = m_inputPreviews;
    for ( UInt32 i = 0; i < (UInt32) snapshot.size(); ++i )
    {
        CIGuiInputPreview* preview = snapshot[ i ];
        if ( std::find( m_inputPreviews.begin(), m_inputPreviews.end(), preview ) != m_inputPreviews.end() )
        {
            if ( preview->PreviewMouseButton( button, down ) )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::PreviewMouseWheel( Int32 delta )
{GUCEF_TRACE;

    if ( m_inputPreviews.empty() )
        return false;
    TInputPreviewVector snapshot = m_inputPreviews;
    for ( UInt32 i = 0; i < (UInt32) snapshot.size(); ++i )
    {
        CIGuiInputPreview* preview = snapshot[ i ];
        if ( std::find( m_inputPreviews.begin(), m_inputPreviews.end(), preview ) != m_inputPreviews.end() )
        {
            if ( preview->PreviewMouseWheel( delta ) )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::PreviewKey( INPUT::KeyCode keyCode, bool down, UInt32 modifiers )
{GUCEF_TRACE;

    if ( m_inputPreviews.empty() )
        return false;
    TInputPreviewVector snapshot = m_inputPreviews;
    for ( UInt32 i = 0; i < (UInt32) snapshot.size(); ++i )
    {
        CIGuiInputPreview* preview = snapshot[ i ];
        if ( std::find( m_inputPreviews.begin(), m_inputPreviews.end(), preview ) != m_inputPreviews.end() )
        {
            if ( preview->PreviewKey( keyCode, down, modifiers ) )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CGUIContext::PreviewText( const CString& text )
{GUCEF_TRACE;

    if ( m_inputPreviews.empty() )
        return false;
    TInputPreviewVector snapshot = m_inputPreviews;
    for ( UInt32 i = 0; i < (UInt32) snapshot.size(); ++i )
    {
        CIGuiInputPreview* preview = snapshot[ i ];
        if ( std::find( m_inputPreviews.begin(), m_inputPreviews.end(), preview ) != m_inputPreviews.end() )
        {
            if ( preview->PreviewText( text ) )
                return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::RenderWindowLayers( UInt32 deltaInMs )
{GUCEF_TRACE;

    if ( m_windowContext.IsNULL() )
    {
        RenderFrame( deltaInMs );
        return;
    }

    // the layer that takes the input can be another one than last frame
    m_windowContext->UpdateSystemCursor();

    // a copy: a frame may make or take away contexts
    CWindowContext::TGuiContextLayers layers = m_windowContext->GetGuiLayers();
    for ( CWindowContext::TGuiContextLayers::iterator i=layers.begin(); i!=layers.end(); ++i )
    {
        const CWindowContext::TGuiContextLayers& current = m_windowContext->GetGuiLayers();
        if ( std::find( current.begin(), current.end(), (*i) ) != current.end() )
            (*i)->RenderFrame( deltaInMs );
    }
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnRender( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnRootOrderChanged( void )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnImageChanged( const CString& alias )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnImageRegionChanged( const CString& alias, const CRect& region )
{GUCEF_TRACE;

    OnImageChanged( alias );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnTextureChanged( const CString& /*alias*/ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnEffectChanged( const CString& /*name*/ )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidgetHandler*
CGUIContext::GetWidgetHandler( const CString& widgetType )
{GUCEF_TRACE;

    THandlerCache::iterator i = m_handlerCache.find( widgetType );
    if ( i != m_handlerCache.end() )
        return (*i).second;

    CWidgetHandler* handler = GUCEF_NULL;
    if ( GUCEF_NULL != m_driver )
    {
        GUCEF::vector< CString > chain = CGuiGlobal::Instance()->GetWidgetTypeRegistry().GetTypeChain( widgetType );
        for ( UInt32 c=0; c<(UInt32)chain.size() && GUCEF_NULL == handler; ++c )
            handler = m_driver->GetWidgetHandler( chain[ c ] );
    }
    m_handlerCache[ widgetType ] = handler;
    return handler;
}

/*-------------------------------------------------------------------------*/

CGUIContext*
CGUIContext::AsGUIContext( void )
{GUCEF_TRACE;

    return this;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnWindowRedraw( CORE::CNotifier* notifier    ,
                             const CORE::CEvent& eventId  ,
                             CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the lowest layer draws all layers of the window, in their order
    if ( !IsBottomLayer() )
        return;
    UInt64 tick = MT::PrecisionTickCount();
    UInt64 resolution = MT::PrecisionTimerResolution();
    UInt32 delta = 0;
    if ( 0 != m_lastRealTick && 0 != resolution )
        delta = (UInt32) ( ( tick - m_lastRealTick ) * 1000 / resolution );
    m_lastRealTick = tick;
    RenderWindowLayers( delta );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnWindowSize( CORE::CNotifier* notifier    ,
                           const CORE::CEvent& eventId  ,
                           CORE::CICloneable* eventData )
{GUCEF_TRACE;

    m_layoutDirty = true;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnWindowActivate( CORE::CNotifier* notifier    ,
                               const CORE::CEvent& eventId  ,
                               CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the window was activated or deactivated: a press whose release goes to another window never ends
    CancelPointerCapture( "the window was activated or deactivated" );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnWidgetDirty( CWidget* widget )
{GUCEF_TRACE;

    m_dirtyWidgets.insert( widget );
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnWidgetDestroyed( CWidget* widget )
{GUCEF_TRACE;

    ForgetInteraction( widget, false );
    m_widgets.erase( widget );
    m_dirtyWidgets.erase( widget );
    m_updateWidgets.erase( widget );
    for ( TWidgetVector::iterator i=m_roots.begin(); i!=m_roots.end(); ++i )
    {
        if ( (*i) == widget )
        {
            m_roots.erase( i );
            m_rootOrderDirty = true;
            break;
        }
    }
    m_modalRoots.erase( widget );
    for ( TWidgetVector::iterator i=m_pendingDestroy.begin(); i!=m_pendingDestroy.end(); ++i )
    {
        if ( (*i) == widget )
        {
            m_pendingDestroy.erase( i );
            break;
        }
    }
    widget->m_context = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnWidgetParentChanged( CWidget* widget, CWidget* oldParent )
{GUCEF_TRACE;

    // a widget that moves below another one is no root any more
    if ( GUCEF_NULL != widget->m_parent )
    {
        for ( TWidgetVector::iterator i=m_roots.begin(); i!=m_roots.end(); ++i )
        {
            if ( (*i) == widget )
            {
                m_roots.erase( i );
                m_modalRoots.erase( widget );
                m_rootOrderDirty = true;
                break;
            }
        }
    }
    m_layoutDirty = true;
}

/*-------------------------------------------------------------------------*/

void
CGUIContext::OnWidgetVisibilityChanged( CWidget* widget )
{GUCEF_TRACE;

    if ( !widget->IsVisible() )
        ForgetInteraction( widget, true );
    m_layoutDirty = true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  assetpluginUNITY: the uGUI canvases of a scene as a GUILayout document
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
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#include "AssetConverterLib_CAssetDataObject.h"
#define ASSETCONVERTERLIB_CASSETDATAOBJECT_H
#endif /* ASSETCONVERTERLIB_CASSETDATAOBJECT_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H
#include "assetpluginUNITY_CUnityUiScriptTable.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#include "assetpluginUNITY_CUnityUiNumbers.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIIMAGEMAPPER_H
#include "assetpluginUNITY_CUnityUiImageMapper.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIIMAGEMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIIMAGEMAPPER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUITEXTMAPPER_H
#include "assetpluginUNITY_CUnityUiTextMapper.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUITEXTMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUITEXTMAPPER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUICONTROLMAPPER_H
#include "assetpluginUNITY_CUnityUiControlMapper.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUICONTROLMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUICONTROLMAPPER_H ? */

#include "assetpluginUNITY_CUnityCanvasConverter.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const CORE::CString FullPosition = "0,0 0,0";
const CORE::CString FullSize = "1,0 1,0";

bool
IsText( const CUnityUiComponent* graphic )
{
    return GUCEF_NULL != graphic && ( UNITYUI_TEXT == graphic->kind || UNITYUI_TMPTEXT == graphic->kind );
}

/** The enabled component of the kind on the node, GUCEF_NULL for none */
const CUnityUiComponent*
FindEnabled( const CUnityUiNodeInfo& info, EUnityUiKind kind )
{
    const CUnityUiComponent* component = info.Find( kind );
    return GUCEF_NULL != component && component->IsEnabled() ? component : GUCEF_NULL;
}

const CUnityUiComponent*
FindGroup( const CUnityUiNodeInfo& info )
{
    const CUnityUiComponent* group = FindEnabled( info, UNITYUI_HORIZONTALLAYOUTGROUP );
    if ( GUCEF_NULL == group )
        group = FindEnabled( info, UNITYUI_VERTICALLAYOUTGROUP );
    if ( GUCEF_NULL == group )
        group = FindEnabled( info, UNITYUI_GRIDLAYOUTGROUP );
    return group;
}

const char*
GetRenderModeName( Int32 mode )
{
    return 0 == mode ? "ScreenSpaceOverlay" : ( 1 == mode ? "ScreenSpaceCamera" : "WorldSpace" );
}

/** The kinds of components that need no mention: the layout has no use for them or the widgets take what they carry */
bool
IsSilentKind( EUnityUiKind kind )
{
    switch ( kind )
    {
        case UNITYUI_CANVASRENDERER:
        case UNITYUI_GRAPHICRAYCASTER:
        case UNITYUI_LAYOUTELEMENT:
        case UNITYUI_CANVAS:
        case UNITYUI_CANVASGROUP:
        case UNITYUI_CANVASSCALER:
        case UNITYUI_IMAGE:
        case UNITYUI_RAWIMAGE:
        case UNITYUI_TEXT:
        case UNITYUI_TMPTEXT:
        case UNITYUI_BUTTON:
        case UNITYUI_TOGGLE:
        case UNITYUI_SLIDER:
        case UNITYUI_SCROLLBAR:
        case UNITYUI_SCROLLRECT:
        case UNITYUI_INPUTFIELD:
        case UNITYUI_TMPINPUTFIELD:
        case UNITYUI_DROPDOWN:
        case UNITYUI_TMPDROPDOWN:
        case UNITYUI_MASK:
        case UNITYUI_RECTMASK2D:
        case UNITYUI_HORIZONTALLAYOUTGROUP:
        case UNITYUI_VERTICALLAYOUTGROUP:
        case UNITYUI_GRIDLAYOUTGROUP:
        case UNITYUI_CONTENTSIZEFITTER:
        case UNITYUI_OUTLINE:
        case UNITYUI_SHADOW:
        case UNITYUI_TOGGLEGROUP:
            return true;
        default:
            return false;
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityCanvasConverter::CUnityCanvasConverter( CUnityProject& project )
    : m_project( project )
    , m_context( GUCEF_NULL )
    , m_names()
    , m_isViewport()
    , m_viewportOwner()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnityCanvasConverter::~CUnityCanvasConverter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityCanvasConverter::MakeName( CORE::CDataNode& parent, const CORE::CString& wanted )
{GUCEF_TRACE;

    CORE::CString::StringSet& used = m_names[ &parent ];
    const CORE::CString base = wanted.IsNULLOrEmpty() ? CORE::CString( "Node" ) : wanted;
    CORE::CString name = base;
    UInt32 number = 2;
    while ( used.find( name ) != used.end() )
        name = base + "_" + CORE::UInt32ToString( number++ );
    used.insert( name );
    return name;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CUnityCanvasConverter::AddWidget( CORE::CDataNode& parent, const CORE::CString& type, const CORE::CString& wanted )
{GUCEF_TRACE;

    return GUI::CFormLayout::AddWidgetNode( parent, type, MakeName( parent, wanted ) );
}

/*-------------------------------------------------------------------------*/

void
CUnityCanvasConverter::SetPlace( CORE::CDataNode& widget, const CORE::CString& position, const CORE::CString& size ) const
{GUCEF_TRACE;

    if ( !position.IsNULLOrEmpty() )
        widget.SetAttribute( "position", position );
    if ( !size.IsNULLOrEmpty() )
        widget.SetAttribute( "size", size );
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityCanvasConverter::Convert( void )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = m_project.GetScene();
    if ( scene.m_nodes.empty() )
        return 0;

    CUnityUiTree tree;
    tree.Build( scene );
    GUCEF::vector< UInt32 > roots;
    GUCEF::vector< UInt32 > detached;
    tree.GetRootCanvases( roots );
    tree.GetDetachedRoots( detached );
    if ( roots.empty() && detached.empty() )
        return 0;

    CUnityUiBuildContext context( m_project, tree );
    m_context = &context;
    m_names.clear();
    m_isViewport.assign( tree.GetCount(), false );
    m_viewportOwner.assign( tree.GetCount(), -1 );

    // canvases are drawn in the order of their sorting order, the first one at the bottom
    for ( size_t a=1; a<roots.size(); ++a )
    {
        const UInt32 moving = roots[ a ];
        const CUnityUiComponent* canvas = tree.Get( moving ).Find( UNITYUI_CANVAS );
        const Int32 order = GUCEF_NULL != canvas ? canvas->GetInt( "m_SortingOrder", 0 ) : 0;
        size_t b = a;
        while ( b > 0 )
        {
            const CUnityUiComponent* before = tree.Get( roots[ b - 1 ] ).Find( UNITYUI_CANVAS );
            if ( ( GUCEF_NULL != before ? before->GetInt( "m_SortingOrder", 0 ) : 0 ) <= order )
                break;
            roots[ b ] = roots[ b - 1 ];
            --b;
        }
        roots[ b ] = moving;
    }

    ASSETCONVERTER::CAssetDataObject object( ASSETCONVERTER::CVfsPaths::StemOf( m_project.GetAssetPath() ), ASSETCONVERTER::CAssetDataObject::KindUiLayout );
    object.m_className = "Canvas";
    object.m_sourcePath = m_project.Describe( m_project.GetAssetPath() );
    GUI::CFormLayout::InitLayout( object.m_payload );

    // the first widget of a layout is the form: several canvases and canvas-less UI go in an overlay, which stacks them
    CORE::CDataNode* parent = &object.m_payload;
    if ( roots.size() + detached.size() > 1 )
    {
        parent = GUI::CFormLayout::AddWidgetNode( object.m_payload, "Overlay", "Canvases", FullPosition, FullSize );
        context.ApproximateLayout( "the scene has more than one canvas or UI without a canvas: they are the children of one Overlay, as a layout has one form" );
    }
    for ( size_t r=0; r<roots.size(); ++r )
        BuildCanvas( *parent, roots[ r ] );
    for ( size_t d=0; d<detached.size(); ++d )
        BuildDetachedRoot( *parent, detached[ d ] );

    context.GetResources().WriteTo( object.m_payload );
    if ( context.HasRounded() )
        context.ApproximateLayout( "fractional pixel values of the rectangles were rounded to whole pixels: the layout holds whole pixels" );

    CORE::CString::StringVector problems;
    if ( !GUI::CFormLayout::Validate( object.m_payload, problems ) )
    {
        for ( size_t p=0; p<problems.size(); ++p )
            m_project.Warn( m_project.Describe( m_project.GetAssetPath() ), "the layout has a problem: " + problems[ p ] );
    }

    context.GetResources().GetReferences( object.m_references );
    scene.m_dataObjects.push_back( object );
    m_context = GUCEF_NULL;
    return 1;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CUnityCanvasConverter::BuildCanvas( CORE::CDataNode& parent, UInt32 node )
{GUCEF_TRACE;

    CUnityUiBuildContext& context = *m_context;
    const CUnityUiNodeInfo& info = context.GetTree().Get( node );
    CORE::CDataNode* widget = AddWidget( parent, "ScaledCanvas", info.name );
    SetPlace( *widget, FullPosition, FullSize );
    ApplyCanvas( node, *widget );
    ApplyCommon( node, *widget, true );

    const CUnityUiComponent* graphic = info.FindGraphic();
    if ( GUCEF_NULL != graphic && !IsText( graphic ) )
        CUnityUiImageMapper::ApplyBox( context, node, *graphic, *widget, GUI::EWidgetProperty_BackgroundImage );
    BuildChildren( *widget, node );
    return widget;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CUnityCanvasConverter::BuildDetachedRoot( CORE::CDataNode& parent, UInt32 node )
{GUCEF_TRACE;

    CUnityUiBuildContext& context = *m_context;
    context.Info( node, "the UI has no canvas: its rectangle is placed in the top of the layout" );
    CORE::CDataNode* widget = BuildNode( parent, node, GUCEF_NULL );
    if ( GUCEF_NULL != widget )
        widget->SetAttribute( "position", FullPosition );
    return widget;
}

/*-------------------------------------------------------------------------*/

void
CUnityCanvasConverter::ApplyCanvas( UInt32 node, CORE::CDataNode& widget )
{GUCEF_TRACE;

    CUnityUiBuildContext& context = *m_context;
    const CUnityUiNodeInfo& info = context.GetTree().Get( node );
    const CUnityUiComponent* canvas = info.Find( UNITYUI_CANVAS );
    const CUnityUiComponent* scaler = FindEnabled( info, UNITYUI_CANVASSCALER );

    const Int32 renderMode = GUCEF_NULL != canvas ? canvas->GetInt( "m_RenderMode", 0 ) : 0;
    if ( GUCEF_NULL == scaler )
    {
        context.SetProperty( widget, GUI::EWidgetProperty_ScaleMode, "Constant" );
        context.SetFloatProperty( widget, GUI::EWidgetProperty_ScaleFactor, 1.0f );
    }
    else
    {
        const Int32 mode = scaler->GetInt( "m_UiScaleMode", 0 );
        if ( 1 == mode )
        {
            const Int32 match = scaler->GetInt( "m_ScreenMatchMode", 0 );
            context.SetProperty( widget, GUI::EWidgetProperty_ScaleMode, 0 == match ? "ScreenMatch" : ( 1 == match ? "ScreenExpand" : "ScreenShrink" ) );
            Float32 reference[ 2 ] = { 100.0f, 100.0f };
            scaler->GetComponents( "m_ReferenceResolution", "xy", reference );
            context.SetProperty( widget, GUI::EWidgetProperty_ReferenceSize, CORE::Int32ToString( CUnityUiNumbers::RoundPixels( reference[ 0 ] ) ) + "," + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( reference[ 1 ] ) ) );
            if ( 0 == match )
                context.SetFloatProperty( widget, GUI::EWidgetProperty_Match, scaler->GetFloat( "m_MatchWidthOrHeight", 0.0f ) );
        }
        else
        if ( 2 == mode )
        {
            // physical size: the factor is the dpi of the screen over the dpi of the unit, which is not known here: the fallback dpi of the scaler stands in
            static const Float32 unitDpi[ 5 ] = { 2.54f, 25.4f, 1.0f, 72.0f, 6.0f };
            const Int32 unit = scaler->GetInt( "m_PhysicalUnit", 3 );
            const Float32 dpi = scaler->GetFloat( "m_FallbackScreenDPI", 96.0f );
            context.SetProperty( widget, GUI::EWidgetProperty_ScaleMode, "Constant" );
            context.SetFloatProperty( widget, GUI::EWidgetProperty_ScaleFactor, dpi / unitDpi[ unit < 0 || unit > 4 ? 3 : unit ] );
            context.Approximate( node, "the canvas scales by physical size: the dpi of the screen is not known at conversion, the fallback dpi " + CUnityUiNumbers::FormatFloat( dpi ) + " of the scaler is used" );
            context.AddFact( widget, "physicalUnit", CORE::Int32ToString( unit ) );
        }
        else
        {
            context.SetProperty( widget, GUI::EWidgetProperty_ScaleMode, "Constant" );
            context.SetFloatProperty( widget, GUI::EWidgetProperty_ScaleFactor, scaler->GetFloat( "m_ScaleFactor", 1.0f ) );
        }
        const Float32 referenceUnits = scaler->GetFloat( "m_ReferencePixelsPerUnit", 100.0f );
        if ( referenceUnits != 100.0f )
        {
            context.Approximate( node, "the canvas has " + CUnityUiNumbers::FormatFloat( referenceUnits ) + " reference pixels per unit: the layout takes the pixels per unit of every sprite as 100" );
            context.AddFact( widget, "referencePixelsPerUnit", CUnityUiNumbers::FormatFloat( referenceUnits ) );
        }
    }

    // what the scene keeps about the canvas: how it is shown
    CORE::CDataNode& extras = m_project.GetScene().m_nodes[ node ].extras;
    CORE::CDataNode* record = extras.FindOrAddChild( "uiCanvas", GUCEF_DATATYPE_OBJECT );
    record->SetAttribute( "renderMode", GetRenderModeName( renderMode ) );
    if ( GUCEF_NULL != canvas )
    {
        record->SetAttribute( "sortingOrder", canvas->GetInt( "m_SortingOrder", 0 ) );
        record->SetAttribute( "planeDistance", canvas->GetFloat( "m_PlaneDistance", 100.0f ) );
        record->SetAttribute( "pixelPerfect", canvas->GetBool( "m_PixelPerfect", false ) );
    }
    if ( 2 == renderMode )
    {
        // a canvas in the world has the size of its rectangle in pixels; where it stands is the transform of the node
        bool rounded = false;
        CORE::CString pixels = "0," + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( info.rect.sizeDelta[ 0 ], &rounded ) ) +
                               " 0," + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( info.rect.sizeDelta[ 1 ], &rounded ) );
        widget.SetAttribute( "size", pixels );
        record->SetAttribute( "worldScaleX", info.rect.scale[ 0 ] );
        context.Approximate( node, "the canvas is in the world space: the layout is the flat surface of the canvas, where it stands is the transform of the node (extras uiCanvas)" );
    }
    else
    if ( 1 == renderMode )
    {
        context.Info( node, "the canvas is drawn by a camera at a distance (Screen Space - Camera): the layout is drawn over the screen as an overlay canvas is" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityCanvasConverter::BuildChildren( CORE::CDataNode& widget, UInt32 node )
{GUCEF_TRACE;

    const CUnityUiNodeInfo& info = m_context->GetTree().Get( node );
    for ( size_t c=0; c<info.children.size(); ++c )
        BuildNode( widget, info.children[ c ], GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CUnityCanvasConverter::ApplyRenderTransform( UInt32 node, CORE::CDataNode& widget )
{GUCEF_TRACE;

    CUnityUiBuildContext& context = *m_context;
    const CUnityUiNodeInfo& info = context.GetTree().Get( node );
    if ( !info.hasRect || !info.rect.HasRenderTransform() )
        return;

    Float32 angle = 0.0f;
    const bool planar = info.rect.GetPlanarRotation( angle );
    const CORE::CString value = "0,0," + CUnityUiNumbers::FormatFloat( info.rect.scale[ 0 ] ) + "," + CUnityUiNumbers::FormatFloat( info.rect.scale[ 1 ] ) +
                                ",0," + CUnityUiNumbers::FormatFloat( -angle );
    context.SetProperty( widget, GUI::EWidgetProperty_RenderTransform, value );
    context.SetProperty( widget, GUI::EWidgetProperty_RenderPivot, CUnityUiNumbers::FormatFloat( info.rect.pivot[ 0 ] ) + "," + CUnityUiNumbers::FormatFloat( 1.0f - info.rect.pivot[ 1 ] ) );
    if ( !planar )
    {
        context.Approximate( node, "the rotation turns about an axis in the plane of the screen too: the layout's render transform turns about the axis out of the screen only" );
        context.AddFact( widget, "rotation", CUnityUiNumbers::FormatFloat( info.rect.rotation[ 0 ] ) + "," + CUnityUiNumbers::FormatFloat( info.rect.rotation[ 1 ] ) + "," +
                                             CUnityUiNumbers::FormatFloat( info.rect.rotation[ 2 ] ) + "," + CUnityUiNumbers::FormatFloat( info.rect.rotation[ 3 ] ) );
    }
    if ( angle != 0.0f )
        context.Approximate( node, "the rectangle is turned by " + CUnityUiNumbers::FormatFloat( angle ) + " degrees: the layout keeps the angle, its drawing does not turn the widget" );
}

/*-------------------------------------------------------------------------*/

bool
CUnityCanvasConverter::BlocksRaycasts( UInt32 node ) const
{GUCEF_TRACE;

    const CUnityUiTree& tree = m_context->GetTree();
    for ( Int32 current = (Int32) node; current >= 0; current = tree.Get( (UInt32) current ).parent )
    {
        const CUnityUiComponent* group = tree.Get( (UInt32) current ).Find( UNITYUI_CANVASGROUP );
        if ( GUCEF_NULL == group )
            continue;
        if ( !group->GetBool( "m_BlocksRaycasts", true ) )
            return false;
        if ( group->GetBool( "m_IgnoreParentGroups", false ) )
            return true;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityCanvasConverter::ApplyCommon( UInt32 node, CORE::CDataNode& widget, bool isRoot )
{GUCEF_TRACE;

    CUnityUiBuildContext& context = *m_context;
    const CUnityUiNodeInfo& info = context.GetTree().Get( node );

    if ( !info.isActive )
        context.SetBoolProperty( widget, GUI::EWidgetProperty_Visible, false );

    // a CanvasGroup that does not block raycasts lets the pointer through for the widget and everything below it, up to a group that ignores the groups above it;
    // the hit test of gucefGUI skips one widget by its own InputTransparent, so every widget below such a group is marked
    if ( !BlocksRaycasts( node ) )
        context.SetBoolProperty( widget, GUI::EWidgetProperty_InputTransparent, true );

    // a CanvasGroup: the opacity and the interaction of what is below it
    const CUnityUiComponent* group = info.Find( UNITYUI_CANVASGROUP );
    if ( GUCEF_NULL != group )
    {
        const Float32 alpha = group->GetFloat( "m_Alpha", 1.0f );
        if ( alpha != 1.0f )
            context.SetFloatProperty( widget, GUI::EWidgetProperty_Opacity, alpha );
        if ( !group->GetBool( "m_Interactable", true ) )
            context.SetBoolProperty( widget, GUI::EWidgetProperty_Enabled, false );
        if ( group->GetBool( "m_IgnoreParentGroups", false ) )
        {
            context.Approximate( node, "the CanvasGroup ignores the groups above it: the opacity and interaction of the layout follow the widgets above" );
            context.AddFact( widget, "ignoreParentGroups", "true" );
        }
    }

    // masks cut what is below at the rectangle
    const CUnityUiComponent* mask = FindEnabled( info, UNITYUI_MASK );
    if ( GUCEF_NULL != mask || GUCEF_NULL != FindEnabled( info, UNITYUI_RECTMASK2D ) )
    {
        context.SetBoolProperty( widget, GUI::EWidgetProperty_Clip, true );
        if ( GUCEF_NULL != mask )
        {
            CUnityUiSprite sprite;
            const CUnityUiComponent* maskGraphic = info.FindGraphic();
            if ( GUCEF_NULL != maskGraphic && !IsText( maskGraphic ) &&
                 ( UNITYUI_LOOK_BOX != CUnityUiImageMapper::GetLook( context, node, *maskGraphic, sprite ) || sprite.isBuiltin ) )
            {
                context.Approximate( node, "the Mask cuts at the shape of its picture: the layout cuts at the rectangle" );
                context.AddFact( widget, "maskShape", sprite.name );
            }
        }
    }

    // an outline or a shadow of an image: the layout has them for text only
    if ( ( info.Has( UNITYUI_OUTLINE ) || info.Has( UNITYUI_SHADOW ) ) && !IsText( info.FindGraphic() ) )
    {
        context.Approximate( node, "the Outline or Shadow of a graphic that is no text: the layout has an outline and a shadow for text only" );
        context.AddFact( widget, "effect", "outlineOrShadow" );
    }
    if ( info.Has( UNITYUI_ASPECTRATIOFITTER ) )
    {
        context.Approximate( node, "the AspectRatioFitter keeps the aspect ratio of the rectangle at run time: the layout's boxes do not keep it" );
        context.AddFact( widget, "aspectRatioFitter", "true" );
    }
    if ( info.Has( UNITYUI_CANVAS ) && !isRoot )
    {
        context.Info( node, "a canvas inside a canvas: its widgets are drawn as those of the canvas above" );
        const CUnityUiComponent* nested = info.Find( UNITYUI_CANVAS );
        if ( nested->GetBool( "m_OverrideSorting", false ) )
        {
            context.Approximate( node, "the nested canvas sorts itself: the layout draws in the order of the nodes" );
            context.AddFact( widget, "sortingOrder", CORE::Int32ToString( nested->GetInt( "m_SortingOrder", 0 ) ) );
        }
        if ( info.Has( UNITYUI_CANVASSCALER ) )
            context.Approximate( node, "the CanvasScaler of a nested canvas is not used: only the one of the root canvas scales" );
    }

    // everything the layout has no widget or property for: scripts of the game and the components of other systems
    UInt32 unknown = 0;
    for ( size_t c=0; c<info.components.size(); ++c )
    {
        const CUnityUiComponent& component = info.components[ c ];
        if ( IsSilentKind( component.kind ) || UNITYUI_UNKNOWN != component.kind )
            continue;
        const CORE::CString name = component.scriptName.IsNULLOrEmpty() ? component.typeName : component.scriptName;
        context.AddFact( widget, "component" + CORE::UInt32ToString( ++unknown ), name );
        context.Info( node, "the component " + name + " has no counterpart in the layout: it is kept as a fact of the widget" );
    }

    if ( !isRoot )
        ApplyRenderTransform( node, widget );
}

/*-------------------------------------------------------------------------*/

void
CUnityCanvasConverter::BuildGroupChildren( CORE::CDataNode& box, UInt32 node, const CUnityUiComponent& group, const GUCEF::vector< UInt32 >& placed )
{GUCEF_TRACE;

    CUnityUiBuildContext& context = *m_context;
    GUCEF::vector< UInt32 > order = placed;
    if ( CUnityUiLayoutMapper::IsReversed( group ) )
    {
        for ( size_t a=0, b=order.size(); a+1<b; ++a, --b )
        {
            const UInt32 swap = order[ a ];
            order[ a ] = order[ b - 1 ];
            order[ b - 1 ] = swap;
        }
    }

    // the children sit at the start of a box; a group that centres or ends them gets room before and after them from empty children that take the room left
    const Int32 mainAlignment = CUnityUiLayoutMapper::GetMainAlignment( group );
    const bool spacers = UNITYUI_GRIDLAYOUTGROUP != group.kind && 0 != mainAlignment && !CUnityUiLayoutMapper::HasFillingChild( context, node, group, placed );
    CUnityUiSlot spacerSlot;
    spacerSlot.fill = 1.0f;
    if ( spacers )
    {
        CORE::CDataNode* before = AddWidget( box, "Panel", "SpacerBefore" );
        CUnityUiLayoutMapper::ApplySlot( context, *before, spacerSlot );
    }
    for ( size_t c=0; c<order.size(); ++c )
    {
        CUnityUiSlot slot;
        CUnityUiLayoutMapper::GetSlot( context, node, group, order[ c ], slot );
        BuildNode( box, order[ c ], &slot );
    }
    if ( spacers && 1 == mainAlignment )
    {
        CORE::CDataNode* after = AddWidget( box, "Panel", "SpacerAfter" );
        CUnityUiLayoutMapper::ApplySlot( context, *after, spacerSlot );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode*
CUnityCanvasConverter::BuildNode( CORE::CDataNode& parent, UInt32 node, const CUnityUiSlot* slot )
{GUCEF_TRACE;

    CUnityUiBuildContext& context = *m_context;
    if ( context.IsConsumed( node ) )
        return GUCEF_NULL;
    const CUnityUiNodeInfo& info = context.GetTree().Get( node );

    const CUnityUiComponent* graphic = info.FindGraphic();
    const bool isText = IsText( graphic );
    const CUnityUiComponent* picture = GUCEF_NULL != graphic && !isText ? graphic : GUCEF_NULL;
    const CUnityUiComponent* scrollRect = FindEnabled( info, UNITYUI_SCROLLRECT );
    const CUnityUiComponent* group = FindGroup( info );
    const CUnityUiComponent* mask = FindEnabled( info, UNITYUI_MASK );
    const char* controlType = CUnityUiControlMapper::GetWidgetType( context, node );
    const bool isViewport = m_isViewport[ node ];
    const CUnityUiComponent* owner = isViewport && m_viewportOwner[ node ] >= 0 ? context.GetTree().Get( (UInt32) m_viewportOwner[ node ] ).Find( UNITYUI_SCROLLRECT ) : GUCEF_NULL;
    const bool hasHeightFit = CUnityUiLayoutMapper::HasHeightFit( info );
    const bool hasWidthFit = CUnityUiLayoutMapper::HasWidthFit( info );

    // what kind of widget the node is
    CORE::CString type = "Panel";
    bool scrollsHere = false;
    bool hasChildren = false;
    for ( size_t c=0; c<info.children.size(); ++c )
        if ( !context.IsConsumed( info.children[ c ] ) )
            hasChildren = true;
    EUnityUiImageLook look = UNITYUI_LOOK_NONE;
    CUnityUiSprite sprite;
    if ( GUCEF_NULL != controlType )
    {
        type = controlType;
    }
    else
    if ( GUCEF_NULL != scrollRect || isViewport )
    {
        if ( isViewport )
        {
            type = "ScrollPanel";
        }
        else
        {
            const UInt32 viewport = CUnityUiControlMapper::GetViewport( context, node, *scrollRect );
            if ( viewport == node )
            {
                type = "ScrollPanel";
                scrollsHere = true;
            }
            else
            {
                m_isViewport[ viewport ] = true;
                m_viewportOwner[ viewport ] = (Int32) node;
                CUnityUiControlMapper::ConsumeScrollbars( context, node, *scrollRect );
            }
        }
    }
    else
    if ( GUCEF_NULL != group )
        type = CUnityUiLayoutMapper::GetBoxTypeName( group->kind );
    else
    if ( isText )
        type = "Label";
    else
    if ( GUCEF_NULL != picture )
    {
        look = CUnityUiImageMapper::GetLook( context, node, *picture, sprite );
        if ( UNITYUI_LOOK_PICTURE == look && !hasChildren )
            type = "ImageFrame";
    }

    // a group with padding that is not the same on every side, or with children that keep their own rectangle, is a box in a box
    GUCEF::vector< UInt32 > placed;
    GUCEF::vector< UInt32 > ignored;
    Int32 uniformPadding = 0;
    bool needOuter = false;
    bool isGroup = GUCEF_NULL != group && GUCEF_NULL == controlType && GUCEF_NULL == scrollRect && !isViewport;
    CORE::CString createType = type;
    if ( isGroup )
    {
        CUnityUiLayoutMapper::GetChildren( context, node, placed, ignored );
        needOuter = !CUnityUiLayoutMapper::IsUniformPadding( *group, uniformPadding ) || !ignored.empty();
        if ( needOuter )
            createType = ignored.empty() ? "VBox" : "Overlay";
    }

    CORE::CDataNode* widget = AddWidget( parent, createType, info.name );
    CORE::CDataNode* host = widget;

    // the size and place: the slot of a box gives the size, else the rectangle
    CORE::CString position;
    CORE::CString size;
    CUnityRectTransform rect = info.rect;
    bool rounded = false;
    if ( GUCEF_NULL != slot )
        size = slot->size;
    else
    if ( info.hasRect )
    {
        position = info.rect.GetPositionText( rounded );
        size = info.rect.GetSizeText( rounded );
    }

    ApplyCommon( node, *widget, false );

    // only a Graphic is hit by a pointer ray (when its Raycast Target is on): a node without one, such as a container panel that
    // lies over its siblings, lets the pointer through to what is below it. Controls and scrolling areas have their own hit rules.
    if ( GUCEF_NULL != graphic ? !graphic->GetBool( "m_RaycastTarget", true ) : ( GUCEF_NULL == controlType && GUCEF_NULL == scrollRect && !isViewport ) )
        context.SetBoolProperty( *widget, GUI::EWidgetProperty_InputTransparent, true );

    if ( GUCEF_NULL != controlType )
    {
        CUnityUiControlMapper::Apply( context, node, controlType, *widget );
    }
    else
    if ( isText )
    {
        CUnityUiTextMapper::ApplyLabel( context, node, *graphic, *widget, rect );
        CUnityUiTextMapper::ApplyEffects( context, node, *widget );
        if ( GUCEF_NULL != slot )
        {
            bool ignoredRounding = false;
            if ( rect.GetSizeText( ignoredRounding ) != info.rect.GetSizeText( ignoredRounding ) )
                context.Approximate( node, "the margins of the text have no room in the slot of a layout group: they are not applied" );
        }
        else
        if ( info.hasRect )
        {
            position = rect.GetPositionText( rounded );
            size = rect.GetSizeText( rounded );
        }
        if ( hasWidthFit && hasHeightFit && GUCEF_NULL == slot )
            size = CORE::CString::Empty;
        else
        if ( hasWidthFit || hasHeightFit )
        {
            context.Approximate( node, "the ContentSizeFitter makes one side of the text follow its content: the layout's label has the size of the rectangle on that side" );
            context.AddFact( *widget, "contentSizeFitter", CORE::CString( hasWidthFit ? "horizontal" : "vertical" ) );
        }
    }
    else
    if ( isGroup )
    {
        CORE::CDataNode* box = widget;
        if ( needOuter )
        {
            box = AddWidget( *widget, CUnityUiLayoutMapper::GetBoxTypeName( group->kind ), "Layout" );
            if ( !CUnityUiLayoutMapper::IsUniformPadding( *group, uniformPadding ) )
            {
                Int32 sides[ 4 ];
                CUnityUiLayoutMapper::GetPadding( *group, sides );
                context.SetProperty( *box, GUI::EWidgetProperty_SlotPadding, CORE::Int32ToString( sides[ 0 ] ) + "," + CORE::Int32ToString( sides[ 1 ] ) + "," +
                                                                              CORE::Int32ToString( sides[ 2 ] ) + "," + CORE::Int32ToString( sides[ 3 ] ) );
            }
            context.SetProperty( *box, GUI::EWidgetProperty_SlotHAlign, "Fill" );
            if ( ignored.empty() )
            {
                // the outer box is a column with one child: it takes all the room, or what the content needs
                if ( hasHeightFit )
                    context.SetBoolProperty( *widget, GUI::EWidgetProperty_AutoHeight, true );
                else
                    context.SetFloatProperty( *box, GUI::EWidgetProperty_SlotFill, 1.0f );
            }
            else
            {
                context.SetProperty( *box, GUI::EWidgetProperty_SlotVAlign, "Fill" );
                if ( hasHeightFit )
                    context.Approximate( node, "the group has children that ignore its layout and a ContentSizeFitter: the layout's overlay has no height that follows its content" );
            }
        }
        CUnityUiLayoutMapper::ApplyGroup( context, node, *group, *box, CUnityUiLayoutMapper::IsUniformPadding( *group, uniformPadding ), placed, info.rect );
        if ( hasHeightFit )
            context.SetBoolProperty( *box, GUI::EWidgetProperty_AutoHeight, true );
        if ( hasWidthFit )
        {
            context.Approximate( node, "the ContentSizeFitter makes the width of the group follow its content: a box of the layout has a width from its size only" );
            context.AddFact( *widget, "contentSizeFitterHorizontal", "true" );
        }
        host = box;
        if ( GUCEF_NULL != picture )
            CUnityUiImageMapper::ApplyBox( context, node, *picture, *widget, GUI::EWidgetProperty_BackgroundImage );
    }
    else
    {
        if ( GUCEF_NULL != scrollRect && !scrollsHere )
        {
            // the panel around the viewport of a scroll view: its own look only
            if ( GUCEF_NULL != picture )
                CUnityUiImageMapper::ApplyBox( context, node, *picture, *widget, GUI::EWidgetProperty_BackgroundImage );
        }
        else
        if ( type == "ScrollPanel" )
        {
            if ( scrollsHere )
                CUnityUiControlMapper::ApplyScrollRect( context, node, *scrollRect, *widget );
            else
            if ( GUCEF_NULL != owner )
                CUnityUiControlMapper::ApplyScrollRect( context, (UInt32) m_viewportOwner[ node ], *owner, *widget );
            if ( GUCEF_NULL != picture )
                CUnityUiImageMapper::ApplyBox( context, node, *picture, *widget, GUI::EWidgetProperty_BackgroundImage );
        }
        else
        if ( type == "ImageFrame" )
        {
            CUnityUiImageMapper::ApplyPicture( context, node, *picture, *widget );
        }
        else
        if ( GUCEF_NULL != picture )
        {
            const bool hideMaskPicture = GUCEF_NULL != mask && !mask->GetBool( "m_ShowMaskGraphic", true );
            const Int32 imageType = picture->GetInt( "m_Type", 0 );
            const bool framed = UNITYUI_LOOK_PICTURE == look && ( 2 == imageType || 3 == imageType || picture->GetBool( "m_PreserveAspect", false ) );
            if ( hideMaskPicture )
            {
                context.Info( node, "the Mask does not show its picture: it only cuts" );
            }
            else
            if ( framed )
            {
                // a picture that is drawn over the whole rectangle, with children above it: the picture is a widget of its own below them
                CORE::CDataNode* frame = AddWidget( *widget, "ImageFrame", "Image" );
                SetPlace( *frame, FullPosition, FullSize );
                CUnityUiImageMapper::ApplyPicture( context, node, *picture, *frame );
            }
            else
            {
                CUnityUiImageMapper::ApplyBox( context, node, *picture, *widget, GUI::EWidgetProperty_BackgroundImage );
            }
        }
        if ( ( hasHeightFit || hasWidthFit ) && GUCEF_NULL == group )
        {
            context.Approximate( node, "the ContentSizeFitter makes the rectangle follow its content: the layout's widget has the size of the rectangle" );
            context.AddFact( *widget, "contentSizeFitter", "true" );
        }
    }

    SetPlace( *widget, position, size );
    if ( rounded )
        context.NoteRounded();
    if ( GUCEF_NULL != slot )
        CUnityUiLayoutMapper::ApplySlot( context, *widget, *slot );

    if ( isGroup )
    {
        BuildGroupChildren( *host, node, *group, placed );
        for ( size_t i=0; i<ignored.size(); ++i )
            BuildNode( *widget, ignored[ i ], GUCEF_NULL );
    }
    else
    {
        BuildChildren( *host, node );
    }
    return widget;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

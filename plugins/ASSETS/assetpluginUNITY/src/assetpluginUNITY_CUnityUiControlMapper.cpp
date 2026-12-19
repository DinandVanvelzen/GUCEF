/*
 *  assetpluginUNITY: the controls of the UI as widgets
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
#include <string.h>
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H
#include "assetpluginUNITY_CUnityUiScriptTable.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#include "assetpluginUNITY_CUnityUiNumbers.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H
#include "assetpluginUNITY_CUnityUiSprite.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUISPRITE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIEVENTS_H
#include "assetpluginUNITY_CUnityUiEvents.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIEVENTS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIEVENTS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUIIMAGEMAPPER_H
#include "assetpluginUNITY_CUnityUiImageMapper.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUIIMAGEMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUIIMAGEMAPPER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUITEXTMAPPER_H
#include "assetpluginUNITY_CUnityUiTextMapper.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUITEXTMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUITEXTMAPPER_H ? */

#include "assetpluginUNITY_CUnityUiControlMapper.h"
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

const UInt32 SelectableKindCount = 7;

/** The Selectable component of the node: the control that is on it */
const CUnityUiComponent*
FindSelectable( const CUnityUiNodeInfo& info )
{
    static const EUnityUiKind kinds[ SelectableKindCount ] =
    {
        UNITYUI_BUTTON, UNITYUI_TOGGLE, UNITYUI_SLIDER, UNITYUI_SCROLLBAR, UNITYUI_INPUTFIELD, UNITYUI_TMPINPUTFIELD, UNITYUI_DROPDOWN
    };
    for ( UInt32 k=0; k<SelectableKindCount; ++k )
    {
        const CUnityUiComponent* component = info.Find( kinds[ k ] );
        if ( GUCEF_NULL != component && component->IsEnabled() )
            return component;
    }
    const CUnityUiComponent* dropdown = info.Find( UNITYUI_TMPDROPDOWN );
    return GUCEF_NULL != dropdown && dropdown->IsEnabled() ? dropdown : GUCEF_NULL;
}

bool
IsTextKind( const CUnityUiComponent* graphic )
{
    return GUCEF_NULL != graphic && ( UNITYUI_TEXT == graphic->kind || UNITYUI_TMPTEXT == graphic->kind );
}

/** The node a reference to a RectTransform of a component of 'from' leads to, -1 for none */
Int32
ResolvePart( CUnityUiBuildContext& context, UInt32 from, const CUnityUiComponent& component, const char* member )
{
    const CUnityReference reference = component.GetReference( member );
    if ( reference.IsNull() )
        return -1;
    return context.GetTree().ResolveRectTransform( from, reference );
}

/** The node of the component a reference of a component of 'from' leads to, -1 for none */
Int32
ResolveComponentNode( CUnityUiBuildContext& context, UInt32 from, const CUnityUiComponent& component, const char* member, const CUnityUiComponent*& target )
{
    target = GUCEF_NULL;
    const CUnityReference reference = component.GetReference( member );
    Int32 node = -1;
    if ( reference.IsNull() || !context.GetTree().ResolveComponent( from, reference, target, node ) )
        return -1;
    return node;
}

/** The child of 'ancestor' whose subtree holds 'node'; -1 when 'node' is not below 'ancestor' */
Int32
GetChildHolding( CUnityUiBuildContext& context, UInt32 ancestor, UInt32 node )
{
    Int32 at = (Int32) node;
    while ( at >= 0 )
    {
        const Int32 parent = context.GetTree().Get( (UInt32) at ).parent;
        if ( parent == (Int32) ancestor )
            return at;
        at = parent;
    }
    return -1;
}

/** Consumes the child of 'ancestor' that holds the part, the part itself when it is that child */
void
ConsumePart( CUnityUiBuildContext& context, UInt32 ancestor, Int32 part )
{
    if ( part < 0 || part == (Int32) ancestor )
        return;
    const Int32 child = GetChildHolding( context, ancestor, (UInt32) part );
    if ( child >= 0 )
        context.ConsumeSubtree( (UInt32) child );
}

/** The bindings of one event member of a component, with the notes reported */
void
CollectBindings( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& component, const char* member, const char* eventName, CORE::CString::StringVector& bindings )
{
    CORE::CString::StringVector notes;
    CUnityUiEvents::GetBindings( component, member, eventName, bindings, notes );
    for ( size_t n=0; n<notes.size(); ++n )
        context.Approximate( node, notes[ n ] );
}

/** The alias of the picture of a sprite reference, empty for none, a built-in sprite or one that is not in the package */
CORE::CString
GetSpriteAlias( CUnityUiBuildContext& context, UInt32 node, const CUnityReference& reference )
{
    if ( reference.IsNull() )
        return CORE::CString::Empty;
    CUnityUiSprite sprite;
    if ( !CUnityUiSprite::Resolve( context.GetProject(), reference, sprite ) )
        return CORE::CString::Empty;
    if ( !sprite.isResolved )
    {
        context.Warn( node, "the picture " + reference.guid + " is not in the package" );
        return CORE::CString::Empty;
    }
    return CUnityUiImageMapper::GetImageAlias( context, sprite );
}

/** The colours of the colour block of a Selectable: normal, highlighted, pressed, disabled; false when there is none */
bool
GetColourBlock( const CUnityUiComponent& selectable, Float32 colours[ 4 ][ 4 ] )
{
    const CORE::CDataNode* block = selectable.FindMember( "m_Colors" );
    if ( GUCEF_NULL == block )
        return false;
    static const char* const names[ 4 ] = { "m_NormalColor", "m_HighlightedColor", "m_PressedColor", "m_DisabledColor" };
    for ( UInt32 c=0; c<4; ++c )
    {
        colours[ c ][ 0 ] = colours[ c ][ 1 ] = colours[ c ][ 2 ] = colours[ c ][ 3 ] = 1.0f;
        CUnityYamlReader::GetComponents( block->FindChild( names[ c ] ), "rgba", colours[ c ] );
    }
    return true;
}

bool
SameColour( const Float32 a[ 4 ], const Float32 b[ 4 ] )
{
    for ( UInt32 c=0; c<4; ++c )
        if ( fabsf( a[ c ] - b[ c ] ) > 0.002f )
            return false;
    return true;
}

/** Takes the colour or the picture of a part of a control (the handle or the background of a slider) as a colour and a picture property of the widget */
void
ApplyPartLook( CUnityUiBuildContext& context, UInt32 part, CORE::CDataNode& widget, GUI::EWidgetProperty colourProperty, GUI::EWidgetProperty imageProperty, const char* partName )
{
    const CUnityUiComponent* graphic = context.GetTree().Get( part ).FindGraphic();
    if ( GUCEF_NULL == graphic || IsTextKind( graphic ) )
        return;
    CUnityUiSprite sprite;
    const EUnityUiImageLook look = CUnityUiImageMapper::GetLook( context, part, *graphic, sprite );
    if ( UNITYUI_LOOK_BOX == look || UNITYUI_LOOK_NONE == look )
    {
        context.SetProperty( widget, colourProperty, CUnityUiImageMapper::GetColourText( *graphic ) );
        if ( sprite.isBuiltin && UNITYUI_SHAPE_ROUNDEDBOX == sprite.builtin.shape )
            context.AddFact( widget, CORE::CString( partName ) + "CornerRadius", CORE::Int32ToString( sprite.builtin.cornerRadius ) );
        return;
    }
    context.SetProperty( widget, imageProperty, CUnityUiImageMapper::GetImageAlias( context, sprite ) );
    if ( UNITYUI_LOOK_NINESLICE == look )
    {
        context.Approximate( part, CORE::CString( "the " ) + partName + " picture is a nine part picture: the widget draws it stretched" );
        context.AddFact( widget, CORE::CString( partName ) + "Border", CORE::CString::Empty + CUnityUiNumbers::FormatFloat( sprite.border[ 0 ] ) + "," + CUnityUiNumbers::FormatFloat( sprite.border[ 3 ] ) + "," +
                                                                    CUnityUiNumbers::FormatFloat( sprite.border[ 2 ] ) + "," + CUnityUiNumbers::FormatFloat( sprite.border[ 1 ] ) );
    }
    if ( !CUnityUiImageMapper::IsWhite( *graphic ) )
    {
        context.Approximate( part, CORE::CString( "the colour of the " ) + partName + " tints its picture: the widget has no tint for it" );
        context.AddFact( widget, CORE::CString( partName ) + "Tint", CUnityUiImageMapper::GetColourText( *graphic ) );
    }
}

/** Whether a rectangle has no margin to its parent: it fills it */
bool
FillsParent( const CUnityRectTransform& rect )
{
    if ( rect.anchorMin[ 0 ] != 0.0f || rect.anchorMin[ 1 ] != 0.0f || rect.anchorMax[ 0 ] != 1.0f || rect.anchorMax[ 1 ] != 1.0f )
        return false;
    Float32 offsetMin[ 2 ], offsetMax[ 2 ];
    rect.GetOffsets( offsetMin, offsetMax );
    return fabsf( offsetMin[ 0 ] ) < 0.01f && fabsf( offsetMin[ 1 ] ) < 0.01f && fabsf( offsetMax[ 0 ] ) < 0.01f && fabsf( offsetMax[ 1 ] ) < 0.01f;
}

/** The first child of the node that is a text and has nothing else of its own (no children, not consumed), -1 when there is none */
Int32
FindTextChild( CUnityUiBuildContext& context, UInt32 node )
{
    const CUnityUiNodeInfo& info = context.GetTree().Get( node );
    for ( size_t c=0; c<info.children.size(); ++c )
    {
        const UInt32 child = info.children[ c ];
        if ( context.IsConsumed( child ) )
            continue;
        if ( IsTextKind( context.GetTree().Get( child ).FindGraphic() ) )
            return (Int32) child;
    }
    return -1;
}

bool
IsPassword( const CUnityUiComponent& field )
{
    const Int32 content = field.GetInt( "m_ContentType", 0 );
    return 7 == content || ( 9 == content && 2 == field.GetInt( "m_InputType", 0 ) );
}

bool
IsMultiline( const CUnityUiComponent& field )
{
    return 0 != field.GetInt( "m_LineType", 0 );
}

/** The thumb of a slider or scrollbar: the node of the handle, its size along the track in pixels */
void
ApplyHandle( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& control, CORE::CDataNode& widget, bool vertical, bool setSize )
{
    const Int32 handle = ResolvePart( context, node, control, "m_HandleRect" );
    if ( handle < 0 )
        return;
    ConsumePart( context, node, handle );
    const CUnityUiNodeInfo& info = context.GetTree().Get( (UInt32) handle );
    if ( setSize && info.hasRect )
    {
        bool rounded = false;
        const Int32 length = CUnityUiNumbers::RoundPixels( info.rect.sizeDelta[ vertical ? 1 : 0 ], &rounded );
        if ( length > 0 )
            context.SetIntProperty( widget, GUI::EWidgetProperty_ThumbSize, length );
        if ( rounded )
            context.NoteRounded();
    }
    ApplyPartLook( context, (UInt32) handle, widget, GUI::EWidgetProperty_ThumbColour, GUI::EWidgetProperty_ThumbImage, "handle" );
}

/** Whether a node name is the name, or the name made unique by the importer (the name, a space and a number) */
bool
IsNamed( const CORE::CString& nodeName, const char* wanted )
{
    const char* text = nodeName.C_String();
    const size_t length = strlen( wanted );
    if ( 0 != strncmp( text, wanted, length ) )
        return false;
    if ( '\0' == text[ length ] )
        return true;
    if ( ' ' != text[ length ] || '\0' == text[ length + 1 ] )
        return false;
    for ( const char* digit = text + length + 1; '\0' != *digit; ++digit )
        if ( *digit < '0' || *digit > '9' )
            return false;
    return true;
}

/** The background of a slider or scrollbar: its own image, or the child named Background */
void
ApplyTrack( CUnityUiBuildContext& context, UInt32 node, CORE::CDataNode& widget )
{
    const CUnityUiNodeInfo& info = context.GetTree().Get( node );
    const CUnityUiComponent* own = info.FindGraphic();
    if ( GUCEF_NULL != own && !IsTextKind( own ) )
    {
        ApplyPartLook( context, node, widget, GUI::EWidgetProperty_TrackColour, GUI::EWidgetProperty_TrackImage, "track" );
        return;
    }
    for ( size_t c=0; c<info.children.size(); ++c )
    {
        const UInt32 child = info.children[ c ];
        const CUnityUiNodeInfo& childInfo = context.GetTree().Get( child );
        if ( IsNamed( childInfo.name, "Background" ) && GUCEF_NULL != childInfo.FindGraphic() )
        {
            ApplyPartLook( context, child, widget, GUI::EWidgetProperty_TrackColour, GUI::EWidgetProperty_TrackImage, "track" );
            context.ConsumeSubtree( child );
            return;
        }
    }
}

/** The direction of a Slider or Scrollbar (0 left to right, 1 right to left, 2 bottom to top, 3 top to bottom) as the orientation */
bool
IsVertical( const CUnityUiComponent& control )
{
    return control.GetInt( "m_Direction", 0 ) >= 2;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char*
CUnityUiControlMapper::GetWidgetType( CUnityUiBuildContext& context, UInt32 node )
{GUCEF_TRACE;

    const CUnityUiNodeInfo& info = context.GetTree().Get( node );
    const CUnityUiComponent* selectable = FindSelectable( info );
    if ( GUCEF_NULL == selectable )
        return GUCEF_NULL;
    switch ( selectable->kind )
    {
        case UNITYUI_BUTTON: return "Button";
        case UNITYUI_TOGGLE: return "Checkbox";
        case UNITYUI_SLIDER: return "Slider";
        case UNITYUI_SCROLLBAR: return "Scrollbar";
        case UNITYUI_DROPDOWN:
        case UNITYUI_TMPDROPDOWN: return "Combobox";
        case UNITYUI_INPUTFIELD:
        case UNITYUI_TMPINPUTFIELD:
        {
            if ( IsPassword( *selectable ) )
                return "SecretInput";
            return IsMultiline( *selectable ) ? "Textbox" : "Editbox";
        }
        default: return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityUiControlMapper::ApplySelectable( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& selectable, CORE::CDataNode& widget )
{GUCEF_TRACE;

    if ( !selectable.GetBool( "m_Interactable", true ) )
        context.SetBoolProperty( widget, GUI::EWidgetProperty_Enabled, false );

    const CORE::CDataNode* navigation = selectable.FindMember( "m_Navigation" );
    if ( GUCEF_NULL != navigation )
    {
        const Int32 mode = CUnityYamlReader::GetInt32( *navigation, "m_Mode", 3 );
        if ( 0 == mode )
            context.SetBoolProperty( widget, GUI::EWidgetProperty_Focusable, false );
        else
        if ( 4 == mode )
        {
            context.Approximate( node, "the control has explicit navigation targets: the layout moves the focus by its own rules" );
            context.AddFact( widget, "navigation", "explicit" );
        }
    }

    // the transition of the look: the colours of a colour tint, the sprites of a sprite swap (a button takes those), an animation
    const Int32 transition = selectable.GetInt( "m_Transition", 1 );
    if ( 1 == transition )
    {
        Float32 colours[ 4 ][ 4 ];
        if ( GetColourBlock( selectable, colours ) )
        {
            const Float32 white[ 4 ] = { 1.0f, 1.0f, 1.0f, 1.0f };
            if ( !SameColour( colours[ 0 ], white ) )
            {
                context.Approximate( node, "the normal colour of the colour tint multiplies the colour of the graphic of the control: the widget has no tint for its own look" );
                context.AddFact( widget, "normalColour", CUnityUiNumbers::FormatColour( colours[ 0 ][ 0 ], colours[ 0 ][ 1 ], colours[ 0 ][ 2 ], colours[ 0 ][ 3 ] ) );
            }
            if ( !SameColour( colours[ 1 ], colours[ 0 ] ) || !SameColour( colours[ 2 ], colours[ 0 ] ) || !SameColour( colours[ 3 ], colours[ 0 ] ) )
            {
                context.Approximate( node, "the highlighted, pressed and disabled colours of the colour tint have no property: the widget keeps its look while the pointer is on it, pressed and disabled" );
                context.AddFact( widget, "highlightedColour", CUnityUiNumbers::FormatColour( colours[ 1 ][ 0 ], colours[ 1 ][ 1 ], colours[ 1 ][ 2 ], colours[ 1 ][ 3 ] ) );
                context.AddFact( widget, "pressedColour", CUnityUiNumbers::FormatColour( colours[ 2 ][ 0 ], colours[ 2 ][ 1 ], colours[ 2 ][ 2 ], colours[ 2 ][ 3 ] ) );
                context.AddFact( widget, "disabledColour", CUnityUiNumbers::FormatColour( colours[ 3 ][ 0 ], colours[ 3 ][ 1 ], colours[ 3 ][ 2 ], colours[ 3 ][ 3 ] ) );
            }
        }
    }
    else
    if ( 2 == transition )
    {
        const CORE::CDataNode* states = selectable.FindMember( "m_SpriteState" );
        if ( GUCEF_NULL != states )
        {
            const CUnityReference highlighted = CUnityReference::Get( *states, "m_HighlightedSprite" );
            const CUnityReference pressed = CUnityReference::Get( *states, "m_PressedSprite" );
            const CUnityReference disabled = CUnityReference::Get( *states, "m_DisabledSprite" );
            if ( UNITYUI_BUTTON == selectable.kind )
            {
                context.SetProperty( widget, GUI::EWidgetProperty_HoverImage, GetSpriteAlias( context, node, highlighted ) );
                context.SetProperty( widget, GUI::EWidgetProperty_PushedImage, GetSpriteAlias( context, node, pressed ) );
                context.SetProperty( widget, GUI::EWidgetProperty_DisabledImage, GetSpriteAlias( context, node, disabled ) );
            }
            else
            if ( !highlighted.IsNull() || !pressed.IsNull() || !disabled.IsNull() )
            {
                context.Approximate( node, "the sprite swap of the control has no pictures for its states in the widget" );
                context.AddFact( widget, "spriteSwap", "true" );
            }
        }
    }
    else
    if ( 3 == transition )
    {
        context.Approximate( node, "the control changes its look with an Animator: the transition is not converted" );
        context.AddFact( widget, "transition", "animation" );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityUiControlMapper::Apply( CUnityUiBuildContext& context, UInt32 node, const char* widgetType, CORE::CDataNode& widget )
{GUCEF_TRACE;

    const CUnityUiNodeInfo& info = context.GetTree().Get( node );
    const CUnityUiComponent* control = FindSelectable( info );
    if ( GUCEF_NULL == control )
        return;
    const CORE::CString type = widgetType;
    ApplySelectable( context, node, *control, widget );
    CORE::CString::StringVector bindings;
    const CUnityUiComponent* graphic = info.FindGraphic();

    if ( UNITYUI_BUTTON == control->kind )
    {
        if ( GUCEF_NULL != graphic && !IsTextKind( graphic ) )
            CUnityUiImageMapper::ApplyBox( context, node, *graphic, widget, GUI::EWidgetProperty_NormalImage );

        // the text of the button is the text child that fills it and is centred: the button draws its text itself
        const Int32 textChild = FindTextChild( context, node );
        if ( textChild >= 0 )
        {
            const CUnityUiNodeInfo& textInfo = context.GetTree().Get( (UInt32) textChild );
            const CUnityUiComponent* text = textInfo.FindGraphic();
            if ( textInfo.children.empty() && FillsParent( textInfo.rect ) && CUnityUiTextMapper::IsCentered( *text ) && textInfo.isActive )
            {
                context.SetProperty( widget, GUI::EWidgetProperty_Text, CUnityUiTextMapper::GetText( *text ) );
                CUnityUiTextMapper::ApplyStyle( context, (UInt32) textChild, *text, widget, UNITYUI_TEXTSTYLE_FULL );
                CUnityUiTextMapper::ApplyEffects( context, (UInt32) textChild, widget );
                context.Consume( (UInt32) textChild );
            }
        }
        CollectBindings( context, node, *control, "m_OnClick", "Clicked", bindings );
    }
    else
    if ( UNITYUI_TOGGLE == control->kind )
    {
        context.SetBoolProperty( widget, GUI::EWidgetProperty_Checked, control->GetBool( "m_IsOn", false ) );
        if ( !control->GetReference( "m_Group" ).IsNull() )
        {
            context.Approximate( node, "the toggle belongs to a ToggleGroup: the layout's check boxes do not switch each other off" );
            context.AddFact( widget, "toggleGroup", "true" );
        }

        // the box is the background, the mark its child; the label is the text next to them: the check box draws all three
        const CUnityUiComponent* markComponent = GUCEF_NULL;
        const CUnityUiComponent* backgroundComponent = GUCEF_NULL;
        const Int32 checkmark = ResolveComponentNode( context, node, *control, "graphic", markComponent );
        Int32 background = ResolveComponentNode( context, node, *control, "m_TargetGraphic", backgroundComponent );
        if ( background < 0 && GUCEF_NULL != graphic && !IsTextKind( graphic ) )
            background = (Int32) node;
        if ( checkmark >= 0 && checkmark != (Int32) node )
        {
            const CUnityUiComponent* markGraphic = context.GetTree().Get( (UInt32) checkmark ).FindGraphic();
            if ( GUCEF_NULL != markGraphic )
            {
                CUnityUiSprite sprite;
                if ( UNITYUI_LOOK_PICTURE == CUnityUiImageMapper::GetLook( context, (UInt32) checkmark, *markGraphic, sprite ) )
                    context.SetProperty( widget, GUI::EWidgetProperty_CheckedImage, CUnityUiImageMapper::GetImageAlias( context, sprite ) );
            }
            ConsumePart( context, node, checkmark );
        }
        if ( background >= 0 && background != (Int32) node )
        {
            const CUnityUiComponent* boxGraphic = context.GetTree().Get( (UInt32) background ).FindGraphic();
            if ( GUCEF_NULL != boxGraphic )
                CUnityUiImageMapper::ApplyBox( context, (UInt32) background, *boxGraphic, widget, GUI::EWidgetProperty_NormalImage );
            ConsumePart( context, node, background );
        }
        else
        if ( background == (Int32) node && GUCEF_NULL != graphic )
        {
            CUnityUiImageMapper::ApplyBox( context, node, *graphic, widget, GUI::EWidgetProperty_NormalImage );
        }
        const Int32 label = FindTextChild( context, node );
        if ( label >= 0 )
        {
            const CUnityUiComponent* text = context.GetTree().Get( (UInt32) label ).FindGraphic();
            context.SetProperty( widget, GUI::EWidgetProperty_Text, CUnityUiTextMapper::GetText( *text ) );
            CUnityUiTextMapper::ApplyStyle( context, (UInt32) label, *text, widget, UNITYUI_TEXTSTYLE_FULL );
            CUnityUiTextMapper::ApplyEffects( context, (UInt32) label, widget );
            context.Info( (UInt32) label, "the text of the toggle is the text of the check box: its place next to the box is the check box's" );
            context.Consume( (UInt32) label );
        }
        CollectBindings( context, node, *control, "m_OnValueChanged", "ValueChanged", bindings );
    }
    else
    if ( UNITYUI_SLIDER == control->kind || UNITYUI_SCROLLBAR == control->kind )
    {
        const bool vertical = IsVertical( *control );
        const Int32 direction = control->GetInt( "m_Direction", 0 );
        context.SetProperty( widget, GUI::EWidgetProperty_Orientation, vertical ? "Vertical" : "Horizontal" );
        if ( UNITYUI_SLIDER == control->kind )
        {
            context.SetFloatProperty( widget, GUI::EWidgetProperty_Min, control->GetFloat( "m_MinValue", 0.0f ) );
            context.SetFloatProperty( widget, GUI::EWidgetProperty_Max, control->GetFloat( "m_MaxValue", 1.0f ) );
            context.SetFloatProperty( widget, GUI::EWidgetProperty_Value, control->GetFloat( "m_Value", 0.0f ) );
            context.SetFloatProperty( widget, GUI::EWidgetProperty_Step, control->GetBool( "m_WholeNumbers", false ) ? 1.0f : 0.0f );

            // the fill is drawn by the slider from its value: its colour has no property
            const Int32 fill = ResolvePart( context, node, *control, "m_FillRect" );
            if ( fill >= 0 )
            {
                const CUnityUiComponent* fillGraphic = context.GetTree().Get( (UInt32) fill ).FindGraphic();
                if ( GUCEF_NULL != fillGraphic && !IsTextKind( fillGraphic ) )
                {
                    context.Approximate( (UInt32) fill, "the filled part of the slider has no look of its own in the layout: the slider draws it with its thumb colour" );
                    context.AddFact( widget, "fillColour", CUnityUiImageMapper::GetColourText( *fillGraphic ) );
                }
                ConsumePart( context, node, fill );
            }
            ApplyHandle( context, node, *control, widget, vertical, true );
        }
        else
        {
            // a scroll bar: the value is 0 to 1, the thumb is as long as the part of the range that is visible
            context.SetFloatProperty( widget, GUI::EWidgetProperty_Min, 0.0f );
            context.SetFloatProperty( widget, GUI::EWidgetProperty_Max, 1.0f );
            context.SetFloatProperty( widget, GUI::EWidgetProperty_Value, control->GetFloat( "m_Value", 0.0f ) );
            context.SetFloatProperty( widget, GUI::EWidgetProperty_PageSize, control->GetFloat( "m_Size", 0.2f ) );
            const Int32 steps = control->GetInt( "m_NumberOfSteps", 0 );
            if ( steps > 1 )
                context.SetFloatProperty( widget, GUI::EWidgetProperty_Step, 1.0f / (Float32) ( steps - 1 ) );
            ApplyHandle( context, node, *control, widget, vertical, false );
        }
        ApplyTrack( context, node, widget );

        // a track that runs the other way: the value axis is mirrored in Unity
        if ( 1 == direction || 2 == direction )
        {
            context.Approximate( node, CORE::CString( 1 == direction ? "the value runs right to left" : "the value runs bottom to top" ) + ": the layout's track starts at the left or the top" );
            context.AddFact( widget, "direction", CORE::Int32ToString( direction ) );
        }
        CollectBindings( context, node, *control, "m_OnValueChanged", "ValueChanged", bindings );
    }
    else
    if ( UNITYUI_INPUTFIELD == control->kind || UNITYUI_TMPINPUTFIELD == control->kind )
    {
        context.SetProperty( widget, GUI::EWidgetProperty_Text, control->GetString( "m_Text" ) );
        if ( type == "Editbox" || type == "SecretInput" )
        {
            const Int32 limit = control->GetInt( "m_CharacterLimit", 0 );
            if ( limit > 0 )
                context.SetIntProperty( widget, GUI::EWidgetProperty_MaxLength, limit );
            if ( control->GetBool( "m_ReadOnly", false ) )
                context.SetBoolProperty( widget, GUI::EWidgetProperty_ReadOnly, true );
        }
        if ( control->GetInt( "m_ContentType", 0 ) >= 2 && !IsPassword( *control ) && control->GetInt( "m_ContentType", 0 ) <= 8 )
        {
            context.Approximate( node, "the input field accepts only some characters (its content type): the layout's input has no character filter" );
            context.AddFact( widget, "contentType", CORE::Int32ToString( control->GetInt( "m_ContentType", 0 ) ) );
        }
        if ( type == "Textbox" && 1 == control->GetInt( "m_LineType", 0 ) )
        {
            context.Info( node, "the input field has several lines and submits with Enter: the layout's text box breaks the line" );
        }

        // the look of the box: the image of the node; the text and the placeholder are drawn by the box itself
        if ( GUCEF_NULL != graphic && !IsTextKind( graphic ) )
            CUnityUiImageMapper::ApplyBox( context, node, *graphic, widget, type == "Textbox" ? GUI::EWidgetProperty_Unknown : GUI::EWidgetProperty_BackgroundImage );
        const CUnityUiComponent* text = GUCEF_NULL;
        const Int32 textNode = ResolveComponentNode( context, node, *control, "m_TextComponent", text );
        if ( GUCEF_NULL != text && textNode >= 0 )
        {
            CUnityUiTextMapper::ApplyStyle( context, (UInt32) textNode, *text, widget, UNITYUI_TEXTSTYLE_BASIC );
            ConsumePart( context, node, textNode );
        }
        const CUnityUiComponent* placeholder = GUCEF_NULL;
        const Int32 placeholderNode = ResolveComponentNode( context, node, *control, "m_Placeholder", placeholder );
        if ( GUCEF_NULL != placeholder && placeholderNode >= 0 )
        {
            const CORE::CString hint = CUnityUiTextMapper::GetText( *placeholder );
            if ( !hint.IsNULLOrEmpty() )
            {
                context.Approximate( (UInt32) placeholderNode, "the placeholder text of the input field has no property: the box shows no hint while it is empty" );
                context.AddFact( widget, "placeholder", hint );
            }
            ConsumePart( context, node, placeholderNode );
        }
        CollectBindings( context, node, *control, "m_OnValueChanged", "TextInput", bindings );
        CollectBindings( context, node, *control, "m_OnValueChange", "TextInput", bindings );
        CollectBindings( context, node, *control, "m_OnEndEdit", "Activated", bindings );
        CollectBindings( context, node, *control, "m_OnSubmit", "Activated", bindings );
        CollectBindings( context, node, *control, "m_OnSelect", "FocusReceived", bindings );
        CollectBindings( context, node, *control, "m_OnDeselect", "FocusLost", bindings );
    }
    else
    if ( UNITYUI_DROPDOWN == control->kind || UNITYUI_TMPDROPDOWN == control->kind )
    {
        // the choices: the text of each option
        CORE::CString items;
        UInt32 count = 0;
        bool hasImages = false;
        const CORE::CDataNode* options = control->FindMember( "m_Options" );
        const CORE::CDataNode* list = GUCEF_NULL != options ? options->FindChild( "m_Options" ) : GUCEF_NULL;
        CUnityYamlReader::TNodeList entries;
        CUnityYamlReader::GetItems( list, entries );
        CORE::CString chosen;
        const Int32 value = control->GetInt( "m_Value", 0 );
        for ( size_t e=0; e<entries.size(); ++e )
        {
            const CORE::CString text = CUnityYamlReader::GetString( *entries[ e ], "m_Text" );
            items += ( count > 0 ? "\n" : "" ) + text;
            if ( (Int32) e == value )
                chosen = text;
            if ( !CUnityReference::Get( *entries[ e ], "m_Image" ).IsNull() )
                hasImages = true;
            ++count;
        }
        context.SetProperty( widget, GUI::EWidgetProperty_Items, items );
        if ( count > 0 )
        {
            context.SetIntProperty( widget, GUI::EWidgetProperty_SelectedIndex, value < (Int32) count ? value : 0 );
            context.SetProperty( widget, GUI::EWidgetProperty_Text, chosen );
        }
        if ( hasImages )
        {
            context.Approximate( node, "options of the drop down have pictures: the layout's combo box shows the text of the choices only" );
            context.AddFact( widget, "optionImages", "true" );
        }

        // the caption text gives the look of the text; the arrow, the caption and the template are drawn by the combo box
        const CUnityUiComponent* caption = GUCEF_NULL;
        const Int32 captionNode = ResolveComponentNode( context, node, *control, "m_CaptionText", caption );
        if ( GUCEF_NULL != caption && captionNode >= 0 )
            CUnityUiTextMapper::ApplyStyle( context, (UInt32) captionNode, *caption, widget, UNITYUI_TEXTSTYLE_BASIC );
        if ( GUCEF_NULL != graphic && !IsTextKind( graphic ) )
            CUnityUiImageMapper::ApplyBox( context, node, *graphic, widget, GUI::EWidgetProperty_Unknown );
        ConsumePart( context, node, captionNode );
        ConsumePart( context, node, ResolveComponentNode( context, node, *control, "m_CaptionImage", caption ) );
        ConsumePart( context, node, ResolvePart( context, node, *control, "m_Template" ) );
        const CUnityUiNodeInfo& dropdownInfo = context.GetTree().Get( node );
        for ( size_t c=0; c<dropdownInfo.children.size(); ++c )
            if ( "Arrow" == context.GetTree().Get( dropdownInfo.children[ c ] ).name )
                context.ConsumeSubtree( dropdownInfo.children[ c ] );
        context.Info( node, "the template of the drop down (the look of its list) is drawn by the combo box: the list is as the layout's combo box draws it" );
        CollectBindings( context, node, *control, "m_OnValueChanged", "ValueChanged", bindings );
    }
    context.SetBindings( widget, bindings );
}

/*-------------------------------------------------------------------------*/

UInt32
CUnityUiControlMapper::GetViewport( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& scrollRect )
{GUCEF_TRACE;

    const Int32 viewport = ResolvePart( context, node, scrollRect, "m_Viewport" );
    return viewport < 0 ? node : (UInt32) viewport;
}

/*-------------------------------------------------------------------------*/

void
CUnityUiControlMapper::ConsumeScrollbars( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& scrollRect )
{GUCEF_TRACE;

    const CUnityUiComponent* bar = GUCEF_NULL;
    const Int32 vertical = ResolveComponentNode( context, node, scrollRect, "m_VerticalScrollbar", bar );
    if ( vertical >= 0 )
        context.ConsumeSubtree( (UInt32) vertical );
    const Int32 horizontal = ResolveComponentNode( context, node, scrollRect, "m_HorizontalScrollbar", bar );
    if ( horizontal >= 0 )
        context.ConsumeSubtree( (UInt32) horizontal );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiControlMapper::ApplyScrollRect( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& scrollRect, CORE::CDataNode& scrollPanel )
{GUCEF_TRACE;

    // the scroll bars: the panel draws its own at the right; the width, the track and the thumb are taken over
    const CUnityUiComponent* verticalBar = GUCEF_NULL;
    const Int32 verticalNode = ResolveComponentNode( context, node, scrollRect, "m_VerticalScrollbar", verticalBar );
    if ( verticalNode >= 0 && GUCEF_NULL != verticalBar )
    {
        const CUnityUiNodeInfo& barInfo = context.GetTree().Get( (UInt32) verticalNode );
        if ( barInfo.hasRect )
        {
            bool rounded = false;
            const Int32 width = CUnityUiNumbers::RoundPixels( barInfo.rect.sizeDelta[ 0 ], &rounded );
            if ( width > 0 )
                context.SetIntProperty( scrollPanel, GUI::EWidgetProperty_ScrollBarWidth, width );
            if ( rounded )
                context.NoteRounded();
        }
        ApplyTrack( context, (UInt32) verticalNode, scrollPanel );
        ApplyHandle( context, (UInt32) verticalNode, *verticalBar, scrollPanel, true, false );
        context.ConsumeSubtree( (UInt32) verticalNode );
    }
    const CUnityUiComponent* horizontalBar = GUCEF_NULL;
    const Int32 horizontalNode = ResolveComponentNode( context, node, scrollRect, "m_HorizontalScrollbar", horizontalBar );
    if ( horizontalNode >= 0 )
    {
        context.ConsumeSubtree( (UInt32) horizontalNode );
        context.Approximate( (UInt32) horizontalNode, "the scroll view has a horizontal scroll bar: the layout's scroll panel scrolls vertically only" );
        context.AddFact( scrollPanel, "horizontalScrollbar", "true" );
    }
    if ( !scrollRect.GetBool( "m_Vertical", true ) )
    {
        context.Approximate( node, "the scroll view does not scroll vertically: the layout's scroll panel scrolls vertically only" );
        context.AddFact( scrollPanel, "vertical", "false" );
    }
    if ( scrollRect.GetBool( "m_Horizontal", true ) && ( horizontalNode >= 0 || !scrollRect.GetBool( "m_Vertical", true ) ) )
        context.AddFact( scrollPanel, "horizontal", "true" );
    if ( scrollRect.GetInt( "m_MovementType", 1 ) != 1 || scrollRect.GetBool( "m_Inertia", true ) != true )
        context.AddFact( scrollPanel, "movementType", CORE::Int32ToString( scrollRect.GetInt( "m_MovementType", 1 ) ) );
    context.AddFact( scrollPanel, "scrollSensitivity", CUnityUiNumbers::FormatFloat( scrollRect.GetFloat( "m_ScrollSensitivity", 1.0f ) ) );

    CORE::CString::StringVector bindings;
    CollectBindings( context, node, scrollRect, "m_OnValueChanged", "ValueChanged", bindings );
    context.SetBindings( scrollPanel, bindings );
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

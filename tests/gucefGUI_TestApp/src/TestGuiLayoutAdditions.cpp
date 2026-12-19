/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_CFontVariant.h"
#include "gucefGUI_CLayoutLint.h"
#include "gucefGUI_CFormLayout.h"
#include "gucefGUI_CWidgetPainter.h"
#include "gucefGUI_StandardThemes.h"
#include "gucefGUI_TestAssetFormSupport.h"
#include "gucefGUI_TestCommon.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

typedef CORE::CString TString;
typedef GUI::CDrawSurface::TCommandVector TCommands;

CORE::CDataNode*
AddWidget( CORE::CDataNode& parent, const char* type, const char* name, const char* position = GUCEF_NULL, const char* size = GUCEF_NULL )
{
    CORE::CDataNode* node = parent.AddChild( "Widget" );
    node->SetAttribute( "type", type );
    node->SetAttribute( "name", name );
    if ( GUCEF_NULL != position )
        node->SetAttribute( "position", position );
    if ( GUCEF_NULL != size )
        node->SetAttribute( "size", size );
    return node;
}

void
AddProperty( CORE::CDataNode& widget, const char* name, const char* value )
{
    CORE::CDataNode* node = widget.AddChild( "Property" );
    node->SetAttribute( "name", name );
    node->SetAttribute( "value", value );
}

/** A layout with a root panel of 400 x 300 at the origin of the picture; the widgets of the test go in the returned node */
CORE::CDataNode*
StartLayout( CORE::CDataNode& layout )
{
    layout.Clear();
    layout.SetName( "GUILayout" );
    layout.SetAttribute( "version", "1" );
    return AddWidget( layout, "Panel", "Root", "0,0 0,0", "0,400 0,300" );
}

/** Builds, shows and lays out the form */
bool
Build( GUI::CForm& form, GUI::CGUIContext* context, const CORE::CDataNode& layout )
{
    if ( !form.LoadLayout( layout ) || !form.Show() )
        return false;
    context->FlushChanges();
    return true;
}

bool
RectIs( GUI::CForm& form, const char* name, Int32 left, Int32 top, Int32 width, Int32 height )
{
    const GUI::CWidget* widget = form.GetWidget( name );
    if ( GUCEF_NULL == widget )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LayoutAdditions: There is no widget " << name );
        return false;
    }
    const GUI::CRect& rect = widget->GetRect();
    if ( rect.left == left && rect.top == top && rect.width == width && rect.height == height )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LayoutAdditions: " << name << " is " << rect.ToString() << " and not " << GUI::CRect( left, top, width, height ).ToString() );
    return false;
}

bool
Near( Float32 a, Float32 b )
{
    const Float32 difference = a - b;
    return difference < 0.001f && difference > -0.001f;
}

/** Remembers what the bindings of a form call */
class CRecordingHandler : public GUI::CIUiEventHandler
{
    public:

    CRecordingHandler( void ) : GUI::CIUiEventHandler(), m_calls( 0 ), m_lastEvent(), m_lastHandler(), m_lastArguments(), m_lastSource( GUCEF_NULL ) {}
    virtual ~CRecordingHandler() {}

    virtual void OnUiEvent( const GUI::CUiEventCall& call ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++m_calls;
        m_lastEvent = call.GetEventName();
        m_lastHandler = call.GetHandlerName();
        m_lastArguments = call.GetArguments();
        m_lastSource = call.GetSource();
    }

    UInt32 GetCalls( void ) const { return m_calls; }
    const TString& GetLastEvent( void ) const { return m_lastEvent; }
    const TString& GetLastHandler( void ) const { return m_lastHandler; }
    const TString::StringVector& GetLastArguments( void ) const { return m_lastArguments; }
    GUI::CWidget* GetLastSource( void ) const { return m_lastSource; }

    private:

    CRecordingHandler( const CRecordingHandler& src );
    CRecordingHandler& operator=( const CRecordingHandler& src );

    UInt32 m_calls;
    TString m_lastEvent;
    TString m_lastHandler;
    TString::StringVector m_lastArguments;
    GUI::CWidget* m_lastSource;
};

TString
TempPath( const char* name )
{
    TString path = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( path, name );
    return path;
}

TCommands
PaintCommands( GUI::CGUIContext* context, GUI::CWidget* widget )
{
    TCommands commands;
    GUI::CWidgetPainter::Paint( *widget, *context, commands );
    return commands;
}

UInt32
CountCommands( const TCommands& commands, GUI::CDrawSurface::ECommandType type )
{
    UInt32 count = 0;
    for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
        if ( commands[ i ].type == type )
            ++count;
    return count;
}

/** The pixels the image commands cover on the target */
Int64
CoveredArea( const TCommands& commands )
{
    Int64 area = 0;
    for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
        if ( commands[ i ].type == GUI::CDrawSurface::COMMAND_IMAGE )
            area += (Int64) commands[ i ].rect.width * commands[ i ].rect.height;
    return area;
}

/** The fill is inside the box; used for what a pie of the picture may cover */
bool
AllImageCommandsInside( const TCommands& commands, Int32 left, Int32 top, Int32 right, Int32 bottom )
{
    for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
    {
        if ( commands[ i ].type != GUI::CDrawSurface::COMMAND_IMAGE )
            continue;
        const GUI::CRect& rect = commands[ i ].rect;
        if ( rect.left < left || rect.top < top || rect.left + rect.width > right || rect.top + rect.height > bottom )
            return false;
    }
    return true;
}

/** A form of one image frame of 64 x 64 showing the registered image "Pic" of 64 x 64, with two more properties */
bool
BuildPicture( GUI::CForm& form, GUI::CGUIContext* context, const char* firstName, const char* firstValue, const char* secondName, const char* secondValue )
{
    if ( !context->RegisterImage( "Pic", MakeSolidImage( 64, 64, 255, 0, 0, 255 ) ) )
        return false;
    CORE::CDataNode layout;
    CORE::CDataNode* root = StartLayout( layout );
    CORE::CDataNode* picture = AddWidget( *root, "ImageFrame", "Picture", "0,0 0,0", "0,64 0,64" );
    AddProperty( *picture, "Image", "Pic" );
    AddProperty( *picture, firstName, firstValue );
    AddProperty( *picture, secondName, secondValue );
    return Build( form, context, layout );
}

/** Squared distance from the origin of the nearest vertex of the mesh */
Float32
NearestToOriginSquared( const VECTORGFX::TTessellatedMeshNoLockPtr& mesh )
{
    Float32 nearest = 1000000.0f;
    for ( UInt32 v=0; v<mesh->GetVertexCount(); ++v )
    {
        const VECTORGFX::STessellatedVertex& vertex = mesh->GetVertices()[ v ];
        const Float32 distance = vertex.x * vertex.x + vertex.y * vertex.y;
        if ( distance < nearest )
            nearest = distance;
    }
    return nearest;
}

void
AddScaleBox( CORE::CDataNode& parent, const char* name, const char* contentName, const char* stretch, const char* direction, const char* position, const char* size )
{
    CORE::CDataNode* box = AddWidget( parent, "ScaleBox", name, position, size );
    AddProperty( *box, "Stretch", stretch );
    AddProperty( *box, "StretchDirection", direction );
    if ( TString( "UserSpecified" ) == stretch )
        AddProperty( *box, "StretchScale", "1.5" );
    CORE::CDataNode* content = AddWidget( *box, "Panel", contentName, GUCEF_NULL, "0,200 0,200" );
    if ( TString( "ContentFitX" ) == contentName )
        AddWidget( *content, "Panel", "Inner", "0,10 0,10", "0,50 0,50" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiLayoutAdditionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.LayoutAdditions" );

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: The scale of a canvas follows the mode: match blends the ratios, expand and shrink pick one, constant and the dpi curve" )
    try
    {
        const TString::StringVector noCurve;
        // 1280 x 720 against 1920 x 1080: both ratios are 2/3 (the Canvas Scaler of Unity gives the same)
        ASSERT_TRUE( Near( 2.0f / 3.0f, GUI::CScaledCanvas::ComputeScale( "ScreenMatch", 1280, 720, "1920,1080", 1.0f, 1.0f, noCurve ) ) );
        ASSERT_TRUE( Near( 2.0f / 3.0f, GUI::CScaledCanvas::ComputeScale( "ScreenMatch", 1280, 720, "1920,1080", 0.0f, 1.0f, noCurve ) ) );
        // 1000 x 1080: the width ratio is 0.5208, the height ratio 1
        ASSERT_TRUE( Near( 1000.0f / 1920.0f, GUI::CScaledCanvas::ComputeScale( "ScreenMatch", 1000, 1080, "1920,1080", 0.0f, 1.0f, noCurve ) ) );
        ASSERT_TRUE( Near( 1.0f, GUI::CScaledCanvas::ComputeScale( "ScreenMatch", 1000, 1080, "1920,1080", 1.0f, 1.0f, noCurve ) ) );
        // half way is the geometric mean: the logarithm of the scale is blended, sqrt( 0.5208 ) is 0.72169
        ASSERT_TRUE( Near( 0.72169f, GUI::CScaledCanvas::ComputeScale( "ScreenMatch", 1000, 1080, "1920,1080", 0.5f, 1.0f, noCurve ) ) );
        // the match is held between 0 and 1
        ASSERT_TRUE( Near( 1.0f, GUI::CScaledCanvas::ComputeScale( "ScreenMatch", 1000, 1080, "1920,1080", 7.0f, 1.0f, noCurve ) ) );
        ASSERT_TRUE( Near( 1000.0f / 1920.0f, GUI::CScaledCanvas::ComputeScale( "ScreenExpand", 1000, 1080, "1920,1080", 0.5f, 1.0f, noCurve ) ) );
        ASSERT_TRUE( Near( 1.0f, GUI::CScaledCanvas::ComputeScale( "ScreenShrink", 1000, 1080, "1920,1080", 0.5f, 1.0f, noCurve ) ) );
        ASSERT_TRUE( Near( 2.5f, GUI::CScaledCanvas::ComputeScale( "Constant", 1000, 1080, "1920,1080", 0.5f, 2.5f, noCurve ) ) );

        // the curve is over the shortest side of the canvas
        TString::StringVector curve;
        curve.push_back( "0:1" );
        curve.push_back( "1080:2" );
        ASSERT_TRUE( Near( 1.5f, GUI::CScaledCanvas::ComputeScale( "DpiCurve", 2000, 540, "1920,1080", 0.5f, 1.0f, curve ) ) );
        ASSERT_TRUE( Near( 2.0f, GUI::CScaledCanvas::ComputeScale( "DpiCurve", 2000, 3000, "1920,1080", 0.5f, 1.0f, curve ) ) );
        // no curve, an empty canvas or a reference size that is no size: the content is not scaled
        ASSERT_TRUE( Near( 1.0f, GUI::CScaledCanvas::ComputeScale( "DpiCurve", 2000, 540, "1920,1080", 0.5f, 1.0f, noCurve ) ) );
        ASSERT_TRUE( Near( 1.0f, GUI::CScaledCanvas::ComputeScale( "ScreenMatch", 0, 0, "1920,1080", 0.5f, 1.0f, noCurve ) ) );
        ASSERT_TRUE( Near( 1.0f, GUI::CScaledCanvas::ComputeScale( "ScreenMatch", 1280, 720, "nonsense", 0.5f, 1.0f, noCurve ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: A ScaledCanvas scales the pixel parts of the positions, sizes, paddings and spacing of what is in it and follows its own size" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* canvas = AddWidget( *root, "ScaledCanvas", "Canvas", "0,0 0,0", "0,1280 0,720" );
        AddProperty( *canvas, "ReferenceSize", "1920,1080" );
        AddProperty( *canvas, "ScaleMode", "ScreenMatch" );
        AddProperty( *canvas, "Match", "1" );
        AddWidget( *canvas, "Panel", "A", "0,30 0,60", "0,300 0,150" );
        AddWidget( *canvas, "Panel", "B", "0.5,0 0,0", "0.5,0 0,90" );
        CORE::CDataNode* stack = AddWidget( *canvas, "VBox", "Stack", "0,0 0,300", "0,600 0,400" );
        AddProperty( *stack, "Padding", "30" );
        AddProperty( *stack, "Spacing", "15" );
        AddWidget( *stack, "Panel", "S1", GUCEF_NULL, "1,0 0,150" );
        AddWidget( *stack, "Panel", "S2", GUCEF_NULL, "1,0 0,150" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );
        GUI::CScaledCanvas* scaled = form.GetWidgetAs< GUI::CScaledCanvas >( "Canvas" );
        ASSERT_TRUE( GUCEF_NULL != scaled && Near( 2.0f / 3.0f, scaled->GetScale() ) );

        // the pixels are 2/3, the parts of the parent are not scaled
        ASSERT_TRUE( RectIs( form, "A", 20, 40, 200, 100 ) );
        ASSERT_TRUE( RectIs( form, "B", 640, 0, 640, 60 ) );
        // the box is 400 x 267 at (0,200); the padding is 20, the spacing 10 and the children are 100 high
        ASSERT_TRUE( RectIs( form, "Stack", 0, 200, 400, 267 ) );
        ASSERT_TRUE( RectIs( form, "S1", 20, 220, 360, 100 ) );
        ASSERT_TRUE( RectIs( form, "S2", 20, 330, 360, 100 ) );

        // the canvas is half the size: the scale follows
        form.GetWidget( "Canvas" )->SetProperty( "Size", "0,640 0,360" );
        context->FlushChanges();
        ASSERT_TRUE( Near( 1.0f / 3.0f, scaled->GetScale() ) );
        ASSERT_TRUE( RectIs( form, "A", 10, 20, 100, 50 ) );

        // a constant factor
        form.GetWidget( "Canvas" )->SetProperty( "ScaleMode", "Constant" );
        form.GetWidget( "Canvas" )->SetProperty( "ScaleFactor", "2" );
        context->FlushChanges();
        ASSERT_TRUE( Near( 2.0f, scaled->GetScale() ) );
        ASSERT_TRUE( RectIs( form, "A", 60, 120, 600, 300 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: The font size and the border width scale with the canvas, what is outside it does not" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* canvas = AddWidget( *root, "ScaledCanvas", "Canvas", "0,0 0,0", "0,960 0,540" );
        AddProperty( *canvas, "ScaleMode", "ScreenMatch" );
        AddProperty( *canvas, "Match", "0.5" );
        CORE::CDataNode* label = AddWidget( *canvas, "Label", "Title", "0,10 0,10", "0,200 0,40" );
        AddProperty( *label, "Text", "Title" );
        AddProperty( *label, "Font", "Body" );
        AddProperty( *label, "FontSize", "30" );
        CORE::CDataNode* boxed = AddWidget( *canvas, "Panel", "Boxed", "0,0 0,100", "0,100 0,100" );
        AddProperty( *boxed, "BorderColour", "0,0,255,255" );
        AddProperty( *boxed, "BorderWidth", "4" );
        CORE::CDataNode* plain = AddWidget( *root, "Label", "Plain", "0,0 0,100", "0,200 0,40" );
        AddProperty( *plain, "Font", "Body" );
        AddProperty( *plain, "FontSize", "30" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );
        // the canvas is half of the reference size: 30 becomes 15, outside the canvas it stays 30
        TString storage;
        ASSERT_TRUE( "Body|s=15" == GUI::CFontVariant::NameOf( *form.GetWidget( "Title" ), storage ) );
        TString plainStorage;
        ASSERT_TRUE( "Body|s=30" == GUI::CFontVariant::NameOf( *form.GetWidget( "Plain" ), plainStorage ) );

        // the border of 4 is 2 pixels
        TCommands commands = PaintCommands( context, form.GetWidget( "Boxed" ) );
        bool found = false;
        for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
            if ( commands[ i ].type == GUI::CDrawSurface::COMMAND_STROKERECT )
            {
                found = true;
                ASSERT_TRUE( 2 == commands[ i ].thickness );
            }
        ASSERT_TRUE( found );

        // the canvas at the reference size: nothing is scaled
        form.GetWidget( "Canvas" )->SetProperty( "Size", "0,1920 0,1080" );
        context->FlushChanges();
        storage.Clear();
        ASSERT_TRUE( "Body|s=30" == GUI::CFontVariant::NameOf( *form.GetWidget( "Title" ), storage ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: The anchor forms of UMG and Unity map to the Position, Size, HAlign and VAlign of a widget" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        // a point anchor in the middle, alignment 0.5, offset (10,20), size 100 x 50
        CORE::CDataNode* centred = AddWidget( *root, "Panel", "Centred", "0.5,10 0.5,20", "0,100 0,50" );
        AddProperty( *centred, "HAlign", "Center" );
        AddProperty( *centred, "VAlign", "Center" );
        // anchors 0,0 to 1,1 with the margins left 10, top 20, right 30, bottom 40
        AddWidget( *root, "Panel", "Stretched", "0,10 0,20", "1,-40 1,-60" );
        // anchor and alignment bottom right, offset (-10,-10), size 80 x 30
        CORE::CDataNode* corner = AddWidget( *root, "Panel", "Corner", "1,-10 1,-10", "0,80 0,30" );
        AddProperty( *corner, "HAlign", "Right" );
        AddProperty( *corner, "VAlign", "Bottom" );
        // a Unity RectTransform stretched over the width with a pivot in the middle: offsets 20 left and right, height 30 around the centre line
        CORE::CDataNode* band = AddWidget( *root, "Panel", "Band", "0,20 0.5,0", "1,-40 0,30" );
        AddProperty( *band, "VAlign", "Center" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );
        ASSERT_TRUE( RectIs( form, "Centred", 160, 145, 100, 50 ) );
        ASSERT_TRUE( RectIs( form, "Stretched", 10, 20, 360, 240 ) );
        ASSERT_TRUE( RectIs( form, "Corner", 310, 260, 80, 30 ) );
        ASSERT_TRUE( RectIs( form, "Band", 20, 135, 360, 30 ) );

        // the parent is larger: the anchored forms follow, the pixels stay
        form.GetWidget( "Root" )->SetProperty( "Size", "0,600 0,500" );
        context->FlushChanges();
        ASSERT_TRUE( RectIs( form, "Centred", 260, 245, 100, 50 ) );
        ASSERT_TRUE( RectIs( form, "Stretched", 10, 20, 560, 440 ) );
        ASSERT_TRUE( RectIs( form, "Corner", 510, 460, 80, 30 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: CLayoutSlot reads the slot of a widget and aligns an axis inside its cell" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CWidget* widget = context->CreateWidget( "Panel", "Slotted", GUCEF_NULL );
        ASSERT_TRUE( GUCEF_NULL != widget );
        ASSERT_FALSE( GUI::CLayoutSlot( *widget, 1.0f, 1.0f ).IsSet() );

        widget->SetProperty( "SlotPadding", "1,2,3,4" );
        widget->SetProperty( "SlotFill", "2.5" );
        widget->SetProperty( "SlotHAlign", "Center" );
        widget->SetProperty( "SlotVAlign", "Bottom" );
        GUI::CLayoutSlot slot( *widget, 1.0f, 1.0f );
        ASSERT_TRUE( slot.IsSet() && slot.IsFilling() && Near( 2.5f, slot.GetFill() ) );
        ASSERT_TRUE( 1 == slot.GetPaddingLeft() && 2 == slot.GetPaddingTop() && 3 == slot.GetPaddingRight() && 4 == slot.GetPaddingBottom() );
        ASSERT_TRUE( GUI::CLayoutSlot::ALIGN_CENTER == slot.GetHorizontalAlign() && GUI::CLayoutSlot::ALIGN_END == slot.GetVerticalAlign() );

        // the padding follows the layout scale
        GUI::CLayoutSlot doubled( *widget, 2.0f, 3.0f );
        ASSERT_TRUE( 2 == doubled.GetPaddingLeft() && 6 == doubled.GetPaddingTop() && 6 == doubled.GetPaddingRight() && 12 == doubled.GetPaddingBottom() );

        // one number is the padding of all four sides
        widget->SetProperty( "SlotPadding", "5" );
        GUI::CLayoutSlot all( *widget, 1.0f, 1.0f );
        ASSERT_TRUE( 5 == all.GetPaddingLeft() && 5 == all.GetPaddingTop() && 5 == all.GetPaddingRight() && 5 == all.GetPaddingBottom() );

        ASSERT_TRUE( GUI::CLayoutSlot::ALIGN_FILL == GUI::CLayoutSlot::ParseAlign( "Fill" ) );
        ASSERT_TRUE( GUI::CLayoutSlot::ALIGN_BEGIN == GUI::CLayoutSlot::ParseAlign( "Left" ) && GUI::CLayoutSlot::ALIGN_BEGIN == GUI::CLayoutSlot::ParseAlign( "Top" ) );
        ASSERT_TRUE( GUI::CLayoutSlot::ALIGN_END == GUI::CLayoutSlot::ParseAlign( "Right" ) && GUI::CLayoutSlot::ALIGN_END == GUI::CLayoutSlot::ParseAlign( "Bottom" ) );
        ASSERT_TRUE( GUI::CLayoutSlot::ALIGN_UNSET == GUI::CLayoutSlot::ParseAlign( "" ) && GUI::CLayoutSlot::ALIGN_UNSET == GUI::CLayoutSlot::ParseAlign( "Sideways" ) );

        // a cell from 10 for 100 with 5 and 15 inside it: the room is 15 to 95
        Int32 start = 0, length = 0;
        GUI::CLayoutSlot::AlignAxis( GUI::CLayoutSlot::ALIGN_FILL, 10, 100, 5, 15, 20, start, length );
        ASSERT_TRUE( 15 == start && 80 == length );
        GUI::CLayoutSlot::AlignAxis( GUI::CLayoutSlot::ALIGN_BEGIN, 10, 100, 5, 15, 20, start, length );
        ASSERT_TRUE( 15 == start && 20 == length );
        GUI::CLayoutSlot::AlignAxis( GUI::CLayoutSlot::ALIGN_CENTER, 10, 100, 5, 15, 20, start, length );
        ASSERT_TRUE( 45 == start && 20 == length );
        GUI::CLayoutSlot::AlignAxis( GUI::CLayoutSlot::ALIGN_END, 10, 100, 5, 15, 20, start, length );
        ASSERT_TRUE( 75 == start && 20 == length );

        ASSERT_TRUE( 20 == GUI::CLayoutSlot::ScaleLength( 30, 2.0f / 3.0f ) && 0 == GUI::CLayoutSlot::ScaleLength( 0, 5.0f ) && -3 == GUI::CLayoutSlot::ScaleLength( -5, 0.5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: HBox and VBox share the room that is left by the weights of the slots, with rounding that adds up, padding inside the share and alignment across" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );

        // 300 wide: a child of 60 and the other 240 shared 1 to 2
        CORE::CDataNode* row = AddWidget( *root, "HBox", "Row", "0,0 0,0", "0,300 0,40" );
        CORE::CDataNode* a = AddWidget( *row, "Panel", "A", GUCEF_NULL, "0,10 0,30" );
        AddProperty( *a, "SlotFill", "1" );
        AddWidget( *row, "Panel", "C", GUCEF_NULL, "0,60 0,30" );
        CORE::CDataNode* b = AddWidget( *row, "Panel", "B", GUCEF_NULL, "0,10 0,30" );
        AddProperty( *b, "SlotFill", "2" );

        // three of weight 1 in 100: 33, 34, 33
        CORE::CDataNode* thirds = AddWidget( *root, "HBox", "Thirds", "0,0 0,100", "0,100 0,40" );
        for ( UInt32 i=0; i<3; ++i )
        {
            CORE::CDataNode* third = AddWidget( *thirds, "Panel", i == 0 ? "T1" : ( i == 1 ? "T2" : "T3" ), GUCEF_NULL, "0,0 0,20" );
            AddProperty( *third, "SlotFill", "1" );
        }

        // spacing comes off the room before it is shared
        CORE::CDataNode* spaced = AddWidget( *root, "HBox", "Spaced", "0,0 0,150", "0,200 0,40" );
        AddProperty( *spaced, "Spacing", "10" );
        for ( UInt32 i=0; i<2; ++i )
        {
            CORE::CDataNode* half = AddWidget( *spaced, "Panel", i == 0 ? "H1" : "H2", GUCEF_NULL, "0,0 0,20" );
            AddProperty( *half, "SlotFill", "1" );
        }

        // the padding of a slot lies inside its share; across the box a slot aligns its child
        CORE::CDataNode* padded = AddWidget( *root, "HBox", "Padded", "0,0 0,200", "0,200 0,40" );
        CORE::CDataNode* w1 = AddWidget( *padded, "Panel", "W1", GUCEF_NULL, "0,0 0,20" );
        AddProperty( *w1, "SlotFill", "1" );
        AddProperty( *w1, "SlotPadding", "10,0,10,0" );
        AddProperty( *w1, "SlotVAlign", "Center" );
        CORE::CDataNode* w2 = AddWidget( *padded, "Panel", "W2", GUCEF_NULL, "0,0 0,20" );
        AddProperty( *w2, "SlotFill", "1" );
        AddProperty( *w2, "SlotVAlign", "Fill" );

        // a column: 1 to 3 over 200
        CORE::CDataNode* column = AddWidget( *root, "VBox", "Column", "0,300 0,0", "0,80 0,200" );
        CORE::CDataNode* v1 = AddWidget( *column, "Panel", "V1", GUCEF_NULL, "0,60 0,0" );
        AddProperty( *v1, "SlotFill", "1" );
        CORE::CDataNode* v2 = AddWidget( *column, "Panel", "V2", GUCEF_NULL, "0,60 0,0" );
        AddProperty( *v2, "SlotFill", "3" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );
        ASSERT_TRUE( RectIs( form, "A", 0, 0, 80, 30 ) );
        ASSERT_TRUE( RectIs( form, "C", 80, 0, 60, 30 ) );
        ASSERT_TRUE( RectIs( form, "B", 140, 0, 160, 30 ) );
        ASSERT_TRUE( RectIs( form, "T1", 0, 100, 33, 20 ) );
        ASSERT_TRUE( RectIs( form, "T2", 33, 100, 34, 20 ) );
        ASSERT_TRUE( RectIs( form, "T3", 67, 100, 33, 20 ) );
        ASSERT_TRUE( RectIs( form, "H1", 0, 150, 95, 20 ) );
        ASSERT_TRUE( RectIs( form, "H2", 105, 150, 95, 20 ) );
        ASSERT_TRUE( RectIs( form, "W1", 10, 210, 80, 20 ) );
        ASSERT_TRUE( RectIs( form, "W2", 100, 200, 100, 40 ) );
        ASSERT_TRUE( RectIs( form, "V1", 300, 0, 60, 50 ) );
        ASSERT_TRUE( RectIs( form, "V2", 300, 50, 60, 150 ) );

        // a weight of 0 keeps the natural size: A has what is left of the 300 less C and B
        form.GetWidget( "B" )->SetProperty( "SlotFill", "0" );
        context->FlushChanges();
        ASSERT_TRUE( RectIs( form, "A", 0, 0, 230, 30 ) );
        ASSERT_TRUE( RectIs( form, "C", 230, 0, 60, 30 ) );
        ASSERT_TRUE( RectIs( form, "B", 290, 0, 10, 30 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: Grid cells use the padding and alignment of the slots and a row is as high as its highest slot" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* grid = AddWidget( *root, "Grid", "Table", "0,0 0,0", "0,200 0,100" );
        AddProperty( *grid, "Columns", "2" );
        CORE::CDataNode* g1 = AddWidget( *grid, "Panel", "G1", GUCEF_NULL, "0,0 0,20" );
        AddProperty( *g1, "SlotPadding", "10" );
        AddWidget( *grid, "Panel", "G2", GUCEF_NULL, "0,0 0,20" );
        CORE::CDataNode* g3 = AddWidget( *grid, "Panel", "G3", GUCEF_NULL, "0,40 0,20" );
        AddProperty( *g3, "SlotHAlign", "Center" );
        CORE::CDataNode* g4 = AddWidget( *grid, "Panel", "G4", GUCEF_NULL, "0,30 0,10" );
        AddProperty( *g4, "SlotHAlign", "Right" );
        AddProperty( *g4, "SlotVAlign", "Bottom" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );
        // the first row is 40 high: 20 and the padding of 10 above and below
        ASSERT_TRUE( RectIs( form, "G1", 10, 10, 80, 20 ) );
        ASSERT_TRUE( RectIs( form, "G2", 100, 0, 100, 40 ) );
        ASSERT_TRUE( RectIs( form, "G3", 30, 40, 40, 20 ) );
        ASSERT_TRUE( RectIs( form, "G4", 170, 50, 30, 10 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: An Overlay places every child over the whole area by its slot, and a child without a slot keeps its position" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* overlay = AddWidget( *root, "Overlay", "Over", "0,0 0,0", "0,200 0,100" );
        AddWidget( *overlay, "Panel", "O1", "0,5 0,6", "0,20 0,10" );
        CORE::CDataNode* o2 = AddWidget( *overlay, "Panel", "O2", GUCEF_NULL, "0,50 0,20" );
        AddProperty( *o2, "SlotHAlign", "Center" );
        AddProperty( *o2, "SlotVAlign", "Center" );
        CORE::CDataNode* o3 = AddWidget( *overlay, "Panel", "O3", GUCEF_NULL, "0,30 0,10" );
        AddProperty( *o3, "SlotHAlign", "Right" );
        AddProperty( *o3, "SlotVAlign", "Bottom" );
        AddProperty( *o3, "SlotPadding", "5" );
        CORE::CDataNode* o4 = AddWidget( *overlay, "Panel", "O4" );
        AddProperty( *o4, "SlotHAlign", "Fill" );
        AddProperty( *o4, "SlotVAlign", "Fill" );
        AddProperty( *o4, "SlotPadding", "4,6,8,10" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );
        ASSERT_TRUE( RectIs( form, "O1", 5, 6, 20, 10 ) );
        ASSERT_TRUE( RectIs( form, "O2", 75, 40, 50, 20 ) );
        ASSERT_TRUE( RectIs( form, "O3", 165, 85, 30, 10 ) );
        ASSERT_TRUE( RectIs( form, "O4", 4, 6, 188, 84 ) );
        ASSERT_TRUE( form.GetWidget( "O2" )->GetParentWidget() == form.GetWidget( "Over" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: A SizeBox gives its size by the overrides and keeps it between the minimum and the maximum, scaled by the canvas it is in" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* overridden = AddWidget( *root, "SizeBox", "Overridden", "0,10 0,10" );
        AddProperty( *overridden, "WidthOverride", "120" );
        AddProperty( *overridden, "HeightOverride", "40" );
        AddWidget( *overridden, "Panel", "Content", GUCEF_NULL, "1,0 1,0" );
        CORE::CDataNode* atLeast = AddWidget( *root, "SizeBox", "AtLeast", "0,200 0,10", "0,50 0,50" );
        AddProperty( *atLeast, "MinSize", "0,80 0,60" );
        CORE::CDataNode* atMost = AddWidget( *root, "SizeBox", "AtMost", "0,300 0,10", "0,50 0,50" );
        AddProperty( *atMost, "MaxSize", "0,30 0,20" );
        CORE::CDataNode* both = AddWidget( *root, "SizeBox", "Both", "0,10 0,100", "0,10 0,10" );
        AddProperty( *both, "WidthOverride", "120" );
        AddProperty( *both, "MaxSize", "0,100 0,0" );
        CORE::CDataNode* canvas = AddWidget( *root, "ScaledCanvas", "Canvas", "0,0 0,200", "0,300 0,100" );
        AddProperty( *canvas, "ScaleMode", "Constant" );
        AddProperty( *canvas, "ScaleFactor", "2" );
        CORE::CDataNode* scaledBox = AddWidget( *canvas, "SizeBox", "InCanvas", "0,0 0,0" );
        AddProperty( *scaledBox, "WidthOverride", "20" );
        AddProperty( *scaledBox, "HeightOverride", "10" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );
        ASSERT_TRUE( RectIs( form, "Overridden", 10, 10, 120, 40 ) );
        ASSERT_TRUE( RectIs( form, "Content", 10, 10, 120, 40 ) );
        ASSERT_TRUE( RectIs( form, "AtLeast", 200, 10, 80, 60 ) );
        ASSERT_TRUE( RectIs( form, "AtMost", 300, 10, 30, 20 ) );
        ASSERT_TRUE( RectIs( form, "Both", 10, 100, 100, 10 ) );
        ASSERT_TRUE( RectIs( form, "InCanvas", 0, 200, 40, 20 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: A ScaleBox scales its content from the size it was designed for by the stretch and the direction" )
    try
    {
        // the factors alone
        Float32 scaleX = 0.0f, scaleY = 0.0f;
        GUI::CScaleBox::ComputeScale( "ScaleToFit", "Both", 1.0f, 400, 200, 200, 200, scaleX, scaleY );
        ASSERT_TRUE( Near( 1.0f, scaleX ) && Near( 1.0f, scaleY ) );
        GUI::CScaleBox::ComputeScale( "ScaleToFitX", "Both", 1.0f, 400, 200, 200, 200, scaleX, scaleY );
        ASSERT_TRUE( Near( 2.0f, scaleX ) && Near( 2.0f, scaleY ) );
        GUI::CScaleBox::ComputeScale( "ScaleToFitY", "Both", 1.0f, 400, 100, 200, 200, scaleX, scaleY );
        ASSERT_TRUE( Near( 0.5f, scaleX ) && Near( 0.5f, scaleY ) );
        GUI::CScaleBox::ComputeScale( "Fill", "Both", 1.0f, 400, 100, 200, 200, scaleX, scaleY );
        ASSERT_TRUE( Near( 2.0f, scaleX ) && Near( 0.5f, scaleY ) );
        GUI::CScaleBox::ComputeScale( "None", "Both", 1.0f, 400, 100, 200, 200, scaleX, scaleY );
        ASSERT_TRUE( Near( 1.0f, scaleX ) && Near( 1.0f, scaleY ) );
        GUI::CScaleBox::ComputeScale( "UserSpecified", "Both", 1.5f, 400, 100, 200, 200, scaleX, scaleY );
        ASSERT_TRUE( Near( 1.5f, scaleX ) && Near( 1.5f, scaleY ) );
        GUI::CScaleBox::ComputeScale( "Fill", "DownOnly", 1.0f, 400, 100, 200, 200, scaleX, scaleY );
        ASSERT_TRUE( Near( 1.0f, scaleX ) && Near( 0.5f, scaleY ) );
        GUI::CScaleBox::ComputeScale( "Fill", "UpOnly", 1.0f, 400, 100, 200, 200, scaleX, scaleY );
        ASSERT_TRUE( Near( 2.0f, scaleX ) && Near( 1.0f, scaleY ) );
        // a content with no size cannot be scaled to fit
        GUI::CScaleBox::ComputeScale( "ScaleToFit", "Both", 1.0f, 400, 100, 0, 0, scaleX, scaleY );
        ASSERT_TRUE( Near( 1.0f, scaleX ) && Near( 1.0f, scaleY ) );

        // in a layout
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        AddScaleBox( *root, "BoxFit"  , "ContentFit"  , "ScaleToFit"   , "Both"    , "0,0 0,0"    , "0,400 0,200" );
        AddScaleBox( *root, "BoxFitX" , "ContentFitX" , "ScaleToFitX"  , "Both"    , "0,0 0,250"  , "0,400 0,200" );
        AddScaleBox( *root, "BoxFill" , "ContentFill" , "Fill"         , "Both"    , "0,0 0,500"  , "0,400 0,200" );
        AddScaleBox( *root, "BoxDown" , "ContentDown" , "ScaleToFitX"  , "DownOnly", "0,0 0,750"  , "0,400 0,200" );
        AddScaleBox( *root, "BoxUser" , "ContentUser" , "UserSpecified", "Both"    , "0,0 0,1000" , "0,400 0,200" );
        AddScaleBox( *root, "BoxUp"   , "ContentUp"   , "ScaleToFit"   , "UpOnly"  , "0,0 0,1250" , "0,400 0,100" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );
        ASSERT_TRUE( RectIs( form, "ContentFit", 100, 0, 200, 200 ) );
        ASSERT_TRUE( RectIs( form, "ContentFitX", 0, 150, 400, 400 ) );
        ASSERT_TRUE( RectIs( form, "Inner", 20, 170, 100, 100 ) );
        ASSERT_TRUE( RectIs( form, "ContentFill", 0, 500, 400, 200 ) );
        ASSERT_TRUE( RectIs( form, "ContentDown", 100, 750, 200, 200 ) );
        ASSERT_TRUE( RectIs( form, "ContentUser", 50, 950, 300, 300 ) );
        ASSERT_TRUE( RectIs( form, "ContentUp", 100, 1200, 200, 200 ) );

        // the box is resized: the content follows
        form.GetWidget( "BoxFit" )->SetProperty( "Size", "0,800 0,400" );
        context->FlushChanges();
        ASSERT_TRUE( RectIs( form, "ContentFit", 200, 0, 400, 400 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: A render transform moves and scales the widget and what is in it about the pivot, after the layout" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* centred = AddWidget( *root, "Panel", "Centred", "0,100 0,50", "0,100 0,40" );
        AddProperty( *centred, "RenderTransform", "20,10,2,2,0,0" );
        AddWidget( *centred, "Panel", "CentredChild", "0,0 0,0", "0,50 0,20" );
        CORE::CDataNode* cornered = AddWidget( *root, "Panel", "Cornered", "0,100 0,150", "0,100 0,40" );
        AddProperty( *cornered, "RenderTransform", "20,10,2,2,0,0" );
        AddProperty( *cornered, "RenderPivot", "0,0" );
        CORE::CDataNode* rotated = AddWidget( *root, "Panel", "Rotated", "0,0 0,250", "0,60 0,60" );
        AddProperty( *rotated, "RenderTransform", "0,0,1,1,0,45" );
        CORE::CDataNode* plain = AddWidget( *root, "Panel", "Plain", "0,300 0,250", "0,60 0,60" );
        AddProperty( *plain, "RenderTransform", "0,0,1,1,0,0" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );
        // about the middle (150,70): x = 150 + 2 * ( 100 - 150 ) + 20
        ASSERT_TRUE( RectIs( form, "Centred", 70, 40, 200, 80 ) );
        ASSERT_TRUE( RectIs( form, "CentredChild", 70, 40, 100, 40 ) );
        ASSERT_TRUE( RectIs( form, "Cornered", 120, 160, 200, 80 ) );
        // a rotation is not drawn: the rectangle stays as laid out, and so does one without a transform
        ASSERT_TRUE( RectIs( form, "Rotated", 0, 250, 60, 60 ) );
        ASSERT_TRUE( RectIs( form, "Plain", 300, 250, 60, 60 ) );

        // the layout is not accumulated: laying out again gives the same
        form.GetWidget( "Centred" )->SetProperty( "RenderTransform", "0,0,1,1,0,0" );
        context->FlushChanges();
        ASSERT_TRUE( RectIs( form, "Centred", 100, 50, 100, 40 ) );
        ASSERT_TRUE( RectIs( form, "CentredChild", 100, 50, 50, 20 ) );
        form.GetWidget( "Centred" )->SetProperty( "RenderTransform", "20,10,2,2,0,0" );
        context->FlushChanges();
        ASSERT_TRUE( RectIs( form, "Centred", 70, 40, 200, 80 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: Event bindings of a layout call the registered handler with the arguments, once per event of the widget itself" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );

        // the text of a binding
        TString eventName, handlerName;
        TString::StringVector arguments;
        ASSERT_TRUE( GUI::CUiEventBindings::ParseBinding( "Clicked=OnOk", eventName, handlerName, arguments ) );
        ASSERT_TRUE( "Clicked" == eventName && "OnOk" == handlerName && arguments.empty() );
        ASSERT_TRUE( GUI::CUiEventBindings::ParseBinding( "  MouseEnter = Save( one , 'a,b' , \"c d\" , 3 )  ", eventName, handlerName, arguments ) );
        ASSERT_TRUE( "MouseEnter" == eventName && "Save" == handlerName && 4 == arguments.size() );
        ASSERT_TRUE( "one" == arguments[ 0 ] && "a,b" == arguments[ 1 ] && "c d" == arguments[ 2 ] && "3" == arguments[ 3 ] );
        ASSERT_TRUE( GUI::CUiEventBindings::ParseBinding( "Clicked=Nothing()", eventName, handlerName, arguments ) && arguments.empty() );
        ASSERT_FALSE( GUI::CUiEventBindings::ParseBinding( "Clicked", eventName, handlerName, arguments ) );
        ASSERT_FALSE( GUI::CUiEventBindings::ParseBinding( "=OnOk", eventName, handlerName, arguments ) );
        ASSERT_FALSE( GUI::CUiEventBindings::ParseBinding( "Clicked=", eventName, handlerName, arguments ) );
        ASSERT_FALSE( GUI::CUiEventBindings::ParseBinding( "Clicked=OnOk(1,2", eventName, handlerName, arguments ) );
        ASSERT_TRUE( &GUI::CWidget::ActivatedEvent == GUI::CUiEventBindings::FindEvent( "Clicked" ) && &GUI::CWidget::ActivatedEvent == GUI::CUiEventBindings::FindEvent( "Activated" ) );
        ASSERT_TRUE( &GUI::CWidget::MouseFocusReceivedEvent == GUI::CUiEventBindings::FindEvent( "MouseEnter" ) && &GUI::CWidget::MouseFocusLostEvent == GUI::CUiEventBindings::FindEvent( "MouseLeave" ) );
        ASSERT_TRUE( GUCEF_NULL == GUI::CUiEventBindings::FindEvent( "Exploded" ) );

        CRecordingHandler okHandler;
        CRecordingHandler hoverHandler;
        GUI::CUiEventBindings bindings;
        ASSERT_FALSE( bindings.RegisterHandler( "", &okHandler ) || bindings.RegisterHandler( "OnOk", GUCEF_NULL ) );
        ASSERT_TRUE( bindings.RegisterHandler( "OnOk", &okHandler ) && bindings.RegisterHandler( "OnHover", &hoverHandler ) );
        ASSERT_TRUE( bindings.HasHandler( "OnOk" ) && !bindings.HasHandler( "Missing" ) );

        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* ok = AddWidget( *root, "Button", "Ok", "0,10 0,10", "0,100 0,30" );
        AddProperty( *ok, "Bindings", "Clicked=OnOk(save, 'a,b', 3)\nMouseEnter=OnHover\nClicked=Missing\nSomething wrong\nExploded=OnOk" );

        GUI::CForm form( context );
        form.SetEventBindings( &bindings );
        ASSERT_TRUE( &bindings == form.GetEventBindings() );
        ASSERT_TRUE( Build( form, context, layout ) );
        // the three that can be bound; the entry that is no binding and the unknown event are reported and left out
        ASSERT_TRUE( 3 == bindings.GetBindingCount() );
        TString::StringVector missing;
        bindings.FindUnregisteredHandlers( *form.GetRootWidget(), missing );
        ASSERT_TRUE( 1 == missing.size() && "Missing" == missing[ 0 ] );

        // the pointer moves onto the button
        context->InjectMouseMove( 300, 200 );
        ASSERT_TRUE( 0 == hoverHandler.GetCalls() );
        context->InjectMouseMove( 50, 25 );
        ASSERT_TRUE( 1 == hoverHandler.GetCalls() && "MouseEnter" == hoverHandler.GetLastEvent() && "OnHover" == hoverHandler.GetLastHandler() );
        ASSERT_TRUE( hoverHandler.GetLastSource() == form.GetWidget( "Ok" ) && hoverHandler.GetLastArguments().empty() );

        // the click: the handler gets the arguments, the one that is not registered is skipped
        ASSERT_TRUE( 0 == okHandler.GetCalls() );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 1 == okHandler.GetCalls() && "Clicked" == okHandler.GetLastEvent() && "OnOk" == okHandler.GetLastHandler() );
        ASSERT_TRUE( 3 == okHandler.GetLastArguments().size() && "save" == okHandler.GetLastArguments()[ 0 ] && "a,b" == okHandler.GetLastArguments()[ 1 ] && "3" == okHandler.GetLastArguments()[ 2 ] );
        ASSERT_TRUE( okHandler.GetLastSource() == form.GetWidget( "Ok" ) );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 2 == okHandler.GetCalls() );

        // a handler that is unregistered is not called
        ASSERT_TRUE( 1 == bindings.UnregisterHandler( &okHandler ) && !bindings.HasHandler( "OnOk" ) );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 2 == okHandler.GetCalls() );
        ASSERT_TRUE( bindings.RegisterHandler( "OnOk", &okHandler ) && bindings.UnregisterHandler( "OnOk" ) && !bindings.UnregisterHandler( "OnOk" ) );

        // the widget goes away: its bindings go with it
        context->DestroyWidget( form.GetWidget( "Ok" ) );
        ASSERT_TRUE( 0 == bindings.GetBindingCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: A box with CornerRadii is one vector drawing of round corners, scaled by the canvas, and a square box stays plain rectangles" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( context->HasVectorDrawing( GUI::CRoundedBoxDrawing::GetDrawingName() ) );

        Float32 radii[ 4 ];
        ASSERT_TRUE( GUI::CRoundedBoxDrawing::ParseRadii( "12", radii ) );
        ASSERT_TRUE( Near( 12.0f, radii[ 0 ] ) && Near( 12.0f, radii[ 1 ] ) && Near( 12.0f, radii[ 2 ] ) && Near( 12.0f, radii[ 3 ] ) );
        ASSERT_TRUE( GUI::CRoundedBoxDrawing::ParseRadii( "1,2,3,4", radii ) );
        ASSERT_TRUE( Near( 1.0f, radii[ 0 ] ) && Near( 2.0f, radii[ 1 ] ) && Near( 3.0f, radii[ 2 ] ) && Near( 4.0f, radii[ 3 ] ) );
        ASSERT_FALSE( GUI::CRoundedBoxDrawing::ParseRadii( "", radii ) );
        ASSERT_TRUE( Near( 0.0f, radii[ 0 ] ) && Near( 0.0f, radii[ 3 ] ) );

        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* round = AddWidget( *root, "Panel", "Round", "0,10 0,10", "0,100 0,60" );
        AddProperty( *round, "BackgroundColour", "200,0,0,255" );
        AddProperty( *round, "BorderColour", "0,0,255,255" );
        AddProperty( *round, "BorderWidth", "2" );
        AddProperty( *round, "CornerRadii", "12" );
        CORE::CDataNode* square = AddWidget( *root, "Panel", "Square", "0,10 0,100", "0,100 0,60" );
        AddProperty( *square, "BackgroundColour", "200,0,0,255" );
        AddProperty( *square, "BorderColour", "0,0,255,255" );
        CORE::CDataNode* canvas = AddWidget( *root, "ScaledCanvas", "Canvas", "0,200 0,0", "0,200 0,200" );
        AddProperty( *canvas, "ScaleMode", "Constant" );
        AddProperty( *canvas, "ScaleFactor", "0.5" );
        CORE::CDataNode* scaled = AddWidget( *canvas, "Panel", "ScaledRound", "0,0 0,0", "0,100 0,60" );
        AddProperty( *scaled, "BackgroundColour", "200,0,0,255" );
        AddProperty( *scaled, "BorderColour", "0,0,255,255" );
        AddProperty( *scaled, "BorderWidth", "4" );
        AddProperty( *scaled, "CornerRadii", "12,8,12,8" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );

        TCommands commands = PaintCommands( context, form.GetWidget( "Round" ) );
        ASSERT_TRUE( 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_VECTOR ) && 0 == CountCommands( commands, GUI::CDrawSurface::COMMAND_FILLRECT ) && 0 == CountCommands( commands, GUI::CDrawSurface::COMMAND_STROKERECT ) );
        const GUI::CDrawSurface::TCommand* vector = GUCEF_NULL;
        for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
            if ( commands[ i ].type == GUI::CDrawSurface::COMMAND_VECTOR )
                vector = &commands[ i ];
        ASSERT_TRUE( GUCEF_NULL != vector && GUI::CRoundedBoxDrawing::GetDrawingName() == vector->image && 100 == vector->rect.width && 60 == vector->rect.height );
        ASSERT_TRUE( vector->text.HasSubstr( "rtl=12" ) >= 0 && vector->text.HasSubstr( "rbr=12" ) >= 0 && vector->text.HasSubstr( "outlineWidth=2" ) >= 0 );

        // the mesh has no vertex in the corner: it is round
        VECTORGFX::TTessellatedMeshNoLockPtr mesh = context->GetVectorMesh( vector->image, vector->text, GUI::CDrawSurface::VECTORFIT_UNITS, 100, 60 );
        ASSERT_TRUE( !mesh.IsNULL() && mesh->GetTriangleCount() > 0 );
        if ( !mesh.IsNULL() )
        {
            Float32 minX = 0.0f, minY = 0.0f, maxX = 0.0f, maxY = 0.0f;
            ASSERT_TRUE( mesh->GetBounds( minX, minY, maxX, maxY ) && minX > -1.5f && minY > -1.5f && maxX < 101.5f && maxY < 61.5f && maxX > 98.0f && maxY > 58.0f );
            const Float32 nearest = NearestToOriginSquared( mesh );
            // the midpoint of an arc of 12 is 12 * ( sqrt( 2 ) - 1 ) = 4.97 from the corner
            ASSERT_TRUE( nearest > 9.0f );
        }

        // the same box with square corners has a vertex in the corner
        const TString squareParameters = GUI::CRoundedBoxDrawing::MakeParameters( "0", GUI::CColour( 200, 0, 0, 255 ), GUI::CColour( 0, 0, 255, 255 ), 2, 1.0f );
        VECTORGFX::TTessellatedMeshNoLockPtr squareMesh = context->GetVectorMesh( vector->image, "width=100;height=60;" + squareParameters, GUI::CDrawSurface::VECTORFIT_UNITS, 100, 60 );
        ASSERT_TRUE( !squareMesh.IsNULL() && squareMesh->GetTriangleCount() > 0 );
        if ( !squareMesh.IsNULL() )
        {
            const Float32 nearest = NearestToOriginSquared( squareMesh );
            ASSERT_TRUE( nearest < 2.25f );
        }

        // no radii: the plain rectangles
        commands = PaintCommands( context, form.GetWidget( "Square" ) );
        ASSERT_TRUE( 0 == CountCommands( commands, GUI::CDrawSurface::COMMAND_VECTOR ) && 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_FILLRECT ) && 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_STROKERECT ) );

        // in a canvas at half the size the radii are halved per corner and the outline of 4 is 2
        commands = PaintCommands( context, form.GetWidget( "ScaledRound" ) );
        vector = GUCEF_NULL;
        for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
            if ( commands[ i ].type == GUI::CDrawSurface::COMMAND_VECTOR )
                vector = &commands[ i ];
        ASSERT_TRUE( GUCEF_NULL != vector && vector->text.HasSubstr( "rtl=6" ) >= 0 && vector->text.HasSubstr( "rtr=4" ) >= 0 && vector->text.HasSubstr( "outlineWidth=2" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: A button with CornerRadii or a border of the layout is drawn as the round box or the frame it describes, a plain coloured button stays a rectangle" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );

        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* plain = AddWidget( *root, "Button", "Plain", "0,10 0,10", "0,100 0,40" );
        AddProperty( *plain, "BackgroundColour", "200,0,0,255" );
        CORE::CDataNode* round = AddWidget( *root, "Button", "Round", "0,10 0,60", "0,100 0,40" );
        AddProperty( *round, "BackgroundColour", "200,0,0,255" );
        AddProperty( *round, "CornerRadii", "8" );
        CORE::CDataNode* frame = AddWidget( *root, "Button", "Frame", "0,10 0,110", "0,100 0,40" );
        AddProperty( *frame, "BorderColour", "0,0,255,255" );
        AddProperty( *frame, "BorderWidth", "10" );
        AddProperty( *frame, "CornerRadii", "8" );
        CORE::CDataNode* squareFrame = AddWidget( *root, "Button", "SquareFrame", "0,10 0,160", "0,100 0,40" );
        AddProperty( *squareFrame, "BorderColour", "0,0,255,255" );
        AddProperty( *squareFrame, "BorderWidth", "3" );

        // the border and the corners are properties of a button
        GUI::CFormLayout::TStringVector problems;
        ASSERT_TRUE( GUI::CFormLayout::Validate( *GUI::CFormLayout::FindLayoutRoot( layout ), problems ) );
        ASSERT_TRUE( problems.empty() );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );

        // no text, so the drawing of the box is all there is
        TCommands commands = PaintCommands( context, form.GetWidget( "Plain" ) );
        ASSERT_TRUE( 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_FILLRECT ) && 0 == CountCommands( commands, GUI::CDrawSurface::COMMAND_VECTOR ) );

        commands = PaintCommands( context, form.GetWidget( "Round" ) );
        ASSERT_TRUE( 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_VECTOR ) && 0 == CountCommands( commands, GUI::CDrawSurface::COMMAND_FILLRECT ) );

        // a frame has an outline and no fill, and the state colours of a button do not fill it
        commands = PaintCommands( context, form.GetWidget( "Frame" ) );
        const GUI::CDrawSurface::TCommand* vector = GUCEF_NULL;
        for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
            if ( commands[ i ].type == GUI::CDrawSurface::COMMAND_VECTOR )
                vector = &commands[ i ];
        ASSERT_TRUE( 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_VECTOR ) && 0 == CountCommands( commands, GUI::CDrawSurface::COMMAND_FILLRECT ) );
        ASSERT_TRUE( GUCEF_NULL != vector && vector->text.HasSubstr( "outlineWidth=10" ) >= 0 && vector->text.HasSubstr( "rtl=8" ) >= 0 );

        commands = PaintCommands( context, form.GetWidget( "SquareFrame" ) );
        ASSERT_TRUE( 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_STROKERECT ) && 0 == CountCommands( commands, GUI::CDrawSurface::COMMAND_FILLRECT ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: A frame button with a see-through background of the layout keeps the face the theme gives a button out of its centre" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        CORE::CDataNode theme;
        GUI::BuildDarkTheme( theme, "Test" );
        context->SetTheme( theme );

        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* frame = AddWidget( *root, "Button", "Frame", "0,10 0,10", "0,100 0,40" );
        AddProperty( *frame, "BackgroundColour", "0,0,0,0" );
        AddProperty( *frame, "BorderColour", "0,0,255,255" );
        AddProperty( *frame, "BorderWidth", "3" );
        CORE::CDataNode* round = AddWidget( *root, "Button", "RoundFrame", "0,10 0,60", "0,100 0,40" );
        AddProperty( *round, "BackgroundColour", "0,0,0,0" );
        AddProperty( *round, "BorderColour", "0,0,255,255" );
        AddProperty( *round, "BorderWidth", "10" );
        AddProperty( *round, "CornerRadii", "8" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );

        TCommands commands = PaintCommands( context, form.GetWidget( "Frame" ) );
        ASSERT_TRUE( 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_STROKERECT ) && 0 == CountCommands( commands, GUI::CDrawSurface::COMMAND_FILLRECT ) );
        commands = PaintCommands( context, form.GetWidget( "RoundFrame" ) );
        ASSERT_TRUE( 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_VECTOR ) && 0 == CountCommands( commands, GUI::CDrawSurface::COMMAND_FILLRECT ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: The row spans of a pie follow the edges of the pie" )
    try
    {
        GUCEF::vector< Float32 > spans;
        // the right half, from straight up clockwise to straight down, around the middle (50,50) of a row 100 wide
        GUI::CImageFill::ComputeRowSpans( 100.0f, 25.0f, 50.0f, 50.0f, 0.0f, 0.5f, spans );
        ASSERT_TRUE( 2 == spans.size() && Near( 50.0f, spans[ 0 ] ) && Near( 100.0f, spans[ 1 ] ) );
        GUI::CImageFill::ComputeRowSpans( 100.0f, 75.0f, 50.0f, 50.0f, 0.0f, 0.5f, spans );
        ASSERT_TRUE( 2 == spans.size() && Near( 50.0f, spans[ 0 ] ) && Near( 100.0f, spans[ 1 ] ) );
        GUI::CImageFill::ComputeRowSpans( 100.0f, 50.0f, 50.0f, 50.0f, 0.0f, 0.5f, spans );
        ASSERT_TRUE( 2 == spans.size() && Near( 50.0f, spans[ 0 ] ) && Near( 100.0f, spans[ 1 ] ) );
        // the quarter from up to right: only above the middle
        GUI::CImageFill::ComputeRowSpans( 100.0f, 25.0f, 50.0f, 50.0f, 0.0f, 0.25f, spans );
        ASSERT_TRUE( 2 == spans.size() && Near( 50.0f, spans[ 0 ] ) && Near( 100.0f, spans[ 1 ] ) );
        GUI::CImageFill::ComputeRowSpans( 100.0f, 75.0f, 50.0f, 50.0f, 0.0f, 0.25f, spans );
        ASSERT_TRUE( spans.empty() );
        // a part of a turn that is a bit over an eighth from up: the edge of the pie crosses the row
        GUI::CImageFill::ComputeRowSpans( 100.0f, 25.0f, 50.0f, 50.0f, 0.0f, 0.125f, spans );
        ASSERT_TRUE( 2 == spans.size() && Near( 50.0f, spans[ 0 ] ) && Near( 75.0f, spans[ 1 ] ) );
        // a whole turn and no turn
        GUI::CImageFill::ComputeRowSpans( 100.0f, 10.0f, 50.0f, 50.0f, 0.3f, 1.0f, spans );
        ASSERT_TRUE( 2 == spans.size() && Near( 0.0f, spans[ 0 ] ) && Near( 100.0f, spans[ 1 ] ) );
        GUI::CImageFill::ComputeRowSpans( 100.0f, 10.0f, 50.0f, 50.0f, 0.3f, 0.0f, spans );
        ASSERT_TRUE( spans.empty() );
        ASSERT_TRUE( GUI::CImageFill::METHOD_RADIAL180 == GUI::CImageFill::ParseMethod( "Radial180" ) && GUI::CImageFill::METHOD_NONE == GUI::CImageFill::ParseMethod( "Sideways" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: An image frame fills a part of its picture by the amount, from the origin, horizontally, vertically and as a pie" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        GUI::CForm form( context );
        ASSERT_TRUE( BuildPicture( form, context, "FillMethod", "Horizontal", "FillAmount", "0.4" ) );
        GUI::CWidget* picture = form.GetWidget( "Picture" );
        ASSERT_TRUE( GUCEF_NULL != picture );

        // 40 percent from the left
        TCommands commands = PaintCommands( context, picture );
        ASSERT_TRUE( 1 == commands.size() && GUI::CDrawSurface::COMMAND_IMAGE == commands[ 0 ].type );
        ASSERT_TRUE( GUI::CRect( 0, 0, 26, 64 ) == commands[ 0 ].rect && GUI::CRect( 0, 0, 26, 64 ) == commands[ 0 ].source );
        // from the right
        picture->SetProperty( "FillOrigin", "Right" );
        commands = PaintCommands( context, picture );
        ASSERT_TRUE( 1 == commands.size() && GUI::CRect( 38, 0, 26, 64 ) == commands[ 0 ].rect && GUI::CRect( 38, 0, 26, 64 ) == commands[ 0 ].source );
        // nothing and everything
        picture->SetProperty( "FillAmount", "0" );
        ASSERT_TRUE( 0 == CountCommands( PaintCommands( context, picture ), GUI::CDrawSurface::COMMAND_IMAGE ) );
        picture->SetProperty( "FillAmount", "1" );
        commands = PaintCommands( context, picture );
        ASSERT_TRUE( 1 == commands.size() && GUI::CRect( 0, 0, 64, 64 ) == commands[ 0 ].rect );

        // vertical: from the bottom, or from the top
        picture->SetProperty( "FillMethod", "Vertical" );
        picture->SetProperty( "FillAmount", "0.5" );
        picture->SetProperty( "FillOrigin", "Bottom" );
        commands = PaintCommands( context, picture );
        ASSERT_TRUE( 1 == commands.size() && GUI::CRect( 0, 32, 64, 32 ) == commands[ 0 ].rect && GUI::CRect( 0, 32, 64, 32 ) == commands[ 0 ].source );
        picture->SetProperty( "FillOrigin", "Top" );
        commands = PaintCommands( context, picture );
        ASSERT_TRUE( 1 == commands.size() && GUI::CRect( 0, 0, 64, 32 ) == commands[ 0 ].rect );

        // a pie of a full turn from the bottom, half way: the left half going clockwise from the bottom
        picture->SetProperty( "FillMethod", "Radial360" );
        picture->SetProperty( "FillOrigin", "Bottom" );
        commands = PaintCommands( context, picture );
        ASSERT_TRUE( AllImageCommandsInside( commands, 0, 0, 33, 64 ) );
        ASSERT_TRUE( CoveredArea( commands ) > 2048 - 140 && CoveredArea( commands ) < 2048 + 140 );
        // a quarter turn: the lower left
        picture->SetProperty( "FillAmount", "0.25" );
        commands = PaintCommands( context, picture );
        ASSERT_TRUE( AllImageCommandsInside( commands, 0, 31, 33, 64 ) );
        ASSERT_TRUE( CoveredArea( commands ) > 1024 - 100 && CoveredArea( commands ) < 1024 + 100 );
        // counter clockwise from the bottom: the lower right
        picture->SetProperty( "FillClockwise", "false" );
        commands = PaintCommands( context, picture );
        ASSERT_TRUE( AllImageCommandsInside( commands, 31, 31, 64, 64 ) );
        ASSERT_TRUE( CoveredArea( commands ) > 1024 - 100 && CoveredArea( commands ) < 1024 + 100 );
        picture->SetProperty( "FillClockwise", "true" );

        // the pie of a corner: half of a quarter turn is a triangle that is half of the picture
        picture->SetProperty( "FillMethod", "Radial90" );
        picture->SetProperty( "FillOrigin", "BottomLeft" );
        picture->SetProperty( "FillAmount", "0.5" );
        commands = PaintCommands( context, picture );
        ASSERT_TRUE( CoveredArea( commands ) > 2048 - 140 && CoveredArea( commands ) < 2048 + 140 );
        ASSERT_TRUE( commands.size() > 10 );
        // every strip carries its part of the picture
        bool sourcesMatch = true;
        for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
            if ( commands[ i ].rect.width != commands[ i ].source.width || commands[ i ].rect.height != commands[ i ].source.height )
                sourcesMatch = false;
        ASSERT_TRUE( sourcesMatch );

        // half a turn around the bottom edge
        picture->SetProperty( "FillMethod", "Radial180" );
        picture->SetProperty( "FillOrigin", "Bottom" );
        picture->SetProperty( "FillAmount", "1" );
        commands = PaintCommands( context, picture );
        ASSERT_TRUE( 1 == commands.size() && GUI::CRect( 0, 0, 64, 64 ) == commands[ 0 ].rect );
        // a quarter of the half turn that starts at the left: the left half of the picture
        picture->SetProperty( "FillAmount", "0.5" );
        commands = PaintCommands( context, picture );
        ASSERT_TRUE( AllImageCommandsInside( commands, 0, 0, 33, 64 ) );
        ASSERT_TRUE( CoveredArea( commands ) > 2048 - 140 && CoveredArea( commands ) < 2048 + 140 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: An image frame tiles its picture at its own size and the progress bar cuts its bar picture by the value" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( context->RegisterImage( "Tile", MakeSolidImage( 32, 32, 0, 255, 0, 255 ) ) );
        ASSERT_TRUE( context->RegisterImage( "Dot", MakeSolidImage( 1, 1, 0, 255, 0, 255 ) ) );

        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* tiled = AddWidget( *root, "ImageFrame", "Tiled", "0,0 0,0", "0,100 0,50" );
        AddProperty( *tiled, "Image", "Tile" );
        AddProperty( *tiled, "ScaleMode", "Tile" );
        CORE::CDataNode* dots = AddWidget( *root, "ImageFrame", "Dots", "0,0 0,100", "0,100 0,50" );
        AddProperty( *dots, "Image", "Dot" );
        AddProperty( *dots, "ScaleMode", "Tile" );
        CORE::CDataNode* bar = AddWidget( *root, "ProgressBar", "Bar", "0,0 0,200", "0,64 0,16" );
        AddProperty( *bar, "BarImage", "Tile" );
        AddProperty( *bar, "FillMethod", "Horizontal" );
        AddProperty( *bar, "Value", "25" );
        CORE::CDataNode* stretched = AddWidget( *root, "ProgressBar", "Stretched", "0,0 0,250", "0,64 0,16" );
        AddProperty( *stretched, "BarImage", "Tile" );
        AddProperty( *stretched, "Value", "25" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );

        // 4 columns and 2 rows, the last of each cut off at the edge
        TCommands commands = PaintCommands( context, form.GetWidget( "Tiled" ) );
        ASSERT_TRUE( 8 == CountCommands( commands, GUI::CDrawSurface::COMMAND_IMAGE ) && 100 * 50 == CoveredArea( commands ) );
        bool narrowFound = false, shortFound = false;
        for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
        {
            if ( commands[ i ].rect.left == 96 && commands[ i ].rect.width == 4 && commands[ i ].source.width == 4 )
                narrowFound = true;
            if ( commands[ i ].rect.top == 32 && commands[ i ].rect.height == 18 && commands[ i ].source.height == 18 )
                shortFound = true;
        }
        ASSERT_TRUE( narrowFound && shortFound );

        // too many tiles: the picture is stretched instead of a command per pixel
        commands = PaintCommands( context, form.GetWidget( "Dots" ) );
        ASSERT_TRUE( 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_IMAGE ) && 100 * 50 == CoveredArea( commands ) );

        // the bar: a quarter of the width, cut from the picture
        commands = PaintCommands( context, form.GetWidget( "Bar" ) );
        ASSERT_TRUE( 1 == CountCommands( commands, GUI::CDrawSurface::COMMAND_IMAGE ) );
        bool cut = false;
        for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
            if ( commands[ i ].type == GUI::CDrawSurface::COMMAND_IMAGE )
                cut = commands[ i ].rect.width == 16 && commands[ i ].source.width == 8 && commands[ i ].rect.left == 0;
        ASSERT_TRUE( cut );
        // without a fill method the picture is squeezed into the part that is done
        commands = PaintCommands( context, form.GetWidget( "Stretched" ) );
        cut = false;
        for ( UInt32 i=0; i<(UInt32)commands.size(); ++i )
            if ( commands[ i ].type == GUI::CDrawSurface::COMMAND_IMAGE )
                cut = commands[ i ].rect.width == 16 && commands[ i ].source.IsEmpty();
        ASSERT_TRUE( cut );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: The Font resources of a layout register a name with a size or a font file, and the new widgets and properties are known to the registry" )
    if ( !LoadFreeTypeFontPlugin() )
        GUCEF_TESTFW_SKIP( "the FreeType font plugin is not there" );
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateNullContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUI::CGuiGlobal::Instance()->MountData() );

        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* resources = layout.AddChild( "Resources" );
        CORE::CDataNode* sized = resources->AddChild( "Font" );
        sized->SetAttribute( "name", "Sized" );
        sized->SetAttribute( "file", GUI::CGuiGlobal::DefaultUiFontPath );
        sized->SetAttribute( "size", "20" );
        CORE::CDataNode* family = resources->AddChild( "Font" );
        family->SetAttribute( "name", "Family" );
        family->SetAttribute( "path", GUI::CGuiGlobal::DefaultUiFontPath );
        AddWidget( *root, "Panel", "Only" );

        GUI::CForm form( context );
        ASSERT_TRUE( form.LoadLayout( layout ) );
        // a name with a size is a bitmap font of that size, one without is a font file the widgets ask sizes of
        ASSERT_TRUE( !context->GetBitmapFont( "Sized" ).IsNULL() );
        ASSERT_FALSE( context->HasFontFile( "Sized" ) );
        ASSERT_TRUE( context->HasFontFile( "Family" ) && !context->GetBitmapFont( "Family", 24 ).IsNULL() );

        // a font of a size that cannot be made is reported
        CORE::CDataNode* missing = resources->AddChild( "Font" );
        missing->SetAttribute( "name", "Missing" );
        missing->SetAttribute( "file", "gucefGUI/fonts/NoSuchFont.ttf" );
        missing->SetAttribute( "size", "20" );
        ASSERT_FALSE( GUI::CFormLayout::ApplyResources( *context, layout ) );

        // the registry knows the types and the properties
        const GUI::CWidgetTypeRegistry& registry = GUI::CGuiGlobal::Instance()->GetWidgetTypeRegistry();
        ASSERT_TRUE( registry.IsRegistered( "ScaledCanvas" ) && registry.IsRegistered( "Overlay" ) && registry.IsRegistered( "SizeBox" ) && registry.IsRegistered( "ScaleBox" ) );
        ASSERT_TRUE( registry.IsA( "ScaledCanvas", "Panel" ) && GUCEF_NULL != registry.FindProperty( "Label", "SlotFill" ) && GUCEF_NULL != registry.FindProperty( "ImageFrame", "FillMethod" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LayoutAdditions: A layout with the additions is saved and read as a .guilayout.json file with the same result, and lints clean" )
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_WASM_EMSCRIPTEN )
    if ( !LoadLayoutCodecs() )
        GUCEF_TESTFW_SKIP( "codec plugins are not loaded at run time in this WebAssembly build" );
    #endif
    try
    {
        ASSERT_TRUE( LoadLayoutCodecs() );
        GUI::TGuiContextPtr contextPtr = CreateLayoutLintContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );

        CORE::CDataNode layout;
        CORE::CDataNode* root = StartLayout( layout );
        CORE::CDataNode* canvas = AddWidget( *root, "ScaledCanvas", "Canvas", "0,0 0,0", "0,400 0,300" );
        AddProperty( *canvas, "ReferenceSize", "800,600" );
        AddProperty( *canvas, "ScaleMode", "ScreenMatch" );
        AddProperty( *canvas, "Match", "0.5" );
        CORE::CDataNode* row = AddWidget( *canvas, "HBox", "Row", "0,20 0,20", "1,-40 0,60" );
        AddProperty( *row, "Spacing", "10" );
        CORE::CDataNode* left = AddWidget( *row, "Panel", "Left", GUCEF_NULL, "0,10 0,40" );
        AddProperty( *left, "SlotFill", "1" );
        AddProperty( *left, "SlotPadding", "4" );
        AddProperty( *left, "SlotVAlign", "Center" );
        AddProperty( *left, "CornerRadii", "6" );
        AddProperty( *left, "BackgroundColour", "40,60,90,255" );
        CORE::CDataNode* right = AddWidget( *row, "Panel", "Right", GUCEF_NULL, "0,10 0,40" );
        AddProperty( *right, "SlotFill", "2" );
        AddProperty( *right, "RenderTransform", "0,0,1,1,0,0" );
        CORE::CDataNode* button = AddWidget( *canvas, "Button", "Go", "0,20 0,120", "0,120 0,30" );
        AddProperty( *button, "Text", "Go" );
        AddProperty( *button, "Bindings", "Clicked=OnGo(1)\nMouseEnter=OnHover" );

        GUI::CForm form( context );
        ASSERT_TRUE( Build( form, context, layout ) );
        const GUI::CRect left0 = form.GetWidget( "Left" )->GetRect();
        const GUI::CRect right0 = form.GetWidget( "Right" )->GetRect();
        ASSERT_TRUE( left0.width > 0 && right0.width > left0.width );

        const TString path = TempPath( "gucefGUI_TestAdditions.guilayout.json" );
        ASSERT_TRUE( form.SaveLayout( path ) );
        GUI::CForm loaded( context );
        ASSERT_TRUE( loaded.LoadLayout( path ) && loaded.Show() );
        context->FlushChanges();
        ASSERT_TRUE( "1" == loaded.GetWidget( "Left" )->GetProperty( "SlotFill" ) && "6" == loaded.GetWidget( "Left" )->GetProperty( "CornerRadii" ) );
        ASSERT_TRUE( "Clicked=OnGo(1)\nMouseEnter=OnHover" == loaded.GetWidget( "Go" )->GetProperty( "Bindings" ) );
        ASSERT_TRUE( "800,600" == loaded.GetWidget( "Canvas" )->GetProperty( "ReferenceSize" ) );
        ASSERT_TRUE( RectIs( loaded, "Left", left0.left, left0.top, left0.width, left0.height ) && RectIs( loaded, "Right", right0.left, right0.top, right0.width, right0.height ) );
        CORE::DeleteFile( path );

        // the layout is clean for the lint: nothing overlaps, nothing is cut off
        GUI::CLayoutLint lint;
        GUI::TLayoutLintFindingVector findings;
        const UInt32 failures = lint.Run( *context, GUI::CLayoutLintOptions(), findings );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LayoutAdditions: lint: " << GUI::CLayoutLint::Report( findings, 20 ) );
        ASSERT_TRUE( 0 == failures );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

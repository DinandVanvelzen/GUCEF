/*
 *  AssetWorkbenchLib: the panel of the photobooth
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CFORMLAYOUT_H
#include "gucefGUI_CFormLayout.h"
#define GUCEF_GUI_CFORMLAYOUT_H
#endif /* GUCEF_GUI_CFORMLAYOUT_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CROUTEDEVENTDATA_H
#include "gucefGUI_CRoutedEventData.h"
#define GUCEF_GUI_CROUTEDEVENTDATA_H
#endif /* GUCEF_GUI_CROUTEDEVENTDATA_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H
#include "AssetWorkbenchLib_CPhotoboothAnimation.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHANIMATION_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H
#include "AssetWorkbenchLib_CPhotoTilePlan.h"
#define ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H
#endif /* ASSETWORKBENCHLIB_CPHOTOTILEPLAN_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#include "AssetWorkbenchLib_CPhotoBackgroundCompositor.h"
#define ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBACKGROUNDCOMPOSITOR_H ? */

#ifndef ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#define ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H ? */

#include "AssetWorkbenchLib_CPhotoboothForm.h"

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

const CORE::CEvent CPhotoboothForm::SettingsChangedEvent = "GUCEF::ASSETWORKBENCH::CPhotoboothForm::SettingsChangedEvent";
const CORE::CEvent CPhotoboothForm::FrameRequestedEvent = "GUCEF::ASSETWORKBENCH::CPhotoboothForm::FrameRequestedEvent";
const CORE::CEvent CPhotoboothForm::TakePictureRequestedEvent = "GUCEF::ASSETWORKBENCH::CPhotoboothForm::TakePictureRequestedEvent";
const CORE::CEvent CPhotoboothForm::CancelRequestedEvent = "GUCEF::ASSETWORKBENCH::CPhotoboothForm::CancelRequestedEvent";
const CORE::CEvent CPhotoboothForm::OpenFolderRequestedEvent = "GUCEF::ASSETWORKBENCH::CPhotoboothForm::OpenFolderRequestedEvent";
const CORE::CEvent CPhotoboothForm::ResultActivatedEvent = "GUCEF::ASSETWORKBENCH::CPhotoboothForm::ResultActivatedEvent";
const CORE::CString CPhotoboothForm::OpenFolderText = "Open photo output directory";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const SectionTitles[ CPhotoboothForm::SECTION_COUNT ] = { "Background", "Model and camera", "Lights", "Size", "Animation", "Files" };
const char* const SectionNames[ CPhotoboothForm::SECTION_COUNT ] = { "SectionBackground", "SectionCamera", "SectionLights", "SectionSize", "SectionAnimation", "SectionOutput" };
const char* const HeaderNames[ CPhotoboothForm::SECTION_COUNT ] = { "HeaderBackground", "HeaderCamera", "HeaderLights", "HeaderSize", "HeaderAnimation", "HeaderOutput" };

const UInt32 SizePresetCount = 6;
const UInt32 SizePresets[ SizePresetCount ] = { 512, 1024, 2048, 4096, 8192, 16384 };

const UInt32 CoverageCount = 4;
const Float32 Coverages[ CoverageCount ] = { -1.0f, 0.25f, 0.5f, 0.75f };

/** What is shown for an animated photo only, below the kind of motion */
const UInt32 AnimationRowCount = 6;
const char* const AnimationRows[ AnimationRowCount ] = { "FramesRow", "DirectionsRow", "SheetSizesRow", "SheetGupImg", "SheetAtlas", "SheetContact" };

const Int32 StatusLines = 4;

CORE::CString
RowSize( Int32 height )
{
    return "1,0 0," + CORE::Int32ToString( height );
}

CORE::CDataNode*
AddWidget( CORE::CDataNode& parent, const char* type, const CORE::CString& name, const CORE::CString& position, const CORE::CString& size )
{
    return GUI::CFormLayout::AddWidgetNode( parent, type, name, position, size );
}

void
Set( CORE::CDataNode* widget, GUI::EWidgetProperty property, const CORE::CString& value )
{
    if ( GUCEF_NULL != widget )
        GUI::CFormLayout::SetWidgetNodeProperty( *widget, property, value );
}

CORE::CDataNode*
AddBox( CORE::CDataNode& parent, const CORE::CString& name, const char* padding )
{
    CORE::CDataNode* box = AddWidget( parent, "VBox", name, "0,0 0,0", "1,0 0,0" );
    Set( box, GUI::EWidgetProperty_AutoHeight, "true" );
    Set( box, GUI::EWidgetProperty_Padding, padding );
    Set( box, GUI::EWidgetProperty_Spacing, "6" );
    return box;
}

CORE::CDataNode*
AddRow( CORE::CDataNode& parent, const CORE::CString& name )
{
    return AddWidget( parent, "Panel", name, "0,0 0,0", RowSize( 28 ) );
}

CORE::CDataNode*
AddButton( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& text, const CORE::CString& tooltip, const CORE::CString& position, const CORE::CString& size )
{
    CORE::CDataNode* button = AddWidget( parent, "Button", name, position, size );
    Set( button, GUI::EWidgetProperty_Text, text );
    Set( button, GUI::EWidgetProperty_Tooltip, tooltip );
    Set( button, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return button;
}

/** A row with a label at the left and a widget at the right */
CORE::CDataNode*
AddField( CORE::CDataNode& parent, const CORE::CString& row, const CORE::CString& label, const char* type, const CORE::CString& name, const CORE::CString& tooltip )
{
    CORE::CDataNode* panel = AddRow( parent, row );
    CORE::CDataNode* text = AddWidget( *panel, "Label", name + "Label", "0,0 0,0", "0.42,-4 1,0" );
    Set( text, GUI::EWidgetProperty_Text, label );
    Set( text, GUI::EWidgetProperty_VTextAlign, "Center" );
    Set( text, GUI::EWidgetProperty_Tooltip, label + ": " + tooltip );
    CORE::CDataNode* widget = AddWidget( *panel, type, name, "0.42,4 0,0", "0.58,-4 1,0" );
    if ( CORE::CString( type ) != "Panel" )
        Set( widget, GUI::EWidgetProperty_Tooltip, label + ": " + tooltip );
    return widget;
}

CORE::CDataNode*
AddCheck( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& text, const CORE::CString& tooltip )
{
    CORE::CDataNode* check = AddWidget( parent, "Checkbox", name, "0,0 0,0", RowSize( 28 ) );
    Set( check, GUI::EWidgetProperty_Text, text );
    Set( check, GUI::EWidgetProperty_Tooltip, text + ": " + tooltip );
    Set( check, GUI::EWidgetProperty_TextOverflow, "Ellipsis" );
    return check;
}

CORE::CDataNode*
AddSpinner( CORE::CDataNode& parent, const CORE::CString& name, const CORE::CString& label, const char* minimum, const char* maximum, const char* step, const char* decimals, const CORE::CString& tooltip )
{
    CORE::CDataNode* spinner = AddField( parent, name + "Row", label, "Spinner", name, tooltip + ". Click the sides or turn the wheel; the right button takes ten steps" );
    Set( spinner, GUI::EWidgetProperty_Min, minimum );
    Set( spinner, GUI::EWidgetProperty_Max, maximum );
    Set( spinner, GUI::EWidgetProperty_Step, step );
    Set( spinner, GUI::EWidgetProperty_Decimals, decimals );
    return spinner;
}

bool
ParseSide( const CORE::CString& text, UInt32 maximum, UInt32& side )
{
    const CORE::CString trimmed = text.Trim( true ).Trim( false );
    if ( trimmed.IsNULLOrEmpty() || trimmed.Length() > 6 )
        return false;
    for ( UInt32 i=0; i<trimmed.Length(); ++i )
        if ( trimmed[ i ] < '0' || trimmed[ i ] > '9' )
            return false;
    const UInt32 value = CORE::StringToUInt32( trimmed, 0 );
    if ( value < 1 || value > maximum )
        return false;
    side = value;
    return true;
}

GUI::CColour
ColourOfSettings( const CPhotoboothSettings& settings )
{
    UInt8 channels[ 3 ];
    for ( UInt32 i=0; i<3; ++i )
        channels[ i ] = (UInt8) ( settings.backgroundColour[ i ] * 255.0f + 0.5f );
    return GUI::CColour( channels[ 0 ], channels[ 1 ], channels[ 2 ], 255 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CPhotoboothForm::RegisterEvents( void )
{GUCEF_TRACE;

    SettingsChangedEvent.Initialize();
    FrameRequestedEvent.Initialize();
    TakePictureRequestedEvent.Initialize();
    CancelRequestedEvent.Initialize();
    OpenFolderRequestedEvent.Initialize();
    ResultActivatedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CPhotoboothForm::CPhotoboothForm( GUI::CIGUIContext* context )
    : GUI::CFormEx( context )
    , m_settings()
    , m_colourField( GUCEF_NULL )
    , m_imageField( GUCEF_NULL )
    , m_folderField( GUCEF_NULL )
    , m_lightRigForm( GUCEF_NULL )
    , m_cookTargets()
    , m_defaultFolder()
    , m_status()
    , m_orthoHeight( 1.0f )
    , m_aspect( 1.0f )
    , m_progress( 0.0f )
    , m_lockAspect( true )
    , m_busy( false )
    , m_showing( false )
    , m_fontLineHeight( 0 )
{GUCEF_TRACE;

    RegisterEvents();
    for ( UInt32 i=0; i<(UInt32) SECTION_COUNT; ++i )
        m_expanded[ i ] = SECTION_BACKGROUND == i || SECTION_SIZE == i;
}

/*-------------------------------------------------------------------------*/

CPhotoboothForm::~CPhotoboothForm()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_colourField;
    GUCEF_DELETE m_imageField;
    GUCEF_DELETE m_folderField;
    GUCEF_DELETE m_lightRigForm;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothForm::Build( GUI::CWidget* placeholder )
{GUCEF_TRACE;

    if ( GUCEF_NULL == placeholder )
        return false;
    SetContext( placeholder->GetContext() );
    SetParent( placeholder );

    CORE::CDataNode layout;
    GUI::CFormLayout::InitLayout( layout );
    CORE::CDataNode* root = AddWidget( layout, "Panel", "Photobooth", "0,0 0,0", "1,0 1,0" );
    CORE::CDataNode* sections = AddWidget( *root, "ScrollPanel", "Sections", "0,0 0,0", "1,0 0.5,0" );
    CORE::CDataNode* content = AddBox( *sections, "Content", "8" );
    CORE::CDataNode* bodies[ SECTION_COUNT ];
    for ( UInt32 i=0; i<(UInt32) SECTION_COUNT; ++i )
    {
        AddButton( *content, HeaderNames[ i ], SectionTitles[ i ], CORE::CString( SectionTitles[ i ] ) + ": open or fold the group", "0,0 0,0", RowSize( 28 ) );
        bodies[ i ] = AddBox( *content, SectionNames[ i ], "2" );
    }

    CORE::CDataNode* widget = AddField( *bodies[ SECTION_BACKGROUND ], "BackgroundTypeRow", "Type", "Combobox", "BackgroundType", "a colour or a picture behind the model" );
    Set( widget, GUI::EWidgetProperty_Items, "Colour\nPicture" );
    AddField( *bodies[ SECTION_BACKGROUND ], "ColourRow", "Colour", "Panel", "ColourHolder", "the background colour; with a picture, the colour of what it leaves uncovered" );
    AddCheck( *bodies[ SECTION_BACKGROUND ], "Transparent", "Transparent background", "the photo has alpha: only the model is in it" );
    AddField( *bodies[ SECTION_BACKGROUND ], "ImageRow", "Picture", "Panel", "ImageHolder", "the picture behind the model" );
    widget = AddField( *bodies[ SECTION_BACKGROUND ], "FitRow", "Fit", "Combobox", "Fit", "how the picture is placed in the photo" );
    Set( widget, GUI::EWidgetProperty_Items, "Fit inside\nFill\nStretch\nCentre" );

    CORE::CDataNode* camera = bodies[ SECTION_CAMERA ];
    widget = AddField( *camera, "ProjectionRow", "Projection", "Combobox", "Projection", "perspective, or orthographic as sprites often want" );
    Set( widget, GUI::EWidgetProperty_Items, "Perspective\nOrthographic" );
    AddSpinner( *camera, "FieldOfView", "Field of view", "5", "120", "1", "0", "the vertical angle of the camera in degrees" );
    AddSpinner( *camera, "OrthoHeight", "View height", "0.001", "100000", "0.1", "3", "the height of what the orthographic camera sees, in the units of the model" );
    const char* const axes[ 3 ] = { "X", "Y", "Z" };
    for ( UInt32 i=0; i<3; ++i )
        AddSpinner( *camera, CORE::CString( "Rotation" ) + axes[ i ], CORE::CString( "Turn " ) + axes[ i ], "-180", "180", "5", "0", CORE::CString( "turns the model about the " ) + axes[ i ] + " axis, in degrees" );
    for ( UInt32 i=0; i<3; ++i )
        AddSpinner( *camera, CORE::CString( "Offset" ) + axes[ i ], CORE::CString( "Move " ) + axes[ i ], "-20", "20", "0.05", "2", CORE::CString( "moves the model along the " ) + axes[ i ] + " axis, in radii of the model" );
    AddSpinner( *camera, "Scale", "Scale", "0.05", "20", "0.05", "2", "the size of the model in the photo" );
    CORE::CDataNode* row = AddRow( *camera, "CameraButtonRow" );
    AddButton( *row, "Frame", "Frame model", "Frame model: looks at the whole model from the angles of the camera (F in the view)", "0,0 0,0", "0.5,-4 1,0" );
    AddButton( *row, "ResetModel", "Reset model", "Reset model: takes the turn, the move and the scale of the model away", "0.5,4 0,0", "0.5,-5 1,0" );
    widget = AddWidget( *camera, "Label", "CameraHint", "0,0 0,0", RowSize( 60 ) );
    Set( widget, GUI::EWidgetProperty_Text, "In the view: left drag orbits, right drag pans, the wheel zooms. Grid and axes are not in the photo." );
    Set( widget, GUI::EWidgetProperty_WordWrap, "true" );

    AddWidget( *bodies[ SECTION_LIGHTS ], "Panel", "LightsHolder", "0,0 0,0", RowSize( 400 ) );

    CORE::CDataNode* size = bodies[ SECTION_SIZE ];
    widget = AddField( *size, "SizePresetRow", "Preset", "Combobox", "SizePreset", "square sizes to start from" );
    Set( widget, GUI::EWidgetProperty_Items, "Custom\n512 square\n1024 square\n2048 square\n4096 square\n8192 square\n16384 square" );
    AddField( *size, "WidthRow", "Width", "Editbox", "Width", "pixels of the photo" );
    AddField( *size, "HeightRow", "Height", "Editbox", "Height", "pixels of the photo" );
    AddCheck( *size, "LockAspect", "Keep proportions", "the height follows the width and the other way round" );
    widget = AddField( *size, "SupersampleRow", "Smoothing", "Combobox", "Supersample", "supersampling: the photo is rendered this many times larger and scaled down" );
    Set( widget, GUI::EWidgetProperty_Items, "None\n2x\n4x" );
    widget = AddWidget( *size, "Label", "Estimate", "0,0 0,0", RowSize( 44 ) );
    Set( widget, GUI::EWidgetProperty_WordWrap, "true" );

    CORE::CDataNode* animation = bodies[ SECTION_ANIMATION ];
    widget = AddField( *animation, "MotionRow", "Motion", "Combobox", "Motion", "a still, or an animation: a clip of the model, or a motion of the model or of the lights" );
    Set( widget, GUI::EWidgetProperty_Items, "Still\nModel clip\nTurntable\nSway\nDrift\nLight sweep" );
    AddSpinner( *animation, "Frames", "Frames", "0", "1024", "1", "0", "the pictures of one round of the motion; 0 for a clip follows its length" );
    AddSpinner( *animation, "Directions", "Directions", "1", "64", "1", "0", "the motion is photographed from this many sides, evenly spread around the model" );
    AddField( *animation, "SheetSizesRow", "Sizes", "Editbox", "SheetSizes", "the sizes that are made of the photo, such as 256x256,128x128; empty for the size of the photo" );
    AddCheck( *animation, "SheetGupImg", "gupimg clips", "a clip of every direction with the durations of its frames" );
    AddCheck( *animation, "SheetAtlas", "Sheets", "the trimmed frames on sheets as PNG, with their places in the sidecar" );
    AddCheck( *animation, "SheetContact", "Contact sheet", "the first, the middle and the last frame of every direction, and the seam of the loop" );

    CORE::CDataNode* output = bodies[ SECTION_OUTPUT ];
    widget = AddField( *output, "CookTargetRow", "Engine", "Combobox", "CookTarget", "the engine that draws the photo: that of the window, or another one that can draw the converted model" );
    Set( widget, GUI::EWidgetProperty_Items, CookTargetItems() );
    AddCheck( *output, "Png", "PNG picture", "the photo as <name>.png" );
    AddCheck( *output, "Mask", "Separate mask file", "the coverage of the model as <name>_mask.png" );
    AddCheck( *output, "Dilate", "Dilate edge colour", "transparent pixels get the colour of the nearest covered pixel, which avoids dark fringes in engines" );
    AddCheck( *output, "Glow", "Keep additive glow", "light of additive effects without coverage becomes alpha instead of being dropped" );
    AddCheck( *output, "Overlays", "Skeleton lines", "the lines of the view (skeleton, normals) are in the photo" );
    AddCheck( *output, "Sidecar", "Sidecar JSON", "<name>.json records the shot so that it can be repeated" );
    AddCheck( *output, "Mips", "Mip levels", "smaller levels of the photo, in the formats below" );
    const char* const mipChecks[ 4 ] = { "MipPng", "MipGupImg", "MipDds", "MipKtx2" };
    const char* const mipTexts[ 4 ] = { "PNG per level", "gupimg file", "DDS file", "KTX2 file" };
    const char* const mipTips[ 4 ] = { "a PNG of every level and an index <name>.mips.json", "all levels in <name>.gupimg", "all levels in <name>.dds", "all levels in <name>.ktx2" };
    for ( UInt32 i=0; i<4; ++i )
        Set( AddCheck( *output, mipChecks[ i ], mipTexts[ i ], mipTips[ i ] ), GUI::EWidgetProperty_EnabledBy, "Mips" );
    widget = AddField( *output, "MipFilterRow", "Mip filter", "Combobox", "MipFilter", "how a level is made of the picture" );
    Set( widget, GUI::EWidgetProperty_Items, "Box\nTriangle\nKaiser\nLanczos3" );
    Set( widget, GUI::EWidgetProperty_EnabledBy, "Mips" );
    widget = AddField( *output, "CoverageRow", "Alpha test", "Combobox", "AlphaCoverage", "keeps the share of covered pixels of the levels, for alpha tested sprites with this cutoff" );
    Set( widget, GUI::EWidgetProperty_Items, "Off\n0.25\n0.5\n0.75" );
    Set( widget, GUI::EWidgetProperty_EnabledBy, "Mips" );
    widget = AddField( *output, "MinimumSizeRow", "Smallest", "Editbox", "MinimumSize", "the side of the smallest level in pixels" );
    Set( widget, GUI::EWidgetProperty_EnabledBy, "Mips" );
    widget = AddField( *output, "DdsHeaderRow", "DDS header", "Combobox", "DdsHeader", "DX10 says sRGB and the alpha mode; legacy suits the oldest readers" );
    Set( widget, GUI::EWidgetProperty_Items, "DX10\nLegacy" );
    Set( widget, GUI::EWidgetProperty_EnabledBy, "Mips" );

    // what came of the photo scrolls between the groups and the dock; the output folder and Take picture are docked at the bottom
    // and stay in view however the groups scroll
    CORE::CDataNode* footerScroll = AddWidget( *root, "ScrollPanel", "FooterScroll", "0,0 0.5,0", "1,0 0.25,0" );
    CORE::CDataNode* footer = AddBox( *footerScroll, "Footer", "8" );
    AddWidget( *footer, "ProgressBar", "Progress", "0,0 0,0", RowSize( 10 ) );
    widget = AddWidget( *footer, "Label", "Status", "0,0 0,0", RowSize( 80 ) );
    Set( widget, GUI::EWidgetProperty_WordWrap, "true" );
    CORE::CDataNode* dock = AddBox( *root, "TakeDock", "8" );
    Set( dock, GUI::EWidgetProperty_Position, "0,0 0.75,0" );
    row = AddRow( *dock, "FolderRow" );
    widget = AddWidget( *row, "Label", "FolderLabel", "0,0 0,0", "0,96 1,0" );
    Set( widget, GUI::EWidgetProperty_Text, "Output folder" );
    Set( widget, GUI::EWidgetProperty_VTextAlign, "Center" );
    AddButton( *row, "OpenFolder", OpenFolderText, OpenFolderText + ": shows the folder in the file manager of the system, which opens a window of its own", "0,100 0,0", "1,-100 1,0" );
    AddWidget( *dock, "Panel", "FolderHolder", "0,0 0,0", RowSize( 28 ) );
    row = AddRow( *dock, "TakeRow" );
    AddButton( *row, "Take", "Take picture", "Take picture: writes the photo of the view into the output folder (F12)", "0,0 0,0", "1,0 1,0" );
    AddButton( *row, "Cancel", "Cancel", "Cancel: stops the photo, nothing is written (Escape)", "0.65,4 0,0", "0.35,-5 1,0" );

    return LoadLayout( layout );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::OnPreLayoutLoad( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_colourField;
    m_colourField = GUCEF_NULL;
    GUCEF_DELETE m_imageField;
    m_imageField = GUCEF_NULL;
    GUCEF_DELETE m_folderField;
    m_folderField = GUCEF_NULL;
    GUCEF_DELETE m_lightRigForm;
    m_lightRigForm = GUCEF_NULL;
    m_fontLineHeight = 0;
    GUI::CFormEx::OnPreLayoutLoad();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::OnPostLayoutLoad( void )
{GUCEF_TRACE;

    GUI::CFormEx::OnPostLayoutLoad();

    TEventCallback headerCallback( this, &CPhotoboothForm::OnHeaderActivated );
    for ( UInt32 i=0; i<(UInt32) SECTION_COUNT; ++i )
    {
        GUI::CWidget* header = GetWidget( HeaderNames[ i ] );
        if ( GUCEF_NULL != header )
            SubscribeTo( header, GUI::CWidget::ActivatedEvent, headerCallback );
    }
    const char* const buttons[ 5 ] = { "Frame", "ResetModel", "OpenFolder", "Take", "Cancel" };
    TEventCallback buttonCallback( this, &CPhotoboothForm::OnButtonActivated );
    for ( UInt32 i=0; i<5; ++i )
    {
        GUI::CWidget* button = GetWidget( buttons[ i ] );
        if ( GUCEF_NULL != button )
            SubscribeTo( button, GUI::CWidget::ActivatedEvent, buttonCallback );
    }
    const char* const values[] = { "BackgroundType", "Transparent", "Fit", "Projection", "FieldOfView", "OrthoHeight", "RotationX", "RotationY", "RotationZ",
                                   "OffsetX", "OffsetY", "OffsetZ", "Scale", "SizePreset", "Width", "Height", "LockAspect", "Supersample", "Png", "Mask", "Dilate",
                                   "Glow", "Overlays", "Sidecar", "Mips", "MipPng", "MipGupImg", "MipDds", "MipKtx2", "MipFilter", "AlphaCoverage", "MinimumSize", "DdsHeader",
                                   "Motion", "Frames", "Directions", "SheetSizes", "SheetGupImg", "SheetAtlas", "SheetContact", "CookTarget" };
    TEventCallback valueCallback( this, &CPhotoboothForm::OnValueChanged );
    for ( UInt32 i=0; i<sizeof( values ) / sizeof( values[ 0 ] ); ++i )
    {
        GUI::CWidget* value = GetWidget( values[ i ] );
        if ( GUCEF_NULL != value )
            SubscribeTo( value, GUI::CWidget::ValueChangedEvent, valueCallback );
    }
    const char* const edits[ 4 ] = { "Width", "Height", "MinimumSize", "SheetSizes" };
    TEventCallback leftCallback( this, &CPhotoboothForm::OnEditLeft );
    for ( UInt32 i=0; i<4; ++i )
    {
        GUI::CWidget* edit = GetWidget( edits[ i ] );
        if ( GUCEF_NULL != edit )
            SubscribeTo( edit, GUI::CWidget::KeyboardFocusLostEvent, leftCallback );
    }
    GUI::CWidget* status = GetWidget( "Status" );
    if ( GUCEF_NULL != status )
    {
        TEventCallback clickCallback( this, &CPhotoboothForm::OnStatusClicked );
        SubscribeTo( status, GUI::CWidget::MouseClickEvent, clickCallback );
    }
    GUI::CWidget* root = GetWidget( "Photobooth" );
    if ( GUCEF_NULL != root )
    {
        TEventCallback keyCallback( this, &CPhotoboothForm::OnKeyDown );
        SubscribeTo( root, GUI::CWidget::KeyDownEvent, keyCallback );
    }

    GUI::CWidget* holder = GetWidget( "ColourHolder" );
    if ( GUCEF_NULL != holder )
    {
        m_colourField = GUCEF_NEW GUI::CColourFieldForm( GetContext() );
        if ( m_colourField->Build( holder ) )
        {
            TEventCallback callback( this, &CPhotoboothForm::OnColourChanged );
            SubscribeTo( m_colourField, GUI::CColourFieldForm::ColourChangedEvent, callback );
        }
    }
    holder = GetWidget( "ImageHolder" );
    if ( GUCEF_NULL != holder )
    {
        m_imageField = GUCEF_NEW GUI::CPathFieldForm( GetContext(), GUI::CPathFieldForm::PATHKIND_FILE );
        CORE::CString::StringVector patterns;
        patterns.push_back( "*.png" );
        patterns.push_back( "*.jpg" );
        patterns.push_back( "*.jpeg" );
        patterns.push_back( "*.tga" );
        patterns.push_back( "*.bmp" );
        patterns.push_back( "*.dds" );
        patterns.push_back( "*.ktx2" );
        patterns.push_back( "*.gupimg" );
        m_imageField->AddFileType( "Pictures", patterns );
        m_imageField->SetDialogTitle( "Choose the background picture" );
        if ( m_imageField->Build( holder ) )
        {
            GUI::CWidget* line = m_imageField->GetWidget( "Path" );
            if ( GUCEF_NULL != line )
                SubscribeTo( line, GUI::CWidget::ValueChangedEvent, valueCallback );
        }
    }
    holder = GetWidget( "FolderHolder" );
    if ( GUCEF_NULL != holder )
    {
        m_folderField = GUCEF_NEW GUI::CPathFieldForm( GetContext(), GUI::CPathFieldForm::PATHKIND_DIRECTORY );
        m_folderField->SetDialogTitle( "Choose the output folder of the photos" );
        if ( m_folderField->Build( holder ) )
        {
            GUI::CWidget* line = m_folderField->GetWidget( "Path" );
            if ( GUCEF_NULL != line )
                SubscribeTo( line, GUI::CWidget::ValueChangedEvent, valueCallback );
        }
    }
    holder = GetWidget( "LightsHolder" );
    if ( GUCEF_NULL != holder )
    {
        m_lightRigForm = GUCEF_NEW GUI::CLightRigForm( GetContext() );
        m_lightRigForm->Build( holder );
    }
    GUI::CGUIContext* context = GetGUIContext();
    if ( GUCEF_NULL != context )
    {
        TEventCallback callback( this, &CPhotoboothForm::OnFrameStarted );
        SubscribeTo( context, GUI::CGUIContext::FrameStartedEvent, callback );
    }
    UpdateMetrics();
    ShowSettings();
    ShowSections();
    ShowBusy();
    SetStatus( m_status );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::UpdateMetrics( void )
{GUCEF_TRACE;

    GUI::CGUIContext* context = GetGUIContext();
    GUI::CWidget* label = GetWidget( "FolderLabel" );
    GUI::CWidget* root = GetWidget( "Photobooth" );
    if ( GUCEF_NULL == context || GUCEF_NULL == label || GUCEF_NULL == root )
        return;
    const Int32 line = context->GetLineHeight( label->GetPropertyRef( GUI::EWidgetProperty_Font ) );
    const Int32 rowHeight = GUI::CColourFieldForm::ComputeRowHeight( line );
    if ( line != m_fontLineHeight )
    {
        m_fontLineHeight = line;
        const char* const rows[] = { "HeaderBackground", "HeaderCamera", "HeaderLights", "HeaderSize", "HeaderOutput", "BackgroundTypeRow", "ColourRow", "Transparent",
                                     "ImageRow", "FitRow", "ProjectionRow", "FieldOfViewRow", "OrthoHeightRow", "RotationXRow", "RotationYRow", "RotationZRow",
                                     "OffsetXRow", "OffsetYRow", "OffsetZRow", "ScaleRow", "CameraButtonRow", "SizePresetRow", "WidthRow", "HeightRow", "LockAspect",
                                     "SupersampleRow", "Png", "Mask", "Dilate", "Glow", "Overlays", "Sidecar", "Mips", "MipPng", "MipGupImg", "MipDds", "MipKtx2",
                                     "MipFilterRow", "CoverageRow", "MinimumSizeRow", "DdsHeaderRow", "FolderHolder", "FolderRow",
                                     "HeaderAnimation", "MotionRow", "FramesRow", "DirectionsRow", "SheetSizesRow", "SheetGupImg", "SheetAtlas", "SheetContact" };
        for ( UInt32 i=0; i<sizeof( rows ) / sizeof( rows[ 0 ] ); ++i )
        {
            GUI::CWidget* widget = GetWidget( rows[ i ] );
            if ( GUCEF_NULL != widget )
                widget->SetProperty( GUI::EWidgetProperty_Size, RowSize( rowHeight ) );
        }
        const char* const names[ 5 ] = { "TakeRow", "Status", "Estimate", "CameraHint", "Progress" };
        const Int32 heights[ 5 ] = { rowHeight + 10, StatusLines * line, 2 * line, 5 * line, 10 };
        for ( UInt32 i=0; i<5; ++i )
        {
            GUI::CWidget* widget = GetWidget( names[ i ] );
            if ( GUCEF_NULL != widget )
                widget->SetProperty( GUI::EWidgetProperty_Size, RowSize( heights[ i ] ) );
        }
    }
    // the light rig form is as high as all of its rows need, so that the groups scroll as one
    GUI::CWidget* holder = GetWidget( "LightsHolder" );
    GUI::CWidget* rigContent = GUCEF_NULL != m_lightRigForm ? m_lightRigForm->GetWidget( "Content" ) : GUCEF_NULL;
    Int32 width = 0, height = 0;
    if ( GUCEF_NULL != holder && GUCEF_NULL != rigContent && rigContent->GetNaturalSize( width, height ) && height > 0 )
    {
        const CORE::CString size = RowSize( height + 2 );
        if ( holder->GetProperty( GUI::EWidgetProperty_Size ) != size )
            holder->SetProperty( GUI::EWidgetProperty_Size, size );
    }
    // the dock (the output folder and Take picture) is always at the bottom, in view however the groups scroll; what came of the
    // photo takes the room it needs above it, but never more than leaves three rows for the groups
    GUI::CWidget* footer = GetWidget( "Footer" );
    GUI::CWidget* footerScroll = GetWidget( "FooterScroll" );
    GUI::CWidget* sections = GetWidget( "Sections" );
    GUI::CWidget* dock = GetWidget( "TakeDock" );
    const Int32 total = root->GetRect().height;
    Int32 dockHeight = 0;
    if ( GUCEF_NULL == footer || GUCEF_NULL == footerScroll || GUCEF_NULL == sections || GUCEF_NULL == dock || total <= 0 ||
         !dock->GetNaturalSize( width, dockHeight ) || !footer->GetNaturalSize( width, height ) )
        return;
    if ( dockHeight > total )
        dockHeight = total;
    const Int32 least = 3 * rowHeight + 24;
    const Int32 room = total - dockHeight;
    Int32 bottom = height;
    if ( bottom > room - least )
        bottom = room - least;
    if ( bottom < room / 4 && bottom < height )
        bottom = room / 4;
    if ( bottom < 0 )
        bottom = 0;
    const CORE::CString dockPosition = "0,0 1,-" + CORE::Int32ToString( dockHeight );
    const CORE::CString sectionSize = "1,0 1,-" + CORE::Int32ToString( bottom + dockHeight );
    const CORE::CString footerPosition = "0,0 1,-" + CORE::Int32ToString( bottom + dockHeight );
    const CORE::CString footerSize = RowSize( bottom );
    if ( dock->GetProperty( GUI::EWidgetProperty_Position ) != dockPosition )
        dock->SetProperty( GUI::EWidgetProperty_Position, dockPosition );
    if ( sections->GetProperty( GUI::EWidgetProperty_Size ) != sectionSize )
        sections->SetProperty( GUI::EWidgetProperty_Size, sectionSize );
    if ( footerScroll->GetProperty( GUI::EWidgetProperty_Position ) != footerPosition )
        footerScroll->SetProperty( GUI::EWidgetProperty_Position, footerPosition );
    if ( footerScroll->GetProperty( GUI::EWidgetProperty_Size ) != footerSize )
        footerScroll->SetProperty( GUI::EWidgetProperty_Size, footerSize );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetText( const char* name, const CORE::CString& text )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( name );
    if ( GUCEF_NULL != widget && widget->GetProperty( GUI::EWidgetProperty_Text ) != text )
        widget->SetProperty( GUI::EWidgetProperty_Text, text );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetChecked( const char* name, bool checked )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( name );
    if ( GUCEF_NULL != widget )
        widget->SetBoolProperty( GUI::EWidgetProperty_Checked, checked );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetSelected( const char* name, Int32 index )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( name );
    if ( GUCEF_NULL != widget )
        widget->SetIntProperty( GUI::EWidgetProperty_SelectedIndex, index );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetNumber( const char* name, Float32 value )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( name );
    if ( GUCEF_NULL != widget && widget->GetFloatProperty( GUI::EWidgetProperty_Value ) != value )
        widget->SetFloatProperty( GUI::EWidgetProperty_Value, value );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetShown( const char* name, bool shown )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( name );
    if ( GUCEF_NULL != widget && widget->IsVisible() != shown )
        widget->SetVisibility( shown );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothForm::IsChecked( const char* name )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( name );
    return GUCEF_NULL != widget && widget->GetBoolProperty( GUI::EWidgetProperty_Checked );
}

/*-------------------------------------------------------------------------*/

Int32
CPhotoboothForm::GetSelected( const char* name )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( name );
    return GUCEF_NULL != widget ? widget->GetIntProperty( GUI::EWidgetProperty_SelectedIndex ) : -1;
}

/*-------------------------------------------------------------------------*/

Float32
CPhotoboothForm::GetNumber( const char* name )
{GUCEF_TRACE;

    GUI::CWidget* widget = GetWidget( name );
    return GUCEF_NULL != widget ? widget->GetFloatProperty( GUI::EWidgetProperty_Value ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetSettings( const CPhotoboothSettings& settings )
{GUCEF_TRACE;

    m_settings = settings;
    if ( m_settings.height > 0 )
        m_aspect = (Float32) m_settings.width / (Float32) m_settings.height;
    ShowSettings();
}

/*-------------------------------------------------------------------------*/

const CPhotoboothSettings&
CPhotoboothForm::GetSettings( void ) const
{GUCEF_TRACE;

    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::ShowSettings( void )
{GUCEF_TRACE;

    ShowBackground();
    ShowCamera();
    ShowSize();
    ShowAnimation();
    ShowOutput();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::ShowBackground( void )
{GUCEF_TRACE;

    const bool wasShowing = m_showing;
    m_showing = true;
    const bool image = CPhotoboothSettings::BACKGROUNDMODE_IMAGE == m_settings.backgroundMode;
    SetSelected( "BackgroundType", image ? 1 : 0 );
    if ( GUCEF_NULL != m_colourField && !( m_colourField->GetColour() == ColourOfSettings( m_settings ) ) )
        m_colourField->SetColour( ColourOfSettings( m_settings ) );
    SetChecked( "Transparent", m_settings.transparent && !image );
    SetShown( "Transparent", !image );
    SetShown( "ImageRow", image );
    SetShown( "FitRow", image );
    if ( GUCEF_NULL != m_imageField && m_imageField->GetPath() != m_settings.backgroundImage )
        m_imageField->SetPath( m_settings.backgroundImage );
    SetSelected( "Fit", (Int32) m_settings.imageFit );
    m_showing = wasShowing;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::ShowCamera( void )
{GUCEF_TRACE;

    const bool wasShowing = m_showing;
    m_showing = true;
    const bool ortho = CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == m_settings.projection;
    SetSelected( "Projection", ortho ? 1 : 0 );
    SetShown( "FieldOfViewRow", !ortho );
    SetShown( "OrthoHeightRow", ortho );
    SetNumber( "FieldOfView", m_settings.cameraFieldOfView );
    SetNumber( "OrthoHeight", m_orthoHeight );
    const char* const rotations[ 3 ] = { "RotationX", "RotationY", "RotationZ" };
    const char* const offsets[ 3 ] = { "OffsetX", "OffsetY", "OffsetZ" };
    for ( UInt32 i=0; i<3; ++i )
    {
        SetNumber( rotations[ i ], m_settings.modelRotation[ i ] );
        SetNumber( offsets[ i ], m_settings.modelOffset[ i ] );
    }
    SetNumber( "Scale", m_settings.modelScale );
    m_showing = wasShowing;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::ShowSize( void )
{GUCEF_TRACE;

    const bool wasShowing = m_showing;
    m_showing = true;
    Int32 preset = 0;
    for ( UInt32 i=0; i<SizePresetCount; ++i )
        if ( m_settings.width == SizePresets[ i ] && m_settings.height == SizePresets[ i ] )
            preset = (Int32) i + 1;
    SetSelected( "SizePreset", preset );
    // a line that already says the size keeps the text the person is typing
    const char* const names[ 2 ] = { "Width", "Height" };
    const UInt32 sides[ 2 ] = { m_settings.width, m_settings.height };
    for ( UInt32 i=0; i<2; ++i )
    {
        GUI::CWidget* edit = GetWidget( names[ i ] );
        UInt32 shown = 0;
        if ( GUCEF_NULL != edit && ( !ParseSide( edit->GetProperty( GUI::EWidgetProperty_Text ), m_settings.maxOutputSide, shown ) || shown != sides[ i ] ) )
            SetText( names[ i ], CORE::UInt32ToString( sides[ i ] ) );
    }
    SetChecked( "LockAspect", m_lockAspect );
    SetSelected( "Supersample", 4 == m_settings.supersample ? 2 : ( 2 == m_settings.supersample ? 1 : 0 ) );
    ShowEstimate( CORE::CString::Empty );
    m_showing = wasShowing;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::ShowAnimation( void )
{GUCEF_TRACE;

    const bool wasShowing = m_showing;
    m_showing = true;
    const bool animated = m_settings.motion.IsAnimated();
    SetSelected( "Motion", (Int32) m_settings.motion.kind );
    for ( UInt32 i=0; i<AnimationRowCount; ++i )
        SetShown( AnimationRows[ i ], animated );
    SetNumber( "Frames", (Float32) m_settings.motion.frames );
    SetNumber( "Directions", (Float32) m_settings.motion.directions );
    // a line that already says the sizes keeps the text the person is typing
    GUI::CWidget* edit = GetWidget( "SheetSizes" );
    CPhotoboothSheetSettings shown;
    if ( GUCEF_NULL != edit && ( !CPhotoboothSheetSettings::TryParseSizes( edit->GetProperty( GUI::EWidgetProperty_Text ), shown.sizes ) || shown.GetSizesText() != m_settings.sheet.GetSizesText() ) )
        SetText( "SheetSizes", m_settings.sheet.GetSizesText() );
    SetChecked( "SheetGupImg", m_settings.sheet.gupimg );
    SetChecked( "SheetAtlas", m_settings.sheet.atlas );
    SetChecked( "SheetContact", m_settings.sheet.contactSheet );
    ShowEstimate( CORE::CString::Empty );
    m_showing = wasShowing;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::ShowOutput( void )
{GUCEF_TRACE;

    const bool wasShowing = m_showing;
    m_showing = true;
    if ( !m_settings.cookTarget.IsNULLOrEmpty() && std::find( m_cookTargets.begin(), m_cookTargets.end(), m_settings.cookTarget ) == m_cookTargets.end() )
    {
        // the settings can name an engine that is not loaded: it stays visible, the photo says what is missing
        m_cookTargets.push_back( m_settings.cookTarget );
        GUI::CWidget* choice = GetWidget( "CookTarget" );
        if ( GUCEF_NULL != choice )
            choice->SetProperty( GUI::EWidgetProperty_Items, CookTargetItems() );
    }
    SetShown( "CookTargetRow", !m_cookTargets.empty() );
    SetSelected( "CookTarget", (Int32) ( std::find( m_cookTargets.begin(), m_cookTargets.end(), m_settings.cookTarget ) - m_cookTargets.begin() + 1 ) % (Int32) ( m_cookTargets.size() + 1 ) );
    SetChecked( "Png", m_settings.png );
    SetChecked( "Mask", m_settings.separateMask );
    SetChecked( "Dilate", m_settings.dilateColour );
    SetChecked( "Glow", m_settings.keepGlow );
    SetChecked( "Overlays", m_settings.includeOverlays );
    SetChecked( "Sidecar", m_settings.sidecar );
    SetChecked( "Mips", m_settings.mipsEnabled );
    SetChecked( "MipPng", m_settings.mipPngPerLevel );
    SetChecked( "MipGupImg", m_settings.mipGupImg );
    SetChecked( "MipDds", m_settings.mipDds );
    SetChecked( "MipKtx2", m_settings.mipKtx2 );
    SetSelected( "MipFilter", (Int32) m_settings.mipChain.filter );
    Int32 coverage = 0;
    for ( UInt32 i=1; i<CoverageCount; ++i )
        if ( m_settings.mipChain.alphaCoverageCutoff > Coverages[ i ] - 0.125f && m_settings.mipChain.alphaCoverageCutoff <= Coverages[ i ] + 0.125f )
            coverage = (Int32) i;
    SetSelected( "AlphaCoverage", coverage );
    GUI::CWidget* edit = GetWidget( "MinimumSize" );
    if ( GUCEF_NULL != edit && CORE::StringToUInt32( edit->GetProperty( GUI::EWidgetProperty_Text ), 0 ) != m_settings.mipChain.minimumSize )
        SetText( "MinimumSize", CORE::UInt32ToString( m_settings.mipChain.minimumSize ) );
    SetSelected( "DdsHeader", m_settings.ddsLegacyHeader ? 1 : 0 );
    if ( GUCEF_NULL != m_folderField )
    {
        const CORE::CString& folder = m_settings.outputFolder.IsNULLOrEmpty() ? m_defaultFolder : m_settings.outputFolder;
        const CORE::CString shown = m_folderField->GetPath();
        // an emptied line stays empty while it is edited: empty is the default folder
        if ( shown != folder && !( shown.IsNULLOrEmpty() && m_settings.outputFolder.IsNULLOrEmpty() && wasShowing ) )
            m_folderField->SetPath( folder );
    }
    m_showing = wasShowing;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoboothForm::DescribeCost( const CPhotoboothSettings& settings )
{GUCEF_TRACE;

    CPhotoTilePlan plan;
    CORE::CString reason;
    if ( !settings.IsValid( reason ) || !plan.Plan( settings.width, settings.height, settings.supersample, settings.maxRenderTile, reason ) )
        return reason;
    if ( settings.motion.IsAnimated() )
    {
        const UInt64 held = CPhotoboothAnimation::EstimateMemory( settings.motion, settings.sheet, settings.width, settings.height, 2 );
        return ( 0 == settings.motion.frames ? CORE::CString( "As many pictures as the clip is long" ) : CORE::UInt32ToString( settings.motion.GetPictureCount() ) + " pictures" ) +
               ", about " + CORE::UInt32ToString( (UInt32) ( held / ( 1024 * 1024 ) + 1 ) ) + " MiB of memory";
    }
    // the picture and the coverage, and the tiles in flight (two renders of four floats a pixel each)
    UInt64 bytes = (UInt64) settings.width * settings.height * 5;
    UInt32 tileWidth = 0, tileHeight = 0;
    plan.GetLargestRenderSize( tileWidth, tileHeight );
    const UInt32 inFlight = plan.GetTileCount() > 1 ? 2 : 1;
    bytes += (UInt64) tileWidth * tileHeight * 32 * inFlight;
    if ( settings.mipsEnabled )
        bytes += (UInt64) settings.width * settings.height * 4 / 3;
    return CORE::UInt32ToString( plan.GetTileCount() ) + ( 1 == plan.GetTileCount() ? " render tile, about " : " render tiles, about " ) +
           CORE::UInt32ToString( (UInt32) ( bytes / ( 1024 * 1024 ) + 1 ) ) + " MiB of memory";
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::ShowEstimate( const CORE::CString& problem )
{GUCEF_TRACE;

    SetText( "Estimate", problem.IsNULLOrEmpty() ? DescribeCost( m_settings ) : problem );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetViewValues( Float32 fieldOfView, Float32 orthoHeight )
{GUCEF_TRACE;

    if ( fieldOfView == m_settings.cameraFieldOfView && orthoHeight == m_orthoHeight )
        return;
    m_settings.cameraFieldOfView = fieldOfView;
    m_orthoHeight = orthoHeight;
    const bool wasShowing = m_showing;
    m_showing = true;
    SetNumber( "FieldOfView", fieldOfView );
    SetNumber( "OrthoHeight", orthoHeight );
    m_showing = wasShowing;
}

/*-------------------------------------------------------------------------*/

Float32
CPhotoboothForm::GetOrthoHeight( void ) const
{GUCEF_TRACE;

    return m_orthoHeight;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetDefaultOutputFolder( const CORE::CString& folder )
{GUCEF_TRACE;

    m_defaultFolder = folder;
    ShowOutput();
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetCookTargets( const CORE::CString::StringVector& targets )
{GUCEF_TRACE;

    m_cookTargets = targets;
    GUI::CWidget* choice = GetWidget( "CookTarget" );
    if ( GUCEF_NULL != choice )
    {
        const bool wasShowing = m_showing;
        m_showing = true;
        choice->SetProperty( GUI::EWidgetProperty_Items, CookTargetItems() );
        m_showing = wasShowing;
    }
    ShowOutput();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPhotoboothForm::CookTargetItems( void ) const
{GUCEF_TRACE;

    CORE::CString items = "As the window";
    for ( size_t t=0; t<m_cookTargets.size(); ++t )
        items += "\n" + CCookedOutputResolver::GetCookTargetEngineName( m_cookTargets[ t ] );
    return items;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetBusy( bool busy, Float32 progress )
{GUCEF_TRACE;

    const bool changed = busy != m_busy;
    m_busy = busy;
    m_progress = progress;
    if ( changed )
        ShowBusy();
    GUI::CWidget* bar = GetWidget( "Progress" );
    if ( GUCEF_NULL != bar )
        bar->SetFloatProperty( GUI::EWidgetProperty_Value, busy ? progress : 0.0f );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::ShowBusy( void )
{GUCEF_TRACE;

    GUI::CWidget* content = GetWidget( "Content" );
    if ( GUCEF_NULL != content )
        content->SetBoolProperty( GUI::EWidgetProperty_Enabled, !m_busy );
    GUI::CWidget* take = GetWidget( "Take" );
    if ( GUCEF_NULL != take )
    {
        take->SetBoolProperty( GUI::EWidgetProperty_Enabled, !m_busy );
        take->SetProperty( GUI::EWidgetProperty_Size, m_busy ? "0.65,-4 1,0" : "1,0 1,0" );
        take->SetProperty( GUI::EWidgetProperty_Text, m_busy ? "Taking..." : "Take picture" );
    }
    GUI::CWidget* folder = GetWidget( "FolderHolder" );
    if ( GUCEF_NULL != folder )
        folder->SetBoolProperty( GUI::EWidgetProperty_Enabled, !m_busy );
    SetShown( "Cancel", m_busy );
    SetShown( "Progress", m_busy );
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothForm::IsBusy( void ) const
{GUCEF_TRACE;

    return m_busy;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetStatus( const CORE::CString& text )
{GUCEF_TRACE;

    m_status = text;
    SetText( "Status", text );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhotoboothForm::GetStatus( void ) const
{GUCEF_TRACE;

    return m_status;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::SetSectionExpanded( ESection section, bool expanded )
{GUCEF_TRACE;

    if ( (UInt32) section >= (UInt32) SECTION_COUNT || m_expanded[ section ] == expanded )
        return;
    m_expanded[ section ] = expanded;
    ShowSections();
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothForm::IsSectionExpanded( ESection section ) const
{GUCEF_TRACE;

    return (UInt32) section < (UInt32) SECTION_COUNT && m_expanded[ section ];
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::ShowSections( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) SECTION_COUNT; ++i )
    {
        SetShown( SectionNames[ i ], m_expanded[ i ] );
        SetText( HeaderNames[ i ], CORE::CString( m_expanded[ i ] ? "- " : "+ " ) + SectionTitles[ i ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::OnHeaderActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) SECTION_COUNT; ++i )
        if ( GetWidget( HeaderNames[ i ] ) == notifier )
        {
            SetSectionExpanded( static_cast< ESection >( i ), !m_expanded[ i ] );
            return;
        }
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::NotifyChange( UInt32 changes )
{GUCEF_TRACE;

    if ( 0 == changes )
        return;
    CORE::TCloneableUInt32 data( changes );
    NotifyObservers( SettingsChangedEvent, &data );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( GetWidget( "Take" ) == notifier )
    {
        if ( !m_busy )
            NotifyObservers( TakePictureRequestedEvent );
    }
    else
    if ( GetWidget( "Cancel" ) == notifier )
        NotifyObservers( CancelRequestedEvent );
    else
    if ( GetWidget( "OpenFolder" ) == notifier )
        NotifyObservers( OpenFolderRequestedEvent );
    else
    if ( GetWidget( "Frame" ) == notifier )
        NotifyObservers( FrameRequestedEvent );
    else
    if ( GetWidget( "ResetModel" ) == notifier )
    {
        for ( UInt32 i=0; i<3; ++i )
        {
            m_settings.modelRotation[ i ] = 0.0f;
            m_settings.modelOffset[ i ] = 0.0f;
        }
        m_settings.modelScale = 1.0f;
        ShowCamera();
        NotifyChange( CHANGE_MODEL );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothForm::ReadSize( const CORE::CString& name )
{GUCEF_TRACE;

    if ( name == "SizePreset" )
    {
        const Int32 preset = GetSelected( "SizePreset" );
        if ( preset < 1 || preset > (Int32) SizePresetCount )
            return 0;
        if ( SizePresets[ preset-1 ] > m_settings.maxOutputSide )
        {
            ShowEstimate( "The application configuration allows sides of at most " + CORE::UInt32ToString( m_settings.maxOutputSide ) + " pixels" );
            return 0;
        }
        m_settings.width = m_settings.height = SizePresets[ preset-1 ];
        m_aspect = 1.0f;
        ShowSize();
        return CHANGE_SIZE;
    }
    const bool isWidth = name == "Width";
    GUI::CWidget* edit = GetWidget( name );
    if ( GUCEF_NULL == edit )
        return 0;
    UInt32 side = 0;
    if ( !ParseSide( edit->GetProperty( GUI::EWidgetProperty_Text ), m_settings.maxOutputSide, side ) )
    {
        ShowEstimate( CORE::CString( isWidth ? "The width" : "The height" ) + " has to be 1 to " + CORE::UInt32ToString( m_settings.maxOutputSide ) + " pixels" );
        return 0;
    }
    if ( ( isWidth ? m_settings.width : m_settings.height ) == side )
    {
        ShowEstimate( CORE::CString::Empty );
        return 0;
    }
    ( isWidth ? m_settings.width : m_settings.height ) = side;
    if ( m_lockAspect && m_aspect > 0.0f )
    {
        Float32 other = isWidth ? (Float32) side / m_aspect : (Float32) side * m_aspect;
        if ( other < 1.0f )
            other = 1.0f;
        if ( other > (Float32) m_settings.maxOutputSide )
            other = (Float32) m_settings.maxOutputSide;
        ( isWidth ? m_settings.height : m_settings.width ) = (UInt32) ( other + 0.5f );
    }
    ShowSize();
    return CHANGE_SIZE;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothForm::ReadAnimation( const CORE::CString& name )
{GUCEF_TRACE;

    if ( name == "Motion" )
    {
        const Int32 kind = GetSelected( "Motion" );
        if ( kind < 0 || kind >= (Int32) CPhotoboothMotion::KIND_COUNT || kind == (Int32) m_settings.motion.kind )
            return 0;
        m_settings.motion.SetKind( static_cast< CPhotoboothMotion::EKind >( kind ) );
    }
    else
    if ( name == "Frames" )
    {
        const UInt32 frames = (UInt32) ( GetNumber( "Frames" ) + 0.5f );
        m_settings.motion.frames = 0 == frames && CPhotoboothMotion::KIND_CLIP != m_settings.motion.kind ? 1 : frames;
    }
    else
    if ( name == "Directions" )
        m_settings.motion.directions = (UInt32) ( GetNumber( "Directions" ) + 0.5f );
    else
    if ( name == "SheetSizes" )
    {
        GUI::CWidget* edit = GetWidget( "SheetSizes" );
        if ( GUCEF_NULL == edit || !CPhotoboothSheetSettings::TryParseSizes( edit->GetProperty( GUI::EWidgetProperty_Text ), m_settings.sheet.sizes ) )
        {
            ShowEstimate( "The sizes have to be a list like 256x256,128x128" );
            return 0;
        }
    }
    else
    if ( name == "SheetGupImg" )
        m_settings.sheet.gupimg = IsChecked( "SheetGupImg" );
    else
    if ( name == "SheetAtlas" )
        m_settings.sheet.atlas = IsChecked( "SheetAtlas" );
    else
    if ( name == "SheetContact" )
        m_settings.sheet.contactSheet = IsChecked( "SheetContact" );
    else
        return 0;
    ShowAnimation();
    return CHANGE_OUTPUT;
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothForm::ReadWidget( const CORE::CString& name )
{GUCEF_TRACE;

    if ( name == "Motion" || name == "Frames" || name == "Directions" || 0 == name.HasSubstr( "Sheet" ) )
        return ReadAnimation( name );
    if ( name == "SizePreset" || name == "Width" || name == "Height" )
        return ReadSize( name );
    if ( name == "BackgroundType" )
    {
        m_settings.backgroundMode = 1 == GetSelected( "BackgroundType" ) ? CPhotoboothSettings::BACKGROUNDMODE_IMAGE : CPhotoboothSettings::BACKGROUNDMODE_COLOUR;
        ShowBackground();
        return CHANGE_BACKGROUND;
    }
    if ( name == "Transparent" )
    {
        m_settings.transparent = IsChecked( "Transparent" );
        return CHANGE_BACKGROUND;
    }
    if ( name == "Fit" )
    {
        const Int32 fit = GetSelected( "Fit" );
        if ( fit >= 0 && fit < (Int32) CPhotoBackgroundCompositor::IMAGEFIT_COUNT )
            m_settings.imageFit = static_cast< CPhotoBackgroundCompositor::EImageFit >( fit );
        return CHANGE_BACKGROUND;
    }
    if ( name == "Projection" )
    {
        m_settings.projection = 1 == GetSelected( "Projection" ) ? CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC : CWorkbenchViewLayout::PROJECTION_PERSPECTIVE;
        ShowCamera();
        return CHANGE_PROJECTION;
    }
    if ( name == "FieldOfView" )
    {
        m_settings.cameraFieldOfView = GetNumber( "FieldOfView" );
        return CHANGE_FIELDOFVIEW;
    }
    if ( name == "OrthoHeight" )
    {
        m_orthoHeight = GetNumber( "OrthoHeight" );
        return CHANGE_ORTHOHEIGHT;
    }
    const char* const rotations[ 3 ] = { "RotationX", "RotationY", "RotationZ" };
    const char* const offsets[ 3 ] = { "OffsetX", "OffsetY", "OffsetZ" };
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( name == rotations[ i ] )
        {
            m_settings.modelRotation[ i ] = GetNumber( rotations[ i ] );
            return CHANGE_MODEL;
        }
        if ( name == offsets[ i ] )
        {
            m_settings.modelOffset[ i ] = GetNumber( offsets[ i ] );
            return CHANGE_MODEL;
        }
    }
    if ( name == "Scale" )
    {
        const Float32 scale = GetNumber( "Scale" );
        if ( scale > 0.0f )
            m_settings.modelScale = scale;
        return CHANGE_MODEL;
    }
    if ( name == "LockAspect" )
    {
        m_lockAspect = IsChecked( "LockAspect" );
        if ( m_settings.height > 0 )
            m_aspect = (Float32) m_settings.width / (Float32) m_settings.height;
        return 0;
    }
    if ( name == "Supersample" )
    {
        const Int32 index = GetSelected( "Supersample" );
        m_settings.supersample = 2 == index ? 4 : ( 1 == index ? 2 : 1 );
        ShowEstimate( CORE::CString::Empty );
        return CHANGE_SIZE;
    }
    if ( name == "CookTarget" )
    {
        const Int32 choice = GetSelected( "CookTarget" );
        m_settings.cookTarget = choice > 0 && choice <= (Int32) m_cookTargets.size() ? m_cookTargets[ (size_t) ( choice - 1 ) ] : CORE::CString::Empty;
        return CHANGE_OUTPUT;
    }
    if ( name == "MipFilter" )
    {
        const Int32 filter = GetSelected( "MipFilter" );
        if ( filter >= 0 && filter < 4 )
            m_settings.mipChain.filter = static_cast< IMAGE::TResampleFilter >( filter );
        return CHANGE_OUTPUT;
    }
    if ( name == "AlphaCoverage" )
    {
        const Int32 index = GetSelected( "AlphaCoverage" );
        if ( index >= 0 && index < (Int32) CoverageCount )
            m_settings.mipChain.alphaCoverageCutoff = Coverages[ index ];
        return CHANGE_OUTPUT;
    }
    if ( name == "MinimumSize" )
    {
        GUI::CWidget* edit = GetWidget( "MinimumSize" );
        UInt32 side = 0;
        if ( GUCEF_NULL == edit || !ParseSide( edit->GetProperty( GUI::EWidgetProperty_Text ), m_settings.maxOutputSide, side ) )
            return 0;
        m_settings.mipChain.minimumSize = side;
        return CHANGE_OUTPUT;
    }
    if ( name == "DdsHeader" )
    {
        m_settings.ddsLegacyHeader = 1 == GetSelected( "DdsHeader" );
        return CHANGE_OUTPUT;
    }
    bool* flags[ 11 ] = { &m_settings.png, &m_settings.separateMask, &m_settings.dilateColour, &m_settings.keepGlow, &m_settings.includeOverlays, &m_settings.sidecar,
                          &m_settings.mipsEnabled, &m_settings.mipPngPerLevel, &m_settings.mipGupImg, &m_settings.mipDds, &m_settings.mipKtx2 };
    const char* const flagNames[ 11 ] = { "Png", "Mask", "Dilate", "Glow", "Overlays", "Sidecar", "Mips", "MipPng", "MipGupImg", "MipDds", "MipKtx2" };
    for ( UInt32 i=0; i<11; ++i )
    {
        if ( name == flagNames[ i ] )
        {
            *flags[ i ] = IsChecked( flagNames[ i ] );
            ShowEstimate( CORE::CString::Empty );
            return CHANGE_OUTPUT;
        }
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::OnValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing )
        return;
    GUI::CWidget* widget = static_cast< GUI::CWidget* >( notifier );
    if ( GUCEF_NULL != m_imageField && m_imageField->GetWidget( "Path" ) == widget )
    {
        m_settings.backgroundImage = m_imageField->GetPath();
        NotifyChange( CHANGE_BACKGROUND );
        return;
    }
    if ( GUCEF_NULL != m_folderField && m_folderField->GetWidget( "Path" ) == widget )
    {
        const CORE::CString folder = m_folderField->GetPath();
        m_settings.outputFolder = folder == m_defaultFolder ? CORE::CString::Empty : folder;
        NotifyChange( CHANGE_OUTPUT );
        return;
    }
    m_showing = true;
    const UInt32 changes = ReadWidget( widget->GetName() );
    m_showing = false;
    NotifyChange( changes );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::OnColourChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( m_showing || GUCEF_NULL == m_colourField )
        return;
    const GUI::CColour& colour = m_colourField->GetColour();
    m_settings.backgroundColour[ 0 ] = (Float32) colour.r / 255.0f;
    m_settings.backgroundColour[ 1 ] = (Float32) colour.g / 255.0f;
    m_settings.backgroundColour[ 2 ] = (Float32) colour.b / 255.0f;
    NotifyChange( CHANGE_BACKGROUND );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::OnEditLeft( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // a line that was left with something that is no size says the size again
    SetText( "Width", CORE::UInt32ToString( m_settings.width ) );
    SetText( "Height", CORE::UInt32ToString( m_settings.height ) );
    SetText( "MinimumSize", CORE::UInt32ToString( m_settings.mipChain.minimumSize ) );
    SetText( "SheetSizes", m_settings.sheet.GetSizesText() );
    ShowEstimate( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::OnStatusClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    NotifyObservers( ResultActivatedEvent );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::OnKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    GUI::CKeyEventData* key = static_cast< GUI::CKeyEventData* >( eventData );
    if ( GUCEF_NULL == key || key->handled || !m_busy || INPUT::KEYCODE_ESCAPE != key->keyCode )
        return;
    key->handled = true;
    NotifyObservers( CancelRequestedEvent );
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothForm::OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    UpdateMetrics();
}

/*-------------------------------------------------------------------------*/

GUI::CLightRigForm* CPhotoboothForm::GetLightRigForm( void ) const { return m_lightRigForm; }
GUI::CColourFieldForm* CPhotoboothForm::GetColourField( void ) const { return m_colourField; }
GUI::CPathFieldForm* CPhotoboothForm::GetImageField( void ) const { return m_imageField; }
GUI::CPathFieldForm* CPhotoboothForm::GetFolderField( void ) const { return m_folderField; }

/*-------------------------------------------------------------------------*/

const CORE::CString&
CPhotoboothForm::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ASSETWORKBENCH::CPhotoboothForm";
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

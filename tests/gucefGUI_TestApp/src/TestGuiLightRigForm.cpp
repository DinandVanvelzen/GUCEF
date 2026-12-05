/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#include <stdlib.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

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

using namespace GUITEST;

typedef GUI::CLightRigForm TForm;

CORE::CDataNode*
AddLight( CORE::CDataNode& list, const char* name, const char* azimuth, const char* elevation, const char* colour, const char* intensity, bool enabled )
{
    CORE::CDataNode* light = list.AddChild( TForm::LightNodeName, GUCEF_DATATYPE_OBJECT );
    light->SetAttribute( TForm::NameAttribute, CORE::CString( name ) );
    light->SetAttribute( TForm::TypeAttribute, TForm::TypeDirectional );
    light->SetAttribute( TForm::SpaceAttribute, TForm::SpaceCamera );
    light->SetAttribute( TForm::EnabledAttribute, enabled );
    light->SetAttribute( TForm::AzimuthAttribute, CORE::CString( azimuth ) );
    light->SetAttribute( TForm::ElevationAttribute, CORE::CString( elevation ) );
    light->SetAttribute( TForm::DistanceAttribute, CORE::CString( "3" ) );
    light->SetAttribute( TForm::ColourAttribute, CORE::CString( colour ) );
    light->SetAttribute( TForm::IntensityAttribute, CORE::CString( intensity ) );
    light->SetAttribute( TForm::SpecularFactorAttribute, CORE::CString( "0.3499999940395355" ) );
    light->SetAttribute( TForm::RangeAttribute, CORE::CString( "0" ) );
    light->SetAttribute( TForm::SpotInnerAttribute, CORE::CString( "30" ) );
    light->SetAttribute( TForm::SpotOuterAttribute, CORE::CString( "45" ) );
    light->SetAttribute( TForm::CastShadowsAttribute, true );
    return light;
}

/** The "Three point" rig as an application writes it, with a value the schema does not name */
void
MakeRig( CORE::CDataNode& rig )
{
    rig.Clear();
    rig.SetName( TForm::RigNodeName );
    rig.SetAttribute( TForm::NameAttribute, CORE::CString( "Three point" ) );
    rig.SetAttribute( TForm::AmbientAttribute, CORE::CString( "0.11999999731779099,0.11999999731779099,0.11999999731779099" ) );
    rig.SetAttribute( TForm::ShadowsAttribute, false );
    rig.SetAttribute( TForm::ShadowMapSizeAttribute, (UInt32) 2048 );
    rig.SetAttribute( "author", CORE::CString( "somebody" ) );
    CORE::CDataNode* list = rig.AddChild( TForm::LightListNodeName, GUCEF_DATATYPE_ARRAY );
    AddLight( *list, "Key", "-26.56505012512207", "32.04812240600586", "1,0.9700000286102295,0.9200000166893005", "0.8500000238418579", true );
    AddLight( *list, "Fill", "30.963756561279297", "-14.428845405578613", "0.7799999713897705,0.8600000143051147,1", "0.3499999940395355", true );
    AddLight( *list, "Rim", "-168.69006347656250", "11.098741531372070", "1,1,1", "0.6000000238418579", true );
}

CORE::CString::StringVector
RigNames( void )
{
    CORE::CString::StringVector names;
    names.push_back( "Studio" );
    names.push_back( "Three point" );
    names.push_back( "Flat" );
    names.push_back( "Dim" );
    return names;
}

CORE::CString
RigText( const CORE::CDataNode& node, const CORE::CString& name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

const CORE::CDataNode*
LightNode( const CORE::CDataNode& rig, UInt32 index )
{
    const CORE::CDataNode* list = rig.FindChild( TForm::LightListNodeName );
    if ( GUCEF_NULL == list )
        return GUCEF_NULL;
    UInt32 i = 0;
    for ( CORE::CDataNode::const_iterator n = list->ConstBegin(); n != list->ConstEnd(); ++n, ++i )
        if ( i == index )
            return (*n);
    return GUCEF_NULL;
}

/** The form in a panel as wide as the right panel of an application, at the right of the screen */
class CRigScene : public CFormScene
{
    public:

    GUI::CGUIContext* context;
    GUI::CWidget* holder;
    GUI::CLightRigForm form;

    explicit CRigScene( GUI::CGUIContext* guiContext, Int32 width = 384 )
        : CFormScene()
        , context( guiContext )
        , holder( GUCEF_NULL )
        , form()
    {
        GUI::CWidget* screen = MakeScreen( context );
        holder = context->CreateWidget( "Panel", "RightPanel", screen );
        holder->SetProperty( "Position", "1,-" + CORE::Int32ToString( width ) + " 0,0" );
        holder->SetProperty( "Size", "0," + CORE::Int32ToString( width ) + " 1,0" );
        form.Build( holder );
        form.SetMaxLights( 8 );
        form.SetRigNames( RigNames() );
        CORE::CDataNode rig;
        MakeRig( rig );
        form.SetRig( rig );
        form.SetRigHasBuiltInOrigin( true );
        context->RenderFrame( 16 );
    }
};

/** A context large enough to see the whole form without scrolling it */
class CTallScene
{
    public:

    GUI::TGuiContextPtr contextPtr;
    CRigScene* scene;

    CTallScene( void ) : contextPtr( CreateFormContext() ), scene( GUCEF_NULL )
    {
        GUI::CGUIContext* context = contextPtr->AsGUIContext();
        context->SetLogicalResolution( 800, 1000 );
        scene = new CRigScene( context );
    }

    ~CTallScene()
    {
        delete scene;
    }

    GUI::CGUIContext* Context( void )   { return scene->context; }
    GUI::CLightRigForm& Form( void )    { return scene->form; }
    GUI::CWidget* Widget( const char* name ) { return scene->form.GetWidget( name ); }

    void Click( const char* name )
    {
        Context()->RenderFrame( 600 );
        ClickWidget( Context(), Widget( name ) );
    }

    /** A click on a row of the list of lights, at 'x' pixels from its left */
    void ClickLight( Int32 row, Int32 x )
    {
        Context()->RenderFrame( 600 );
        GUI::CListbox* list = static_cast< GUI::CListbox* >( Widget( "Lights" ) );
        const GUI::CRect rect = list->GetRect();
        ClickAt( Context(), rect.left + x, rect.top + row * list->GetRowHeight() + list->GetRowHeight() / 2 );
    }

    CORE::CString Row( UInt32 index )
    {
        CORE::CString text;
        static_cast< GUI::CListbox* >( Widget( "Lights" ) )->GetLineAtIndex( index, text );
        return text;
    }

    bool IsEnabled( const char* name )
    {
        return Widget( name )->GetBoolProperty( GUI::EWidgetProperty_Enabled );
    }
};

CORE::CString
LastName( const CEventRecorder& recorder )
{
    CORE::TCloneableString* data = recorder.Last< CORE::TCloneableString >();
    return GUCEF_NULL != data ? CORE::CString( *data ) : CORE::CString( "<no data>" );
}

CFormScene*
BuildRigScene( GUI::CGUIContext* context )
{
    return new CRigScene( context );
}

/** Registers the user interface font as "Test" when the FreeType plugin is there, and gives the theme that uses it */
bool
UseUiFont( GUI::CGUIContext* context )
{
    const bool haveFont = LoadFreeTypeFontPlugin() && GUI::CGuiGlobal::Instance()->MountData() &&
                          context->RegisterFont( "Test", GUI::CGuiGlobal::DefaultUiFontPath, 16 );
    if ( !haveFont )
        context->RegisterFont( "Test", MakeLayoutLintFont() );
    CORE::CDataNode theme;
    GUI::BuildDarkTheme( theme, "Test" );
    context->SetTheme( theme );
    return haveFont;
}

/** The names of the widgets below 'widget' whose own text is drawn shortened */
void
FindElided( GUI::CGUIContext& context, const GUI::CWidget& widget, CORE::CString& names )
{
    if ( !widget.IsVisible() )
        return;
    CORE::CString fullText;
    if ( GUI::CWidgetPainter::IsOwnTextElided( widget, context, fullText ) )
        names += widget.GetName() + " (" + fullText + ") ";
    const GUI::CWidget::TWidgetVector& children = widget.GetChildren();
    for ( UInt32 i=0; i<(UInt32)children.size(); ++i )
        FindElided( context, *children[ i ], names );
}

/** Writes the frame of the context to the folder GUCEF_TEST_FORM_DUMP names, when it is set */
void
DumpFrame( GUI::CGUIContext* context, const CORE::CString& name )
{
    const char* dumpEnv = getenv( "GUCEF_TEST_FORM_DUMP" );
    if ( GUCEF_NULL == dumpEnv || '\0' == *dumpEnv )
        return;
    IMAGE::TPixelMapPtr pixels;
    if ( context->CaptureFrame( pixels ) && !pixels.IsNULL() )
    {
        IMAGE::CImage dump( pixels );
        dump.Save( CORE::CombinePath( dumpEnv, name + ".png" ), "png" );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiLightRigFormTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.LightRigForm" );

    GUCEF_TESTFW_TESTCASE( "LightRig: A rig comes back as it went in, precision and values the schema does not name included" )
    try
    {
        CTallScene tall;
        CEventRecorder edited( &tall.Form(), TForm::RigEditedEvent );
        CORE::CDataNode in;
        MakeRig( in );
        ASSERT_TRUE( tall.Form().SetRig( in ) );
        ASSERT_TRUE( "Three point" == tall.Form().GetRigName() && 3 == tall.Form().GetLightCount() && 0 == tall.Form().GetSelectedLight() );

        CORE::CDataNode out;
        ASSERT_TRUE( tall.Form().GetRig( out ) );
        ASSERT_TRUE( TForm::RigNodeName == out.GetName() && "somebody" == RigText( out, "author" ) );
        ASSERT_TRUE( RigText( in, TForm::AmbientAttribute ) == RigText( out, TForm::AmbientAttribute ) );
        ASSERT_TRUE( "2048" == RigText( out, TForm::ShadowMapSizeAttribute ) && "false" == RigText( out, TForm::ShadowsAttribute ).Lowercase() );
        const CORE::CString* fields[ 14 ] = { &TForm::NameAttribute, &TForm::TypeAttribute, &TForm::SpaceAttribute, &TForm::EnabledAttribute,
                                              &TForm::AzimuthAttribute, &TForm::ElevationAttribute, &TForm::DistanceAttribute, &TForm::ColourAttribute,
                                              &TForm::IntensityAttribute, &TForm::SpecularFactorAttribute, &TForm::RangeAttribute,
                                              &TForm::SpotInnerAttribute, &TForm::SpotOuterAttribute, &TForm::CastShadowsAttribute };
        for ( UInt32 l=0; l<3; ++l )
        {
            const CORE::CDataNode* before = LightNode( in, l );
            const CORE::CDataNode* after = LightNode( out, l );
            ASSERT_TRUE( GUCEF_NULL != before && GUCEF_NULL != after );
            for ( UInt32 f=0; f<14 && GUCEF_NULL != before && GUCEF_NULL != after; ++f )
                ASSERT_TRUE( RigText( *before, *fields[ f ] ) == RigText( *after, *fields[ f ] ) );
        }
        ASSERT_TRUE( GUCEF_NULL == LightNode( out, 3 ) );

        // what the form wrote reads the same again, and also below a node that holds the rig
        CORE::CDataNode holding( "Settings", GUCEF_DATATYPE_OBJECT );
        holding.AddChild( out );
        ASSERT_TRUE( tall.Form().SetRig( holding ) );
        CORE::CDataNode again;
        ASSERT_TRUE( tall.Form().GetRig( again ) && 3 == tall.Form().GetLightCount() );
        ASSERT_TRUE( RigText( *LightNode( out, 1 ), TForm::ColourAttribute ) == RigText( *LightNode( again, 1 ), TForm::ColourAttribute ) );

        // showing a rig is no edit
        ASSERT_TRUE( 0 == edited.count );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightRig: Light nodes below the rig and values as child nodes are read, with defaults and ranges" )
    try
    {
        CTallScene tall;
        CORE::CDataNode rig;
        rig.SetName( TForm::RigNodeName );
        rig.AddChild( TForm::NameAttribute, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( CORE::CString( "Loose" ) ) );
        rig.SetAttribute( TForm::AmbientAttribute, CORE::CString( "#ff8000" ) );
        rig.SetAttribute( TForm::ShadowMapSizeAttribute, (UInt32) 999 );
        CORE::CDataNode* light = rig.AddChild( TForm::LightNodeName, GUCEF_DATATYPE_OBJECT );
        light->AddChild( TForm::AzimuthAttribute, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( CORE::CString( "500" ) ) );
        light->SetAttribute( TForm::TypeAttribute, CORE::CString( "laser" ) );
        light->SetAttribute( TForm::IntensityAttribute, CORE::CString( "bright" ) );
        light->SetAttribute( TForm::SpotInnerAttribute, CORE::CString( "90" ) );
        light->SetAttribute( TForm::SpotOuterAttribute, CORE::CString( "60" ) );

        ASSERT_TRUE( tall.Form().SetRig( rig ) );
        ASSERT_TRUE( "Loose" == tall.Form().GetRigName() && 1 == tall.Form().GetLightCount() );
        ASSERT_TRUE( "2048" == tall.Form().GetRigValue( TForm::ShadowMapSizeAttribute ) );
        ASSERT_TRUE( "#ff8000" == tall.Form().GetRigValue( TForm::AmbientAttribute ) );
        ASSERT_TRUE( tall.Form().GetAmbientField()->GetColour() == GUI::CColour( 255, 128, 0 ) );
        ASSERT_TRUE( "180" == tall.Form().GetLightValue( 0, TForm::AzimuthAttribute ) );
        ASSERT_TRUE( TForm::TypeDirectional == tall.Form().GetLightValue( 0, TForm::TypeAttribute ) );
        ASSERT_TRUE( TForm::SpaceCamera == tall.Form().GetLightValue( 0, TForm::SpaceAttribute ) );
        ASSERT_TRUE( "1" == tall.Form().GetLightValue( 0, TForm::IntensityAttribute ) );
        ASSERT_TRUE( "30" == tall.Form().GetLightValue( 0, TForm::ElevationAttribute ) );
        ASSERT_TRUE( "1,1,1" == tall.Form().GetLightValue( 0, TForm::ColourAttribute ) );
        ASSERT_TRUE( "60" == tall.Form().GetLightValue( 0, TForm::SpotInnerAttribute ) );
        ASSERT_TRUE( "Light" == tall.Form().GetLightValue( 0, TForm::NameAttribute ) && tall.Form().IsLightEnabled( 0 ) );

        // the lights are written as the list
        CORE::CDataNode out;
        ASSERT_TRUE( tall.Form().GetRig( out ) );
        ASSERT_TRUE( GUCEF_NULL == out.FindChild( TForm::LightNodeName ) && GUCEF_NULL != LightNode( out, 0 ) );

        // no rig node: the form keeps what it has
        CORE::CDataNode other( "Other", GUCEF_DATATYPE_OBJECT );
        ASSERT_FALSE( tall.Form().SetRig( other ) );
        ASSERT_TRUE( "Loose" == tall.Form().GetRigName() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightRig: The rig picker and buttons tell the application what the user wants" )
    try
    {
        CTallScene tall;
        CEventRecorder selected( &tall.Form(), TForm::RigSelectedEvent );
        CEventRecorder save( &tall.Form(), TForm::RigSaveRequestedEvent );
        CEventRecorder rename( &tall.Form(), TForm::RigRenameRequestedEvent );
        CEventRecorder remove( &tall.Form(), TForm::RigDeleteRequestedEvent );
        CEventRecorder reset( &tall.Form(), TForm::RigResetRequestedEvent );
        CEventRecorder edited( &tall.Form(), TForm::RigEditedEvent );
        ASSERT_TRUE( "Three point" == tall.Widget( "Rig" )->GetProperty( GUI::EWidgetProperty_Text ) );
        ASSERT_TRUE( 4 == tall.Form().GetRigNames().size() );

        tall.Click( "SaveAs" );
        tall.Click( "Rename" );
        tall.Click( "Delete" );
        tall.Click( "Reset" );
        ASSERT_TRUE( 1 == save.count && 1 == rename.count && 1 == remove.count && 1 == reset.count );
        ASSERT_TRUE( "Three point" == LastName( save ) && "Three point" == LastName( reset ) );

        // reset is offered for a rig with a built-in original only
        tall.Form().SetRigHasBuiltInOrigin( false );
        ASSERT_FALSE( tall.IsEnabled( "Reset" ) );
        tall.Click( "Reset" );
        ASSERT_TRUE( 1 == reset.count );

        // a pick is told; the application gives the rig
        ASSERT_TRUE( tall.Widget( "Rig" )->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "3" ) );
        ASSERT_TRUE( 1 == selected.count && "Dim" == LastName( selected ) && "Three point" == tall.Form().GetRigName() );
        CORE::CDataNode dim;
        MakeRig( dim );
        dim.SetAttribute( TForm::NameAttribute, CORE::CString( "Dim" ) );
        ASSERT_TRUE( tall.Form().SetRig( dim ) );
        ASSERT_TRUE( 1 == selected.count && 0 == edited.count && "Dim" == tall.Widget( "Rig" )->GetProperty( GUI::EWidgetProperty_Text ) );

        // a rig without a name has nothing to rename or delete
        CORE::CDataNode unnamed( TForm::RigNodeName, GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( tall.Form().SetRig( unnamed ) );
        ASSERT_TRUE( tall.IsEnabled( "SaveAs" ) );
        ASSERT_FALSE( tall.IsEnabled( "Rename" ) );
        ASSERT_FALSE( tall.IsEnabled( "Delete" ) );
        ASSERT_FALSE( tall.IsEnabled( "RemoveLight" ) );
        ASSERT_FALSE( tall.IsEnabled( "DuplicateLight" ) );
        ASSERT_FALSE( tall.Widget( "LightValues" )->IsVisible() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightRig: Add, Duplicate and Remove change the lights, up to the limit the application gives" )
    try
    {
        CTallScene tall;
        CEventRecorder edited( &tall.Form(), TForm::RigEditedEvent );

        tall.Click( "AddLight" );
        ASSERT_TRUE( 4 == tall.Form().GetLightCount() && 3 == tall.Form().GetSelectedLight() && 1 == edited.count );
        ASSERT_TRUE( "Light" == tall.Form().GetLightValue( 3, TForm::NameAttribute ) && "Three point" == LastName( edited ) );
        ASSERT_TRUE( "3" == tall.Form().GetLightValue( 3, TForm::DistanceAttribute ) && "45" == tall.Form().GetLightValue( 3, TForm::SpotOuterAttribute ) );

        ASSERT_TRUE( tall.Form().SelectLight( 0 ) );
        tall.Click( "DuplicateLight" );
        ASSERT_TRUE( 5 == tall.Form().GetLightCount() && 1 == tall.Form().GetSelectedLight() && 2 == edited.count );
        ASSERT_TRUE( "Key copy" == tall.Form().GetLightValue( 1, TForm::NameAttribute ) && "Fill" == tall.Form().GetLightValue( 2, TForm::NameAttribute ) );
        ASSERT_TRUE( tall.Form().GetLightValue( 0, TForm::AzimuthAttribute ) == tall.Form().GetLightValue( 1, TForm::AzimuthAttribute ) );

        tall.Click( "RemoveLight" );
        ASSERT_TRUE( 4 == tall.Form().GetLightCount() && 1 == tall.Form().GetSelectedLight() && 3 == edited.count );
        ASSERT_TRUE( "Fill" == tall.Form().GetLightValue( 1, TForm::NameAttribute ) );

        // up to eight
        for ( UInt32 i=4; i<8; ++i )
            ASSERT_TRUE( tall.Form().AddLight() );
        ASSERT_TRUE( 8 == tall.Form().GetLightCount() && "Light 5" == tall.Form().GetLightValue( 7, TForm::NameAttribute ) );
        ASSERT_FALSE( tall.Form().AddLight() );
        ASSERT_FALSE( tall.Form().DuplicateLight() );
        ASSERT_FALSE( tall.IsEnabled( "AddLight" ) );
        ASSERT_FALSE( tall.IsEnabled( "DuplicateLight" ) );
        ASSERT_TRUE( "A rig holds at most 8 lights" == tall.Widget( "AddLight" )->GetProperty( GUI::EWidgetProperty_Tooltip ) );
        const UInt32 before = edited.count;
        tall.Click( "AddLight" );
        ASSERT_TRUE( 8 == tall.Form().GetLightCount() && before == edited.count );
        ASSERT_TRUE( tall.Form().RemoveLight() );
        ASSERT_TRUE( tall.IsEnabled( "AddLight" ) && tall.IsEnabled( "DuplicateLight" ) );

        // without a limit there is none; removing all leaves nothing to show
        tall.Form().SetMaxLights( 0 );
        ASSERT_TRUE( tall.Form().AddLight() && tall.Form().AddLight() && tall.Form().AddLight() && 10 == tall.Form().GetLightCount() );
        while ( tall.Form().RemoveLight() ) {}
        ASSERT_TRUE( 0 == tall.Form().GetLightCount() && -1 == tall.Form().GetSelectedLight() );
        ASSERT_FALSE( tall.Widget( "LightValues" )->IsVisible() );
        ASSERT_TRUE( tall.Form().AddLight() && tall.Widget( "LightValues" )->IsVisible() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightRig: The box in front of a light and the Space key switch it on and off; a click on the rest selects it" )
    try
    {
        CTallScene tall;
        CEventRecorder edited( &tall.Form(), TForm::RigEditedEvent );
        ASSERT_TRUE( 0 == tall.Row( 0 ).HasSubstr( "[x] Key" ) );

        tall.ClickLight( 1, 150 );
        ASSERT_TRUE( 1 == tall.Form().GetSelectedLight() && tall.Form().IsLightEnabled( 1 ) && 0 == edited.count );
        ASSERT_TRUE( "Fill" == tall.Form().GetInspector()->GetValue( TForm::NameAttribute ) );

        tall.ClickLight( 2, 8 );
        ASSERT_TRUE( 2 == tall.Form().GetSelectedLight() && !tall.Form().IsLightEnabled( 2 ) && 1 == edited.count );
        ASSERT_TRUE( 0 == tall.Row( 2 ).HasSubstr( "[  ] Rim" ) );
        ASSERT_TRUE( "false" == tall.Form().GetInspector()->GetValue( TForm::EnabledAttribute ) );

        tall.Context()->SetFocus( tall.Widget( "Lights" ) );
        PressKey( tall.Context(), INPUT::KEYCODE_SPACE );
        ASSERT_TRUE( tall.Form().IsLightEnabled( 2 ) && 2 == edited.count && 0 == tall.Row( 2 ).HasSubstr( "[x] Rim" ) );

        // the arrows move through the lights, and the values follow
        PressKey( tall.Context(), INPUT::KEYCODE_UP );
        ASSERT_TRUE( 1 == tall.Form().GetSelectedLight() && "Fill" == tall.Form().GetInspector()->GetValue( TForm::NameAttribute ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightRig: The values of a light are checked against their ranges and written to the rig; the others keep their text" )
    try
    {
        CTallScene tall;
        CEventRecorder edited( &tall.Form(), TForm::RigEditedEvent );
        GUI::CPropertyInspectorForm* inspector = tall.Form().GetInspector();
        ASSERT_TRUE( 14 == inspector->GetRowCount() && TForm::NameAttribute == inspector->GetRowPath( 0 ) && TForm::CastShadowsAttribute == inspector->GetRowPath( 13 ) );
        ASSERT_FALSE( inspector->GetWidget( "Apply" )->IsVisible() );

        CORE::CString problem;
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::AzimuthAttribute, "181", &problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::ElevationAttribute, "-91" ) );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::DistanceAttribute, "0" ) );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::IntensityAttribute, "11" ) );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::SpecularFactorAttribute, "2.5" ) );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::RangeAttribute, "1001" ) );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::SpotInnerAttribute, "46" ) );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::SpotOuterAttribute, "29" ) );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::SpotOuterAttribute, "180" ) );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::TypeAttribute, "laser" ) );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::NameAttribute, " " ) );
        ASSERT_TRUE( 0 == edited.count );

        // the inner angle follows the outer one
        ASSERT_TRUE( tall.Form().SetLightValue( TForm::SpotOuterAttribute, "100" ) );
        ASSERT_TRUE( tall.Form().SetLightValue( TForm::SpotInnerAttribute, "90" ) );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::SpotOuterAttribute, "80" ) );
        ASSERT_TRUE( 2 == edited.count );

        ASSERT_TRUE( tall.Form().SetLightValue( TForm::AzimuthAttribute, "45" ) );
        ASSERT_TRUE( "45.00" == tall.Form().GetLightValue( 0, TForm::AzimuthAttribute ) );
        ASSERT_TRUE( "32.04812240600586" == tall.Form().GetLightValue( 0, TForm::ElevationAttribute ) );
        ASSERT_TRUE( "1,0.9700000286102295,0.9200000166893005" == tall.Form().GetLightValue( 0, TForm::ColourAttribute ) );

        ASSERT_TRUE( tall.Form().SetLightValue( TForm::ColourAttribute, "#ff0000" ) );
        ASSERT_TRUE( "1,0,0" == tall.Form().GetLightValue( 0, TForm::ColourAttribute ) );
        ASSERT_TRUE( tall.Form().SetLightValue( TForm::NameAttribute, "Sun" ) );
        ASSERT_TRUE( 0 == tall.Row( 0 ).HasSubstr( "[x] Sun" ) );
        ASSERT_TRUE( tall.Form().SetLightValue( TForm::SpaceAttribute, TForm::SpaceWorld ) );
        ASSERT_TRUE( tall.Row( 0 ).HasSubstr( "world" ) > 0 );

        // a point light casts no shadows
        ASSERT_FALSE( inspector->GetDescriptor( TForm::CastShadowsAttribute )->readOnly );
        ASSERT_TRUE( tall.Form().SetLightValue( TForm::TypeAttribute, TForm::TypePoint ) );
        ASSERT_TRUE( inspector->GetDescriptor( TForm::CastShadowsAttribute )->readOnly );
        ASSERT_TRUE( "Point lights cast no shadows" == inspector->GetDescriptor( TForm::CastShadowsAttribute )->tooltip );
        ASSERT_FALSE( tall.Form().SetLightValue( TForm::CastShadowsAttribute, "false" ) );
        ASSERT_TRUE( tall.Form().SetLightValue( TForm::TypeAttribute, TForm::TypeSpot ) );
        ASSERT_TRUE( tall.Form().SetLightValue( TForm::CastShadowsAttribute, "false" ) );
        ASSERT_TRUE( "false" == tall.Form().GetLightValue( 0, TForm::CastShadowsAttribute ).Lowercase() );

        // an edit of the user in the list of values
        const UInt32 before = edited.count;
        tall.Context()->RenderFrame( 600 );
        ASSERT_TRUE( inspector->SelectPath( TForm::IntensityAttribute ) );
        tall.Context()->SetFocus( inspector->GetGrid() );
        tall.Context()->InjectText( "2.5" );
        PressKey( tall.Context(), INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( before + 1 == edited.count && "2.50" == tall.Form().GetLightValue( 0, TForm::IntensityAttribute ) );

        // the type picked in the list of values: the ranges and the read only value follow with the next frame
        ASSERT_TRUE( inspector->SelectPath( TForm::TypeAttribute ) );
        PressKey( tall.Context(), INPUT::KEYCODE_F2 );
        tall.Context()->InjectText( "p" );
        PressKey( tall.Context(), INPUT::KEYCODE_RETURN );
        const CORE::CString cursor = inspector->GetSelectedPath();
        tall.Context()->RenderFrame( 16 );
        ASSERT_TRUE( TForm::TypePoint == tall.Form().GetLightValue( 0, TForm::TypeAttribute ) );
        ASSERT_TRUE( inspector->GetDescriptor( TForm::CastShadowsAttribute )->readOnly );
        ASSERT_TRUE( !cursor.IsNULLOrEmpty() && cursor == inspector->GetSelectedPath() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightRig: Ambient colour, shadows and the shadow map size are edits of the rig; a saved layout of the form works again" )
    try
    {
        CTallScene tall;
        CEventRecorder edited( &tall.Form(), TForm::RigEditedEvent );
        ASSERT_TRUE( tall.Form().GetAmbientField()->GetColour() == GUI::CColour( 31, 31, 31 ) );
        ASSERT_TRUE( tall.Form().GetAmbientField()->EnterColourText( "255,0,0" ) );
        ASSERT_TRUE( 1 == edited.count && "1,0,0" == tall.Form().GetRigValue( TForm::AmbientAttribute ) );

        ASSERT_FALSE( tall.IsEnabled( "ShadowMapSize" ) );
        tall.Click( "Shadows" );
        ASSERT_TRUE( 2 == edited.count && "true" == tall.Form().GetRigValue( TForm::ShadowsAttribute ).Lowercase() && tall.IsEnabled( "ShadowMapSize" ) );
        ASSERT_TRUE( tall.Widget( "ShadowMapSize" )->ChangeValueByUser( GUI::EWidgetProperty_SelectedIndex, "2" ) );
        ASSERT_TRUE( 3 == edited.count && "4096" == tall.Form().GetRigValue( TForm::ShadowMapSizeAttribute ) );

        CORE::CDataNode layout;
        ASSERT_TRUE( tall.Form().SaveLayout( layout ) );
        ASSERT_TRUE( tall.Form().LoadLayout( layout ) );
        tall.Context()->RenderFrame( 16 );
        ASSERT_TRUE( GUCEF_NULL != tall.Form().GetInspector() && 14 == tall.Form().GetInspector()->GetRowCount() );
        ASSERT_TRUE( GUCEF_NULL != tall.Form().GetAmbientField() && tall.Form().GetAmbientField()->GetColour() == GUI::CColour( 255, 0, 0 ) );
        tall.Click( "AddLight" );
        ASSERT_TRUE( 4 == edited.count && 4 == tall.Form().GetLightCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LightRig: At the widths of a right panel no text is cut and the lint finds nothing, with the user interface font" )
    try
    {
        const Int32 widths[ 2 ] = { 384, 440 };
        for ( UInt32 w=0; w<2; ++w )
        {
            GUI::TGuiContextPtr contextPtr = CreateNullContext();
            GUI::CGUIContext* context = contextPtr->AsGUIContext();
            context->SetLogicalResolution( 640, 1000 );
            const bool uiFont = UseUiFont( context );
            CRigScene scene( context, widths[ w ] );
            for ( UInt32 i=0; i<3; ++i )
                context->RenderFrame( 600 );

            CORE::CString elided;
            FindElided( *context, *scene.form.GetRootWidget(), elided );
            if ( uiFont )
            {
                if ( !elided.IsNULLOrEmpty() )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LightRig at " << widths[ w ] << ": cut texts: " << elided );
                ASSERT_TRUE( elided.IsNULLOrEmpty() );
            }
            GUI::CLayoutLint lint;
            GUI::TLayoutLintFindingVector findings;
            lint.Run( *context, GUI::CLayoutLintOptions(), findings );
            const UInt32 serious = GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING );
            if ( 0 != serious )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LightRig at " << widths[ w ] << ": " << GUI::CLayoutLint::Report( findings ) );
            ASSERT_TRUE( 0 == serious || !uiFont );
            DumpFrame( context, "light_rig_form_" + CORE::Int32ToString( widths[ w ] ) );

            // with the popup of the ambient colour open
            ASSERT_TRUE( scene.form.GetAmbientField()->OpenPopup() );
            context->RenderFrame( 600 );
            DumpFrame( context, "light_rig_form_" + CORE::Int32ToString( widths[ w ] ) + "_popup" );
            scene.form.GetAmbientField()->ClosePopup();

            // a font of twice the size after the form was built: the rows follow, and nothing is cut away
            if ( uiFont )
            {
                context->SetLogicalResolution( 1920, 1080 );
                ASSERT_TRUE( context->RegisterFont( "Test", GUI::CGuiGlobal::DefaultUiFontPath, 32 ) );
                for ( UInt32 i=0; i<3; ++i )
                    context->RenderFrame( 600 );
                scene.holder->SetProperty( "Position", "1,-" + CORE::Int32ToString( 2 * widths[ w ] ) + " 0,0" );
                scene.holder->SetProperty( "Size", "0," + CORE::Int32ToString( widths[ w ] ) + " 1,0" );
                for ( UInt32 i=0; i<3; ++i )
                    context->RenderFrame( 600 );
                findings.clear();
                lint.Run( *context, GUI::CLayoutLintOptions(), findings );
                const UInt32 scaled = GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING );
                if ( 0 != scaled )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LightRig at " << widths[ w ] << ", text scale 2: " << GUI::CLayoutLint::Report( findings ) );
                ASSERT_TRUE( 0 == scaled );
                DumpFrame( context, "light_rig_form_" + CORE::Int32ToString( widths[ w ] ) + "_text2" );
                ASSERT_TRUE( scene.form.GetAmbientField()->OpenPopup() );
                for ( UInt32 i=0; i<3; ++i )
                    context->RenderFrame( 600 );
                // the popup alone: the rows it covers are not seen
                GUI::CLayoutLintOptions popupOnly;
                popupOnly.root = context->GetPopup();
                findings.clear();
                lint.Run( *context, popupOnly, findings );
                ASSERT_TRUE( 0 == GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING ) );
                if ( 0 != GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING ) )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LightRig popup at " << widths[ w ] << ", text scale 2: " << GUI::CLayoutLint::Report( findings ) );
                DumpFrame( context, "light_rig_form_" + CORE::Int32ToString( widths[ w ] ) + "_text2_popup" );
                scene.form.GetAmbientField()->ClosePopup();
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    RunFormRenderTests( "light rig", &BuildRigScene );
    RunFormLintBaseline( "LightRig", &BuildRigScene );
}

/*-------------------------------------------------------------------------*/

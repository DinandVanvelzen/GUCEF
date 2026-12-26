/*
 *  gucefVECTORGFX_TestApp: Tests of the types, ports, connections and rules of a board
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestBoardModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

namespace {

/** Every letter is a box of 0.5 em with an advance of 0.6 em */
class CBoardFont : public CGlyphOutlineFont
{
    public:

    CBoardFont( void ) : CGlyphOutlineFont() {}

    virtual CGlyphFontMetrics GetMetrics( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        CGlyphFontMetrics metrics;
        metrics.SetAscent( 0.8 );
        metrics.SetDescent( 0.2 );
        metrics.SetLineGap( 0.1 );
        metrics.SetCapHeight( 0.7 );
        return metrics;
    }

    virtual bool HasGlyph( UInt32 codePoint ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return true;
    }

    virtual bool GetGlyph( UInt32 codePoint, CShapePath& outline, Float64& advance ) const GUCEF_VIRTUAL_OVERRIDE
    {
        advance = 32 == codePoint ? 0.3 : 0.6;
        if ( 32 != codePoint )
            AddRectangle( outline, 0.05, -0.7, 0.5, 0.7 );
        return true;
    }

    virtual Float64 GetKerning( UInt32 left, UInt32 right ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return 0.0;
    }
};

/*-------------------------------------------------------------------------*/

CBoardPort
MakePort( const char* id, EBoardDirection direction, const char* typeId, UInt32 capacity )
{
    CBoardPort port;
    port.SetId( id );
    port.SetName( id );
    port.SetDirection( direction );
    port.SetTypeId( typeId );
    port.SetCapacity( capacity );
    return port;
}

/*-------------------------------------------------------------------------*/

CBoardElementType
MakeNodeType( const char* id )
{
    CBoardElementType type;
    type.SetId( id );
    type.SetName( id );
    type.SetCategory( "tests" );
    type.SetTitleProperty( CSceneProperties::Name );
    type.SetIsNode( true );
    CScenePropertyDescriptor title;
    title.SetName( CSceneProperties::Name );
    title.SetType( SCENEVALUETYPE_TEXT );
    title.SetChangesSize( true );
    type.GetProperties().Add( title );
    return type;
}

/*-------------------------------------------------------------------------*/

bool
Allows( const CTestBoard& rig, UInt64 source, const char* sourcePort, UInt64 target, const char* targetPort, const char* code )
{
    CBoardConnectionRequest request;
    request.SetSource( CBoardConnectorEnd::AtPort( source, sourcePort ) );
    request.SetTarget( CBoardConnectorEnd::AtPort( target, targetPort ) );
    const CBoardConnectionAnswer answer = rig.board->CheckConnection( request );
    return code[ 0 ] == 0 ? answer.IsAllowed() : !answer.IsAllowed() && answer.GetCode() == code && !answer.GetText().IsNULLOrEmpty();
}

}

/*-------------------------------------------------------------------------*/

CTestBoard::CTestBoard( void )
    : document()
    , context()
    , board( GUCEF_NULL )
    , outcome()
    , shift( false )
    , control( false )
    , alt( false )
{
    context.SetDocument( &document );
    context.SetFont( TGlyphOutlineFontPtr( GUCEF_NEW CBoardFont() ) );
    context.GetElementTypes().RegisterBuiltIns();

    CBoardPortType flow;
    flow.SetId( "flow" );
    flow.GetAcceptsTypes().push_back( "list" );
    context.GetPortTypes().Register( flow );
    CBoardPortType list;
    list.SetId( "list" );
    list.SetIsOrdered( true );
    context.GetPortTypes().Register( list );
    CBoardPortType other;
    other.SetId( "other" );
    context.GetPortTypes().Register( other );

    CBoardElementType step = MakeNodeType( "step" );
    step.GetKeywords().push_back( "action" );
    step.GetPorts().push_back( MakePort( "in", BOARDDIRECTION_INPUT, "flow", 0 ) );
    step.GetPorts().push_back( MakePort( "out", BOARDDIRECTION_OUTPUT, "flow", 0 ) );
    CBoardZone above;
    above.SetId( "above" );
    above.SetName( "Above" );
    above.SetIsAboveTitle( true );
    above.GetAcceptsTypes().push_back( "check" );
    step.GetZones().push_back( above );
    CBoardZone below;
    below.SetId( "below" );
    below.SetName( "Below" );
    below.SetCapacity( 2 );
    step.GetZones().push_back( below );
    context.GetElementTypes().Register( step );

    CBoardElementType choice = MakeNodeType( "choice" );
    choice.GetPorts().push_back( MakePort( "in", BOARDDIRECTION_INPUT, "flow", 1 ) );
    choice.GetPorts().push_back( MakePort( "out", BOARDDIRECTION_OUTPUT, "list", 0 ) );
    CBoardPort extra = MakePort( "extra", BOARDDIRECTION_OUTPUT, "flow", 0 );
    extra.SetFromProperty( "hasExtra" );
    choice.GetPorts().push_back( extra );
    CScenePropertyDescriptor hasExtra;
    hasExtra.SetName( "hasExtra" );
    hasExtra.SetType( SCENEVALUETYPE_BOOLEAN );
    hasExtra.SetChangesPorts( true );
    choice.GetProperties().Add( hasExtra );
    context.GetElementTypes().Register( choice );

    CBoardElementType source = MakeNodeType( "source" );
    source.GetPorts().push_back( MakePort( "out", BOARDDIRECTION_OUTPUT, "other", 0 ) );
    context.GetElementTypes().Register( source );

    CBoardElementType box = MakeNodeType( "box" );
    box.GetSizeRule().SetIsFromContent( false );
    box.GetPorts().push_back( MakePort( "in", BOARDDIRECTION_INPUT, "flow", 0 ) );
    box.GetPorts().push_back( MakePort( "out", BOARDDIRECTION_OUTPUT, "list", 0 ) );
    context.GetElementTypes().Register( box );

    CBoardElementType check = MakeNodeType( "check" );
    check.SetIsNode( false );
    check.SetIsAttachment( true );
    CScenePropertyDescriptor level;
    level.SetName( "level" );
    level.SetType( SCENEVALUETYPE_NUMBER );
    level.SetMinimum( 0.0 );
    level.SetMaximum( 10.0 );
    level.SetChangesSize( true );
    check.GetProperties().Add( level );
    check.GetTextProperties().push_back( "level" );
    context.GetElementTypes().Register( check );
    check.SetId( "tag" );
    check.SetName( "tag" );
    context.GetElementTypes().Register( check );

    board = GUCEF_NEW CBoardController( context );
    board->RegisterBuiltInTools();
    board->GetView().GetViewport().SetViewSize( 1600, 1200 );
}

CTestBoard::~CTestBoard()
{
    GUCEF_DELETE board;
}

UInt64
CTestBoard::Add( const char* typeId, Float64 x, Float64 y, const char* title )
{
    CSceneElement element( document.MakeElementId(), typeId );
    element.SetProperty( CSceneProperties::Order, CSceneValue::FromText( document.MakeOrderAtEnd( 0 ) ) );
    element.SetProperty( CSceneProperties::Position, CSceneValue::FromPair( x, y ) );
    if ( 0 != title[ 0 ] )
        element.SetProperty( element.GetTypeId().HasSubstr( "shape" ) >= 0 || element.GetTypeId() == CBoardElementType::Note ? CSceneProperties::Text : CSceneProperties::Name, CSceneValue::FromText( title ) );
    CORE::CString reason;
    return board->ApplyFromApplication( CSceneOperation::MakeCreate( element ), reason ) ? element.GetId() : 0;
}

UInt64
CTestBoard::AddRow( const char* typeId, UInt64 nodeId, const char* zoneId, const char* title )
{
    CSceneElement element( document.MakeElementId(), typeId );
    element.SetProperty( CSceneProperties::Parent, CSceneValue::FromText( CSceneId::ToText( nodeId ) ) );
    element.SetProperty( CSceneProperties::Order, CSceneValue::FromText( document.MakeOrderAtEnd( nodeId ) ) );
    element.SetProperty( CSceneProperties::Zone, CSceneValue::FromText( zoneId ) );
    if ( 0 != title[ 0 ] )
        element.SetProperty( CSceneProperties::Name, CSceneValue::FromText( title ) );
    return Propose( CSceneOperation::MakeCreate( element ) ) ? element.GetId() : 0;
}

UInt64
CTestBoard::Connect( UInt64 sourceId, UInt64 targetId, const char* sourcePort, const char* targetPort )
{
    CSceneOperation batch;
    if ( !CBoardCommands::MakeConnect( *board, CBoardConnectorEnd::AtPort( sourceId, sourcePort ), CBoardConnectorEnd::AtPort( targetId, targetPort ), batch ) || !Propose( batch ) )
        return 0;
    return batch.GetOperations().front().GetElements()[ 0 ].GetId();
}

bool
CTestBoard::Set( UInt64 id, const CORE::CString& property, const CSceneValue& value )
{
    return Propose( CSceneOperation::MakeSet( id, property, value ) );
}

bool
CTestBoard::Propose( const CSceneOperation& batch )
{
    return board->Propose( batch, outcome );
}

void
CTestBoard::GetPixel( UInt64 id, Float64 partX, Float64 partY, Float64& x, Float64& y ) const
{
    CSceneRect bounds;
    board->GetMeasure().GetBounds( context, id, bounds );
    board->GetView().GetViewport().ToView( bounds.GetX() + bounds.GetWidth() * partX, bounds.GetY() + bounds.GetHeight() * partY, x, y );
}

bool
CTestBoard::GetPortPixel( UInt64 id, const char* portId, Float64& x, Float64& y ) const
{
    CVector2D position;
    EBoardSide side = BOARDSIDE_AUTO;
    if ( !board->GetMeasure().GetPortPosition( context, CBoardConnectorEnd::AtPort( id, portId ), position, side ) )
        return false;
    board->GetView().GetViewport().ToView( position.x, position.y, x, y );
    return true;
}

bool
CTestBoard::Pointer( EBoardInputEventType type, Float64 x, Float64 y )
{
    CBoardInputEvent event;
    event.SetType( type );
    event.SetX( x );
    event.SetY( y );
    event.SetButton( BOARDINPUTEVENTTYPE_POINTER_MOVE == type ? BOARDPOINTERBUTTON_NONE : BOARDPOINTERBUTTON_LEFT );
    event.SetIsShiftDown( shift );
    event.SetIsControlDown( control );
    event.SetIsAltDown( alt );
    return board->HandleEvent( event );
}

void
CTestBoard::Drag( Float64 fromX, Float64 fromY, Float64 toX, Float64 toY )
{
    Pointer( BOARDINPUTEVENTTYPE_POINTER_DOWN, fromX, fromY );
    for ( UInt32 i=1; i<=3; ++i )
        Pointer( BOARDINPUTEVENTTYPE_POINTER_MOVE, fromX + ( toX - fromX ) * i / 3.0, fromY + ( toY - fromY ) * i / 3.0 );
    Pointer( BOARDINPUTEVENTTYPE_POINTER_UP, toX, toY );
}

void
CTestBoard::Click( Float64 x, Float64 y )
{
    Pointer( BOARDINPUTEVENTTYPE_POINTER_DOWN, x, y );
    Pointer( BOARDINPUTEVENTTYPE_POINTER_UP, x, y );
}

bool
CTestBoard::Key( const char* name, bool withControl )
{
    CBoardInputEvent event;
    event.SetType( BOARDINPUTEVENTTYPE_KEY_DOWN );
    event.SetKey( name );
    event.SetIsShiftDown( shift );
    event.SetIsControlDown( withControl || control );
    event.SetIsAltDown( alt );
    return board->HandleEvent( event );
}

const CSceneElement*
CTestBoard::Find( UInt64 id ) const
{
    return document.FindElement( id );
}

bool
CTestBoard::HasPosition( UInt64 id, Float64 x, Float64 y ) const
{
    Float64 ownX = 0.0;
    Float64 ownY = 0.0;
    return document.GetAbsolutePosition( id, ownX, ownY ) && ownX == x && ownY == y;
}

UInt32
CTestBoard::CountOf( const CORE::CString& typeId ) const
{
    GUCEF::vector< UInt64 > ids;
    document.GetElementIds( ids );
    UInt32 count = 0;
    for ( size_t i=0; i<ids.size(); ++i )
        if ( Find( ids[ i ] )->GetTypeId() == typeId )
            ++count;
    return count;
}

CORE::CString
CTestBoard::GetAll( const CORE::CString& property ) const
{
    GUCEF::vector< UInt64 > ids;
    document.GetElementIds( ids );
    CORE::CString all;
    for ( size_t i=0; i<ids.size(); ++i )
    {
        const CSceneValue* value = Find( ids[ i ] )->FindProperty( property );
        all += CSceneId::ToText( ids[ i ] ) + "=" + ( GUCEF_NULL != value ? value->ToText() : CORE::CString() ) + ";";
    }
    return all;
}

CORE::CString
CTestBoard::GetOrders( void ) const
{
    return GetAll( CSceneProperties::ConnectionOrder ) + GetAll( CSceneProperties::Order );
}

CORE::CString
CTestBoard::GetPlaces( void ) const
{
    return GetAll( CSceneProperties::Position );
}

/*-------------------------------------------------------------------------*/

bool
LoadJsonCodec( void )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        return true;
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true ) )
        pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true );
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformBoardModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.BoardModel" );

    GUCEF_TESTFW_TESTCASE( "Board: each built in rule accepts and refuses" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 0, 0 );
        const UInt64 b = rig.Add( "step", 300, 0 );
        const UInt64 c = rig.Add( "choice", 600, 0 );
        const UInt64 s = rig.Add( "source", 0, 300 );
        const UInt64 shape = rig.Add( "shapeRectangle", 300, 300 );
        ASSERT_TRUE( 0 != a && 0 != b && 0 != c && 0 != s && 0 != shape );
        ASSERT_TRUE( Allows( rig, a, "out", b, "in", "" ) );
        ASSERT_TRUE( Allows( rig, a, "in", b, "in", "direction" ) );
        ASSERT_TRUE( Allows( rig, a, "out", b, "out", "direction" ) );
        ASSERT_TRUE( Allows( rig, a, "out", a, "in", "self" ) );
        ASSERT_TRUE( Allows( rig, s, "out", b, "in", "type" ) );
        ASSERT_TRUE( Allows( rig, a, "nothing", b, "in", "missing" ) );
        ASSERT_TRUE( Allows( rig, a, "out", 12345, "in", "missing" ) );
        ASSERT_TRUE( Allows( rig, a, "", b, "in", "port" ) );
        ASSERT_TRUE( Allows( rig, c, "out", b, "in", "" ) );
        ASSERT_TRUE( Allows( rig, shape, "", b, "in", "" ) );
        const UInt64 connection = rig.Connect( a, c );
        ASSERT_TRUE( 0 != connection );
        ASSERT_TRUE( Allows( rig, b, "out", c, "in", "capacity" ) );
        ASSERT_TRUE( 0 == rig.Connect( b, c ) && rig.outcome.GetCode() == "capacity" && !rig.outcome.IsApplied() );
        // the connection that is replaced does not count
        CBoardConnectionRequest request;
        request.SetSource( CBoardConnectorEnd::AtPort( b, "out" ) );
        request.SetTarget( CBoardConnectorEnd::AtPort( c, "in" ) );
        request.SetReplacedConnectorId( connection );
        ASSERT_TRUE( rig.board->CheckConnection( request ).IsAllowed() );
        // a port that a property asks for
        ASSERT_TRUE( Allows( rig, c, "extra", b, "in", "missing" ) );
        ASSERT_TRUE( rig.Set( c, "hasExtra", CSceneValue::FromBoolean( true ) ) );
        ASSERT_TRUE( Allows( rig, c, "extra", b, "in", "" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: the rules for trees and for graphs without circles" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 0, 0 );
        const UInt64 b = rig.Add( "step", 300, 0 );
        const UInt64 c = rig.Add( "step", 600, 0 );
        const UInt64 d = rig.Add( "step", 900, 0 );
        const CBoardAcyclicRule acyclic;
        const CBoardTreeRule tree;
        rig.context.GetConnectionRules().push_back( &acyclic );
        const UInt64 ab = rig.Connect( a, b );
        const UInt64 bc = rig.Connect( b, c );
        ASSERT_TRUE( 0 != ab && 0 != bc );
        ASSERT_TRUE( Allows( rig, c, "out", a, "in", "cycle" ) && 0 == rig.Connect( c, a ) );
        ASSERT_TRUE( 0 != rig.Connect( a, c ) );
        rig.context.GetConnectionRules().push_back( &tree );
        ASSERT_TRUE( 0 == rig.Connect( d, b ) && rig.outcome.GetCode() == "parent" );
        ASSERT_TRUE( 0 != rig.Connect( c, d ) );
        // another source for the one connection that there is
        CSceneOperation batch;
        ASSERT_TRUE( CBoardCommands::MakeReconnect( *rig.board, ab, true, CBoardConnectorEnd::AtPort( d, "out" ), batch ) );
        ASSERT_TRUE( !rig.Propose( batch ) && rig.outcome.GetCode() == "cycle" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: two documents have different types under one id" )
    try
    {
        CTestBoard first;
        CTestBoard second;
        CBoardElementType other;
        other.SetId( "step" );
        other.SetName( "something else" );
        other.SetIsNode( true );
        other.SetTitleProperty( CSceneProperties::Name );
        other.GetSizeRule().SetMinWidth( 400.0 );
        second.context.GetElementTypes().Register( other );
        const UInt64 a = first.Add( "step", 0, 0 );
        const UInt64 b = second.Add( "step", 0, 0 );
        CBoardMeasuredElement measuredA;
        CBoardMeasuredElement measuredB;
        ASSERT_TRUE( first.board->GetMeasure().Measure( first.context, a, measuredA ) && second.board->GetMeasure().Measure( second.context, b, measuredB ) );
        ASSERT_TRUE( 2 == measuredA.GetPorts().size() && 0 == measuredB.GetPorts().size() && 400.0 == measuredB.GetWidth() && measuredA.GetWidth() < 400.0 );
        // a common registry stands behind both, and the own one is asked first
        CBoardElementTypeRegistry common;
        CBoardElementType shared;
        shared.SetId( "shared" );
        common.Register( shared );
        shared.SetId( "step" );
        common.Register( shared );
        first.context.GetElementTypes().SetCommon( &common );
        ASSERT_TRUE( GUCEF_NULL != first.context.GetElementTypes().Find( "shared" ) && first.context.GetElementTypes().Find( "step" )->GetName() == "step" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: elements measure themselves from their content" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 10, 20, "AB" );
        CBoardMeasuredElement small;
        ASSERT_TRUE( rig.board->GetMeasure().Measure( rig.context, a, small ) );
        ASSERT_TRUE( rig.Set( a, CSceneProperties::Name, CSceneValue::FromText( "a title that is much longer than the smallest node" ) ) );
        CBoardMeasuredElement large;
        ASSERT_TRUE( rig.board->GetMeasure().Measure( rig.context, a, large ) && large.GetWidth() > small.GetWidth() );
        const UInt64 check = rig.AddRow( "check", a, "above", "one" );
        const UInt64 tag = rig.AddRow( "tag", a, "below", "two" );
        const UInt64 second = rig.AddRow( "check", a, "above", "three" );
        ASSERT_TRUE( 0 != check && 0 != tag && 0 != second );
        CBoardMeasuredElement rows;
        ASSERT_TRUE( rig.board->GetMeasure().Measure( rig.context, a, rows ) && 3 == rows.GetAttachments().size() && rows.GetHeight() > large.GetHeight() );
        ASSERT_TRUE( check == rows.GetAttachments()[ 0 ].GetElementId() && second == rows.GetAttachments()[ 1 ].GetElementId() && tag == rows.GetAttachments()[ 2 ].GetElementId() );
        ASSERT_TRUE( rows.GetAttachments()[ 1 ].GetRect().GetY() < rows.GetTitleRect().GetY() && rows.GetAttachments()[ 2 ].GetRect().GetY() > rows.GetTitleRect().GetY() );
        ASSERT_TRUE( rows.GetAttachments()[ 2 ].GetRect().GetY() + rows.GetAttachments()[ 2 ].GetRect().GetHeight() <= rows.GetHeight() );
        CSceneRect bounds;
        ASSERT_TRUE( rig.board->GetMeasure().GetBounds( rig.context, tag, bounds ) && bounds.GetX() == 10.0 + rows.GetAttachments()[ 2 ].GetRect().GetX() );
        ASSERT_TRUE( rig.board->GetMeasure().GetBounds( rig.context, a, bounds ) && bounds.GetWidth() == rows.GetWidth() && bounds.GetHeight() == rows.GetHeight() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: zones take their types and no more than their number" )
    try
    {
        CTestBoard rig;
        const UInt64 a = rig.Add( "step", 0, 0 );
        ASSERT_TRUE( 0 == rig.AddRow( "tag", a, "above" ) && rig.outcome.GetCode() == "zone" );
        ASSERT_TRUE( 0 != rig.AddRow( "tag", a, "below" ) && 0 != rig.AddRow( "check", a, "below" ) );
        ASSERT_TRUE( 0 == rig.AddRow( "tag", a, "below" ) && rig.outcome.GetCode() == "capacity" );
        const UInt64 kept = rig.AddRow( "tag", a, "unknown" );
        CBoardMeasuredElement measured;
        ASSERT_TRUE( 0 != kept && rig.board->GetMeasure().Measure( rig.context, a, measured ) && kept == measured.GetAttachments().back().GetElementId() );
        ASSERT_TRUE( !rig.Set( kept, "level", CSceneValue::FromNumber( 11.0 ) ) && rig.outcome.GetCode() == "value" );
        ASSERT_TRUE( rig.Set( kept, "level", CSceneValue::FromNumber( 9.0 ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: the numbers of connections come from their keys and shift" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "choice", 0, 0 );
        GUCEF::vector< UInt64 > connections;
        for ( UInt32 i=0; i<4; ++i )
            connections.push_back( rig.Connect( root, rig.Add( "step", 1000.0 - 200.0 * i, 300 ) ) );
        const CORE::CString places = rig.GetPlaces();
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( i + 1 == rig.board->GetOrderNumber( connections[ i ] ) );
        CSceneOperation batch = CSceneOperation::MakeBatch( "order" );
        ASSERT_TRUE( CBoardConnectionOrder::MakeMoveTo( rig.document, connections[ 3 ], 2, batch ) && rig.Propose( batch ) );
        ASSERT_TRUE( 1 == rig.board->GetOrderNumber( connections[ 0 ] ) && 3 == rig.board->GetOrderNumber( connections[ 1 ] ) && 4 == rig.board->GetOrderNumber( connections[ 2 ] ) && 2 == rig.board->GetOrderNumber( connections[ 3 ] ) );
        ASSERT_TRUE( places == rig.GetPlaces() );
        ASSERT_TRUE( rig.board->Undo() && 4 == rig.board->GetOrderNumber( connections[ 3 ] ) );
        // no order, no number
        const UInt64 step = rig.Add( "step", 0, 600 );
        const UInt64 plain = rig.Connect( step, rig.Add( "step", 300, 600 ) );
        rig.Connect( step, rig.Add( "step", 300, 900 ) );
        ASSERT_TRUE( 0 != plain && 0 == rig.board->GetOrderNumber( plain ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Board: folding hides what no other visible way leads to and leaves the document alone" )
    try
    {
        CTestBoard rig;
        const UInt64 root = rig.Add( "step", 0, 0 );
        const UInt64 left = rig.Add( "step", 0, 200 );
        const UInt64 right = rig.Add( "step", 300, 200 );
        const UInt64 both = rig.Add( "step", 150, 400 );
        const UInt64 below = rig.Add( "step", 0, 400 );
        const UInt64 row = rig.AddRow( "tag", below, "below" );
        rig.Connect( root, left );
        rig.Connect( root, right );
        rig.Connect( left, both );
        rig.Connect( right, both );
        const UInt64 last = rig.Connect( left, below );
        CSceneDocument before;
        before.CopyFrom( rig.document );
        const UInt64 revision = rig.document.GetRevision();
        rig.board->SetFolded( left, true );
        ASSERT_TRUE( rig.board->IsVisible( both ) && !rig.board->IsVisible( below ) && !rig.board->IsVisible( row ) && !rig.board->IsVisible( last ) );
        ASSERT_TRUE( 1 == rig.board->GetView().GetFolding().GetHiddenCountBelow( rig.document, left ) );
        rig.board->SetFolded( right, true );
        ASSERT_FALSE( rig.board->IsVisible( both ) );
        rig.board->SetFolded( left, false );
        ASSERT_TRUE( rig.board->IsVisible( both ) && rig.board->IsVisible( below ) );
        ASSERT_TRUE( before.IsEqual( rig.document ) && revision == rig.document.GetRevision() );
        // to go to something unfolds it
        rig.board->SetFolded( root, true );
        ASSERT_TRUE( !rig.board->IsVisible( below ) && rig.board->GoTo( below ) && rig.board->IsVisible( below ) && rig.board->GetView().GetSelection().Contains( below ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

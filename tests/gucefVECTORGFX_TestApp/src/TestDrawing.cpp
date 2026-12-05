/*
 *  gucefVECTORGFX_TestApp: GUCEF test application for the VectorGfx module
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
#include <fstream>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEFVECTORGFX_H
#include "gucefVECTORGFX.h"
#define GUCEFVECTORGFX_H
#endif /* GUCEFVECTORGFX_H ? */

#include "TestPixelHelpers.h"
#include "TestDrawing.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** A button plate: a rounded rectangle that follows the width parameter, with a vertical gradient or a colour per state, and a pushed marker */
void
MakePlate( CDrawing& drawing )
{
    drawing.SetSize( 100.0, 40.0 );
    drawing.GetParameters().Set( "width", "100" );
    drawing.GetParameters().Set( "state", "normal" );
    drawing.GetParameters().Set( "ink", "#ff0000" );

    CDrawingStyle plate;
    plate.base.fill.SetSolid( CDrawingValue( "$ink" ) );
    SDrawingStyleOverride hover;
    hover.when.Set( "state", "hover" );
    hover.settings.fill.SetSolid( CDrawingValue( "#00ff00" ) );
    plate.overrides.push_back( hover );
    SDrawingStyleOverride disabled;
    disabled.when.Set( "state", "disabled" );
    disabled.settings.opacity = CDrawingValue( "0.5" );
    plate.overrides.push_back( disabled );
    drawing.GetStyles()[ "plate" ] = plate;

    CDrawingNode* shape = drawing.AddNode( GUCEF_NEW CDrawingNode() );
    shape->styleName = "plate";
    shape->geometry = DRAWINGGEOMETRY_RECT;
    shape->rect[ 0 ] = CDrawingValue( "0" );
    shape->rect[ 1 ] = CDrawingValue( "0" );
    shape->rect[ 2 ] = CDrawingValue( "$width" );
    shape->rect[ 3 ] = CDrawingValue( "40" );
    shape->rect[ 4 ] = CDrawingValue( "8" );

    CDrawingNode* marker = drawing.AddNode( GUCEF_NEW CDrawingNode() );
    marker->when.Set( "state", "pushed" );
    marker->geometry = DRAWINGGEOMETRY_RECT;
    marker->rect[ 0 ] = CDrawingValue( "40" );
    marker->rect[ 1 ] = CDrawingValue( "15" );
    marker->rect[ 2 ] = CDrawingValue( "20" );
    marker->rect[ 3 ] = CDrawingValue( "10" );
    marker->style.base.fill.SetSolid( CDrawingValue( "#0000ff" ) );
}

IMAGE::TPixelMapPtr
Draw( const CDrawing& drawing, const CDrawingParameters& parameters, UInt32 width, UInt32 height, TDrawingFit fit = DRAWINGFIT_STRETCH )
{
    IMAGE::TPixelMapPtr target = TestPixels::MakeTarget( width, height );
    CDrawingRenderer renderer;
    renderer.RenderFit( drawing, parameters, *target, fit );
    return target;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDrawingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefVECTORGFX.Drawing" );

    GUCEF_TESTFW_TESTCASE( "Drawing: values, colours and parameters" )
    try
    {
        SRgba8 c;
        ASSERT_TRUE( CDrawingValue::ParseColour( "#1ec8e1", c ) && 0x1e == c.r && 0xc8 == c.g && 0xe1 == c.b && 255 == c.a );
        ASSERT_TRUE( CDrawingValue::ParseColour( "#1ec8e180", c ) && 0x80 == c.a );
        ASSERT_TRUE( CDrawingValue::ParseColour( "#fa0", c ) && 0xff == c.r && 0xaa == c.g && 0x00 == c.b );
        ASSERT_TRUE( CDrawingValue::ParseColour( "#fa08", c ) && 0x88 == c.a );
        ASSERT_TRUE( CDrawingValue::ParseColour( "transparent", c ) && 0 == c.a );
        ASSERT_FALSE( CDrawingValue::ParseColour( "1ec8e1", c ) );
        ASSERT_FALSE( CDrawingValue::ParseColour( "#12345", c ) );
        ASSERT_FALSE( CDrawingValue::ParseColour( "#gg0000", c ) );
        ASSERT_TRUE( CORE::CString( "#1ec8e1" ) == CDrawingValue::FormatColour( SRgba8( 0x1e, 0xc8, 0xe1 ) ) );
        ASSERT_TRUE( CORE::CString( "#1ec8e180" ) == CDrawingValue::FormatColour( SRgba8( 0x1e, 0xc8, 0xe1, 0x80 ) ) );

        CDrawingParameters p;
        p.Set( "ink", "#ff8000" );
        p.SetNumber( "size", 12.5 );
        CDrawingValue literal( "7.25" ), colour( "$ink" ), size( "$size" ), missing( "$nothing" );
        ASSERT_TRUE( !literal.IsParameter() && colour.IsParameter() && CORE::CString( "ink" ) == colour.GetText() && CORE::CString( "$ink" ) == colour.ToString() );
        ASSERT_TRUE( 7.25 == literal.ResolveNumber( p, 0.0 ) && 12.5 == size.ResolveNumber( p, 0.0 ) && 3.0 == missing.ResolveNumber( p, 3.0 ) && 4.0 == CDrawingValue().ResolveNumber( p, 4.0 ) );
        ASSERT_TRUE( colour.ResolveColour( p, c ) && 255 == c.r && 128 == c.g );
        ASSERT_FALSE( missing.ResolveColour( p, c ) );
        ASSERT_FALSE( size.ResolveColour( p, c ) );
        ASSERT_TRUE( CDrawingValue::FromNumber( 2.5 ) == CDrawingValue( "2.5" ) && CDrawingValue::FromParameter( "w" ) == CDrawingValue( "$w" ) && CDrawingValue( "$" ).IsEmpty() == false && !CDrawingValue( "$" ).IsParameter() );

        CDrawingParameters q;
        q.Set( "ink", "#000000" );
        q.Set( "extra", "1" );
        p.Merge( q );
        CORE::CString text;
        ASSERT_TRUE( p.Get( "ink", text ) && CORE::CString( "#000000" ) == text && p.Has( "extra" ) && p.Has( "size" ) && 3 == p.GetCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Drawing: conditions on parameters" )
    try
    {
        CDrawingParameters p;
        p.Set( "state", "hover" );
        CDrawingCondition any;
        ASSERT_TRUE( any.IsEmpty() && any.Evaluate( p ) );
        CDrawingCondition list;
        list.Set( "state", "hover|pushed" );
        ASSERT_TRUE( list.Evaluate( p ) );
        p.Set( "state", "normal" );
        ASSERT_FALSE( list.Evaluate( p ) );
        CDrawingCondition others;
        others.Set( "state", "!disabled|pushed" );
        ASSERT_TRUE( others.Evaluate( p ) );
        p.Set( "state", "pushed" );
        ASSERT_FALSE( others.Evaluate( p ) );
        // a parameter that is not set counts as empty text, and every clause must hold
        CDrawingCondition both;
        both.Set( "state", "pushed" );
        both.Set( "mode", "!tiny" );
        ASSERT_TRUE( both.Evaluate( p ) );
        p.Set( "mode", "tiny" );
        ASSERT_FALSE( both.Evaluate( p ) );
        CDrawingCondition notSet;
        notSet.Set( "missing", "" );
        ASSERT_TRUE( notSet.Evaluate( p ) );
        // written to a node and read back
        CORE::CDataNode node;
        ASSERT_TRUE( both.Write( node ) );
        CDrawingCondition read;
        ASSERT_TRUE( read.Read( node ) && read == both );
        // setting a parameter again replaces its clause
        both.Set( "state", "normal" );
        ASSERT_FALSE( both == read );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Drawing: styles with overrides" )
    try
    {
        CDrawingStyle style;
        style.base.stroke.SetSolid( CDrawingValue( "#ffffff" ) );
        style.base.strokeWidth = CDrawingValue( "2" );
        style.base.join = JOIN_ROUND;
        SDrawingStyleOverride first, second;
        first.when.Set( "state", "hover" );
        first.settings.strokeWidth = CDrawingValue( "4" );
        first.settings.hasDashes = true;
        first.settings.dashes.push_back( CDrawingValue( "3" ) );
        second.when.Set( "state", "hover|pushed" );
        second.settings.strokeWidth = CDrawingValue( "$wide" );
        second.settings.stroke.SetNone();
        style.overrides.push_back( first );
        style.overrides.push_back( second );
        CDrawingParameters p;
        SDrawingStyleSettings settings;
        style.Resolve( p, settings );
        ASSERT_TRUE( CORE::CString( "2" ) == settings.strokeWidth.GetText() && DRAWINGPAINT_SOLID == settings.stroke.GetKind() && !settings.hasDashes && JOIN_ROUND == settings.join );
        p.Set( "state", "hover" );
        style.Resolve( p, settings );
        // later overrides win, what an override does not set stays
        ASSERT_TRUE( settings.strokeWidth.IsParameter() && DRAWINGPAINT_NONE == settings.stroke.GetKind() && settings.hasDashes && 1 == settings.dashes.size() && JOIN_ROUND == settings.join );
        // to a node and back
        CORE::CDataNode node;
        ASSERT_TRUE( style.Write( node ) );
        CDrawingStyle read;
        ASSERT_TRUE( read.Read( node ) && read == style );
        // a bad word is refused
        CORE::CDataNode bad;
        bad.SetAttribute( "join", CORE::CVariant( CORE::CString( "pointy" ) ) );
        ASSERT_FALSE( read.Read( bad ) );
        ASSERT_TRUE( read == style );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Drawing: a drawing written to a DataNode and read back is the same" )
    try
    {
        CDrawing drawing;
        MakePlate( drawing );
        // a gradient, effects, dashes, a group with a clip and a transform
        CDrawingStyle fancy;
        fancy.base.fill.SetLinear( 0.0, 0.0, 0.0, 1.0 );
        fancy.base.fill.AddStop( 0.0f, CDrawingValue( "#16304c" ) );
        fancy.base.fill.AddStop( 1.0f, CDrawingValue( "$bottom" ) );
        fancy.base.fill.SetSpread( SPREAD_REFLECT );
        fancy.base.stroke.SetSolid( CDrawingValue( "#60e2ec" ) );
        fancy.base.hasDashes = true;
        fancy.base.dashes.push_back( CDrawingValue( "4" ) );
        fancy.base.dashes.push_back( CDrawingValue( "2" ) );
        fancy.base.fillRule = FILLRULE_EVEN_ODD;
        CDrawingEffect glow;
        glow.kind = DRAWINGEFFECT_GLOW;
        glow.blur = CDrawingValue( "6" );
        glow.colour = CDrawingValue( "#1ec8e1" );
        glow.strength = CDrawingValue( "0.75" );
        fancy.base.hasEffects = true;
        fancy.base.effects.push_back( glow );
        drawing.GetStyles()[ "fancy" ] = fancy;
        CDrawingNode* group = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        group->kind = DRAWINGNODE_GROUP;
        group->hasTransform = true;
        group->transform = CAffine2D::Translation( 5.0, 6.0 );
        group->clipData = "M 0 0 L 50 0 L 50 20 L 0 20 Z";
        group->style.base.opacity = CDrawingValue( "0.5" );
        CDrawingNode* child = group->AddChild( GUCEF_NEW CDrawingNode() );
        child->styleName = "fancy";
        child->id = "inner";
        CShapePath curve;
        curve.MoveTo( 1.0, 2.0 );
        curve.CubicTo( 5.0, 6.0, 7.0, 8.0, 9.0, 10.0 );
        curve.Close();
        child->SetPath( curve );
        CDrawingNode* ellipse = group->AddChild( GUCEF_NEW CDrawingNode() );
        ellipse->geometry = DRAWINGGEOMETRY_ELLIPSE;
        ellipse->rect[ 0 ] = CDrawingValue( "10" );
        ellipse->rect[ 1 ] = CDrawingValue( "10" );
        ellipse->rect[ 2 ] = CDrawingValue( "$radius" );
        ellipse->rect[ 3 ] = CDrawingValue( "4" );

        CORE::CDataNode node;
        ASSERT_TRUE( drawing.Serialize( node, CORE::CDataNodeSerializableSettings() ) );
        CDrawing read;
        ASSERT_TRUE( read.Deserialize( node, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( read == drawing );
        CORE::CDataNode again;
        ASSERT_TRUE( read.Serialize( again, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( again == node );
        // copies are deep and equal
        CDrawing copy( drawing );
        ASSERT_TRUE( copy == drawing );
        copy.GetNode( 2 ).children[ 0 ]->id = "other";
        ASSERT_FALSE( copy == drawing );
        CORE::CICloneable* cloned = drawing.Clone();
        ASSERT_TRUE( GUCEF_NULL != cloned && *static_cast< CDrawing* >( cloned ) == drawing );
        delete cloned;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Drawing: documents that are not valid are refused" )
    try
    {
        CDrawing drawing;
        MakePlate( drawing );
        CORE::CDataNode node;
        ASSERT_TRUE( drawing.Serialize( node, CORE::CDataNodeSerializableSettings() ) );
        CDrawing read;
        CORE::CDataNode wrongFormat( node );
        wrongFormat.SetAttribute( "format", CORE::CVariant( CORE::CString( "other" ) ) );
        ASSERT_FALSE( read.Deserialize( wrongFormat, CORE::CDataNodeSerializableSettings() ) );
        CORE::CDataNode newer( node );
        newer.SetAttribute( "version", CORE::CVariant( (UInt32) 99 ) );
        ASSERT_FALSE( read.Deserialize( newer, CORE::CDataNodeSerializableSettings() ) );
        // a path that does not parse
        CORE::CDataNode bad( node );
        CORE::CDataNode* nodes = bad.FindChild( "nodes" );
        ASSERT_TRUE( GUCEF_NULL != nodes && GUCEF_NULL != nodes->GetFirstChild() );
        nodes->GetFirstChild()->SetAttribute( "path", CORE::CVariant( CORE::CString( "M 1 2 L 3" ) ) );
        ASSERT_FALSE( read.Deserialize( bad, CORE::CDataNodeSerializableSettings() ) );
        // and what was in 'read' is untouched
        ASSERT_TRUE( 0 == read.GetNodeCount() );
        // a shape cannot have children
        CORE::CDataNode withChildren( node );
        CORE::CDataNode* first = withChildren.FindChild( "nodes" )->GetFirstChild();
        first->AddChild( "nodes" )->AddChild( "node" )->SetAttribute( "type", CORE::CVariant( CORE::CString( "shape" ) ) );
        ASSERT_FALSE( read.Deserialize( withChildren, CORE::CDataNodeSerializableSettings() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Drawing: rendering follows the size, the parameters and the conditions" )
    try
    {
        CDrawing drawing;
        MakePlate( drawing );
        CDrawingParameters none;
        // at twice the size
        IMAGE::TPixelMapPtr normal = Draw( drawing, none, 200, 80 );
        const UInt8* middle = TestPixels::TexelAt( *normal, 100, 40 );
        ASSERT_TRUE( 255 == middle[ 0 ] && 0 == middle[ 1 ] && 0 == middle[ 2 ] && 255 == middle[ 3 ] );
        // the corner is rounded off by a radius of 8 units: 16 pixels
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *normal, 0, 0 )[ 3 ] && 255 == TestPixels::TexelAt( *normal, 16, 16 )[ 3 ] );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *normal, 100, 40 )[ 2 ] );
        const double plateArea = ( 100.0 * 40.0 - ( 4.0 - 3.14159265358979 ) * 64.0 ) * 4.0;
        ASSERT_TRUE( fabs( TestPixels::SumOfChannel( *normal, 3 ) - plateArea ) < 12.0 );
        // the marker is for the pushed state only
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *normal, 100, 40 )[ 2 ] );
        CDrawingParameters pushed;
        pushed.Set( "state", "pushed" );
        IMAGE::TPixelMapPtr down = Draw( drawing, pushed, 200, 80 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *down, 100, 40 )[ 2 ] && 0 == TestPixels::TexelAt( *down, 100, 40 )[ 0 ] );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *down, 20, 40 )[ 0 ] );
        // the state of the style
        CDrawingParameters hover;
        hover.Set( "state", "hover" );
        IMAGE::TPixelMapPtr over = Draw( drawing, hover, 200, 80 );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *over, 20, 40 )[ 0 ] && 255 == TestPixels::TexelAt( *over, 20, 40 )[ 1 ] );
        // a parameter of the caller overrides the default
        CDrawingParameters blue;
        blue.Set( "ink", "#0000ff" );
        IMAGE::TPixelMapPtr inked = Draw( drawing, blue, 200, 80 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *inked, 20, 40 )[ 2 ] && 0 == TestPixels::TexelAt( *inked, 20, 40 )[ 0 ] );
        // opacity from a state override: half
        CDrawingParameters disabled;
        disabled.Set( "state", "disabled" );
        IMAGE::TPixelMapPtr dim = Draw( drawing, disabled, 200, 80 );
        ASSERT_TRUE( 128 == TestPixels::TexelAt( *dim, 20, 40 )[ 3 ] && 128 == TestPixels::TexelAt( *dim, 20, 40 )[ 0 ] );
        // the width follows the parameter: a plate of 50 units, at the same scale
        CDrawingParameters narrow;
        narrow.Set( "width", "50" );
        IMAGE::TPixelMapPtr slim = Draw( drawing, narrow, 200, 80 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *slim, 60, 40 )[ 3 ] && 0 == TestPixels::TexelAt( *slim, 140, 40 )[ 3 ] );
        // fitted with the proportions kept: 100 x 40 in 200 x 200 is drawn at 2 x, centred
        IMAGE::TPixelMapPtr contained = Draw( drawing, none, 200, 200, DRAWINGFIT_CONTAIN );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *contained, 100, 40 )[ 3 ] && 255 == TestPixels::TexelAt( *contained, 100, 100 )[ 3 ] && 0 == TestPixels::TexelAt( *contained, 100, 170 )[ 3 ] );
        // drawn over what is there
        IMAGE::TPixelMapPtr under = TestPixels::MakeTarget( 200, 80 );
        CDrawingRenderer renderer;
        ASSERT_TRUE( renderer.RenderFit( drawing, hover, *under ) && renderer.RenderFit( drawing, none, *under ) );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *under, 20, 40 )[ 0 ] && 0 == TestPixels::TexelAt( *under, 20, 40 )[ 1 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Drawing: gradients, strokes, groups, clips and effects" )
    try
    {
        CDrawingParameters none;
        // a gradient over the bounding box of the shape: red at the top to blue at the bottom of a plate that does not start at the origin
        CDrawing gradient;
        gradient.SetSize( 100.0, 100.0 );
        CDrawingNode* plate = gradient.AddNode( GUCEF_NEW CDrawingNode() );
        plate->geometry = DRAWINGGEOMETRY_RECT;
        plate->rect[ 0 ] = CDrawingValue( "20" );
        plate->rect[ 1 ] = CDrawingValue( "20" );
        plate->rect[ 2 ] = CDrawingValue( "60" );
        plate->rect[ 3 ] = CDrawingValue( "60" );
        plate->style.base.fill.SetLinear( 0.0, 0.0, 0.0, 1.0 );
        plate->style.base.fill.AddStop( 0.0f, CDrawingValue( "#ff0000" ) );
        plate->style.base.fill.AddStop( 1.0f, CDrawingValue( "#0000ff" ) );
        IMAGE::TPixelMapPtr shot = Draw( gradient, none, 100, 100 );
        ASSERT_TRUE( TestPixels::TexelAt( *shot, 50, 21 )[ 0 ] > 240 && TestPixels::TexelAt( *shot, 50, 21 )[ 2 ] < 15 );
        ASSERT_TRUE( TestPixels::TexelAt( *shot, 50, 78 )[ 2 ] > 240 && TestPixels::TexelAt( *shot, 50, 78 )[ 0 ] < 15 );
        ASSERT_TRUE( abs( (int) TestPixels::TexelAt( *shot, 50, 50 )[ 0 ] - (int) TestPixels::TexelAt( *shot, 50, 50 )[ 2 ] ) < 8 );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *shot, 10, 10 )[ 3 ] );

        // a ring: the stroke of a circle, width 4, no fill
        CDrawing ring;
        ring.SetSize( 64.0, 64.0 );
        CDrawingNode* circle = ring.AddNode( GUCEF_NEW CDrawingNode() );
        circle->geometry = DRAWINGGEOMETRY_ELLIPSE;
        circle->rect[ 0 ] = CDrawingValue( "32" );
        circle->rect[ 1 ] = CDrawingValue( "32" );
        circle->rect[ 2 ] = CDrawingValue( "20" );
        circle->rect[ 3 ] = CDrawingValue( "20" );
        circle->style.base.stroke.SetSolid( CDrawingValue( "#ffffff" ) );
        circle->style.base.strokeWidth = CDrawingValue( "4" );
        IMAGE::TPixelMapPtr ringShot = Draw( ring, none, 64, 64 );
        ASSERT_TRUE( fabs( TestPixels::SumOfChannel( *ringShot, 3 ) - 3.14159265358979 * ( 22.0 * 22.0 - 18.0 * 18.0 ) ) < 4.0 );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *ringShot, 32, 32 )[ 3 ] && 255 == TestPixels::TexelAt( *ringShot, 52, 32 )[ 3 ] );
        // the same drawing at 3 x the size has the stroke 3 x as wide
        IMAGE::TPixelMapPtr big = Draw( ring, none, 192, 192 );
        ASSERT_TRUE( fabs( TestPixels::SumOfChannel( *big, 3 ) - 9.0 * 3.14159265358979 * ( 22.0 * 22.0 - 18.0 * 18.0 ) ) < 30.0 );

        // a group at half opacity is one picture: where two children overlap it is not more opaque
        CDrawing group;
        group.SetSize( 40.0, 20.0 );
        CDrawingNode* g = group.AddNode( GUCEF_NEW CDrawingNode() );
        g->kind = DRAWINGNODE_GROUP;
        g->style.base.opacity = CDrawingValue( "0.5" );
        for ( int i=0; i<2; ++i )
        {
            CDrawingNode* box = g->AddChild( GUCEF_NEW CDrawingNode() );
            box->geometry = DRAWINGGEOMETRY_RECT;
            box->rect[ 0 ] = CDrawingValue( i ? "10" : "0" );
            box->rect[ 1 ] = CDrawingValue( "0" );
            box->rect[ 2 ] = CDrawingValue( "20" );
            box->rect[ 3 ] = CDrawingValue( "20" );
            box->style.base.fill.SetSolid( CDrawingValue( "#ff0000" ) );
        }
        IMAGE::TPixelMapPtr groupShot = Draw( group, none, 40, 20 );
        ASSERT_TRUE( 128 == TestPixels::TexelAt( *groupShot, 5, 10 )[ 3 ] && 128 == TestPixels::TexelAt( *groupShot, 15, 10 )[ 3 ] && 128 == TestPixels::TexelAt( *groupShot, 25, 10 )[ 3 ] );
        // the same shapes with their own opacity each do add up where they overlap
        g->kind = DRAWINGNODE_GROUP;
        g->style.base.opacity = CDrawingValue();
        for ( UInt32 i=0; i<2; ++i )
            g->children[ i ]->style.base.opacity = CDrawingValue( "0.5" );
        IMAGE::TPixelMapPtr separate = Draw( group, none, 40, 20 );
        ASSERT_TRUE( 128 == TestPixels::TexelAt( *separate, 5, 10 )[ 3 ] && TestPixels::TexelAt( *separate, 15, 10 )[ 3 ] > 185 );

        // a clip of the group, in its own units (moved by the transform of the group)
        g->hasTransform = true;
        g->transform = CAffine2D::Translation( 4.0, 0.0 );
        g->clipData = "M 0 0 L 10 0 L 10 20 L 0 20 Z";
        for ( UInt32 i=0; i<2; ++i )
            g->children[ i ]->style.base.opacity = CDrawingValue();
        IMAGE::TPixelMapPtr clipped = Draw( group, none, 40, 20 );
        ASSERT_TRUE( 0 == TestPixels::TexelAt( *clipped, 2, 10 )[ 3 ] && 255 == TestPixels::TexelAt( *clipped, 8, 10 )[ 3 ] && 255 == TestPixels::TexelAt( *clipped, 12, 10 )[ 3 ] && 0 == TestPixels::TexelAt( *clipped, 16, 10 )[ 3 ] );

        // a glow reaches outside the shape, a shadow lies at its offset
        CDrawing glowing;
        glowing.SetSize( 64.0, 64.0 );
        CDrawingNode* box = glowing.AddNode( GUCEF_NEW CDrawingNode() );
        box->geometry = DRAWINGGEOMETRY_RECT;
        box->rect[ 0 ] = CDrawingValue( "24" );
        box->rect[ 1 ] = CDrawingValue( "24" );
        box->rect[ 2 ] = CDrawingValue( "16" );
        box->rect[ 3 ] = CDrawingValue( "16" );
        box->style.base.fill.SetSolid( CDrawingValue( "#ffffff" ) );
        CDrawingEffect effect;
        effect.kind = DRAWINGEFFECT_GLOW;
        effect.blur = CDrawingValue( "3" );
        effect.colour = CDrawingValue( "#ff0000" );
        box->style.base.hasEffects = true;
        box->style.base.effects.push_back( effect );
        IMAGE::TPixelMapPtr glowShot = Draw( glowing, none, 64, 64 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *glowShot, 32, 32 )[ 1 ] && TestPixels::TexelAt( *glowShot, 22, 32 )[ 3 ] > 20 && 0 == TestPixels::TexelAt( *glowShot, 22, 32 )[ 1 ] && 0 == TestPixels::TexelAt( *glowShot, 5, 5 )[ 3 ] );
        box->style.base.effects[ 0 ].kind = DRAWINGEFFECT_SHADOW;
        box->style.base.effects[ 0 ].offsetX = CDrawingValue( "10" );
        box->style.base.effects[ 0 ].blur = CDrawingValue( "0" );
        IMAGE::TPixelMapPtr shadowShot = Draw( glowing, none, 64, 64 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *shadowShot, 45, 32 )[ 3 ] && 255 == TestPixels::TexelAt( *shadowShot, 45, 32 )[ 0 ] && 0 == TestPixels::TexelAt( *shadowShot, 45, 32 )[ 1 ] && 0 == TestPixels::TexelAt( *shadowShot, 52, 32 )[ 3 ] );

        // a style that is not there, or a target that is not a colour target, is an error
        CDrawing broken;
        broken.SetSize( 10.0, 10.0 );
        broken.AddNode( GUCEF_NEW CDrawingNode() )->styleName = "missing";
        CDrawingRenderer renderer;
        IMAGE::TPixelMapPtr target = TestPixels::MakeTarget( 10, 10 );
        ASSERT_FALSE( renderer.RenderFit( broken, none, *target ) );
        IMAGE::TPixelMapPtr grey = TestPixels::MakeTarget( 10, 10, IMAGE::PSF_SINGLE_CHANNEL_ALPHA );
        ASSERT_FALSE( renderer.RenderFit( gradient, none, *grey ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "Drawing: rules give parameters from others, the caller has the last word, and an effect has a gain" )
    try
    {
        CDrawing drawing;
        drawing.SetSize( 10.0, 10.0 );
        drawing.GetParameters().Set( "state", "normal" );
        drawing.GetParameters().Set( "ink", "#ff0000" );
        SDrawingParameterRule hover;
        hover.when.Set( "state", "hover" );
        hover.set.Set( "ink", "#00ff00" );
        hover.set.Set( "extra", "yes" );
        SDrawingParameterRule pushed;
        pushed.when.Set( "state", "pushed" );
        pushed.set.Set( "ink", "#0000ff" );
        drawing.GetRules().push_back( hover );
        drawing.GetRules().push_back( pushed );
        CDrawingNode* box = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        box->geometry = DRAWINGGEOMETRY_RECT;
        box->rect[ 0 ] = CDrawingValue( "0" );
        box->rect[ 1 ] = CDrawingValue( "0" );
        box->rect[ 2 ] = CDrawingValue( "10" );
        box->rect[ 3 ] = CDrawingValue( "10" );
        box->style.base.fill.SetSolid( CDrawingValue( "$ink" ) );
        CDrawingParameters caller;
        IMAGE::TPixelMapPtr normal = Draw( drawing, caller, 10, 10 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *normal, 5, 5 )[ 0 ] );
        caller.Set( "state", "hover" );
        IMAGE::TPixelMapPtr over = Draw( drawing, caller, 10, 10 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *over, 5, 5 )[ 1 ] && 0 == TestPixels::TexelAt( *over, 5, 5 )[ 0 ] );
        caller.Set( "state", "pushed" );
        IMAGE::TPixelMapPtr down = Draw( drawing, caller, 10, 10 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *down, 5, 5 )[ 2 ] );
        // a value of the caller is not changed by a rule
        caller.Set( "ink", "#ffffff" );
        IMAGE::TPixelMapPtr own = Draw( drawing, caller, 10, 10 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *own, 5, 5 )[ 0 ] && 255 == TestPixels::TexelAt( *own, 5, 5 )[ 1 ] && 255 == TestPixels::TexelAt( *own, 5, 5 )[ 2 ] );
        CDrawingParameters resolved;
        caller.Set( "state", "hover" );
        drawing.ResolveParameters( caller, resolved );
        CORE::CString text;
        ASSERT_TRUE( resolved.Get( "extra", text ) && CORE::CString( "yes" ) == text );
        // and the rules go through the data tree
        CORE::CDataNode tree;
        ASSERT_TRUE( drawing.Serialize( tree, CORE::CDataNodeSerializableSettings() ) );
        CDrawing read;
        const bool parsedOk = read.Deserialize( tree, CORE::CDataNodeSerializableSettings() );
        ASSERT_TRUE( parsedOk && read == drawing && 2 == read.GetRules().size() );

        // the gain of an effect: stronger and further, and at 0 nothing
        CDrawing glowing;
        glowing.SetSize( 64.0, 64.0 );
        CDrawingNode* shape = glowing.AddNode( GUCEF_NEW CDrawingNode() );
        shape->geometry = DRAWINGGEOMETRY_RECT;
        shape->rect[ 0 ] = CDrawingValue( "24" );
        shape->rect[ 1 ] = CDrawingValue( "24" );
        shape->rect[ 2 ] = CDrawingValue( "16" );
        shape->rect[ 3 ] = CDrawingValue( "16" );
        shape->style.base.fill.SetSolid( CDrawingValue( "#00000000" ) );
        CDrawingEffect effect;
        effect.kind = DRAWINGEFFECT_GLOW;
        effect.blur = CDrawingValue( "4" );
        effect.colour = CDrawingValue( "#ffffff" );
        shape->style.base.hasEffects = true;
        shape->style.base.effects.push_back( effect );
        const CDrawingParameters none;
        // an invisible shape still has its glow
        IMAGE::TPixelMapPtr plain = Draw( glowing, none, 64, 64 );
        const UInt8 weak = TestPixels::TexelAt( *plain, 20, 32 )[ 3 ];
        ASSERT_TRUE( weak > 20 && weak < 200 && TestPixels::TexelAt( *plain, 32, 32 )[ 3 ] > 200 );
        shape->style.base.effects[ 0 ].strength = CDrawingValue( "2.5" );
        IMAGE::TPixelMapPtr strong = Draw( glowing, none, 64, 64 );
        ASSERT_TRUE( TestPixels::TexelAt( *strong, 20, 32 )[ 3 ] > weak + 40 && TestPixels::TexelAt( *strong, 16, 32 )[ 3 ] > TestPixels::TexelAt( *plain, 16, 32 )[ 3 ] );
        shape->style.base.effects[ 0 ].strength = CDrawingValue( "0" );
        IMAGE::TPixelMapPtr off = Draw( glowing, none, 64, 64 );
        ASSERT_TRUE( 0.0 == TestPixels::SumOfChannel( *off, 3 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Drawing: a drawing stored as JSON and read from it is the same" )
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
    {
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        if ( !pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER_d", "test", true ) )
            pluginControl.AddPluginFromDir( "$MODULEDIR$/dstorepluginJSONPARSER", "test", true );
    }
    // before the try: a skip is thrown
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        GUCEF_TESTFW_SKIP( "the JSON codec plugin is not available" );

    try
    {
        CDrawing drawing;
        MakePlate( drawing );
        CDrawingStyle fancy;
        fancy.base.fill.SetRadial( 0.5, 0.5, 0.75 );
        fancy.base.fill.AddStop( 0.0f, CDrawingValue( "#ffffff" ) );
        fancy.base.fill.AddStop( 1.0f, CDrawingValue( "#1ec8e180" ) );
        fancy.base.hasEffects = true;
        CDrawingEffect shadow;
        shadow.offsetY = CDrawingValue( "3" );
        shadow.blur = CDrawingValue( "2" );
        fancy.base.effects.push_back( shadow );
        drawing.GetStyles()[ "fancy" ] = fancy;
        CDrawingNode* group = drawing.AddNode( GUCEF_NEW CDrawingNode() );
        group->kind = DRAWINGNODE_GROUP;
        group->AddChild( GUCEF_NEW CDrawingNode() )->styleName = "fancy";
        group->AddChild( GUCEF_NEW CDrawingNode() )->styleName = "fancy";

        CORE::CDataNode tree;
        ASSERT_TRUE( drawing.Serialize( tree, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( codec->StoreDataTree( &tree, "gucefVECTORGFX_TestApp_Drawing.json" ) );
        CORE::CDataNode loaded;
        ASSERT_TRUE( codec->BuildDataTree( &loaded, "gucefVECTORGFX_TestApp_Drawing.json" ) );
        CDrawing read;
        ASSERT_TRUE( read.Deserialize( loaded, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( read == drawing );

        // a drawing as someone writes it by hand: lists are arrays
        const char* handWritten =
            "{ \"format\": \"gupvgfx\", \"version\": 1, \"width\": 20, \"height\": 10,\n"
            "  \"params\": { \"ink\": \"#00ff00\", \"state\": \"normal\" },\n"
            "  \"styles\": { \"plate\": { \"fill\": \"$ink\", \"overrides\": [ { \"when\": { \"state\": \"hover\" }, \"fill\": \"#ff0000\" } ] },\n"
            "                 \"ramp\": { \"fill\": { \"type\": \"linear\", \"from\": \"0 0\", \"to\": \"1 0\", \"stops\": [ { \"offset\": 0, \"colour\": \"#000000\" }, { \"offset\": 1, \"colour\": \"#ffffff\" } ] }, \"effects\": [] } },\n"
            "  \"nodes\": [ { \"type\": \"shape\", \"style\": \"plate\", \"rect\": \"0 0 10 10\" },\n"
            "              { \"type\": \"group\", \"transform\": \"1 0 0 1 10 0\", \"nodes\": [ { \"type\": \"shape\", \"style\": \"ramp\", \"rect\": \"0 0 10 10\" } ] } ] }";
        { std::ofstream out( "gucefVECTORGFX_TestApp_Hand.json", std::ios::binary ); out << handWritten; }
        CORE::CDataNode handTree;
        ASSERT_TRUE( codec->BuildDataTree( &handTree, "gucefVECTORGFX_TestApp_Hand.json" ) );
        CDrawing hand;
        ASSERT_TRUE( hand.Deserialize( handTree, CORE::CDataNodeSerializableSettings() ) );
        ASSERT_TRUE( 2 == hand.GetNodeCount() && 1 == hand.GetNode( 1 ).children.size() && 1 == hand.GetStyles().find( "plate" )->second.overrides.size() && hand.GetStyles().find( "ramp" )->second.base.hasEffects );
        CDrawingParameters hoverState;
        hoverState.Set( "state", "hover" );
        IMAGE::TPixelMapPtr handShot = Draw( hand, CDrawingParameters(), 20, 10 );
        IMAGE::TPixelMapPtr handHover = Draw( hand, hoverState, 20, 10 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *handShot, 5, 5 )[ 1 ] && 0 == TestPixels::TexelAt( *handShot, 5, 5 )[ 0 ] && 255 == TestPixels::TexelAt( *handHover, 5, 5 )[ 0 ] );
        ASSERT_TRUE( TestPixels::TexelAt( *handShot, 11, 5 )[ 0 ] < 40 && TestPixels::TexelAt( *handShot, 18, 5 )[ 0 ] > 215 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Drawing: values and path data can be calculated from parameters, so one drawing fits any size" )
    try
    {
        CDrawingParameters sizes;
        sizes.Set( "width", "100" );
        sizes.Set( "height", "30" );
        sizes.Set( "ink", "#ff0000" );
        Float64 value = 0.0;
        ASSERT_TRUE( CDrawingValue::Evaluate( "$width-24", sizes, value ) && 76.0 == value );
        ASSERT_TRUE( CDrawingValue::Evaluate( "$width / 2 + 3 * ( $height - 10 )", sizes, value ) && 110.0 == value );
        ASSERT_TRUE( CDrawingValue::Evaluate( "min( $height / 2, 18 )", sizes, value ) && 15.0 == value && CDrawingValue::Evaluate( "max( $height / 2, 18 )", sizes, value ) && 18.0 == value );
        ASSERT_TRUE( CDrawingValue::Evaluate( "-$height + 2", sizes, value ) && -28.0 == value && CDrawingValue::Evaluate( "2*3-4/2", sizes, value ) && 4.0 == value );
        // what does not parse, a parameter that is missing or that is no number, a division by nothing
        ASSERT_FALSE( CDrawingValue::Evaluate( "$width +", sizes, value ) );
        ASSERT_FALSE( CDrawingValue::Evaluate( "$nothing * 2", sizes, value ) );
        ASSERT_FALSE( CDrawingValue::Evaluate( "$ink", sizes, value ) );
        ASSERT_FALSE( CDrawingValue::Evaluate( "1 / ( $height - 30 )", sizes, value ) );
        ASSERT_FALSE( CDrawingValue::Evaluate( "( 1 + 2", sizes, value ) );

        const CDrawingValue calculated( "=$width-24" );
        ASSERT_TRUE( calculated.IsExpression() && !calculated.IsParameter() && 76.0 == calculated.ResolveNumber( sizes, 0.0 ) && CORE::CString( "=$width-24" ) == calculated.ToString() );
        ASSERT_TRUE( 5.0 == calculated.ResolveNumber( CDrawingParameters(), 5.0 ) && CDrawingValue( "=$width-24" ) == calculated && !( calculated == CDrawingValue( "$width" ) ) );

        CORE::CString expanded;
        ASSERT_TRUE( CDrawingValue::Expand( "M 0 0 L {$width} 0 L {$width-10} {$height/2} Z", sizes, expanded ) && CORE::CString( "M 0 0 L 100 0 L 90 15 Z" ) == expanded );
        ASSERT_FALSE( CDrawingValue::Expand( "M 0 0 L {$width", sizes, expanded ) );
        ASSERT_FALSE( CDrawingValue::Expand( "M 0 0 L {$nothing} 0", sizes, expanded ) );

        // a drawing of calculated shapes looks like the same drawing written out for that size, and follows other sizes
        CDrawing calculatedDrawing, written;
        calculatedDrawing.SetSize( 40.0, 40.0 );
        written.SetSize( 40.0, 40.0 );
        CDrawingNode* a = calculatedDrawing.AddNode( GUCEF_NEW CDrawingNode() );
        a->geometry = DRAWINGGEOMETRY_PATH;
        a->pathData = "M 8 0 L {$width} 0 L {$width} {$height-8} L {$width-8} {$height} L 0 {$height} L 0 8 Z";
        a->style.base.fill.SetSolid( CDrawingValue( "#2080ff" ) );
        CDrawingNode* b = calculatedDrawing.AddNode( GUCEF_NEW CDrawingNode() );
        b->geometry = DRAWINGGEOMETRY_RECT;
        b->rect[ 0 ] = CDrawingValue( "=$width/4" );
        b->rect[ 1 ] = CDrawingValue( "=$height/4" );
        b->rect[ 2 ] = CDrawingValue( "=$width/2" );
        b->rect[ 3 ] = CDrawingValue( "=min($height/2,max(4,$height))" );
        b->style.base.fill.SetSolid( CDrawingValue( "#ffffff" ) );
        CDrawingNode* c = written.AddNode( GUCEF_NEW CDrawingNode() );
        c->geometry = DRAWINGGEOMETRY_PATH;
        c->pathData = "M 8 0 L 40 0 L 40 32 L 32 40 L 0 40 L 0 8 Z";
        c->style.base.fill.SetSolid( CDrawingValue( "#2080ff" ) );
        CDrawingNode* d = written.AddNode( GUCEF_NEW CDrawingNode() );
        d->geometry = DRAWINGGEOMETRY_RECT;
        d->rect[ 0 ] = CDrawingValue( "10" ); d->rect[ 1 ] = CDrawingValue( "10" ); d->rect[ 2 ] = CDrawingValue( "20" ); d->rect[ 3 ] = CDrawingValue( "20" );
        d->style.base.fill.SetSolid( CDrawingValue( "#ffffff" ) );
        CDrawingParameters forty;
        forty.Set( "width", "40" );
        forty.Set( "height", "40" );
        IMAGE::TPixelMapPtr one = Draw( calculatedDrawing, forty, 40, 40 );
        IMAGE::TPixelMapPtr two = Draw( written, CDrawingParameters(), 40, 40 );
        UInt32 differing = 0;
        for ( UInt32 y=0; y<40; ++y )
            for ( UInt32 x=0; x<40; ++x )
                for ( UInt32 k=0; k<4; ++k )
                    if ( TestPixels::TexelAt( *one, x, y )[ k ] != TestPixels::TexelAt( *two, x, y )[ k ] )
                        ++differing;
        ASSERT_TRUE( 0 == differing );
        // wider: the shape follows, the corner stays 8 units
        CDrawingParameters wide;
        wide.Set( "width", "40" );
        wide.Set( "height", "40" );
        CDrawing stretched;
        stretched.SetSize( 80.0, 40.0 );
        stretched.AddNode( GUCEF_NEW CDrawingNode() )->geometry = DRAWINGGEOMETRY_PATH;
        stretched.GetNode( 0 ).pathData = "M 8 0 L {$width} 0 L {$width} {$height} L 0 {$height} L 0 8 Z";
        stretched.GetNode( 0 ).style.base.fill.SetSolid( CDrawingValue( "#2080ff" ) );
        wide.Set( "width", "80" );
        IMAGE::TPixelMapPtr big = Draw( stretched, wide, 80, 40 );
        ASSERT_TRUE( 255 == TestPixels::TexelAt( *big, 75, 20 )[ 3 ] && 0 == TestPixels::TexelAt( *big, 1, 1 )[ 3 ] && 255 == TestPixels::TexelAt( *big, 70, 38 )[ 3 ] );

        // written to a file and read back the calculations are still there
        CORE::CDataNode tree;
        ASSERT_TRUE( calculatedDrawing.Serialize( tree, CORE::CDataNodeSerializableSettings() ) );
        CDrawing again;
        ASSERT_TRUE( again.Deserialize( tree, CORE::CDataNodeSerializableSettings() ) && again == calculatedDrawing );
        ASSERT_TRUE( again.GetNode( 0 ).pathData.HasSubstr( "{$width}" ) >= 0 && again.GetNode( 1 ).rect[ 2 ].IsExpression() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

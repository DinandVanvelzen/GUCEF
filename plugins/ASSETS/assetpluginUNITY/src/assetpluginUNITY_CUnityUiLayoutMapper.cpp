/*
 *  assetpluginUNITY: the layout groups of the UI as boxes with slots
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H
#include "assetpluginUNITY_CUnityUiScriptTable.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#include "assetpluginUNITY_CUnityUiNumbers.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUINUMBERS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#include "assetpluginUNITY_CUnityUiLayoutMapper.h"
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

/** The LayoutElement of the node when it has an enabled one */
const CUnityUiComponent*
FindElement( const CUnityUiNodeInfo& info )
{
    const CUnityUiComponent* element = info.Find( UNITYUI_LAYOUTELEMENT );
    return GUCEF_NULL != element && element->IsEnabled() ? element : GUCEF_NULL;
}

const char*
GetHorizontalName( Int32 part )
{
    return 0 == part ? "Left" : ( 1 == part ? "Center" : "Right" );
}

const char*
GetVerticalName( Int32 part )
{
    return 0 == part ? "Top" : ( 1 == part ? "Center" : "Bottom" );
}

/** What a node asks of the layout along the two axes, as the layout group reads it */
class CChildDemand
{
    public:

    Float32 flexible[ 2 ];      /**< the weight of the child along the axis, 0 for none */
    Float32 preferred[ 2 ];     /**< the preferred size, -1 when it comes from the content */
    Float32 minimum[ 2 ];       /**< the smallest size of a LayoutElement, -1 for none */
    bool controlled[ 2 ];       /**< the group sets the size of the child along the axis */
    bool forced[ 2 ];           /**< the group expands the child along the axis */
    bool contentBased;          /**< the preferred size comes from what the child shows (a text, a button), not from a LayoutElement */

    CChildDemand( void ) : contentBased( false )
    {
        for ( UInt32 a=0; a<2; ++a )
        {
            flexible[ a ] = 0.0f;
            preferred[ a ] = -1.0f;
            minimum[ a ] = -1.0f;
            controlled[ a ] = true;
            forced[ a ] = true;
        }
    }
};

bool
IsContentBased( const CUnityUiNodeInfo& info )
{
    const CUnityUiComponent* graphic = info.FindGraphic();
    if ( GUCEF_NULL != graphic && ( UNITYUI_TEXT == graphic->kind || UNITYUI_TMPTEXT == graphic->kind ) )
        return true;
    return info.Has( UNITYUI_BUTTON ) || info.Has( UNITYUI_TOGGLE ) || info.Has( UNITYUI_INPUTFIELD ) || info.Has( UNITYUI_TMPINPUTFIELD ) ||
           info.Has( UNITYUI_DROPDOWN ) || info.Has( UNITYUI_TMPDROPDOWN ) || info.Has( UNITYUI_HORIZONTALLAYOUTGROUP ) ||
           info.Has( UNITYUI_VERTICALLAYOUTGROUP ) || info.Has( UNITYUI_GRIDLAYOUTGROUP );
}

void
GetDemand( const CUnityUiComponent& group, const CUnityUiNodeInfo& info, CChildDemand& demand )
{
    demand.controlled[ 0 ] = group.GetBool( "m_ChildControlWidth", true );
    demand.controlled[ 1 ] = group.GetBool( "m_ChildControlHeight", true );
    demand.forced[ 0 ] = group.GetBool( "m_ChildForceExpandWidth", true );
    demand.forced[ 1 ] = group.GetBool( "m_ChildForceExpandHeight", true );
    demand.contentBased = IsContentBased( info );
    const CUnityUiComponent* element = FindElement( info );
    if ( GUCEF_NULL != element )
    {
        demand.minimum[ 0 ] = element->GetFloat( "m_MinWidth", -1.0f );
        demand.minimum[ 1 ] = element->GetFloat( "m_MinHeight", -1.0f );
        demand.preferred[ 0 ] = element->GetFloat( "m_PreferredWidth", -1.0f );
        demand.preferred[ 1 ] = element->GetFloat( "m_PreferredHeight", -1.0f );
        demand.flexible[ 0 ] = element->GetFloat( "m_FlexibleWidth", -1.0f );
        demand.flexible[ 1 ] = element->GetFloat( "m_FlexibleHeight", -1.0f );
    }
    for ( UInt32 a=0; a<2; ++a )
    {
        if ( demand.flexible[ a ] < 0.0f )
            demand.flexible[ a ] = 0.0f;
        if ( demand.forced[ a ] && demand.flexible[ a ] < 1.0f )
            demand.flexible[ a ] = 1.0f;
    }
}

/** The slot of a child of a HorizontalLayoutGroup (horizontal) or a VerticalLayoutGroup */
void
ComputeBoxSlot( CUnityUiBuildContext& context, const CUnityUiComponent& group, UInt32 childNode, bool horizontal, CUnityUiSlot& slot, bool report )
{
    const CUnityUiNodeInfo& child = context.GetTree().Get( childNode );
    CChildDemand demand;
    GetDemand( group, child, demand );

    const UInt32 main = horizontal ? 0 : 1;
    const UInt32 cross = 1 - main;
    const Int32 alignment = group.GetInt( "m_ChildAlignment", 0 );
    const Int32 alignMain = horizontal ? alignment % 3 : alignment / 3;
    const Int32 alignCross = horizontal ? alignment / 3 : alignment % 3;

    // the size of the child along each axis: a LayoutElement's preferred size, the size of the rectangle when the group does not control it
    Float32 size[ 2 ] = { 0.0f, 0.0f };
    bool natural[ 2 ] = { false, false };
    for ( UInt32 a=0; a<2; ++a )
    {
        if ( !demand.controlled[ a ] )
            size[ a ] = child.rect.sizeDelta[ a ];
        else
        if ( demand.preferred[ a ] >= 0.0f )
            size[ a ] = demand.preferred[ a ];
        else
        if ( demand.contentBased )
            natural[ a ] = true;
        if ( report && demand.minimum[ a ] > 0.0f )
        {
            const CORE::CString axisName = 0 == a ? "width" : "height";
            context.Approximate( childNode, "the LayoutElement has a smallest " + axisName + " of " + CUnityUiNumbers::FormatFloat( demand.minimum[ a ] ) +
                                            ": a child of a box has no smallest size in the layout" );
            slot.facts[ "minimum" + CORE::CString( 0 == a ? "Width" : "Height" ) ] = CUnityUiNumbers::FormatFloat( demand.minimum[ a ] );
        }
    }

    // a size comes in pairs: when only one axis is the content's, the rectangle's size stands in for the other
    if ( natural[ 0 ] != natural[ 1 ] )
    {
        const UInt32 a = natural[ 0 ] ? 0 : 1;
        size[ a ] = child.rect.sizeDelta[ a ];
        natural[ a ] = false;
        if ( report )
            context.Info( childNode, "the group sizes this child by its content along one axis and by a LayoutElement along the other: the size of the rectangle is used for the content axis" );
    }
    if ( !natural[ 0 ] )
    {
        bool rounded = false;
        slot.size = "0," + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( size[ 0 ], &rounded ) ) + " 0," + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( size[ 1 ], &rounded ) );
        if ( rounded )
            context.NoteRounded();
    }

    // along the box: the weight, and where a child that is not stretched sits in its share
    slot.fill = demand.flexible[ main ];
    CORE::CString& mainAlign = horizontal ? slot.hAlign : slot.vAlign;
    CORE::CString& crossAlign = horizontal ? slot.vAlign : slot.hAlign;
    if ( slot.fill > 0.0f )
    {
        if ( demand.controlled[ main ] )
            mainAlign = "Fill";
        else
            mainAlign = horizontal ? GetHorizontalName( alignMain ) : GetVerticalName( alignMain );
    }

    // across the box: the whole room when the group expands the child, else where the alignment of the group puts it
    if ( demand.controlled[ cross ] && demand.flexible[ cross ] > 0.0f )
        crossAlign = "Fill";
    else
        crossAlign = horizontal ? GetVerticalName( alignCross ) : GetHorizontalName( alignCross );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnityUiSlot::CUnityUiSlot( void )
    : size()
    , fill( 0.0f )
    , padding()
    , hAlign()
    , vAlign()
    , ignored( false )
    , facts()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CUnityUiLayoutMapper::GetBoxTypeName( EUnityUiKind kind )
{GUCEF_TRACE;

    switch ( kind )
    {
        case UNITYUI_HORIZONTALLAYOUTGROUP: return "HBox";
        case UNITYUI_VERTICALLAYOUTGROUP: return "VBox";
        default: return "Grid";
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityUiLayoutMapper::GetPadding( const CUnityUiComponent& group, Int32 padding[ 4 ] )
{GUCEF_TRACE;

    padding[ 0 ] = padding[ 1 ] = padding[ 2 ] = padding[ 3 ] = 0;
    const CORE::CDataNode* member = group.FindMember( "m_Padding" );
    if ( GUCEF_NULL == member )
        return;
    padding[ 0 ] = CUnityYamlReader::GetInt32( *member, "m_Left", 0 );
    padding[ 1 ] = CUnityYamlReader::GetInt32( *member, "m_Top", 0 );
    padding[ 2 ] = CUnityYamlReader::GetInt32( *member, "m_Right", 0 );
    padding[ 3 ] = CUnityYamlReader::GetInt32( *member, "m_Bottom", 0 );
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiLayoutMapper::IsUniformPadding( const CUnityUiComponent& group, Int32& padding )
{GUCEF_TRACE;

    Int32 sides[ 4 ];
    GetPadding( group, sides );
    padding = sides[ 0 ];
    return sides[ 0 ] == sides[ 1 ] && sides[ 1 ] == sides[ 2 ] && sides[ 2 ] == sides[ 3 ];
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiLayoutMapper::HasPadding( const CUnityUiComponent& group )
{GUCEF_TRACE;

    Int32 sides[ 4 ];
    GetPadding( group, sides );
    return 0 != sides[ 0 ] || 0 != sides[ 1 ] || 0 != sides[ 2 ] || 0 != sides[ 3 ];
}

/*-------------------------------------------------------------------------*/

void
CUnityUiLayoutMapper::GetChildren( CUnityUiBuildContext& context, UInt32 node, GUCEF::vector< UInt32 >& placed, GUCEF::vector< UInt32 >& ignored )
{GUCEF_TRACE;

    const CUnityUiNodeInfo& info = context.GetTree().Get( node );
    const CUnityUiComponent* group = GUCEF_NULL;
    for ( UInt32 k=UNITYUI_HORIZONTALLAYOUTGROUP; k<=UNITYUI_GRIDLAYOUTGROUP && GUCEF_NULL == group; ++k )
        group = info.Find( (EUnityUiKind) k );
    const bool groupEnabled = GUCEF_NULL != group && group->IsEnabled();

    for ( size_t c=0; c<info.children.size(); ++c )
    {
        const UInt32 child = info.children[ c ];
        if ( context.IsConsumed( child ) )
            continue;
        const CUnityUiNodeInfo& childInfo = context.GetTree().Get( child );
        const CUnityUiComponent* element = FindElement( childInfo );
        const bool ignores = !groupEnabled || ( GUCEF_NULL != element && element->GetBool( "m_IgnoreLayout", false ) );
        if ( ignores )
            ignored.push_back( child );
        else
            placed.push_back( child );
    }
}

/*-------------------------------------------------------------------------*/

Int32
CUnityUiLayoutMapper::GetMainAlignment( const CUnityUiComponent& group )
{GUCEF_TRACE;

    const Int32 alignment = group.GetInt( "m_ChildAlignment", 0 );
    return UNITYUI_HORIZONTALLAYOUTGROUP == group.kind ? alignment % 3 : alignment / 3;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiLayoutMapper::HasFillingChild( CUnityUiBuildContext& context, UInt32 /* node */, const CUnityUiComponent& group, const GUCEF::vector< UInt32 >& placed )
{GUCEF_TRACE;

    for ( size_t c=0; c<placed.size(); ++c )
    {
        if ( !context.GetTree().Get( placed[ c ] ).isActive )
            continue;
        CUnityUiSlot slot;
        ComputeBoxSlot( context, group, placed[ c ], UNITYUI_HORIZONTALLAYOUTGROUP == group.kind, slot, false );
        if ( slot.fill > 0.0f )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiLayoutMapper::IsReversed( const CUnityUiComponent& group )
{GUCEF_TRACE;

    return group.GetBool( "m_ReverseArrangement", false );
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiLayoutMapper::HasHeightFit( const CUnityUiNodeInfo& info )
{GUCEF_TRACE;

    const CUnityUiComponent* fitter = info.Find( UNITYUI_CONTENTSIZEFITTER );
    return GUCEF_NULL != fitter && fitter->IsEnabled() && fitter->GetInt( "m_VerticalFit", 0 ) > 0;
}

/*-------------------------------------------------------------------------*/

bool
CUnityUiLayoutMapper::HasWidthFit( const CUnityUiNodeInfo& info )
{GUCEF_TRACE;

    const CUnityUiComponent* fitter = info.Find( UNITYUI_CONTENTSIZEFITTER );
    return GUCEF_NULL != fitter && fitter->IsEnabled() && fitter->GetInt( "m_HorizontalFit", 0 ) > 0;
}

/*-------------------------------------------------------------------------*/

void
CUnityUiLayoutMapper::ApplyGroup( CUnityUiBuildContext& context, UInt32 node, const CUnityUiComponent& group, CORE::CDataNode& widget, bool padded, const GUCEF::vector< UInt32 >& placed, const CUnityRectTransform& rect )
{GUCEF_TRACE;

    Int32 sides[ 4 ];
    GetPadding( group, sides );
    if ( padded && 0 != sides[ 0 ] )
        context.SetIntProperty( widget, GUI::EWidgetProperty_Padding, sides[ 0 ] );

    bool rounded = false;
    if ( UNITYUI_GRIDLAYOUTGROUP != group.kind )
    {
        const Int32 spacing = CUnityUiNumbers::RoundPixels( group.GetFloat( "m_Spacing", 0.0f ), &rounded );
        context.SetIntProperty( widget, GUI::EWidgetProperty_Spacing, spacing );
        if ( rounded )
            context.NoteRounded();

        // the room left goes to the children with a weight in proportion to the weights; Unity adds the share to the size the child asks for
        const bool horizontal = UNITYUI_HORIZONTALLAYOUTGROUP == group.kind;
        const UInt32 main = horizontal ? 0 : 1;
        Float32 ratio = -1.0f;
        bool unequal = false;
        for ( size_t c=0; c<placed.size(); ++c )
        {
            const CUnityUiNodeInfo& child = context.GetTree().Get( placed[ c ] );
            if ( !child.isActive )
                continue;
            CChildDemand demand;
            GetDemand( group, child, demand );
            if ( demand.flexible[ main ] <= 0.0f )
                continue;
            if ( demand.controlled[ main ] && demand.preferred[ main ] < 0.0f && demand.contentBased )
            {
                unequal = true;
                continue;
            }
            const Float32 asked = demand.controlled[ main ] ? ( demand.preferred[ main ] < 0.0f ? 0.0f : demand.preferred[ main ] ) : child.rect.sizeDelta[ main ];
            const Float32 own = asked / demand.flexible[ main ];
            if ( ratio < 0.0f )
                ratio = own;
            else
            if ( fabsf( own - ratio ) > 0.01f )
                unequal = true;
        }
        if ( unequal )
        {
            context.Approximate( node, "the children that fill the room ask for different sizes: Unity adds the share of the room that is left to the size a child asks for, the box divides the room "
                                       "that is left after the children that do not fill, so the children that fill get shares in proportion to their weights, without their own sizes" );
            context.AddFact( widget, "fillSharesIncludeAskedSize", "true" );
        }
        return;
    }

    // a grid: the cells are as many columns as the constraint says or the width has room for
    const CORE::CDataNode* cell = group.FindMember( "m_CellSize" );
    const CORE::CDataNode* gaps = group.FindMember( "m_Spacing" );
    const Float32 cellX = GUCEF_NULL != cell ? CUnityYamlReader::GetFloat( *cell, "x", 100.0f ) : 100.0f;
    const Float32 cellY = GUCEF_NULL != cell ? CUnityYamlReader::GetFloat( *cell, "y", 100.0f ) : 100.0f;
    const Float32 gapX = GUCEF_NULL != gaps ? CUnityYamlReader::GetFloat( *gaps, "x", 0.0f ) : 0.0f;
    const Float32 gapY = GUCEF_NULL != gaps ? CUnityYamlReader::GetFloat( *gaps, "y", 0.0f ) : 0.0f;
    context.SetIntProperty( widget, GUI::EWidgetProperty_Spacing, CUnityUiNumbers::RoundPixels( gapX, &rounded ) );
    if ( rounded )
        context.NoteRounded();
    if ( fabsf( gapX - gapY ) > 0.01f )
    {
        context.Approximate( node, "the grid has a different spacing between its columns (" + CUnityUiNumbers::FormatFloat( gapX ) + ") and between its rows (" + CUnityUiNumbers::FormatFloat( gapY ) + "): the layout's grid has one spacing" );
        context.AddFact( widget, "spacingY", CUnityUiNumbers::FormatFloat( gapY ) );
    }

    UInt32 visible = 0;
    for ( size_t c=0; c<placed.size(); ++c )
        if ( context.GetTree().Get( placed[ c ] ).isActive )
            ++visible;
    const Int32 constraint = group.GetInt( "m_Constraint", 0 );
    const Int32 constraintCount = group.GetInt( "m_ConstraintCount", 2 ) < 1 ? 1 : group.GetInt( "m_ConstraintCount", 2 );
    const bool widthKnown = !rect.IsStretched( 0 );
    Int32 columns = 1;
    if ( 1 == constraint )
        columns = constraintCount;
    else
    if ( 2 == constraint )
        columns = visible > 0 ? (Int32) ( ( visible + (UInt32) constraintCount - 1 ) / (UInt32) constraintCount ) : 1;
    else
    if ( widthKnown )
    {
        const Float32 inner = rect.sizeDelta[ 0 ] - (Float32) ( sides[ 0 ] + sides[ 2 ] );
        columns = 1;
        if ( cellX + gapX > 0.0f && inner + 0.001f >= cellX )
            columns = 1 + (Int32) floorf( ( inner - cellX ) / ( cellX + gapX ) + 0.001f );
    }
    else
    {
        context.Approximate( node, "the number of columns of the grid follows its width, which follows its parent: one column is used" );
    }
    if ( columns < 1 )
        columns = 1;
    context.SetIntProperty( widget, GUI::EWidgetProperty_Columns, columns );

    // the columns of the layout's grid are equal parts of the width: they match the fixed cells when the width is just what the cells need
    if ( widthKnown )
    {
        const Float32 needed = (Float32) columns * cellX + (Float32) ( columns - 1 ) * gapX + (Float32) ( sides[ 0 ] + sides[ 2 ] );
        if ( fabsf( rect.sizeDelta[ 0 ] - needed ) > 0.5f )
        {
            context.Approximate( node, "the cells of the grid are " + CUnityUiNumbers::FormatFloat( cellX ) + " wide and do not fill its width: the layout's grid divides the width in equal columns (the cells are placed at the start of their column)" );
            context.AddFact( widget, "cellSize", CUnityUiNumbers::FormatFloat( cellX ) + "," + CUnityUiNumbers::FormatFloat( cellY ) );
        }
    }
    else
    if ( 0 == constraint )
    {
        context.AddFact( widget, "cellSize", CUnityUiNumbers::FormatFloat( cellX ) + "," + CUnityUiNumbers::FormatFloat( cellY ) );
    }
    else
    {
        context.Approximate( node, "the cells of the grid are " + CUnityUiNumbers::FormatFloat( cellX ) + " wide and the grid stretches with its parent: the layout's grid divides the width in equal columns" );
        context.AddFact( widget, "cellSize", CUnityUiNumbers::FormatFloat( cellX ) + "," + CUnityUiNumbers::FormatFloat( cellY ) );
    }
    if ( group.GetInt( "m_StartCorner", 0 ) != 0 || group.GetInt( "m_StartAxis", 0 ) != 0 )
    {
        context.Approximate( node, "the grid starts in another corner or fills its columns first: the layout's grid fills rows from the top left" );
        context.AddFact( widget, "startCorner", CORE::Int32ToString( group.GetInt( "m_StartCorner", 0 ) ) );
        context.AddFact( widget, "startAxis", CORE::Int32ToString( group.GetInt( "m_StartAxis", 0 ) ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityUiLayoutMapper::GetSlot( CUnityUiBuildContext& context, UInt32 /* groupNode */, const CUnityUiComponent& group, UInt32 childNode, CUnityUiSlot& slot )
{GUCEF_TRACE;

    slot = CUnityUiSlot();
    if ( UNITYUI_GRIDLAYOUTGROUP == group.kind )
    {
        // a cell of the grid has the size the group gives it and sits at the start of its column
        const CORE::CDataNode* cell = group.FindMember( "m_CellSize" );
        const Float32 cellX = GUCEF_NULL != cell ? CUnityYamlReader::GetFloat( *cell, "x", 100.0f ) : 100.0f;
        const Float32 cellY = GUCEF_NULL != cell ? CUnityYamlReader::GetFloat( *cell, "y", 100.0f ) : 100.0f;
        bool rounded = false;
        slot.size = "0," + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( cellX, &rounded ) ) + " 0," + CORE::Int32ToString( CUnityUiNumbers::RoundPixels( cellY, &rounded ) );
        if ( rounded )
            context.NoteRounded();
        const Int32 alignment = group.GetInt( "m_ChildAlignment", 0 );
        slot.hAlign = GetHorizontalName( alignment % 3 );
        slot.vAlign = GetVerticalName( alignment / 3 );
        return;
    }
    ComputeBoxSlot( context, group, childNode, UNITYUI_HORIZONTALLAYOUTGROUP == group.kind, slot, true );
}

/*-------------------------------------------------------------------------*/

void
CUnityUiLayoutMapper::ApplySlot( CUnityUiBuildContext& context, CORE::CDataNode& widget, const CUnityUiSlot& slot )
{GUCEF_TRACE;

    if ( slot.fill > 0.0f )
        context.SetFloatProperty( widget, GUI::EWidgetProperty_SlotFill, slot.fill );
    context.SetProperty( widget, GUI::EWidgetProperty_SlotPadding, slot.padding );
    context.SetProperty( widget, GUI::EWidgetProperty_SlotHAlign, slot.hAlign );
    context.SetProperty( widget, GUI::EWidgetProperty_SlotVAlign, slot.vAlign );
    for ( CORE::CString::StringMap::const_iterator f=slot.facts.begin(); f!=slot.facts.end(); ++f )
        context.AddFact( widget, f->first, f->second );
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

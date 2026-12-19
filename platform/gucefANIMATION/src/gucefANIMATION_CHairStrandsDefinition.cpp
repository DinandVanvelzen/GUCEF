/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CDATANODEARRAYS_H
#include "gucefANIMATION_CDataNodeArrays.h"
#define GUCEF_ANIMATION_CDATANODEARRAYS_H
#endif /* GUCEF_ANIMATION_CDATANODEARRAYS_H ? */

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CHairStrandsDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CHairStrandsDefinition::FileExtension = "guphair";
const char* const CHairStrandsDefinition::FormatName = "hair";
const UInt32 CHairStrandsDefinition::InvalidIndex;
const UInt32 CHairStrandsDefinition::FormatVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef CHairStrandsDefinition::SGroup TGroup;
typedef CHairStrandsDefinition::SLod TLod;

/*-------------------------------------------------------------------------*/

bool
Fail( CORE::CString& problem, const CORE::CString& why )
{GUCEF_TRACE;
    problem = why;
    return false;
}

/*-------------------------------------------------------------------------*/

/** The value rounded to the nearest whole number, half up; a value that is a float rounding error short of a half counts as the half */
UInt32
RoundHalfUp( double value )
{GUCEF_TRACE;
    return (UInt32) floor( value + 0.5 + 1.0e-5 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
GroupText( size_t group )
{GUCEF_TRACE;
    return "group " + CORE::UInt32ToString( (UInt32) group );
}

/*-------------------------------------------------------------------------*/

/** The strands and points of a group are consistent with each other */
bool
IsGroupValid( const TGroup& g, size_t group, const CORE::CString::StringVector& boneNames, bool isBound, CORE::CString& problem )
{GUCEF_TRACE;
    const CORE::CString at = GroupText( group );
    const size_t strands = g.strandFirstPoint.size();
    if ( g.strandPointCount.size() != strands )
        return Fail( problem, at + ": strandFirstPoint and strandPointCount need one entry per strand" );
    if ( 0 != g.points.size() % 3 )
        return Fail( problem, at + ": points needs 3 floats per point" );
    const size_t pointCount = g.points.size() / 3;
    for ( size_t s=0; s<strands; ++s )
        if ( (UInt64) g.strandFirstPoint[ s ] + (UInt64) g.strandPointCount[ s ] > (UInt64) pointCount )
            return Fail( problem, at + ": a strand reaches beyond the points" );
    if ( !g.widths.empty() && g.widths.size() != pointCount )
        return Fail( problem, at + ": widths needs 1 float per point or none" );
    if ( !g.colours.empty() && g.colours.size() != pointCount * 3 )
        return Fail( problem, at + ": colours needs 3 floats per point or none" );
    if ( !g.rootUVs.empty() && g.rootUVs.size() != strands * 2 )
        return Fail( problem, at + ": rootUVs needs 2 floats per strand or none" );
    if ( !g.guide.empty() && g.guide.size() != strands )
        return Fail( problem, at + ": guide needs 1 flag per strand or none" );

    if ( g.bindTriangles.empty() )
    {
        if ( !g.bindBarycentrics.empty() || !g.bindJoints.empty() || !g.bindWeights.empty() )
            return Fail( problem, at + ": binding data without bindTriangles" );
        return true;
    }
    if ( !isBound )
        return Fail( problem, at + ": bound strands need the name of the bind mesh" );
    if ( g.bindTriangles.size() != strands || g.bindBarycentrics.size() != strands * 3 )
        return Fail( problem, at + ": the binding needs a triangle and 3 barycentric coordinates per strand" );
    if ( 0 == g.bindInfluences || g.bindJoints.size() != strands * g.bindInfluences || g.bindWeights.size() != strands * g.bindInfluences )
        return Fail( problem, at + ": the binding needs bindInfluences joints and weights per strand" );
    for ( size_t i=0; i<g.bindJoints.size(); ++i )
        if ( g.bindJoints[ i ] >= boneNames.size() )
            return Fail( problem, at + ": a binding joint is beyond boneNames" );
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether a node of settings holds anything */
bool
IsEmptyNode( const CORE::CDataNode& node )
{GUCEF_TRACE;
    return !node.HasChildren() && 0 == node.GetAttCount();
}

/*-------------------------------------------------------------------------*/

void
PutSettings( CORE::CDataNode& parent, const char* name, const CORE::CDataNode& settings )
{GUCEF_TRACE;
    if ( IsEmptyNode( settings ) )
        return;
    CORE::CDataNode* copy = parent.AddChild( settings );
    if ( GUCEF_NULL != copy )
        copy->SetName( name );
}

/*-------------------------------------------------------------------------*/

void
GetSettings( const CORE::CDataNode& parent, const char* name, CORE::CDataNode& settings )
{GUCEF_TRACE;
    settings = CORE::CDataNode( name, GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNode* child = parent.FindChild( name );
    if ( GUCEF_NULL != child )
    {
        settings = *child;
        settings.SetName( name );
    }
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CHairStrandsDefinition::SLod::SLod( void )
    : screenSize( 1.0f )
    , curveDecimation( 1.0f )
    , vertexDecimation( 1.0f )
    , angularThreshold( 1.0f )
    , thicknessScale( 1.0f )
    , visible( true )
    , sourceLod( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CHairStrandsDefinition::SGroup::SGroup( void )
    : name()
    , material()
    , width( 0.01f )
    , widthOverride( false )
    , rootScale( 1.0f )
    , tipScale( 1.0f )
    , shadowDensity( 1.0f )
    , strandFirstPoint()
    , strandPointCount()
    , rootUVs()
    , guide()
    , points()
    , widths()
    , colours()
    , bindTriangles()
    , bindBarycentrics()
    , bindInfluences( 0 )
    , bindJoints()
    , bindWeights()
    , physics( "physics", GUCEF_DATATYPE_OBJECT )
    , interpolation( "interpolation", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CHairStrandsDefinition::SContent::SContent( void )
    : name()
    , nodeName()
    , bindMesh()
    , bindSubMesh( -1 )
    , boneNames()
    , bakedTexture()
    , bakedTextureMinLod( 0 )
    , basisType()
    , curveType()
    , groups()
    , lods()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CHairStrandsDefinition::CHairStrandsDefinition( void )
    : m_content()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

const CHairStrandsDefinition::SContent&
CHairStrandsDefinition::GetContent( void ) const
{GUCEF_TRACE;
    return m_content;
}

/*-------------------------------------------------------------------------*/

void
CHairStrandsDefinition::SetContent( const SContent& content )
{GUCEF_TRACE;
    m_content = content;
}

/*-------------------------------------------------------------------------*/

UInt32
CHairStrandsDefinition::GetStrandCount( void ) const
{GUCEF_TRACE;
    size_t count = 0;
    for ( size_t g=0; g<m_content.groups.size(); ++g )
        count += m_content.groups[ g ].strandFirstPoint.size();
    return static_cast< UInt32 >( count );
}

/*-------------------------------------------------------------------------*/

UInt32
CHairStrandsDefinition::GetPointCount( void ) const
{GUCEF_TRACE;
    size_t count = 0;
    for ( size_t g=0; g<m_content.groups.size(); ++g )
        count += m_content.groups[ g ].points.size() / 3;
    return static_cast< UInt32 >( count );
}

/*-------------------------------------------------------------------------*/

bool
CHairStrandsDefinition::IsBound( void ) const
{GUCEF_TRACE;
    return !m_content.bindMesh.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

UInt32
CHairStrandsDefinition::FindGroup( const CORE::CString& name ) const
{GUCEF_TRACE;
    for ( size_t g=0; g<m_content.groups.size(); ++g )
        if ( m_content.groups[ g ].name == name )
            return static_cast< UInt32 >( g );
    return InvalidIndex;
}

/*-------------------------------------------------------------------------*/

bool
CHairStrandsDefinition::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;
    const SContent& c = m_content;
    if ( c.groups.empty() )
        return Fail( problem, "the groom needs at least one group" );
    const bool isBound = !c.bindMesh.IsNULLOrEmpty();
    for ( size_t g=0; g<c.groups.size(); ++g )
        if ( !IsGroupValid( c.groups[ g ], g, c.boneNames, isBound, problem ) )
            return false;
    for ( size_t l=0; l<c.lods.size(); ++l )
    {
        const SLod& lod = c.lods[ l ];
        const CORE::CString at = "level " + CORE::UInt32ToString( (UInt32) l );
        if ( !( lod.curveDecimation >= 0.0f && lod.curveDecimation <= 1.0f ) )
            return Fail( problem, at + ": curveDecimation is a fraction from 0 to 1" );
        if ( !( lod.vertexDecimation >= 0.0f && lod.vertexDecimation <= 1.0f ) )
            return Fail( problem, at + ": vertexDecimation is a fraction from 0 to 1" );
        if ( !( lod.thicknessScale >= 0.0f ) )
            return Fail( problem, at + ": thicknessScale is not negative" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CHairStrandsDefinition::KeptStrandCount( UInt32 count, Float32 fraction )
{GUCEF_TRACE;
    if ( 0 == count || !( fraction > 0.0f ) )
        return 0;
    UInt32 kept = RoundHalfUp( (double) count * (double) fraction );
    kept = kept < 1 ? 1 : kept;
    return kept > count ? count : kept;
}

/*-------------------------------------------------------------------------*/

UInt32
CHairStrandsDefinition::KeptPointCount( UInt32 count, Float32 fraction )
{GUCEF_TRACE;
    if ( 0 == count )
        return 0;
    const UInt32 minimum = count < 2 ? count : 2;
    UInt32 kept = fraction > 0.0f ? RoundHalfUp( (double) count * (double) fraction ) : 0;
    kept = kept < minimum ? minimum : kept;
    return kept > count ? count : kept;
}

/*-------------------------------------------------------------------------*/

bool
CHairStrandsDefinition::GetDrawnStrands( UInt32 group, TUInt32Vector& strands ) const
{GUCEF_TRACE;
    strands.clear();
    if ( group >= m_content.groups.size() )
        return false;
    const SGroup& g = m_content.groups[ group ];
    for ( size_t s=0; s<g.strandFirstPoint.size(); ++s )
        if ( g.guide.empty() || 0 == g.guide[ s ] )
            strands.push_back( static_cast< UInt32 >( s ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairStrandsDefinition::GetGuideStrands( UInt32 group, TUInt32Vector& strands ) const
{GUCEF_TRACE;
    strands.clear();
    if ( group >= m_content.groups.size() )
        return false;
    const SGroup& g = m_content.groups[ group ];
    if ( g.guide.empty() )
        return true;
    for ( size_t s=0; s<g.guide.size(); ++s )
        if ( 0 != g.guide[ s ] )
            strands.push_back( static_cast< UInt32 >( s ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairStrandsDefinition::GetLodStrands( UInt32 group, UInt32 lod, TUInt32Vector& strands ) const
{GUCEF_TRACE;
    strands.clear();
    if ( lod >= m_content.lods.size() )
        return false;
    TUInt32Vector drawn;
    if ( !GetDrawnStrands( group, drawn ) )
        return false;
    const UInt32 count = static_cast< UInt32 >( drawn.size() );
    const UInt32 kept = KeptStrandCount( count, m_content.lods[ lod ].curveDecimation );
    for ( UInt32 j=0; j<kept; ++j )
        strands.push_back( drawn[ (UInt32) ( ( (UInt64) j * count ) / kept ) ] );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairStrandsDefinition::GetLodStrandPoints( UInt32 group, UInt32 strand, UInt32 lod, TUInt32Vector& points ) const
{GUCEF_TRACE;
    points.clear();
    if ( group >= m_content.groups.size() || lod >= m_content.lods.size() )
        return false;
    const SGroup& g = m_content.groups[ group ];
    if ( strand >= g.strandFirstPoint.size() )
        return false;
    const UInt32 first = g.strandFirstPoint[ strand ];
    const UInt32 count = g.strandPointCount[ strand ];
    const UInt32 kept = KeptPointCount( count, m_content.lods[ lod ].vertexDecimation );
    if ( 1 == kept )
        points.push_back( first );
    for ( UInt32 j=0; j<kept && kept > 1; ++j )
    {
        // evenly spaced over the strand, root and tip included, rounded half up
        const UInt64 numerator = (UInt64) j * ( count - 1 ) * 2 + ( kept - 1 );
        points.push_back( first + (UInt32) ( numerator / ( (UInt64) 2 * ( kept - 1 ) ) ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairStrandsDefinition::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;
    typedef CDataNodeArrays A;
    const SContent& c = m_content;
    for ( size_t g=0; g<c.groups.size(); ++g )
    {
        const SGroup& group = c.groups[ g ];
        if ( !A::IsEncodable( group.points.size(), 4 ) || !A::IsEncodable( group.bindJoints.size(), 4 ) || !A::IsEncodable( group.strandFirstPoint.size(), 4 ) )
            return false;
    }

    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "format", CORE::CString( FormatName ) );
    node.SetAttribute( "version", FormatVersion );
    node.SetAttribute( "encoding", CORE::CString( A::Encoding ) );
    node.SetAttribute( "name", c.name );
    node.SetAttribute( "nodeName", c.nodeName );
    node.SetAttribute( "bindMesh", c.bindMesh );
    node.SetAttribute( "bindSubMesh", c.bindSubMesh );
    node.SetAttribute( "bakedTexture", c.bakedTexture );
    node.SetAttribute( "bakedTextureMinLod", c.bakedTextureMinLod );
    node.SetAttribute( "basisType", c.basisType );
    node.SetAttribute( "curveType", c.curveType );

    node.DelChild( "boneNames" );
    A::PutStrings( node, "boneNames", c.boneNames );

    node.DelChild( "groups" );
    CORE::CDataNode* groups = node.AddChild( "groups", GUCEF_DATATYPE_ARRAY );
    for ( size_t g=0; g<c.groups.size(); ++g )
    {
        const SGroup& group = c.groups[ g ];
        CORE::CDataNode* groupNode = groups->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        groupNode->SetAttribute( "name", group.name );
        groupNode->SetAttribute( "material", group.material );
        A::PutFloat( *groupNode, "width", group.width );
        groupNode->SetAttribute( "widthOverride", (UInt32) ( group.widthOverride ? 1 : 0 ) );
        A::PutFloat( *groupNode, "rootScale", group.rootScale );
        A::PutFloat( *groupNode, "tipScale", group.tipScale );
        A::PutFloat( *groupNode, "shadowDensity", group.shadowDensity );
        A::PutUInt32s( *groupNode, "strandFirstPoint", group.strandFirstPoint );
        A::PutUInt32s( *groupNode, "strandPointCount", group.strandPointCount );
        A::PutFloats( *groupNode, "rootUVs", group.rootUVs );
        A::PutUInt8s( *groupNode, "guide", group.guide );
        A::PutFloats( *groupNode, "points", group.points );
        A::PutFloats( *groupNode, "widths", group.widths );
        A::PutFloats( *groupNode, "colours", group.colours );
        A::PutUInt32s( *groupNode, "bindTriangles", group.bindTriangles );
        A::PutFloats( *groupNode, "bindBarycentrics", group.bindBarycentrics );
        groupNode->SetAttribute( "bindInfluences", group.bindInfluences );
        A::PutUInt32s( *groupNode, "bindJoints", group.bindJoints );
        A::PutFloats( *groupNode, "bindWeights", group.bindWeights );
        PutSettings( *groupNode, "physics", group.physics );
        PutSettings( *groupNode, "interpolation", group.interpolation );
    }

    node.DelChild( "lods" );
    CORE::CDataNode* lods = node.AddChild( "lods", GUCEF_DATATYPE_ARRAY );
    for ( size_t l=0; l<c.lods.size(); ++l )
    {
        const SLod& lod = c.lods[ l ];
        CORE::CDataNode* lodNode = lods->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        A::PutFloat( *lodNode, "screenSize", lod.screenSize );
        A::PutFloat( *lodNode, "curveDecimation", lod.curveDecimation );
        A::PutFloat( *lodNode, "vertexDecimation", lod.vertexDecimation );
        A::PutFloat( *lodNode, "angularThreshold", lod.angularThreshold );
        A::PutFloat( *lodNode, "thicknessScale", lod.thicknessScale );
        lodNode->SetAttribute( "visible", (UInt32) ( lod.visible ? 1 : 0 ) );
        lodNode->SetAttribute( "sourceLod", lod.sourceLod );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHairStrandsDefinition::Deserialize( const CORE::CDataNode& node, CORE::CString& problem )
{GUCEF_TRACE;
    typedef CDataNodeArrays A;
    if ( !CheckDocumentFormat( node, FormatName, FormatVersion ) )
        return Fail( problem, "the data is not a hair document (format \"hair\")" );
    if ( !A::CheckEncoding( node, problem ) )
        return false;

    SContent c;
    c.name = node.GetAttributeValueOrChildValueByName( "name" ).AsString();
    c.nodeName = node.GetAttributeValueOrChildValueByName( "nodeName" ).AsString();
    c.bindMesh = node.GetAttributeValueOrChildValueByName( "bindMesh" ).AsString();
    c.bindSubMesh = node.GetAttributeValueOrChildValueByName( "bindSubMesh" ).AsInt32( -1 );
    c.bakedTexture = node.GetAttributeValueOrChildValueByName( "bakedTexture" ).AsString();
    c.bakedTextureMinLod = node.GetAttributeValueOrChildValueByName( "bakedTextureMinLod" ).AsUInt32( 0 );
    c.basisType = node.GetAttributeValueOrChildValueByName( "basisType" ).AsString();
    c.curveType = node.GetAttributeValueOrChildValueByName( "curveType" ).AsString();
    A::GetStrings( node, "boneNames", c.boneNames );

    const CORE::CDataNode* groups = node.FindChild( "groups" );
    if ( GUCEF_NULL != groups )
    {
        for ( const CORE::CDataNode* groupNode = groups->GetFirstChild(); GUCEF_NULL != groupNode; groupNode = groupNode->GetNext() )
        {
            SGroup group;
            group.name = groupNode->GetAttributeValueOrChildValueByName( "name" ).AsString();
            group.material = groupNode->GetAttributeValueOrChildValueByName( "material" ).AsString();
            group.widthOverride = 0 != groupNode->GetAttributeValueOrChildValueByName( "widthOverride" ).AsUInt32( 0 );
            group.bindInfluences = groupNode->GetAttributeValueOrChildValueByName( "bindInfluences" ).AsUInt32( 0 );
            if ( !A::GetFloat( *groupNode, "width", group.width, problem ) || !A::GetFloat( *groupNode, "rootScale", group.rootScale, problem ) ||
                 !A::GetFloat( *groupNode, "tipScale", group.tipScale, problem ) || !A::GetFloat( *groupNode, "shadowDensity", group.shadowDensity, problem ) ||
                 !A::GetUInt32s( *groupNode, "strandFirstPoint", group.strandFirstPoint, problem ) || !A::GetUInt32s( *groupNode, "strandPointCount", group.strandPointCount, problem ) ||
                 !A::GetFloats( *groupNode, "rootUVs", group.rootUVs, problem ) || !A::GetUInt8s( *groupNode, "guide", group.guide, problem ) ||
                 !A::GetFloats( *groupNode, "points", group.points, problem ) || !A::GetFloats( *groupNode, "widths", group.widths, problem ) ||
                 !A::GetFloats( *groupNode, "colours", group.colours, problem ) || !A::GetUInt32s( *groupNode, "bindTriangles", group.bindTriangles, problem ) ||
                 !A::GetFloats( *groupNode, "bindBarycentrics", group.bindBarycentrics, problem ) || !A::GetUInt32s( *groupNode, "bindJoints", group.bindJoints, problem ) ||
                 !A::GetFloats( *groupNode, "bindWeights", group.bindWeights, problem ) )
                return false;
            GetSettings( *groupNode, "physics", group.physics );
            GetSettings( *groupNode, "interpolation", group.interpolation );
            c.groups.push_back( group );
        }
    }

    const CORE::CDataNode* lods = node.FindChild( "lods" );
    if ( GUCEF_NULL != lods )
    {
        UInt32 index = 0;
        for ( const CORE::CDataNode* lodNode = lods->GetFirstChild(); GUCEF_NULL != lodNode; lodNode = lodNode->GetNext(), ++index )
        {
            const CORE::CString geometry = lodNode->GetAttributeValueOrChildValueByName( "geometryType" ).AsString( CORE::CString( "strands" ) );
            if ( geometry == "cards" || geometry == "meshes" )
                return Fail( problem, "level " + CORE::UInt32ToString( index ) + " draws " + geometry + ": cards and meshes are meshes of the scene and are not part of a hair document" );
            if ( geometry != "strands" )
                return Fail( problem, "level " + CORE::UInt32ToString( index ) + " has the unknown geometry type \"" + geometry + "\"" );
            SLod lod;
            lod.visible = 0 != lodNode->GetAttributeValueOrChildValueByName( "visible" ).AsUInt32( 1 );
            lod.sourceLod = lodNode->GetAttributeValueOrChildValueByName( "sourceLod" ).AsUInt32( index );
            if ( !A::GetFloat( *lodNode, "screenSize", lod.screenSize, problem ) || !A::GetFloat( *lodNode, "curveDecimation", lod.curveDecimation, problem ) ||
                 !A::GetFloat( *lodNode, "vertexDecimation", lod.vertexDecimation, problem ) || !A::GetFloat( *lodNode, "angularThreshold", lod.angularThreshold, problem ) ||
                 !A::GetFloat( *lodNode, "thicknessScale", lod.thicknessScale, problem ) )
                return false;
            c.lods.push_back( lod );
        }
    }

    CHairStrandsDefinition candidate;
    candidate.SetContent( c );
    if ( !candidate.IsValid( problem ) )
        return false;
    m_content = c;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

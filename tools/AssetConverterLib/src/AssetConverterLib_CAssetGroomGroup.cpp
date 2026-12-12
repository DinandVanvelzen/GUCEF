/*
 *  a group of strands of a groom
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

#ifndef ASSETCONVERTERLIB_CASSETVALUECODEC_H
#include "AssetConverterLib_CAssetValueCodec.h"
#define ASSETCONVERTERLIB_CASSETVALUECODEC_H
#endif /* ASSETCONVERTERLIB_CASSETVALUECODEC_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CAssetGroomGroup.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetGroomGroup::CAssetGroomGroup( void )
    : name()
    , material( -1 )
    , width( 0.0f )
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
    , bindJoints()
    , bindWeights()
    , bindInfluences( 0 )
    , physics( "physics", GUCEF_DATATYPE_OBJECT )
    , interpolation( "interpolation", GUCEF_DATATYPE_OBJECT )
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAssetGroomGroup::GetStrandCount( void ) const
{GUCEF_TRACE;

    return (UInt32) strandFirstPoint.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CAssetGroomGroup::GetPointCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( points.size() / 3 );
}

/*-------------------------------------------------------------------------*/

bool
CAssetGroomGroup::IsGuide( UInt32 strand ) const
{GUCEF_TRACE;

    return strand < guide.size() && 0 != guide[ strand ];
}

/*-------------------------------------------------------------------------*/

bool
CAssetGroomGroup::IsValid( CORE::CString& problem ) const
{GUCEF_TRACE;

    problem.Clear();
    if ( points.size() % 3 != 0 )
    {
        problem = "points: " + CORE::UInt32ToString( (UInt32) points.size() ) + " values are not a multiple of 3";
        return false;
    }
    const UInt32 pointCount = GetPointCount();
    const UInt32 strandCount = GetStrandCount();
    if ( strandPointCount.size() != strandCount )
    {
        problem = "strandPointCount: " + CORE::UInt32ToString( (UInt32) strandPointCount.size() ) + " entries for " + CORE::UInt32ToString( strandCount ) + " strands";
        return false;
    }
    for ( UInt32 s=0; s<strandCount; ++s )
    {
        const UInt64 end = (UInt64) strandFirstPoint[ s ] + strandPointCount[ s ];
        if ( end > pointCount )
        {
            problem = "strand " + CORE::UInt32ToString( s ) + ": the points " + CORE::UInt32ToString( strandFirstPoint[ s ] ) + " + " + CORE::UInt32ToString( strandPointCount[ s ] ) + " end beyond the " + CORE::UInt32ToString( pointCount ) + " points";
            return false;
        }
    }
    if ( !widths.empty() && widths.size() != pointCount )
    {
        problem = "widths: " + CORE::UInt32ToString( (UInt32) widths.size() ) + " values for " + CORE::UInt32ToString( pointCount ) + " points";
        return false;
    }
    if ( !colours.empty() && colours.size() != points.size() )
    {
        problem = "colours: " + CORE::UInt32ToString( (UInt32) colours.size() ) + " values for " + CORE::UInt32ToString( pointCount ) + " points, 3 each expected";
        return false;
    }
    if ( !rootUVs.empty() && rootUVs.size() != (size_t) strandCount * 2 )
    {
        problem = "rootUVs: " + CORE::UInt32ToString( (UInt32) rootUVs.size() ) + " values for " + CORE::UInt32ToString( strandCount ) + " strands, 2 each expected";
        return false;
    }
    if ( !guide.empty() && guide.size() != strandCount )
    {
        problem = "guide: " + CORE::UInt32ToString( (UInt32) guide.size() ) + " flags for " + CORE::UInt32ToString( strandCount ) + " strands";
        return false;
    }
    if ( !bindTriangles.empty() && bindTriangles.size() != strandCount )
    {
        problem = "bindTriangles: " + CORE::UInt32ToString( (UInt32) bindTriangles.size() ) + " entries for " + CORE::UInt32ToString( strandCount ) + " strands";
        return false;
    }
    if ( !bindBarycentrics.empty() && bindBarycentrics.size() != (size_t) strandCount * 3 )
    {
        problem = "bindBarycentrics: " + CORE::UInt32ToString( (UInt32) bindBarycentrics.size() ) + " values for " + CORE::UInt32ToString( strandCount ) + " strands, 3 each expected";
        return false;
    }
    const size_t bound = (size_t) strandCount * bindInfluences;
    if ( ( !bindJoints.empty() || !bindWeights.empty() ) && ( bindJoints.size() != bound || bindWeights.size() != bound ) )
    {
        problem = "bindJoints/bindWeights: " + CORE::UInt32ToString( (UInt32) bindJoints.size() ) + "/" + CORE::UInt32ToString( (UInt32) bindWeights.size() ) + " entries, " + CORE::UInt32ToString( (UInt32) bound ) + " expected (" + CORE::UInt32ToString( bindInfluences ) + " per strand)";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetGroomGroup::Serialize( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    const CAssetGroomGroup d;
    typedef CAssetValueCodec C;
    node.SetAttribute( "name", name );
    node.SetAttribute( "material", material );
    C::WriteFloat( node, "width", width, d.width );
    C::WriteBool( node, "widthOverride", widthOverride, d.widthOverride );
    C::WriteFloat( node, "rootScale", rootScale, d.rootScale );
    C::WriteFloat( node, "tipScale", tipScale, d.tipScale );
    C::WriteFloat( node, "shadowDensity", shadowDensity, d.shadowDensity );
    C::WriteUInt32( node, "bindInfluences", bindInfluences, d.bindInfluences );
    node.SetAttribute( "strandCount", GetStrandCount() );
    node.SetAttribute( "pointCount", GetPointCount() );
    const CORE::CDataNode* nodes[ 3 ] = { &physics, &interpolation, &extras };
    for ( UInt32 i=0; i<3; ++i )
    {
        if ( C::IsEmptyNode( *nodes[ i ] ) )
            continue;
        CORE::CDataNode* copy = node.AddChild( *nodes[ i ] );
        if ( GUCEF_NULL == copy )
            return false;
        copy->SetName( nodes[ i ]->GetName() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetGroomGroup::Deserialize( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CAssetGroomGroup d;
    typedef CAssetValueCodec C;
    name = C::ReadString( node, "name", d.name );
    material = C::ReadInt32( node, "material", d.material );
    width = C::ReadFloat( node, "width", d.width );
    widthOverride = C::ReadBool( node, "widthOverride", d.widthOverride );
    rootScale = C::ReadFloat( node, "rootScale", d.rootScale );
    tipScale = C::ReadFloat( node, "tipScale", d.tipScale );
    shadowDensity = C::ReadFloat( node, "shadowDensity", d.shadowDensity );
    bindInfluences = C::ReadUInt32( node, "bindInfluences", d.bindInfluences );
    CORE::CDataNode* targets[ 3 ] = { &physics, &interpolation, &extras };
    const char* names[ 3 ] = { "physics", "interpolation", "extras" };
    for ( UInt32 i=0; i<3; ++i )
    {
        *targets[ i ] = CORE::CDataNode( names[ i ], GUCEF_DATATYPE_OBJECT );
        const CORE::CDataNode* child = node.FindChild( names[ i ] );
        if ( GUCEF_NULL != child )
        {
            *targets[ i ] = *child;
            targets[ i ]->SetName( names[ i ] );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetGroomGroup::ConvertSpace( const Float32 p[ 9 ], Float32 scale )
{GUCEF_TRACE;

    for ( size_t i=0; i+2<points.size(); i+=3 )
    {
        const Float32 x = points[ i ], y = points[ i + 1 ], z = points[ i + 2 ];
        for ( UInt32 r=0; r<3; ++r )
            points[ i + r ] = scale * ( p[ r ] * x + p[ 3 + r ] * y + p[ 6 + r ] * z );
    }
    for ( size_t i=0; i<widths.size(); ++i )
        widths[ i ] *= scale;
    width *= scale;
}

/*-------------------------------------------------------------------------*/

void
CAssetGroomGroup::RemapJoints( const GUCEF::vector< Int32 >& jointMap )
{GUCEF_TRACE;

    const UInt32 influences = bindInfluences;
    if ( 0 == influences || bindJoints.size() != bindWeights.size() )
        return;
    const size_t strandCount = bindJoints.size() / influences;
    for ( size_t v=0; v<strandCount; ++v )
    {
        bool lost = false;
        Float32 sum = 0.0f;
        for ( UInt32 k=0; k<influences; ++k )
        {
            const size_t at = v * influences + k;
            const Int32 joint = bindJoints[ at ] < jointMap.size() ? jointMap[ bindJoints[ at ] ] : -1;
            if ( joint < 0 )
            {
                if ( bindWeights[ at ] > 0.0f )
                    lost = true;
                bindJoints[ at ] = 0;
                bindWeights[ at ] = 0.0f;
            }
            else
            {
                bindJoints[ at ] = (UInt32) joint;
            }
            sum += bindWeights[ at ];
        }
        if ( lost && sum > 0.0f )
            for ( UInt32 k=0; k<influences; ++k )
                bindWeights[ v * influences + k ] /= sum;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

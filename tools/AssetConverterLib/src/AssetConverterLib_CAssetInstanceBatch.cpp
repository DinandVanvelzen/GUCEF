/*
 *  AssetConverterLib: library with the asset conversion pipeline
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

#include "AssetConverterLib_CAssetInstanceBatch.h"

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

CAssetInstanceBatch::CAssetInstanceBatch( void )
    : name()
    , node( 0 )
    , source()
    , prefab()
    , mesh( -1 )
    , foliageType( -1 )
    , overrideMaterials()
    , cullStart( 0.0f )
    , cullEnd( 0.0f )
    , windDisableDistance( 0.0f )
    , castShadows( true )
    , transforms()
    , extras( "extras", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

UInt32
CAssetInstanceBatch::GetInstanceCount( void ) const
{GUCEF_TRACE;

    return (UInt32) ( transforms.size() / FloatsPerInstance );
}

/*-------------------------------------------------------------------------*/

void
CAssetInstanceBatch::AddInstance( const Float32 translation[ 3 ], const Float32 rotation[ 4 ], const Float32 scale[ 3 ] )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<3; ++i )
        transforms.push_back( translation[ i ] );
    for ( UInt32 i=0; i<4; ++i )
        transforms.push_back( rotation[ i ] );
    for ( UInt32 i=0; i<3; ++i )
        transforms.push_back( scale[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CAssetInstanceBatch::GetInstance( UInt32 index, Float32 translation[ 3 ], Float32 rotation[ 4 ], Float32 scale[ 3 ] ) const
{GUCEF_TRACE;

    if ( index >= GetInstanceCount() )
        return;
    const Float32* values = &transforms[ (size_t) index * FloatsPerInstance ];
    for ( UInt32 i=0; i<3; ++i )
        translation[ i ] = values[ i ];
    for ( UInt32 i=0; i<4; ++i )
        rotation[ i ] = values[ 3 + i ];
    for ( UInt32 i=0; i<3; ++i )
        scale[ i ] = values[ 7 + i ];
}

/*-------------------------------------------------------------------------*/

bool
CAssetInstanceBatch::GetPositionBounds( Float32 min[ 3 ], Float32 max[ 3 ] ) const
{GUCEF_TRACE;

    const UInt32 count = GetInstanceCount();
    if ( 0 == count )
        return false;
    for ( UInt32 i=0; i<3; ++i )
        min[ i ] = max[ i ] = transforms[ i ];
    for ( UInt32 n=1; n<count; ++n )
    {
        const Float32* values = &transforms[ (size_t) n * FloatsPerInstance ];
        for ( UInt32 i=0; i<3; ++i )
        {
            if ( values[ i ] < min[ i ] )
                min[ i ] = values[ i ];
            if ( values[ i ] > max[ i ] )
                max[ i ] = values[ i ];
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetInstanceBatch::ConvertSpace( const Float32 p[ 9 ], Float32 scale, Float32 determinant )
{GUCEF_TRACE;

    const UInt32 count = GetInstanceCount();
    for ( UInt32 n=0; n<count; ++n )
    {
        Float32* values = &transforms[ (size_t) n * FloatsPerInstance ];

        // positions: scale * P v; the vector part of a rotation: det(P) * P v, w stays
        Float32 position[ 3 ], axis[ 3 ], factors[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
        {
            position[ r ] = scale * ( p[ r ] * values[ 0 ] + p[ 3 + r ] * values[ 1 ] + p[ 6 + r ] * values[ 2 ] );
            axis[ r ] = determinant * ( p[ r ] * values[ 3 ] + p[ 3 + r ] * values[ 4 ] + p[ 6 + r ] * values[ 5 ] );
            factors[ r ] = ( p[ r ] != 0.0f ? values[ 7 ] : 0.0f ) + ( p[ 3 + r ] != 0.0f ? values[ 8 ] : 0.0f ) + ( p[ 6 + r ] != 0.0f ? values[ 9 ] : 0.0f );
        }
        for ( UInt32 r=0; r<3; ++r )
        {
            values[ r ] = position[ r ];
            values[ 3 + r ] = axis[ r ];
            values[ 7 + r ] = factors[ r ];
        }
    }
    cullStart *= scale;
    cullEnd *= scale;
    windDisableDistance *= scale;
}

/*-------------------------------------------------------------------------*/

bool
CAssetInstanceBatch::SerializeMetadata( CORE::CDataNode& metadata ) const
{GUCEF_TRACE;

    metadata.SetAttribute( "name", name );
    metadata.SetAttribute( "node", node );
    metadata.SetAttribute( "source", source );
    if ( !prefab.IsNULLOrEmpty() )
        metadata.SetAttribute( "prefab", prefab );
    metadata.SetAttribute( "mesh", mesh );
    metadata.SetAttribute( "foliageType", foliageType );
    if ( !overrideMaterials.empty() )
        metadata.SetValuesOfChildByName( "overrideMaterials", overrideMaterials );
    metadata.SetAttribute( "cullStart", cullStart );
    metadata.SetAttribute( "cullEnd", cullEnd );
    metadata.SetAttribute( "windDisableDistance", windDisableDistance );
    metadata.SetAttribute( "castShadows", castShadows );
    metadata.SetAttribute( "count", GetInstanceCount() );
    CORE::CDataNode* extrasNode = metadata.AddChild( extras );
    if ( GUCEF_NULL == extrasNode )
        return false;
    extrasNode->SetName( "extras" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetInstanceBatch::DeserializeMetadata( const CORE::CDataNode& metadata )
{GUCEF_TRACE;

    name = metadata.GetAttributeValueOrChildValueByName( "name" ).AsString();
    node = metadata.GetAttributeValueOrChildValueByName( "node" ).AsUInt32( node );
    source = metadata.GetAttributeValueOrChildValueByName( "source" ).AsString();
    prefab = metadata.GetAttributeValueOrChildValueByName( "prefab" ).AsString();
    mesh = metadata.GetAttributeValueOrChildValueByName( "mesh" ).AsInt32( mesh );
    foliageType = metadata.GetAttributeValueOrChildValueByName( "foliageType" ).AsInt32( foliageType );
    metadata.GetValuesOfChildByName( "overrideMaterials", overrideMaterials );
    cullStart = metadata.GetAttributeValueOrChildValueByName( "cullStart" ).AsFloat32( cullStart );
    cullEnd = metadata.GetAttributeValueOrChildValueByName( "cullEnd" ).AsFloat32( cullEnd );
    windDisableDistance = metadata.GetAttributeValueOrChildValueByName( "windDisableDistance" ).AsFloat32( windDisableDistance );
    castShadows = metadata.GetAttributeValueOrChildValueByName( "castShadows" ).AsBool( castShadows );
    const CORE::CDataNode* extrasNode = metadata.FindChild( "extras" );
    if ( GUCEF_NULL != extrasNode )
    {
        extras = *extrasNode;
        extras.SetName( "extras" );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

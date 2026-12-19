/*
 *  the reader of the LightingDataAsset and the LightProbes of a Unity scene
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginUNITY_CUnityLightingDataReader.h"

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
GetNamedFloat( const CORE::CDataNode& mapping, const CORE::CString& key, Float32& value )
{
    if ( !CUnityYamlReader::HasScalar( mapping, key ) )
        return false;
    value = CUnityYamlReader::GetFloat( mapping, key, 0.0f );
    return true;
}

/** The identifier of a scene object: {targetObject, targetPrefab} */
void
ReadObjectIdentifier( const CORE::CDataNode* item, Int64& targetObject, Int64& targetPrefab )
{
    targetObject = 0;
    targetPrefab = 0;
    if ( GUCEF_NULL == item )
        return;
    targetObject = CUnityYamlReader::GetInt64( *item, "targetObject", 0 );
    targetPrefab = CUnityYamlReader::GetInt64( *item, "targetPrefab", 0 );
}

void
ReadVector3Items( const CORE::CDataNode* sequence, GUCEF::vector< Float32 >& values )
{
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( sequence, items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        Float32 v[ 3 ] = { 0.0f, 0.0f, 0.0f };
        CUnityYamlReader::GetComponents( items[ i ], "xyz", v );
        values.push_back( v[ 0 ] ); values.push_back( v[ 1 ] ); values.push_back( v[ 2 ] );
    }
}

}


/*-------------------------------------------------------------------------*/

bool
CUnityLightingDataReader::GetFixedArray( const CORE::CDataNode& mapping, const CORE::CString& name, UInt32 count, Float32* values )
{GUCEF_TRACE;

    // text files: name[i], name[ i] (single digits padded) and name[ i ]
    UInt32 found = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString index = CORE::UInt32ToString( i );
        const CORE::CString keys[ 3 ] = { name + "[" + index + "]", name + "[ " + index + "]", name + "[ " + index + " ]" };
        for ( UInt32 k=0; k<3; ++k )
        {
            if ( GetNamedFloat( mapping, keys[ k ], values[ i ] ) )
            {
                ++found;
                break;
            }
        }
    }
    if ( found == count )
        return true;

    // a sequence of numbers
    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( mapping.FindChild( name ), items );
    if ( items.size() < count )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        Float64 number = 0.0;
        if ( !CUnityYamlReader::ParseFloat( CUnityYamlReader::GetItemText( *items[ i ] ), number ) )
            return false;
        values[ i ] = (Float32) number;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityLightingDataReader::ReadProbes( const CORE::CDataNode& body, CUnityLightProbes& probes, CORE::CString& problem )
{GUCEF_TRACE;

    probes = CUnityLightProbes();
    const CORE::CDataNode* data = body.FindChild( "m_Data" );
    if ( GUCEF_NULL != data )
    {
        ReadVector3Items( data->FindChild( "m_Positions" ), probes.positions );
        const CORE::CDataNode* tetrahedralization = data->FindChild( "m_Tetrahedralization" );
        if ( GUCEF_NULL != tetrahedralization )
        {
            CUnityYamlReader::TNodeList cells;
            CUnityYamlReader::GetItems( tetrahedralization->FindChild( "m_Tetrahedra" ), cells );
            for ( size_t c=0; c<cells.size(); ++c )
            {
                Float32 indices[ 4 ], neighbors[ 4 ], matrix[ 12 ];
                const CORE::CDataNode* matrixNode = cells[ c ]->FindChild( "matrix" );
                if ( !GetFixedArray( *cells[ c ], "indices", 4, indices ) || !GetFixedArray( *cells[ c ], "neighbors", 4, neighbors ) || GUCEF_NULL == matrixNode )
                {
                    problem = "the tetrahedron " + CORE::UInt32ToString( (UInt32) c ) + " of the light probes lacks its indices, neighbors or matrix";
                    return false;
                }
                for ( UInt32 row=0; row<3; ++row )
                {
                    for ( UInt32 column=0; column<4; ++column )
                    {
                        const CORE::CString key = CORE::CString( "e" ) + CORE::UInt32ToString( row ) + CORE::UInt32ToString( column );
                        matrix[ row * 4 + column ] = CUnityYamlReader::GetFloat( *matrixNode, key, 0.0f );
                    }
                }
                for ( UInt32 i=0; i<4; ++i )
                    probes.tetrahedra.push_back( (Int32) indices[ i ] );
                for ( UInt32 i=0; i<4; ++i )
                    probes.tetrahedra.push_back( (Int32) neighbors[ i ] );
                for ( UInt32 i=0; i<12; ++i )
                    probes.tetraMatrices.push_back( matrix[ i ] );
            }
            ReadVector3Items( tetrahedralization->FindChild( "m_HullRays" ), probes.hullRays );
        }
    }

    CUnityYamlReader::TNodeList coefficients;
    CUnityYamlReader::GetItems( body.FindChild( "m_BakedCoefficients" ), coefficients );
    for ( size_t p=0; p<coefficients.size(); ++p )
    {
        Float32 sh[ 27 ];
        if ( !GetFixedArray( *coefficients[ p ], "sh", 27, sh ) )
        {
            problem = "the coefficients of probe " + CORE::UInt32ToString( (UInt32) p ) + " are not 27 numbers";
            return false;
        }
        for ( UInt32 i=0; i<27; ++i )
            probes.coefficients.push_back( sh[ i ] );
    }
    if ( probes.coefficients.size() != ( probes.positions.size() / 3 ) * 27 )
    {
        problem = "the light probes have " + CORE::UInt32ToString( (UInt32) ( probes.positions.size() / 3 ) ) + " positions and " + CORE::UInt32ToString( (UInt32) coefficients.size() ) + " sets of coefficients";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnityLightingDataReader::Read( const CUnityYamlFile& file, CUnityLightingData& lighting, CUnityLightProbes& probes, CORE::CString& problem )
{GUCEF_TRACE;

    lighting = CUnityLightingData();
    probes = CUnityLightProbes();
    const CUnityYamlDocument* document = file.FindFirstOfClass( LightingDataClassId );
    if ( GUCEF_NULL == document )
    {
        problem = "the file has no LightingDataAsset";
        return false;
    }
    const CORE::CDataNode& body = document->body;

    CUnityYamlReader::TNodeList items;
    CUnityYamlReader::GetItems( body.FindChild( "m_Lightmaps" ), items );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CUnityLightingData::SLightmap lightmap;
        lightmap.lightmap = CUnityReference::Get( *items[ i ], "m_Lightmap" );
        lightmap.dirLightmap = CUnityReference::Get( *items[ i ], "m_DirLightmap" );
        lightmap.shadowMask = CUnityReference::Get( *items[ i ], "m_ShadowMask" );
        lighting.lightmaps.push_back( lightmap );
    }
    lighting.lightmapsMode = CUnityYamlReader::GetInt32( body, "m_LightmapsMode", 0 );

    const CORE::CDataNode* ambient = body.FindChild( "m_BakedAmbientProbeInLinear" );
    if ( GUCEF_NULL != ambient )
        lighting.hasAmbientProbe = GetFixedArray( *ambient, "sh", 27, lighting.bakedAmbientProbe );

    // the renderers: the data and the identifiers are parallel arrays
    CUnityYamlReader::TNodeList rendererData, rendererIds;
    CUnityYamlReader::GetItems( body.FindChild( "m_LightmappedRendererData" ), rendererData );
    CUnityYamlReader::GetItems( body.FindChild( "m_LightmappedRendererDataIDs" ), rendererIds );
    if ( rendererData.size() != rendererIds.size() )
    {
        problem = "the lightmapped renderer data (" + CORE::UInt32ToString( (UInt32) rendererData.size() ) + ") and its identifiers (" + CORE::UInt32ToString( (UInt32) rendererIds.size() ) + ") differ in number";
        return false;
    }
    for ( size_t r=0; r<rendererData.size(); ++r )
    {
        CUnityLightingData::SRenderer renderer;
        ReadObjectIdentifier( rendererIds[ r ], renderer.targetObject, renderer.targetPrefab );
        renderer.lightmapIndex = CUnityYamlReader::GetInt32( *rendererData[ r ], "lightmapIndex", renderer.lightmapIndex );
        renderer.lightmapIndexDynamic = CUnityYamlReader::GetInt32( *rendererData[ r ], "lightmapIndexDynamic", renderer.lightmapIndexDynamic );
        CUnityYamlReader::GetComponents( *rendererData[ r ], "lightmapST", "xyzw", renderer.lightmapST );
        CUnityYamlReader::GetComponents( *rendererData[ r ], "lightmapSTDynamic", "xyzw", renderer.lightmapSTDynamic );
        lighting.renderers.push_back( renderer );
    }

    // the lights and what the bake made of them
    CUnityYamlReader::TNodeList lights, outputs;
    CUnityYamlReader::GetItems( body.FindChild( "m_Lights" ), lights );
    CUnityYamlReader::GetItems( body.FindChild( "m_LightBakingOutputs" ), outputs );
    for ( size_t l=0; l<lights.size() && l<outputs.size(); ++l )
    {
        CUnityLightingData::SLight light;
        ReadObjectIdentifier( lights[ l ], light.targetObject, light.targetPrefab );
        light.probeOcclusionLightIndex = CUnityYamlReader::GetInt32( *outputs[ l ], "probeOcclusionLightIndex", -1 );
        light.occlusionMaskChannel = CUnityYamlReader::GetInt32( *outputs[ l ], "occlusionMaskChannel", -1 );
        const CORE::CDataNode* mode = outputs[ l ]->FindChild( "lightmapBakeMode" );
        if ( GUCEF_NULL != mode )
        {
            light.lightmapBakeType = CUnityYamlReader::GetInt32( *mode, "lightmapBakeType", 4 );
            light.mixedLightingMode = CUnityYamlReader::GetInt32( *mode, "mixedLightingMode", 0 );
        }
        light.isBaked = CUnityYamlReader::GetBool( *outputs[ l ], "isBaked", false );
        lighting.lights.push_back( light );
    }

    // the baked reflection probes
    CUnityYamlReader::TNodeList cubemaps, probeIds;
    CUnityYamlReader::GetItems( body.FindChild( "m_BakedReflectionProbeCubemaps" ), cubemaps );
    CUnityYamlReader::GetItems( body.FindChild( "m_BakedReflectionProbes" ), probeIds );
    for ( size_t c=0; c<cubemaps.size(); ++c )
    {
        CUnityReference reference;
        reference.Read( cubemaps[ c ] );
        lighting.bakedReflectionProbeCubemaps.push_back( reference );
        Int64 object = 0, prefab = 0;
        ReadObjectIdentifier( c < probeIds.size() ? probeIds[ c ] : GUCEF_NULL, object, prefab );
        lighting.bakedReflectionProbeObjects.push_back( object );
        lighting.bakedReflectionProbePrefabs.push_back( prefab );
    }

    // the realtime GI data is reported, not converted
    const char* const enlighten[] = { "m_EnlightenSceneMapping", "m_EnlightenData", "m_EnlightenSceneMappingRenderersData" };
    for ( UInt32 e=0; e<sizeof( enlighten ) / sizeof( enlighten[ 0 ] ); ++e )
    {
        const CORE::CDataNode* member = body.FindChild( enlighten[ e ] );
        if ( GUCEF_NULL != member && ( member->HasChildren() || member->GetAttCount() > 0 ) )
            lighting.notes.SetAttribute( enlighten[ e ], true );
    }

    lighting.lightProbes = CUnityReference::Get( body, "m_LightProbes" );
    const CUnityYamlDocument* probeDocument = lighting.lightProbes.IsNull() ? GUCEF_NULL : file.FindDocument( lighting.lightProbes.fileId );
    if ( GUCEF_NULL == probeDocument )
        probeDocument = file.FindFirstOfClass( LightProbesClassId );
    if ( GUCEF_NULL != probeDocument )
        return ReadProbes( probeDocument->body, probes, problem );
    return true;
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

/*
 *  assetcookerOGRE_TestApp: Tests of the cook of instance batches into plain DotScene nodes, chunk files and the expansion manifest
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

#include <string.h>

#include "OgreRoot.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreStaticGeometry.h"
#include "OgreCodec.h"
#include "OgreResourceGroupManager.h"

#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CCanonicalJson.h"
#include "AssetConverterLib_CDataFileCodec.h"
#include "assetcookerOGRE_CInstanceExpansionCook.h"
#include "pluginglueOGRE_CInstanceExpansionLoader.h"

#include "TestCookerSupport.h"
#include "TestCookExpansion.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETCOOKER::OGRE;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const CORE::CString LevelFolder = "pack/Fx/Level/";
const Ogre::String ExpansionGroup = "ExpansionCookGroup";

/** The number of times 'needle' occurs in 'text' (a byte scan: the texts of the big cases are megabytes) */
UInt32
CountOf( const CORE::CString& text, const CORE::CString& needle )
{
    UInt32 count = 0;
    const char* found = strstr( text.C_String(), needle.C_String() );
    while ( GUCEF_NULL != found )
    {
        ++count;
        found = strstr( found + needle.ByteSize() - 1, needle.C_String() );
    }
    return count;
}

/*-------------------------------------------------------------------------*/

void
AddFourSidedQuad( CAssetSubMesh& subMesh, Float32 size, UInt32 material )
{
    const Float32 corners[ 4 ][ 2 ] = { { -1.0f, -1.0f }, { 1.0f, -1.0f }, { 1.0f, 1.0f }, { -1.0f, 1.0f } };
    for ( UInt32 v=0; v<4; ++v )
    {
        subMesh.positions.push_back( corners[ v ][ 0 ] * size ); subMesh.positions.push_back( corners[ v ][ 1 ] * size ); subMesh.positions.push_back( 0.0f );
        subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 0.0f ); subMesh.normals.push_back( 1.0f );
        subMesh.uvSets[ 0 ].push_back( corners[ v ][ 0 ] * 0.5f + 0.5f );
        subMesh.uvSets[ 0 ].push_back( 0.5f - corners[ v ][ 1 ] * 0.5f );
    }
    const UInt32 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    subMesh.indices.assign( indices, indices + 6 );
    subMesh.materialIndex = (Int32) material;
}

/*-------------------------------------------------------------------------*/

/**
 *  A level: the node "Level" with the child "Batch" that holds one batch of 'count' instances along X ('xs' gives the first ones,
 *  the others follow inside the first cell). The batch shows a mesh asset ('ofThisScene' false) or the mesh "TwoParts" of the scene
 *  (two sub meshes of two materials).
 */
void
BuildBatchScene( CAssetScene& scene, bool ofThisScene, const Float32* xs, UInt32 count )
{
    const UInt32 root = scene.AddNode( "Level" );
    const UInt32 holder = scene.AddNode( "Batch", (Int32) root );

    CAssetMaterial first;
    first.name = "M_A";
    scene.materials.push_back( first );
    CAssetMaterial second;
    second.name = "M_B";
    scene.materials.push_back( second );

    CAssetInstanceBatch batch;
    batch.name = "Trees";
    batch.node = holder;
    batch.castShadows = false;
    batch.cullStart = 5.0f;
    batch.cullEnd = 120.0f;
    if ( ofThisScene )
    {
        CAssetMesh mesh;
        mesh.name = "TwoParts";
        CAssetSubMesh part;
        AddFourSidedQuad( part, 1.0f, 0 );
        mesh.subMeshes.push_back( part );
        CAssetSubMesh other;
        AddFourSidedQuad( other, 0.5f, 1 );
        mesh.subMeshes.push_back( other );
        scene.meshes.push_back( mesh );
        batch.mesh = 0;
    }
    else
    {
        batch.source = "Content/F/SM_T.uasset";
    }
    const Float32 identity[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    const Float32 one[ 3 ] = { 1.0f, 1.0f, 1.0f };
    for ( UInt32 i=0; i<count; ++i )
    {
        // the first instances at the given positions, the rest in the first cell
        const Float32 position[ 3 ] = { i < 5 && NULL != xs ? xs[ i ] : (Float32) ( i % 200 ) * 0.3f, 0.0f, i < 5 && NULL != xs ? 0.0f : (Float32) ( i / 200 ) * 0.3f };
        batch.AddInstance( position, identity, one );
    }
    scene.instanceBatches.push_back( batch );
}

/*-------------------------------------------------------------------------*/

const Float32 FiveXs[ 5 ] = { 0.0f, 10.0f, 70.0f, 130.0f, 135.0f };

/** Cooks the level of BuildBatchScene() with the cook settings given by 'output', 'method' and 'chunk' (0: default) into the folder 'caseFolder' */
bool
CookBatchScene( const CORE::CString& caseFolder, bool ofThisScene, const Float32* xs, UInt32 count, const CORE::CString& output, const CORE::CString& method,
                UInt32 chunk, CConversionReport& report, const CORE::CString& codec = CORE::CString::Empty )
{
    MakeWorkFolder( caseFolder );
    CAssetScene scene;
    BuildBatchScene( scene, ofThisScene, xs, count );
    CCookSettings settings;
    settings.settings.SetAttribute( "instanceBatchOutput", output );
    if ( !method.IsNULLOrEmpty() )
        settings.settings.SetAttribute( "instanceExpansion", method );
    if ( chunk > 0 )
        settings.settings.SetAttribute( "instanceExpansionChunkInstances", chunk );
    if ( !codec.IsNULLOrEmpty() )
        settings.settings.SetAttribute( "dataCodec", codec );
    CCookSettings::SAsset asset;
    if ( !MakeIntermediate( scene, caseFolder, "Fx/Level.tscn", asset ) )
        return false;
    settings.assets.push_back( asset );
    return CookIntermediate( caseFolder, settings, report );
}

/*-------------------------------------------------------------------------*/

bool
LoadManifest( const CORE::CString& caseFolder, CORE::CDataNode& manifest, const CORE::CString& extension = "json" )
{
    return CDataFileCodec::Load( GetProfileDir( caseFolder ) + "/" + LevelFolder + "Level.gupexp." + extension, manifest );
}

/*-------------------------------------------------------------------------*/

UInt32
ChildCount( const CORE::CDataNode& node, const char* name )
{
    const CORE::CDataNode* list = node.FindChild( name );
    return GUCEF_NULL == list ? 0 : (UInt32) list->GetNrOfDirectChildNodes();
}

/*-------------------------------------------------------------------------*/

const CORE::CDataNode*
ChildAt( const CORE::CDataNode& node, const char* name, UInt32 index )
{
    const CORE::CDataNode* list = node.FindChild( name );
    if ( GUCEF_NULL == list )
        return GUCEF_NULL;
    const CORE::CDataNode* entry = list->GetFirstChild();
    for ( UInt32 i=0; i<index && GUCEF_NULL != entry; ++i )
        entry = entry->GetNext();
    return entry;
}

/*-------------------------------------------------------------------------*/

bool
CaptureFile( void* context, const CORE::CString& name, const CORE::CDynamicBuffer& bytes, const CORE::CString::StringVector& references )
{
    (void) bytes;
    (void) references;
    static_cast< CORE::CString::StringVector* >( context )->push_back( name );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformCookExpansionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetcookerOGRE.Expansion" );

    GUCEF_TESTFW_TESTCASE( "Expansion: the cook has the default settings (the batch file only) and reads its settings from the cook settings, keeping the default of a value that is not valid" )
    try
    {
        CAssetScene scene;
        CConversionReport report;
        ASSETCOOKER::OGRECOMMON::COutputNames names( "res", CORE::CString::Empty, "Content/Test.uasset", GUCEF_NULL );
        CInstanceExpansionCook cook( scene, names, "res", report );
        const CInstanceExpansionCook::SSettings& settings = cook.GetSettings();
        ASSERT_TRUE( CInstanceExpansionCook::OUTPUT_BATCHES == settings.output );
        ASSERT_TRUE( CInstanceExpansionCook::METHOD_ENTITIES == settings.method );
        ASSERT_TRUE( 64.0f == settings.cellSize );
        ASSERT_TRUE( 16384 == settings.chunkInstances && 512 == settings.managerBatchSize );
        ASSERT_TRUE( settings.technique == "HWInstancingBasic" );
        ASSERT_TRUE( cook.IsBatchFileWanted() );
        ASSERT_FALSE( cook.IsExpansionWanted() );
        ASSERT_TRUE( cook.GetFiles().empty() && cook.GetManifestFile().IsNULLOrEmpty() );

        CORE::CDataNode values;
        values.SetAttribute( "instanceBatchOutput", CORE::CString( "both" ) );
        values.SetAttribute( "instanceExpansion", CORE::CString( "instanceManager" ) );
        values.SetAttribute( "instanceExpansionCellSize", 32.0f );
        values.SetAttribute( "instanceExpansionChunkInstances", (UInt32) 100 );
        values.SetAttribute( "instanceManagerTechnique", CORE::CString( "texturevtf" ) );
        values.SetAttribute( "instanceManagerBatchSize", (UInt32) 64 );
        cook.SetSettings( values );
        ASSERT_TRUE( CInstanceExpansionCook::OUTPUT_BOTH == settings.output && CInstanceExpansionCook::METHOD_INSTANCEMANAGER == settings.method );
        ASSERT_TRUE( 32.0f == settings.cellSize && 100 == settings.chunkInstances && 64 == settings.managerBatchSize && settings.technique == "TextureVTF" );
        ASSERT_TRUE( cook.IsBatchFileWanted() && cook.IsExpansionWanted() );
        ASSERT_FALSE( report.HasFailures() );

        CORE::CDataNode expanded;
        expanded.SetAttribute( "instanceBatchOutput", CORE::CString( "expanded" ) );
        expanded.SetAttribute( "instanceExpansion", CORE::CString( "nonsense" ) );
        expanded.SetAttribute( "instanceExpansionCellSize", 0.0f );
        expanded.SetAttribute( "instanceExpansionChunkInstances", (UInt32) 0 );
        expanded.SetAttribute( "instanceManagerTechnique", CORE::CString( "Nonsense" ) );
        cook.SetSettings( expanded );
        ASSERT_TRUE( CInstanceExpansionCook::OUTPUT_EXPANDED == settings.output );
        ASSERT_FALSE( cook.IsBatchFileWanted() );
        ASSERT_TRUE( cook.IsExpansionWanted() );
        ASSERT_TRUE( CInstanceExpansionCook::METHOD_INSTANCEMANAGER == settings.method && 32.0f == settings.cellSize && 100 == settings.chunkInstances && settings.technique == "TextureVTF" );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "instanceExpansion is \"nonsense\"" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "instanceExpansionCellSize is not above 0" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "instanceExpansionChunkInstances is not above 0" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "instanceManagerTechnique is \"Nonsense\"" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Expansion: expanded entities of 5 instances (0, 10, 70, 130, 135 m) are 3 inline cells of 2, 1 and 2 instance nodes with the mesh of the asset, and no .gupinst" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookBatchScene( "expinline", false, FiveXs, 5, "expanded", CORE::CString::Empty, 0, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString folder = GetProfileDir( "expinline" ) + "/" + LevelFolder;
        ASSERT_FALSE( VfsFileExists( folder + "Level.gupinst" ) );
        ASSERT_TRUE( VfsFileExists( folder + "Level.gupexp.json" ) && ReportHasFile( report, folder + "Level.gupexp.json" ) );
        ASSERT_FALSE( VfsFileExists( folder + "Level.inst0_0.scene" ) );

        const CORE::CString text = ReadVfsText( folder + "Level.scene" );
        ASSERT_TRUE( 3 == CountOf( text, "<node name=\"Level/0/cell_" ) );
        ASSERT_TRUE( text.HasSubstr( "<node name=\"Level/0/cell_0_0\">" ) >= 0 && text.HasSubstr( "<node name=\"Level/0/cell_1_0\">" ) >= 0 && text.HasSubstr( "<node name=\"Level/0/cell_2_0\">" ) >= 0 );
        ASSERT_TRUE( 5 == CountOf( text, "<node name=\"Level/0/" ) - 3 );
        ASSERT_TRUE( 5 == CountOf( text, "<entity name=\"Level/0/" ) );
        ASSERT_TRUE( text.HasSubstr( "<entity name=\"Level/0/4\" meshFile=\"pack/Content/F/SM_T/SM_T.mesh\" castShadows=\"false\">" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"renderingDistance\" data=\"" + CCanonicalJson::FormatFloat32( 120.0f ) + "\"" ) >= 0 && text.HasSubstr( "name=\"renderingStart\" data=\"" + CCanonicalJson::FormatFloat32( 5.0f ) + "\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "<position x=\"135\" y=\"0\" z=\"0\" />" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"instanceExpansion\" data=\"pack/Fx/Level/Level.gupexp.json\"" ) >= 0 );
        ASSERT_FALSE( text.HasSubstr( "instanceBatchFile" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"instanceCount\" data=\"5\"" ) >= 0 );

        // the cells hold 2, 1 and 2 instances, in that order
        const Int32 first = text.HasSubstr( "Level/0/cell_0_0" );
        const Int32 second = text.HasSubstr( "Level/0/cell_1_0" );
        const Int32 third = text.HasSubstr( "Level/0/cell_2_0" );
        ASSERT_TRUE( first < second && second < third );
        ASSERT_TRUE( 2 == CountOf( text.SubstrFromRange( (UInt32) first, (UInt32) second ), "<entity name=" ) );
        ASSERT_TRUE( 1 == CountOf( text.SubstrFromRange( (UInt32) second, (UInt32) third ), "<entity name=" ) );
        ASSERT_TRUE( 2 == CountOf( text.SubstrFromRange( (UInt32) third, text.Length() ), "<entity name=" ) );

        CORE::CDataNode manifest;
        ASSERT_TRUE( LoadManifest( "expinline", manifest ) );
        ASSERT_TRUE( "gupexp" == manifest.GetAttributeValueOrChildValueByName( "format" ).AsString() && 1 == manifest.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) );
        ASSERT_TRUE( "expanded" == manifest.GetAttributeValueOrChildValueByName( "output" ).AsString() && "entities" == manifest.GetAttributeValueOrChildValueByName( "method" ).AsString() );
        ASSERT_TRUE( 0 == ChildCount( manifest, "chunks" ) && 0 == ChildCount( manifest, "staticGeometry" ) && 0 == ChildCount( manifest, "instanceManagers" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "5 instances expanded as entities inline in the scene" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Expansion: both with a chunk size of 2 writes the .gupinst and 3 chunk files of cells of 2, 1 and 2 instances that the manifest lists with the node of the batch" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookBatchScene( "expchunks", false, FiveXs, 5, "both", CORE::CString::Empty, 2, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString folder = GetProfileDir( "expchunks" ) + "/" + LevelFolder;
        ASSERT_TRUE( VfsFileExists( folder + "Level.gupinst" ) );
        const UInt32 expected[ 3 ] = { 2, 1, 2 };
        CORE::CDataNode manifest;
        ASSERT_TRUE( LoadManifest( "expchunks", manifest ) );
        ASSERT_TRUE( "both" == manifest.GetAttributeValueOrChildValueByName( "output" ).AsString() );
        ASSERT_TRUE( 3 == ChildCount( manifest, "chunks" ) );
        for ( UInt32 c=0; c<3; ++c )
        {
            const CORE::CString file = folder + "Level.inst0_" + CORE::UInt32ToString( c ) + ".scene";
            ASSERT_TRUE( VfsFileExists( file ) && ReportHasFile( report, file ) );
            const CORE::CDataNode* chunk = ChildAt( manifest, "chunks", c );
            ASSERT_TRUE( GUCEF_NULL != chunk );
            if ( GUCEF_NULL == chunk )
                continue;
            ASSERT_TRUE( ( "pack/Fx/Level/Level.inst0_" + CORE::UInt32ToString( c ) + ".scene" ) == chunk->GetAttributeValueOrChildValueByName( "file" ).AsString() );
            ASSERT_TRUE( "Batch" == chunk->GetAttributeValueOrChildValueByName( "parentNode" ).AsString() );
            ASSERT_TRUE( expected[ c ] == chunk->GetAttributeValueOrChildValueByName( "instances" ).AsUInt32( 0 ) );
            const CORE::CString text = ReadVfsText( file );
            ASSERT_TRUE( text.HasSubstr( "<scene formatVersion=\"1.1\">" ) >= 0 && 1 == CountOf( text, "<node name=\"Level/0/cell_" ) );
            ASSERT_TRUE( expected[ c ] == CountOf( text, "<entity name=\"Level/0/" ) );
        }
        ASSERT_FALSE( VfsFileExists( folder + "Level.inst0_3.scene" ) );

        // the batch nodes of the scene file carry no instance nodes: they are in the chunks; the file of the batches is named
        const CORE::CString text = ReadVfsText( folder + "Level.scene" );
        ASSERT_TRUE( 0 == CountOf( text, "<entity name=\"Level/0/" ) );
        ASSERT_TRUE( text.HasSubstr( "name=\"instanceBatchFile\" data=\"pack/Fx/Level/Level.gupinst\"" ) >= 0 );
        ASSERT_TRUE( text.HasSubstr( "name=\"instanceExpansion\" data=\"pack/Fx/Level/Level.gupexp.json\"" ) >= 0 );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_INFO, "in 3 chunk file(s)" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Expansion: static geometry puts static= on the entities and lists one group with the cell size as region size and the cull distance as rendering distance" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookBatchScene( "expstatic", false, FiveXs, 5, "expanded", "staticGeometry", 0, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString folder = GetProfileDir( "expstatic" ) + "/" + LevelFolder;
        const CORE::CString text = ReadVfsText( folder + "Level.scene" );
        ASSERT_TRUE( 5 == CountOf( text, "static=\"Level/0\"" ) && 5 == CountOf( text, "<entity name=\"Level/0/" ) );
        CORE::CDataNode manifest;
        ASSERT_TRUE( LoadManifest( "expstatic", manifest ) );
        ASSERT_TRUE( "staticGeometry" == manifest.GetAttributeValueOrChildValueByName( "method" ).AsString() );
        ASSERT_TRUE( 1 == ChildCount( manifest, "staticGeometry" ) && 0 == ChildCount( manifest, "instanceManagers" ) );
        const CORE::CDataNode* group = ChildAt( manifest, "staticGeometry", 0 );
        ASSERT_TRUE( GUCEF_NULL != group );
        if ( GUCEF_NULL != group )
        {
            ASSERT_TRUE( "Level/0" == group->GetAttributeValueOrChildValueByName( "name" ).AsString() );
            ASSERT_TRUE( Near( group->GetAttributeValueOrChildValueByName( "regionSize" ).AsFloat32( 0.0f ), 64.0f, 1.0e-6f ) );
            ASSERT_TRUE( Near( group->GetAttributeValueOrChildValueByName( "renderingDistance" ).AsFloat32( 0.0f ), 120.0f, 1.0e-6f ) );
            ASSERT_FALSE( group->GetAttributeValueOrChildValueByName( "castShadows" ).AsBool( true ) );
            ASSERT_TRUE( 0xFFFFFFFF == group->GetAttributeValueOrChildValueByName( "visibilityFlags" ).AsUInt32( 0 ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Expansion: instance manager on a mesh of the scene with 2 sub meshes gives 2 instanced entities per instance node and 2 managers" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookBatchScene( "expmanager", true, FiveXs, 5, "expanded", "instanceManager", 0, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString folder = GetProfileDir( "expmanager" ) + "/" + LevelFolder;
        const CORE::CString text = ReadVfsText( folder + "Level.scene" );
        ASSERT_TRUE( 5 == CountOf( text, "instanced=\"Level/0/0\"" ) && 5 == CountOf( text, "instanced=\"Level/0/1\"" ) );
        ASSERT_TRUE( 0 == CountOf( text, "<entity name=" ) );
        ASSERT_TRUE( 10 == CountOf( text, "meshFile=\"pack/Fx/Level/TwoParts.mesh\"" ) );
        ASSERT_TRUE( VfsFileExists( folder + "TwoParts.mesh" ) );
        CORE::CDataNode manifest;
        ASSERT_TRUE( LoadManifest( "expmanager", manifest ) );
        ASSERT_TRUE( 0 == ChildCount( manifest, "staticGeometry" ) && 2 == ChildCount( manifest, "instanceManagers" ) );
        CORE::CString materials[ 2 ];
        for ( UInt32 m=0; m<2; ++m )
        {
            const CORE::CDataNode* entry = ChildAt( manifest, "instanceManagers", m );
            ASSERT_TRUE( GUCEF_NULL != entry );
            if ( GUCEF_NULL == entry )
                continue;
            ASSERT_TRUE( ( "Level/0/" + CORE::UInt32ToString( m ) ) == entry->GetAttributeValueOrChildValueByName( "name" ).AsString() );
            ASSERT_TRUE( "pack/Fx/Level/TwoParts.mesh" == entry->GetAttributeValueOrChildValueByName( "mesh" ).AsString() );
            ASSERT_TRUE( m == entry->GetAttributeValueOrChildValueByName( "subMesh" ).AsUInt32( 99 ) );
            ASSERT_TRUE( "HWInstancingBasic" == entry->GetAttributeValueOrChildValueByName( "technique" ).AsString() && 512 == entry->GetAttributeValueOrChildValueByName( "instancesPerBatch" ).AsUInt32( 0 ) );
            // the material of the entity is that of its sub mesh
            const Int32 at = text.HasSubstr( "instanced=\"Level/0/" + CORE::UInt32ToString( m ) + "\" material=\"" );
            ASSERT_TRUE( at >= 0 );
            if ( at >= 0 )
            {
                const CORE::CString rest = text.SubstrFromRange( (UInt32) at, text.Length() );
                const Int32 open = rest.HasSubstr( "material=\"" );
                const CORE::CString after = rest.SubstrFromRange( (UInt32) open + 10, rest.Length() );
                materials[ m ] = after.SubstrToChar( '"', true );
            }
        }
        ASSERT_TRUE( !materials[ 0 ].IsNULLOrEmpty() && !materials[ 1 ].IsNULLOrEmpty() && materials[ 0 ] != materials[ 1 ] );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_APPROXIMATION, "no mesh levels of detail and no material of their own" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Expansion: a batch of 40000 instances with the default chunk size is 3 chunk files of 16384, 16384 and 7232 instances, nothing dropped" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookBatchScene( "expbig", false, GUCEF_NULL, 40000, "expanded", CORE::CString::Empty, 0, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString folder = GetProfileDir( "expbig" ) + "/" + LevelFolder;
        CORE::CDataNode manifest;
        ASSERT_TRUE( LoadManifest( "expbig", manifest ) );
        ASSERT_TRUE( 3 == ChildCount( manifest, "chunks" ) );
        const UInt32 expected[ 3 ] = { 16384, 16384, 7232 };
        UInt32 total = 0;
        for ( UInt32 c=0; c<3; ++c )
        {
            const CORE::CDataNode* chunk = ChildAt( manifest, "chunks", c );
            ASSERT_TRUE( GUCEF_NULL != chunk );
            if ( GUCEF_NULL == chunk )
                continue;
            ASSERT_TRUE( expected[ c ] == chunk->GetAttributeValueOrChildValueByName( "instances" ).AsUInt32( 0 ) );
            const CORE::CString text = ReadVfsText( folder + "Level.inst0_" + CORE::UInt32ToString( c ) + ".scene" );
            const UInt32 entities = CountOf( text, "<entity name=\"Level/0/" );
            ASSERT_TRUE( expected[ c ] == entities );
            total += entities;
            // the parts of the one cell are told apart
            ASSERT_TRUE( 1 == CountOf( text, "<node name=\"Level/0/cell_0_0" ) );
            ASSERT_TRUE( 0 == c ? text.HasSubstr( "Level/0/cell_0_0\">" ) >= 0 : text.HasSubstr( ( "Level/0/cell_0_0.p" + CORE::UInt32ToString( c ) + "\">" ) ) >= 0 );
        }
        ASSERT_TRUE( 40000 == total );
        ASSERT_FALSE( VfsFileExists( folder + "Level.inst0_3.scene" ) );
        ASSERT_FALSE( VfsFileExists( folder + "Level.gupinst" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Expansion: a codec that is not registered gives an error and no manifest; the manifest of another codec has that last extension" )
    try
    {
        CConversionReport report;
        CookBatchScene( "expnocodec", false, FiveXs, 5, "expanded", CORE::CString::Empty, 0, report, "nosuchcodec" );
        ASSERT_TRUE( report.HasFailures() );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_ERROR, "\"nosuchcodec\" of the setting dataCodec is not registered" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "expnocodec" ) + "/" + LevelFolder + "Level.gupexp.nosuchcodec" ) );

        CConversionReport binary;
        ASSERT_TRUE( CookBatchScene( "expdnc", false, FiveXs, 5, "expanded", CORE::CString::Empty, 0, binary, "dnc" ) );
        ASSERT_FALSE( VfsFileExists( GetProfileDir( "expdnc" ) + "/" + LevelFolder + "Level.gupexp.json" ) );
        CORE::CDataNode manifest;
        ASSERT_TRUE( LoadManifest( "expdnc", manifest, "dnc" ) );
        ASSERT_TRUE( "gupexp" == manifest.GetAttributeValueOrChildValueByName( "format" ).AsString() );
        ASSERT_TRUE( ReadVfsText( GetProfileDir( "expdnc" ) + "/" + LevelFolder + "Level.scene" ).HasSubstr( "data=\"pack/Fx/Level/Level.gupexp.dnc\"" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Expansion: the instances of a prefab asset are nodes with prefabInstance and prefabScene, no entity, and the report says stock loaders cannot draw them" )
    try
    {
        CAssetScene scene;
        BuildBatchScene( scene, false, FiveXs, 2 );
        CConversionReport report;
        ASSETCOOKER::OGRECOMMON::COutputNames names( "res", CORE::CString::Empty, "Fx/Level.tscn", GUCEF_NULL );
        CInstanceExpansionCook cook( scene, names, "pack", report );
        CORE::CDataNode values;
        values.SetAttribute( "instanceBatchOutput", CORE::CString( "expanded" ) );
        cook.SetSettings( values );
        CORE::CString::StringVector notMesh;
        notMesh.push_back( "Content/F/SM_T.uasset" );
        cook.SetNotMeshAssets( notMesh );
        CDotSceneWriter writer( scene, report );
        const CDotSceneWriter::TUInt32Vector roots( scene.rootNodes.begin(), scene.rootNodes.end() );
        cook.SetNodeNames( writer.PreviewNodeNames( roots, GUCEF_NULL, -1 ) );
        CORE::CString::StringVector written;
        ASSERT_TRUE( cook.Cook( CORE::CString::StringVector(), writer, &CaptureFile, &written ) );
        ASSERT_TRUE( 1 == written.size() && cook.GetManifestFile() == written[ 0 ] );
        const CORE::CString text = writer.Write( roots, GUCEF_NULL, -1 );
        ASSERT_TRUE( 2 == CountOf( text, "name=\"prefabScene\" data=\"pack/Content/F/SM_T/SM_T.scene\"" ) && 2 == CountOf( text, "name=\"prefabInstance\" data=\"Content/F/SM_T.uasset\"" ) );
        ASSERT_TRUE( 0 == CountOf( text, "<entity" ) );
        ASSERT_TRUE( ReportHas( report, REPORTITEM_WARNING, "a stock DotScene loader cannot draw" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Expansion: the cooked chunks load with the Ogre DotScene plugin below the batch node, CInstanceExpansionLoader prepares the static geometry and builds it" )
    try
    {
        CConversionReport report;
        ASSERT_TRUE( CookBatchScene( "exploader", true, FiveXs, 5, "expanded", "staticGeometry", 2, report ) );
        ASSERT_FALSE( report.HasFailures() );
        const CORE::CString profile = GetProfileDir( "exploader" );
        ASSERT_TRUE( UseOgreGroup( ExpansionGroup, profile, false ) );
        Ogre::SceneManager* sceneManager = GUCEF_NULL;
        try
        {
            CORE::CDataNode manifest;
            ASSERT_TRUE( LoadManifest( "exploader", manifest ) );
            ASSERT_TRUE( 3 == ChildCount( manifest, "chunks" ) );
            sceneManager = Ogre::Root::getSingleton().createSceneManager();
            PLUGINGLUE::OGRE::CInstanceExpansionLoader loader;
            ASSERT_TRUE( loader.Prepare( *sceneManager, manifest, ExpansionGroup ) );
            ASSERT_TRUE( 1 == loader.GetStaticGeometryCount() && 0 == loader.GetInstanceManagerCount() && 3 == loader.GetManifestChunkCount() );
            Ogre::StaticGeometry* group = sceneManager->getStaticGeometry( "Level/0" );
            ASSERT_TRUE( Ogre::Vector3( 64.0f, 64.0f, 64.0f ) == group->getRegionDimensions() && 120.0f == group->getRenderingDistance() );

            Ogre::ResourceGroupManager::getSingleton().setWorldResourceGroupName( ExpansionGroup );
            Ogre::DataStreamPtr stream = Ogre::ResourceGroupManager::getSingleton().openResource( "pack/Fx/Level/Level.scene", ExpansionGroup );
            Ogre::Codec::getCodec( "scene" )->decode( stream, Ogre::Any( sceneManager->getRootSceneNode() ) );
            ASSERT_TRUE( sceneManager->hasSceneNode( "Batch" ) );

            ASSERT_TRUE( loader.LoadChunks( *sceneManager, ExpansionGroup ) );
            ASSERT_TRUE( 3 == loader.GetChunkCount() && 5 == loader.GetInstanceCount() && 3 == loader.GetChunkNodes().size() );
            ASSERT_TRUE( sceneManager->hasSceneNode( "Level/0/cell_2_0" ) && 2 == sceneManager->getSceneNode( "Level/0/cell_2_0" )->numChildren() );
            ASSERT_TRUE( sceneManager->hasSceneNode( "Level/0/4" ) && Near( sceneManager->getSceneNode( "Level/0/4" )->getPosition().x, 135.0f, 1.0e-4f ) );
            ASSERT_TRUE( sceneManager->getSceneNode( "Level/0/cell_2_0" )->getParent() == sceneManager->getSceneNode( "Batch" ) );
            ASSERT_TRUE( loader.Finish() );
            ASSERT_TRUE( loader.IsFinished() );
            loader.Clear();
            ASSERT_FALSE( sceneManager->hasStaticGeometry( "Level/0" ) );
            ASSERT_FALSE( sceneManager->hasSceneNode( "Level/0/cell_2_0" ) );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_LOG( CORE::LOGLEVEL_CRITICAL, "Expansion loader test: " << e.getFullDescription() );
            ERRORHERE;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
        if ( GUCEF_NULL != sceneManager )
            Ogre::Root::getSingleton().destroySceneManager( sceneManager );
        DropOgreGroup( ExpansionGroup );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

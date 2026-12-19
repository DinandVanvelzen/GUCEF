/*
 *  assetpluginUNREAL_TestApp: Tests of the landscape reader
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

#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <exception>

#include "gucef_test_framework.h"

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H
#include "assetpluginUNREAL_CUnrealLandscapeReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H
#include "assetpluginUNREAL_CUnrealLandscapeAssembler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPEASSEMBLER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRUNTIMEVIRTUALTEXTURECONVERTER_H
#include "assetpluginUNREAL_CUnrealRuntimeVirtualTextureConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRUNTIMEVIRTUALTEXTURECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRUNTIMEVIRTUALTEXTURECONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#include "TestUnrealSupport.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#include "assetpluginUNREAL_CUnrealLandscapeConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLANDSCAPECONVERTER_H ? */

#include "TestUnrealLandscape.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ERRORHERE       GUCEF_TESTFW_ERRORHERE

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

namespace {

/** One component of the synthetic landscape */
struct SComponentSpec
{
    Int32 baseX;
    Int32 baseY;
    Float64 heightBiasZ;                    /**< HeightmapScaleBias Z: the block starts at this fraction of the width */
    bool withWeights;                       /**< a weightmap of the size of the block with the layers A (channel 0) and B (channel 1) */
    GUCEF::vector< UInt8 > weightmapRaw;    /**< BGRA8 */
    UInt32 weightmapSize;
};

struct SLandscapeSpec
{
    UInt32 componentSize;
    UInt32 subsectionSize;
    UInt32 numSubsections;
    UInt32 heightWidth;
    UInt32 heightHeight;
    GUCEF::vector< UInt8 > heightmapRaw;    /**< BGRA8 */
    GUCEF::vector< SComponentSpec > components;
    bool listComponents;                    /**< the actor lists its components; else they are found by their outer */
    bool proxy;
    bool withRoot;
    bool inWorld;                           /**< the package is a map: a World and its PersistentLevel are added, the actor belongs to the level */
    CORE::CString virtualTexture;           /**< the object name of a RuntimeVirtualTexture in /Game/RVT that the actor lists in RuntimeVirtualTextures; empty: none */
    bool landscapeListsVirtualTexture;      /**< the actor writes the RuntimeVirtualTextures property for 'virtualTexture' (default true) */
    bool withVolume;                        /**< a map with a RuntimeVirtualTextureVolume actor whose component names 'virtualTexture' */
    bool noDynamicShadow;                   /**< the actor writes bCastDynamicShadow false */
    Float64 lod[ 3 ];                       /**< LOD0ScreenSize, LOD0DistributionSetting and LODDistributionSetting of the actor; 0: not written */

    SLandscapeSpec( void )
        : componentSize( 0 ), subsectionSize( 0 ), numSubsections( 0 ), heightWidth( 0 ), heightHeight( 0 ), heightmapRaw(), components()
        , listComponents( false ), proxy( false ), withRoot( false ), inWorld( false ), virtualTexture(), landscapeListsVirtualTexture( true ), withVolume( false )
        , noDynamicShadow( false )
    {
        lod[ 0 ] = lod[ 1 ] = lod[ 2 ] = 0.0;
    }
};

void
WriteInt( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "IntProperty" ) );
    b.I32( value );
    p.End( o );
}

void
WriteObject( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 index )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ObjectProperty" ) );
    b.I32( index );
    p.End( o );
}

void
WriteReals( CTestPackageWriter& package, CTestByteWriter& b, const Float64* values, UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( package.ue5 >= UE5_LARGE_WORLD_COORDINATES )
            b.F64( values[ i ] );
        else
            b.F32( (Float32) values[ i ] );
    }
}

void
WriteRealStruct( CTestPackageWriter& package, CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* structName, const Float64* values, UInt32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( structName ), false, 0, p.IsNewLayout() );
    WriteReals( package, b, values, count );
    p.End( o );
}

/** A Texture2D export with a raw BGRA8 source stored in the package */
Int32
AddTexture( CTestPackageWriter& writer, Int32 textureClass, const char* name, UInt32 width, UInt32 height, const GUCEF::vector< UInt8 >& raw )
{
    const UInt32 payload = writer.AddPayload( raw, true );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Source", StructType( "TextureSource" ) );
    {
        CTestPropertyWriter::SOpen a = p.Begin( "SizeX", T( "IntProperty" ) ); body.I32( (Int32) width ); p.End( a );
        a = p.Begin( "SizeY", T( "IntProperty" ) ); body.I32( (Int32) height ); p.End( a );
        a = p.Begin( "NumSlices", T( "IntProperty" ) ); body.I32( 1 ); p.End( a );
        a = p.Begin( "NumMips", T( "IntProperty" ) ); body.I32( 1 ); p.End( a );
        a = p.Begin( "CompressionFormat", T( "ByteProperty", T( "ETextureSourceCompressionFormat" ) ) ); writer.names.WriteName( body, "TSCF_None" ); p.End( a );
        a = p.Begin( "Format", T( "ByteProperty", T( "ETextureSourceFormat" ) ) ); writer.names.WriteName( body, "TSF_BGRA8" ); p.End( a );
        p.None();
    }
    p.End( o );
    p.None();
    const Int64 scriptEnd = (Int64) body.Size();
    body.Bool32( false );
    body.U8( 0 ); body.U8( 0 );
    writer.WriteEditorBulkData( body, payload );
    body.Zero( 8 );
    return writer.AddExport( textureClass, 0, name, body, scriptEnd );
}

/**
 *  A package with the actor Landscape_0 or LandscapeStreamingProxy_0 (export 1), its root component (2), the LandscapeComponents
 *  (3, 4, ...), the heightmap texture and the weightmap texture of each component that has one. The layers A and B are imports.
 */
void
BuildLandscapePackage( const SLandscapeSpec& spec, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1018 );
    writer.packageName = "/Game/Maps/L_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Landscape" );
    const Int32 actorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, spec.proxy ? "LandscapeStreamingProxy" : "Landscape" );
    const Int32 sceneClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SceneComponent" );
    const Int32 componentClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "LandscapeComponent" );
    const Int32 textureClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "Texture2D" );
    const Int32 layerPackageA = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Layers/A_LayerInfo" );
    const Int32 layerA = writer.AddImport( "/Script/Landscape", "LandscapeLayerInfoObject", layerPackageA, "A_LayerInfo" );
    const Int32 layerPackageB = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Layers/B_LayerInfo" );
    const Int32 layerB = writer.AddImport( "/Script/Landscape", "LandscapeLayerInfoObject", layerPackageB, "B_LayerInfo" );

    Int32 virtualTextureImport = 0;
    if ( !spec.virtualTexture.IsNULLOrEmpty() )
    {
        const Int32 rvtPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, ( CORE::CString( "/Game/RVT/" ) + spec.virtualTexture ).C_String() );
        virtualTextureImport = writer.AddImport( "/Script/Engine", "RuntimeVirtualTexture", rvtPackage, spec.virtualTexture.C_String() );
    }

    const Int32 componentCount = (Int32) spec.components.size();
    const Int32 firstTexture = 3 + componentCount;      // the heightmap, then the weightmaps
    Int32 weightmapCount = 0;
    for ( Int32 c=0; c<componentCount; ++c )
        if ( spec.components[ c ].withWeights )
            ++weightmapCount;
    const Int32 exportCount = firstTexture + weightmapCount;
    const Int32 levelExport = exportCount + 2;          // a map: the World and the PersistentLevel follow the other exports

    // 1: the actor
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        {
            CTestPropertyWriter::SOpen o = p.Begin( "LandscapeGuid", StructType( "Guid" ), false, 0, p.IsNewLayout() );
            body.Guid( CUnrealGuid( 1, 2, 3, 4 ) );
            p.End( o );
        }
        if ( spec.noDynamicShadow )
        {
            CTestPropertyWriter::SOpen o = p.Begin( "bCastDynamicShadow", T( "BoolProperty" ), false );
            p.End( o );
        }
        {
            const char* const lodNames[ 3 ] = { "LOD0ScreenSize", "LOD0DistributionSetting", "LODDistributionSetting" };
            for ( UInt32 k=0; k<3; ++k )
            {
                if ( spec.lod[ k ] <= 0.0 )
                    continue;
                CTestPropertyWriter::SOpen o = p.Begin( lodNames[ k ], T( "FloatProperty" ) );
                body.F32( (Float32) spec.lod[ k ] );
                p.End( o );
            }
        }
        if ( spec.listComponents )
        {
            CTestPropertyWriter::SOpen o = p.Begin( "LandscapeComponents", T( "ArrayProperty", T( "ObjectProperty" ) ) );
            body.I32( componentCount );
            for ( Int32 c=0; c<componentCount; ++c )
                body.I32( 3 + c );
            p.End( o );
        }
        if ( spec.withRoot )
            WriteObject( p, body, "RootComponent", 2 );
        if ( spec.proxy )
        {
            CTestPropertyWriter::SOpen o = p.Begin( "LandscapeSectionOffset", StructType( "IntPoint" ), false, 0, p.IsNewLayout() );
            body.I32( 1008 ); body.I32( 1764 );
            p.End( o );
        }
        if ( 0 != virtualTextureImport && spec.landscapeListsVirtualTexture )
        {
            CTestPropertyWriter::SOpen o = p.Begin( "RuntimeVirtualTextures", T( "ArrayProperty", T( "ObjectProperty" ) ) );
            body.I32( 1 );
            body.I32( virtualTextureImport );
            p.End( o );
        }
        p.None();
        writer.AddExport( actorClass, spec.inWorld ? levelExport : 0, spec.proxy ? "LandscapeStreamingProxy_0" : "Landscape_0", body );
    }
    // 2: the root component
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        const Float64 location[ 3 ] = { 100.0, 200.0, 300.0 };
        const Float64 scale[ 3 ] = { 100.0, 100.0, 50.0 };
        WriteRealStruct( writer, p, body, "RelativeLocation", "Vector", location, 3 );
        WriteRealStruct( writer, p, body, "RelativeScale3D", "Vector", scale, 3 );
        p.None();
        writer.AddExport( sceneClass, 1, "RootComponent0", body );
    }
    // 3..: the components
    Int32 weightTexture = firstTexture + 1;
    for ( Int32 c=0; c<componentCount; ++c )
    {
        const SComponentSpec& component = spec.components[ c ];
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteInt( p, body, "SectionBaseX", component.baseX );
        WriteInt( p, body, "SectionBaseY", component.baseY );
        WriteInt( p, body, "ComponentSizeQuads", (Int32) spec.componentSize );
        WriteInt( p, body, "SubsectionSizeQuads", (Int32) spec.subsectionSize );
        WriteInt( p, body, "NumSubsections", (Int32) spec.numSubsections );
        WriteObject( p, body, "HeightmapTexture", firstTexture );
        const Float64 heightBias[ 4 ] = { 1.0 / spec.heightWidth, 1.0 / spec.heightHeight, component.heightBiasZ, 0.0 };
        WriteRealStruct( writer, p, body, "HeightmapScaleBias", "Vector4", heightBias, 4 );
        if ( component.withWeights )
        {
            {
                CTestPropertyWriter::SOpen o = p.Begin( "WeightmapTextures", T( "ArrayProperty", T( "ObjectProperty" ) ) );
                body.I32( 1 ); body.I32( weightTexture );
                p.End( o );
            }
            {
                CTestPropertyWriter::SOpen o = p.Begin( "WeightmapLayerAllocations", T( "ArrayProperty", StructType( "WeightmapLayerAllocationInfo" ) ) );
                body.I32( 2 );
                CTestPropertyWriter::SOpen inner;
                if ( !p.IsNewLayout() )
                    inner = p.BeginInnerStructTag( "WeightmapLayerAllocations", "WeightmapLayerAllocationInfo" );
                for ( Int32 layer=0; layer<2; ++layer )
                {
                    WriteObject( p, body, "LayerInfo", 0 == layer ? layerA : layerB );
                    CTestPropertyWriter::SOpen b = p.Begin( "WeightmapTextureIndex", T( "ByteProperty" ) ); body.U8( 0 ); p.End( b );
                    b = p.Begin( "WeightmapTextureChannel", T( "ByteProperty" ) ); body.U8( (UInt8) layer ); p.End( b );
                    p.None();
                }
                if ( !p.IsNewLayout() )
                    p.End( inner );
                p.End( o );
            }
            ++weightTexture;
        }
        p.None();
        writer.AddExport( componentClass, 1, CORE::CString( "LandscapeComponent_" ) + CORE::Int32ToString( c ), body );
    }
    AddTexture( writer, textureClass, "Heightmap0", spec.heightWidth, spec.heightHeight, spec.heightmapRaw );
    for ( Int32 c=0; c<componentCount; ++c )
        if ( spec.components[ c ].withWeights )
            AddTexture( writer, textureClass, ( CORE::CString( "Weightmap" ) + CORE::Int32ToString( c ) ).C_String(), spec.components[ c ].weightmapSize, spec.components[ c ].weightmapSize, spec.components[ c ].weightmapRaw );
    if ( spec.inWorld )
    {
        const Int32 enginePackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
        const Int32 worldClass = writer.AddImport( "/Script/CoreUObject", "Class", enginePackage, "World" );
        const Int32 levelClass = writer.AddImport( "/Script/CoreUObject", "Class", enginePackage, "Level" );
        CTestByteWriter body;
        writer.BeginBody( body );
        { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
        writer.AddExport( worldClass, 0, "L_Test", body );
        body = CTestByteWriter();
        writer.BeginBody( body );
        { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); p.None(); }
        writer.AddExport( levelClass, exportCount + 1, "PersistentLevel", body );
        if ( spec.withVolume )
        {
            // a RuntimeVirtualTextureVolume actor (export exportCount + 3) with its component (exportCount + 4) in the level
            const Int32 volumeClass = writer.AddImport( "/Script/CoreUObject", "Class", enginePackage, "RuntimeVirtualTextureVolume" );
            const Int32 componentClassRvt = writer.AddImport( "/Script/CoreUObject", "Class", enginePackage, "RuntimeVirtualTextureComponent" );
            body = CTestByteWriter();
            writer.BeginBody( body );
            { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); WriteObject( p, body, "RootComponent", exportCount + 4 ); p.None(); }
            writer.AddExport( volumeClass, levelExport, "RuntimeVirtualTextureVolume_0", body );
            body = CTestByteWriter();
            writer.BeginBody( body );
            { CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 ); WriteObject( p, body, "VirtualTexture", virtualTextureImport ); p.None(); }
            writer.AddExport( componentClassRvt, exportCount + 3, "VirtualTextureComponent", body );
        }
    }
    writer.Build( bytes );
}

void
SetTexel( GUCEF::vector< UInt8 >& raw, UInt32 width, UInt32 x, UInt32 y, UInt8 r, UInt8 g )
{
    UInt8* texel = &raw[ ( (size_t) y * width + x ) * 4 ];
    texel[ 0 ] = 0; texel[ 1 ] = g; texel[ 2 ] = r; texel[ 3 ] = 255;     // blue, green, red, alpha
}

void
SetHeightTexel( GUCEF::vector< UInt8 >& raw, UInt32 width, UInt32 x, UInt32 y, UInt32 height )
{
    SetTexel( raw, width, x, y, (UInt8) ( height >> 8 ), (UInt8) ( height & 0xFF ) );
}

/** A package with one RuntimeVirtualTexture export whose MaterialType is WorldHeight ('materialType' false: not saved); 'tileCountLog2' >= 0 and 'tileSize' >= 0 are saved when given */
void
BuildRvtHeightPackage( const char* assetName, GUCEF::vector< UInt8 >& bytes, bool materialType = true, Int32 tileCountLog2 = -1, Int32 tileSize = -1 )
{
    CTestPackageWriter writer( -8, 522, 1012 );
    writer.packageName = ( CORE::CString( "/Game/RVT/" ) + assetName ).C_String();
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FortniteMainBranchObjectVersion(), 134 ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FortniteReleaseBranchObjectVersion(), 13 ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::EditorObjectVersion(), 37 ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::RenderingObjectVersion(), 48 ) );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 rvtClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "RuntimeVirtualTexture" );
    CTestByteWriter body;
    writer.BeginBody( body );
    {
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( materialType )
        {
            CTestPropertyWriter::SOpen o = p.Begin( "MaterialType", T( "ByteProperty", T( "ERuntimeVirtualTextureMaterialType" ) ) );
            writer.names.WriteName( body, "WorldHeight" );
            p.End( o );
        }
        if ( tileCountLog2 >= 0 )
            WriteInt( p, body, "TileCount", tileCountLog2 );
        if ( tileSize >= 0 )
            WriteInt( p, body, "TileSize", tileSize );
        p.None();
    }
    writer.AddExport( rvtClass, 0, assetName, body );
    writer.Build( bytes );
}

/** Imports the map of the spec with the RuntimeVirtualTexture asset next to it; false when a step fails */
bool
ImportRvtMap( const SLandscapeSpec& spec, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{
    GUCEF::vector< UInt8 > bytes, rvtBytes;
    BuildLandscapePackage( spec, bytes );
    BuildRvtHeightPackage( "RVT_Height", rvtBytes );
    if ( !WriteWorkFile( "landscape_rvt/Content/Maps/L_Test.umap", bytes ) || !WriteWorkFile( "landscape_rvt/Content/RVT/RVT_Height.uasset", rvtBytes ) )
        return false;
    ASSETCONVERTER::TAssetImporterPtr importer;
    if ( !ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) )
        return false;
    ASSETCONVERTER::CAssetPackManifest manifest;
    manifest.id = "landscapervt";
    manifest.source = WorkVfsPath( "landscape_rvt" );
    manifest.importer = "unreal";
    manifest.intermediate = WorkVfsPath( "landscape_rvt_intermediate" );
    ASSETCONVERTER::CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    importer->IndexPack( context );
    const bool imported = importer->Import( WorkVfsPath( "landscape_rvt/Content/Maps/L_Test.umap" ), context, scene, report );
    DeleteWorkFile( "landscape_rvt/Content/Maps/L_Test.umap" );
    DeleteWorkFile( "landscape_rvt/Content/RVT/RVT_Height.uasset" );
    return imported;
}

UInt32
CountItems( const ASSETCONVERTER::CConversionReport& report, ASSETCONVERTER::TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/** The two components of the first case: the sizes 7 / 7 / 1, a heightmap of 16 x 8 texels with a block of 8 per component */
void
MakeTwoComponentSpec( SLandscapeSpec& spec )
{
    spec.componentSize = 7; spec.subsectionSize = 7; spec.numSubsections = 1;
    spec.heightWidth = 16; spec.heightHeight = 8;
    spec.heightmapRaw.assign( 16 * 8 * 4, 0 );
    for ( UInt32 y=0; y<8; ++y )
        for ( UInt32 x=0; x<16; ++x )
            SetHeightTexel( spec.heightmapRaw, 16, x, y, 32768 + 128 * ( 7 * ( x / 8 ) + x % 8 ) + 256 * y );
    for ( Int32 c=0; c<2; ++c )
    {
        SComponentSpec component;
        component.baseX = 7 * c;
        component.baseY = 0;
        component.heightBiasZ = 0 == c ? 0.0 : 0.5;
        component.withWeights = true;
        component.weightmapSize = 8;
        component.weightmapRaw.assign( 8 * 8 * 4, 0 );
        for ( UInt32 y=0; y<8; ++y )
            for ( UInt32 x=0; x<8; ++x )
            {
                const UInt32 xg = 7 * c + x;
                SetTexel( component.weightmapRaw, 8, x, y, (UInt8) ( 255 - 17 * xg ), (UInt8) ( 17 * xg ) );
            }
        spec.components.push_back( component );
    }
    spec.listComponents = true;
    spec.proxy = false;
    spec.withRoot = true;
}


/** A section of a landscape built by hand: one component of the side 7 quads at the section base, flat at the height, one layer */
void
MakeHandSection( CUnrealLandscapeSection& section, const char* name, bool proxy, Int32 baseX, Int32 baseY, UInt16 height )
{
    section = CUnrealLandscapeSection();
    section.actorName = name;
    section.isProxy = proxy;
    section.landscapeGuid = CUnrealGuid( 1, 2, 3, 4 ).ToString();
    section.rootLocation[ 0 ] = 100.0; section.rootLocation[ 1 ] = 200.0; section.rootLocation[ 2 ] = 300.0;
    section.rootScale[ 0 ] = 100.0; section.rootScale[ 1 ] = 100.0; section.rootScale[ 2 ] = 50.0;
    section.rootRotation[ 0 ] = 0.0; section.rootRotation[ 1 ] = 0.0; section.rootRotation[ 2 ] = 0.0; section.rootRotation[ 3 ] = 1.0;
    CUnrealLandscapeSection::SComponent component;
    component.sectionBaseX = baseX; component.sectionBaseY = baseY;
    component.componentSizeQuads = 7; component.subsectionSizeQuads = 7; component.numSubsections = 1;
    component.heights.assign( 64, height );
    CUnrealLandscapeSection::SLayerWeights layer;
    layer.layerInfoPath = "/Game/Layers/Grass_LayerInfo.Grass_LayerInfo";
    layer.weights.assign( 64, 200 );
    component.layers.push_back( layer );
    section.components.push_back( component );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealLandscapeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Landscape" );

    GUCEF_TESTFW_TESTCASE( "Landscape: components, heights, weights and the root transform of a landscape actor" )
    try
    {
        ASSERT_TRUE( CUnrealLandscapeReader::IsLandscapeActorClass( "Landscape" ) && CUnrealLandscapeReader::IsLandscapeActorClass( "LandscapeStreamingProxy" ) );
        ASSERT_TRUE( CUnrealLandscapeReader::IsLandscapeActorClass( "LandscapeProxy" ) && !CUnrealLandscapeReader::IsLandscapeActorClass( "LandscapeComponent" ) );

        SLandscapeSpec spec;
        MakeTwoComponentSpec( spec );
        GUCEF::vector< UInt8 > bytes;
        BuildLandscapePackage( spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "L_Test.umap" ) );

        CUnrealLandscapeReader reader;
        CUnrealLandscapeSection section;
        ASSERT_TRUE( reader.Read( package, 0, GUCEF_NULL, GUCEF_NULL, section ) );
        ASSERT_TRUE( 2 == section.components.size() );
        ASSERT_TRUE( "Landscape_0" == section.actorName && !section.isProxy );
        ASSERT_TRUE( CUnrealGuid( 1, 2, 3, 4 ).ToString() == section.landscapeGuid );
        ASSERT_TRUE( 100.0 == section.rootLocation[ 0 ] && 200.0 == section.rootLocation[ 1 ] && 300.0 == section.rootLocation[ 2 ] );
        ASSERT_TRUE( 100.0 == section.rootScale[ 0 ] && 100.0 == section.rootScale[ 1 ] && 50.0 == section.rootScale[ 2 ] );
        ASSERT_TRUE( 1.0 == section.rootRotation[ 3 ] && 0.0 == section.rootRotation[ 0 ] );

        const CUnrealLandscapeSection::SComponent& c0 = section.components[ 0 ];
        const CUnrealLandscapeSection::SComponent& c1 = section.components[ 1 ];
        ASSERT_TRUE( 0 == c0.sectionBaseX && 7 == c1.sectionBaseX && 7 == c0.componentSizeQuads && 1 == c0.numSubsections );
        ASSERT_TRUE( 64 == c0.heights.size() && 64 == c1.heights.size() );
        ASSERT_TRUE( 33664 == c1.heights[ 0 ] );
        ASSERT_TRUE( 35456 == c0.heights[ 7 * 8 + 7 ] );
        ASSERT_TRUE( c0.heights[ 7 ] == c1.heights[ 0 ] );      // the shared edge
        ASSERT_TRUE( 2 == c1.layers.size() && 64 == c1.layers[ 1 ].weights.size() );
        ASSERT_TRUE( "/Game/Layers/A_LayerInfo.A_LayerInfo" == c1.layers[ 0 ].layerInfoPath && "/Game/Layers/B_LayerInfo.B_LayerInfo" == c1.layers[ 1 ].layerInfoPath );
        ASSERT_TRUE( 238 == c1.layers[ 1 ].weights[ 7 ] );
        ASSERT_TRUE( 17 == c1.layers[ 0 ].weights[ 7 ] && 255 == c0.layers[ 0 ].weights[ 0 ] && 0 == c0.layers[ 1 ].weights[ 0 ] );
        ASSERT_TRUE( 17 * 7 == c0.layers[ 1 ].weights[ 7 ] && 255 - 17 * 7 == c0.layers[ 0 ].weights[ 7 ] );
        ASSERT_TRUE( section.notes.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape: the duplicated edge of two subsections is read from the first one" )
    try
    {
        SLandscapeSpec spec;
        spec.componentSize = 6; spec.subsectionSize = 3; spec.numSubsections = 2;
        spec.heightWidth = 8; spec.heightHeight = 8;
        spec.heightmapRaw.assign( 8 * 8 * 4, 0 );
        for ( UInt32 y=0; y<8; ++y )
            for ( UInt32 x=0; x<8; ++x )
                SetHeightTexel( spec.heightmapRaw, 8, x, y, 32768 + 10 * x );
        SComponentSpec component;
        component.baseX = 0; component.baseY = 0; component.heightBiasZ = 0.0; component.withWeights = false; component.weightmapSize = 0;
        spec.components.push_back( component );
        spec.listComponents = false;            // found by their outer
        spec.proxy = true;
        spec.withRoot = false;
        GUCEF::vector< UInt8 > bytes;
        BuildLandscapePackage( spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "L_Proxy.uasset" ) );

        CUnrealLandscapeReader reader;
        CUnrealLandscapeSection section;
        ASSERT_TRUE( reader.Read( package, 0, GUCEF_NULL, GUCEF_NULL, section ) );
        ASSERT_TRUE( section.isProxy && 1 == section.components.size() && 1008 == section.sectionOffset[ 0 ] && 1764 == section.sectionOffset[ 1 ] );
        ASSERT_TRUE( 1.0 == section.rootScale[ 0 ] && 0.0 == section.rootLocation[ 2 ] );
        const GUCEF::vector< UInt16 >& heights = section.components[ 0 ].heights;
        ASSERT_TRUE( 49 == heights.size() );
        const UInt32 texels[ 7 ] = { 0, 1, 2, 3, 5, 6, 7 };
        for ( UInt32 q=0; q<7; ++q )
            ASSERT_TRUE( 32768 + 10 * texels[ q ] == heights[ q ] && 32768 + 10 * texels[ q ] == heights[ 6 * 7 + q ] );
        ASSERT_TRUE( section.components[ 0 ].layers.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape: a component whose block lies outside the heightmap is left out with a note, a non landscape export is refused" )
    try
    {
        SLandscapeSpec spec;
        MakeTwoComponentSpec( spec );
        spec.components[ 1 ].heightBiasZ = 0.75;        // block from texel 12 to 20 of 16
        GUCEF::vector< UInt8 > bytes;
        BuildLandscapePackage( spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "L_Test.umap" ) );
        CUnrealLandscapeReader reader;
        CUnrealLandscapeSection section;
        ASSERT_TRUE( reader.Read( package, 0, GUCEF_NULL, GUCEF_NULL, section ) );
        ASSERT_TRUE( 1 == section.components.size() && 1 == section.notes.size() && section.notes[ 0 ].HasSubstr( "LandscapeComponent_1" ) >= 0 );
        ASSERT_TRUE( !reader.Read( package, 1, GUCEF_NULL, GUCEF_NULL, section ) && !reader.GetError().IsNULLOrEmpty() );
        ASSERT_TRUE( !reader.Read( package, 99, GUCEF_NULL, GUCEF_NULL, section ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "Landscape assembler: sections of two actors are joined, a missing cell is filled and marked, the node follows the section base" )
    try
    {
        SLandscapeSpec spec;
        MakeTwoComponentSpec( spec );
        GUCEF::vector< UInt8 > bytes;
        BuildLandscapePackage( spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "L_Test.umap" ) );
        CUnrealLandscapeReader reader;
        GUCEF::vector< CUnrealLandscapeSection > sections( 2 );
        ASSERT_TRUE( reader.Read( package, 0, GUCEF_NULL, GUCEF_NULL, sections[ 0 ] ) );
        MakeHandSection( sections[ 1 ], "Proxy_0", true, 0, 7, 40000 );

        CUnrealObjectPathResolver resolver;
        ASSETCONVERTER::CConversionReport report;
        report.SelectAsset( "Landscape" );
        ASSETCONVERTER::CAssetTerrain terrain;
        Float64 translation[ 3 ]; Float64 quat[ 4 ];
        ASSERT_TRUE( CUnrealLandscapeAssembler::Assemble( sections, resolver, WorkVfsPath( "landscape_asm" ), terrain, translation, quat, report ) );
        ASSERT_TRUE( 15 == terrain.columns && 15 == terrain.rows );
        ASSERT_TRUE( "Landscape_0" == terrain.name );
        ASSERT_TRUE( 0.390625f == terrain.heightScale && -12800.0f == terrain.heightBias && 100.0f == terrain.spacing[ 0 ] );
        ASSERT_TRUE( 100.0 == translation[ 0 ] && 200.0 == translation[ 1 ] && 300.0 == translation[ 2 ] && 1.0 == quat[ 3 ] );

        GUCEF::vector< UInt16 > samples;
        ASSERT_TRUE( ASSETCONVERTER::CAssetTerrain::ReadHeights( terrain.heightFile, 15, 15, samples ) );
        ASSERT_TRUE( 36352 == samples[ 7 * 15 + 14 ] );             // the end of the shared row of the first section
        ASSERT_TRUE( 40000 == samples[ 10 * 15 + 3 ] );             // the proxy
        ASSERT_TRUE( 40000 == samples[ 10 * 15 + 7 ] );             // the missing cell: filled from the nearest vertex of its row
        ASSERT_TRUE( 40000 == samples[ 12 * 15 + 14 ] );
        ASSERT_TRUE( !terrain.holes.sources.empty() );
        ASSERT_TRUE( 3 == terrain.layers.size() );                  // A, B and Grass
        ASSERT_TRUE( "A" == terrain.layers[ 0 ].name && "B" == terrain.layers[ 1 ].name && "Grass" == terrain.layers[ 2 ].name );
        ASSERT_TRUE( 0 == report.GetItemCount( ASSETCONVERTER::REPORTITEM_ERROR ) );
        ASSERT_TRUE( report.GetItemCount( ASSETCONVERTER::REPORTITEM_APPROXIMATION ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape assembler: a section base away from the origin moves the node, a visibility layer becomes holes, no components is an error" )
    try
    {
        GUCEF::vector< CUnrealLandscapeSection > sections( 1 );
        MakeHandSection( sections[ 0 ], "Landscape_1", false, -7, 14, 33000 );
        CUnrealLandscapeSection::SLayerWeights visibility;
        visibility.layerInfoPath = "/Game/__LANDSCAPE_VISIBILITY__";
        visibility.weights.assign( 64, 0 );
        visibility.weights[ 9 ] = 255;
        sections[ 0 ].components[ 0 ].layers.push_back( visibility );
        ASSERT_TRUE( CUnrealLandscapeAssembler::IsVisibilityLayer( "/Game/Foo/DataLayer_Visibility" ) && !CUnrealLandscapeAssembler::IsVisibilityLayer( "/Game/Layers/Grass_LayerInfo" ) );

        CUnrealObjectPathResolver resolver;
        ASSETCONVERTER::CConversionReport report;
        report.SelectAsset( "Landscape" );
        ASSETCONVERTER::CAssetTerrain terrain;
        Float64 translation[ 3 ]; Float64 quat[ 4 ];
        ASSERT_TRUE( CUnrealLandscapeAssembler::Assemble( sections, resolver, WorkVfsPath( "landscape_asm" ), terrain, translation, quat, report ) );
        ASSERT_TRUE( 8 == terrain.columns && 8 == terrain.rows );
        ASSERT_TRUE( -600.0 == translation[ 0 ] && 1600.0 == translation[ 1 ] && 300.0 == translation[ 2 ] );
        ASSERT_TRUE( !terrain.holes.sources.empty() && 1 == terrain.layers.size() && "Grass" == terrain.layers[ 0 ].name );

        GUCEF::vector< CUnrealLandscapeSection > none( 1 );
        none[ 0 ].actorName = "Empty";
        ASSETCONVERTER::CAssetTerrain other;
        ASSERT_TRUE( !CUnrealLandscapeAssembler::Assemble( none, resolver, WorkVfsPath( "landscape_asm" ), other, translation, quat, report ) );
        ASSERT_TRUE( 1 == report.GetItemCount( ASSETCONVERTER::REPORTITEM_ERROR ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "RuntimeVirtualTexture asset: the saved TileCount is log2 of the tile count, unsaved layout values are the engine defaults, a saved TileSize leaves the layout unknown, an unsaved MaterialType is BaseColor_Normal_Specular" )
    try
    {
        CUnrealObjectPathResolver resolver;
        struct { const char* name; bool materialType; Int32 tileCount; Int32 tileSize; } assets[] =
        {
            { "RVT_Defaults", false, -1, -1 }, { "RVT_Big", true, 10, -1 }, { "RVT_Sized", true, -1, 5 }
        };
        for ( UInt32 a=0; a<3; ++a )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildRvtHeightPackage( assets[ a ].name, bytes, assets[ a ].materialType, assets[ a ].tileCount, assets[ a ].tileSize );
            const CORE::CString file = CORE::CString( "landscape_rvt_asset/Content/RVT/" ) + assets[ a ].name + ".uasset";
            ASSERT_TRUE( WriteWorkFile( file, bytes ) );
            resolver.AddPackage( CORE::CString( "/Game/RVT/" ) + assets[ a ].name, WorkVfsPath( file ) );
        }
        CUnrealRuntimeVirtualTextureConverter::SAsset defaults, big, sized;
        CORE::CString problem;
        ASSERT_TRUE( CUnrealRuntimeVirtualTextureConverter::ReadAsset( resolver, "/Game/RVT/RVT_Defaults.RVT_Defaults", defaults, problem ) );
        ASSERT_TRUE( !defaults.isMaterialTypeSaved && "BaseColor_Normal_Specular" == defaults.materialType && 256 == defaults.tileCount && 256 == defaults.tileSize && 4 == defaults.tileBorderSize && 65536 == defaults.sizeTexels );
        ASSERT_TRUE( CUnrealRuntimeVirtualTextureConverter::ReadAsset( resolver, "/Game/RVT/RVT_Big.RVT_Big", big, problem ) );
        ASSERT_TRUE( 1024 == big.tileCount && 256 == big.tileSize && 262144 == big.sizeTexels );
        ASSERT_TRUE( CUnrealRuntimeVirtualTextureConverter::ReadAsset( resolver, "/Game/RVT/RVT_Sized.RVT_Sized", sized, problem ) );
        ASSERT_TRUE( 256 == sized.tileCount && 0 == sized.tileSize && 0 == sized.sizeTexels );
        for ( UInt32 a=0; a<3; ++a )
            DeleteWorkFile( CORE::CString( "landscape_rvt_asset/Content/RVT/" ) + assets[ a ].name + ".uasset" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape: the RuntimeVirtualTextures of the actor are read as object paths" )
    try
    {
        SLandscapeSpec spec;
        MakeTwoComponentSpec( spec );
        spec.virtualTexture = "RVT_Height";
        GUCEF::vector< UInt8 > bytes;
        BuildLandscapePackage( spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "L_Test.umap" ) );
        CUnrealLandscapeReader reader;
        CUnrealLandscapeSection section;
        ASSERT_TRUE( reader.Read( package, 0, GUCEF_NULL, GUCEF_NULL, section ) );
        ASSERT_TRUE( 1 == section.runtimeVirtualTextures.size() && "/Game/RVT/RVT_Height.RVT_Height" == section.runtimeVirtualTextures[ 0 ] );

        SLandscapeSpec none;
        MakeTwoComponentSpec( none );
        bytes.clear();
        BuildLandscapePackage( none, bytes );
        CUnrealPackage plain;
        ASSERT_TRUE( plain.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "L_Test.umap" ) );
        ASSERT_TRUE( reader.Read( plain, 0, GUCEF_NULL, GUCEF_NULL, section ) && section.runtimeVirtualTextures.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape + RuntimeVirtualTextureVolume: the world height volume gets the terrain of the landscape that lists its virtual texture, a volume no landscape lists is named and kept" )
    try
    {
        SLandscapeSpec spec;
        MakeTwoComponentSpec( spec );
        spec.inWorld = true;
        spec.withVolume = true;
        spec.virtualTexture = "RVT_Height";
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( ImportRvtMap( spec, scene, report ) );
        ASSERT_TRUE( 1 == scene.terrains.size() && 1 == scene.runtimeVirtualTextureVolumes.size() );
        const ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume& volume = scene.runtimeVirtualTextureVolumes[ 0 ];
        ASSERT_TRUE( ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT == volume.kind && "RVT_Height" == volume.name );
        ASSERT_TRUE( volume.terrainNode >= 0 && (size_t) volume.terrainNode < scene.nodes.size() && 0 == scene.nodes[ (size_t) volume.terrainNode ].terrain );
        ASSERT_TRUE( 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_INFO, "is the height of the terrain Landscape_0" ) );
        ASSERT_TRUE( 0 == CountItems( report, ASSETCONVERTER::REPORTITEM_WARNING, "has no terrain node" ) );
        ASSERT_TRUE( 0 == CountItems( report, ASSETCONVERTER::REPORTITEM_SKIPPED, "RuntimeVirtualTextureComponent" ) );
        ASSERT_TRUE( 0 == report.GetItemCount( ASSETCONVERTER::REPORTITEM_ERROR ) );

        // the landscape lists no virtual texture: the volume stays without terrain and is named
        SLandscapeSpec other;
        MakeTwoComponentSpec( other );
        other.inWorld = true;
        other.withVolume = true;
        other.virtualTexture = "RVT_Height";
        other.landscapeListsVirtualTexture = false;
        ASSETCONVERTER::CAssetScene sceneB;
        ASSETCONVERTER::CConversionReport reportB;
        ASSERT_TRUE( ImportRvtMap( other, sceneB, reportB ) );
        ASSERT_TRUE( 1 == sceneB.terrains.size() && 1 == sceneB.runtimeVirtualTextureVolumes.size() && -1 == sceneB.runtimeVirtualTextureVolumes[ 0 ].terrainNode );
        ASSERT_TRUE( 1 == CountItems( reportB, ASSETCONVERTER::REPORTITEM_WARNING, "the world height of the virtual texture RVT_Height has no terrain node: no landscape lists" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RuntimeVirtualTexture terrain link: the terrain of the placement of the volume wins, the first of several is taken and the others are named, a volume that no landscape lists is named, a surface volume is left alone" )
    try
    {
        ASSETCONVERTER::CAssetScene scene;
        for ( UInt32 n=0; n<8; ++n )
            scene.AddNode( "node" + CORE::UInt32ToString( n ), -1 );
        const char* const names[ 4 ] = { "RVT_A", "RVT_B", "RVT_C", "RVT_Surface" };
        for ( UInt32 v=0; v<4; ++v )
        {
            ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume volume;
            volume.name = names[ v ];
            volume.node = (Int32) v;
            volume.kind = 3 == v ? ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_SURFACE : ASSETCONVERTER::CAssetRuntimeVirtualTextureVolume::KIND_WORLD_HEIGHT;
            volume.extras.SetAttribute( "virtualTexture", CORE::CString( "/Game/RVT/" ) + names[ v ] + "." + names[ v ] );
            scene.runtimeVirtualTextureVolumes.push_back( volume );
        }

        CUnrealLandscapeConverter::TTerrainLinkVector links( 3 );
        // terrain 5 and terrain 7 (placement of the volumes 0..1) and terrain 6 (placement of the volumes 2..3) list RVT_A; terrain 7 lists RVT_Surface too
        links[ 0 ].node = 5; links[ 0 ].name = "TerrainFive"; links[ 0 ].firstVolume = 0; links[ 0 ].endVolume = 2;
        links[ 0 ].virtualTextures.push_back( "/Game/RVT/RVT_A.RVT_A" );
        links[ 1 ].node = 6; links[ 1 ].name = "TerrainSix"; links[ 1 ].firstVolume = 2; links[ 1 ].endVolume = 4;
        links[ 1 ].virtualTextures.push_back( "/Game/RVT/RVT_A.RVT_A" );
        links[ 2 ].node = 7; links[ 2 ].name = "TerrainSeven"; links[ 2 ].firstVolume = 0; links[ 2 ].endVolume = 2;
        links[ 2 ].virtualTextures.push_back( "/Game/RVT/RVT_A.RVT_A" ); links[ 2 ].virtualTextures.push_back( "/Game/RVT/RVT_Surface.RVT_Surface" );

        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( 1 == CUnrealRuntimeVirtualTextureConverter::LinkTerrains( links, scene, report ) );
        // RVT_A (volume 0): the terrains 5 and 7 of its placement list it (6 is of another placement and is not named): 5 is linked and 7 named
        ASSERT_TRUE( 5 == scene.runtimeVirtualTextureVolumes[ 0 ].terrainNode );
        ASSERT_TRUE( 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_WARNING, "RVT_A is listed by 2 landscapes" ) && 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_WARNING, "the terrains TerrainSeven are not part of it" ) );
        // RVT_B and RVT_C: no landscape lists them, named and kept
        ASSERT_TRUE( -1 == scene.runtimeVirtualTextureVolumes[ 1 ].terrainNode && -1 == scene.runtimeVirtualTextureVolumes[ 2 ].terrainNode );
        ASSERT_TRUE( 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_WARNING, "virtual texture RVT_B has no terrain node" ) && 1 == CountItems( report, ASSETCONVERTER::REPORTITEM_WARNING, "virtual texture RVT_C has no terrain node" ) );
        // the surface volume needs no terrain
        ASSERT_TRUE( -1 == scene.runtimeVirtualTextureVolumes[ 3 ].terrainNode && 0 == CountItems( report, ASSETCONVERTER::REPORTITEM_WARNING, "RVT_Surface" ) );

        // a second call links nothing new and adds no report items for volumes that have a terrain
        const UInt32 items = report.GetItemCount( ASSETCONVERTER::REPORTITEM_WARNING );
        ASSERT_TRUE( 0 == CUnrealRuntimeVirtualTextureConverter::LinkTerrains( links, scene, report ) );
        ASSERT_TRUE( items + 2 == report.GetItemCount( ASSETCONVERTER::REPORTITEM_WARNING ) );     // RVT_B and RVT_C are named again

        // a texture that only a terrain of another placement lists: that terrain is taken (terrain 6 lists RVT_A for the volume 2)
        scene.runtimeVirtualTextureVolumes[ 2 ].extras.SetAttribute( "virtualTexture", "/Game/RVT/RVT_Surface.RVT_Surface" );
        ASSERT_TRUE( 1 == CUnrealRuntimeVirtualTextureConverter::LinkTerrains( links, scene, report ) );
        ASSERT_TRUE( 7 == scene.runtimeVirtualTextureVolumes[ 2 ].terrainNode );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape importer: a map with a landscape actor gives a node with a terrain, its layers and the report line" )
    try
    {
        SLandscapeSpec spec;
        MakeTwoComponentSpec( spec );
        spec.inWorld = true;
        GUCEF::vector< UInt8 > bytes;
        BuildLandscapePackage( spec, bytes );
        ASSERT_TRUE( WriteWorkFile( "landscape_map/Content/Maps/L_Test.umap", bytes ) );

        ASSETCONVERTER::TAssetImporterPtr importer;
        ASSERT_TRUE( ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) );
        ASSETCONVERTER::CAssetPackManifest manifest;
        manifest.id = "landscapemap";
        manifest.source = WorkVfsPath( "landscape_map" );
        manifest.importer = "unreal";
        manifest.intermediate = WorkVfsPath( "landscape_map_intermediate" );
        ASSETCONVERTER::CAssetPackContext context;
        ASSERT_TRUE( context.Open( manifest ) );
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        const bool imported = importer->Import( WorkVfsPath( "landscape_map/Content/Maps/L_Test.umap" ), context, scene, report );
        ASSERT_TRUE( imported );
        // the level node, with the node of the terrain below it
        ASSERT_TRUE( 1 == scene.terrains.size() && 2 == scene.nodes.size() && 0 == scene.nodes[ 1 ].terrain && 0 == scene.nodes[ 1 ].parent );
        ASSERT_TRUE( 15 == scene.terrains[ 0 ].columns && 8 == scene.terrains[ 0 ].rows && 2 == scene.terrains[ 0 ].layers.size() );
        UInt32 lines = 0;
        const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
        for ( size_t e=0; e<entries.size(); ++e )
            for ( size_t i=0; i<entries[ e ].items.size(); ++i )
                if ( entries[ e ].items[ i ].message == "Landscape Landscape_0: 15x8 vertices, 2 components, 2 layers" )
                    ++lines;
        ASSERT_TRUE( 1 == lines );
        ASSERT_TRUE( 0 == report.GetItemCount( ASSETCONVERTER::REPORTITEM_ERROR ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape: the shadow flag and the level of detail values of the actor are read, an actor without them has the defaults, the importer gives them to the terrain" )
    try
    {
        SLandscapeSpec spec;
        MakeTwoComponentSpec( spec );
        spec.inWorld = true;
        GUCEF::vector< UInt8 > plain;
        BuildLandscapePackage( spec, plain );
        CUnrealPackage plainPackage;
        ASSERT_TRUE( plainPackage.OpenMemory( &plain[ 0 ], (UInt32) plain.size(), "L_Test.umap" ) );
        CUnrealLandscapeReader reader;
        CUnrealLandscapeSection defaults;
        ASSERT_TRUE( reader.Read( plainPackage, 0, GUCEF_NULL, GUCEF_NULL, defaults ) );
        ASSERT_TRUE( defaults.castShadows && 0.0f == defaults.lod0ScreenSize && 0.0f == defaults.lod0Distribution && 0.0f == defaults.lodDistribution );

        spec.noDynamicShadow = true;
        spec.lod[ 0 ] = 1.25;
        spec.lod[ 1 ] = 2.5;
        spec.lod[ 2 ] = 3.5;
        GUCEF::vector< UInt8 > bytes;
        BuildLandscapePackage( spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "L_Test.umap" ) );
        CUnrealLandscapeSection section;
        ASSERT_TRUE( reader.Read( package, 0, GUCEF_NULL, GUCEF_NULL, section ) );
        ASSERT_TRUE( !section.castShadows && 1.25f == section.lod0ScreenSize && 2.5f == section.lod0Distribution && 3.5f == section.lodDistribution );

        ASSERT_TRUE( WriteWorkFile( "landscape_lod/Content/Maps/L_Test.umap", bytes ) );
        ASSETCONVERTER::TAssetImporterPtr importer;
        ASSERT_TRUE( ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) );
        ASSETCONVERTER::CAssetPackManifest manifest;
        manifest.id = "landscapelod";
        manifest.source = WorkVfsPath( "landscape_lod" );
        manifest.importer = "unreal";
        manifest.intermediate = WorkVfsPath( "landscape_lod_intermediate" );
        ASSETCONVERTER::CAssetPackContext context;
        ASSERT_TRUE( context.Open( manifest ) );
        ASSETCONVERTER::CAssetScene scene;
        ASSETCONVERTER::CConversionReport report;
        ASSERT_TRUE( importer->Import( WorkVfsPath( "landscape_lod/Content/Maps/L_Test.umap" ), context, scene, report ) );
        ASSERT_TRUE( 1 == scene.terrains.size() );
        if ( 1 != scene.terrains.size() )
            throw std::exception();
        ASSERT_TRUE( !scene.terrains[ 0 ].castShadows && 1.25f == scene.terrains[ 0 ].lod0ScreenSize && 2.5f == scene.terrains[ 0 ].lod0Distribution && 3.5f == scene.terrains[ 0 ].lodDistribution );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Landscape: the pan of the layer coordinates is the offset of the terrain layer: the coordinates of the runtime equal the coordinates of the material plus the pan at any rotation" )
    try
    {
        const Float32 pan[ 2 ] = { 0.25f, -0.5f };
        const Float32 repeatLength[ 2 ] = { 8.0f, 4.0f };
        const Float32 rotations[ 5 ] = { 0.0f, 0.5235988f, 1.5707964f, -0.7853982f, 3.1415927f };
        for ( UInt32 r=0; r<5; ++r )
        {
            Float32 offset[ 2 ] = { 0.0f, 0.0f };
            CUnrealLandscapeConverter::GetLayerOffset( pan, repeatLength, rotations[ r ], offset );
            const Float32 c = cosf( rotations[ r ] );
            const Float32 s = sinf( rotations[ r ] );
            const Float32 points[ 3 ][ 2 ] = { { 3.0f, 5.0f }, { 0.0f, 0.0f }, { -7.5f, 11.25f } };
            for ( UInt32 k=0; k<3; ++k )
            {
                // the runtime: rotate( position + offset, rotation ) / repeatLength; the material: rotate( position ) / repeatLength + pan
                const Float32 x = points[ k ][ 0 ] + offset[ 0 ];
                const Float32 z = points[ k ][ 1 ] + offset[ 1 ];
                const Float32 runtimeU = ( c * x - s * z ) / repeatLength[ 0 ];
                const Float32 runtimeV = ( s * x + c * z ) / repeatLength[ 1 ];
                const Float32 materialU = ( c * points[ k ][ 0 ] - s * points[ k ][ 1 ] ) / repeatLength[ 0 ] + pan[ 0 ];
                const Float32 materialV = ( s * points[ k ][ 0 ] + c * points[ k ][ 1 ] ) / repeatLength[ 1 ] + pan[ 1 ];
                ASSERT_TRUE( fabsf( runtimeU - materialU ) < 1.0e-4f && fabsf( runtimeV - materialV ) < 1.0e-4f );
            }
        }
        // no rotation: the pan in metres
        Float32 plain[ 2 ] = { 1.0f, 1.0f };
        CUnrealLandscapeConverter::GetLayerOffset( pan, repeatLength, 0.0f, plain );
        ASSERT_TRUE( fabsf( plain[ 0 ] - 2.0f ) < 1.0e-5f && fabsf( plain[ 1 ] + 2.0f ) < 1.0e-5f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

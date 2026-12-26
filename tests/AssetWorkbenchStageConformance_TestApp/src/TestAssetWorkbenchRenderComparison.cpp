/*
 *  AssetWorkbenchStageConformance_TestApp: Test application for what every stage backend of the asset workbench has to do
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

#include <math.h>
#include <algorithm>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefASSETSTORE.h"
#include "AssetConverterLib.h"
#include "AssetStoreConverterHook.h"

#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CAssetCapture.h"
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#include "AssetWorkbenchLib_CIWorkbenchStageBackend.h"
#include "AssetWorkbenchLib_CIStageModel.h"
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#include "AssetWorkbenchLib_CModelView.h"
#include "AssetWorkbenchLib_COrbitController.h"
#include "AssetWorkbenchLib_CStageLightRig.h"

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchConformanceHost.h"
#include "TestAssetWorkbenchRenderComparison.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 PictureSize = 256;
const char* const PluginGroup = "RenderComparisonCookers";
const char* const VfsArchiveName = "RenderComparisonData";
const UInt32 TargetCount = 2;
const char* const TargetNames[ TargetCount ] = { "ogre", "ogrenext" };
const char* const TargetAreas[ TargetCount ] = { "rcmp/cooked/gucef-ogre3d", "rcmp/cooked/gucef-ogrenext" };

/** A 4 x 4 PNG of the normal (0.71, 0, 0.71) */
const char* const TiltedNormalPng = "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAQAAAAECAIAAAAmkwkpAAAAEUlEQVR4nGO41XALjhiI4wAAlOEjQW3BU54AAAAASUVORK5CYII=";

/** A 4 x 4 PNG of the colour (220, 30, 30) */
const char* const RedPng = "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAQAAAAECAIAAAAmkwkpAAAAEElEQVR42mO4IycHRwzEcQDTIxGB/NE2PAAAAABJRU5ErkJggg==";

/** A glTF document of one mesh, its buffer embedded */
class CGltfModel
{
    public:

    CGltfModel( void ) : m_binary(), m_views(), m_accessors(), m_primitives(), m_materials(), m_materialCount( 0 ), m_accessorCount( 0 ) {}

    UInt32 AddMaterial( const CORE::CString& name, const CORE::CString& members )
    {
        if ( !m_materials.IsNULLOrEmpty() )
            m_materials += ",";
        m_materials += "{ \"name\": \"" + name + "\", \"doubleSided\": true, " + members + " }";
        return m_materialCount++;
    }

    void AddPrimitive( const GUCEF::vector< Float32 >& positions, const GUCEF::vector< Float32 >& normals, const GUCEF::vector< Float32 >& uvs,
                       const GUCEF::vector< UInt16 >& indices, UInt32 material, const CORE::CString& extras )
    {
        const UInt32 vertexCount = (UInt32) positions.size() / 3;
        const UInt32 position = AddAccessor( &positions[ 0 ], (UInt32) positions.size() * 4, 5126, vertexCount, "VEC3", Bounds( positions ) );
        const UInt32 normal = AddAccessor( &normals[ 0 ], (UInt32) normals.size() * 4, 5126, vertexCount, "VEC3", CORE::CString::Empty );
        const UInt32 uv = AddAccessor( &uvs[ 0 ], (UInt32) uvs.size() * 4, 5126, vertexCount, "VEC2", CORE::CString::Empty );
        const UInt32 index = AddAccessor( &indices[ 0 ], (UInt32) indices.size() * 2, 5123, (UInt32) indices.size(), "SCALAR", CORE::CString::Empty );
        if ( !m_primitives.IsNULLOrEmpty() )
            m_primitives += ",";
        m_primitives += "{ \"attributes\": { \"POSITION\": " + CORE::ToString( position ) + ", \"NORMAL\": " + CORE::ToString( normal ) +
                        ", \"TEXCOORD_0\": " + CORE::ToString( uv ) + " }, \"indices\": " + CORE::ToString( index ) +
                        ", \"material\": " + CORE::ToString( material ) + extras + " }";
    }

    /** A quad with the corners in counter clockwise order, its texture coordinates running with the first two edges */
    void AddQuad( const Float32 ( &corners )[ 4 ][ 3 ], const Float32 ( &normal )[ 3 ], UInt32 material, const CORE::CString& extras )
    {
        static const Float32 quadUvs[ 8 ] = { 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f };
        static const UInt16 quadIndices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
        GUCEF::vector< Float32 > positions;
        GUCEF::vector< Float32 > normals;
        for ( UInt32 v=0; v<4; ++v )
        {
            for ( UInt32 c=0; c<3; ++c )
            {
                positions.push_back( corners[ v ][ c ] );
                normals.push_back( normal[ c ] );
            }
        }
        AddPrimitive( positions, normals, GUCEF::vector< Float32 >( quadUvs, quadUvs + 8 ), GUCEF::vector< UInt16 >( quadIndices, quadIndices + 6 ), material, extras );
    }

    CORE::CString Build( const CORE::CString& nodeName, const CORE::CString& sceneExtras, const CORE::CString& images ) const
    {
        CORE::CString json = "{ \"asset\": { \"version\": \"2.0\" }, \"scene\": 0, \"scenes\": [ { \"nodes\": [ 0 ]" + sceneExtras + " } ],";
        json += " \"nodes\": [ { \"name\": \"" + nodeName + "\", \"mesh\": 0 } ], \"meshes\": [ { \"name\": \"" + nodeName + "\", \"primitives\": [ " + m_primitives + " ] } ],";
        json += " \"materials\": [ " + m_materials + " ],";
        if ( !images.IsNULLOrEmpty() )
            json += " \"images\": [ { \"name\": \"tilted\", \"uri\": \"" + images + "\" } ], \"textures\": [ { \"source\": 0 } ],";
        json += " \"accessors\": [ " + m_accessors + " ], \"bufferViews\": [ " + m_views + " ],";
        json += " \"buffers\": [ { \"byteLength\": " + CORE::ToString( m_binary.GetDataSize() ) + ", \"uri\": \"data:application/octet-stream;base64," +
                CORE::Base64Encode( m_binary.GetConstBufferPtr(), m_binary.GetDataSize() ) + "\" } ] }";
        return json;
    }

    private:

    static CORE::CString Bounds( const GUCEF::vector< Float32 >& positions )
    {
        Float32 low[ 3 ] = { positions[ 0 ], positions[ 1 ], positions[ 2 ] };
        Float32 high[ 3 ] = { positions[ 0 ], positions[ 1 ], positions[ 2 ] };
        for ( size_t i=0; i<positions.size(); ++i )
        {
            low[ i % 3 ] = positions[ i ] < low[ i % 3 ] ? positions[ i ] : low[ i % 3 ];
            high[ i % 3 ] = positions[ i ] > high[ i % 3 ] ? positions[ i ] : high[ i % 3 ];
        }
        return ", \"min\": [ " + CORE::ToString( low[ 0 ] ) + ", " + CORE::ToString( low[ 1 ] ) + ", " + CORE::ToString( low[ 2 ] ) +
               " ], \"max\": [ " + CORE::ToString( high[ 0 ] ) + ", " + CORE::ToString( high[ 1 ] ) + ", " + CORE::ToString( high[ 2 ] ) + " ]";
    }

    UInt32 AddAccessor( const void* data, UInt32 size, UInt32 componentType, UInt32 count, const char* type, const CORE::CString& bounds )
    {
        const UInt32 offset = m_binary.GetDataSize();
        m_binary.Append( data, size );
        static const UInt8 padding[ 4 ] = { 0, 0, 0, 0 };
        if ( 0 != size % 4 )
            m_binary.Append( padding, 4 - size % 4 );
        if ( !m_views.IsNULLOrEmpty() )
        {
            m_views += ",";
            m_accessors += ",";
        }
        m_views += "{ \"buffer\": 0, \"byteOffset\": " + CORE::ToString( offset ) + ", \"byteLength\": " + CORE::ToString( size ) + " }";
        m_accessors += "{ \"bufferView\": " + CORE::ToString( m_accessorCount ) + ", \"componentType\": " + CORE::ToString( componentType ) +
                       ", \"count\": " + CORE::ToString( count ) + ", \"type\": \"" + CORE::CString( type ) + "\"" + bounds + " }";
        return m_accessorCount++;
    }

    CORE::CDynamicBuffer m_binary;
    CORE::CString m_views;
    CORE::CString m_accessors;
    CORE::CString m_primitives;
    CORE::CString m_materials;
    UInt32 m_materialCount;
    UInt32 m_accessorCount;
};

const char* const White = "\"pbrMetallicRoughness\": { \"baseColorFactor\": [ 0.8, 0.8, 0.8, 1 ], \"metallicFactor\": 0, \"roughnessFactor\": 1 }";

/**
 *  Three panels facing +Z side by side: a plain one, one with a tilted normal map and one that only emits green
 */
CORE::CString
MakePanelsGltf( void )
{
    static const Float32 front[ 3 ] = { 0.0f, 0.0f, 1.0f };
    CGltfModel model;
    const UInt32 plain = model.AddMaterial( "PanelPlain", White );
    const UInt32 bumpy = model.AddMaterial( "PanelBumpy", CORE::CString( White ) + ", \"normalTexture\": { \"index\": 0 }" );
    const UInt32 glow = model.AddMaterial( "PanelGlow", "\"pbrMetallicRoughness\": { \"baseColorFactor\": [ 0, 0, 0, 1 ], \"metallicFactor\": 0, \"roughnessFactor\": 1 }, \"emissiveFactor\": [ 0, 1, 0 ]" );
    const UInt32 materials[ 3 ] = { plain, bumpy, glow };
    for ( UInt32 p=0; p<3; ++p )
    {
        const Float32 x = -1.2f + 1.2f * p;
        const Float32 corners[ 4 ][ 3 ] = { { x - 0.45f, -0.45f, 0.0f }, { x + 0.45f, -0.45f, 0.0f }, { x + 0.45f, 0.45f, 0.0f }, { x - 0.45f, 0.45f, 0.0f } };
        model.AddQuad( corners, front, materials[ p ], CORE::CString::Empty );
    }
    return model.Build( "Panels", CORE::CString::Empty, TiltedNormalPng );
}

/** A panel facing +Z that has its colour from a texture */
CORE::CString
MakePaintedGltf( void )
{
    static const Float32 front[ 3 ] = { 0.0f, 0.0f, 1.0f };
    static const Float32 corners[ 4 ][ 3 ] = { { -1.0f, -1.0f, 0.0f }, { 1.0f, -1.0f, 0.0f }, { 1.0f, 1.0f, 0.0f }, { -1.0f, 1.0f, 0.0f } };
    CGltfModel model;
    const UInt32 painted = model.AddMaterial( "PanelPainted", "\"pbrMetallicRoughness\": { \"baseColorTexture\": { \"index\": 0 }, \"metallicFactor\": 0, \"roughnessFactor\": 1 }" );
    model.AddQuad( corners, front, painted, CORE::CString::Empty );
    return model.Build( "Painted", CORE::CString::Empty, RedPng );
}

/**
 *  A floor and, when 'lid' is set, a square above its middle. The square belongs to the hidden face set "Cover", which is
 *  active (the square is hidden) when 'hidden' is set
 */
CORE::CString
MakeLidGltf( const CORE::CString& name, bool lid, bool hidden )
{
    static const Float32 up[ 3 ] = { 0.0f, 1.0f, 0.0f };
    CGltfModel model;
    const UInt32 floorMaterial = model.AddMaterial( name + "Floor", White );
    const Float32 floorCorners[ 4 ][ 3 ] = { { -3.0f, 0.0f, 3.0f }, { 3.0f, 0.0f, 3.0f }, { 3.0f, 0.0f, -3.0f }, { -3.0f, 0.0f, -3.0f } };
    model.AddQuad( floorCorners, up, floorMaterial, CORE::CString::Empty );
    CORE::CString sceneExtras;
    if ( lid )
    {
        const UInt32 lidMaterial = model.AddMaterial( name + "Lid", White );
        const Float32 lidCorners[ 4 ][ 3 ] = { { -0.5f, 1.0f, 0.5f }, { 0.5f, 1.0f, 0.5f }, { 0.5f, 1.0f, -0.5f }, { -0.5f, 1.0f, -0.5f } };
        model.AddQuad( lidCorners, up, lidMaterial, ", \"extras\": { \"gucefHiddenBy\": [ \"Cover\" ] }" );
        sceneExtras = CORE::CString( ", \"extras\": { \"gucefHiddenFaceSets\": [ { \"name\": \"Cover\", \"active\": " ) + ( hidden ? "true" : "false" ) + " } ] }";
    }
    return model.Build( name, sceneExtras, CORE::CString::Empty );
}

/** A sphere of radius 1 with more triangles than the pack needs for a chain of levels of detail */
CORE::CString
MakeBallGltf( void )
{
    const UInt32 rings = 48;
    const UInt32 segments = 64;
    GUCEF::vector< Float32 > positions;
    GUCEF::vector< Float32 > uvs;
    GUCEF::vector< UInt16 > indices;
    for ( UInt32 r=0; r<=rings; ++r )
    {
        const Float32 polar = 3.14159265f * r / rings;
        for ( UInt32 s=0; s<=segments; ++s )
        {
            const Float32 around = 6.2831853f * s / segments;
            positions.push_back( sinf( polar ) * cosf( around ) );
            positions.push_back( cosf( polar ) );
            positions.push_back( -sinf( polar ) * sinf( around ) );
            uvs.push_back( (Float32) s / segments );
            uvs.push_back( (Float32) r / rings );
        }
    }
    for ( UInt32 r=0; r<rings; ++r )
    {
        for ( UInt32 s=0; s<segments; ++s )
        {
            const UInt16 a = (UInt16) ( r * ( segments + 1 ) + s );
            const UInt16 b = (UInt16) ( a + segments + 1 );
            indices.push_back( a ); indices.push_back( b ); indices.push_back( (UInt16) ( a + 1 ) );
            indices.push_back( (UInt16) ( a + 1 ) ); indices.push_back( b ); indices.push_back( (UInt16) ( b + 1 ) );
        }
    }
    CGltfModel model;
    const UInt32 material = model.AddMaterial( "BallSkin", White );
    model.AddPrimitive( positions, positions, uvs, indices, material, CORE::CString::Empty );
    return model.Build( "Ball", CORE::CString::Empty, CORE::CString::Empty );
}

bool
LoadCooker( const CORE::CString& name )
{
    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString first = "$MODULEDIR$/" + name + "_d";
    const CORE::CString second = "$MODULEDIR$/" + name;
    #else
    const CORE::CString first = "$MODULEDIR$/" + name;
    const CORE::CString second = "$MODULEDIR$/" + name + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( first, PluginGroup, true ) || pluginControl.AddPluginFromDir( second, PluginGroup, true );
}

const char* const Models[] = { "Panels", "Covered", "Uncovered", "Bare", "Ball", "Painted" };
const UInt32 ModelCount = 6;

/** Cooks the models of the comparison with the cookers of both lines into rcmp/cooked/<area>/rcmp */
bool
CookModels( const CORE::CString& dir, CORE::CString& problem )
{
    ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    ASSETCONVERTER::TAssetCookerPtr cooker;
    LoadCooker( "assetpluginGLTF" );
    if ( !registry.TryGetCooker( "ogre", cooker ) )
        LoadCooker( "assetcookerOGRE" );
    if ( !registry.TryGetCooker( "ogrenext", cooker ) )
        LoadCooker( "assetcookerOGRENEXT" );
    if ( !registry.TryGetCooker( "ogre", cooker ) || !registry.TryGetCooker( "ogrenext", cooker ) )
    {
        problem = "the cookers of both lines are not there";
        return false;
    }
    cooker.Unlink();

    const CORE::CString texts[ ModelCount ] = { MakePanelsGltf(), MakeLidGltf( "Covered", true, true ), MakeLidGltf( "Uncovered", true, false ),
                                                MakeLidGltf( "Bare", false, false ), MakeBallGltf(), MakePaintedGltf() };
    CORE::CreateDirs( dir + "/src/Models" );
    ASSETSTORE::TAssetRecordVector assets;
    for ( UInt32 m=0; m<ModelCount; ++m )
    {
        const CORE::CString model( Models[ m ] );
        if ( !WriteTestFile( dir + "/src/Models/" + model + ".gltf", texts[ m ] ) )
        {
            problem = "a model cannot be written";
            return false;
        }
        ASSETSTORE::CAssetRecord asset;
        asset.m_assetId = "asCompare" + model;
        asset.m_packId = "rcmp";
        asset.m_name = model;
        asset.m_kind = "static-model";
        asset.m_sourceFormat = "gltf";
        asset.m_originalPath = "Models/" + model + ".gltf";
        assets.push_back( asset );
    }
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( dir, VfsArchiveName, true, false, "rcmp" ) )
    {
        problem = "the folder cannot be mounted";
        return false;
    }

    ASSETSTORECONVERTER::CPipelineConverterHook hook;
    ASSETSTORECONVERTER::CConverterHookSettings settings = hook.GetSettings();
    settings.cookTargets.push_back( "ogre" );
    settings.cookTargets.push_back( "ogrenext" );
    hook.SetSettings( settings );
    ASSETSTORE::CAssetConversionRequest request;
    request.pack.m_packId = "rcmp";
    request.pack.m_sourceId = "disk";
    request.pack.m_title = "Render comparison";
    request.pack.m_licence.m_licenceClass = "attribution";
    request.pack.m_licence.m_name = "CC BY 4.0";
    request.sourceVfsPath = "rcmp/src";
    request.convertedVfsFolder = "rcmp/intermediate";
    request.convertedPathPrefix = "intermediate";
    request.cookedVfsFolder = CORE::CString( TargetAreas[ 0 ] ) + "/rcmp";
    request.cookedPathPrefix = "gucef-ogre3d";
    request.cookedResourcePath = "rcmp";
    request.targetEntries.push_back( ASSETSTORE::CAssetConversionTargetEntry( "ogre", request.cookedVfsFolder, "gucef-ogre3d", "rcmp" ) );
    request.targetEntries.push_back( ASSETSTORE::CAssetConversionTargetEntry( "ogrenext", CORE::CString( TargetAreas[ 1 ] ) + "/rcmp", "gucef-ogrenext", "rcmp" ) );
    ASSETSTORE::CAssetConversionOutcome outcome;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != hook.ConvertPack( request, assets, outcome ) || 0 != outcome.record.failedCount )
    {
        problem = "the conversion failed: " + outcome.message;
        return false;
    }
    return true;
}

/** One cooked model on a stage of one line, drawn into a picture */
class CComparisonStage
{
    public:

    CComparisonStage( UInt32 target )
        : m_capture( GUCEF_NULL ), m_view( GUCEF_NULL ), m_group( CORE::CString( "RenderComparison" ) + TargetNames[ target ] ), m_target( target ) {}

    ~CComparisonStage()
    {
        if ( GUCEF_NULL != m_view )
            m_view->Unload();
        GUCEF_DELETE m_view;
        GUCEF_DELETE m_capture;
    }

    bool Open( CORE::CString& problem )
    {
        if ( !SetTestTarget( TargetNames[ m_target ] ) || GetMainTestWindow().IsNULL() )
        {
            problem = CORE::CString( "no window of the target " ) + TargetNames[ m_target ];
            return false;
        }
        m_capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetTestBackend() );
        if ( !m_capture->Initialize( PictureSize ) )
        {
            problem = "the stage cannot be made";
            return false;
        }
        CIStageResourceLocations& locations = GetTestBackend().GetResourceLocations();
        if ( !locations.AddLocation( m_group, TargetAreas[ m_target ], true ) || !locations.InitialiseGroup( m_group ) )
        {
            problem = "the cooked area cannot be a resource location";
            return false;
        }
        CIWorkbenchStage& stage = m_capture->GetStage();
        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        stage.SetBackgroundColour( 0.0f, 0.0f, 1.0f, 1.0f );
        m_view = GUCEF_NEW CModelView( stage );
        return true;
    }

    bool Show( const CORE::CString& model )
    {
        m_view->Unload();
        return m_view->LoadMesh( m_group, "rcmp/Models/" + model + "/" + model + ".mesh" );
    }

    void SetLights( const CStageLightRig& rig ) { m_capture->GetStage().SetLightRig( rig ); }

    void Look( Float32 pitch, Float32 distance )
    {
        COrbitController controller;
        controller.SetAspectRatio( 1.0f );
        controller.SetBounds( COrbitController::SVector3(), 1.6f );
        controller.SetAngles( 0.0f, pitch );
        controller.SetDistance( distance );
        m_capture->GetStage().ApplyController( controller );
    }

    bool Draw( IMAGE::TPixelMapPtr& pixels ) { return m_capture->RenderStage( pixels ) && !pixels.IsNULL(); }

    CModelView& GetView( void ) { return *m_view; }
    CIWorkbenchStage& GetStage( void ) { return m_capture->GetStage(); }

    private:

    CComparisonStage( const CComparisonStage& src );
    CComparisonStage& operator=( const CComparisonStage& src );

    CAssetCapture* m_capture;
    CModelView* m_view;
    CORE::CString m_group;
    UInt32 m_target;
};

/** A rig of one directional light from the side of the azimuth, or of no light and no ambient colour for an intensity of 0 */
CStageLightRig
MakeRig( Float32 azimuth, Float32 elevation, Float32 intensity, bool shadows )
{
    CStageLightRig rig;
    rig.name = "Render comparison";
    rig.ambient[ 0 ] = rig.ambient[ 1 ] = rig.ambient[ 2 ] = intensity > 0.0f ? 0.1f : 0.0f;
    rig.shadows = shadows;
    rig.shadowMapSize = 2048;
    if ( intensity > 0.0f )
    {
        SStageLight light;
        light.name = "Sun";
        light.space = SStageLight::LIGHTSPACE_WORLD;
        light.azimuthDegrees = azimuth;
        light.elevationDegrees = elevation;
        light.intensity = intensity;
        light.specularFactor = 0.0f;
        light.castShadows = shadows;
        rig.AddLight( light );
    }
    return rig;
}

UInt32
Brightness( const UInt8* rgba )
{
    return ( (UInt32) rgba[ 0 ] + rgba[ 1 ] + rgba[ 2 ] ) / 3;
}

/** The light that a shown brightness stands for */
Float32
LinearBrightness( const UInt8* rgba )
{
    return ( MATH::SrgbToLinear( rgba[ 0 ] / 255.0f ) + MATH::SrgbToLinear( rgba[ 1 ] / 255.0f ) + MATH::SrgbToLinear( rgba[ 2 ] / 255.0f ) ) / 3.0f;
}

/** The colours in the middle of the three panels: the runs of the middle row that are not the blue of the background */
bool
ReadPanels( const IMAGE::TPixelMapPtr& pixels, UInt8 ( &colours )[ 3 ][ 4 ] )
{
    const Int32 row = (Int32) pixels->GetHeightInPixels() / 2;
    UInt32 found = 0;
    Int32 start = -1;
    for ( Int32 x=0; x<=(Int32) pixels->GetWidthInPixels(); ++x )
    {
        UInt8 rgba[ 4 ] = { 0, 0, 255, 255 };
        if ( x < (Int32) pixels->GetWidthInPixels() )
            GetPixel( pixels, x, row, rgba );
        const bool background = rgba[ 2 ] > 240 && rgba[ 0 ] < 15 && rgba[ 1 ] < 15;
        if ( !background && start < 0 )
            start = x;
        if ( background && start >= 0 )
        {
            if ( x - start > 8 )
            {
                if ( found >= 3 )
                    return false;
                GetPixel( pixels, ( start + x ) / 2, row, colours[ found++ ] );
            }
            start = -1;
        }
    }
    return 3 == found;
}

/** The number of pixels that are darker in 'picture' than in 'reference' by more than 30 levels */
UInt32
CountDarker( const IMAGE::TPixelMapPtr& reference, const IMAGE::TPixelMapPtr& picture )
{
    UInt32 darker = 0;
    for ( UInt32 y=0; y<reference->GetHeightInPixels(); ++y )
    {
        for ( UInt32 x=0; x<reference->GetWidthInPixels(); ++x )
        {
            UInt8 a[ 4 ], b[ 4 ];
            GetPixel( reference, (Int32) x, (Int32) y, a );
            GetPixel( picture, (Int32) x, (Int32) y, b );
            if ( Brightness( b ) + 30 < Brightness( a ) )
                ++darker;
        }
    }
    return darker;
}

/** Why the cases cannot run; empty when they can */
CORE::CString
GetComparisonSkipReason( void )
{
    CORE::CString::StringVector targets;
    GetRegisteredTestTargets( targets );
    for ( UInt32 t=0; t<TargetCount; ++t )
    {
        CORE::CString problem;
        if ( targets.end() == std::find( targets.begin(), targets.end(), CORE::CString( TargetNames[ t ] ) ) )
            return CORE::CString( "no stage backend of the target " ) + TargetNames[ t ];
        if ( !IsTestTargetUsableForStage( TargetNames[ t ], problem ) )
            return problem;
        if ( !SetTestTarget( TargetNames[ t ] ) || GetMainTestWindow().IsNULL() )
            return GetNoWindowReason();
    }
    return CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchRenderComparisonTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.RenderComparison" );

    const CORE::CString skip = GetComparisonSkipReason();
    bool cooked = false;

    GUCEF_TESTFW_TESTCASE( "Render comparison: the models of the comparison are cooked by the cookers of both lines" )
    try
    {
        if ( !skip.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( skip.C_String() );
        CORE::CString problem;
        cooked = CookModels( MakeCleanTestDir( "rcmp" ), problem );
        if ( !cooked )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "RenderComparison: " << problem );
        ASSERT_TRUE( cooked );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render comparison: in a window of each line a tilted normal map turns its panel towards or away from the light and an emissive panel shows its colour without light, the same way in both" )
    try
    {
        if ( !skip.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( skip.C_String() );
        ASSERT_TRUE( cooked );
        Int32 turn[ TargetCount ] = { 0, 0 };
        for ( UInt32 t=0; t<TargetCount && cooked; ++t )
        {
            CComparisonStage stage( t );
            CORE::CString problem;
            ASSERT_TRUE( stage.Open( problem ) && stage.Show( "Panels" ) );
            stage.Look( 0.0f, 5.0f );
            Int32 difference[ 2 ] = { 0, 0 };
            for ( UInt32 side=0; side<2; ++side )
            {
                stage.SetLights( MakeRig( 0 == side ? 60.0f : -60.0f, 0.0f, 1.0f, false ) );
                IMAGE::TPixelMapPtr pixels;
                UInt8 panels[ 3 ][ 4 ];
                ASSERT_TRUE( stage.Draw( pixels ) && ReadPanels( pixels, panels ) );
                difference[ side ] = (Int32) Brightness( panels[ 1 ] ) - (Int32) Brightness( panels[ 0 ] );
                GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "RenderComparison: " << TargetNames[ t ] << " light side " << side << ": plain " << Brightness( panels[ 0 ] ) << ", normal mapped " << Brightness( panels[ 1 ] ) );
            }
            turn[ t ] = difference[ 0 ] - difference[ 1 ];
            ASSERT_TRUE( turn[ t ] > 40 || turn[ t ] < -40 );

            stage.SetLights( MakeRig( 0.0f, 0.0f, 0.0f, false ) );
            IMAGE::TPixelMapPtr dark;
            UInt8 panels[ 3 ][ 4 ] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
            ASSERT_TRUE( stage.Draw( dark ) && ReadPanels( dark, panels ) );
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "RenderComparison: " << TargetNames[ t ] << " without light: plain " << Brightness( panels[ 0 ] ) <<
                       ", emissive " << (UInt32) panels[ 2 ][ 0 ] << " " << (UInt32) panels[ 2 ][ 1 ] << " " << (UInt32) panels[ 2 ][ 2 ] );
            ASSERT_TRUE( Brightness( panels[ 0 ] ) < 30 && panels[ 2 ][ 1 ] > 180 && panels[ 2 ][ 0 ] < 60 && panels[ 2 ][ 2 ] < 60 );
        }
        ASSERT_TRUE( ( turn[ 0 ] > 0 ) == ( turn[ 1 ] > 0 ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render comparison: a plain panel has the brightness that its base colour and the light give, in a window of each line, under a light and under ambient light" )
    try
    {
        if ( !skip.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( skip.C_String() );
        ASSERT_TRUE( cooked );
        // what a surface of roughness 1 that is seen and lit from the front reflects of its base colour: all of it with the diffuse
        // term of Lambert on the 1.x line, 1 / 1.51 with the renormalised one of Disney on the OgreNext line
        const Float32 diffuse[ TargetCount ] = { 1.0f, 1.0f / 1.51f };
        const Float32 baseColour = 0.8f;
        for ( UInt32 t=0; t<TargetCount && cooked; ++t )
        {
            CComparisonStage stage( t );
            CORE::CString problem;
            ASSERT_TRUE( stage.Open( problem ) && stage.Show( "Panels" ) );
            stage.Look( 0.0f, 5.0f );
            static const Float32 azimuths[ 2 ] = { 0.0f, 60.0f };
            for ( UInt32 a=0; a<2; ++a )
            {
                CStageLightRig rig = MakeRig( azimuths[ a ], 0.0f, 0.6f, false );
                rig.ambient[ 0 ] = rig.ambient[ 1 ] = rig.ambient[ 2 ] = 0.0f;
                stage.SetLights( rig );
                IMAGE::TPixelMapPtr pixels;
                UInt8 panels[ 3 ][ 4 ] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
                ASSERT_TRUE( stage.Draw( pixels ) && ReadPanels( pixels, panels ) );
                const Float32 expected = baseColour * 0.6f * cosf( azimuths[ a ] * 3.14159265f / 180.0f ) * diffuse[ t ];
                GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "RenderComparison: " << TargetNames[ t ] << " plain panel under a light at " << azimuths[ a ] << " degrees: " << LinearBrightness( panels[ 0 ] ) << ", expected " << expected );
                ASSERT_TRUE( LinearBrightness( panels[ 0 ] ) > expected * 0.88f && LinearBrightness( panels[ 0 ] ) < expected * 1.12f );
            }
            CStageLightRig ambient = MakeRig( 0.0f, 0.0f, 0.0f, false );
            ambient.ambient[ 0 ] = ambient.ambient[ 1 ] = ambient.ambient[ 2 ] = 0.5f;
            stage.SetLights( ambient );
            IMAGE::TPixelMapPtr pixels;
            UInt8 panels[ 3 ][ 4 ] = { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
            ASSERT_TRUE( stage.Draw( pixels ) && ReadPanels( pixels, panels ) );
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "RenderComparison: " << TargetNames[ t ] << " plain panel under ambient light: " << LinearBrightness( panels[ 0 ] ) << ", expected " << baseColour * 0.5f );
            ASSERT_TRUE( LinearBrightness( panels[ 0 ] ) > baseColour * 0.5f * 0.85f && LinearBrightness( panels[ 0 ] ) < baseColour * 0.5f * 1.15f );
        }
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render comparison: the first picture of a textured panel on a stage that no light rig was set on has the texture and the light of the studio rig, in a window of each line" )
    try
    {
        if ( !skip.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( skip.C_String() );
        ASSERT_TRUE( cooked );
        for ( UInt32 t=0; t<TargetCount && cooked; ++t )
        {
            CComparisonStage stage( t );
            CORE::CString problem;
            ASSERT_TRUE( stage.Open( problem ) && stage.Show( "Painted" ) );
            ASSERT_TRUE( CStageLightRig::GetSeededRigName( 0 ) == stage.GetStage().GetLightRig().name );
            ASSERT_TRUE( fabsf( stage.GetStage().GetGridUnit() - 0.2f ) < 1.0e-6f );
            const SMeshStatistics& statistics = stage.GetView().GetStatistics();
            ASSERT_TRUE( 1 == statistics.textureCount && statistics.textureMemory >= 16 );
            stage.Look( 0.0f, 5.0f );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( stage.Draw( pixels ) );
            UInt8 middle[ 4 ] = { 0, 0, 0, 0 };
            GetPixel( pixels, (Int32) PictureSize / 2, (Int32) PictureSize / 2, middle );
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "RenderComparison: " << TargetNames[ t ] << " first picture of the textured panel: " << (UInt32) middle[ 0 ] << ", " << (UInt32) middle[ 1 ] << ", " << (UInt32) middle[ 2 ] );
            // the texture under the ambient light of the rig alone has a red of 106
            ASSERT_TRUE( middle[ 0 ] > 160 && middle[ 1 ] < 80 && middle[ 2 ] < 80 );
        }
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render comparison: the faces of a hidden face set that is active are not drawn and cast no shadow, in a window of each line" )
    try
    {
        if ( !skip.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( skip.C_String() );
        ASSERT_TRUE( cooked );
        for ( UInt32 t=0; t<TargetCount && cooked; ++t )
        {
            CComparisonStage stage( t );
            CORE::CString problem;
            ASSERT_TRUE( stage.Open( problem ) );
            stage.SetLights( MakeRig( 90.0f, 45.0f, 1.0f, true ) );
            stage.Look( 1.4f, 8.0f );
            IMAGE::TPixelMapPtr pictures[ 3 ];
            const char* const shown[ 3 ] = { "Bare", "Covered", "Uncovered" };
            for ( UInt32 m=0; m<3; ++m )
            {
                ASSERT_TRUE( stage.Show( shown[ m ] ) );
                stage.Look( 1.4f, 8.0f );
                ASSERT_TRUE( stage.Draw( pictures[ m ] ) );
                ASSERT_TRUE( stage.GetStage().AreShadowsActive() );
            }
            const UInt32 hidden = CountDarker( pictures[ 0 ], pictures[ 1 ] );
            const UInt32 worn = CountDarker( pictures[ 0 ], pictures[ 2 ] );
            GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "RenderComparison: " << TargetNames[ t ] << " pixels darker than the bare floor: hidden set " << hidden << ", lid " << worn );
            ASSERT_TRUE( worn > 200 );
            ASSERT_TRUE( hidden < 50 );
        }
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Render comparison: the generated levels of detail of a mesh are as many on both lines and change at the same camera distances" )
    try
    {
        if ( !skip.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( skip.C_String() );
        ASSERT_TRUE( cooked );
        const UInt32 steps = 60;
        UInt32 levelCount[ TargetCount ] = { 0, 0 };
        GUCEF::vector< Float32 > switches[ TargetCount ];
        for ( UInt32 t=0; t<TargetCount && cooked; ++t )
        {
            CComparisonStage stage( t );
            CORE::CString problem;
            ASSERT_TRUE( stage.Open( problem ) && stage.Show( "Ball" ) );
            stage.SetLights( MakeRig( 0.0f, 30.0f, 1.0f, false ) );
            levelCount[ t ] = stage.GetView().GetStageModel().GetLodLevelCount();
            UInt32 level = 0;
            Float32 distance = 2.0f;
            for ( UInt32 s=0; s<steps; ++s, distance *= 1.1f )
            {
                stage.Look( 0.0f, distance );
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( stage.Draw( pixels ) );
                const UInt32 now = stage.GetView().GetStageModel().GetCurrentLod();
                while ( level < now )
                {
                    ++level;
                    switches[ t ].push_back( distance );
                    GUCEF_LOG( CORE::LOGLEVEL_IMPORTANT, "RenderComparison: " << TargetNames[ t ] << " level " << level << " of " << levelCount[ t ] << " from distance " << distance );
                }
            }
            ASSERT_TRUE( levelCount[ t ] >= 2 && !switches[ t ].empty() );
        }
        ASSERT_TRUE( levelCount[ 0 ] == levelCount[ 1 ] && switches[ 0 ].size() == switches[ 1 ].size() );
        for ( size_t i=0; i<switches[ 0 ].size() && i<switches[ 1 ].size(); ++i )
        {
            // one step of the distances either way
            ASSERT_TRUE( switches[ 0 ][ i ] <= switches[ 1 ][ i ] * 1.11f && switches[ 1 ][ i ] <= switches[ 0 ][ i ] * 1.11f );
        }
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    for ( UInt32 t=0; t<TargetCount && skip.IsNULLOrEmpty(); ++t )
        if ( SetTestTarget( TargetNames[ t ] ) )
            GetTestBackend().GetResourceLocations().RemoveGroup( CORE::CString( "RenderComparison" ) + TargetNames[ t ] );
    VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( VfsArchiveName );
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( PluginGroup );
}

/*-------------------------------------------------------------------------*/

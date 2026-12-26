/*
 *  assetpluginUNITY: converts a Terrain component and a TerrainData asset of Unity into terrains, grass types, detail layers and tree batches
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

#ifndef GUCEF_MATH_H
#include "gucefMATH.h"
#define GUCEF_MATH_H
#endif /* GUCEF_MATH_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_IMAGE_CPIXELMAP_H
#include "gucefIMAGE_CPixelMap.h"
#define GUCEF_IMAGE_CPIXELMAP_H
#endif /* GUCEF_IMAGE_CPIXELMAP_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATAREADER_H
#include "assetpluginUNITY_CUnityTerrainDataReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATAREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYTERRAINDATAREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#include "assetpluginUNITY_CUnityYamlReader.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYYAMLREADER_H ? */

#include "assetpluginUNITY_CUnityTerrainConverter.h"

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

using ASSETCONVERTER::CAssetTerrain;
using ASSETCONVERTER::CAssetTerrainLayer;
using ASSETCONVERTER::CAssetTerrainDetailLayer;

const Int32 ClassTerrainData = 156;
const Int64 TerrainDataMainObjectId = 15600000;
const Int32 ClassTreeComponent = 193;
const Int32 ClassTransform = 4;
const Int32 ClassTerrainLayer = 1953259897;
const Float32 MaxHeightSample = 32766.0f;

/** A file name made from a name: letters, digits, '-' and '_' stay, the rest becomes '_' */
CORE::CString
SafeName( const CORE::CString& text, const char* fallback )
{GUCEF_TRACE;

    const char* source = text.C_String();
    const UInt32 byteCount = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    CORE::CString out;
    for ( UInt32 i=0; i<byteCount; ++i )
    {
        const char c = source[ i ];
        const bool ok = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '_' == c;
        out += ok ? c : '_';
    }
    return out.IsNULLOrEmpty() ? CORE::CString( fallback ) : out;
}

/** Writes an 8 bit single channel picture as PNG; false when it cannot be stored */
bool
StoreGreyPng( const CORE::CString& path, const GUCEF::vector< UInt8 >& grey, UInt32 columns, UInt32 rows )
{GUCEF_TRACE;

    if ( 0 == columns || 0 == rows || grey.size() != (size_t) columns * rows )
        return false;
    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, columns, rows, IMAGE::PSF_SINGLE_CHANNEL_GRAYSCALE, GUCEF::DATATYPE_UINT8 ) );
    memcpy( picture->GetDataPtr(), &grey[ 0 ], grey.size() );
    return ASSETCONVERTER::CTextureBaker::SavePng( path, *picture );
}

/** A name that no terrain of the scene has: the name, or the name with _2, _3, ... */
CORE::CString
UniqueTerrainName( const ASSETCONVERTER::CAssetScene& scene, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CString candidate = name;
    UInt32 suffix = 1;
    for ( ;; )
    {
        bool taken = false;
        for ( size_t t=0; t<scene.m_terrains.size() && !taken; ++t )
            taken = scene.m_terrains[ t ].name == candidate;
        if ( !taken )
            return candidate;
        candidate = name + "_" + CORE::UInt32ToString( ++suffix );
    }
}

/** The transform of the node in the scene, from the chain of its parents */
MATH::TFloat32Transform3D
GetWorldTransform( const ASSETCONVERTER::CAssetScene& scene, UInt32 node )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > chain;
    Int32 current = (Int32) node;
    while ( current >= 0 && chain.size() <= scene.m_nodes.size() )
    {
        chain.push_back( (UInt32) current );
        current = scene.m_nodes[ current ].parent;
    }
    MATH::TFloat32Transform3D world;
    for ( size_t c=chain.size(); c>0; --c )
        world = MATH::TFloat32Transform3D::Combine( world, scene.m_nodes[ chain[ c - 1 ] ].transform );
    return world;
}

/** Copies the members of a mapping that are values into the attributes of a node */
void
CopyAttributes( const CORE::CDataNode& mapping, CORE::CDataNode& target )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<mapping.GetAttCount(); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = mapping.GetAttribute( a );
        if ( GUCEF_NULL != attribute )
            target.SetAttribute( attribute->first, attribute->second.AsString() );
    }
    CORE::CDataNode::const_iterator i = mapping.ConstBegin();
    while ( i != mapping.ConstEnd() )
    {
        target.AddChild( *(*i) );
        ++i;
    }
}

void
SetColour( CORE::CDataNode& extras, const char* name, const Float32 colour[ 4 ] )
{GUCEF_TRACE;

    CORE::CDataNode* node = extras.AddChild( name, GUCEF_DATATYPE_OBJECT );
    node->SetAttribute( "r", colour[ 0 ] );
    node->SetAttribute( "g", colour[ 1 ] );
    node->SetAttribute( "b", colour[ 2 ] );
    node->SetAttribute( "a", colour[ 3 ] );
}

/** The scale of the root of a prefab, 1 when it cannot be found */
void
GetRootScale( CUnityProject& project, const CORE::CString& prefabPath, Float32 scale[ 3 ] )
{GUCEF_TRACE;

    scale[ 0 ] = scale[ 1 ] = scale[ 2 ] = 1.0f;
    if ( "prefab" != ASSETCONVERTER::CVfsPaths::ExtensionOf( prefabPath ) )
        return;
    const CUnityYamlFile* file = project.GetYaml( prefabPath );
    if ( GUCEF_NULL == file )
        return;
    for ( UInt32 d=0; d<file->GetDocumentCount(); ++d )
    {
        const CUnityYamlDocument& document = file->GetDocument( d );
        if ( ClassTransform != document.classId || document.stripped )
            continue;
        if ( !CUnityReference::Get( document.body, "m_Father" ).IsNull() )
            continue;
        CUnityYamlReader::GetComponents( document.body, "m_LocalScale", "xyz", scale );
        return;
    }
}

}

/**
 *  The values of a Terrain component, with the defaults of a Terrain that is made without one: the settings of the
 *  distances, the quality and the shadows. The distances are metres.
 */
class CUnityTerrainConverter::CSettings
{
    public:

    Float32 treeDistance;
    Float32 treeBillboardDistance;
    Float32 treeCrossFadeLength;
    Int32 treeMaximumFullLodCount;
    Float32 detailObjectDistance;
    Float32 detailObjectDensity;
    Float32 heightmapPixelError;
    Float32 splatMapDistance;
    Int32 shadowCastingMode;
    bool drawHeightmap;
    bool drawTreesAndFoliage;

    CSettings( void )
        : treeDistance( 5000.0f ), treeBillboardDistance( 50.0f ), treeCrossFadeLength( 5.0f ), treeMaximumFullLodCount( 50 ), detailObjectDistance( 80.0f )
        , detailObjectDensity( 1.0f ), heightmapPixelError( 5.0f ), splatMapDistance( 1000.0f ), shadowCastingMode( 2 ), drawHeightmap( true ), drawTreesAndFoliage( true )
    {GUCEF_TRACE;
    }

    void Read( const CORE::CDataNode& terrain )
    {GUCEF_TRACE;

        treeDistance = CUnityYamlReader::GetFloat( terrain, "m_TreeDistance", treeDistance );
        treeBillboardDistance = CUnityYamlReader::GetFloat( terrain, "m_TreeBillboardDistance", treeBillboardDistance );
        treeCrossFadeLength = CUnityYamlReader::GetFloat( terrain, "m_TreeCrossFadeLength", treeCrossFadeLength );
        treeMaximumFullLodCount = CUnityYamlReader::GetInt32( terrain, "m_TreeMaximumFullLODCount", treeMaximumFullLodCount );
        detailObjectDistance = CUnityYamlReader::GetFloat( terrain, "m_DetailObjectDistance", detailObjectDistance );
        detailObjectDensity = CUnityYamlReader::GetFloat( terrain, "m_DetailObjectDensity", detailObjectDensity );
        heightmapPixelError = CUnityYamlReader::GetFloat( terrain, "m_HeightmapPixelError", heightmapPixelError );
        splatMapDistance = CUnityYamlReader::GetFloat( terrain, "m_SplatMapDistance", splatMapDistance );
        shadowCastingMode = CUnityYamlReader::GetInt32( terrain, "m_ShadowCastingMode", shadowCastingMode );
        drawHeightmap = CUnityYamlReader::GetBool( terrain, "m_DrawHeightmap", drawHeightmap );
        drawTreesAndFoliage = CUnityYamlReader::GetBool( terrain, "m_DrawTreesAndFoliage", drawTreesAndFoliage );
    }

    void Write( CORE::CDataNode& extras ) const
    {GUCEF_TRACE;

        CORE::CDataNode* node = extras.AddChild( "terrainSettings", GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "treeDistance", treeDistance );
        node->SetAttribute( "treeBillboardDistance", treeBillboardDistance );
        node->SetAttribute( "treeCrossFadeLength", treeCrossFadeLength );
        node->SetAttribute( "treeMaximumFullLODCount", treeMaximumFullLodCount );
        node->SetAttribute( "detailObjectDistance", detailObjectDistance );
        node->SetAttribute( "detailObjectDensity", detailObjectDensity );
        node->SetAttribute( "heightmapPixelError", heightmapPixelError );
        node->SetAttribute( "splatMapDistance", splatMapDistance );
        node->SetAttribute( "shadowCastingMode", shadowCastingMode );
        node->SetAttribute( "drawHeightmap", drawHeightmap );
        node->SetAttribute( "drawTreesAndFoliage", drawTreesAndFoliage );
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CUnityTerrainConverter::GetFolder( ASSETCONVERTER::CAssetPackContext& context, const CORE::CString& assetVfsPath )
{GUCEF_TRACE;

    const CORE::CString intermediate = context.GetManifest().GetIntermediatePath();
    if ( intermediate.IsNULLOrEmpty() )
        return CORE::CString::Empty;
    return ASSETCONVERTER::CVfsPaths::Join( intermediate, "embedded/" + SafeName( ASSETCONVERTER::CVfsPaths::StemOf( assetVfsPath ), "terrain" ) + "/terrain" );
}

/*-------------------------------------------------------------------------*/

bool
CUnityTerrainConverter::IsTerrainDataAsset( CUnityProject& project, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    if ( "asset" != ASSETCONVERTER::CVfsPaths::ExtensionOf( vfsPath ) )
        return false;
    const CUnityMeta* meta = project.GetMeta( vfsPath );
    if ( GUCEF_NULL != meta && 0 != meta->mainObjectFileId )
        return TerrainDataMainObjectId == meta->mainObjectFileId;
    const CUnityYamlFile* file = project.GetYaml( vfsPath );
    return GUCEF_NULL != file && file->GetDocumentCount() > 0 && ClassTerrainData == file->GetDocument( 0 ).classId;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityTerrainConverter::AddTerrain( CUnityProject& project, CUnityMaterialReader& materials, const CORE::CDataNode& terrain, const CUnityYamlFile& owner,
                                    const CORE::CString& ownerPath, UInt32 node, const CORE::CString& folder )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = project.GetScene();
    const CORE::CString subject = project.Describe( ownerPath ) + ", terrain " + scene.m_nodes[ node ].name;
    if ( folder.IsNULLOrEmpty() )
    {
        project.GetReport().AddError( CUnityProject::SourceName, subject, "the terrain needs an intermediate folder for its height and weight files" );
        return -1;
    }

    // the TerrainData: an object of this file, or an asset of the package
    const CUnityReference reference = CUnityReference::Get( terrain, "m_TerrainData" );
    if ( reference.IsNull() )
    {
        project.GetReport().AddError( CUnityProject::SourceName, subject, "the Terrain has no TerrainData" );
        return -1;
    }
    const CUnityYamlFile* file = &owner;
    CORE::CString dataPath = ownerPath;
    Int64 fileId = reference.fileId;
    if ( !reference.IsLocal() )
    {
        if ( !project.ResolveGuid( reference.guid, dataPath ) )
        {
            project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindDependsOn, reference.guid );
            project.GetReport().AddError( CUnityProject::SourceName, subject, "the TerrainData " + reference.ToString() + " is not in the package" );
            return -1;
        }
        file = project.GetYaml( dataPath );
        if ( GUCEF_NULL == file )
        {
            project.GetReport().AddError( CUnityProject::SourceName, subject, "the TerrainData file " + project.Describe( dataPath ) + " cannot be read" );
            return -1;
        }
        project.AddDependency( dataPath );
        project.AddReference( ASSETCONVERTER::CAssetReference::KindDependsOn, dataPath, reference.guid );
    }
    CUnityTerrainData data;
    CORE::CString::StringVector notes;
    CORE::CString problem;
    if ( !CUnityTerrainDataReader::Read( *file, fileId, data, notes, problem ) )
    {
        project.GetReport().AddError( CUnityProject::SourceName, subject, "the TerrainData cannot be read: " + problem );
        return -1;
    }
    for ( size_t n=0; n<notes.size(); ++n )
        project.Info( subject, notes[ n ] );
    return Build( project, materials, terrain, data, dataPath, reference.guid, node, folder, subject );
}

/*-------------------------------------------------------------------------*/

bool
CUnityTerrainConverter::ImportTerrainDataAsset( CUnityProject& project, CUnityMaterialReader& materials, const CORE::CString& vfsPath, const CORE::CString& folder )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = project.GetScene();
    const CORE::CString subject = project.Describe( vfsPath );
    if ( folder.IsNULLOrEmpty() )
    {
        project.GetReport().AddError( CUnityProject::SourceName, subject, "the terrain needs an intermediate folder for its height and weight files" );
        return false;
    }
    const CUnityYamlFile* file = project.GetYaml( vfsPath );
    const CUnityYamlDocument* document = GUCEF_NULL == file ? GUCEF_NULL : file->FindFirstOfClass( ClassTerrainData );
    if ( GUCEF_NULL == document )
    {
        project.GetReport().AddError( CUnityProject::SourceName, subject, "the file holds no TerrainData" );
        return false;
    }
    CUnityTerrainData data;
    CORE::CString::StringVector notes;
    CORE::CString problem;
    if ( !CUnityTerrainDataReader::Read( *file, document->fileId, data, notes, problem ) )
    {
        project.GetReport().AddError( CUnityProject::SourceName, subject, "the TerrainData cannot be read: " + problem );
        return false;
    }
    for ( size_t n=0; n<notes.size(); ++n )
        project.Info( subject, notes[ n ] );
    const CUnityMeta* meta = project.GetMeta( vfsPath );
    const UInt32 node = scene.AddNode( ASSETCONVERTER::CVfsPaths::StemOf( vfsPath ) );
    const CORE::CDataNode defaults( "Terrain", GUCEF_DATATYPE_OBJECT );
    return Build( project, materials, defaults, data, vfsPath, GUCEF_NULL == meta ? CORE::CString::Empty : meta->guid, node, folder, subject ) >= 0;
}

/*-------------------------------------------------------------------------*/

Int32
CUnityTerrainConverter::Build( CUnityProject& project, CUnityMaterialReader& materials, const CORE::CDataNode& terrainMapping, CUnityTerrainData& data, const CORE::CString& dataPath,
                               const CORE::CString& dataGuid, UInt32 node, const CORE::CString& folder, const CORE::CString& subject )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = project.GetScene();
    ASSETCONVERTER::CConversionReport& report = project.GetReport();
    CSettings settings;
    settings.Read( terrainMapping );

    CAssetTerrain terrain;
    terrain.name = UniqueTerrainName( scene, scene.m_nodes[ node ].name );
    const CORE::CString prefix = ASSETCONVERTER::CVfsPaths::Join( folder, SafeName( terrain.name, "terrain" ) );
    const UInt32 resolution = data.resolution;
    if ( resolution < 2 || data.heights.size() != (size_t) resolution * resolution )
    {
        report.AddError( CUnityProject::SourceName, subject, "the TerrainData has no heights" );
        return -1;
    }

    // the heights: row 0 at z 0, the full range 32766 is the height of the terrain
    terrain.columns = resolution;
    terrain.rows = resolution;
    terrain.heightFile = prefix + "_heights.r16";
    if ( !CAssetTerrain::WriteHeights( terrain.heightFile, data.heights ) )
    {
        report.AddError( CUnityProject::SourceName, subject, "the height file " + terrain.heightFile + " cannot be written" );
        return -1;
    }
    report.AddOutputFile( terrain.heightFile, CORE::CString::StringVector() );
    terrain.heightScale = data.scale[ 1 ] / MaxHeightSample;
    terrain.heightBias = 0.0f;
    terrain.spacing[ 0 ] = data.scale[ 0 ];
    terrain.spacing[ 1 ] = data.scale[ 2 ];
    terrain.columnAxis[ 0 ] = 1.0f; terrain.columnAxis[ 1 ] = 0.0f; terrain.columnAxis[ 2 ] = 0.0f;
    terrain.rowAxis[ 0 ] = 0.0f; terrain.rowAxis[ 1 ] = 0.0f; terrain.rowAxis[ 2 ] = 1.0f;
    terrain.upAxis[ 0 ] = 0.0f; terrain.upAxis[ 1 ] = 1.0f; terrain.upAxis[ 2 ] = 0.0f;
    terrain.castShadows = 0 != settings.shadowCastingMode;
    terrain.maxPixelError = settings.heightmapPixelError;
    terrain.baseMapDistance = settings.splatMapDistance;

    // the holes: one texel per quad, 255 is a hole
    const size_t quads = (size_t) ( resolution - 1 ) * ( resolution - 1 );
    if ( data.holes.size() == quads )
    {
        GUCEF::vector< UInt8 > holes( quads, 0 );
        bool any = false;
        for ( size_t q=0; q<quads; ++q )
        {
            if ( 0 == data.holes[ q ] )
            {
                holes[ q ] = 255;
                any = true;
            }
        }
        if ( any )
        {
            const CORE::CString path = prefix + "_holes.png";
            if ( !StoreGreyPng( path, holes, resolution - 1, resolution - 1 ) )
            {
                report.AddError( CUnityProject::SourceName, subject, "the holes picture " + path + " cannot be written" );
                return -1;
            }
            report.AddOutputFile( path, CORE::CString::StringVector() );
            terrain.holes.m_name = terrain.name + "_holes";
            terrain.holes.m_sources.push_back( path );
            terrain.holes.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
            terrain.holesPerQuad = true;
        }
    }

    if ( !AddLayers( project, materials, terrainMapping, data, dataPath, prefix, subject, terrain ) )
        return -1;

    // the node: Unity draws a terrain at the position of its Transform, whatever rotation and scale it has; a child node cancels them
    UInt32 terrainNode = node;
    {
        const MATH::TFloat32Transform3D world = GetWorldTransform( scene, node );
        const bool rotated = world.rotation.w < 0.999999f && world.rotation.w > -0.999999f;
        const bool scaled = !world.HasUniformScale( 1e-4f ) || world.scale.x > 1.0001f || world.scale.x < 0.9999f;
        if ( rotated || scaled )
        {
            const MATH::TFloat32Transform3D inverse = world.Inverse();
            terrainNode = scene.AddNode( "Terrain", (Int32) node );
            scene.m_nodes[ terrainNode ].transform.rotation = inverse.rotation;
            scene.m_nodes[ terrainNode ].transform.scale = inverse.scale;
            if ( rotated && scaled && !world.HasUniformScale( 1e-4f ) )
                project.Approximate( subject, "the node of the terrain has a rotation and a scale that differ per axis: Unity ignores both, the node that cancels them is exact for a uniform scale only" );
            else
                project.Info( subject, "Unity ignores the rotation and the scale of the terrain node: the child node Terrain cancels them" );
        }
    }

    UInt32 painted = 0;
    AddDetails( project, data, settings, prefix, subject, terrain, painted );
    UInt32 treeCount = 0;
    UInt32 prototypeCount = 0;
    AddTrees( project, data, settings, terrainNode, subject, treeCount, prototypeCount );

    // the facts of the source
    terrain.extras.SetAttribute( "terrainData", dataGuid );
    terrain.extras.SetAttribute( "terrainDataFile", dataPath );
    terrain.extras.SetAttribute( "terrainName", data.name );
    settings.Write( terrain.extras );
    const CORE::CDataNode* collider = scene.m_nodes[ node ].extras.FindChild( "terrainCollider" );
    if ( GUCEF_NULL != collider )
        terrain.extras.AddChild( *collider );
    if ( data.wavingGrassStrength > 0.0f || data.wavingGrassAmount > 0.0f )
    {
        CORE::CDataNode* waving = terrain.extras.AddChild( "wavingGrass", GUCEF_DATATYPE_OBJECT );
        SetColour( *waving, "tint", data.wavingGrassTint );
        waving->SetAttribute( "strength", data.wavingGrassStrength );
        waving->SetAttribute( "amount", data.wavingGrassAmount );
        waving->SetAttribute( "speed", data.wavingGrassSpeed );
    }
    terrain.extras.SetAttribute( "baseMapResolution", data.alphamapResolution );

    const UInt32 layerCount = (UInt32) terrain.layers.size();
    const UInt32 detailCount = (UInt32) terrain.details.size();
    scene.m_nodes[ terrainNode ].terrain = (Int32) scene.m_terrains.size();
    scene.m_terrains.push_back( terrain );
    report.AddInfo( CUnityProject::SourceName, subject, "Terrain " + terrain.name + ": " + CORE::UInt32ToString( resolution ) + "x" + CORE::UInt32ToString( resolution ) + " heights, " +
                    CORE::UInt32ToString( layerCount ) + " layers, " + CORE::UInt32ToString( detailCount ) + " detail layers (" + CORE::UInt32ToString( painted ) +
                    " painted instances), " + CORE::UInt32ToString( treeCount ) + " trees on " + CORE::UInt32ToString( prototypeCount ) + " prototypes" );
    return (Int32) scene.m_terrains.size() - 1;
}

/*-------------------------------------------------------------------------*/

bool
CUnityTerrainConverter::AddLayers( CUnityProject& project, CUnityMaterialReader& materials, const CORE::CDataNode& terrainMapping, const CUnityTerrainData& data,
                                   const CORE::CString& dataPath, const CORE::CString& prefix, const CORE::CString& subject, CAssetTerrain& out )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = project.GetScene();
    ASSETCONVERTER::CConversionReport& report = project.GetReport();
    const UInt32 resolution = out.columns;

    CUnityMaterialReader::STerrainSurface surface;
    materials.ReadTerrainTemplate( CUnityReference::Get( terrainMapping, "m_MaterialTemplate" ), surface );

    const CORE::CDataNode emptyMapping( "TerrainLayer", GUCEF_DATATYPE_OBJECT );
    CORE::CString::StringSet usedFiles;
    for ( size_t l=0; l<data.layers.size(); ++l )
    {
        if ( project.IsCancelled() )
            return false;
        const CUnityTerrainData::SLayer& source = data.layers[ l ];
        const CORE::CDataNode* mapping = &emptyMapping;
        CORE::CString layerPath = dataPath;
        CORE::CString layerGuid;
        if ( source.isLegacySplat )
        {
            mapping = &source.legacySplat;
        }
        else
        if ( source.terrainLayer.IsNull() )
        {
            project.Warn( subject, "layer " + CORE::UInt32ToString( (UInt32) l ) + " has no TerrainLayer: it is drawn grey" );
        }
        else
        {
            CORE::CString path;
            const CUnityYamlFile* file = source.terrainLayer.IsLocal() ? GUCEF_NULL : ( project.ResolveGuid( source.terrainLayer.guid, path ) ? project.GetYaml( path ) : GUCEF_NULL );
            const CUnityYamlDocument* document = GUCEF_NULL == file ? GUCEF_NULL : file->FindFirstOfClass( ClassTerrainLayer );
            if ( GUCEF_NULL == document )
            {
                if ( path.IsNULLOrEmpty() )
                    project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindUsesMaterial, source.terrainLayer.guid );
                project.Warn( subject, "the TerrainLayer " + source.terrainLayer.ToString() + " of layer " + CORE::UInt32ToString( (UInt32) l ) + " is not in the package: the layer is drawn grey" );
            }
            else
            {
                mapping = &document->body;
                layerPath = path;
                layerGuid = source.terrainLayer.guid;
                project.AddDependency( path );
                project.AddReference( ASSETCONVERTER::CAssetReference::KindUsesMaterial, path, layerGuid );
            }
        }

        // the weights: channel l % 4 of the alpha texture l / 4, resampled to one texel per vertex
        const GUCEF::vector< UInt8 >* weights = l < data.weights.size() ? &data.weights[ l ] : GUCEF_NULL;
        if ( GUCEF_NULL == weights || weights->size() != (size_t) data.alphamapResolution * data.alphamapResolution || 0 == data.alphamapResolution )
        {
            project.Info( subject, "layer " + CORE::UInt32ToString( (UInt32) l ) + " has no alpha texture: it is left out" );
            continue;
        }
        bool any = false;
        for ( size_t i=0; i<weights->size() && !any; ++i )
            any = 0 != (*weights)[ i ];
        CAssetTerrainLayer layer;
        CORE::CString layerName;
        ASSETCONVERTER::CAssetMaterial material;
        materials.MapTerrainLayer( *mapping, source.isLegacySplat, layerPath, surface, material, layer );
        layerName = source.isLegacySplat ? "Layer" + CORE::UInt32ToString( (UInt32) l ) : material.m_name;
        if ( !any )
        {
            project.Info( subject, "the layer " + layerName + " has no weight anywhere: it is left out" );
            continue;
        }

        GUCEF::vector< UInt8 > resampled;
        CUnityTerrainDataReader::ResampleCornerAligned( &(*weights)[ 0 ], data.alphamapResolution, resolution, resampled );
        CORE::CString fileName = SafeName( layerName, "layer" );
        if ( usedFiles.find( fileName ) != usedFiles.end() )
            fileName += "_" + CORE::UInt32ToString( (UInt32) l );
        usedFiles.insert( fileName );
        const CORE::CString weightPath = prefix + "_" + fileName + "_weight.png";
        if ( !StoreGreyPng( weightPath, resampled, resolution, resolution ) )
        {
            report.AddError( CUnityProject::SourceName, subject, "the weight picture " + weightPath + " cannot be written" );
            return false;
        }
        report.AddOutputFile( weightPath, CORE::CString::StringVector() );

        layer.name = layerName;
        material.m_name = out.name + "_" + layerName;
        layer.material = (Int32) scene.m_materials.size();
        scene.m_materials.push_back( material );
        layer.weights.m_name = out.name + "_" + layerName + "_weight";
        layer.weights.m_sources.push_back( weightPath );
        layer.weights.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
        layer.extras.SetAttribute( "terrainLayer", layerGuid );
        if ( !layerPath.IsNULLOrEmpty() )
            layer.extras.SetAttribute( "terrainLayerFile", layerPath );
        out.layers.push_back( layer );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnityTerrainConverter::AddDetails( CUnityProject& project, const CUnityTerrainData& data, const CSettings& settings, const CORE::CString& prefix, const CORE::CString& subject,
                                    CAssetTerrain& out, UInt32& painted )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = project.GetScene();
    ASSETCONVERTER::CConversionReport& report = project.GetReport();
    CORE::CString::StringSet usedNames;
    for ( size_t p=0; p<data.detailPrototypes.size(); ++p )
    {
        const CUnityTerrainData::SDetailPrototype& prototype = data.detailPrototypes[ p ];
        const bool meshDetail = prototype.usePrototypeMesh && !prototype.prototype.IsNull();
        const CUnityReference& reference = meshDetail ? prototype.prototype : prototype.texture;

        CORE::CString path;
        if ( !reference.IsNull() && !reference.IsLocal() && !project.ResolveGuid( reference.guid, path ) )
        {
            project.AddUnresolvedReference( meshDetail ? ASSETCONVERTER::CAssetReference::KindInstancesPrefab : ASSETCONVERTER::CAssetReference::KindUsesTexture, reference.guid );
            project.Warn( subject, "the detail prototype " + CORE::UInt32ToString( (UInt32) p ) + " uses " + reference.ToString() + ", which is not in the package" );
        }
        else
        if ( !path.IsNULLOrEmpty() )
            project.AddReference( meshDetail ? ASSETCONVERTER::CAssetReference::KindInstancesPrefab : ASSETCONVERTER::CAssetReference::KindUsesTexture, path, reference.guid );

        CORE::CString name = path.IsNULLOrEmpty() ? "Detail" + CORE::UInt32ToString( (UInt32) p ) : ASSETCONVERTER::CVfsPaths::StemOf( path );
        if ( usedNames.find( name ) != usedNames.end() )
            name += "_" + CORE::UInt32ToString( (UInt32) p );
        usedNames.insert( name );

        ASSETCONVERTER::CAssetFoliageType variety;
        variety.name = name;
        variety.mesh = meshDetail ? path : CORE::CString::Empty;
        variety.density = 0.0f;
        variety.scaling = ASSETCONVERTER::CAssetFoliageType::SCALING_LOCKXZ;
        variety.scaleMin[ 0 ] = variety.scaleMin[ 2 ] = prototype.minWidth;
        variety.scaleMin[ 1 ] = prototype.minHeight;
        variety.scaleMax[ 0 ] = variety.scaleMax[ 2 ] = prototype.maxWidth;
        variety.scaleMax[ 1 ] = prototype.maxHeight;
        variety.randomYaw = true;
        variety.cullEnd = settings.detailObjectDistance;
        variety.castShadows = false;
        variety.extras.SetAttribute( "renderMode", prototype.renderMode );
        variety.extras.SetAttribute( "noiseSeed", prototype.noiseSeed );
        variety.extras.SetAttribute( "noiseSpread", prototype.noiseSpread );
        variety.extras.SetAttribute( "holeTestRadius", prototype.holeTestRadius );
        variety.extras.SetAttribute( "useInstancing", prototype.useInstancing );
        variety.extras.SetAttribute( "usePrototypeMesh", prototype.usePrototypeMesh );
        SetColour( variety.extras, "healthyColour", prototype.healthyColour );
        SetColour( variety.extras, "dryColour", prototype.dryColour );
        if ( !meshDetail && !path.IsNULLOrEmpty() )
            variety.extras.SetAttribute( "billboardTexture", path );
        if ( 1 != prototype.renderMode )
        {
            CORE::CDataNode* waving = variety.extras.AddChild( "wavingGrass", GUCEF_DATATYPE_OBJECT );
            SetColour( *waving, "tint", data.wavingGrassTint );
            waving->SetAttribute( "strength", data.wavingGrassStrength );
            waving->SetAttribute( "amount", data.wavingGrassAmount );
            waving->SetAttribute( "speed", data.wavingGrassSpeed );
        }
        if ( prototype.extras.GetAttCount() > 0 || prototype.extras.GetNrOfDirectChildNodes() > 0 )
            CopyAttributes( prototype.extras, *variety.extras.AddChild( "unityFields", GUCEF_DATATYPE_OBJECT ) );

        ASSETCONVERTER::CAssetGrassType grass;
        grass.name = name;
        grass.varieties.push_back( variety );
        const Int32 grassIndex = (Int32) scene.m_grassTypes.size();
        scene.m_grassTypes.push_back( grass );

        // a prototype nobody painted is still a grass type, without a detail layer
        if ( p >= data.detailDensity.size() || data.detailDensity[ p ].empty() || 0 == data.detailResolution )
            continue;
        const GUCEF::vector< UInt8 >& density = data.detailDensity[ p ];
        UInt32 painted_here = 0;
        for ( size_t i=0; i<density.size(); ++i )
            painted_here += 1 == data.detailScatterMode ? ( 0 != density[ i ] ? 1U : 0U ) : (UInt32) density[ i ];
        if ( 0 == painted_here )
            continue;
        const CORE::CString densityPath = prefix + "_detail_" + CORE::UInt32ToString( (UInt32) p ) + ".png";
        if ( !StoreGreyPng( densityPath, density, data.detailResolution, data.detailResolution ) )
        {
            report.AddError( CUnityProject::SourceName, subject, "the detail density picture " + densityPath + " cannot be written" );
            continue;
        }
        report.AddOutputFile( densityPath, CORE::CString::StringVector() );
        CAssetTerrainDetailLayer layer;
        layer.name = name;
        layer.grassType = grassIndex;
        layer.density.m_name = out.name + "_detail_" + CORE::UInt32ToString( (UInt32) p );
        layer.density.m_sources.push_back( densityPath );
        layer.density.m_usage = ASSETCONVERTER::TEXTUREUSAGE_MASK;
        layer.resolution = data.detailResolution;
        layer.mode = 1 == data.detailScatterMode ? CAssetTerrainDetailLayer::DENSITYMODE_COVERAGE : CAssetTerrainDetailLayer::DENSITYMODE_INSTANCECOUNT;
        layer.densityScale = settings.detailObjectDensity;
        layer.cullEnd = settings.detailObjectDistance;
        out.details.push_back( layer );
        painted += painted_here;
    }
}

/*-------------------------------------------------------------------------*/

void
CUnityTerrainConverter::AddTrees( CUnityProject& project, const CUnityTerrainData& data, const CSettings& settings, UInt32 terrainNode, const CORE::CString& subject,
                                  UInt32& treeCount, UInt32& prototypeCount )
{GUCEF_TRACE;

    ASSETCONVERTER::CAssetScene& scene = project.GetScene();
    Float32 size[ 3 ];
    data.GetSize( size );

    // the number of instances of every prototype
    GUCEF::vector< UInt32 > counts( data.treePrototypes.size(), 0 );
    UInt32 outOfRange = 0;
    for ( size_t t=0; t<data.trees.size(); ++t )
    {
        const Int32 index = data.trees[ t ].prototype;
        if ( index >= 0 && (size_t) index < counts.size() )
            ++counts[ index ];
        else
            ++outOfRange;
    }
    if ( outOfRange > 0 )
        project.Warn( subject, CORE::UInt32ToString( outOfRange ) + " trees name a prototype that does not exist: they are left out" );

    CORE::CString::StringSet usedNames;
    for ( size_t p=0; p<data.treePrototypes.size(); ++p )
    {
        if ( 0 == counts[ p ] )
            continue;
        if ( project.IsCancelled() )
            return;
        const CUnityTerrainData::STreePrototype& prototype = data.treePrototypes[ p ];
        CORE::CString path;
        if ( prototype.prefab.IsNull() || prototype.prefab.IsLocal() || !project.ResolveGuid( prototype.prefab.guid, path ) )
        {
            if ( !prototype.prefab.IsNull() && !prototype.prefab.IsLocal() )
                project.AddUnresolvedReference( ASSETCONVERTER::CAssetReference::KindInstancesPrefab, prototype.prefab.guid );
            project.Skip( subject, "the tree prototype " + CORE::UInt32ToString( (UInt32) p ) + " " + prototype.prefab.ToString() + " is not in the package: its " +
                          CORE::UInt32ToString( counts[ p ] ) + " trees are left out" );
            continue;
        }
        project.AddDependency( path );
        project.AddReference( ASSETCONVERTER::CAssetReference::KindInstancesPrefab, path, prototype.prefab.guid );

        // trees of SpeedTree and of the Tree Creator have no reader
        bool unsupported = false;
        const CUnityMeta* meta = project.GetMeta( path );
        if ( GUCEF_NULL != meta && meta->importerType.StartsWith( "SpeedTree" ) )
            unsupported = true;
        if ( !unsupported && "prefab" == ASSETCONVERTER::CVfsPaths::ExtensionOf( path ) )
        {
            const CUnityYamlFile* file = project.GetYaml( path );
            unsupported = GUCEF_NULL != file && GUCEF_NULL != file->FindFirstOfClass( ClassTreeComponent );
        }
        if ( unsupported )
        {
            project.Skip( subject, "the tree prototype " + project.Describe( path ) + " is a SpeedTree or Tree Creator tree, which is not supported: no reader for these trees, its " +
                          CORE::UInt32ToString( counts[ p ] ) + " trees are left out" );
            continue;
        }

        CORE::CString name = ASSETCONVERTER::CVfsPaths::StemOf( path );
        if ( usedNames.find( name ) != usedNames.end() )
            name += "_" + CORE::UInt32ToString( (UInt32) p );
        usedNames.insert( name );

        ASSETCONVERTER::CAssetFoliageType type;
        type.name = name;
        type.mesh = path;
        type.density = 0.0f;
        type.scaling = ASSETCONVERTER::CAssetFoliageType::SCALING_LOCKXZ;
        type.cullEnd = settings.treeDistance;
        type.castShadows = 0 != settings.shadowCastingMode;
        type.extras.SetAttribute( "billboardDistance", settings.treeBillboardDistance );
        type.extras.SetAttribute( "crossFadeLength", settings.treeCrossFadeLength );
        type.extras.SetAttribute( "maxFullLODCount", settings.treeMaximumFullLodCount );
        type.extras.SetAttribute( "bendFactor", prototype.bendFactor );
        type.extras.SetAttribute( "navMeshLod", prototype.navMeshLod );
        if ( prototype.extras.GetAttCount() > 0 || prototype.extras.GetNrOfDirectChildNodes() > 0 )
            CopyAttributes( prototype.extras, *type.extras.AddChild( "unityFields", GUCEF_DATATYPE_OBJECT ) );
        const Int32 typeIndex = (Int32) scene.m_foliageTypes.size();
        scene.m_foliageTypes.push_back( type );

        ASSETCONVERTER::CAssetInstanceBatch batch;
        batch.name = name;
        batch.source = path;
        batch.foliageType = typeIndex;
        batch.cullEnd = settings.treeDistance;
        batch.castShadows = type.castShadows;
        batch.node = scene.AddNode( "Trees/" + name, (Int32) terrainNode );
        Float32 rootScale[ 3 ];
        GetRootScale( project, path, rootScale );
        batch.transforms.reserve( (size_t) counts[ p ] * ASSETCONVERTER::CAssetInstanceBatch::FloatsPerInstance );
        for ( size_t t=0; t<data.trees.size(); ++t )
        {
            const CUnityTerrainData::STreeInstance& tree = data.trees[ t ];
            if ( tree.prototype != (Int32) p )
                continue;
            const Float32 translation[ 3 ] = { tree.position[ 0 ] * size[ 0 ], tree.position[ 1 ] * size[ 1 ], tree.position[ 2 ] * size[ 2 ] };
            // the turn about the up axis of Unity
            const MATH::TFloat32Quaternion yaw = MATH::TFloat32Quaternion::FromAxisAngle( MATH::TFloat32DirectionVector3D::FromNormalized( MATH::TFloat32Vector3D( 0.0f, 1.0f, 0.0f ) ),
                                                                                         MATH::TFloat32Radian( tree.rotation ) );
            const Float32 rotation[ 4 ] = { yaw.x, yaw.y, yaw.z, yaw.w };
            const Float32 scale[ 3 ] = { tree.widthScale * rootScale[ 0 ], tree.heightScale * rootScale[ 1 ], tree.widthScale * rootScale[ 2 ] };
            batch.AddInstance( translation, rotation, scale );
        }
        batch.extras.SetAttribute( "prototype", (Int32) p );
        batch.extras.SetAttribute( "count", counts[ p ] );
        scene.m_instanceBatches.push_back( batch );
        treeCount += counts[ p ];
        ++prototypeCount;
    }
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

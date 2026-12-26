/*
 *  assetpluginUNREAL: Reads the native data of a skeletal mesh export: material slots, reference skeleton and editor LOD models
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

#include <string.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYBULKDATA_H
#include "assetpluginUNREAL_CUnrealLegacyBulkData.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYBULKDATA_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALLEGACYBULKDATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTRIPDATAFLAGS_H
#include "assetpluginUNREAL_CUnrealStripDataFlags.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTRIPDATAFLAGS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSTRIPDATAFLAGS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Limits against damaged files, far above what a valid file holds */
static const Int32 MaxLods = 32;
static const Int32 MaxSections = 4096;
static const Int32 MaxVerticesPerSection = 8 * 1024 * 1024;

/** The custom versions the layout of the LOD models branches on */
static const Int32 SKELETALMESH_REMOVE_ENABLE_CLOTH_LOD = 18;      /**< SkeletalMeshCustomVersion: sections lose the cloth LOD byte */
static const UInt32 ClothMappingBytes = 64;                         /**< per vertex: three times a barycentric coordinate with a distance, four indices, a weight and padding */
static const Int32 RECOMPUTETANGENT_RUNTIME = 1;                   /**< RecomputeTangentCustomVersion: sections have the recompute tangent flag */
static const Int32 RECOMPUTETANGENT_VERTEX_COLOR_MASK = 2;         /**< RecomputeTangentCustomVersion: and the vertex colour channel of its mask */

/*-------------------------------------------------------------------------*/

/** Skips the payload of legacy bulk data that follows its header */
static bool
SkipInlinePayload( CUnrealArchiveReader& reader, const CUnrealLegacyBulkData& bulk )
{GUCEF_TRACE;

    if ( bulk.sizeOnDisk < 0 || bulk.elementCount < 0 )
        return false;
    if ( 0 != ( bulk.flags & CUnrealLegacyBulkData::FLAG_PAYLOAD_AT_END_OF_FILE ) || 0 != ( bulk.flags & CUnrealLegacyBulkData::FLAG_PAYLOAD_IN_SEPERATE_FILE ) )
        return true;
    return reader.Skip( (UInt64) bulk.sizeOnDisk );
}

/*-------------------------------------------------------------------------*/

CUnrealSkeletalMeshReader::CUnrealSkeletalMeshReader( void )
    : m_package( GUCEF_NULL )
    , m_bestPosition( 0 )
    , m_bestLine( 0 )
    , m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealSkeletalMeshReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealSkeletalMeshReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshReader::Fail( const CUnrealArchiveReader& reader, UInt32 line )
{GUCEF_TRACE;

    // remembers the attempt that came furthest: it is the layout that is closest to the data
    if ( reader.GetPosition() >= m_bestPosition )
    {
        m_bestPosition = reader.GetPosition();
        m_bestLine = line;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CUnrealSkeletalMeshReader::ReadProperties( const CORE::CDataNode& root, CUnrealSkeletalMesh& mesh )
{GUCEF_TRACE;

    const CUnrealObjectProperties properties( root );
    const CORE::CDataNode* skeleton = properties.Find( "Skeleton" );
    if ( GUCEF_NULL != skeleton )
        mesh.SetSkeletonAsset( CUnrealPackageIndex( skeleton->GetValue().AsInt32() ) );
    const CORE::CDataNode* lodSettings = properties.Find( "LODSettings" );
    if ( GUCEF_NULL != lodSettings )
        mesh.SetLodSettingsAsset( CUnrealPackageIndex( lodSettings->GetValue().AsInt32() ) );
    mesh.SetMorphTargetCount( properties.GetCount( "MorphTargets" ) );
    for ( UInt32 i=0; i<mesh.GetMorphTargetCount(); ++i )
    {
        const CORE::CDataNode* element = properties.Find( "MorphTargets/" + CORE::UInt32ToString( i ) );
        if ( GUCEF_NULL != element )
            mesh.GetMorphTargetObjects().push_back( CUnrealPackageIndex( element->GetValue().AsInt32() ) );
    }
    mesh.SetSocketCount( properties.GetCount( "Sockets" ) );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshReader::Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealSkeletalMesh& mesh )
{GUCEF_TRACE;

    mesh.Clear();
    m_error = CORE::CString();
    m_notes.clear();
    m_package = &package;
    m_bestPosition = 0;
    m_bestLine = 0;
    if ( !package.IsExportRangeValid( exportIndex ) )
    {
        m_error = "The export " + CORE::UInt32ToString( exportIndex ) + " is not valid";
        return false;
    }
    mesh.SetName( package.GetExports()[ exportIndex ].objectName );

    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( exportIndex, reader ) )
    {
        m_error = "The data of the export " + mesh.GetName() + " cannot be opened";
        return false;
    }

    // the tagged properties first
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, root, "SkeletalMesh" ) )
    {
        m_error = "The properties of " + mesh.GetName() + " cannot be read: " + reader.GetError();
        return false;
    }
    ReadProperties( root, mesh );
    // the LOD infos: LODInfo, or SourceModels in releases that moved them; the screen size is a per platform value and the material map
    // redirects the material of the sections of a LOD
    GUCEF::vector< Float32 > screenSizes;
    GUCEF::vector< GUCEF::vector< Int32 > > materialMaps;
    {
        const CUnrealObjectProperties properties( root );
        // releases that have both keep the LOD infos in LODInfo and the import settings in SourceModels
        const CORE::CString infoName = properties.GetCount( "LODInfo" ) > 0 ? CORE::CString( "LODInfo" ) : CORE::CString( "SourceModels" );
        const UInt32 lodInfos = properties.GetCount( infoName );
        for ( UInt32 i=0; i<lodInfos && i<(UInt32) MaxLods; ++i )
        {
            const CORE::CString prefix = infoName + "/" + CORE::UInt32ToString( i );
            screenSizes.push_back( (Float32) properties.GetComponent( prefix + "/ScreenSize", "default", 0.0 ) );
            GUCEF::vector< Int32 > map;
            const UInt32 mapCount = properties.GetCount( prefix + "/LODMaterialMap" );
            for ( UInt32 m=0; m<mapCount; ++m )
                map.push_back( properties.GetInt32( prefix + "/LODMaterialMap/" + CORE::UInt32ToString( m ), 0 ) );
            materialMaps.push_back( map );
        }
    }

    // the native data: the guid flag of the object, then the strip flags
    if ( reader.ReadBool32() )
    {
        CUnrealGuid guid;
        reader.ReadGuid( guid );
    }
    CUnrealStripDataFlags stripFlags;
    if ( !stripFlags.Read( reader ) )
    {
        m_error = "The native data of " + mesh.GetName() + " is truncated: " + reader.GetError();
        return false;
    }
    if ( stripFlags.IsEditorDataStripped() )
    {
        m_error = "The skeletal mesh " + mesh.GetName() + " has no editor LOD models: its editor data is stripped (cooked content is not supported)";
        return false;
    }

    // the engine releases differ in a few fields: the combinations are tried, a wrong one fails on the structure
    // the fields of the sections follow from the custom versions; the vertex influences are 12 x 16 bit from 4.25, before
    // that 8 (or 4) bone indices of 8 bit or 16 bit
    const CUnrealVersionContext& versions = package.GetVersions();
    // a package without the custom version is read as the current layout, unless it is older than the releases that have it
    const bool hasSkeletalVersion = versions.HasCustomVersion( CUnrealCustomVersionIds::SkeletalMeshCustomVersion() );
    const Int32 skeletalVersion = hasSkeletalVersion ? versions.GetCustomVersion( CUnrealCustomVersionIds::SkeletalMeshCustomVersion() ) : SKELETALMESH_REMOVE_ENABLE_CLOTH_LOD;
    const bool hasRecomputeVersion = versions.HasCustomVersion( CUnrealCustomVersionIds::RecomputeTangentCustomVersion() );
    const Int32 recomputeVersion = versions.GetCustomVersion( CUnrealCustomVersionIds::RecomputeTangentCustomVersion() );
    static const UInt32 skinForms[ 4 ][ 2 ] = { { 12, 1 }, { 8, 0 }, { 8, 1 }, { 4, 0 } };
    // the releases before 4.13 (no skeletal mesh custom version, a package before the 4.14 file version) keep the vertices in
    // chunks that the sections refer to
    const bool chunked = !hasSkeletalVersion && !versions.IsAtLeast( UE4_TEMPLATE_INDEX_IN_COOKED_EXPORTS );
    const bool hasVertexColors = CUnrealObjectProperties( root ).GetBool( "bHasVertexColors" );
    const UInt64 nativeStart = reader.GetPosition();
    // the imported mesh infos are UE 5 data: tried with and without in UE 5 packages, never in UE 4 ones
    const bool ue5 = versions.IsAtLeast( UE5_INITIAL_VERSION );
    for ( UInt32 combination=0; combination<( chunked ? 8U : ( ue5 ? 2U : 1U ) * 24U*4U ); ++combination )
    {
        SVariant variant;
        memset( &variant, 0, sizeof( variant ) );
        if ( chunked )
        {
            variant.legacyMaterialSlots = true;
            variant.influences = 0 == ( combination & 1 ) ? 8 : 4;
            variant.chunkClothFields = 0 == ( combination & 2 );
            variant.chunkIndexCpuFlag = 0 != ( combination & 4 );
            variant.sectionRecompute = recomputeVersion >= RECOMPUTETANGENT_RUNTIME;
            reader.ClearError();
            if ( !reader.Seek( nativeStart ) )
                continue;
            mesh.GetMaterialSlots().clear();
            mesh.GetSkeleton().Clear();
            mesh.GetLods().clear();
            if ( !ReadHeader( package, reader, variant, mesh ) || !ReadChunkedLods( reader, variant, hasVertexColors, mesh ) )
                continue;
            UInt32 clamped = 0;
            for ( size_t l=0; l<mesh.GetLods().size(); ++l )
            {
                mesh.GetLods()[ l ].screenSize = l < screenSizes.size() ? screenSizes[ l ] : 0.0f;
                for ( size_t s=0; s<mesh.GetLods()[ l ].sections.size(); ++s )
                {
                    CUnrealSkeletalMesh::SSection& section = mesh.GetLods()[ l ].sections[ s ];
                    if ( l < materialMaps.size() && section.materialIndex < materialMaps[ l ].size() && materialMaps[ l ][ section.materialIndex ] >= 0 )
                        section.materialIndex = (UInt32) materialMaps[ l ][ section.materialIndex ];
                    if ( section.materialIndex >= mesh.GetMaterialSlots().size() )
                    {
                        section.materialIndex = (UInt32) mesh.GetMaterialSlots().size() - 1;
                        ++clamped;
                    }
                }
            }
            if ( clamped > 0 )
                m_notes.push_back( CORE::UInt32ToString( clamped ) + " sections name a material slot that does not exist: the last slot is used" );
            m_notes.push_back( "layout: LOD models with chunks (the releases before 4.13), " + CORE::UInt32ToString( variant.influences ) + " influences, cloth fields " +
                               ( variant.chunkClothFields ? "yes" : "no" ) + ", index CPU access flag " + ( variant.chunkIndexCpuFlag ? "yes" : "no" ) );
            return true;
        }
        variant.materialSlotWords = 7 - combination % 3;
        const UInt32 flags = ( combination / 3 ) % 8;
        variant.sectionRayTracingFlag = 0 == ( flags & 1 );
        variant.weights16 = 0 == ( flags & 2 );
        variant.modelStripFlags = 0 == ( flags & 4 );
        const UInt32 skinForm = ( combination / 24 ) % 4;
        variant.importedMeshInfos = ue5 && combination < 24U*4U;
        variant.rawPointsBulkData = !ue5;
        variant.clothMappingPerLod = ue5;
        variant.influences = skinForms[ skinForm ][ 0 ];
        variant.bones16 = 1 == skinForms[ skinForm ][ 1 ];
        if ( variant.weights16 && variant.influences < CUnrealSkeletalMesh::MaxInfluences )
            continue;
        variant.sectionClothLodFlag = skeletalVersion < SKELETALMESH_REMOVE_ENABLE_CLOTH_LOD;
        variant.bulkDataLodTail = variant.sectionClothLodFlag;
        variant.sectionRecompute = hasRecomputeVersion ? recomputeVersion >= RECOMPUTETANGENT_RUNTIME : !variant.sectionClothLodFlag;
        variant.sectionRecomputeMask = hasRecomputeVersion ? recomputeVersion >= RECOMPUTETANGENT_VERTEX_COLOR_MASK : !variant.sectionClothLodFlag;
        reader.ClearError();
        if ( !reader.Seek( nativeStart ) )
            continue;
        mesh.GetMaterialSlots().clear();
        mesh.GetSkeleton().Clear();
        mesh.GetLods().clear();
        if ( !ReadHeader( package, reader, variant, mesh ) )
            continue;
        if ( !ReadLods( reader, variant, mesh ) )
            continue;
        UInt32 clamped = 0;
        for ( size_t l=0; l<mesh.GetLods().size(); ++l )
        {
            mesh.GetLods()[ l ].screenSize = l < screenSizes.size() ? screenSizes[ l ] : 0.0f;
            for ( size_t s=0; s<mesh.GetLods()[ l ].sections.size(); ++s )
            {
                CUnrealSkeletalMesh::SSection& section = mesh.GetLods()[ l ].sections[ s ];
                if ( l < materialMaps.size() && section.materialIndex < materialMaps[ l ].size() && materialMaps[ l ][ section.materialIndex ] >= 0 )
                    section.materialIndex = (UInt32) materialMaps[ l ][ section.materialIndex ];
                // a section can name a slot the mesh does not have: the last slot is used, as the engine does
                if ( section.materialIndex >= mesh.GetMaterialSlots().size() && !mesh.GetMaterialSlots().empty() )
                {
                    section.materialIndex = (UInt32) mesh.GetMaterialSlots().size() - 1;
                    ++clamped;
                }
            }
        }
        if ( clamped > 0 )
            m_notes.push_back( CORE::UInt32ToString( clamped ) + " sections name a material slot that does not exist: the last slot is used" );
        m_notes.push_back( "layout: " + CORE::UInt32ToString( variant.materialSlotWords ) + " words of texture streaming data per material slot, section ray tracing flag " + ( variant.sectionRayTracingFlag ? "yes" : "no" ) +
                           ", " + CORE::UInt32ToString( variant.influences ) + " influences of " + ( variant.bones16 ? "16" : "8" ) + " bit bones and " + ( variant.weights16 ? "16" : "8" ) + " bit weights, model strip flags " + ( variant.modelStripFlags ? "yes" : "no" ) );
        return true;
    }
    mesh.GetMaterialSlots().clear();
    mesh.GetSkeleton().Clear();
    mesh.GetLods().clear();
    m_error = "The native data of " + mesh.GetName() + " does not match any known layout of the editor LOD models (the closest layout failed at line " + CORE::UInt32ToString( m_bestLine ) + " after " + CORE::UInt64ToString( m_bestPosition ) + " bytes)";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshReader::ReadHeader( CUnrealPackage& package, CUnrealArchiveReader& reader, const SVariant& variant, CUnrealSkeletalMesh& mesh )
{GUCEF_TRACE;

    const bool doubles = package.GetVersions().IsAtLeast( UE5_LARGE_WORLD_COORDINATES );
    // the imported bounds: origin, box extent and sphere radius
    for ( UInt32 i=0; i<3; ++i )
        mesh.SetBoundsOrigin( i, doubles ? reader.ReadFloat64() : (Float64) reader.ReadFloat32() );
    for ( UInt32 i=0; i<3; ++i )
        mesh.SetBoundsExtent( i, doubles ? reader.ReadFloat64() : (Float64) reader.ReadFloat32() );
    mesh.SetBoundsRadius( doubles ? reader.ReadFloat64() : (Float64) reader.ReadFloat32() );

    const Int32 slotCount = reader.ReadInt32();
    if ( reader.HasError() || slotCount < 0 || slotCount > 4096 || !reader.CheckCount( (UInt64) slotCount, 16, "material slots" ) )
        return Fail( reader, __LINE__ );
    mesh.GetMaterialSlots().resize( (size_t) slotCount );
    for ( Int32 i=0; i<slotCount; ++i )
    {
        CUnrealSkeletalMesh::SMaterialSlot& slot = mesh.GetMaterialSlots()[ (size_t) i ];
        slot.material = CUnrealPackageIndex( reader.ReadInt32() );
        if ( variant.legacyMaterialSlots )
        {
            // the shadow casting flag, and the recompute tangent flag from its custom version
            reader.ReadBool32();
            if ( variant.sectionRecompute )
                reader.ReadBool32();
            for ( UInt32 d=0; d<4; ++d )
                slot.uvDensities[ d ] = 0.0f;
            if ( reader.HasError() )
                return Fail( reader, __LINE__ );
            continue;
        }
        if ( !package.GetNames().ReadName( reader, slot.slotName ) )
            return Fail( reader, __LINE__ );
        if ( reader.ReadBool32() && !package.GetNames().ReadName( reader, slot.importedSlotName ) )
            return Fail( reader, __LINE__ );
        // the texture streaming data of the slot (initialised flag, density override, four UV densities): its size differs
        // between the engine releases, the densities are not needed
        for ( UInt32 d=0; d<4; ++d )
            slot.uvDensities[ d ] = 0.0f;
        for ( UInt32 d=0; d<variant.materialSlotWords; ++d )
            reader.ReadInt32();
        if ( reader.HasError() )
            return Fail( reader, __LINE__ );
    }
    return mesh.GetSkeleton().Read( reader, package.GetNames(), package.GetVersions(), 0 == ( package.GetSummary().packageFlags & 0x80000000 ) );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshReader::ReadLods( CUnrealArchiveReader& reader, const SVariant& variant, CUnrealSkeletalMesh& mesh )
{GUCEF_TRACE;

    if ( variant.modelStripFlags )
    {
        CUnrealStripDataFlags modelFlags;
        if ( !modelFlags.Read( reader ) || modelFlags.GetGlobalFlags() > 3 )
            return Fail( reader, __LINE__ );
    }
    const Int32 lodCount = reader.ReadInt32();
    if ( reader.HasError() || lodCount < 1 || lodCount > MaxLods || !reader.CheckCount( (UInt64) lodCount, 32, "LOD models" ) )
        return Fail( reader, __LINE__ );
    mesh.GetLods().resize( (size_t) lodCount );
    for ( Int32 l=0; l<lodCount; ++l )
    {
        mesh.GetLods()[ (size_t) l ].screenSize = 0.0f;
        if ( !ReadLod( reader, variant, mesh.GetLods()[ (size_t) l ] ) )
            return false;
        // the material indices of the sections are checked against the slots when the LOD infos are applied
        if ( mesh.GetMaterialSlots().empty() )
            return Fail( reader, __LINE__ );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshReader::ReadLod( CUnrealArchiveReader& reader, const SVariant& variant, CUnrealSkeletalMesh::SLod& lod )
{GUCEF_TRACE;

    CUnrealStripDataFlags lodFlags;
    if ( !lodFlags.Read( reader ) || lodFlags.GetGlobalFlags() > 3 )
        return Fail( reader, __LINE__ );

    const Int32 sectionCount = reader.ReadInt32();
    if ( reader.HasError() || sectionCount < 0 || sectionCount > MaxSections || !reader.CheckCount( (UInt64) sectionCount, 40, "LOD sections" ) )
        return Fail( reader, __LINE__ );
    lod.sections.resize( (size_t) sectionCount );
    for ( Int32 s=0; s<sectionCount; ++s )
        if ( !ReadSection( reader, variant, lod.sections[ (size_t) s ] ) )
            return false;

    // the user data of the sections in the source model: not needed, its size follows from the versions
    const Int32 userDataCount = reader.ReadInt32();
    if ( reader.HasError() || userDataCount < 0 || userDataCount > MaxSections )
        return Fail( reader, __LINE__ );
    const UInt64 userDataBytes = 2 + 4 + ( variant.sectionRecomputeMask ? 1 : 0 ) + 4 + ( variant.sectionRayTracingFlag ? 4 : 0 ) + 4 + 4 + 2 + 20;
    if ( !reader.CheckCount( (UInt64) userDataCount, 4 + userDataBytes, "section user data" ) || !reader.Skip( (UInt64) userDataCount * ( 4 + userDataBytes ) ) )
        return Fail( reader, __LINE__ );

    const Int32 indexCount = reader.ReadInt32();
    if ( reader.HasError() || indexCount < 0 || 0 != indexCount % 3 || !reader.CheckCount( (UInt64) indexCount, 4, "LOD indices" ) )
        return Fail( reader, __LINE__ );
    lod.indices.resize( (size_t) indexCount );
    for ( Int32 i=0; i<indexCount; ++i )
        lod.indices[ (size_t) i ] = reader.ReadUInt32();

    const Int32 activeCount = reader.ReadInt32();
    if ( reader.HasError() || activeCount < 0 || !reader.CheckCount( (UInt64) activeCount, 2, "active bones" ) )
        return Fail( reader, __LINE__ );
    lod.activeBones.resize( (size_t) activeCount );
    for ( Int32 i=0; i<activeCount; ++i )
        lod.activeBones[ (size_t) i ] = reader.ReadUInt16();

    // the imported mesh infos (UE 5): per part of the imported mesh its name, its vertex count and its first imported vertex (not needed)
    const Int32 importedInfoCount = variant.importedMeshInfos ? reader.ReadInt32() : 0;
    if ( reader.HasError() || importedInfoCount < 0 || importedInfoCount > MaxSections || !reader.CheckCount( (UInt64) importedInfoCount, 16, "imported mesh infos" ) )
        return Fail( reader, __LINE__ );
    for ( Int32 i=0; i<importedInfoCount; ++i )
    {
        CORE::CString partName;
        if ( !m_package->GetNames().ReadName( reader, partName ) )
            return Fail( reader, __LINE__ );
        const Int32 partVertices = reader.ReadInt32();
        const Int32 partStart = reader.ReadInt32();
        if ( reader.HasError() || partVertices < 0 || partStart < 0 )
            return Fail( reader, __LINE__ );
    }

    reader.ReadInt32();     // size
    reader.ReadInt32();     // vertex count
    const Int32 requiredCount = reader.ReadInt32();
    if ( reader.HasError() || requiredCount < 0 || !reader.CheckCount( (UInt64) requiredCount, 2, "required bones" ) )
        return Fail( reader, __LINE__ );
    lod.requiredBones.resize( (size_t) requiredCount );
    for ( Int32 i=0; i<requiredCount; ++i )
        lod.requiredBones[ (size_t) i ] = reader.ReadUInt16();

    // raw point indices (bulk data in UE 4, an array in UE 5), the id of the raw mesh bulk data and its two flags, the map of
    // vertices to imported vertices; before 4.25 the raw mesh is bulk data with its guid and hash flag (none of it needed)
    if ( variant.bulkDataLodTail )
    {
        CUnrealLegacyBulkData rawPoints;
        if ( !rawPoints.Read( reader, m_package->GetVersions() ) || !SkipInlinePayload( reader, rawPoints ) )
            return Fail( reader, __LINE__ );
        CUnrealStripDataFlags rawMeshFlags;
        if ( !rawMeshFlags.Read( reader ) || rawMeshFlags.GetGlobalFlags() > 3 )
            return Fail( reader, __LINE__ );
        CUnrealLegacyBulkData rawMesh;
        if ( !rawMesh.Read( reader, m_package->GetVersions() ) || !SkipInlinePayload( reader, rawMesh ) )
            return Fail( reader, __LINE__ );
        CUnrealGuid rawMeshGuid;
        reader.ReadGuid( rawMeshGuid );
        reader.ReadBool32();
    }
    else
    {
        if ( variant.rawPointsBulkData )
        {
            CUnrealLegacyBulkData rawPoints;
            if ( !rawPoints.Read( reader, m_package->GetVersions() ) || !SkipInlinePayload( reader, rawPoints ) )
                return Fail( reader, __LINE__ );
        }
        else
        {
            const Int32 rawPointCount = reader.ReadInt32();
            if ( reader.HasError() || rawPointCount < 0 || !reader.CheckCount( (UInt64) rawPointCount, 4, "raw point indices" ) || !reader.Skip( (UInt64) rawPointCount * 4 ) )
                return Fail( reader, __LINE__ );
        }
        CORE::CString bulkDataId;
        if ( !reader.ReadString( bulkDataId ) )
            return Fail( reader, __LINE__ );
        reader.ReadBool32();
        reader.ReadBool32();
    }
    const Int32 importMapCount = reader.ReadInt32();
    if ( reader.HasError() || importMapCount < 0 || !reader.CheckCount( (UInt64) importMapCount, 4, "imported vertex map" ) || !reader.Skip( (UInt64) importMapCount * 4 ) )
        return Fail( reader, __LINE__ );
    reader.ReadInt32();     // the highest imported vertex
    const Int32 uvSets = reader.ReadInt32();
    if ( reader.HasError() || uvSets < 1 || uvSets > (Int32) CUnrealSkeletalMesh::MaxUvSets )
        return Fail( reader, __LINE__ );
    lod.uvSetCount = (UInt32) uvSets;

    // skin weight profiles: not supported
    const Int32 profiles = reader.ReadInt32();
    if ( reader.HasError() || 0 != profiles )
        return Fail( reader, __LINE__ );

    // the triangles of the sections lie in the indices, their vertices in the sections
    for ( size_t s=0; s<lod.sections.size(); ++s )
    {
        const CUnrealSkeletalMesh::SSection& section = lod.sections[ s ];
        if ( (UInt64) section.baseIndex + (UInt64) section.triangleCount * 3 > lod.indices.size() )
            return Fail( reader, __LINE__ );
        for ( UInt32 i=0; i<section.triangleCount * 3; ++i )
        {
            const UInt32 index = lod.indices[ section.baseIndex + i ];
            if ( index < section.baseVertexIndex || index - section.baseVertexIndex >= section.vertices.size() )
                return Fail( reader, __LINE__ );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshReader::ReadSection( CUnrealArchiveReader& reader, const SVariant& variant, CUnrealSkeletalMesh::SSection& section )
{GUCEF_TRACE;

    CUnrealStripDataFlags sectionFlags;
    if ( !sectionFlags.Read( reader ) || sectionFlags.GetGlobalFlags() > 3 )
        return Fail( reader, __LINE__ );
    section.materialIndex = reader.ReadUInt16();
    section.baseIndex = reader.ReadUInt32();
    section.triangleCount = reader.ReadUInt32();
    if ( variant.sectionClothLodFlag )
        reader.ReadUInt8(); // cloth LOD enabled (not used)
    if ( variant.sectionRecompute )
        reader.ReadBool32();    // recompute tangents
    if ( variant.sectionRecomputeMask )
        reader.ReadUInt8();     // the vertex colour channel that masks tangent recomputation
    section.castShadow = reader.ReadBool32();
    if ( variant.sectionRayTracingFlag )
        reader.ReadBool32();
    section.baseVertexIndex = reader.ReadUInt32();

    // the vertices: position, tangent x and y, tangent z with the sign, four UV sets, colour, the bones and the weights
    const Int32 vertexCount = reader.ReadInt32();
    const UInt64 vertexBytes = 12 + 12 + 12 + 16 + 32 + 4 + variant.influences * ( ( variant.bones16 ? 2 : 1 ) + ( variant.weights16 ? 2 : 1 ) );
    if ( reader.HasError() || vertexCount < 0 || vertexCount > MaxVerticesPerSection || !reader.CheckCount( (UInt64) vertexCount, vertexBytes, "section vertices" ) )
        return Fail( reader, __LINE__ );
    section.vertices.resize( (size_t) vertexCount );
    for ( Int32 v=0; v<vertexCount; ++v )
    {
        CUnrealSkeletalMesh::SVertex& vertex = section.vertices[ (size_t) v ];
        for ( UInt32 c=0; c<3; ++c ) vertex.position[ c ] = reader.ReadFloat32();
        for ( UInt32 c=0; c<3; ++c ) vertex.tangentX[ c ] = reader.ReadFloat32();
        for ( UInt32 c=0; c<3; ++c ) vertex.tangentY[ c ] = reader.ReadFloat32();
        for ( UInt32 c=0; c<4; ++c ) vertex.tangentZ[ c ] = reader.ReadFloat32();
        for ( UInt32 u=0; u<CUnrealSkeletalMesh::MaxUvSets; ++u )
        {
            vertex.uv[ u ][ 0 ] = reader.ReadFloat32();
            vertex.uv[ u ][ 1 ] = reader.ReadFloat32();
        }
        // the colour is stored as B, G, R, A
        vertex.colour[ 2 ] = reader.ReadUInt8();
        vertex.colour[ 1 ] = reader.ReadUInt8();
        vertex.colour[ 0 ] = reader.ReadUInt8();
        vertex.colour[ 3 ] = reader.ReadUInt8();
        for ( UInt32 b=0; b<CUnrealSkeletalMesh::MaxInfluences; ++b )
            vertex.bones[ b ] = b >= variant.influences ? 0 : ( variant.bones16 ? reader.ReadUInt16() : (UInt16) reader.ReadUInt8() );
        for ( UInt32 b=0; b<CUnrealSkeletalMesh::MaxInfluences; ++b )
            vertex.weights[ b ] = b >= variant.influences ? 0 : ( variant.weights16 ? reader.ReadUInt16() : (UInt16) ( reader.ReadUInt8() * 257 ) );
    }
    if ( reader.HasError() )
        return Fail( reader, __LINE__ );

    // the flag for 16 bit bone indices came with them
    if ( variant.bones16 )
        reader.ReadBool32();
    const Int32 boneMapCount = reader.ReadInt32();
    if ( reader.HasError() || boneMapCount < 0 || boneMapCount > 65536 || !reader.CheckCount( (UInt64) boneMapCount, 2, "section bone map" ) )
        return Fail( reader, __LINE__ );
    section.boneMap.resize( (size_t) boneMapCount );
    for ( Int32 b=0; b<boneMapCount; ++b )
        section.boneMap[ (size_t) b ] = reader.ReadUInt16();
    const Int32 numVertices = reader.ReadInt32();
    const Int32 maxInfluences = reader.ReadInt32();
    if ( reader.HasError() || numVertices != vertexCount || maxInfluences < 1 || maxInfluences > (Int32) variant.influences )
        return Fail( reader, __LINE__ );
    section.maxInfluences = (UInt32) maxInfluences;

    // the cloth mapping of the vertices: a list per LOD of the cloth in UE 5, one list before. It ties the section to the cloth
    // simulation of the engine and is not needed: the vertices have bone weights as well
    section.clothVertexCount = 0;
    const Int32 clothLods = variant.clothMappingPerLod ? reader.ReadInt32() : 1;
    if ( reader.HasError() || clothLods < 0 || clothLods > MaxLods )
        return Fail( reader, __LINE__ );
    for ( Int32 c=0; c<clothLods; ++c )
    {
        const Int32 mappingCount = reader.ReadInt32();
        if ( reader.HasError() || mappingCount < 0 || !reader.CheckCount( (UInt64) mappingCount, ClothMappingBytes, "cloth mapping" ) ||
             !reader.Skip( (UInt64) mappingCount * ClothMappingBytes ) )
            return Fail( reader, __LINE__ );
        if ( mappingCount > 0 )
            section.clothVertexCount = (UInt32) vertexCount;
    }
    reader.ReadInt16();     // the cloth asset of the section
    CUnrealGuid clothGuid;
    reader.ReadGuid( clothGuid );
    reader.ReadInt32();     // its LOD
    const Int32 overlapping = reader.ReadInt32();
    if ( reader.HasError() || overlapping < 0 || !reader.CheckCount( (UInt64) overlapping, 8, "overlapping vertices" ) )
        return Fail( reader, __LINE__ );
    for ( Int32 o=0; o<overlapping; ++o )
    {
        reader.ReadInt32();
        const Int32 listCount = reader.ReadInt32();
        if ( reader.HasError() || listCount < 0 || !reader.CheckCount( (UInt64) listCount, 4, "overlapping vertex list" ) || !reader.Skip( (UInt64) listCount * 4 ) )
            return Fail( reader, __LINE__ );
    }
    section.disabled = reader.ReadBool32();
    reader.ReadInt32();     // generate up to LOD
    reader.ReadInt32();     // original data section
    reader.ReadInt32();     // chunked parent section
    return !reader.HasError();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

/** Skips bulk serialized array data: the size of an element, the count, the elements */
static bool
SkipBulkArray( CUnrealArchiveReader& reader, UInt32 expectedElementSize )
{GUCEF_TRACE;

    const Int32 elementSize = reader.ReadInt32();
    const Int32 count = reader.ReadInt32();
    if ( reader.HasError() || elementSize < 1 || count < 0 || ( 0 != expectedElementSize && (UInt32) elementSize != expectedElementSize ) )
        return false;
    return reader.CheckCount( (UInt64) count, (UInt64) elementSize, "bulk array" ) && reader.Skip( (UInt64) count * (UInt64) elementSize );
}

/*-------------------------------------------------------------------------*/

/** A packed normal: four bytes, each mapped from 0..255 to -1..1 */
static void
ReadPackedNormal( CUnrealArchiveReader& reader, Float32* out, UInt32 components )
{GUCEF_TRACE;

    for ( UInt32 c=0; c<4; ++c )
    {
        const Float32 value = (Float32) reader.ReadUInt8() / 127.5f - 1.0f;
        if ( c < components )
            out[ c ] = value;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshReader::ReadChunkedVertices( CUnrealArchiveReader& reader, bool soft, UInt32 influences, CUnrealSkeletalMesh::TVertexVector& vertices )
{GUCEF_TRACE;

    // position, the tangent basis as packed normals, four UV sets, the colour, then one bone (rigid) or the bones and the weights (soft)
    const Int32 count = reader.ReadInt32();
    const UInt64 vertexBytes = 12 + 12 + 32 + 4 + ( soft ? 2 * influences : 1 );
    if ( reader.HasError() || count < 0 || count > MaxVerticesPerSection || !reader.CheckCount( (UInt64) count, vertexBytes, soft ? "soft vertices" : "rigid vertices" ) )
        return Fail( reader, __LINE__ );
    const size_t first = vertices.size();
    vertices.resize( first + (size_t) count );
    for ( Int32 v=0; v<count; ++v )
    {
        CUnrealSkeletalMesh::SVertex& vertex = vertices[ first + (size_t) v ];
        memset( &vertex, 0, sizeof( vertex ) );
        for ( UInt32 c=0; c<3; ++c ) vertex.position[ c ] = reader.ReadFloat32();
        ReadPackedNormal( reader, vertex.tangentX, 3 );
        ReadPackedNormal( reader, vertex.tangentY, 3 );
        ReadPackedNormal( reader, vertex.tangentZ, 4 );
        vertex.tangentZ[ 3 ] = vertex.tangentZ[ 3 ] < 0.0f ? -1.0f : 1.0f;
        for ( UInt32 u=0; u<CUnrealSkeletalMesh::MaxUvSets; ++u )
        {
            vertex.uv[ u ][ 0 ] = reader.ReadFloat32();
            vertex.uv[ u ][ 1 ] = reader.ReadFloat32();
        }
        // the colour is stored as B, G, R, A
        vertex.colour[ 2 ] = reader.ReadUInt8();
        vertex.colour[ 1 ] = reader.ReadUInt8();
        vertex.colour[ 0 ] = reader.ReadUInt8();
        vertex.colour[ 3 ] = reader.ReadUInt8();
        if ( soft )
        {
            for ( UInt32 b=0; b<influences; ++b )
                vertex.bones[ b ] = reader.ReadUInt8();
            for ( UInt32 b=0; b<influences; ++b )
                vertex.weights[ b ] = (UInt16) ( reader.ReadUInt8() * 257 );
        }
        else
        {
            vertex.bones[ 0 ] = reader.ReadUInt8();
            vertex.weights[ 0 ] = 65535;
        }
    }
    return reader.HasError() ? Fail( reader, __LINE__ ) : true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshReader::ReadChunkedLods( CUnrealArchiveReader& reader, const SVariant& variant, bool hasVertexColors, CUnrealSkeletalMesh& mesh )
{GUCEF_TRACE;

    const Int32 lodCount = reader.ReadInt32();
    if ( reader.HasError() || lodCount < 1 || lodCount > MaxLods || mesh.GetMaterialSlots().empty() )
        return Fail( reader, __LINE__ );
    mesh.GetLods().resize( (size_t) lodCount );
    for ( Int32 l=0; l<lodCount; ++l )
    {
        mesh.GetLods()[ (size_t) l ].screenSize = 0.0f;
        if ( !ReadChunkedLod( reader, variant, hasVertexColors, l + 1 == lodCount, mesh.GetLods()[ (size_t) l ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

namespace {

/** A chunk of a level of detail: plain data of the function below */
class SChunk
{
    public:
    UInt32 baseVertexIndex;
    CUnrealSkeletalMesh::TVertexVector vertices;
    CUnrealSkeletalMesh::TUInt16Vector boneMap;
    UInt32 maxInfluences;
    bool hasCloth;

    SChunk( void ) : baseVertexIndex( 0 ), vertices(), boneMap(), maxInfluences( 0 ), hasCloth( false ) {}
};

}

/*-------------------------------------------------------------------------*/

bool
CUnrealSkeletalMeshReader::ReadChunkedLod( CUnrealArchiveReader& reader, const SVariant& variant, bool hasVertexColors, bool last, CUnrealSkeletalMesh::SLod& lod )
{GUCEF_TRACE;

    CUnrealStripDataFlags lodFlags;
    if ( !lodFlags.Read( reader ) || lodFlags.GetGlobalFlags() > 3 )
        return Fail( reader, __LINE__ );

    // the sections: material, the chunk with the vertices, the range of the indices, sorting, the cloth fields
    const Int32 sectionCount = reader.ReadInt32();
    if ( reader.HasError() || sectionCount < 1 || sectionCount > MaxSections || !reader.CheckCount( (UInt64) sectionCount, 15, "LOD sections" ) )
        return Fail( reader, __LINE__ );
    lod.sections.resize( (size_t) sectionCount );
    GUCEF::vector< UInt16 > chunkOfSection( (size_t) sectionCount, 0 );
    for ( Int32 s=0; s<sectionCount; ++s )
    {
        CUnrealSkeletalMesh::SSection& section = lod.sections[ (size_t) s ];
        CUnrealStripDataFlags sectionFlags;
        if ( !sectionFlags.Read( reader ) || sectionFlags.GetGlobalFlags() > 3 )
            return Fail( reader, __LINE__ );
        section.materialIndex = reader.ReadUInt16();
        chunkOfSection[ (size_t) s ] = reader.ReadUInt16();
        section.baseIndex = reader.ReadUInt32();
        section.triangleCount = reader.ReadUInt32();
        reader.ReadUInt8();     // triangle sorting
        section.castShadow = true;
        section.clothVertexCount = 0;
        section.disabled = false;
        if ( variant.chunkClothFields )
        {
            const UInt32 disabled = reader.ReadUInt32();
            reader.ReadInt16(); // the cloth section it corresponds to
            reader.ReadUInt8(); // cloth LOD enabled
            if ( disabled > 1 )
                return Fail( reader, __LINE__ );
            section.disabled = 1 == disabled;
        }
        if ( reader.HasError() )
            return Fail( reader, __LINE__ );
    }

    // the indices: their size (2 or 4 bytes) and the bulk serialized array
    if ( variant.chunkIndexCpuFlag && reader.ReadUInt32() > 1 )
        return Fail( reader, __LINE__ );
    const UInt8 indexSize = reader.ReadUInt8();
    const Int32 indexElementSize = reader.ReadInt32();
    const Int32 indexCount = reader.ReadInt32();
    if ( reader.HasError() || ( 2 != indexSize && 4 != indexSize ) || indexElementSize != (Int32) indexSize || indexCount < 0 || 0 != indexCount % 3 ||
         !reader.CheckCount( (UInt64) indexCount, indexSize, "LOD indices" ) )
        return Fail( reader, __LINE__ );
    lod.indices.resize( (size_t) indexCount );
    for ( Int32 i=0; i<indexCount; ++i )
        lod.indices[ (size_t) i ] = 2 == indexSize ? (UInt32) reader.ReadUInt16() : reader.ReadUInt32();

    const Int32 activeCount = reader.ReadInt32();
    if ( reader.HasError() || activeCount < 0 || !reader.CheckCount( (UInt64) activeCount, 2, "active bones" ) )
        return Fail( reader, __LINE__ );
    lod.activeBones.resize( (size_t) activeCount );
    for ( Int32 i=0; i<activeCount; ++i )
        lod.activeBones[ (size_t) i ] = reader.ReadUInt16();

    // the chunks: the first vertex, the rigid and the soft vertices, the bone map, the counts and the cloth data
    const Int32 chunkCount = reader.ReadInt32();
    if ( reader.HasError() || chunkCount < 1 || chunkCount > MaxSections )
        return Fail( reader, __LINE__ );
    GUCEF::vector< SChunk > chunks( (size_t) chunkCount );
    bool hasClothData = false;
    for ( Int32 c=0; c<chunkCount; ++c )
    {
        SChunk& chunk = chunks[ (size_t) c ];
        CUnrealStripDataFlags chunkFlags;
        if ( !chunkFlags.Read( reader ) || chunkFlags.GetGlobalFlags() > 3 || chunkFlags.IsEditorDataStripped() )
            return Fail( reader, __LINE__ );
        chunk.baseVertexIndex = reader.ReadUInt32();
        if ( !ReadChunkedVertices( reader, false, variant.influences, chunk.vertices ) )
            return false;
        const size_t rigidCount = chunk.vertices.size();
        if ( !ReadChunkedVertices( reader, true, variant.influences, chunk.vertices ) )
            return false;
        const Int32 boneMapCount = reader.ReadInt32();
        if ( reader.HasError() || boneMapCount < 0 || boneMapCount > 65536 || !reader.CheckCount( (UInt64) boneMapCount, 2, "chunk bone map" ) )
            return Fail( reader, __LINE__ );
        chunk.boneMap.resize( (size_t) boneMapCount );
        for ( Int32 b=0; b<boneMapCount; ++b )
            chunk.boneMap[ (size_t) b ] = reader.ReadUInt16();
        const Int32 numRigid = reader.ReadInt32();
        const Int32 numSoft = reader.ReadInt32();
        const Int32 maxInfluences = reader.ReadInt32();
        if ( reader.HasError() || numRigid != (Int32) rigidCount || numSoft != (Int32) ( chunk.vertices.size() - rigidCount ) || maxInfluences < 1 || maxInfluences > (Int32) variant.influences )
            return Fail( reader, __LINE__ );
        chunk.maxInfluences = (UInt32) maxInfluences;
        if ( variant.chunkClothFields )
        {
            // the APEX cloth mapping (64 bytes per vertex), the physical mesh vertices and normals, the cloth asset and its submesh
            const Int32 mappingCount = reader.ReadInt32();
            if ( reader.HasError() || mappingCount < 0 || !reader.CheckCount( (UInt64) mappingCount, ClothMappingBytes, "cloth mapping" ) || !reader.Skip( (UInt64) mappingCount * ClothMappingBytes ) )
                return Fail( reader, __LINE__ );
            hasClothData = hasClothData || mappingCount > 0;
            chunk.hasCloth = mappingCount > 0;
            for ( UInt32 a=0; a<2; ++a )
            {
                const Int32 count = reader.ReadInt32();
                if ( reader.HasError() || count < 0 || !reader.CheckCount( (UInt64) count, 12, "cloth physical mesh" ) || !reader.Skip( (UInt64) count * 12 ) )
                    return Fail( reader, __LINE__ );
            }
            reader.ReadInt16();
            reader.ReadInt16();
        }
        if ( reader.HasError() )
            return Fail( reader, __LINE__ );
    }

    reader.ReadInt32();     // size
    if ( !lodFlags.IsDataStrippedForServer() )
        reader.ReadUInt32();    // vertex count
    const Int32 requiredCount = reader.ReadInt32();
    if ( reader.HasError() || requiredCount < 0 || !reader.CheckCount( (UInt64) requiredCount, 2, "required bones" ) )
        return Fail( reader, __LINE__ );
    lod.requiredBones.resize( (size_t) requiredCount );
    for ( Int32 i=0; i<requiredCount; ++i )
        lod.requiredBones[ (size_t) i ] = reader.ReadUInt16();

    // the raw point indices (bulk data), the map of vertices to imported vertices, the highest imported vertex, the UV sets
    if ( !lodFlags.IsEditorDataStripped() )
    {
        CUnrealLegacyBulkData rawPoints;
        if ( !rawPoints.Read( reader, m_package->GetVersions() ) || !SkipInlinePayload( reader, rawPoints ) )
            return Fail( reader, __LINE__ );
    }
    const Int32 importMapCount = reader.ReadInt32();
    if ( reader.HasError() || importMapCount < 0 || !reader.CheckCount( (UInt64) importMapCount, 4, "imported vertex map" ) || !reader.Skip( (UInt64) importMapCount * 4 ) )
        return Fail( reader, __LINE__ );
    reader.ReadInt32();
    const UInt32 uvSets = reader.ReadUInt32();
    if ( reader.HasError() || uvSets < 1 || uvSets > CUnrealSkeletalMesh::MaxUvSets )
        return Fail( reader, __LINE__ );
    lod.uvSetCount = uvSets;

    // the render data follows: it is passed over to reach the next LOD model
    if ( !last && !lodFlags.IsDataStrippedForServer() )
    {
        // the GPU skin vertex buffer: strip flags, UV sets, full precision UVs, extra influences, extension and origin, the vertices
        CUnrealStripDataFlags bufferFlags;
        if ( !bufferFlags.Read( reader ) || !reader.Skip( 4 + 4 + ( 8 == variant.influences ? 4 : 0 ) + 12 + 12 ) || !SkipBulkArray( reader, 0 ) )
            return Fail( reader, __LINE__ );
        if ( hasVertexColors )
        {
            CUnrealStripDataFlags colourFlags;
            if ( !colourFlags.Read( reader ) )
                return Fail( reader, __LINE__ );
            reader.ReadUInt32();    // stride
            const UInt32 colourCount = reader.ReadUInt32();
            if ( reader.HasError() || ( colourCount > 0 && !SkipBulkArray( reader, 4 ) ) )
                return Fail( reader, __LINE__ );
        }
        // the adjacency indices, unless stripped (class flag 1)
        if ( 0 == ( lodFlags.GetClassFlags() & 1 ) )
        {
            const UInt8 adjacencySize = reader.ReadUInt8();
            if ( reader.HasError() || ( 2 != adjacencySize && 4 != adjacencySize ) || !SkipBulkArray( reader, adjacencySize ) )
                return Fail( reader, __LINE__ );
        }
        if ( hasClothData )
        {
            CUnrealStripDataFlags clothFlags;
            if ( !clothFlags.Read( reader ) || !SkipBulkArray( reader, 0 ) )
                return Fail( reader, __LINE__ );
        }
    }

    // each section takes the vertices, the bone map and the influences of its chunk
    for ( size_t s=0; s<lod.sections.size(); ++s )
    {
        CUnrealSkeletalMesh::SSection& section = lod.sections[ s ];
        if ( chunkOfSection[ s ] >= chunks.size() )
            return Fail( reader, __LINE__ );
        const SChunk& chunk = chunks[ chunkOfSection[ s ] ];
        section.baseVertexIndex = chunk.baseVertexIndex;
        section.vertices = chunk.vertices;
        section.boneMap = chunk.boneMap;
        section.maxInfluences = chunk.maxInfluences;
        section.clothVertexCount = chunk.hasCloth ? (UInt32) chunk.vertices.size() : 0;
        if ( (UInt64) section.baseIndex + (UInt64) section.triangleCount * 3 > lod.indices.size() )
            return Fail( reader, __LINE__ );
        for ( UInt32 i=0; i<section.triangleCount * 3; ++i )
        {
            const UInt32 index = lod.indices[ section.baseIndex + i ];
            if ( index < section.baseVertexIndex || index - section.baseVertexIndex >= section.vertices.size() )
                return Fail( reader, __LINE__ );
        }
        for ( size_t v=0; v<section.vertices.size(); ++v )
            for ( UInt32 b=0; b<CUnrealSkeletalMesh::MaxInfluences; ++b )
                if ( section.vertices[ v ].weights[ b ] > 0 && section.vertices[ v ].bones[ b ] >= section.boneMap.size() )
                    return Fail( reader, __LINE__ );
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  assetpluginUNREAL_TestApp: Tests of the skeletal mesh reader and the mesh and material importer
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
#include <algorithm>
#include <stdlib.h>
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPROPERTYREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H
#include "assetpluginUNREAL_CUnrealMaterialMapper.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALMAPPER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#include "assetpluginUNREAL_CUnrealMaterialInstanceReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMATERIALINSTANCEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALIMPORTER_H
#include "assetpluginUNREAL_CUnrealImporter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALIMPORTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALIMPORTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCUSTOMVERSIONIDS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMORPHTARGETREADER_H
#include "assetpluginUNREAL_CUnrealMorphTargetReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMORPHTARGETREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMORPHTARGETREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#include "TestUnrealSupport.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMETAHUMANCHARACTER_H
#include "assetpluginUNREAL_CUnrealMetaHumanCharacter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMETAHUMANCHARACTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMETAHUMANCHARACTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHARACTERASSEMBLER_H
#include "assetpluginUNREAL_CUnrealCharacterAssembler.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHARACTERASSEMBLER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALCHARACTERASSEMBLER_H ? */

#include "TestUnrealMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;
using namespace GUCEF::ASSETCONVERTER;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The combination of fields that differ between engine releases */
struct SLayout
{
    bool doubles;
    UInt32 materialSlotWords;
    bool rayTracingFlag;
    bool weights16;
    bool modelStripFlags;
    UInt32 importedInfos;           /**< imported mesh infos per LOD: the parts of the import (several in packages of UE 5.4) */
    bool ue4Package;                /**< a UE 4 package: no imported mesh infos (set by BuildMeshPackage) */
    UInt32 clothLods;               /**< cloth mapping lists of the first section (UE 5), or one list when not 0 (UE 4) */
    bool release424;                /**< the 4.24 form: cloth LOD byte, no recompute mask, 8 influences of 8 bit, bulk data LOD tail */
};

/*-------------------------------------------------------------------------*/

static void
WriteVertex( CTestByteWriter& w, UInt32 section, UInt32 i, bool weights16, bool release424 )
{
    const Float32 base = (Float32) ( section * 10 + i );
    w.F32( base ); w.F32( base * 2.0f ); w.F32( base * 3.0f );                  // position
    w.F32( 1.0f ); w.F32( 0.0f ); w.F32( 0.0f );                                // tangent x
    w.F32( 0.0f ); w.F32( 1.0f ); w.F32( 0.0f );                                // tangent y
    w.F32( 0.0f ); w.F32( 0.0f ); w.F32( 1.0f ); w.F32( 0 == i % 2 ? 1.0f : -1.0f );     // tangent z and the sign
    for ( UInt32 u=0; u<4; ++u )
    {
        w.F32( 0 == u ? (Float32) i * 0.25f : 0.0f );
        w.F32( 0 == u ? 0.5f : 0.0f );
    }
    w.U8( 30 ); w.U8( 20 ); w.U8( (UInt8) ( 10 * i ) ); w.U8( 255 );          // B, G, R, A
    const UInt32 influences = release424 ? 8 : 12;
    for ( UInt32 b=0; b<influences; ++b )
    {
        if ( release424 ) w.U8( b < 2 ? (UInt8) b : 0 ); else w.U16( b < 2 ? (UInt16) b : 0 );
    }
    for ( UInt32 b=0; b<influences; ++b )
    {
        const UInt16 weight = 0 == b ? 40000 : ( 1 == b ? 25535 : 0 );
        if ( weights16 ) w.U16( weight ); else w.U8( (UInt8) ( weight / 257 ) );
    }
}

/*-------------------------------------------------------------------------*/

/** One section: 'vertices' vertices from 'baseVertex', 'triangles' triangles from index 'baseIndex' */
static void
WriteSection( CTestByteWriter& w, const SLayout& layout, UInt32 sectionId, UInt32 material, UInt32 baseIndex, UInt32 triangles, UInt32 baseVertex, UInt32 vertices, UInt32 influences, UInt32 boneMapCount )
{
    w.U8( 0 ); w.U8( 0 );                           // strip flags
    w.U16( (UInt16) material );
    w.U32( baseIndex );
    w.U32( triangles );
    if ( layout.release424 ) w.U8( 0xCD );          // cloth LOD (an uninitialised byte, as the engine wrote it)
    w.Bool32( false );                              // recompute tangents
    if ( !layout.release424 ) w.U8( 3 );            // colour channel
    w.Bool32( true );                               // cast shadow
    if ( layout.rayTracingFlag ) w.Bool32( true );
    w.U32( baseVertex );
    w.I32( (Int32) vertices );
    for ( UInt32 i=0; i<vertices; ++i )
        WriteVertex( w, sectionId, i, layout.weights16, layout.release424 );
    if ( !layout.release424 ) w.Bool32( false );    // 16 bit bone indices
    w.I32( (Int32) boneMapCount );
    for ( UInt32 b=0; b<boneMapCount; ++b )
        w.U16( (UInt16) ( 1 == boneMapCount ? 0 : ( b + 1 ) % 3 ) );
    w.I32( (Int32) vertices );
    w.I32( (Int32) influences );
    const bool cloth = layout.clothLods > 0 && 0 == sectionId;
    if ( !layout.ue4Package )
        w.I32( cloth ? (Int32) layout.clothLods : 0 );      // lists of cloth mapping data
    for ( UInt32 c=0; c<( layout.ue4Package ? 1U : ( cloth ? layout.clothLods : 0U ) ); ++c )
    {
        w.I32( cloth ? (Int32) vertices : 0 );
        for ( UInt32 i=0; cloth && i<vertices; ++i )
        {
            for ( UInt32 f=0; f<12; ++f )
                w.F32( (Float32) f * 0.25f );       // three barycentric coordinates with their distance
            for ( UInt32 f=0; f<4; ++f )
                w.U16( (UInt16) f );
            w.F32( 1.0f );
            w.U32( 0 );
        }
    }
    w.U16( cloth ? 0 : 0xFFFF );
    w.Zero( 16 );
    w.I32( -1 );
    w.I32( 1 );                                     // overlapping vertices: one entry
    w.I32( 0 ); w.I32( 2 ); w.I32( 0 ); w.I32( 1 );
    w.Bool32( false );                              // disabled
    w.I32( -1 ); w.I32( 0 ); w.I32( -1 );
}

/*-------------------------------------------------------------------------*/

static void
WriteLod( CTestByteWriter& w, CTestNames& names, const SLayout& layout, bool second )
{
    w.U8( 0 ); w.U8( 0 );                           // strip flags
    if ( !second )
    {
        w.I32( 2 );
        WriteSection( w, layout, 0, 0, 0, 2, 0, 4, 2, 2 );
        WriteSection( w, layout, 1, 1, 6, 1, 4, 3, 1, 1 );
    }
    else
    {
        w.I32( 1 );
        WriteSection( w, layout, 0, 0, 0, 1, 0, 3, 2, 3 );
    }
    // the user data of the sections
    const UInt32 sections = second ? 1 : 2;
    w.I32( (Int32) sections );
    for ( UInt32 s=0; s<sections; ++s )
    {
        w.I32( (Int32) s );
        w.U8( 0 ); w.U8( 0 ); w.Bool32( false );
        if ( !layout.release424 ) w.U8( 3 );
        w.Bool32( true );
        if ( layout.rayTracingFlag ) w.Bool32( true );
        w.Bool32( false ); w.I32( -1 ); w.U16( 0xFFFF ); w.Zero( 16 ); w.I32( -1 );
    }
    // the indices
    if ( !second )
    {
        const UInt32 indices[] = { 0, 1, 2, 2, 1, 3, 4, 5, 6 };
        w.I32( 9 );
        for ( UInt32 i=0; i<9; ++i ) w.U32( indices[ i ] );
    }
    else
    {
        w.I32( 3 ); w.U32( 0 ); w.U32( 1 ); w.U32( 2 );
    }
    w.I32( 2 ); w.U16( 0 ); w.U16( 1 );             // active bones
    if ( !layout.ue4Package )
        w.I32( (Int32) layout.importedInfos );      // imported mesh infos (UE 5): name, vertex count, first imported vertex
    for ( UInt32 i=0; i<layout.importedInfos; ++i )
    {
        names.WriteName( w, "Part_" + CORE::UInt32ToString( i ) );
        w.I32( 2 + (Int32) i );
        w.I32( 5 * (Int32) i );
    }
    w.I32( 0 );                                     // size
    w.I32( second ? 3 : 7 );                        // vertex count
    w.I32( 3 ); w.U16( 0 ); w.U16( 1 ); w.U16( 2 ); // required bones
    if ( layout.release424 )
    {
        // the raw point indices as inline bulk data, the raw mesh as bulk data at the end of the file with its guid and hash flag
        w.U32( 0x40 ); w.I32( 1 ); w.I32( 4 ); w.I64( 0 ); w.I32( 0 );
        w.U8( 0 ); w.U8( 0 );
        w.U32( 0x01 ); w.I32( 0 ); w.I32( 0 ); w.I64( 4 );
        w.Zero( 16 ); w.Bool32( false );
    }
    else
    {
        if ( layout.ue4Package )
        {
            w.U32( 0x01 ); w.I32( 1 ); w.I32( 4 ); w.I64( 0 );  // raw point indices: bulk data at the end of the file (UE 4)
        }
        else
        {
            w.I32( 1 ); w.I32( 0 );                 // raw point indices (UE 5)
        }
        w.Str( "A1F7003559E431EB83122131C8550394" );
        w.Bool32( true ); w.Bool32( false );
    }
    w.I32( 1 ); w.I32( 0 ); w.I32( 0 );             // vertex to imported vertex map and the highest imported vertex
    w.I32( 1 );                                     // UV sets
    w.I32( 0 );                                     // skin weight profiles
}

/*-------------------------------------------------------------------------*/

static void
WriteSkeletalMeshNative( CTestByteWriter& w, CTestNames& names, const SLayout& layout, bool exportNames )
{
    w.Bool32( false );                              // no object guid
    w.U8( 0 ); w.U8( 0 );                           // strip flags
    const Float64 bounds[] = { 1.0, 2.0, 3.0, 40.0, 50.0, 60.0, 90.0 };
    for ( UInt32 i=0; i<7; ++i )
    {
        if ( layout.doubles ) w.F64( bounds[ i ] ); else w.F32( (Float32) bounds[ i ] );
    }
    w.I32( 2 );                                     // material slots
    const char* slotNames[] = { "body_mat", "head_mat" };
    for ( UInt32 m=0; m<2; ++m )
    {
        w.I32( -3 );
        names.WriteName( w, slotNames[ m ] );
        w.Bool32( true );
        names.WriteName( w, CORE::CString( slotNames[ m ] ) + "_imported" );
        // the texture streaming data: initialised, density override (older), four UV densities, and a word that newer releases add
        w.Bool32( true );
        if ( layout.materialSlotWords >= 6 ) w.Bool32( false );
        w.F32( 1.5f ); w.F32( 0.0f ); w.F32( 0.0f ); w.F32( 0.0f );
        if ( layout.materialSlotWords >= 7 ) w.I32( 0 );
    }
    // the reference skeleton: root, spine below it, head below the spine
    const char* boneNames[] = { "root", "spine_01", "head" };
    w.I32( 3 );
    for ( UInt32 b=0; b<3; ++b )
    {
        names.WriteName( w, boneNames[ b ] );
        w.I32( (Int32) b - 1 );
        if ( exportNames ) w.Str( boneNames[ b ] );
    }
    w.I32( 3 );
    for ( UInt32 b=0; b<3; ++b )
    {
        const Float64 pose[] = { 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, (Float64) b * 10.0, 1.0, 1.0, 1.0 };
        for ( UInt32 i=0; i<10; ++i )
        {
            if ( layout.doubles ) w.F64( pose[ i ] ); else w.F32( (Float32) pose[ i ] );
        }
    }
    w.I32( 3 );
    for ( UInt32 b=0; b<3; ++b ) { names.WriteName( w, boneNames[ b ] ); w.I32( (Int32) b ); }

    // the model
    if ( layout.modelStripFlags ) { w.U8( 0 ); w.U8( 0 ); }
    w.I32( 2 );
    WriteLod( w, names, layout, false );
    WriteLod( w, names, layout, true );
    w.Zero( 40 );                                   // the model guid and what follows: not read
}

/*-------------------------------------------------------------------------*/

static void
BuildMeshPackage( Int32 legacy, Int32 ue4, Int32 ue5, const SLayout& layout, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    SLayout packageLayout = layout;
    packageLayout.ue4Package = 0 == ue5;
    if ( layout.release424 )
    {
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::SkeletalMeshCustomVersion(), 17 ) );
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::RecomputeTangentCustomVersion(), 1 ) );
    }
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SkeletalMesh" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter props( body, writer.names, writer.ue4, writer.ue5 );
    props.None();
    const Int64 scriptEnd = (Int64) body.Size();
    WriteSkeletalMeshNative( body, writer.names, packageLayout, true );
    writer.AddExport( -2, 0, "SK_Test", body, scriptEnd );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

static bool
CheckMesh( const CUnrealSkeletalMesh& mesh, const SLayout& layout )
{
    if ( mesh.GetName() != "SK_Test" || mesh.GetMaterialSlots().size() != 2 || mesh.GetSkeleton().GetBones().size() != 3 || mesh.GetLods().size() != 2 )
        return false;
    if ( mesh.GetMaterialSlots()[ 1 ].slotName != "head_mat" || mesh.GetMaterialSlots()[ 0 ].importedSlotName != "body_mat_imported" )
        return false;
    if ( mesh.GetBoundsOrigin( 0 ) != 1.0 || mesh.GetBoundsExtent( 2 ) != 60.0 || mesh.GetBoundsRadius() != 90.0 )
        return false;
    const CUnrealReferenceSkeleton::TBoneVector& bones = mesh.GetSkeleton().GetBones();
    if ( bones[ 0 ].name != "root" || bones[ 2 ].parent != 1 || bones[ 2 ].translation[ 2 ] != 20.0 || bones[ 1 ].rotation[ 3 ] != 1.0 || mesh.GetSkeleton().FindBone( "head" ) != 2 )
        return false;
    const CUnrealSkeletalMesh::SLod& lod0 = mesh.GetLods()[ 0 ];
    if ( lod0.sections.size() != 2 || lod0.indices.size() != 9 || lod0.indices[ 8 ] != 6 || lod0.requiredBones.size() != 3 || lod0.activeBones.size() != 2 )
        return false;
    const CUnrealSkeletalMesh::SSection& s1 = lod0.sections[ 1 ];
    if ( s1.materialIndex != 1 || s1.baseIndex != 6 || s1.baseVertexIndex != 4 || s1.vertices.size() != 3 || s1.maxInfluences != 1 || s1.boneMap.size() != 1 )
        return false;
    const CUnrealSkeletalMesh::SVertex& v = lod0.sections[ 0 ].vertices[ 3 ];
    if ( v.position[ 0 ] != 3.0f || v.position[ 2 ] != 9.0f || v.tangentZ[ 3 ] != -1.0f || v.uv[ 0 ][ 0 ] != 0.75f || v.colour[ 0 ] != 30 || v.colour[ 2 ] != 30 || v.colour[ 3 ] != 255 )
        return false;
    // 8 bit weights are widened: 155 * 257 is not 40000 but within one step of it
    const Int32 w0 = v.weights[ 0 ];
    if ( layout.weights16 ? 40000 != w0 : abs( w0 - 40000 ) > 257 )
        return false;
    if ( layout.release424 && ( 0 != v.weights[ 8 ] || 0 != v.bones[ 8 ] ) )
        return false;
    if ( v.bones[ 1 ] != 1 || mesh.GetLods()[ 1 ].sections.size() != 1 || mesh.GetLods()[ 1 ].sections[ 0 ].boneMap.size() != 3 || mesh.GetLods()[ 1 ].uvSetCount != 1 )
        return false;
    return mesh.GetVertexCount( 0 ) == 7 && mesh.GetTriangleCount( 0 ) == 3 && mesh.GetVertexCount( 1 ) == 3;
}

/*-------------------------------------------------------------------------*/

static bool
ReadMeshFromBytes( const GUCEF::vector< UInt8 >& bytes, CUnrealSkeletalMesh& mesh, CORE::CString& problem )
{
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "mesh.uasset" ) )
    {
        problem = package.GetError();
        return false;
    }
    CUnrealSkeletalMeshReader reader;
    const bool ok = package.GetExports().size() > 0 && reader.Read( package, 0, mesh );
    if ( !ok )
        problem = reader.GetError();
    return ok;
}

/*-------------------------------------------------------------------------*/

static UInt32
CountReportItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
{
    UInt32 count = 0;
    const CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
        for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            if ( entries[ e ].items[ i ].kind == kind && entries[ e ].items[ i ].message.HasSubstr( text ) >= 0 )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

/** The bounding box of the first LOD of a normalised scene, in metres */
static void
SceneBounds( const CAssetScene& scene, Float32* low, Float32* high )
{
    for ( UInt32 i=0; i<3; ++i ) { low[ i ] = 1e30f; high[ i ] = -1e30f; }
    if ( scene.meshes.empty() )
        return;
    for ( size_t s=0; s<scene.meshes[ 0 ].subMeshes.size(); ++s )
    {
        const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ s ];
        for ( size_t v=0; v<subMesh.positions.size() / 3; ++v )
            for ( UInt32 c=0; c<3; ++c )
            {
                if ( subMesh.positions[ v * 3 + c ] < low[ c ] ) low[ c ] = subMesh.positions[ v * 3 + c ];
                if ( subMesh.positions[ v * 3 + c ] > high[ c ] ) high[ c ] = subMesh.positions[ v * 3 + c ];
            }
    }
}

/*-------------------------------------------------------------------------*/

/** The share of the triangles of the first LOD whose winding agrees with the vertex normals: close to 1 when the winding is right */
static Float32
WindingAgreement( const CAssetScene& scene )
{
    UInt64 agree = 0;
    UInt64 total = 0;
    if ( scene.meshes.empty() )
        return 0.0f;
    for ( size_t s=0; s<scene.meshes[ 0 ].subMeshes.size(); ++s )
    {
        const CAssetSubMesh& m = scene.meshes[ 0 ].subMeshes[ s ];
        for ( size_t t=0; t+2<m.indices.size(); t+=3 )
        {
            const Float32* a = &m.positions[ m.indices[ t ] * 3 ];
            const Float32* b = &m.positions[ m.indices[ t + 1 ] * 3 ];
            const Float32* c = &m.positions[ m.indices[ t + 2 ] * 3 ];
            const Float32 e1[ 3 ] = { b[ 0 ] - a[ 0 ], b[ 1 ] - a[ 1 ], b[ 2 ] - a[ 2 ] };
            const Float32 e2[ 3 ] = { c[ 0 ] - a[ 0 ], c[ 1 ] - a[ 1 ], c[ 2 ] - a[ 2 ] };
            const Float32 n[ 3 ] = { e1[ 1 ] * e2[ 2 ] - e1[ 2 ] * e2[ 1 ], e1[ 2 ] * e2[ 0 ] - e1[ 0 ] * e2[ 2 ], e1[ 0 ] * e2[ 1 ] - e1[ 1 ] * e2[ 0 ] };
            Float32 vertexNormal[ 3 ] = { 0, 0, 0 };
            for ( UInt32 k=0; k<3; ++k )
                for ( UInt32 c3=0; c3<3; ++c3 )
                    vertexNormal[ c3 ] += m.normals[ m.indices[ t + k ] * 3 + c3 ];
            const Float32 dot = n[ 0 ] * vertexNormal[ 0 ] + n[ 1 ] * vertexNormal[ 1 ] + n[ 2 ] * vertexNormal[ 2 ];
            if ( 0.0f == dot )
                continue;
            ++total;
            if ( dot > 0.0f )
                ++agree;
        }
    }
    return total > 0 ? (Float32) agree / (Float32) total : 0.0f;
}

/*-------------------------------------------------------------------------*/

/** Reads the skeletal meshes of a package, converts the first LOD of each and describes it in one line */
static bool
DescribeMeshesOfPackage( const CORE::CString& vfsPath, const CORE::CString& label, CORE::CString& text, UInt32& meshCount, bool checkWinding )
{
    CUnrealPackage package;
    if ( !package.Open( vfsPath ) )
        return false;
    bool ok = true;
    for ( size_t e=0; e<package.GetExports().size(); ++e )
    {
        if ( !package.GetExports()[ e ].outerIndex.IsNull() || "SkeletalMesh" != package.GetClassName( package.GetExports()[ e ] ) )
            continue;
        CUnrealSkeletalMeshReader reader;
        CUnrealSkeletalMesh mesh;
        if ( !reader.Read( package, (UInt32) e, mesh ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Skeletal mesh " << label << " failed: " << reader.GetError() );
            text += label + " | FAILED " + reader.GetError() + "\n";
            ok = false;
            continue;
        }
        ++meshCount;
        CAssetScene scene;
        scene.coordinateSystem = CUnrealSkeletalMeshConverter::GetCoordinateSystem();
        CConversionReport report;
        GUCEF::vector< Int32 > slots( mesh.GetMaterialSlots().size(), -1 );
        UInt32 root = 0;
        ok = CUnrealSkeletalMeshConverter::AddToScene( mesh, slots, scene, report, root ) && ok;
        ok = CAssetNormaliser::Normalise( scene, report ) && ok;
        Float32 low[ 3 ];
        Float32 high[ 3 ];
        SceneBounds( scene, low, high );
        const Float32 agreement = WindingAgreement( scene );
        if ( checkWinding && agreement < 0.9f )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Skeletal mesh " << label << ": the winding agrees with the normals for " << agreement << " of the triangles" );
            ok = false;
        }
        CORE::CString screenSizes;
        for ( size_t l=0; l<mesh.GetLods().size(); ++l )
            screenSizes += ( 0 == l ? "" : "/" ) + CORE::Int32ToString( (Int32) ( mesh.GetLods()[ l ].screenSize * 1000.0f + 0.5f ) );
        UInt32 facial = 0;
        for ( size_t b=0; b<mesh.GetSkeleton().GetBones().size(); ++b )
            if ( mesh.GetSkeleton().GetBones()[ b ].name.HasSubstr( "FACIAL_" ) == 0 )
                ++facial;
        text += label + " | bones " + CORE::UInt64ToString( mesh.GetSkeleton().GetBones().size() ) + " facial " + CORE::UInt32ToString( facial ) + " | slots " + CORE::UInt64ToString( mesh.GetMaterialSlots().size() ) + " | lods " + CORE::UInt64ToString( mesh.GetLods().size() ) +
                " | lod0 vertices " + CORE::UInt32ToString( mesh.GetVertexCount( 0 ) ) + " triangles " + CORE::UInt32ToString( mesh.GetTriangleCount( 0 ) ) + " sections " + CORE::UInt64ToString( mesh.GetLods()[ 0 ].sections.size() ) +
                " uv " + CORE::UInt32ToString( mesh.GetLods()[ 0 ].uvSetCount ) + " | screen sizes " + screenSizes + " | size cm " + CORE::Int32ToString( (Int32) ( ( high[ 0 ] - low[ 0 ] ) * 100.0f + 0.5f ) ) + " x " + CORE::Int32ToString( (Int32) ( ( high[ 1 ] - low[ 1 ] ) * 100.0f + 0.5f ) ) +
                " x " + CORE::Int32ToString( (Int32) ( ( high[ 2 ] - low[ 2 ] ) * 100.0f + 0.5f ) ) + " | " + CORE::CString( agreement > 0.9f ? "winding ok" : "winding check" ) + "\n";
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

/** One line per material of a mount: the chain and what was resolved */
static void
DescribeMaterial( const CORE::CString& vfsPath, const CUnrealObjectPathResolver& resolver, CORE::CString& text, UInt32& resolvedCount, UInt32& problemCount )
{
    CUnrealResolvedMaterial resolved;
    const bool ok = CUnrealMaterialInstanceReader::Resolve( vfsPath, resolver, resolved );
    text += CORE::ExtractFilename( vfsPath ) + " | " + ( ok ? "ok" : "FAILED" ) + " | chain " + CORE::UInt64ToString( resolved.chain.size() ) + " | master " + ( resolved.masterPath.IsNULLOrEmpty() ? CORE::CString( "none" ) : CORE::ExtractFilename( resolved.masterPath ) ) +
            " | scalars " + CORE::UInt64ToString( resolved.scalars.size() ) + " colours " + CORE::UInt64ToString( resolved.colours.size() ) + " textures " + CORE::UInt64ToString( resolved.textures.size() ) + " switches " + CORE::UInt64ToString( resolved.switches.size() ) +
            " | blend " + resolved.blendMode + " shading " + resolved.shadingModel + " two sided " + ( resolved.twoSided ? "yes" : "no" ) + " | problems " + CORE::UInt64ToString( resolved.problems.size() ) + "\n";
    for ( size_t p=0; p<resolved.problems.size(); ++p )
        text += "    problem: " + resolved.problems[ p ] + "\n";
    if ( ok ) ++resolvedCount;
    problemCount += (UInt32) resolved.problems.size();
}

/*-------------------------------------------------------------------------*/

/** Writes a property tree as indented text: the way to look at what a package holds */
static void
DumpNode( const CORE::CDataNode& node, UInt32 depth, CORE::CString& text )
{
    if ( depth > 10 )
        return;
    CORE::CString value = node.GetValue().AsString();
    if ( value.Length() > 100 )
        value = value.SubstrFromRange( 0, 100 );
    for ( UInt32 pad=0; pad<depth * 2; ++pad )
        text += " ";
    text += node.GetName() + " [" + node.GetAttributeValue( "type" ).AsString() + "]";
    if ( !value.IsNULLOrEmpty() )
        text += " = " + value;
    const CORE::CString path = node.GetAttributeValue( "path" ).AsString();
    if ( !path.IsNULLOrEmpty() )
        text += " path " + path;
    // the values of native structs are attributes
    const char* const components[] = { "default", "R", "G", "B", "A", "X", "Y", "Z", "W" };
    for ( UInt32 c=0; c<sizeof( components ) / sizeof( components[ 0 ] ); ++c )
        if ( GUCEF_NULL != node.GetAttribute( components[ c ] ) )
            text += CORE::CString( " " ) + components[ c ] + "=" + node.GetAttributeValue( components[ c ] ).AsString();
    text += "\n";
    UInt32 shown = 0;
    CORE::CDataNode::const_iterator c = node.ConstBegin();
    while ( c != node.ConstEnd() && shown < 60 )
    {
        DumpNode( **c, depth + 1, text );
        ++c;
        ++shown;
    }
}

/*-------------------------------------------------------------------------*/

/** A vertex of the chunked layout: position, packed tangent basis, four UV sets, colour, then one bone or 8 / 4 bones and weights */
static void
WriteChunkedVertex( CTestByteWriter& w, UInt32 chunk, UInt32 i, bool soft, UInt32 influences )
{
    const Float32 base = (Float32) ( chunk * 10 + i );
    w.F32( base ); w.F32( base * 2.0f ); w.F32( base * 3.0f );
    w.U8( 255 ); w.U8( 128 ); w.U8( 128 ); w.U8( 128 );        // tangent x: +x
    w.U8( 128 ); w.U8( 255 ); w.U8( 128 ); w.U8( 128 );        // tangent y: +y
    w.U8( 128 ); w.U8( 128 ); w.U8( 255 ); w.U8( 0 == i % 2 ? 255 : 0 );   // tangent z: +z, the sign in w
    for ( UInt32 u=0; u<4; ++u )
    {
        w.F32( 0 == u ? (Float32) i * 0.25f : 0.0f );
        w.F32( 0 == u ? 0.5f : 0.0f );
    }
    w.U8( 30 ); w.U8( 20 ); w.U8( (UInt8) ( 10 * i ) ); w.U8( 255 );
    if ( !soft )
    {
        w.U8( 1 );
        return;
    }
    for ( UInt32 b=0; b<influences; ++b ) w.U8( b < 2 ? (UInt8) b : 0 );
    for ( UInt32 b=0; b<influences; ++b ) w.U8( 0 == b ? 155 : ( 1 == b ? 100 : 0 ) );
}

/*-------------------------------------------------------------------------*/

/** A chunk: 'rigid' rigid and 'soft' soft vertices from 'baseVertex' */
static void
WriteChunk( CTestByteWriter& w, UInt32 chunk, UInt32 baseVertex, UInt32 rigid, UInt32 soft, UInt32 influences, UInt32 boneMapCount )
{
    w.U8( 0 ); w.U8( 0 );
    w.U32( baseVertex );
    w.I32( (Int32) rigid );
    for ( UInt32 i=0; i<rigid; ++i ) WriteChunkedVertex( w, chunk, i, false, influences );
    w.I32( (Int32) soft );
    for ( UInt32 i=0; i<soft; ++i ) WriteChunkedVertex( w, chunk, rigid + i, true, influences );
    w.I32( (Int32) boneMapCount );
    for ( UInt32 b=0; b<boneMapCount; ++b ) w.U16( (UInt16) ( b % 3 ) );
    w.I32( (Int32) rigid ); w.I32( (Int32) soft ); w.I32( 2 );
    w.I32( 0 ); w.I32( 0 ); w.I32( 0 );             // cloth mapping, physical mesh vertices and normals
    w.U16( 0xFFFF ); w.U16( 0xFFFF );
}

/*-------------------------------------------------------------------------*/

/** A LOD model of the releases before 4.13: sections that refer to chunks, the indices, the chunks, and the render data */
static void
WriteChunkedLod( CTestByteWriter& w, UInt32 influences, bool second, bool last )
{
    w.U8( 0 ); w.U8( 0 );
    const UInt32 sections = second ? 1 : 2;
    w.I32( (Int32) sections );
    for ( UInt32 s=0; s<sections; ++s )
    {
        w.U8( 0 ); w.U8( 0 );
        w.U16( (UInt16) s ); w.U16( (UInt16) s );   // material, chunk
        w.U32( 0 == s ? 0 : 6 ); w.U32( 0 == s && !second ? 2 : 1 );
        w.U8( 0 );                                  // triangle sorting
        w.Bool32( false ); w.U16( 0xFFFF ); w.U8( 0xCD );
    }
    const UInt16 indices[] = { 0, 1, 2, 2, 1, 3, 4, 5, 6 };
    const UInt32 indexCount = second ? 3 : 9;
    w.U8( 2 ); w.I32( 2 ); w.I32( (Int32) indexCount );
    for ( UInt32 i=0; i<indexCount; ++i ) w.U16( indices[ i ] );
    w.I32( 2 ); w.U16( 0 ); w.U16( 1 );             // active bones
    w.I32( (Int32) sections );
    if ( second )
        WriteChunk( w, 0, 0, 0, 3, influences, 3 );
    else
    {
        WriteChunk( w, 0, 0, 2, 2, influences, 2 );
        WriteChunk( w, 1, 4, 0, 3, influences, 2 );
    }
    const UInt32 vertices = second ? 3 : 7;
    w.I32( 0 ); w.U32( vertices );                  // size, vertex count
    w.I32( 3 ); w.U16( 0 ); w.U16( 1 ); w.U16( 2 ); // required bones
    w.U32( 0x01 ); w.I32( (Int32) vertices ); w.I32( (Int32) vertices * 4 ); w.I64( 0 );    // raw point indices at the end of the file
    w.I32( (Int32) vertices );
    for ( UInt32 i=0; i<vertices; ++i ) w.I32( (Int32) i );
    w.I32( (Int32) vertices - 1 );
    w.U32( 1 );                                     // UV sets
    if ( last )
        return;
    // the render data: the GPU skin vertex buffer and the adjacency indices
    w.U8( 0 ); w.U8( 0 );
    w.U32( 1 ); w.Bool32( false );
    if ( 8 == influences ) w.Bool32( false );
    w.F32( 1.0f ); w.F32( 1.0f ); w.F32( 1.0f ); w.F32( 0.0f ); w.F32( 0.0f ); w.F32( 0.0f );
    w.I32( 32 ); w.I32( (Int32) vertices ); w.Zero( 32 * vertices );
    w.U8( 2 ); w.I32( 2 ); w.I32( (Int32) indexCount * 4 ); w.Zero( 2 * indexCount * 4 );
}

/*-------------------------------------------------------------------------*/

static void
BuildChunkedMeshPackage( UInt32 influences, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -5, 451, 0 );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SkeletalMesh" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter props( body, writer.names, writer.ue4, writer.ue5 );
    props.None();
    const Int64 scriptEnd = (Int64) body.Size();
    body.Bool32( false );
    body.U8( 0 ); body.U8( 0 );
    const Float32 bounds[] = { 1.0f, 2.0f, 3.0f, 40.0f, 50.0f, 60.0f, 90.0f };
    for ( UInt32 i=0; i<7; ++i ) body.F32( bounds[ i ] );
    body.I32( 2 );                                  // material slots: the material and the shadow casting flag
    body.I32( -3 ); body.Bool32( true );
    body.I32( -3 ); body.Bool32( false );
    const char* boneNames[] = { "root", "spine_01", "head" };
    body.I32( 3 );
    for ( UInt32 b=0; b<3; ++b ) { writer.names.WriteName( body, boneNames[ b ] ); body.I32( (Int32) b - 1 ); body.Str( boneNames[ b ] ); }
    body.I32( 3 );
    for ( UInt32 b=0; b<3; ++b )
    {
        const Float32 pose[] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, (Float32) b * 10.0f, 1.0f, 1.0f, 1.0f };
        for ( UInt32 i=0; i<10; ++i ) body.F32( pose[ i ] );
    }
    body.I32( 3 );
    for ( UInt32 b=0; b<3; ++b ) { writer.names.WriteName( body, boneNames[ b ] ); body.I32( (Int32) b ); }
    body.I32( 2 );
    WriteChunkedLod( body, influences, false, false );
    WriteChunkedLod( body, influences, true, true );
    body.Zero( 28 );
    writer.AddExport( -2, 0, "SK_Test", body, scriptEnd );
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

static bool
CheckChunkedMesh( const CUnrealSkeletalMesh& mesh )
{
    if ( mesh.GetMaterialSlots().size() != 2 || mesh.GetSkeleton().GetBones().size() != 3 || mesh.GetLods().size() != 2 || mesh.GetBoundsRadius() != 90.0 )
        return false;
    const CUnrealSkeletalMesh::SLod& lod0 = mesh.GetLods()[ 0 ];
    if ( lod0.sections.size() != 2 || lod0.indices.size() != 9 || lod0.indices[ 8 ] != 6 || lod0.requiredBones.size() != 3 || lod0.uvSetCount != 1 )
        return false;
    const CUnrealSkeletalMesh::SSection& s0 = lod0.sections[ 0 ];
    const CUnrealSkeletalMesh::SSection& s1 = lod0.sections[ 1 ];
    if ( s0.vertices.size() != 4 || s1.vertices.size() != 3 || s1.baseVertexIndex != 4 || s1.materialIndex != 1 || s0.boneMap.size() != 2 || s0.maxInfluences != 2 )
        return false;
    // a rigid vertex: one bone with all the weight; a soft vertex: its two bones
    const CUnrealSkeletalMesh::SVertex& rigid = s0.vertices[ 1 ];
    const CUnrealSkeletalMesh::SVertex& soft = s0.vertices[ 3 ];
    if ( rigid.bones[ 0 ] != 1 || rigid.weights[ 0 ] != 65535 || rigid.weights[ 1 ] != 0 || rigid.tangentZ[ 3 ] != -1.0f )
        return false;
    if ( soft.position[ 0 ] != 3.0f || soft.position[ 2 ] != 9.0f || soft.bones[ 1 ] != 1 || soft.weights[ 0 ] != 155 * 257 || soft.weights[ 1 ] != 100 * 257 || soft.uv[ 0 ][ 0 ] != 0.75f )
        return false;
    if ( soft.tangentX[ 0 ] != 1.0f || fabs( soft.tangentX[ 1 ] ) > 0.01f || soft.tangentZ[ 2 ] != 1.0f || soft.colour[ 0 ] != 30 || soft.colour[ 3 ] != 255 )
        return false;
    return mesh.GetLods()[ 1 ].sections.size() == 1 && mesh.GetLods()[ 1 ].sections[ 0 ].vertices.size() == 3 && mesh.GetTriangleCount( 0 ) == 3;
}

/*-------------------------------------------------------------------------*/

/** The layout of the MorphTarget export: the custom versions that choose it and what goes wrong */
struct SMorphSpec
{
    Int32 editorVersion;            /**< EditorObjectVersion */
    Int32 fortniteVersion;          /**< FortniteMainBranchObjectVersion */
    Int32 specialVersion;           /**< UE5SpecialProjectStreamObjectVersion */
    bool stripped;                  /**< the LOD model has no deltas, only a count of vertices (needs the special version) */
    bool declareProperty;           /**< the mesh has the MorphTargets property, else the targets are found by their outer */
    Int32 deltaCountOverride;       /**< when not negative: the count of deltas written, for damaged data */
    bool orphanDelta;               /**< a third delta names a vertex that is in no section */
};

static SMorphSpec
DefaultMorphSpec( void )
{
    SMorphSpec spec = { 40, 59, 8, false, true, -1, false };
    return spec;
}

static void
WriteMorphDelta( CTestByteWriter& w, Float32 px, Float32 py, Float32 pz, Float32 nx, Float32 ny, Float32 nz, UInt32 vertex )
{
    w.F32( px ); w.F32( py ); w.F32( pz );
    w.F32( nx ); w.F32( ny ); w.F32( nz );
    w.U32( vertex );
}

/** A package with a skeletal mesh (export 0) and a MorphTarget "Smile" (export 1) whose outer is the mesh */
static void
BuildMorphMeshPackage( const SMorphSpec& spec, GUCEF::vector< UInt8 >& bytes )
{
    SLayout layout = { true, 7, true, true, true };
    layout.ue4Package = false;
    layout.release424 = false;
    CTestPackageWriter writer( -9, 522, 1018 );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::EditorObjectVersion(), spec.editorVersion ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FortniteMainBranchObjectVersion(), spec.fortniteVersion ) );
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::Ue5SpecialProjectStreamObjectVersion(), spec.specialVersion ) );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SkeletalMesh" );
    writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MorphTarget" );
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter props( body, writer.names, writer.ue4, writer.ue5 );
        if ( spec.declareProperty )
        {
            CTestPropertyWriter::SOpen o = props.Begin( "MorphTargets", CTestType( "ArrayProperty", CTestType( "ObjectProperty" ) ) );
            body.I32( 1 );
            body.I32( 2 );                          // the export 1: package index 2
            props.End( o );
        }
        props.None();
        const Int64 scriptEnd = (Int64) body.Size();
        WriteSkeletalMeshNative( body, writer.names, layout, true );
        writer.AddExport( -2, 0, "SK_Test", body, scriptEnd );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter props( body, writer.names, writer.ue4, writer.ue5 );
        {
            CTestPropertyWriter::SOpen o = props.Begin( "BaseSkelMesh", CTestType( "ObjectProperty" ) );
            body.I32( 1 );
            props.End( o );
        }
        props.None();
        const Int64 scriptEnd = (Int64) body.Size();
        body.Bool32( false );                       // no object guid
        body.U8( 0 ); body.U8( 0 );                 // strip flags
        body.I32( 1 );                              // LOD models
        const bool hasSections = spec.editorVersion >= 23;
        const bool hasGenerated = hasSections && spec.fortniteVersion >= 6;
        const bool hasStrippedFlag = hasGenerated && spec.specialVersion >= 8;
        UInt32 written = 2;
        if ( hasStrippedFlag )
            body.Bool32( spec.stripped );
        if ( spec.stripped && hasStrippedFlag )
            body.I32( 7 );
        else
        {
            written = spec.orphanDelta ? 3 : 2;
            body.I32( spec.deltaCountOverride >= 0 ? spec.deltaCountOverride : (Int32) written );
            WriteMorphDelta( body, 1.0f, 2.0f, 3.0f, 0.0f, 0.0f, 0.5f, 1 );
            WriteMorphDelta( body, 0.0f, 0.0f, 10.0f, 0.0f, 0.0f, 0.0f, 5 );
            if ( spec.orphanDelta )
                WriteMorphDelta( body, 9.0f, 9.0f, 9.0f, 0.0f, 0.0f, 0.0f, 99 );
        }
        body.I32( (Int32) written );                // the count of vertices of the base mesh
        if ( hasSections )
        {
            body.I32( 2 ); body.I32( 0 ); body.I32( 1 );
            if ( hasGenerated )
            {
                body.Bool32( false );
                if ( spec.fortniteVersion >= 158 )
                    body.Str( "x.fbx" );
            }
        }
        writer.AddExport( -3, 1, "Smile", body, scriptEnd );
    }
    writer.Build( bytes );
}

/** The two deltas of BuildMorphMeshPackage, as read */
static bool
CheckMorphDeltas( const CUnrealSkeletalMesh& mesh, bool orphan )
{
    if ( 1 != mesh.GetMorphTargets().size() || "Smile" != mesh.GetMorphTargets()[ 0 ].name || 1 != mesh.GetMorphTargets()[ 0 ].lods.size() )
        return false;
    const CUnrealSkeletalMesh::TMorphDeltaVector& deltas = mesh.GetMorphTargets()[ 0 ].lods[ 0 ];
    if ( deltas.size() != ( orphan ? 3U : 2U ) )
        return false;
    return deltas[ 0 ].vertex == 1 && deltas[ 0 ].position[ 0 ] == 1.0f && deltas[ 0 ].position[ 1 ] == 2.0f && deltas[ 0 ].position[ 2 ] == 3.0f && deltas[ 0 ].normal[ 2 ] == 0.5f &&
           deltas[ 1 ].vertex == 5 && deltas[ 1 ].position[ 2 ] == 10.0f && deltas[ 1 ].normal[ 2 ] == 0.0f;
}

/** Reads the package of the spec, reads its morph targets and converts the mesh: the checks that every layout must pass */
static bool
RunMorphCase( const SMorphSpec& spec )
{
    GUCEF::vector< UInt8 > bytes;
    BuildMorphMeshPackage( spec, bytes );
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "mesh.uasset" ) )
        return false;
    CUnrealSkeletalMeshReader meshReader;
    CUnrealSkeletalMesh mesh;
    if ( !meshReader.Read( package, 0, mesh ) || ( spec.declareProperty ? 1 != mesh.GetMorphTargetCount() || 1 != mesh.GetMorphTargetObjects().size() || 2 != mesh.GetMorphTargetObjects()[ 0 ].index : 0 != mesh.GetMorphTargetCount() ) )
        return false;
    CUnrealMorphTargetReader reader;
    if ( 1 != reader.ReadAll( package, 0, mesh ) || !CheckMorphDeltas( mesh, spec.orphanDelta ) )
        return false;

    CAssetScene scene;
    CConversionReport report;
    GUCEF::vector< Int32 > slots( 2, -1 );
    UInt32 rootNode = 0;
    if ( !CUnrealSkeletalMeshConverter::AddToScene( mesh, slots, scene, report, rootNode ) || 2 != scene.meshes.size() )
        return false;
    // LOD 0: both sections have the target, the deltas are in the section of their vertex, local to it
    const CAssetMesh& lod0 = scene.meshes[ 0 ];
    if ( 2 != lod0.subMeshes.size() || 1 != lod0.subMeshes[ 0 ].morphTargets.size() || 1 != lod0.subMeshes[ 1 ].morphTargets.size() )
        return false;
    const CAssetMorphTarget& first = lod0.subMeshes[ 0 ].morphTargets[ 0 ];
    const CAssetMorphTarget& second = lod0.subMeshes[ 1 ].morphTargets[ 0 ];
    if ( "Smile" != first.name || 12 != first.positionDeltas.size() || 12 != first.normalDeltas.size() || 9 != second.positionDeltas.size() )
        return false;
    for ( size_t i=0; i<12; ++i )
    {
        const Float32 expected = 3 == i ? 1.0f : ( 4 == i ? 2.0f : ( 5 == i ? 3.0f : 0.0f ) );
        if ( first.positionDeltas[ i ] != expected || first.normalDeltas[ i ] != ( 5 == i ? 0.5f : 0.0f ) )
            return false;
    }
    for ( size_t i=0; i<9; ++i )
        if ( second.positionDeltas[ i ] != ( 5 == i ? 10.0f : 0.0f ) )
            return false;
    // LOD 1 has no morph data in the source: no targets, and one approximation for the mesh
    if ( !scene.meshes[ 1 ].subMeshes[ 0 ].morphTargets.empty() || 1 != CountReportItems( report, REPORTITEM_APPROXIMATION, "morph targets exist only on LOD 0" ) )
        return false;
    return ( spec.orphanDelta ? 1U : 0U ) == CountReportItems( report, REPORTITEM_WARNING, "name a vertex that is in no section" );
}

/*-------------------------------------------------------------------------*/

void
BuildSyntheticSkeletalMeshPackage( GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    SLayout layout = SLayout();
    layout.doubles = true;
    layout.materialSlotWords = 5;
    BuildMeshPackage( -9, 522, 1018, layout, bytes );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealMeshTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Mesh" );


    GUCEF_TESTFW_TESTCASE( "Mesh: a skeletal mesh is read in every combination of the layout fields that differ between engine releases" )
    try
    {
        class CVersion { public: Int32 legacy; Int32 ue4; Int32 ue5; };
        const CVersion versions[] = { { -9, 522, 1018 }, { -8, 522, 1009 }, { -7, 522, 0 } };
        for ( UInt32 v=0; v<3; ++v )
        {
            for ( UInt32 combination=0; combination<24; ++combination )
            {
                SLayout layout = SLayout();
                layout.doubles = versions[ v ].ue5 >= UE5_LARGE_WORLD_COORDINATES;
                layout.materialSlotWords = 5 + combination % 3;
                layout.rayTracingFlag = 0 != ( ( combination / 3 ) & 1 );
                layout.weights16 = 0 != ( ( combination / 3 ) & 2 );
                layout.modelStripFlags = 0 != ( ( combination / 3 ) & 4 );
                GUCEF::vector< UInt8 > bytes;
                BuildMeshPackage( versions[ v ].legacy, versions[ v ].ue4, versions[ v ].ue5, layout, bytes );
                CUnrealSkeletalMesh mesh;
                CORE::CString problem;
                const bool ok = ReadMeshFromBytes( bytes, mesh, problem );
                if ( !ok )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Mesh of version " << v << ", combination " << combination << ": " << problem );
                ASSERT_TRUE( ok );
                if ( !CheckMesh( mesh, layout ) )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Mesh of version " << v << ", combination " << combination << " has the wrong content" );
                ASSERT_TRUE( CheckMesh( mesh, layout ) );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: a section that a cloth simulation moves keeps its vertices and bone weights, the report names the cloth" )
    try
    {
        class CVersion { public: Int32 legacy; Int32 ue4; Int32 ue5; UInt32 clothLods; };
        const CVersion versions[] = { { -9, 522, 1018, 1 }, { -8, 522, 1009, 1 }, { -8, 522, 1009, 3 }, { -7, 522, 0, 1 } };
        for ( UInt32 v=0; v<4; ++v )
        {
            SLayout layout = SLayout();
            layout.doubles = versions[ v ].ue5 >= UE5_LARGE_WORLD_COORDINATES;
            layout.materialSlotWords = 5;
            layout.clothLods = versions[ v ].clothLods;
            GUCEF::vector< UInt8 > bytes;
            BuildMeshPackage( versions[ v ].legacy, versions[ v ].ue4, versions[ v ].ue5, layout, bytes );
            CUnrealSkeletalMesh mesh;
            CORE::CString problem;
            const bool ok = ReadMeshFromBytes( bytes, mesh, problem );
            if ( !ok )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Mesh with cloth of version " << v << ": " << problem );
            ASSERT_TRUE( ok );
            ASSERT_TRUE( CheckMesh( mesh, layout ) );

            // the report says that the cloth is not simulated
            CAssetScene scene;
            CConversionReport report;
            const GUCEF::vector< Int32 > slots( 2, -1 );
            UInt32 rootNode = 0;
            ASSERT_TRUE( CUnrealSkeletalMeshConverter::AddToScene( mesh, slots, scene, report, rootNode ) && 2 == scene.meshes.size() );
            ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_APPROXIMATION, "moved by a cloth simulation" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: a 4.24 skeletal mesh (cloth LOD byte, no recompute mask, 8 influences of 8 bit, bulk data LOD tail) is read in every layout combination" )
    try
    {
        for ( UInt32 combination=0; combination<6; ++combination )
        {
            SLayout layout = SLayout();
            layout.release424 = true;
            layout.materialSlotWords = 5 + combination % 3;
            layout.modelStripFlags = 0 != ( ( combination / 3 ) & 1 );
            GUCEF::vector< UInt8 > bytes;
            BuildMeshPackage( -7, 518, 0, layout, bytes );
            CUnrealSkeletalMesh mesh;
            CORE::CString problem;
            const bool ok = ReadMeshFromBytes( bytes, mesh, problem );
            if ( !ok )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "4.24 mesh, combination " << combination << ": " << problem );
            ASSERT_TRUE( ok );
            ASSERT_TRUE( CheckMesh( mesh, layout ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: a skeletal mesh of the releases before 4.13 (sections that refer to chunks of rigid and soft vertices) is read with 8 and 4 influences" )
    try
    {
        const UInt32 influences[] = { 8, 4 };
        for ( UInt32 i=0; i<2; ++i )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildChunkedMeshPackage( influences[ i ], bytes );
            CUnrealSkeletalMesh mesh;
            CORE::CString problem;
            const bool ok = ReadMeshFromBytes( bytes, mesh, problem );
            if ( !ok )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Chunked mesh with " << influences[ i ] << " influences: " << problem );
            ASSERT_TRUE( ok );
            ASSERT_TRUE( CheckChunkedMesh( mesh ) );

            // cut short anywhere in its last part, it fails cleanly
            for ( size_t cut=bytes.size() - 1; cut + 1200 > bytes.size() && cut > 0; cut -= 7 )
            {
                GUCEF::vector< UInt8 > shorter( bytes.begin(), bytes.begin() + (std::ptrdiff_t) cut );
                CUnrealSkeletalMesh broken;
                CORE::CString brokenProblem;
                ReadMeshFromBytes( shorter, broken, brokenProblem );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: LOD models with imported mesh infos (an import of several parts, as UE 5.4 writes them) are read in every layout combination" )
    try
    {
        class CVersion { public: Int32 legacy; Int32 ue4; Int32 ue5; };
        const CVersion versions[] = { { -8, 522, 1012 }, { -9, 522, 1018 } };
        for ( UInt32 v=0; v<2; ++v )
        {
            for ( UInt32 combination=0; combination<24; ++combination )
            {
                SLayout layout = SLayout();
                layout.doubles = true;
                layout.materialSlotWords = 5 + combination % 3;
                layout.rayTracingFlag = 0 != ( ( combination / 3 ) & 1 );
                layout.weights16 = 0 != ( ( combination / 3 ) & 2 );
                layout.modelStripFlags = 0 != ( ( combination / 3 ) & 4 );
                layout.importedInfos = 1 + combination % 6;
                GUCEF::vector< UInt8 > bytes;
                BuildMeshPackage( versions[ v ].legacy, versions[ v ].ue4, versions[ v ].ue5, layout, bytes );
                CUnrealSkeletalMesh mesh;
                CORE::CString problem;
                const bool ok = ReadMeshFromBytes( bytes, mesh, problem );
                if ( !ok )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Mesh with imported mesh infos of version " << v << ", combination " << combination << ": " << problem );
                ASSERT_TRUE( ok && CheckMesh( mesh, layout ) );
            }
        }
        // a negative count of imported mesh infos is not a layout
        SLayout layout = SLayout();
        layout.doubles = true;
        layout.importedInfos = 2;
        GUCEF::vector< UInt8 > bytes;
        BuildMeshPackage( -8, 522, 1012, layout, bytes );
        CUnrealSkeletalMesh mesh;
        CORE::CString problem;
        ASSERT_TRUE( ReadMeshFromBytes( bytes, mesh, problem ) );
        for ( size_t i=0; i+4<=bytes.size(); ++i )
        {
            // the count 2 followed by the name of the first part
            if ( 2 == bytes[ i ] && 0 == bytes[ i + 1 ] && 0 == bytes[ i + 2 ] && 0 == bytes[ i + 3 ] && i + 8 <= bytes.size() )
            {
                GUCEF::vector< UInt8 > bad = bytes;
                bad[ i + 3 ] = 0x80;
                CUnrealSkeletalMesh broken;
                ReadMeshFromBytes( bad, broken, problem );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: the conversion makes bone nodes, a skin, a mesh per LOD with counter-clockwise triangles and a LOD group" )
    try
    {
        SLayout layout = { true, 7, true, true, true };
        GUCEF::vector< UInt8 > bytes;
        BuildMeshPackage( -9, 522, 1018, layout, bytes );
        CUnrealSkeletalMesh mesh;
        CORE::CString problem;
        ASSERT_TRUE( ReadMeshFromBytes( bytes, mesh, problem ) );
        mesh.GetLods()[ 0 ].screenSize = 1.0f;
        mesh.GetLods()[ 1 ].screenSize = 0.25f;

        CAssetScene scene;
        CConversionReport report;
        GUCEF::vector< Int32 > slots;
        slots.push_back( 5 );
        slots.push_back( -1 );
        UInt32 rootNode = 0;
        ASSERT_TRUE( CUnrealSkeletalMeshConverter::AddToScene( mesh, slots, scene, report, rootNode ) );
        // the node of the mesh, three bones, and a node per LOD
        ASSERT_TRUE( 6 == scene.nodes.size() && 0 == rootNode );
        ASSERT_TRUE( 1 == scene.skins.size() && 3 == scene.skins[ 0 ].joints.size() && 3 == scene.skins[ 0 ].inverseBindMatrices.size() );
        ASSERT_TRUE( 2 == scene.meshes.size() && 2 == scene.meshes[ 0 ].subMeshes.size() && 1 == scene.meshes[ 1 ].subMeshes.size() );
        ASSERT_TRUE( 1 == scene.lodGroups.size() && 2 == scene.lodGroups[ 0 ].levels.size() && 0.25f == scene.lodGroups[ 0 ].levels[ 1 ].screenRelativeHeight );
        ASSERT_TRUE( scene.nodes[ rootNode ].lodGroup == 0 );
        const CAssetSubMesh& first = scene.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( 5 == first.materialIndex && -1 == scene.meshes[ 0 ].subMeshes[ 1 ].materialIndex );
        ASSERT_TRUE( 4 == first.GetVertexCount() && 2 == first.GetTriangleCount() && 2 == first.influencesPerVertex );
        // the triangle (0,1,2) of the engine is (0,2,1) now
        ASSERT_TRUE( 0 == first.indices[ 0 ] && 2 == first.indices[ 1 ] && 1 == first.indices[ 2 ] );
        // the second section counts its vertices from its own start
        ASSERT_TRUE( 0 == scene.meshes[ 0 ].subMeshes[ 1 ].indices[ 0 ] && 2 == scene.meshes[ 0 ].subMeshes[ 1 ].indices[ 1 ] );
        // joints are bones through the bone map, weights add up to one
        ASSERT_TRUE( 1 == first.joints[ 0 ] && 2 == first.joints[ 1 ] );
        ASSERT_TRUE( fabs( first.weights[ 0 ] + first.weights[ 1 ] - 1.0f ) < 1e-5f && fabs( first.weights[ 0 ] - 40000.0f / 65535.0f ) < 1e-4f );
        ASSERT_TRUE( 4 == first.tangents.size() / first.GetVertexCount() && -1.0f == first.tangents[ 3 * 4 + 3 ] );
        // the vertex colours of a skeletal mesh are masks of the material, not colours: they are not written as COLOR_0 (a glTF consumer
        // would multiply the base colour with them), and the report says so
        ASSERT_TRUE( first.colours.empty() && scene.meshes[ 0 ].subMeshes[ 1 ].colours.empty() );
        ASSERT_TRUE( 1 == CountReportItems( report, REPORTITEM_INFO, "have vertex colours: they are masks for the material of the engine" ) );
        // they are kept as the masks of the vertices: R, G, B, A divided by 255 (vertex 1 of the section is R 10, G 20, B 30, A 255)
        ASSERT_TRUE( 16 == first.masks.size() && 0.0f == first.masks[ 0 ] && 1.0f == first.masks[ 3 ] );
        ASSERT_TRUE( fabs( first.masks[ 4 ] - 10.0f / 255.0f ) < 1e-6f && fabs( first.masks[ 5 ] - 20.0f / 255.0f ) < 1e-6f && fabs( first.masks[ 6 ] - 30.0f / 255.0f ) < 1e-6f && 1.0f == first.masks[ 7 ] );
        // the inverse bind matrix of the head undoes its world position (0,0,0+10+20)
        const MATH::TFloat32Matrix4D world = scene.GetWorldMatrix( scene.skins[ 0 ].joints[ 2 ] );
        const MATH::TFloat32Matrix4D product = world * scene.skins[ 0 ].inverseBindMatrices[ 2 ];
        for ( UInt32 r=0; r<4; ++r )
            for ( UInt32 c=0; c<4; ++c )
                ASSERT_TRUE( fabs( product( r, c ) - ( r == c ? 1.0f : 0.0f ) ) < 1e-4f );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Character: a body and two garments with copies of its skeleton become one skeleton and one skin, the garments skinned by joint name" )
    try
    {
        SLayout layout = { true, 7, true, true, true };
        GUCEF::vector< UInt8 > bytes;
        BuildMeshPackage( -9, 522, 1018, layout, bytes );
        CUnrealSkeletalMesh body, shirt, boots;
        CORE::CString problem;
        ASSERT_TRUE( ReadMeshFromBytes( bytes, body, problem ) && ReadMeshFromBytes( bytes, shirt, problem ) && ReadMeshFromBytes( bytes, boots, problem ) );
        body.SetName( "SKM_Body" );
        shirt.SetName( "SKM_Shirt" );
        boots.SetName( "SKM_Boots" );
        GUCEF::vector< Int32 > slots( 2, 0 );
        CAssetScene scene;
        CConversionReport report;
        CUnrealCharacterAssembler::TPartVector garments;
        garments.push_back( CUnrealCharacterAssembler::SPart( &shirt, &slots ) );
        garments.push_back( CUnrealCharacterAssembler::SPart( &boots, &slots ) );
        CUnrealCharacterAssembler::SResult result;
        ASSERT_TRUE( CUnrealCharacterAssembler::Assemble( "Testy", CUnrealCharacterAssembler::SPart( &body, &slots ), garments, scene, report, result ) );
        // the root node, three bones, and for each of the three meshes a holder with two LOD nodes
        ASSERT_TRUE( 13 == scene.nodes.size() && "Testy" == scene.nodes[ result.rootNode ].name );
        ASSERT_TRUE( 1 == scene.skins.size() && 3 == scene.skins[ 0 ].joints.size() && 3 == result.jointNodes.size() );
        ASSERT_TRUE( 6 == scene.meshes.size() && 3 == scene.lodGroups.size() );
        ASSERT_TRUE( 0 == result.extraJoints && 0 == result.mismatches && 2 == result.garmentHolderNodes.size() );
        UInt32 skinned = 0;
        for ( size_t n=0; n<scene.nodes.size(); ++n )
            if ( scene.nodes[ n ].mesh >= 0 )
            {
                ASSERT_TRUE( 0 == scene.nodes[ n ].skin );
                ++skinned;
            }
        ASSERT_TRUE( 6 == skinned );
        ASSERT_TRUE( 4 == result.garmentMeshFirst[ 0 ] - result.bodyMeshFirst + 2 && 4 == result.garmentMeshFirst[ 1 ] );
        // the garments hang below the root node next to the bones
        ASSERT_TRUE( scene.nodes[ result.garmentHolderNodes[ 0 ] ].parent == (Int32) result.rootNode && scene.nodes[ result.bodyHolderNode ].parent == (Int32) result.rootNode );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "bone" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Character: a garment whose bind pose differs from the body is moved into the bind pose of the body, by the weights of its vertices" )
    try
    {
        SLayout layout = { true, 7, true, true, true };
        GUCEF::vector< UInt8 > bytes;
        BuildMeshPackage( -9, 522, 1018, layout, bytes );
        CUnrealSkeletalMesh body, same, raised;
        CORE::CString problem;
        ASSERT_TRUE( ReadMeshFromBytes( bytes, body, problem ) && ReadMeshFromBytes( bytes, same, problem ) && ReadMeshFromBytes( bytes, raised, problem ) );
        body.SetName( "SKM_Body" );
        same.SetName( "SKM_Shirt" );
        raised.SetName( "SKM_Shirt" );
        // the garment skeleton has its spine (and so the head below it) 2 cm higher than the body
        CUnrealReferenceSkeleton::TBoneVector bones = raised.GetSkeleton().GetBones();
        bones[ 1 ].translation[ 2 ] += 2.0;
        raised.GetSkeleton().SetBones( bones );
        GUCEF::vector< Int32 > slots( 2, 0 );

        CAssetScene sameScene;
        CConversionReport sameReport;
        CUnrealCharacterAssembler::TPartVector sameGarments;
        sameGarments.push_back( CUnrealCharacterAssembler::SPart( &same, &slots ) );
        CUnrealCharacterAssembler::SResult sameResult;
        ASSERT_TRUE( CUnrealCharacterAssembler::Assemble( "Testy", CUnrealCharacterAssembler::SPart( &body, &slots ), sameGarments, sameScene, sameReport, sameResult ) );
        ASSERT_TRUE( 0 == CountReportItems( sameReport, REPORTITEM_INFO, "vertices moved from the bind pose of the garment" ) );

        CAssetScene scene;
        CConversionReport report;
        CUnrealCharacterAssembler::TPartVector garments;
        garments.push_back( CUnrealCharacterAssembler::SPart( &raised, &slots ) );
        CUnrealCharacterAssembler::SResult result;
        ASSERT_TRUE( CUnrealCharacterAssembler::Assemble( "Testy", CUnrealCharacterAssembler::SPart( &body, &slots ), garments, scene, report, result ) );
        ASSERT_TRUE( 1 == result.mismatches && 1 == CountReportItems( report, REPORTITEM_INFO, "vertices moved from the bind pose of the garment into that of the body" ) );

        // every vertex moves by the weighted offsets of its joints: -2 cm in z for the spine and the head, nothing for the root
        UInt32 checked = 0;
        UInt32 moved = 0;
        for ( size_t m=result.garmentMeshFirst[ 0 ]; m<scene.meshes.size(); ++m )
        {
            for ( size_t s=0; s<scene.meshes[ m ].subMeshes.size(); ++s )
            {
                const CAssetSubMesh& after = scene.meshes[ m ].subMeshes[ s ];
                const CAssetSubMesh& before = sameScene.meshes[ m ].subMeshes[ s ];
                ASSERT_TRUE( after.GetVertexCount() == before.GetVertexCount() );
                for ( UInt32 v=0; v<after.GetVertexCount(); ++v )
                {
                    Float32 offset = 0.0f;
                    Float32 total = 0.0f;
                    for ( UInt32 k=0; k<after.influencesPerVertex; ++k )
                    {
                        const Float32 w = after.weights[ v * after.influencesPerVertex + k ];
                        const CORE::CString& joint = scene.nodes[ scene.skins[ 0 ].joints[ after.joints[ v * after.influencesPerVertex + k ] ] ].name;
                        if ( w > 0.0f && "root" != joint )
                            offset -= 2.0f * w;
                        total += w;
                    }
                    offset /= total > 0.0f ? total : 1.0f;
                    ASSERT_TRUE( fabs( after.positions[ v * 3 ] - before.positions[ v * 3 ] ) < 1e-4f && fabs( after.positions[ v * 3 + 1 ] - before.positions[ v * 3 + 1 ] ) < 1e-4f );
                    ASSERT_TRUE( fabs( after.positions[ v * 3 + 2 ] - ( before.positions[ v * 3 + 2 ] + offset ) ) < 1e-4f );
                    // a translation does not turn the normals
                    ASSERT_TRUE( fabs( after.normals[ v * 3 + 2 ] - before.normals[ v * 3 + 2 ] ) < 1e-5f );
                    ++checked;
                    if ( offset < -1e-3f )
                        ++moved;
                }
            }
        }
        ASSERT_TRUE( checked >= 6 && moved >= 3 );
        // the body itself does not move
        for ( size_t v=0; v<scene.meshes[ 0 ].subMeshes[ 0 ].positions.size(); ++v )
            ASSERT_TRUE( scene.meshes[ 0 ].subMeshes[ 0 ].positions[ v ] == sameScene.meshes[ 0 ].subMeshes[ 0 ].positions[ v ] );
        // the holders say which part is the body and which a garment
        ASSERT_TRUE( "body" == scene.nodes[ result.bodyHolderNode ].extras.GetAttributeValue( "gucefCharacterPart" ).AsString() );
        ASSERT_TRUE( "garment" == scene.nodes[ result.garmentHolderNodes[ 0 ] ].extras.GetAttributeValue( "gucefCharacterPart" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Character: bone names are compared without regard to case, as the names of the engine are: a garment that writes Root for root fits the body and uses its joints" )
    try
    {
        SLayout layout = { true, 7, true, true, true };
        GUCEF::vector< UInt8 > bytes;
        BuildMeshPackage( -9, 522, 1018, layout, bytes );
        CUnrealSkeletalMesh body, garment;
        CORE::CString problem;
        ASSERT_TRUE( ReadMeshFromBytes( bytes, body, problem ) && ReadMeshFromBytes( bytes, garment, problem ) );
        body.SetName( "SKM_Body" );
        garment.SetName( "SKM_Garment" );

        CUnrealReferenceSkeleton::TBoneVector bones = garment.GetSkeleton().GetBones();
        for ( size_t b=0; b<bones.size(); ++b )
            bones[ b ].name = bones[ b ].name.Uppercase();
        garment.GetSkeleton().SetBones( bones );
        ASSERT_TRUE( body.GetSkeleton().GetBones()[ 0 ].name != garment.GetSkeleton().GetBones()[ 0 ].name );
        ASSERT_TRUE( 0 == body.GetSkeleton().FindBone( garment.GetSkeleton().GetBones()[ 0 ].name ) && body.GetSkeleton().FindBone( garment.GetSkeleton().GetBones()[ 1 ].name ) == 1 && body.GetSkeleton().FindBone( "no_such_bone" ) < 0 );
        ASSERT_TRUE( CUnrealCharacterAssembler::IsCompatible( body.GetSkeleton(), garment.GetSkeleton() ) );

        UInt32 missing = 0;
        CORE::CString::StringVector texts;
        ASSERT_TRUE( 0 == CUnrealCharacterAssembler::CompareSkeletons( body.GetSkeleton(), garment.GetSkeleton(), missing, texts ) && 0 == missing && texts.empty() );

        GUCEF::vector< Int32 > slots( 2, 0 );
        CAssetScene scene;
        CConversionReport report;
        CUnrealCharacterAssembler::TPartVector garments;
        garments.push_back( CUnrealCharacterAssembler::SPart( &garment, &slots ) );
        CUnrealCharacterAssembler::SResult result;
        ASSERT_TRUE( CUnrealCharacterAssembler::Assemble( "Testy", CUnrealCharacterAssembler::SPart( &body, &slots ), garments, scene, report, result ) );
        ASSERT_TRUE( 0 == result.extraJoints && 0 == result.mismatches && body.GetSkeleton().GetBones().size() == scene.skins[ 0 ].joints.size() );
        ASSERT_TRUE( 0 == CountReportItems( report, REPORTITEM_WARNING, "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Character: garments whose skeleton differs are skinned by name, extra bones become extra joints and every mismatch is reported" )
    try
    {
        SLayout layout = { true, 7, true, true, true };
        GUCEF::vector< UInt8 > bytes;
        BuildMeshPackage( -9, 522, 1018, layout, bytes );
        CUnrealSkeletalMesh body, cape;
        CORE::CString problem;
        ASSERT_TRUE( ReadMeshFromBytes( bytes, body, problem ) && ReadMeshFromBytes( bytes, cape, problem ) );
        body.SetName( "SKM_Body" );
        cape.SetName( "SKM_Cape" );

        // the cape has the bones in another order (an extra bone in between), the spine at another place, the head below the root and a bone of its own
        CUnrealReferenceSkeleton::TBoneVector bones = body.GetSkeleton().GetBones();
        CUnrealReferenceSkeleton::SBone extra = bones[ 0 ];
        extra.name = "cape_root";
        extra.parent = 0;
        extra.translation[ 2 ] = 7.0;
        CUnrealReferenceSkeleton::TBoneVector capeBones;
        capeBones.push_back( bones[ 0 ] );
        capeBones.push_back( extra );
        bones[ 1 ].parent = 0;
        bones[ 1 ].translation[ 2 ] = 15.0;
        bones[ 2 ].parent = 2;                       // below the spine in the body; here below the extra bone, which stands at 2 after the shift
        capeBones.push_back( bones[ 1 ] );
        capeBones.push_back( bones[ 2 ] );
        capeBones[ 2 ].parent = 0;
        capeBones[ 3 ].parent = 1;                   // the head is below the cape root, not below the spine
        cape.GetSkeleton().SetBones( capeBones );
        ASSERT_TRUE( CUnrealCharacterAssembler::IsCompatible( body.GetSkeleton(), cape.GetSkeleton() ) );

        UInt32 missing = 0;
        CORE::CString::StringVector texts;
        ASSERT_TRUE( 2 == CUnrealCharacterAssembler::CompareSkeletons( body.GetSkeleton(), cape.GetSkeleton(), missing, texts ) && 1 == missing && 2 == texts.size() );
        ASSERT_TRUE( texts[ 0 ].HasSubstr( "spine_1" ) >= 0 && texts[ 0 ].HasSubstr( "bind pose" ) >= 0 && texts[ 1 ].HasSubstr( "head" ) >= 0 && texts[ 1 ].HasSubstr( "parent" ) >= 0 );

        GUCEF::vector< Int32 > slots( 2, 0 );
        CAssetScene scene;
        CConversionReport report;
        CUnrealCharacterAssembler::TPartVector garments;
        garments.push_back( CUnrealCharacterAssembler::SPart( &cape, &slots ) );
        CUnrealCharacterAssembler::SResult result;
        ASSERT_TRUE( CUnrealCharacterAssembler::Assemble( "Testy", CUnrealCharacterAssembler::SPart( &body, &slots ), garments, scene, report, result ) );
        ASSERT_TRUE( 1 == result.extraJoints && 2 == result.mismatches && 4 == scene.skins[ 0 ].joints.size() && 4 == scene.skins[ 0 ].inverseBindMatrices.size() );
        ASSERT_TRUE( 2 == CountReportItems( report, REPORTITEM_WARNING, "bone" ) );
        // the extra joint hangs below the root joint of the body, which is its parent in the cape
        ASSERT_TRUE( "cape_root" == scene.nodes[ result.jointNodes[ 3 ] ].name && scene.nodes[ result.jointNodes[ 3 ] ].parent == (Int32) result.jointNodes[ 0 ] );
        ASSERT_TRUE( 7.0f == scene.nodes[ result.jointNodes[ 3 ] ].transform.position.z );
        // every influence of the cape points to the joint of the body bone with the name of the bone of the cape
        const ASSETCONVERTER::CAssetMesh& capeMesh = scene.meshes[ result.garmentMeshFirst[ 0 ] ];
        UInt32 checked = 0;
        for ( size_t sec=0; sec<cape.GetLods()[ 0 ].sections.size(); ++sec )
        {
            const CUnrealSkeletalMesh::SSection& section = cape.GetLods()[ 0 ].sections[ sec ];
            const ASSETCONVERTER::CAssetSubMesh& sub = capeMesh.subMeshes[ sec ];
            for ( size_t v=0; v<section.vertices.size(); ++v )
                for ( UInt32 i=0; i<sub.influencesPerVertex; ++i )
                {
                    if ( 0.0f == sub.weights[ v * sub.influencesPerVertex + i ] )
                        continue;
                    const CORE::CString& name = capeBones[ section.boneMap[ section.vertices[ v ].bones[ i ] ] ].name;
                    ASSERT_TRUE( scene.nodes[ scene.skins[ 0 ].joints[ sub.joints[ v * sub.influencesPerVertex + i ] ] ].name == name );
                    ++checked;
                }
        }
        ASSERT_TRUE( checked >= 6 );

        // a skeleton with another root does not fit
        CUnrealSkeletalMesh other;
        ASSERT_TRUE( ReadMeshFromBytes( bytes, other, problem ) );
        CUnrealReferenceSkeleton::TBoneVector otherBones = other.GetSkeleton().GetBones();
        otherBones[ 0 ].name = "Armature";
        other.GetSkeleton().SetBones( otherBones );
        ASSERT_TRUE( !CUnrealCharacterAssembler::IsCompatible( body.GetSkeleton(), other.GetSkeleton() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Material: the rule table maps the parameters of a master material and its instance to a metal-roughness material and reports the rest" )
    try
    {
        CUnrealResolvedMaterial resolved;
        resolved.name = "MI_Test";
        resolved.chain.push_back( "/Game/MI_Test" );
        resolved.masterPath = "/Game/M_Master.M_Master";
        resolved.blendMode = "BLEND_Masked";
        resolved.shadingModel = "MSM_DefaultLit";
        resolved.twoSided = true;
        resolved.opacityMaskClipValue = 0.4;
        CUnrealResolvedMaterial::SColour tint = { 0.5, 0.25, 1.0, 1.0 };
        CUnrealResolvedMaterial::SColour glow = { 1.0, 0.5, 0.0, 1.0 };
        CUnrealResolvedMaterial::SColour odd = { 0.1, 0.2, 0.3, 1.0 };
        resolved.colours[ "Base Color Tint" ] = tint;
        resolved.colours[ "Emissive_Color" ] = glow;
        resolved.colours[ "Glitter_Color" ] = odd;
        resolved.scalars[ "BaseColor_Brightness" ] = 2.0;
        resolved.scalars[ "BaseColor_Saturation" ] = 1.0;
        resolved.scalars[ "Roughness_Min" ] = 0.2;
        resolved.scalars[ "Roughness_Max" ] = 0.8;
        resolved.scalars[ "metallic" ] = 0.9;
        resolved.scalars[ "NormalStrength" ] = 0.5;
        resolved.scalars[ "AO_Strength" ] = 0.25;
        resolved.scalars[ "Specular" ] = 0.3;
        resolved.scalars[ "EmissiveIntensity" ] = 4.0;
        resolved.scalars[ "Glitter_Amount" ] = 1.0;
        resolved.switches[ "Use_ORM_Metallic" ] = false;
        resolved.switches[ "Use_Glitter" ] = true;
        resolved.textures[ "Normal_Tex" ] = "/Game/T_Normal.T_Normal";
        resolved.textures[ "ORM_Tex" ] = "/Game/T_Orm.T_Orm";

        CAssetMaterial material;
        CConversionReport report;
        CUnrealMaterialMapper::Map( resolved, "MI_Test", material, report );
        // no base colour texture: brightness is baked into the tint (0.5 * 2 = 1)
        ASSERT_TRUE( fabs( material.baseColorFactor[ 0 ] - 1.0f ) < 1e-5f && fabs( material.baseColorFactor[ 1 ] - 0.5f ) < 1e-5f && fabs( material.baseColorFactor[ 2 ] - 2.0f ) < 1e-5f );
        ASSERT_TRUE( fabs( material.roughnessFactor - 0.5f ) < 1e-5f );
        // the switch turns the metallic channel off
        ASSERT_TRUE( 0.0f == material.metallicFactor );
        ASSERT_TRUE( 0.5f == material.normalTexture.scale && 0.25f == material.occlusionTexture.scale );
        ASSERT_TRUE( ALPHAMODE_MASK == material.alphaMode && fabs( material.alphaCutoff - 0.4f ) < 1e-5f && material.doubleSided );
        ASSERT_TRUE( 1.0f == material.emissiveFactor[ 0 ] && 0.5f == material.emissiveFactor[ 1 ] && 4.0f == material.emissiveStrength );
        ASSERT_TRUE( GUCEF_NULL != material.extensions.FindChild( "KHR_materials_specular" ) );
        // the textures are recorded with their slots, the rest is in the source material and in one report entry
        const CORE::CDataNode* normal = material.source.textures.FindChild( "Normal_Tex" );
        ASSERT_TRUE( GUCEF_NULL != normal && "normalTexture" == normal->GetAttributeValue( "slot" ).AsString() );
        const CORE::CDataNode* orm = material.source.textures.FindChild( "ORM_Tex" );
        ASSERT_TRUE( GUCEF_NULL != orm && orm->GetAttributeValue( "slot" ).AsString().HasSubstr( "metallicRoughnessTexture" ) >= 0 );
        ASSERT_TRUE( material.source.properties.GetAttribute( "Glitter_Amount" ) != GUCEF_NULL && material.source.properties.GetAttribute( "Use_Glitter" ) != GUCEF_NULL );
        ASSERT_TRUE( material.source.properties.GetAttribute( "Roughness_Min" ) == GUCEF_NULL && material.source.properties.GetAttribute( "Use_ORM_Metallic" ) == GUCEF_NULL );
        UInt32 unmapped = 0;
        for ( size_t e=0; e<report.GetEntries().size(); ++e )
            for ( size_t i=0; i<report.GetEntries()[ e ].items.size(); ++i )
                if ( report.GetEntries()[ e ].items[ i ].message.HasSubstr( "3 parameters have no counterpart" ) >= 0 )
                    ++unmapped;
        ASSERT_TRUE( 1 == unmapped );

        // with a texture for the base colour the brightness stays in the source material
        resolved.textures[ "BaseColor_Tex" ] = "/Game/T_Base.T_Base";
        resolved.blendMode = "BLEND_Translucent";
        resolved.scalars[ "Opacity" ] = 0.6;
        CUnrealMaterialMapper::Map( resolved, "MI_Test", material, report );
        ASSERT_TRUE( fabs( material.baseColorFactor[ 0 ] - 0.5f ) < 1e-5f && ALPHAMODE_BLEND == material.alphaMode && fabs( material.baseColorFactor[ 3 ] - 0.6f ) < 1e-5f );
        ASSERT_TRUE( material.source.properties.GetAttribute( "BaseColor_Brightness" ) != GUCEF_NULL );
        ASSERT_TRUE( "basecolortint" == CUnrealMaterialMapper::Normalise( "Base Color_Tint" ) );

        // a black tint next to the texture is the default of the parameter: not the factor (the texture would show black)
        const CUnrealResolvedMaterial::SColour black = { 0.0, 0.0, 0.0, 1.0 };
        resolved.colours[ "Base Color Tint" ] = black;
        CConversionReport blackReport;
        CUnrealMaterialMapper::Map( resolved, "MI_Black", material, blackReport );
        ASSERT_TRUE( 1.0f == material.baseColorFactor[ 0 ] && 1.0f == material.baseColorFactor[ 1 ] && 1.0f == material.baseColorFactor[ 2 ] );
        UInt32 blackTint = 0;
        for ( size_t e=0; e<blackReport.GetEntries().size(); ++e )
            for ( size_t i=0; i<blackReport.GetEntries()[ e ].items.size(); ++i )
                if ( REPORTITEM_APPROXIMATION == blackReport.GetEntries()[ e ].items[ i ].kind && blackReport.GetEntries()[ e ].items[ i ].message.HasSubstr( "is black (the default of the parameter)" ) >= 0 )
                    ++blackTint;
        ASSERT_TRUE( 1 == blackTint );
        // without a texture a black tint is the colour
        resolved.textures.erase( "BaseColor_Tex" );
        CUnrealMaterialMapper::Map( resolved, "MI_Black", material, blackReport );
        ASSERT_TRUE( 0.0f == material.baseColorFactor[ 0 ] && 0.0f == material.baseColorFactor[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mesh: damaged skeletal mesh data fails cleanly, never reads wrongly and never crashes" )
    try
    {
        SLayout layout = { true, 7, true, true, true };
        GUCEF::vector< UInt8 > bytes;
        BuildMeshPackage( -9, 522, 1018, layout, bytes );
        // find the native data to damage it: the export starts at its serial offset
        CUnrealPackage original;
        ASSERT_TRUE( original.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "mesh.uasset" ) );
        const UInt64 nativeStart = (UInt64) original.GetExports()[ 0 ].serialOffset;
        UInt32 survived = 0;
        for ( UInt32 variant=0; variant<400; ++variant )
        {
            GUCEF::vector< UInt8 > damaged( bytes );
            if ( variant < 120 )
            {
                // truncation: the package says the export is bigger than the file, or the file ends inside it
                const size_t keep = nativeStart + ( ( bytes.size() - nativeStart ) * variant ) / 120;
                damaged.resize( keep );
            }
            else
            {
                const size_t at = nativeStart + ( ( (UInt64) variant * 2654435761ULL ) % ( bytes.size() - nativeStart ) );
                damaged[ at ] ^= (UInt8) ( 0x01 << ( variant % 8 ) );
                // counts blown up
                if ( 0 == variant % 7 && at + 3 < damaged.size() ) { damaged[ at + 3 ] = 0x7F; }
            }
            CUnrealSkeletalMesh mesh;
            CORE::CString problem;
            if ( ReadMeshFromBytes( damaged, mesh, problem ) )
            {
                // when it reads, it is consistent: indices inside the vertices of their sections
                ++survived;
                for ( size_t l=0; l<mesh.GetLods().size(); ++l )
                    for ( size_t s=0; s<mesh.GetLods()[ l ].sections.size(); ++s )
                        ASSERT_TRUE( mesh.GetLods()[ l ].sections[ s ].materialIndex < mesh.GetMaterialSlots().size() || mesh.GetMaterialSlots().empty() );
            }
        }
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "Damaged skeletal meshes: " << survived << " of 400 variants still read as consistent meshes" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Morph: the MorphTarget of a UE 5.0 package is read and becomes a target on every submesh of LOD 0, none on LOD 1" )
    try
    {
        ASSERT_TRUE( RunMorphCase( DefaultMorphSpec() ) );
        // the targets are found by their outer when the mesh has no MorphTargets property
        SMorphSpec byOuter = DefaultMorphSpec();
        byOuter.declareProperty = false;
        ASSERT_TRUE( RunMorphCase( byOuter ) );
        // deltas of vertices that are in no section are counted and reported once
        SMorphSpec orphan = DefaultMorphSpec();
        orphan.orphanDelta = true;
        ASSERT_TRUE( RunMorphCase( orphan ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Morph: the layout without section indices and flags (EditorObjectVersion 22) is read" )
    try
    {
        SMorphSpec spec = DefaultMorphSpec();
        spec.editorVersion = 22;
        ASSERT_TRUE( RunMorphCase( spec ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Morph: the layout with section indices but no generated flag and no stripped flag (FortniteMainBranchObjectVersion 5) is read" )
    try
    {
        SMorphSpec spec = DefaultMorphSpec();
        spec.fortniteVersion = 5;
        ASSERT_TRUE( RunMorphCase( spec ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Morph: the layout with the source file name (FortniteMainBranchObjectVersion 158) is read" )
    try
    {
        SMorphSpec spec = DefaultMorphSpec();
        spec.fortniteVersion = 158;
        ASSERT_TRUE( RunMorphCase( spec ) );
        // without the stripped flag (UE5SpecialProjectStreamObjectVersion 7) the same bytes without that flag
        spec.specialVersion = 7;
        ASSERT_TRUE( RunMorphCase( spec ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Morph: a LOD model whose deltas are stripped for cooking gives a target without deltas and a note" )
    try
    {
        SMorphSpec spec = DefaultMorphSpec();
        spec.stripped = true;
        GUCEF::vector< UInt8 > bytes;
        BuildMorphMeshPackage( spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "mesh.uasset" ) );
        CUnrealSkeletalMeshReader meshReader;
        CUnrealSkeletalMesh mesh;
        ASSERT_TRUE( meshReader.Read( package, 0, mesh ) );
        CUnrealMorphTargetReader reader;
        ASSERT_TRUE( 1 == reader.ReadAll( package, 0, mesh ) );
        ASSERT_TRUE( 1 == mesh.GetMorphTargets().size() && 1 == mesh.GetMorphTargets()[ 0 ].lods.size() && mesh.GetMorphTargets()[ 0 ].lods[ 0 ].empty() );
        ASSERT_TRUE( 1 == reader.GetNotes().size() && reader.GetNotes()[ 0 ].HasSubstr( "stripped for cooking" ) >= 0 );
        CAssetScene scene;
        CConversionReport report;
        GUCEF::vector< Int32 > slots( 2, -1 );
        UInt32 rootNode = 0;
        ASSERT_TRUE( CUnrealSkeletalMeshConverter::AddToScene( mesh, slots, scene, report, rootNode ) );
        ASSERT_TRUE( 1 == scene.meshes[ 0 ].subMeshes[ 0 ].morphTargets.size() && 12 == scene.meshes[ 0 ].subMeshes[ 0 ].morphTargets[ 0 ].positionDeltas.size() );
        ASSERT_TRUE( 0.0f == scene.meshes[ 0 ].subMeshes[ 0 ].morphTargets[ 0 ].positionDeltas[ 4 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Morph: a damaged count of deltas fails cleanly and the mesh still converts without targets" )
    try
    {
        SMorphSpec spec = DefaultMorphSpec();
        spec.deltaCountOverride = 1000000;
        GUCEF::vector< UInt8 > bytes;
        BuildMorphMeshPackage( spec, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "mesh.uasset" ) );
        CUnrealMorphTargetReader reader;
        CUnrealSkeletalMesh::SMorphTarget target;
        ASSERT_FALSE( reader.Read( package, 1, target ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "cannot be read" ) >= 0 );
        CUnrealSkeletalMeshReader meshReader;
        CUnrealSkeletalMesh mesh;
        ASSERT_TRUE( meshReader.Read( package, 0, mesh ) );
        ASSERT_TRUE( 0 == reader.ReadAll( package, 0, mesh ) && mesh.GetMorphTargets().empty() );
        ASSERT_TRUE( 1 == reader.GetNotes().size() );
        CAssetScene scene;
        CConversionReport report;
        GUCEF::vector< Int32 > slots( 2, -1 );
        UInt32 rootNode = 0;
        ASSERT_TRUE( CUnrealSkeletalMeshConverter::AddToScene( mesh, slots, scene, report, rootNode ) );
        ASSERT_TRUE( scene.meshes[ 0 ].subMeshes[ 0 ].morphTargets.empty() && 0 == CountReportItems( report, REPORTITEM_APPROXIMATION, "morph targets exist only on LOD 0" ) );
        // truncations of the export never crash and never read wrongly
        GUCEF::vector< UInt8 > good;
        BuildMorphMeshPackage( DefaultMorphSpec(), good );
        CUnrealPackage original;
        ASSERT_TRUE( original.OpenMemory( &good[ 0 ], (UInt32) good.size(), "mesh.uasset" ) );
        const UInt64 morphStart = (UInt64) original.GetExports()[ 1 ].serialOffset;
        for ( UInt32 variant=0; variant<60; ++variant )
        {
            GUCEF::vector< UInt8 > damaged( good );
            damaged.resize( morphStart + ( ( good.size() - morphStart ) * variant ) / 60 );
            CUnrealPackage cut;
            if ( !cut.OpenMemory( &damaged[ 0 ], (UInt32) damaged.size(), "mesh.uasset" ) || cut.GetExports().size() < 2 )
                continue;
            CUnrealMorphTargetReader cutReader;
            CUnrealSkeletalMesh::SMorphTarget cutTarget;
            if ( cutReader.Read( cut, 1, cutTarget ) )
                ASSERT_TRUE( cutTarget.lods.size() <= 1 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
/*-------------------------------------------------------------------------*/

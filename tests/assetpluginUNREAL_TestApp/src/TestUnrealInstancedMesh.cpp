/*
 *  assetpluginUNREAL_TestApp: Tests of the instanced mesh reader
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib.h"

#include <math.h>

#include "assetpluginUNREAL_UnrealVersions.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#include "assetpluginUNREAL_CUnrealInstancedMeshReader.h"

#include "TestUnrealWriter.h"

#include "TestUnrealInstancedMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)

static CTestType T( const char* name ) { return CTestType( name ); }

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1.0e-6;
}

/** The layout choices of one synthetic package; custom versions below zero are left out of the package */
struct SLayout
{
    Int32 ue4, ue5;
    Int32 mainBranch, releaseBranch, editorVersion, renderingVersion;
    UInt32 ucsEntries;
    UInt32 lodInfos;
    bool lodLegacy;                 /**< LOD infos without the map build id, as before rendering version 9 */
    bool hasSkipFlag;               /**< the flag is written (main branch 115 and up) */
    bool skip;                      /**< the value of the flag: instance data is left out */
    Int32 elementSize;
    Int32 countOverride;            /**< when not negative: the count written, whatever follows */
    Int32 customDataFloats;         /**< the NumCustomDataFloats property, 0 = not written */
    UInt32 customBulkCount;

    SLayout( void )
        : ue4( 522 ), ue5( 1012 ), mainBranch( 134 ), releaseBranch( 13 ), editorVersion( 37 ), renderingVersion( 48 )
        , ucsEntries( 0 ), lodInfos( 1 ), lodLegacy( false ), hasSkipFlag( true ), skip( false ), elementSize( 128 )
        , countOverride( -1 ), customDataFloats( 0 ), customBulkCount( 0 )
    {
    }
};

/** Row major matrices: a scale (2,3,4) with a translation, a quarter turn about Z with a translation, a mirror in X */
static const Float64 MatrixScaled[ 16 ] = { 2.0, 0.0, 0.0, 0.0,  0.0, 3.0, 0.0, 0.0,  0.0, 0.0, 4.0, 0.0,  100.0, 200.0, 300.0, 1.0 };
static const Float64 MatrixTurned[ 16 ] = { 0.0, 1.0, 0.0, 0.0,  -1.0, 0.0, 0.0, 0.0,  0.0, 0.0, 1.0, 0.0,  -5.0, 6.0, 7.0, 1.0 };
static const Float64 MatrixMirrored[ 16 ] = { -1.0, 0.0, 0.0, 0.0,  0.0, 1.0, 0.0, 0.0,  0.0, 0.0, 1.0, 0.0,  1.0, 2.0, 3.0, 1.0 };

static void
WriteMatrix( CTestByteWriter& out, const Float64* m, Int32 elementSize )
{
    for ( UInt32 c=0; c<16; ++c )
    {
        if ( 128 == elementSize )
            out.F64( m[ c ] );
        else
            out.F32( (Float32) m[ c ] );
    }
    for ( Int32 extra=elementSize-( 128 == elementSize ? 128 : 64 ); extra>0; --extra )
        out.U8( 0 );
}

/** Builds the package of one component export (export 0) from the matrices and the layout */
static void
BuildPackage( const SLayout& l, const Float64* const* matrices, UInt32 matrixCount, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -8, l.ue4, l.ue5 );
    writer.packageName = "/Game/Test/Level";
    if ( l.mainBranch >= 0 )
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FortniteMainBranchObjectVersion(), l.mainBranch ) );
    if ( l.releaseBranch >= 0 )
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::FortniteReleaseBranchObjectVersion(), l.releaseBranch ) );
    if ( l.editorVersion >= 0 )
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::EditorObjectVersion(), l.editorVersion ) );
    if ( l.renderingVersion >= 0 )
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::RenderingObjectVersion(), l.renderingVersion ) );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 componentClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "HierarchicalInstancedStaticMeshComponent" );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    if ( l.customDataFloats > 0 )
    {
        CTestPropertyWriter::SOpen o = p.Begin( "NumCustomDataFloats", T( "IntProperty" ) );
        body.I32( l.customDataFloats );
        p.End( o );
    }
    p.None();
    const Int64 scriptEnd = (Int64) body.Size();

    body.Bool32( false );                               // UObject guid
    if ( l.releaseBranch >= 4 )                         // UCS modified properties
    {
        body.I32( (Int32) l.ucsEntries );
        for ( UInt32 e=0; e<l.ucsEntries; ++e )
        {
            body.I32( -1 );
            writer.names.WriteName( body, "SomeProperty" );
            body.Guid( CUnrealGuid( 1, 2, 3, e ) );
        }
    }
    body.I32( (Int32) l.lodInfos );                     // LODData
    for ( UInt32 i=0; i<l.lodInfos; ++i )
    {
        body.U8( 0 );
        body.U8( 0 );
        if ( !l.lodLegacy )
            body.Guid( CUnrealGuid( 7, 7, 7, i ) );
        body.U8( 0 );                                   // bLoadVertexColorData
        body.I32( 0 );                                  // painted vertices
    }
    if ( l.mainBranch >= 166 )
        body.Bool32( false );
    if ( l.editorVersion >= 24 || l.mainBranch >= 11 )
        body.Bool32( false );                           // bCooked
    if ( l.hasSkipFlag )
        body.Bool32( !l.skip );
    if ( !( l.hasSkipFlag && l.skip ) )
    {
        body.I32( l.elementSize );
        body.I32( l.countOverride >= 0 ? l.countOverride : (Int32) matrixCount );
        for ( UInt32 m=0; m<matrixCount; ++m )
            WriteMatrix( body, matrices[ m ], l.elementSize );
        if ( l.renderingVersion >= 40 )
        {
            body.I32( 4 );
            body.I32( (Int32) l.customBulkCount );
            for ( UInt32 f=0; f<l.customBulkCount; ++f )
                body.F32( 0.5f );
        }
    }
    writer.AddExport( componentClass, 0, "Instances", body, writer.ue5 >= UE5_SCRIPT_SERIALIZATION_OFFSET ? scriptEnd : -1 );
    writer.Build( bytes );
}

/** Reads the export 0 of a package built from the layout */
static bool
ReadLayout( const SLayout& l, const Float64* const* matrices, UInt32 matrixCount, CUnrealInstancedMeshReader::TInstanceVector& instances, bool& hasData, UInt32& customFloats, CORE::CString& error, bool& readResult )
{
    GUCEF::vector< UInt8 > bytes;
    BuildPackage( l, matrices, matrixCount, bytes );
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "ism" ) )
        return false;
    readResult = CUnrealInstancedMeshReader::Read( package, 0, instances, hasData, customFloats, error );
    return true;
}

/** The two matrices of the first cases as transforms */
static bool
CheckTwo( const CUnrealInstancedMeshReader::TInstanceVector& instances )
{
    if ( 2 != instances.size() )
        return false;
    const CUnrealInstancedMeshReader::SInstance& a = instances[ 0 ];
    const CUnrealInstancedMeshReader::SInstance& b = instances[ 1 ];
    const Float64 half = sqrt( 0.5 );
    return Near( a.translation[ 0 ], 100.0 ) && Near( a.translation[ 1 ], 200.0 ) && Near( a.translation[ 2 ], 300.0 )
        && Near( a.scale[ 0 ], 2.0 ) && Near( a.scale[ 1 ], 3.0 ) && Near( a.scale[ 2 ], 4.0 )
        && Near( a.rotation[ 0 ], 0.0 ) && Near( a.rotation[ 1 ], 0.0 ) && Near( a.rotation[ 2 ], 0.0 ) && Near( a.rotation[ 3 ], 1.0 )
        && Near( b.translation[ 0 ], -5.0 ) && Near( b.translation[ 1 ], 6.0 ) && Near( b.translation[ 2 ], 7.0 )
        && Near( b.scale[ 0 ], 1.0 ) && Near( b.scale[ 1 ], 1.0 ) && Near( b.scale[ 2 ], 1.0 )
        && Near( b.rotation[ 0 ], 0.0 ) && Near( b.rotation[ 1 ], 0.0 ) && Near( b.rotation[ 2 ], half ) && Near( b.rotation[ 3 ], half );
}

static const Float64* const TwoMatrices[ 2 ] = { MatrixScaled, MatrixTurned };

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealInstancedMeshTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.InstancedMesh" );

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: the 1012 layout with two instances and an empty custom data array" )
    try
    {
        SLayout l;
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false, result = false;
        UInt32 floats = 99;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( result && hasData && 0 == floats && CheckTwo( instances ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: the 1008 layout without the skip flag and with 3 LOD infos" )
    try
    {
        SLayout l;
        l.ue5 = 1008;
        l.mainBranch = 80;
        l.releaseBranch = 4;
        l.hasSkipFlag = false;
        l.lodInfos = 3;
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false, result = false;
        UInt32 floats = 0;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( result && hasData && CheckTwo( instances ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: the 1004 layout has no release branch version and no construction script list" )
    try
    {
        SLayout l;
        l.ue5 = 1004;
        l.mainBranch = 59;
        l.releaseBranch = -1;
        l.hasSkipFlag = false;
        l.renderingVersion = 35;        // below 40: no custom data array
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false, result = false;
        UInt32 floats = 0;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( result && hasData && CheckTwo( instances ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: the 1017 layout with the skip flag set holds no instances and reads fine" )
    try
    {
        SLayout l;
        l.ue5 = 1017;
        l.mainBranch = 207;
        l.releaseBranch = 17;
        l.skip = true;
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = true, result = false;
        UInt32 floats = 0;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( result && !hasData && instances.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: the UE 4 form with single precision matrices gives the same transforms" )
    try
    {
        SLayout l;
        l.ue4 = 517;
        l.ue5 = 0;
        l.mainBranch = -1;
        l.releaseBranch = -1;
        l.hasSkipFlag = false;
        l.elementSize = 64;
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false, result = false;
        UInt32 floats = 0;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( result && hasData && CheckTwo( instances ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: an element size of 80 carries the UV bias and reads the same transforms" )
    try
    {
        SLayout l;
        l.ue4 = 517;
        l.ue5 = 0;
        l.mainBranch = -1;
        l.releaseBranch = -1;
        l.hasSkipFlag = false;
        l.elementSize = 80;
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false, result = false;
        UInt32 floats = 0;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( result && hasData && CheckTwo( instances ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: an element size of 96 is refused and the error names it" )
    try
    {
        SLayout l;
        l.elementSize = 96;
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false, result = true;
        UInt32 floats = 0;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( !result && !hasData && instances.empty() && error.HasSubstr( "96" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: a construction script list of 2 entries (56 bytes) is skipped" )
    try
    {
        SLayout l;
        l.ucsEntries = 2;
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false, result = false;
        UInt32 floats = 0;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( result && hasData && CheckTwo( instances ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: a mirrored matrix gives a negative X scale and no rotation" )
    try
    {
        SLayout l;
        const Float64* const matrices[ 1 ] = { MatrixMirrored };
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false, result = false;
        UInt32 floats = 0;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, matrices, 1, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( result && 1 == instances.size() );
        ASSERT_TRUE( Near( instances[ 0 ].scale[ 0 ], -1.0 ) && Near( instances[ 0 ].scale[ 1 ], 1.0 ) && Near( instances[ 0 ].scale[ 2 ], 1.0 ) );
        ASSERT_TRUE( Near( instances[ 0 ].rotation[ 3 ], 1.0 ) && Near( instances[ 0 ].translation[ 2 ], 3.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: the custom data floats per instance are reported" )
    try
    {
        SLayout l;
        l.customDataFloats = 3;
        l.customBulkCount = 6;
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false, result = false;
        UInt32 floats = 0;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( result && hasData && 3 == floats && CheckTwo( instances ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: a count past the end of the export and legacy light map LOD infos are refused" )
    try
    {
        SLayout l;
        l.countOverride = 100000;
        CUnrealInstancedMeshReader::TInstanceVector instances;
        bool hasData = false, result = true;
        UInt32 floats = 0;
        CORE::CString error;
        ASSERT_TRUE( ReadLayout( l, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( !result && !hasData && instances.empty() && !error.IsNULLOrEmpty() );

        SLayout legacy;
        legacy.renderingVersion = 5;
        legacy.lodLegacy = true;
        result = true;
        ASSERT_TRUE( ReadLayout( legacy, TwoMatrices, 2, instances, hasData, floats, error, result ) );
        ASSERT_TRUE( !result && error.HasSubstr( "legacy" ) >= 0 && error.HasSubstr( "5" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "InstancedMesh: MatrixToTransform of an axis permutation gives a unit quaternion" )
    try
    {
        // a half turn about X: rows (1,0,0), (0,-1,0), (0,0,-1)
        const Float64 m[ 16 ] = { 1.0, 0.0, 0.0, 0.0,  0.0, -1.0, 0.0, 0.0,  0.0, 0.0, -1.0, 0.0,  0.0, 0.0, 0.0, 1.0 };
        CUnrealInstancedMeshReader::SInstance out;
        CUnrealInstancedMeshReader::MatrixToTransform( m, out );
        ASSERT_TRUE( Near( out.rotation[ 0 ], 1.0 ) && Near( out.rotation[ 1 ], 0.0 ) && Near( out.rotation[ 2 ], 0.0 ) && Near( out.rotation[ 3 ], 0.0 ) );
        ASSERT_TRUE( Near( out.scale[ 0 ], 1.0 ) && Near( out.scale[ 1 ], 1.0 ) && Near( out.scale[ 2 ], 1.0 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

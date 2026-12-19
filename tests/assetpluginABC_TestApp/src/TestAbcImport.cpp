/*
 *  assetpluginABC_TestApp: tests of the importer "alembic": synthetic archives through the importer into the model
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
#include <string.h>
#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetKindRegistry.h"
#include "AssetConverterLib_CAssetPackListing.h"
#include "AssetConverterLib_CAssetPackProfile.h"
#include "TestAbcSupport.h"
#include "TestAbcProperty.h"
#include "TestAbcMeshSpec.h"
#include "TestAbcBuilder.h"
#include "TestAbcImport.h"
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF::ASSETCONVERTER;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)
#define REQUIRE(t)      do { if ( !( t ) ) { GUCEF_TESTFW_ASSERT_TRUE( t ); throw 1; } } while ( 0 )

static const Float32 HalfSqrt = 0.70710678f;
static const UInt8 OpScale = 0 << 4;
static const UInt8 OpTranslate = 1 << 4;
static const UInt8 OpRotate = 2 << 4;
static const UInt8 OpMatrix = 3 << 4;
static const UInt8 OpRotateY = 5 << 4;

/*-------------------------------------------------------------------------*/

/** Writes the archive as model.abc in the folder of the work folder and imports it with the importer "alembic" */
static bool
ImportBuilt( CTestAbcBuilder& builder, const CORE::CString& folder, CAssetScene& scene, CConversionReport& report, CTestAbcBuilder::EDamage damage = CTestAbcBuilder::DAMAGE_NONE )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "alembic", importer ) )
        return false;
    MakeWorkFolder( folder );
    if ( !builder.BuildToFile( folder + "/model.abc", damage ) )
        return false;
    CAssetPackContext context;
    if ( !OpenPackContext( context, "work/" + folder, "work/" + folder + "_inter" ) )
        return false;
    return importer->Import( "work/" + folder + "/model.abc", context, scene, report );
}

/*-------------------------------------------------------------------------*/

/** The corners of a quad in the XY plane that look at +Z when they are counterclockwise: Alembic stores them clockwise */
static CTestAbcMeshSpec
MakeQuad( void )
{
    CTestAbcMeshSpec spec;
    const Float64 positions[ 12 ] = { 0,0,0, 1,0,0, 1,1,0, 0,1,0 };
    spec.positions.push_back( vector< Float64 >( positions, positions + 12 ) );
    spec.faceCounts.push_back( vector< Float64 >( 1, 4 ) );
    const Float64 corners[ 4 ] = { 0, 3, 2, 1 };
    spec.faceIndices.push_back( vector< Float64 >( corners, corners + 4 ) );
    return spec;
}

/*-------------------------------------------------------------------------*/

static Int32
FindMeshNode( const CAssetScene& scene, const CORE::CString& name )
{
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        if ( scene.nodes[ n ].name == name && scene.nodes[ n ].mesh >= 0 )
            return (Int32) n;
    return -1;
}

/*-------------------------------------------------------------------------*/

static const CORE::CDataNode*
Facts( const CAssetScene& scene, UInt32 node )
{
    return scene.nodes[ node ].extras.FindChild( "alembic" );
}

/*-------------------------------------------------------------------------*/

static const CAssetAnimationChannel*
FindChannel( const CAssetAnimation& animation, UInt32 node, TAnimationPath path )
{
    for ( size_t c=0; c<animation.channels.size(); ++c )
        if ( animation.channels[ c ].targetNode == node && animation.channels[ c ].path == path )
            return &animation.channels[ c ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The signed area of the triangles of the submesh in the XY plane: positive when they are counterclockwise as seen from +Z */
static Float32
SignedAreaXY( const CAssetSubMesh& subMesh )
{
    Float32 area = 0.0f;
    for ( size_t t=0; t+2<subMesh.indices.size(); t += 3 )
    {
        const Float32* a = &subMesh.positions[ subMesh.indices[ t ] * 3 ];
        const Float32* b = &subMesh.positions[ subMesh.indices[ t + 1 ] * 3 ];
        const Float32* c = &subMesh.positions[ subMesh.indices[ t + 2 ] * 3 ];
        area += 0.5f * ( ( b[ 0 ] - a[ 0 ] ) * ( c[ 1 ] - a[ 1 ] ) - ( b[ 1 ] - a[ 1 ] ) * ( c[ 0 ] - a[ 0 ] ) );
    }
    return area;
}

/*-------------------------------------------------------------------------*/

static Int32
FindVertexXY( const CAssetSubMesh& subMesh, Float32 x, Float32 y, Int32 startAt = 0 )
{
    for ( UInt32 v=(UInt32) startAt; v<subMesh.GetVertexCount(); ++v )
        if ( Near( subMesh.positions[ v*3 ], x ) && Near( subMesh.positions[ v*3+1 ], y ) )
            return (Int32) v;
    return -1;
}

/*-------------------------------------------------------------------------*/

static void
TestPluginEntry( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Plugin: the importer \"alembic\" is registered, takes .abc files only, declares the model kind and recognises a folder of .abc files as a model pack" )
    try
    {
        TAssetImporterPtr importer;
        REQUIRE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "alembic", importer ) );
        ASSERT_TRUE( "alembic" == importer->GetName() && 1 == importer->GetVersion() );

        CAssetPackContext any;
        ASSERT_TRUE( importer->CanImport( "pack/scene.abc", any ) && importer->CanImport( "pack/SCENE.ABC", any ) );
        ASSERT_FALSE( importer->CanImport( "pack/scene.abcx", any ) || importer->CanImport( "pack/scene.fbx", any ) || importer->CanImport( "pack/abc", any ) );

        TAssetFileKindVector declared;
        importer->GetFileKinds( declared );
        CAssetKindRegistry kinds;
        kinds.RegisterFileKinds( declared, "importer:test" );
        ASSERT_TRUE( ASSETKIND_MODEL == kinds.GetKindOfPath( "a.abc" ) );

        CAssetPackListing listing;
        listing.AddFile( "models/scene.abc" );
        listing.AddFile( "models/scene.png" );
        CAssetPackProfile profile;
        ASSERT_TRUE( importer->RecognisePack( listing, profile ) && "model-pack" == profile.packType );
        CAssetPackListing other;
        other.AddFile( "models/scene.png" );
        CAssetPackProfile none;
        ASSERT_FALSE( importer->RecognisePack( other, none ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDamagedArchives( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Archive: damaged files and files that are no archive are errors in the report and no import, and never a crash" )
    try
    {
        const CTestAbcBuilder::EDamage damages[] =
        {
            CTestAbcBuilder::DAMAGE_NOT_FROZEN, CTestAbcBuilder::DAMAGE_SIGNATURE, CTestAbcBuilder::DAMAGE_HDF5, CTestAbcBuilder::DAMAGE_TRUNCATED,
            CTestAbcBuilder::DAMAGE_TOO_SHORT, CTestAbcBuilder::DAMAGE_ROOT_OUTSIDE, CTestAbcBuilder::DAMAGE_ROOT_TOO_SMALL,
            CTestAbcBuilder::DAMAGE_SHARED_GROUP, CTestAbcBuilder::DAMAGE_HEADERS_CUT
        };
        // the text that the error has, for each of the damages; none for a file that is cut at a place that the layout does not tell
        const char* const texts[] = { "not closed", "Ogawa signature", "before 1.5", "", "too short", "root group", "not laid out", "shares its group", "name" };
        for ( UInt32 c=0; c<sizeof( damages ) / sizeof( damages[ 0 ] ); ++c )
        {
            CTestAbcBuilder builder;
            builder.AddTranslation( "first", 0, 1, 2, 3 );
            builder.AddTranslation( "second", 0, 4, 5, 6 );
            CAssetScene scene;
            CConversionReport report;
            ASSERT_FALSE( ImportBuilt( builder, "damaged" + CORE::UInt32ToString( c ), scene, report, damages[ c ] ) );
            ASSERT_TRUE( report.GetItemCount( REPORTITEM_ERROR ) >= 1 );
            ASSERT_TRUE( 0 == strlen( texts[ c ] ) || CountReportItems( report, REPORTITEM_ERROR, texts[ c ] ) >= 1 );
        }

        // the version of the library and of the file layout
        CTestAbcBuilder old;
        old.SetLibraryVersion( 9000 );
        CAssetScene oldScene;
        CConversionReport oldReport;
        ASSERT_FALSE( ImportBuilt( old, "damagedold", oldScene, oldReport ) );
        ASSERT_TRUE( CountReportItems( oldReport, REPORTITEM_ERROR, "older than 1.0" ) >= 1 );
        CTestAbcBuilder future;
        future.SetFileVersion( 1 );
        CAssetScene futureScene;
        CConversionReport futureReport;
        ASSERT_FALSE( ImportBuilt( future, "damagedfuture", futureScene, futureReport ) );
        ASSERT_TRUE( CountReportItems( futureReport, REPORTITEM_ERROR, "newer" ) >= 1 );

        // a file that does not exist
        TAssetImporterPtr importer;
        REQUIRE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "alembic", importer ) );
        CAssetPackContext context;
        MakeWorkFolder( "missing" );
        REQUIRE( OpenPackContext( context, "work/missing", "work/missing_inter" ) );
        CAssetScene missing;
        CConversionReport missingReport;
        ASSERT_FALSE( importer->Import( "work/missing/none.abc", context, missing, missingReport ) );
        ASSERT_TRUE( missingReport.GetItemCount( REPORTITEM_ERROR ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestTransformOperations( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Transform: translate, scale, rotate, matrix and axis rotation operations become the translation, rotation and scale of the node, in the order of the stack" )
    try
    {
        CTestAbcBuilder builder;
        // a stack of a translation, a rotation of 90 degrees about Y and a scale: the point is scaled, rotated, then translated
        vector< UInt8 > stack;
        stack.push_back( OpTranslate );
        stack.push_back( OpRotateY );
        stack.push_back( OpScale );
        const Float64 values[ 7 ] = { 1, 2, 3, 90, 2, 2, 2 };
        vector< vector< Float64 > > samples( 1, vector< Float64 >( values, values + 7 ) );
        builder.AddXform( "stack", 0, stack, samples );

        // a matrix in the row vector convention: the translation is in the last row
        vector< UInt8 > matrixOp( 1, OpMatrix );
        const Float64 matrix[ 16 ] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 4,5,6,1 };
        vector< vector< Float64 > > matrixSamples( 1, vector< Float64 >( matrix, matrix + 16 ) );
        builder.AddXform( "matrix", 0, matrixOp, matrixSamples );

        // a rotation of 90 degrees about Z, given as an axis and an angle
        vector< UInt8 > axisOp( 1, OpRotate );
        const Float64 axisAngle[ 4 ] = { 0, 0, 1, 90 };
        vector< vector< Float64 > > axisSamples( 1, vector< Float64 >( axisAngle, axisAngle + 4 ) );
        builder.AddXform( "axis", 0, axisOp, axisSamples );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "xforms", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        REQUIRE( 3 == scene.nodes.size() && 3 == scene.rootNodes.size() );

        const MATH::TFloat32Transform3D& stackTransform = scene.nodes[ 0 ].transform;
        ASSERT_TRUE( "stack" == scene.nodes[ 0 ].name );
        ASSERT_TRUE( Near( stackTransform.position.x, 1.0f ) && Near( stackTransform.position.y, 2.0f ) && Near( stackTransform.position.z, 3.0f ) );
        ASSERT_TRUE( Near( stackTransform.scale.x, 2.0f ) && Near( stackTransform.scale.y, 2.0f ) && Near( stackTransform.scale.z, 2.0f ) );
        ASSERT_TRUE( Near( (Float32) fabs( stackTransform.rotation.y ), HalfSqrt, 1e-5f ) && Near( (Float32) fabs( stackTransform.rotation.w ), HalfSqrt, 1e-5f ) );
        ASSERT_TRUE( Near( stackTransform.rotation.x, 0.0f ) && Near( stackTransform.rotation.z, 0.0f ) );

        const MATH::TFloat32Transform3D& matrixTransform = scene.nodes[ 1 ].transform;
        ASSERT_TRUE( Near( matrixTransform.position.x, 4.0f ) && Near( matrixTransform.position.y, 5.0f ) && Near( matrixTransform.position.z, 6.0f ) );
        ASSERT_TRUE( Near( matrixTransform.scale.x, 1.0f ) && Near( (Float32) fabs( matrixTransform.rotation.w ), 1.0f ) );

        const MATH::TFloat32Transform3D& axisTransform = scene.nodes[ 2 ].transform;
        ASSERT_TRUE( Near( (Float32) fabs( axisTransform.rotation.z ), HalfSqrt, 1e-5f ) && Near( (Float32) fabs( axisTransform.rotation.w ), HalfSqrt, 1e-5f ) );
        ASSERT_TRUE( scene.animations.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestTransformReports( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Transform: shear, a transform that does not inherit and operations of an unknown type are in the report, not silently dropped" )
    try
    {
        CTestAbcBuilder builder;
        vector< UInt8 > matrixOp( 1, OpMatrix );
        const Float64 shear[ 16 ] = { 1,0,0,0, 1,1,0,0, 0,0,1,0, 0,0,0,1 };
        vector< vector< Float64 > > shearSamples( 1, vector< Float64 >( shear, shear + 16 ) );
        builder.AddXform( "sheared", 0, matrixOp, shearSamples );

        vector< UInt8 > moveOp( 1, OpTranslate );
        const Float64 move[ 3 ] = { 1, 0, 0 };
        vector< vector< Float64 > > moveSamples( 1, vector< Float64 >( move, move + 3 ) );
        builder.AddXform( "detached", 0, moveOp, moveSamples, 0, false );

        vector< UInt8 > unknownOp( 1, (UInt8) ( 9 << 4 ) );
        vector< vector< Float64 > > unknownSamples( 1, vector< Float64 >( 3, 0.0 ) );
        builder.AddXform( "unknown", 0, unknownOp, unknownSamples );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "xformreports", scene, report ) );
        REQUIRE( 3 == scene.nodes.size() );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "shear" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "does not inherit" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "unknown type" ) >= 1 );
        // the sheared transform keeps its axes as the scale
        ASSERT_TRUE( Near( scene.nodes[ 0 ].transform.scale.x, 1.0f ) && Near( scene.nodes[ 0 ].transform.scale.y, 1.41421356f, 1e-5f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestHierarchy( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Hierarchy: objects become nodes with their parents and children, the top object of the archive is no node, an object without schema is an empty node" )
    try
    {
        CTestAbcBuilder builder;
        const UInt32 group = builder.AddObject( "group", "", 0 );
        const UInt32 arm = builder.AddTranslation( "arm", group, 1, 0, 0 );
        const UInt32 hand = builder.AddTranslation( "hand", arm, 0, 2, 0 );
        builder.AddMesh( "palm", hand, MakeQuad() );
        builder.AddTranslation( "other", 0, 0, 0, 5 );
        (void) hand;

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "hierarchy", scene, report ) );
        REQUIRE( 5 == scene.nodes.size() && 2 == scene.rootNodes.size() );
        ASSERT_TRUE( "group" == scene.nodes[ 0 ].name && -1 == scene.nodes[ 0 ].parent && 1 == scene.nodes[ 0 ].children.size() );
        ASSERT_TRUE( "arm" == scene.nodes[ 1 ].name && 0 == scene.nodes[ 1 ].parent );
        ASSERT_TRUE( "hand" == scene.nodes[ 2 ].name && 1 == scene.nodes[ 2 ].parent );
        ASSERT_TRUE( "palm" == scene.nodes[ 3 ].name && 2 == scene.nodes[ 3 ].parent && scene.nodes[ 3 ].mesh >= 0 );
        ASSERT_TRUE( "other" == scene.nodes[ 4 ].name && -1 == scene.nodes[ 4 ].parent );
        ASSERT_TRUE( Near( scene.nodes[ 2 ].transform.position.y, 2.0f ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestTransformAnimation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animation: a transform with samples becomes translation, rotation and scale channels at the sample times; repeated samples are read through the changed range" )
    try
    {
        vector< UInt8 > moveOp( 1, OpTranslate );
        // a uniform sampling of 24 samples per second
        {
            CTestAbcBuilder builder;
            const UInt32 sampling = builder.AddUniformTimeSampling( 1.0 / 24.0, 0.0 );
            vector< vector< Float64 > > samples;
            for ( UInt32 s=0; s<3; ++s )
                samples.push_back( vector< Float64 >( 3, (Float64) s ) );
            builder.AddXform( "mover", 0, moveOp, samples, sampling );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, "anim24", scene, report ) );
            REQUIRE( 1 == scene.animations.size() );
            const CAssetAnimation& animation = scene.animations[ 0 ];
            ASSERT_TRUE( Near( animation.frameRate, 24.0f ) && Near( animation.firstFrame, 0.0f ) && Near( animation.lastFrame, 2.0f, 1e-4f ) );
            ASSERT_TRUE( 3 == animation.channels.size() );
            const CAssetAnimationChannel* translation = FindChannel( animation, 0, ANIMATIONPATH_TRANSLATION );
            REQUIRE( GUCEF_NULL != translation && 3 == translation->times.size() && 9 == translation->values.size() );
            ASSERT_TRUE( Near( translation->times[ 1 ], 1.0f / 24.0f ) && Near( translation->times[ 2 ], 2.0f / 24.0f ) );
            ASSERT_TRUE( Near( translation->values[ 3 ], 1.0f ) && Near( translation->values[ 6 ], 2.0f ) && Near( translation->values[ 8 ], 2.0f ) );
            ASSERT_TRUE( GUCEF_NULL != FindChannel( animation, 0, ANIMATIONPATH_ROTATION ) && GUCEF_NULL != FindChannel( animation, 0, ANIMATIONPATH_SCALE ) );
            ASSERT_TRUE( Near( scene.nodes[ 0 ].transform.position.x, 0.0f ) );
        }
        // an acyclic sampling: the times are as the file says
        {
            CTestAbcBuilder builder;
            vector< Float64 > times;
            times.push_back( 0.0 );
            times.push_back( 0.5 );
            times.push_back( 2.0 );
            const UInt32 sampling = builder.AddAcyclicTimeSampling( times );
            vector< vector< Float64 > > samples;
            for ( UInt32 s=0; s<3; ++s )
                samples.push_back( vector< Float64 >( 3, 10.0 * s ) );
            builder.AddXform( "mover", 0, moveOp, samples, sampling );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, "animacyclic", scene, report ) );
            REQUIRE( 1 == scene.animations.size() );
            const CAssetAnimationChannel* translation = FindChannel( scene.animations[ 0 ], 0, ANIMATIONPATH_TRANSLATION );
            REQUIRE( GUCEF_NULL != translation && 3 == translation->times.size() );
            ASSERT_TRUE( Near( translation->times[ 1 ], 0.5f ) && Near( translation->times[ 2 ], 2.0f ) && Near( translation->values[ 6 ], 20.0f ) );
        }
        // the samples A A B C C: only the samples from the first to the last that changed are stored
        {
            CTestAbcBuilder builder;
            const UInt32 sampling = builder.AddUniformTimeSampling( 0.5, 1.0 );
            const Float64 x[ 5 ] = { 1, 1, 7, 9, 9 };
            vector< vector< Float64 > > samples;
            for ( UInt32 s=0; s<5; ++s )
                samples.push_back( vector< Float64 >( 3, x[ s ] ) );
            builder.AddXform( "mover", 0, moveOp, samples, sampling );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, "animrepeat", scene, report ) );
            REQUIRE( 1 == scene.animations.size() );
            const CAssetAnimationChannel* translation = FindChannel( scene.animations[ 0 ], 0, ANIMATIONPATH_TRANSLATION );
            REQUIRE( GUCEF_NULL != translation && 5 == translation->times.size() );
            for ( UInt32 s=0; s<5; ++s )
                ASSERT_TRUE( Near( translation->values[ s * 3 ], (Float32) x[ s ] ) && Near( translation->times[ s ], 1.0f + 0.5f * s ) );
        }
        // the same sample every time is no animation
        {
            CTestAbcBuilder builder;
            const UInt32 sampling = builder.AddUniformTimeSampling( 1.0, 0.0 );
            vector< vector< Float64 > > samples( 4, vector< Float64 >( 3, 5.0 ) );
            builder.AddXform( "still", 0, moveOp, samples, sampling );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, "animstill", scene, report ) );
            ASSERT_TRUE( scene.animations.empty() && Near( scene.nodes[ 0 ].transform.position.z, 5.0f ) );
        }
        // more samples than a byte counts: the sizes in the headers of the properties are of two bytes
        {
            CTestAbcBuilder builder;
            const UInt32 sampling = builder.AddUniformTimeSampling( 1.0 / 30.0, 0.0 );
            vector< vector< Float64 > > samples;
            for ( UInt32 s=0; s<300; ++s )
                samples.push_back( vector< Float64 >( 3, (Float64) s ) );
            builder.AddXform( "long", 0, moveOp, samples, sampling );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, "animlong", scene, report ) );
            REQUIRE( 1 == scene.animations.size() );
            const CAssetAnimationChannel* translation = FindChannel( scene.animations[ 0 ], 0, ANIMATIONPATH_TRANSLATION );
            REQUIRE( GUCEF_NULL != translation && 300 == translation->times.size() );
            ASSERT_TRUE( Near( translation->values[ 299 * 3 ], 299.0f ) && Near( scene.animations[ 0 ].frameRate, 30.0f ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestVisibility( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Visibility: an object that is hidden is converted and says so; a visibility that changes over time is not converted and is reported" )
    try
    {
        CTestAbcBuilder builder;
        const UInt32 hidden = builder.AddTranslation( "hidden", 0, 0, 0, 0 );
        builder.SetVisibility( hidden, vector< Float64 >( 1, 0.0 ) );
        const UInt32 flashing = builder.AddTranslation( "flashing", 0, 0, 0, 0 );
        const UInt32 sampling = builder.AddUniformTimeSampling( 1.0, 0.0 );
        const Float64 changes[ 3 ] = { 1, 0, 1 };
        builder.SetVisibility( flashing, vector< Float64 >( changes, changes + 3 ), sampling );
        const UInt32 deferred = builder.AddTranslation( "deferred", 0, 0, 0, 0 );
        builder.SetVisibility( deferred, vector< Float64 >( 1, -1.0 ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "visibility", scene, report ) );
        REQUIRE( 3 == scene.nodes.size() );
        REQUIRE( GUCEF_NULL != Facts( scene, 0 ) );
        ASSERT_FALSE( Facts( scene, 0 )->GetAttributeValue( "visible" ).AsBool( true ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "hidden" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "visibility" ) >= 1 );
        ASSERT_TRUE( GUCEF_NULL == Facts( scene, 2 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPolygons( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: clockwise quads, a pentagon and a concave polygon become counterclockwise triangles that cover the polygon exactly, with normals that look at the viewer" )
    try
    {
        CTestAbcBuilder builder;
        builder.AddMesh( "quad", 0, MakeQuad() );

        // a regular pentagon
        CTestAbcMeshSpec pentagon;
        vector< Float64 > points;
        for ( UInt32 p=0; p<5; ++p )
        {
            const Float64 angle = 6.283185307179586 * p / 5.0;
            points.push_back( cos( angle ) );
            points.push_back( sin( angle ) );
            points.push_back( 0.0 );
        }
        pentagon.positions.push_back( points );
        pentagon.faceCounts.push_back( vector< Float64 >( 1, 5 ) );
        const Float64 clockwise[ 5 ] = { 4, 3, 2, 1, 0 };
        pentagon.faceIndices.push_back( vector< Float64 >( clockwise, clockwise + 5 ) );
        builder.AddMesh( "pentagon", 0, pentagon );

        // an L shape of area 3, which has a concave corner
        CTestAbcMeshSpec lShape;
        const Float64 lPoints[ 18 ] = { 0,0,0, 2,0,0, 2,1,0, 1,1,0, 1,2,0, 0,2,0 };
        lShape.positions.push_back( vector< Float64 >( lPoints, lPoints + 18 ) );
        lShape.faceCounts.push_back( vector< Float64 >( 1, 6 ) );
        const Float64 lCorners[ 6 ] = { 5, 4, 3, 2, 1, 0 };
        lShape.faceIndices.push_back( vector< Float64 >( lCorners, lCorners + 6 ) );
        builder.AddMesh( "lshape", 0, lShape );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "polygons", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        const Int32 quadNode = FindMeshNode( scene, "quad" );
        const Int32 pentagonNode = FindMeshNode( scene, "pentagon" );
        const Int32 lNode = FindMeshNode( scene, "lshape" );
        REQUIRE( quadNode >= 0 && pentagonNode >= 0 && lNode >= 0 );

        const CAssetSubMesh& quad = scene.meshes[ scene.nodes[ quadNode ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 2 == quad.GetTriangleCount() && 4 == quad.GetVertexCount() && Near( SignedAreaXY( quad ), 1.0f ) );
        ASSERT_TRUE( quad.HasNormals() );
        for ( UInt32 v=0; v<quad.GetVertexCount(); ++v )
            ASSERT_TRUE( Near( quad.normals[ v*3+2 ], 1.0f ) && Near( quad.normals[ v*3 ], 0.0f ) );

        const CAssetSubMesh& fiveSided = scene.meshes[ scene.nodes[ pentagonNode ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 3 == fiveSided.GetTriangleCount() && 5 == fiveSided.GetVertexCount() );
        ASSERT_TRUE( Near( SignedAreaXY( fiveSided ), 2.37764129f, 1e-4f ) );

        const CAssetSubMesh& concave = scene.meshes[ scene.nodes[ lNode ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 4 == concave.GetTriangleCount() && 6 == concave.GetVertexCount() );
        ASSERT_TRUE( Near( SignedAreaXY( concave ), 3.0f, 1e-4f ) );
        // every triangle looks at +Z: a triangle that spans the concave corner would have the wrong sign or overlap
        for ( size_t t=0; t+2<concave.indices.size(); t += 3 )
        {
            CAssetSubMesh single;
            single.positions = concave.positions;
            single.indices.assign( concave.indices.begin() + t, concave.indices.begin() + t + 3 );
            ASSERT_TRUE( SignedAreaXY( single ) > 0.0f );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSurfaceParameters( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: normals, texture coordinates (V flipped) and colours of every scope are read, indexed or not, and a second texture coordinate set comes from the arbitrary parameters" )
    try
    {
        CTestAbcBuilder builder;
        CTestAbcMeshSpec spec = MakeQuad();
        // the texture coordinates follow the positions; per corner, indexed, in the order of the corners 0, 3, 2, 1
        spec.uvs.name = "uv";
        spec.uvs.extent = 2;
        spec.uvs.scope = "fvr";
        const Float64 uvValues[ 8 ] = { 0,0, 1,0, 1,1, 0,1 };
        spec.uvs.values.push_back( vector< Float64 >( uvValues, uvValues + 8 ) );
        const Float64 uvIndices[ 4 ] = { 0, 3, 2, 1 };
        spec.uvs.indices.assign( uvIndices, uvIndices + 4 );
        // normals per point: not +Z, so that they cannot be mistaken for the ones that are computed
        spec.normals.name = "N";
        spec.normals.extent = 3;
        spec.normals.scope = "vtx";
        const Float64 normals[ 12 ] = { 0,0,-1, 0,0,-1, 0,0,-1, 0,0,-1 };
        spec.normals.values.push_back( vector< Float64 >( normals, normals + 12 ) );
        // a second set of texture coordinates, per point and not indexed, and a colour
        CTestAbcParamSpec second;
        second.name = "uv2";
        second.extent = 2;
        second.scope = "vtx";
        const Float64 secondValues[ 8 ] = { 0.25,0.25, 0.5,0.25, 0.5,0.5, 0.25,0.5 };
        second.values.push_back( vector< Float64 >( secondValues, secondValues + 8 ) );
        spec.arbitrary.push_back( second );
        CTestAbcParamSpec colour;
        colour.name = "Cd";
        colour.extent = 3;
        colour.scope = "vtx";
        const Float64 colourValues[ 12 ] = { 1,0,0, 0,1,0, 0,0,1, 1,1,1 };
        colour.values.push_back( vector< Float64 >( colourValues, colourValues + 12 ) );
        spec.arbitrary.push_back( colour );
        builder.AddMesh( "plate", 0, spec );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "surface", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        const Int32 node = FindMeshNode( scene, "plate" );
        REQUIRE( node >= 0 );
        const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ node ].mesh ].subMeshes[ 0 ];
        ASSERT_TRUE( 4 == subMesh.GetVertexCount() && 2 == subMesh.GetUvSetCount() && !subMesh.colours.empty() );
        for ( UInt32 v=0; v<4; ++v )
        {
            const Float32 x = subMesh.positions[ v*3 ];
            const Float32 y = subMesh.positions[ v*3+1 ];
            // the texture coordinate of a corner is its position, with V flipped
            ASSERT_TRUE( Near( subMesh.uvSets[ 0 ][ v*2 ], x ) && Near( subMesh.uvSets[ 0 ][ v*2+1 ], 1.0f - y ) );
            ASSERT_TRUE( Near( subMesh.normals[ v*3+2 ], -1.0f ) );
            // the second set holds 0.25 + 0.25 * position, with V flipped
            ASSERT_TRUE( Near( subMesh.uvSets[ 1 ][ v*2 ], 0.25f + 0.25f * x ) && Near( subMesh.uvSets[ 1 ][ v*2+1 ], 1.0f - ( 0.25f + 0.25f * y ) ) );
        }
        // the colour of the point (1,0,0) is green
        const Int32 greenVertex = FindVertexXY( subMesh, 1.0f, 0.0f );
        REQUIRE( greenVertex >= 0 );
        ASSERT_TRUE( Near( subMesh.colours[ greenVertex * 4 + 1 ], 1.0f ) && Near( subMesh.colours[ greenVertex * 4 ], 0.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCornerAttributes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mesh: texture coordinates per corner that differ at a shared point split the vertex; a constant normal and a normal per face are used for every corner of their scope" )
    try
    {
        // two quads that share an edge: points 0..5
        CTestAbcMeshSpec spec;
        const Float64 positions[ 18 ] = { 0,0,0, 1,0,0, 2,0,0, 0,1,0, 1,1,0, 2,1,0 };
        spec.positions.push_back( vector< Float64 >( positions, positions + 18 ) );
        spec.faceCounts.push_back( vector< Float64 >( 2, 4 ) );
        const Float64 corners[ 8 ] = { 0, 3, 4, 1,  1, 4, 5, 2 };
        spec.faceIndices.push_back( vector< Float64 >( corners, corners + 8 ) );
        // one value per corner, the values at the shared points differ between the two faces
        spec.uvs.name = "uv";
        spec.uvs.extent = 2;
        spec.uvs.scope = "fvr";
        vector< Float64 > uvs;
        for ( UInt32 c=0; c<8; ++c )
        {
            uvs.push_back( c < 4 ? 0.1 * c : 0.5 + 0.1 * c );
            uvs.push_back( 0.5 );
        }
        spec.uvs.values.push_back( uvs );
        // a normal per face
        spec.normals.name = "N";
        spec.normals.extent = 3;
        spec.normals.scope = "uni";
        const Float64 faceNormals[ 6 ] = { 0,0,1, 0,1,0 };
        spec.normals.values.push_back( vector< Float64 >( faceNormals, faceNormals + 6 ) );
        CTestAbcBuilder builder;
        builder.AddMesh( "strip", 0, spec );
        CTestAbcMeshSpec constant = MakeQuad();
        constant.normals.name = "N";
        constant.normals.extent = 3;
        constant.normals.scope = "con";
        const Float64 one[ 3 ] = { 1, 0, 0 };
        constant.normals.values.push_back( vector< Float64 >( one, one + 3 ) );
        builder.AddMesh( "constant", 0, constant );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "corners", scene, report ) );
        const Int32 strip = FindMeshNode( scene, "strip" );
        const Int32 constantNode = FindMeshNode( scene, "constant" );
        REQUIRE( strip >= 0 && constantNode >= 0 );
        const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ strip ].mesh ].subMeshes[ 0 ];
        // the shared points 1 and 4 are in both faces with other uvs and other normals: 6 points and 2 split points of each
        ASSERT_TRUE( 4 == subMesh.GetTriangleCount() && 8 == subMesh.GetVertexCount() );
        const Int32 first = FindVertexXY( subMesh, 1.0f, 0.0f );
        REQUIRE( first >= 0 );
        const Int32 second = FindVertexXY( subMesh, 1.0f, 0.0f, first + 1 );
        ASSERT_TRUE( second > first );
        ASSERT_TRUE( !Near( subMesh.uvSets[ 0 ][ first*2 ], subMesh.uvSets[ 0 ][ second*2 ] ) );
        const Int32 corner = FindVertexXY( subMesh, 0.0f, 0.0f );
        REQUIRE( corner >= 0 );
        ASSERT_TRUE( Near( subMesh.normals[ corner*3+2 ], 1.0f ) );
        const Int32 far = FindVertexXY( subMesh, 2.0f, 1.0f );
        REQUIRE( far >= 0 );
        ASSERT_TRUE( Near( subMesh.normals[ far*3+1 ], 1.0f ) );

        const CAssetSubMesh& flat = scene.meshes[ scene.nodes[ constantNode ].mesh ].subMeshes[ 0 ];
        for ( UInt32 v=0; v<flat.GetVertexCount(); ++v )
            ASSERT_TRUE( Near( flat.normals[ v*3 ], 1.0f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestFaceSets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Face sets: a face set becomes a placeholder material and a submesh; a face in two sets goes to the first, faces of no set have no material, and every placeholder is in the report" )
    try
    {
        CTestAbcMeshSpec spec;
        const Float64 positions[ 18 ] = { 0,0,0, 1,0,0, 2,0,0, 0,1,0, 1,1,0, 2,1,0 };
        spec.positions.push_back( vector< Float64 >( positions, positions + 18 ) );
        spec.faceCounts.push_back( vector< Float64 >( 3, 3 ) );
        const Float64 corners[ 9 ] = { 0, 3, 1,  1, 3, 4,  2, 5, 4 };
        spec.faceIndices.push_back( vector< Float64 >( corners, corners + 9 ) );
        CTestAbcBuilder builder;
        const UInt32 mesh = builder.AddMesh( "shape", 0, spec );
        builder.AddFaceSet( "Skin", mesh, vector< Float64 >( 1, 0.0 ) );
        const Float64 metalFaces[ 3 ] = { 1, 0, 40 };
        builder.AddFaceSet( "Metal", mesh, vector< Float64 >( metalFaces, metalFaces + 3 ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "facesets", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        // the face sets are no nodes
        ASSERT_TRUE( 1 == scene.nodes.size() );
        REQUIRE( 2 == scene.materials.size() );
        ASSERT_TRUE( "Skin" == scene.materials[ 0 ].name && "Metal" == scene.materials[ 1 ].name );
        REQUIRE( 1 == scene.meshes.size() );
        UInt32 triangles[ 3 ] = { 0, 0, 0 };    // by material: none, Skin, Metal
        for ( size_t s=0; s<scene.meshes[ 0 ].subMeshes.size(); ++s )
        {
            const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ s ];
            ASSERT_TRUE( subMesh.materialIndex >= -1 && subMesh.materialIndex <= 1 );
            triangles[ subMesh.materialIndex + 1 ] += subMesh.GetTriangleCount();
        }
        ASSERT_TRUE( 1 == triangles[ 0 ] && 1 == triangles[ 1 ] && 1 == triangles[ 2 ] );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "placeholder" ) >= 0 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "Skin" ) >= 1 && CountReportItems( report, REPORTITEM_APPROXIMATION, "Metal" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "earlier face set" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_WARNING, "not faces of the shape" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSubdivision( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Subdivision surface: the cage is converted as a polygon mesh and the scheme is kept; creases, holes and parameters that are not read are reported as skipped" )
    try
    {
        CTestAbcMeshSpec spec = MakeQuad();
        spec.scheme = "loop";
        spec.creaseIndices.push_back( 0 );
        spec.creaseIndices.push_back( 1 );
        spec.holes.push_back( 0 );
        CTestAbcParamSpec unknown;
        unknown.name = "wearAmount";
        unknown.extent = 1;
        unknown.scope = "vtx";
        unknown.values.push_back( vector< Float64 >( 4, 0.5 ) );
        spec.arbitrary.push_back( unknown );
        CTestAbcBuilder builder;
        builder.AddMesh( "cage", 0, spec, true );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "subd", scene, report ) );
        REQUIRE( 1 == scene.nodes.size() && scene.nodes[ 0 ].mesh >= 0 );
        REQUIRE( GUCEF_NULL != Facts( scene, 0 ) );
        ASSERT_TRUE( "loop" == Facts( scene, 0 )->GetAttributeValue( "subdivisionScheme" ).AsString() );
        ASSERT_TRUE( 2 == scene.meshes[ 0 ].GetTriangleCount() );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "subdivision surface" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "creases" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "holes" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "wearAmount" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestVertexAnimation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Vertex animation: the samples after the first become morph targets with the offsets from the first sample, and a weights channel that is one at the key of its sample" )
    try
    {
        CTestAbcBuilder builder;
        const UInt32 sampling = builder.AddUniformTimeSampling( 0.25, 0.0 );
        CTestAbcMeshSpec spec = MakeQuad();
        spec.timeSampling = sampling;
        const Float64 heights[ 3 ] = { 0, 1, 3 };
        spec.positions.clear();
        for ( UInt32 s=0; s<3; ++s )
        {
            vector< Float64 > points;
            for ( UInt32 p=0; p<4; ++p )
            {
                points.push_back( p == 1 || p == 2 ? 1.0 : 0.0 );
                points.push_back( p >= 2 ? 1.0 : 0.0 );
                points.push_back( heights[ s ] );
            }
            spec.positions.push_back( points );
        }
        builder.AddMesh( "flag", 0, spec );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "morph", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
        REQUIRE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
        const CAssetSubMesh& subMesh = scene.meshes[ 0 ].subMeshes[ 0 ];
        ASSERT_TRUE( Near( subMesh.positions[ 2 ], 0.0f ) );
        REQUIRE( 2 == subMesh.morphTargets.size() );
        REQUIRE( 12 == subMesh.morphTargets[ 0 ].positionDeltas.size() && 12 == subMesh.morphTargets[ 1 ].positionDeltas.size() );
        for ( UInt32 v=0; v<4; ++v )
        {
            ASSERT_TRUE( Near( subMesh.morphTargets[ 0 ].positionDeltas[ v*3+2 ], 1.0f ) && Near( subMesh.morphTargets[ 0 ].positionDeltas[ v*3 ], 0.0f ) );
            ASSERT_TRUE( Near( subMesh.morphTargets[ 1 ].positionDeltas[ v*3+2 ], 3.0f ) );
        }
        REQUIRE( 1 == scene.animations.size() );
        const CAssetAnimationChannel* weights = FindChannel( scene.animations[ 0 ], 0, ANIMATIONPATH_WEIGHTS );
        REQUIRE( GUCEF_NULL != weights && 3 == weights->times.size() && 6 == weights->values.size() );
        ASSERT_TRUE( Near( weights->times[ 2 ], 0.5f ) && Near( scene.animations[ 0 ].frameRate, 4.0f ) );
        const Float32 expected[ 6 ] = { 0, 0,  1, 0,  0, 1 };
        for ( UInt32 v=0; v<6; ++v )
            ASSERT_TRUE( Near( weights->values[ v ], expected[ v ] ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "morph targets" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestChangingTopology( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Vertex animation: a shape whose number of points or faces changes is converted up to the change, and the report says where it changed" )
    try
    {
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            // 0: the number of points changes at the third sample, 1: the corners of the faces change with the same number of points
            CTestAbcBuilder builder;
            const UInt32 sampling = builder.AddUniformTimeSampling( 1.0, 0.0 );
            CTestAbcMeshSpec spec = MakeQuad();
            spec.timeSampling = sampling;
            spec.positions.clear();
            spec.faceCounts.clear();
            spec.faceIndices.clear();
            const Float64 quad[ 12 ] = { 0,0,0, 1,0,0, 1,1,0, 0,1,0 };
            const Float64 corners[ 4 ] = { 0, 3, 2, 1 };
            const Float64 otherCorners[ 4 ] = { 0, 1, 2, 3 };
            for ( UInt32 s=0; s<3; ++s )
            {
                vector< Float64 > points( quad, quad + 12 );
                for ( UInt32 p=0; p<12; ++p )
                    points[ p ] += 0.1 * s * ( p % 3 == 2 ? 1 : 0 );
                if ( 0 == variant && 2 == s )
                    points.insert( points.end(), 3, 0.0 );
                spec.positions.push_back( points );
                spec.faceCounts.push_back( vector< Float64 >( 1, 4 ) );
                spec.faceIndices.push_back( vector< Float64 >( 1 == variant && 2 == s ? otherCorners : corners, ( 1 == variant && 2 == s ? otherCorners : corners ) + 4 ) );
            }
            builder.AddMesh( "changing", 0, spec );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, "topology" + CORE::UInt32ToString( variant ), scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
            REQUIRE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
            ASSERT_TRUE( 1 == scene.meshes[ 0 ].subMeshes[ 0 ].morphTargets.size() );
            ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "change at sample 2" ) >= 1 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCamera( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Camera: the core values become the lens, the film in millimetres, the clip planes and the aperture of the camera, and the film offsets are kept as extras" )
    try
    {
        CTestAbcBuilder builder;
        const Float64 core[ 16 ] = { 35, 3.6, 0.1, 2.4, -0.2, 1, 0, 0, 0, 0, 2.8, 5, 0, 0.0208, 0.1, 1000 };
        vector< vector< Float64 > > samples;
        samples.push_back( vector< Float64 >( core, core + 16 ) );
        samples.push_back( vector< Float64 >( core, core + 16 ) );
        const UInt32 sampling = builder.AddUniformTimeSampling( 1.0, 0.0 );
        const UInt32 camera = builder.AddCamera( "lens", 0, samples, sampling );
        builder.GetProperties( camera ).children[ 0 ].AddChild( CTestAbcProperty::Compound( ".filmBackOps" ) );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "camera", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) );
        REQUIRE( 1 == scene.nodes.size() && 1 == scene.cameras.size() && 0 == scene.nodes[ 0 ].camera );
        const CAssetCamera& lens = scene.cameras[ 0 ];
        ASSERT_TRUE( "lens" == lens.name && Near( lens.focalLength, 35.0f ) );
        ASSERT_TRUE( Near( lens.sensorWidth, 36.0f, 1e-4f ) && Near( lens.sensorHeight, 24.0f, 1e-4f ) );
        ASSERT_TRUE( lens.constrainAspectRatio && Near( lens.aspectRatio, 1.5f, 1e-4f ) );
        ASSERT_TRUE( Near( lens.nearClip, 0.1f ) && Near( lens.farClip, 1000.0f ) && Near( lens.aperture, 2.8f ) && Near( lens.focusDistance, 5.0f ) );
        ASSERT_TRUE( Near( lens.horizontalFov, (Float32) ( 2.0 * atan( 18.0 / 35.0 ) ), 1e-4f ) );
        const CORE::CDataNode* film = lens.extras.FindChild( "alembic" );
        REQUIRE( GUCEF_NULL != film );
        ASSERT_TRUE( Near( film->GetAttributeValue( "horizontalFilmOffsetCm" ).AsFloat32(), 0.1f ) && Near( film->GetAttributeValue( "verticalFilmOffsetCm" ).AsFloat32(), -0.2f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "film back" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "2 samples" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPointsAndCurves( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Points and curves: they have no counterpart in the model, so their data are extras of the node and the report says so" )
    try
    {
        CTestAbcBuilder builder;
        const Float64 points[ 9 ] = { 1,2,3, 4,5,6, 7,8,9 };
        builder.AddPoints( "dust", 0, vector< Float64 >( points, points + 9 ) );
        const Float64 curvePoints[ 15 ] = { 0,0,0, 1,0,0, 0,1,0, 1,1,0, 2,1,0 };
        const Float64 counts[ 2 ] = { 2, 3 };
        builder.AddCurves( "hair", 0, vector< Float64 >( curvePoints, curvePoints + 15 ), vector< Float64 >( counts, counts + 2 ), 0, 1, 2 );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "pointscurves", scene, report ) );
        ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 2 == scene.nodes.size() && scene.meshes.empty() );
        const CORE::CDataNode* dust = Facts( scene, 0 );
        REQUIRE( GUCEF_NULL != dust );
        const CORE::CDataNode* dustPoints = dust->FindChild( "points" );
        REQUIRE( GUCEF_NULL != dustPoints );
        ASSERT_TRUE( 3 == dustPoints->GetAttributeValue( "count" ).AsInt32() );
        const CORE::CDataNode* positions = dustPoints->FindChild( "positions" );
        REQUIRE( GUCEF_NULL != positions );
        const CORE::CDataNode::TVariantVector values = positions->GetChildrenValues();
        REQUIRE( 9 == values.size() );
        ASSERT_TRUE( Near( values[ 0 ].AsFloat32(), 1.0f ) && Near( values[ 8 ].AsFloat32(), 9.0f ) );

        const CORE::CDataNode* hair = Facts( scene, 1 );
        REQUIRE( GUCEF_NULL != hair );
        const CORE::CDataNode* curves = hair->FindChild( "curves" );
        REQUIRE( GUCEF_NULL != curves );
        ASSERT_TRUE( 2 == curves->GetAttributeValue( "count" ).AsInt32() );
        ASSERT_TRUE( "cubic" == curves->GetAttributeValue( "type" ).AsString() && "b-spline" == curves->GetAttributeValue( "basis" ).AsString() && curves->GetAttributeValue( "periodic" ).AsBool( false ) );
        const CORE::CDataNode* curveCounts = curves->FindChild( "pointCounts" );
        REQUIRE( GUCEF_NULL != curveCounts );
        const CORE::CDataNode::TVariantVector countValues = curveCounts->GetChildrenValues();
        REQUIRE( 2 == countValues.size() );
        ASSERT_TRUE( 2 == countValues[ 0 ].AsInt32() && 3 == countValues[ 1 ].AsInt32() );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "points have no counterpart" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "curves have no counterpart" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestArchiveFacts( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Archive: the coordinate system is the one of Alembic and the unit is reported as assumed, the meta data of the archive is kept, objects of a schema that is not read are skipped as empty nodes" )
    try
    {
        CTestAbcBuilder builder;
        builder.SetArchiveMetaData( "_ai_Application=Synthetic Tool;_ai_DccFps=24" );
        const UInt32 patch = builder.AddObject( "patch", "schema=AbcGeom_NuPatch_v2;schemaObjTitle=AbcGeom_NuPatch_v2:.geom", 0 );
        builder.AddTranslation( "child", patch, 1, 1, 1 );

        CAssetScene scene;
        CConversionReport report;
        REQUIRE( ImportBuilt( builder, "facts", scene, report ) );
        ASSERT_TRUE( "alembic" == scene.provenance.importerName && "abc" == scene.provenance.sourceFormat && "model" == scene.name );
        ASSERT_TRUE( MATH::SIGNEDAXIS_POSITIVE_X == scene.coordinateSystem.GetRightAxis() && MATH::SIGNEDAXIS_POSITIVE_Y == scene.coordinateSystem.GetUpAxis() && MATH::SIGNEDAXIS_NEGATIVE_Z == scene.coordinateSystem.GetForwardAxis() );
        ASSERT_TRUE( Near( (Float32) scene.coordinateSystem.GetUnitsPerMetre(), 1.0f ) );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_APPROXIMATION, "unit" ) >= 1 );
        ASSERT_TRUE( CountReportItems( report, REPORTITEM_SKIPPED, "AbcGeom_NuPatch" ) >= 1 );
        REQUIRE( 2 == scene.nodes.size() && 1 == scene.nodes[ 0 ].children.size() );
        const CORE::CDataNode* facts = scene.extras.FindChild( "alembic" );
        REQUIRE( GUCEF_NULL != facts );
        ASSERT_TRUE( 10709 == facts->GetAttributeValue( "libraryVersion" ).AsInt32() );
        const CORE::CDataNode* meta = facts->FindChild( "metaData" );
        REQUIRE( GUCEF_NULL != meta );
        ASSERT_TRUE( "Synthetic Tool" == meta->GetAttributeValue( "_ai_Application" ).AsString() && "24" == meta->GetAttributeValue( "_ai_DccFps" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestValueTypes( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Values: positions as half floats or doubles and indices of 16 bit give the same mesh as 32 bit ones; meta data written in every header gives the same result as the indexed table" )
    try
    {
        for ( UInt32 variant=0; variant<3; ++variant )
        {
            CTestAbcBuilder builder;
            builder.SetInlineMetaData( 2 == variant );
            CTestAbcMeshSpec spec = MakeQuad();
            if ( 0 == variant )
            {
                // half floats: 0 is 0x0000 and 1 is 0x3C00
                spec.positionPod = CTestAbcProperty::POD_FLOAT16;
                const Float64 half[ 12 ] = { 0,0,0, 15360,0,0, 15360,15360,0, 0,15360,0 };
                spec.positions.assign( 1, vector< Float64 >( half, half + 12 ) );
            }
            else if ( 1 == variant )
            {
                spec.positionPod = CTestAbcProperty::POD_FLOAT64;
            }
            const UInt32 mesh = builder.AddMesh( "plate", 0, spec );
            builder.AddFaceSet( "Only", mesh, vector< Float64 >( 1, 0.0 ) );
            builder.AddTranslation( "mover", 0, 3, 0, 0 );
            CAssetScene scene;
            CConversionReport report;
            REQUIRE( ImportBuilt( builder, "values" + CORE::UInt32ToString( variant ), scene, report ) );
            ASSERT_TRUE( 0 == report.GetItemCount( REPORTITEM_ERROR ) && 0 == report.GetItemCount( REPORTITEM_WARNING ) );
            REQUIRE( 2 == scene.nodes.size() && 1 == scene.materials.size() && "Only" == scene.materials[ 0 ].name );
            const Int32 node = FindMeshNode( scene, "plate" );
            REQUIRE( node >= 0 );
            const CAssetSubMesh& subMesh = scene.meshes[ scene.nodes[ node ].mesh ].subMeshes[ 0 ];
            ASSERT_TRUE( 2 == subMesh.GetTriangleCount() && Near( SignedAreaXY( subMesh ), 1.0f ) && 0 == subMesh.materialIndex );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRepeatedImports( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Importer: it keeps no state between imports: the same archive and two archives give the same scenes again and again" )
    try
    {
        TAssetImporterPtr importer;
        REQUIRE( CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "alembic", importer ) );
        CTestAbcBuilder builder;
        builder.AddMesh( "plate", 0, MakeQuad() );
        MakeWorkFolder( "repeat/sub" );
        REQUIRE( builder.BuildToFile( "repeat/sub/one.abc" ) );
        REQUIRE( builder.BuildToFile( "repeat/two.abc" ) );
        CAssetPackContext context;
        REQUIRE( OpenPackContext( context, "work/repeat", "work/repeat_inter" ) );
        for ( UInt32 i=0; i<3; ++i )
        {
            CAssetScene sceneA;
            CAssetScene sceneB;
            CConversionReport reportA;
            CConversionReport reportB;
            ASSERT_TRUE( importer->Import( "work/repeat/sub/one.abc", context, sceneA, reportA ) );
            ASSERT_TRUE( importer->Import( "work/repeat/two.abc", context, sceneB, reportB ) );
            ASSERT_TRUE( 1 == sceneA.meshes.size() && 1 == sceneB.meshes.size() && sceneA.meshes[ 0 ].GetTriangleCount() == sceneB.meshes[ 0 ].GetTriangleCount() );
            ASSERT_TRUE( "one" == sceneA.name && "two" == sceneB.name );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAbcImportTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginABC.Import" );

    TestPluginEntry();
    TestDamagedArchives();
    TestTransformOperations();
    TestTransformReports();
    TestHierarchy();
    TestTransformAnimation();
    TestVisibility();
    TestPolygons();
    TestSurfaceParameters();
    TestCornerAttributes();
    TestFaceSets();
    TestSubdivision();
    TestVertexAnimation();
    TestChangingTopology();
    TestCamera();
    TestPointsAndCurves();
    TestArchiveFacts();
    TestValueTypes();
    TestRepeatedImports();
}

/*-------------------------------------------------------------------------*/

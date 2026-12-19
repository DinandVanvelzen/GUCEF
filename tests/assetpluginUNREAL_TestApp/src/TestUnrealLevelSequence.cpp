/*
 *  assetpluginUNREAL_TestApp: Tests of the LevelSequence reader and converter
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

#include "AssetConverterLib.h"

#include "assetpluginUNREAL_UnrealVersions.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#include "assetpluginUNREAL_CUnrealMovieSceneReader.h"
#include "assetpluginUNREAL_CUnrealLevelSequenceConverter.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealLevelSequence.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCONVERTER;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

static const CUnrealGuid CameraGuid( 0xA0000001, 0xB0000002, 0xC0000003, 0xD0000004 );
static const CUnrealGuid PropGuid( 0xA1000001, 0xB1000002, 0xC1000003, 0xD1000004 );
static const CUnrealGuid LensGuid( 0xA2000001, 0xB2000002, 0xC2000003, 0xD2000004 );

/*-------------------------------------------------------------------------*/

static bool
Near( Float64 a, Float64 b, Float64 tolerance = 1e-3 )
{
    return fabs( a - b ) <= tolerance;
}

/*-------------------------------------------------------------------------*/

static UInt32
CountItems( const CConversionReport& report, TReportItemKind kind, const CORE::CString& text )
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

static Int32
FindNode( const CAssetScene& scene, const CORE::CString& name )
{
    for ( size_t n=0; n<scene.nodes.size(); ++n )
        if ( scene.nodes[ n ].name == name )
            return (Int32) n;
    return -1;
}

static const CAssetAnimationChannel*
FindChannel( const CAssetAnimation& animation, UInt32 node, TAnimationPath path )
{
    for ( size_t c=0; c<animation.channels.size(); ++c )
        if ( animation.channels[ c ].targetNode == node && animation.channels[ c ].path == path )
            return &animation.channels[ c ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

struct SKeySpec
{
    Int32 frame;
    double value;
};

/** The binary form of a float or double channel with linear keys and ticks of 24000 per second */
static void
WriteChannel( CTestByteWriter& b, const SKeySpec* keys, UInt32 count, double defaultValue, bool hasDefault, bool isDouble )
{
    b.U8( 4 );
    b.U8( 4 );
    b.I32( 4 );
    b.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
        b.I32( keys[ i ].frame );
    b.I32( isDouble ? 32 : 28 );
    b.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( isDouble ) b.F64( keys[ i ].value ); else b.F32( (float) keys[ i ].value );
        b.F32( 0.0f );
        b.F32( 0.0f );
        b.F32( 0.0f );
        b.F32( 0.0f );
        b.U8( 0 );
        b.Zero( 3 );
        b.U8( 0 );
        b.U8( 0 );
        b.Zero( 2 );
    }
    if ( isDouble ) b.F64( defaultValue ); else b.F32( (float) defaultValue );
    b.Bool32( hasDefault );
    b.I32( 24000 );
    b.I32( 1 );
}

/** A RichCurve (the form before the channels of the sequencer): keys in seconds, linear */
static void
WriteRichCurve( CTestPropertyWriter& p, CTestByteWriter& b, const SKeySpec* keys, UInt32 count, double defaultValue, bool hasDefault )
{
    if ( count > 0 )
    {
        CTestPropertyWriter::SOpen o = p.Begin( "Keys", T( "ArrayProperty", StructType( "RichCurveKey" ) ) );
        b.I32( (Int32) count );
        CTestPropertyWriter::SOpen inner;
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "Keys", "RichCurveKey" );
        for ( UInt32 i=0; i<count; ++i )
        {
            b.U8( 0 );
            b.U8( 0 );
            b.U8( 0 );
            b.F32( (float) ( keys[ i ].frame / 24000.0 ) );
            b.F32( (float) keys[ i ].value );
            b.F32( 0.0f );
            b.F32( 0.0f );
            b.F32( 0.0f );
            b.F32( 0.0f );
        }
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( o );
    }
    if ( hasDefault )
    {
        CTestPropertyWriter::SOpen o = p.Begin( "DefaultValue", T( "FloatProperty" ) );
        b.F32( (float) defaultValue );
        p.End( o );
    }
    p.None();
}

/*-------------------------------------------------------------------------*/

static void
WriteBound( CTestPropertyWriter& p, CTestByteWriter& b, const char* boundName, const char* type, Int32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( boundName, StructType( "FrameNumberRangeBound" ) );
    CTestPropertyWriter::SOpen a = p.Begin( "Type", T( "ByteProperty", T( "ERangeBoundTypes" ) ) );
    p.Names().WriteName( b, type );
    p.End( a );
    a = p.Begin( "Value", StructType( "FrameNumber" ), false, 0, p.IsNewLayout() );
    b.I32( value );
    p.End( a );
    p.None();
    p.End( o );
}

static void
WriteRange( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 start, Int32 end )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "MovieSceneFrameRange" ) );
    CTestPropertyWriter::SOpen v = p.Begin( "Value", StructType( "FrameNumberRange" ) );
    WriteBound( p, b, "LowerBound", "Inclusive", start );
    WriteBound( p, b, "UpperBound", "Exclusive", end );
    p.None();
    p.End( v );
    p.None();
    p.End( o );
}

static void
WriteRate( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 numerator )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "FrameRate" ) );
    CTestPropertyWriter::SOpen a = p.Begin( "Numerator", T( "IntProperty" ) ); b.I32( numerator ); p.End( a );
    a = p.Begin( "Denominator", T( "IntProperty" ) ); b.I32( 1 ); p.End( a );
    p.None();
    p.End( o );
}

static void
WriteGuid( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const CUnrealGuid& guid )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Guid" ), false, 0, p.IsNewLayout() );
    b.Guid( guid );
    p.End( o );
}

static void
WriteString( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "StrProperty" ) );
    b.Str( value );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** What the test package contains */
struct SSequenceOptions
{
    bool oldForm;               /**< UE4 517: times of the sections in seconds, RichCurve channels, no tick resolution */
    bool spawnables;            /**< two spawnables: a StaticMeshActor with a component and a CineCameraActor with a camera component */
    Int32 sectionStart;         /**< the range of the transform section, in ticks */
    Int32 sectionEnd;
    bool inactiveSection;       /**< a second transform section that is not active */
    const char* packageName;    /**< the package path of the sequence */
    const char* boundPath;      /**< the object path that the possessable is bound to through BindingReferences (only with oldForm), none when empty */

    SSequenceOptions( void ) : oldForm( false ), spawnables( false ), sectionStart( 0 ), sectionEnd( 24000 ), inactiveSection( false ), packageName( "/Game/Cinematics/Seq" ), boundPath( "" ) {}
};

/**
 *  The package of a LevelSequence: export 1 the sequence, 2 the movie scene (one possessable CameraActor, tick 24000, display 30, the
 *  playback range 0 to 24000, a camera cut to the possessable), 3 the transform track with 4 its section (Translation X keys 0 at tick 0
 *  and 100 at tick 24000, Rotation yaw constant 90), 5 the float track CurrentFocalLength with 6 its section (constant 35), 7 the camera
 *  cut track with 8 its section; with spawnables 9 and 10 (a StaticMeshActor template and its component), 11 and 12 (a CineCameraActor
 *  template and its camera component) and 13 the inactive section.
 */
static void
BuildSequencePackage( const SSequenceOptions& options, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( options.oldForm ? -7 : -9, options.oldForm ? 517 : 522, options.oldForm ? 0 : 1012 );
    writer.packageName = options.packageName;
    if ( !options.oldForm )
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::SequencerObjectVersion(), 14 ) );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/LevelSequence" );
    const Int32 sequenceClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "LevelSequence" );
    const Int32 sceneClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieScene" );
    const Int32 transformTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieScene3DTransformTrack" );
    const Int32 transformSectionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieScene3DTransformSection" );
    const Int32 floatTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneFloatTrack" );
    const Int32 floatSectionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneFloatSection" );
    const Int32 cutTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneCameraCutTrack" );
    const Int32 cutSectionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneCameraCutSection" );
    const Int32 actorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMeshActor" );
    const Int32 meshComponentClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "StaticMeshComponent" );
    const Int32 cameraActorClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "CineCameraActor" );
    const Int32 cameraComponentClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "CineCameraComponent" );

    static const SKeySpec translationX[ 2 ] = { { 0, 0.0 }, { 24000, 100.0 } };

    // export 1: the sequence
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "MovieScene", T( "ObjectProperty" ) ); body.I32( 2 ); p.End( o );
        if ( options.oldForm && 0 != options.boundPath[ 0 ] )
        {
            // the map of the objects the possessables are bound to, keyed by Guid, in the form of the packs of Unreal Engine 4.2x
            o = p.Begin( "BindingReferences", StructType( "LevelSequenceBindingReferences" ) );
            CTestPropertyWriter::SOpen map = p.Begin( "BindingIdToReferences", CTestType( "MapProperty", T( "StructProperty" ), T( "StructProperty" ) ) );
            body.I32( 0 );
            body.I32( 1 );
            body.Guid( CameraGuid );
            CTestPropertyWriter::SOpen list = p.Begin( "References", T( "ArrayProperty", StructType( "LevelSequenceBindingReference" ) ) );
            body.I32( 1 );
            CTestPropertyWriter::SOpen inner = p.BeginInnerStructTag( "References", "LevelSequenceBindingReference" );
            WriteString( p, body, "ObjectPath", options.boundPath );
            p.None();
            p.End( inner );
            p.End( list );
            p.None();
            p.End( map );
            p.None();
            p.End( o );
        }
        p.None();
        writer.AddExport( sequenceClass, 0, "Seq", body );
    }
    // export 2: the movie scene
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o, inner;
        const UInt32 spawnableCount = options.spawnables ? 2 : 0;
        if ( spawnableCount > 0 )
        {
            o = p.Begin( "Spawnables", T( "ArrayProperty", StructType( "MovieSceneSpawnable" ) ) );
            body.I32( 2 );
            if ( !p.IsNewLayout() )
                inner = p.BeginInnerStructTag( "Spawnables", "MovieSceneSpawnable" );
            WriteGuid( p, body, "Guid", PropGuid );
            WriteString( p, body, "Name", "Prop" );
            CTestPropertyWriter::SOpen a = p.Begin( "ObjectTemplate", T( "ObjectProperty" ) ); body.I32( 9 ); p.End( a );
            p.None();
            WriteGuid( p, body, "Guid", LensGuid );
            WriteString( p, body, "Name", "Lens" );
            a = p.Begin( "ObjectTemplate", T( "ObjectProperty" ) ); body.I32( 11 ); p.End( a );
            p.None();
            if ( !p.IsNewLayout() )
                p.End( inner );
            p.End( o );
        }
        o = p.Begin( "Possessables", T( "ArrayProperty", StructType( "MovieScenePossessable" ) ) );
        body.I32( 1 );
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "Possessables", "MovieScenePossessable" );
        WriteGuid( p, body, "Guid", CameraGuid );
        WriteString( p, body, "Name", "CameraActor" );
        p.None();
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( o );

        o = p.Begin( "ObjectBindings", T( "ArrayProperty", StructType( "MovieSceneBinding" ) ) );
        body.I32( 1 );
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "ObjectBindings", "MovieSceneBinding" );
        WriteGuid( p, body, "ObjectGuid", CameraGuid );
        WriteString( p, body, "BindingName", "CameraActor" );
        CTestPropertyWriter::SOpen a = p.Begin( "Tracks", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 2 );
        body.I32( 3 );
        body.I32( 5 );
        p.End( a );
        p.None();
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( o );

        o = p.Begin( "CameraCutTrack", T( "ObjectProperty" ) ); body.I32( 7 ); p.End( o );
        if ( !options.oldForm )
        {
            WriteRate( p, body, "TickResolution", 24000 );
            WriteRate( p, body, "DisplayRate", 30 );
            WriteRange( p, body, "PlaybackRange", 0, 24000 );
        }
        p.None();
        writer.AddExport( sceneClass, 2, "MovieScene_0", body );
    }
    // export 3: the transform track
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "Sections", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( options.inactiveSection ? 2 : 1 );
        body.I32( 4 );
        if ( options.inactiveSection )
            body.I32( options.spawnables ? 13 : 9 );
        p.End( o );
        p.None();
        writer.AddExport( transformTrackClass, 2, "MovieScene3DTransformTrack_0", body );
    }
    // export 4: the transform section
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( options.oldForm )
        {
            CTestPropertyWriter::SOpen o = p.Begin( "StartTime", T( "FloatProperty" ) ); body.F32( (float) ( options.sectionStart / 24000.0 ) ); p.End( o );
            o = p.Begin( "EndTime", T( "FloatProperty" ) ); body.F32( (float) ( options.sectionEnd / 24000.0 ) ); p.End( o );
            o = p.Begin( "Translation", StructType( "RichCurve" ), false, 0 );
            WriteRichCurve( p, body, translationX, 2, 0.0, false );
            p.End( o );
            o = p.Begin( "Rotation", StructType( "RichCurve" ), false, 2 );
            WriteRichCurve( p, body, GUCEF_NULL, 0, 90.0, true );
            p.End( o );
        }
        else
        {
            WriteRange( p, body, "SectionRange", options.sectionStart, options.sectionEnd );
            CTestPropertyWriter::SOpen o = p.Begin( "Translation", StructType( "MovieSceneDoubleChannel" ), false, 0, true );
            WriteChannel( body, translationX, 2, 0.0, false, true );
            p.End( o );
            o = p.Begin( "Rotation", StructType( "MovieSceneDoubleChannel" ), false, 2, true );
            WriteChannel( body, GUCEF_NULL, 0, 90.0, true, true );
            p.End( o );
        }
        p.None();
        writer.AddExport( transformSectionClass, 3, "MovieScene3DTransformSection_0", body );
    }
    // export 5: the float track
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "PropertyName", T( "NameProperty" ) ); writer.names.WriteName( body, "CurrentFocalLength" ); p.End( o );
        o = p.Begin( "Sections", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 1 );
        body.I32( 6 );
        p.End( o );
        p.None();
        writer.AddExport( floatTrackClass, 2, "MovieSceneFloatTrack_0", body );
    }
    // export 6: the float section
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( options.oldForm )
        {
            CTestPropertyWriter::SOpen o = p.Begin( "FloatCurve", StructType( "RichCurve" ) );
            WriteRichCurve( p, body, GUCEF_NULL, 0, 35.0, true );
            p.End( o );
        }
        else
        {
            CTestPropertyWriter::SOpen o = p.Begin( "FloatCurve", StructType( "MovieSceneFloatChannel" ), false, 0, true );
            WriteChannel( body, GUCEF_NULL, 0, 35.0, true, false );
            p.End( o );
        }
        p.None();
        writer.AddExport( floatSectionClass, 5, "MovieSceneFloatSection_0", body );
    }
    // export 7: the camera cut track
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "Sections", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 1 );
        body.I32( 8 );
        p.End( o );
        p.None();
        writer.AddExport( cutTrackClass, 2, "MovieSceneCameraCutTrack_0", body );
    }
    // export 8: the camera cut section
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        if ( options.oldForm )
            WriteGuid( p, body, "CameraGuid", CameraGuid );
        else
        {
            WriteRange( p, body, "SectionRange", 0, 24000 );
            CTestPropertyWriter::SOpen o = p.Begin( "CameraBindingID", StructType( "MovieSceneObjectBindingID" ) );
            WriteGuid( p, body, "Guid", CameraGuid );
            p.None();
            p.End( o );
        }
        p.None();
        writer.AddExport( cutSectionClass, 7, "MovieSceneCameraCutSection_0", body );
    }
    if ( options.spawnables )
    {
        // 9: the template of the prop, 10: its static mesh component without a mesh
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            p.None();
            writer.AddExport( actorClass, 2, "StaticMeshActor_0", body );
        }
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "RelativeLocation", StructType( "Vector" ), false, 0, p.IsNewLayout() );
            if ( writer.ue5 >= UE5_LARGE_WORLD_COORDINATES ) { body.F64( 10 ); body.F64( 20 ); body.F64( 30 ); } else { body.F32( 10 ); body.F32( 20 ); body.F32( 30 ); }
            p.End( o );
            p.None();
            writer.AddExport( meshComponentClass, 9, "StaticMeshComponent0", body );
        }
        // 11: the template of the lens, 12: its camera component
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            p.None();
            writer.AddExport( cameraActorClass, 2, "CineCameraActor_0", body );
        }
        {
            CTestByteWriter body;
            writer.BeginBody( body );
            CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
            CTestPropertyWriter::SOpen o = p.Begin( "CurrentFocalLength", T( "FloatProperty" ) ); body.F32( 35.0f ); p.End( o );
            o = p.Begin( "FieldOfView", T( "FloatProperty" ) ); body.F32( 90.0f ); p.End( o );
            p.None();
            writer.AddExport( cameraComponentClass, 11, "CineCameraComponent0", body );
        }
    }
    if ( options.inactiveSection )
    {
        // 13: a second transform section that is not active (the binding has an animation of its own in it that must not be used)
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "bIsActive", T( "BoolProperty" ), false ); p.End( o );
        WriteRange( p, body, "SectionRange", 0, 24000 );
        p.None();
        writer.AddExport( transformSectionClass, 3, "MovieScene3DTransformSection_1", body );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A range of frame numbers in the binary form of the older engine releases: per bound a type byte (1 inclusive, 0 exclusive) and a frame number */
static void
WriteBinaryRange( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 start, Int32 end )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "MovieSceneFrameRange" ) );
    b.U8( 1 );
    b.I32( start );
    b.U8( 0 );
    b.I32( end );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** The ObjectProperty array of the export numbers of tracks or sections */
static void
WriteObjectList( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 first, Int32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
    b.I32( count );
    for ( Int32 i=0; i<count; ++i )
        b.I32( first + i );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/**
 *  A sequence in the layout of Unreal Engine 4.2x as the packs of the store hold it (version 517): the ranges are binary, the bindings are
 *  in a map keyed by Guid whose classic tag names no struct, the audio and skeletal animation tracks keep their sections in AudioSections
 *  and AnimationSections, a bool channel has bHasDefaultValue and the section bIsExternallyInverted, a spawn section stores nothing.
 *  Exports: 1 the sequence, 2 the movie scene (one possessable with the visibility track 3 and the spawn track 5, the master tracks 7
 *  audio and 9 skeletal animation), 4 the bool section, 6 the spawn section, 8 the audio section, 10 the skeletal animation section.
 */
static void
BuildClassicLayoutPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -7, 517, 0 );
    writer.packageName = "/Game/Cinematics/Classic";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/LevelSequence" );
    const Int32 sequenceClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "LevelSequence" );
    const Int32 sceneClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieScene" );
    const Int32 visibilityTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneVisibilityTrack" );
    const Int32 boolSectionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneBoolSection" );
    const Int32 spawnTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneSpawnTrack" );
    const Int32 spawnSectionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneSpawnSection" );
    const Int32 audioTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneAudioTrack" );
    const Int32 audioSectionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneAudioSection" );
    const Int32 skeletalTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneSkeletalAnimationTrack" );
    const Int32 skeletalSectionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneSkeletalAnimationSection" );

    // export 1: the sequence with the map of the objects the possessables are bound to
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "MovieScene", T( "ObjectProperty" ) ); body.I32( 2 ); p.End( o );
        o = p.Begin( "BindingReferences", StructType( "LevelSequenceBindingReferences" ) );
        CTestPropertyWriter::SOpen map = p.Begin( "BindingIdToReferences", CTestType( "MapProperty", T( "StructProperty" ), T( "StructProperty" ) ) );
        body.I32( 0 );
        body.I32( 1 );
        body.Guid( CameraGuid );
        CTestPropertyWriter::SOpen list = p.Begin( "References", T( "ArrayProperty", StructType( "LevelSequenceBindingReference" ) ) );
        body.I32( 1 );
        CTestPropertyWriter::SOpen inner = p.BeginInnerStructTag( "References", "LevelSequenceBindingReference" );
        WriteString( p, body, "ObjectPath", "PersistentLevel.Cam_1" );
        p.None();
        p.End( inner );
        p.End( list );
        p.None();
        p.End( map );
        p.None();
        p.End( o );
        p.None();
        writer.AddExport( sequenceClass, 0, "Classic", body );
    }
    // export 2: the movie scene
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "Possessables", T( "ArrayProperty", StructType( "MovieScenePossessable" ) ) );
        body.I32( 1 );
        CTestPropertyWriter::SOpen inner = p.BeginInnerStructTag( "Possessables", "MovieScenePossessable" );
        WriteGuid( p, body, "Guid", CameraGuid );
        WriteString( p, body, "Name", "Cam_1" );
        p.None();
        p.End( inner );
        p.End( o );
        o = p.Begin( "ObjectBindings", T( "ArrayProperty", StructType( "MovieSceneBinding" ) ) );
        body.I32( 1 );
        inner = p.BeginInnerStructTag( "ObjectBindings", "MovieSceneBinding" );
        WriteGuid( p, body, "ObjectGuid", CameraGuid );
        WriteString( p, body, "BindingName", "Cam_1" );
        WriteObjectList( p, body, "Tracks", 3, 1 );
        p.None();
        p.End( inner );
        p.End( o );
        o = p.Begin( "MasterTracks", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 3 );
        body.I32( 5 );
        body.I32( 7 );
        body.I32( 9 );
        p.End( o );
        WriteBinaryRange( p, body, "PlaybackRange", 0, 24000 );
        p.None();
        writer.AddExport( sceneClass, 2, "MovieScene_0", body );
    }
    // exports 3 and 4: the visibility track of bHidden with a bool section: one key (false at frame 0), a default, inverted externally
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "PropertyName", T( "NameProperty" ) ); writer.names.WriteName( body, "bHidden" ); p.End( o );
        WriteObjectList( p, body, "Sections", 4, 1 );
        p.None();
        writer.AddExport( visibilityTrackClass, 2, "MovieSceneVisibilityTrack_0", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "BoolCurve", StructType( "MovieSceneBoolChannel" ) );
        CTestPropertyWriter::SOpen times = p.Begin( "Times", T( "ArrayProperty", StructType( "FrameNumber" ) ) );
        body.I32( 1 );
        CTestPropertyWriter::SOpen inner = p.BeginInnerStructTag( "Times", "FrameNumber" );
        body.I32( 0 );
        p.End( inner );
        p.End( times );
        CTestPropertyWriter::SOpen flag = p.Begin( "bHasDefaultValue", T( "BoolProperty" ), true ); p.End( flag );
        CTestPropertyWriter::SOpen values = p.Begin( "Values", T( "ArrayProperty", T( "BoolProperty" ) ) );
        body.I32( 1 );
        body.U8( 0 );
        p.End( values );
        p.None();
        p.End( o );
        CTestPropertyWriter::SOpen inverted = p.Begin( "bIsExternallyInverted", T( "BoolProperty" ), true ); p.End( inverted );
        p.None();
        writer.AddExport( boolSectionClass, 3, "MovieSceneBoolSection_0", body );
    }
    // exports 5 and 6: the spawn track with a section that stores no channel
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteObjectList( p, body, "Sections", 6, 1 );
        p.None();
        writer.AddExport( spawnTrackClass, 2, "MovieSceneSpawnTrack_0", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        p.None();
        writer.AddExport( spawnSectionClass, 5, "MovieSceneSpawnSection_0", body );
    }
    // exports 7 to 10: an audio track and a skeletal animation track, whose sections have ranges of the binary form
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteObjectList( p, body, "AudioSections", 8, 1 );
        p.None();
        writer.AddExport( audioTrackClass, 2, "MovieSceneAudioTrack_0", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteBinaryRange( p, body, "SectionRange", 6000, 18000 );
        p.None();
        writer.AddExport( audioSectionClass, 7, "MovieSceneAudioSection_0", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteObjectList( p, body, "AnimationSections", 10, 1 );
        p.None();
        writer.AddExport( skeletalTrackClass, 2, "MovieSceneSkeletalAnimationTrack_0", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteBinaryRange( p, body, "SectionRange", 0, 12000 );
        p.None();
        writer.AddExport( skeletalSectionClass, 9, "MovieSceneSkeletalAnimationSection_0", body );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** An array of frame numbers: binary elements in the new layout, elements behind an inner struct tag in the classic layout */
static void
WriteFrameNumbers( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const Int32* frames, Int32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", StructType( "FrameNumber" ) ), false, 0, p.IsNewLayout() );
    b.I32( count );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( name, "FrameNumber" );
    for ( Int32 i=0; i<count; ++i )
        b.I32( frames[ i ] );
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
}

/** A FrameNumber property: a tagged struct in the classic layout, a native struct in the new layout */
static void
WriteFrameNumber( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 frame )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "FrameNumber" ), false, 0, p.IsNewLayout() );
    b.I32( frame );
    p.End( o );
}

/** A MovieSceneEvent value: the pointers struct with the function that the event calls */
static void
WriteEventBody( CTestPropertyWriter& p, CTestByteWriter& b, Int32 functionImport )
{
    CTestPropertyWriter::SOpen ptrs = p.Begin( "Ptrs", StructType( "MovieSceneEventPtrs" ) );
    CTestPropertyWriter::SOpen o = p.Begin( "Function", T( "ObjectProperty" ) );
    b.I32( functionImport );
    p.End( o );
    p.None();
    p.End( ptrs );
}

/** The ranges of the sections of the layout test below, in ticks */
static const Int32 EventSectionEnd = 48000;

/**
 *  A sequence with the sections whose layouts no pack of the store holds, written from the property lists of the engine classes
 *  (UNVERIFIED against real data): UMovieSceneEventTriggerSection (EventChannel: KeyTimes and KeyValues of FMovieSceneEvent with
 *  Ptrs/Function), UMovieSceneEventRepeaterSection (Event), UMovieSceneSubSection and UMovieSceneCinematicShotSection (SubSequence,
 *  Parameters/StartFrameOffset and TimeScale) and UMovieSceneFadeSection (a float channel, FadeColor, bFadeAudio).
 *  Exports: 1 the sequence, 2 the movie scene (master tracks 3, 6, 8 and 10), 3 the event track (bFireEventsWhenBackwards) with the
 *  sections 4 (trigger, two keys) and 5 (repeater), 6 the sub track with 7, 8 the shot track with 9, 10 the fade track with 11.
 */
static void
BuildEventSubFadePackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( -9, 522, 1012 );
    writer.packageName = "/Game/Cinematics/Layouts";
    writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::SequencerObjectVersion(), 14 ) );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/MovieScene" );
    const Int32 sequenceClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "LevelSequence" );
    const Int32 sceneClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieScene" );
    const Int32 eventTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneEventTrack" );
    const Int32 triggerClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneEventTriggerSection" );
    const Int32 repeaterClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneEventRepeaterSection" );
    const Int32 subTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneSubTrack" );
    const Int32 subClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneSubSection" );
    const Int32 shotTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneCinematicShotTrack" );
    const Int32 shotClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneCinematicShotSection" );
    const Int32 fadeTrackClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneFadeTrack" );
    const Int32 fadeClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "MovieSceneFadeSection" );
    const Int32 doorPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Blueprints/BP_Door" );
    const Int32 openFunction = writer.AddImport( "/Script/CoreUObject", "Function", doorPackage, "OnOpen" );
    const Int32 closeFunction = writer.AddImport( "/Script/CoreUObject", "Function", doorPackage, "OnClose" );
    const Int32 tickFunction = writer.AddImport( "/Script/CoreUObject", "Function", doorPackage, "OnTick" );
    const Int32 childPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Cinematics/LS_Child" );
    const Int32 childSequence = writer.AddImport( "/Script/LevelSequence", "LevelSequence", childPackage, "LS_Child" );
    const Int32 shotPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Cinematics/LS_Shot" );
    const Int32 shotSequence = writer.AddImport( "/Script/LevelSequence", "LevelSequence", shotPackage, "LS_Shot" );

    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "MovieScene", T( "ObjectProperty" ) ); body.I32( 2 ); p.End( o );
        p.None();
        writer.AddExport( sequenceClass, 0, "Layouts", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "MasterTracks", T( "ArrayProperty", T( "ObjectProperty" ) ) );
        body.I32( 4 );
        body.I32( 3 );
        body.I32( 6 );
        body.I32( 8 );
        body.I32( 10 );
        p.End( o );
        WriteRate( p, body, "TickResolution", 24000 );
        WriteRate( p, body, "DisplayRate", 30 );
        WriteRange( p, body, "PlaybackRange", 0, EventSectionEnd );
        p.None();
        writer.AddExport( sceneClass, 2, "MovieScene_0", body );
    }
    // 3: the event track with the trigger section 4 and the repeater section 5
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = p.Begin( "bFireEventsWhenBackwards", T( "BoolProperty" ), true ); p.End( o );
        WriteObjectList( p, body, "Sections", 4, 2 );
        p.None();
        writer.AddExport( eventTrackClass, 2, "MovieSceneEventTrack_0", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteRange( p, body, "SectionRange", 0, EventSectionEnd );
        CTestPropertyWriter::SOpen channel = p.Begin( "EventChannel", StructType( "MovieSceneEventChannel" ) );
        static const Int32 keyTimes[ 2 ] = { 0, 12000 };
        WriteFrameNumbers( p, body, "KeyTimes", keyTimes, 2 );
        CTestPropertyWriter::SOpen values = p.Begin( "KeyValues", T( "ArrayProperty", StructType( "MovieSceneEvent" ) ) );
        body.I32( 2 );
        CTestPropertyWriter::SOpen inner;
        if ( !p.IsNewLayout() )
            inner = p.BeginInnerStructTag( "KeyValues", "MovieSceneEvent" );
        WriteEventBody( p, body, openFunction );
        p.None();
        WriteEventBody( p, body, closeFunction );
        p.None();
        if ( !p.IsNewLayout() )
            p.End( inner );
        p.End( values );
        p.None();
        p.End( channel );
        p.None();
        writer.AddExport( triggerClass, 3, "MovieSceneEventTriggerSection_0", body );
    }
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteRange( p, body, "SectionRange", 24000, EventSectionEnd );
        CTestPropertyWriter::SOpen event = p.Begin( "Event", StructType( "MovieSceneEvent" ) );
        WriteEventBody( p, body, tickFunction );
        p.None();
        p.End( event );
        p.None();
        writer.AddExport( repeaterClass, 3, "MovieSceneEventRepeaterSection_0", body );
    }
    // 6 and 7: the sub track with a sub section that plays LS_Child from 0.05 s into it at double speed; 8 and 9: the shot track with a shot of LS_Shot
    for ( UInt32 kind=0; kind<2; ++kind )
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteObjectList( p, body, "Sections", 0 == kind ? 7 : 9, 1 );
        p.None();
        writer.AddExport( 0 == kind ? subTrackClass : shotTrackClass, 2, 0 == kind ? "MovieSceneSubTrack_0" : "MovieSceneCinematicShotTrack_0", body );

        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter q( body, writer.names, writer.ue4, writer.ue5 );
        WriteRange( q, body, "SectionRange", 0 == kind ? 0 : 12000, 0 == kind ? 24000 : 36000 );
        CTestPropertyWriter::SOpen parameters = q.Begin( "Parameters", StructType( "MovieSceneSectionParameters" ) );
        WriteFrameNumber( q, body, "StartFrameOffset", 0 == kind ? 1200 : 0 );
        CTestPropertyWriter::SOpen scale = q.Begin( "TimeScale", T( "FloatProperty" ) );
        body.F32( 0 == kind ? 2.0f : 0.5f );
        q.End( scale );
        q.None();
        q.End( parameters );
        CTestPropertyWriter::SOpen sub = q.Begin( "SubSequence", T( "ObjectProperty" ) );
        body.I32( 0 == kind ? childSequence : shotSequence );
        q.End( sub );
        q.None();
        writer.AddExport( 0 == kind ? subClass : shotClass, 0 == kind ? 6 : 8, 0 == kind ? "MovieSceneSubSection_0" : "MovieSceneCinematicShotSection_0", body );
    }
    // 10 and 11: the fade track with a fade section: the fade goes from 0 to 1 over the second, the colour is the fade colour, the audio fades with it
    {
        CTestByteWriter body;
        writer.BeginBody( body );
        CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
        WriteObjectList( p, body, "Sections", 11, 1 );
        p.None();
        writer.AddExport( fadeTrackClass, 2, "MovieSceneFadeTrack_0", body );

        body = CTestByteWriter();
        writer.BeginBody( body );
        CTestPropertyWriter q( body, writer.names, writer.ue4, writer.ue5 );
        WriteRange( q, body, "SectionRange", 0, 24000 );
        static const SKeySpec fade[ 2 ] = { { 0, 0.0 }, { 24000, 1.0 } };
        CTestPropertyWriter::SOpen curve = q.Begin( "FloatCurve", StructType( "MovieSceneFloatChannel" ), false, 0, true );
        WriteChannel( body, fade, 2, 0.0, false, false );
        q.End( curve );
        CTestPropertyWriter::SOpen colour = q.Begin( "FadeColor", StructType( "LinearColor" ), false, 0, true );
        body.F32( 0.25f ); body.F32( 0.5f ); body.F32( 0.75f ); body.F32( 1.0f );
        q.End( colour );
        CTestPropertyWriter::SOpen audio = q.Begin( "bFadeAudio", T( "BoolProperty" ), true ); q.End( audio );
        q.None();
        writer.AddExport( fadeClass, 10, "MovieSceneFadeSection_0", body );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

void
BuildSyntheticBoundSequencePackage( const char* packageName, const char* objectPath, GUCEF::vector< UInt8 >& bytes )
{GUCEF_TRACE;

    SSequenceOptions options;
    options.oldForm = true;
    options.packageName = packageName;
    options.boundPath = objectPath;
    BuildSequencePackage( options, bytes );
}

/*-------------------------------------------------------------------------*/

/** Reads the sequence and converts it into the scene */
static bool
ConvertSequence( const GUCEF::vector< UInt8 >& bytes, CUnrealMovieScene& movieScene, CAssetScene& scene, CConversionReport& report )
{
    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "levelsequence" ) )
        return false;
    CUnrealMovieSceneReader reader;
    if ( !reader.Read( package, 0, movieScene ) )
        return false;
    CUnrealObjectPathResolver resolver;
    UInt32 root = 0;
    return CUnrealLevelSequenceConverter::AddToScene( package, movieScene, resolver, scene, report, root );
}

/*-------------------------------------------------------------------------*/

/** Imports the package file below the work folder with the importer unreal, as the pipeline does */
static bool
ImportSequencePackage( const CORE::CString& relativePath, CAssetScene& scene, CConversionReport& report )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) )
        return false;
    CAssetPackManifest manifest;
    manifest.id = "levelsequence";
    manifest.source = WorkVfsPath( "levelsequence" );
    manifest.importer = "unreal";
    manifest.intermediate = WorkVfsPath( "levelsequence_intermediate" );
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    importer->IndexPack( context );
    report.SelectAsset( relativePath );
    return importer->Import( context.ToVfsPath( relativePath ), context, scene, report );
}

/*-------------------------------------------------------------------------*/

void
PerformUnrealLevelSequenceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.LevelSequence" );

    GUCEF_TESTFW_TESTCASE( "LevelSequence: reader of a UE5 sequence" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildSequencePackage( SSequenceOptions(), bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "levelsequence" ) );
        CUnrealMovieSceneReader reader;
        CUnrealMovieScene movieScene;
        ASSERT_TRUE( reader.Read( package, 0, movieScene ) );
        ASSERT_TRUE( "Seq" == movieScene.name );
        ASSERT_TRUE( 24000 == movieScene.tickNumerator && 1 == movieScene.tickDenominator );
        ASSERT_TRUE( 30 == movieScene.displayNumerator && 1 == movieScene.displayDenominator );
        ASSERT_TRUE( 0 == movieScene.playbackStart && 24000 == movieScene.playbackEnd );
        ASSERT_TRUE( 1 == movieScene.bindings.size() );
        const CUnrealMovieScene::SBinding& binding = movieScene.bindings[ 0 ];
        ASSERT_TRUE( "CameraActor" == binding.name );
        ASSERT_TRUE( CUnrealMovieScene::BINDING_POSSESSABLE == binding.kind );
        ASSERT_TRUE( CameraGuid.ToString() == binding.guid );
        ASSERT_TRUE( 2 == binding.tracks.size() );
        ASSERT_TRUE( binding.tracks[ 0 ].className.HasSubstr( "3DTransformTrack" ) >= 0 );
        ASSERT_TRUE( 1 == binding.tracks[ 0 ].sections.size() );
        const CUnrealMovieScene::SSection& section = binding.tracks[ 0 ].sections[ 0 ];
        ASSERT_FALSE( section.rangeStartOpen );
        ASSERT_FALSE( section.rangeEndOpen );
        ASSERT_TRUE( 0 == section.rangeStart && 24000 == section.rangeEnd );
        GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator x = section.channels.find( "Translation.0" );
        ASSERT_TRUE( x != section.channels.end() );
        ASSERT_TRUE( 2 == (*x).second.times.size() );
        ASSERT_TRUE( Near( (*x).second.Evaluate( 12000 ), 50.0 ) );
        ASSERT_TRUE( section.channels.find( "Rotation.2" ) != section.channels.end() );
        ASSERT_TRUE( section.channels.find( "Translation.1" ) == section.channels.end() );
        ASSERT_TRUE( "CurrentFocalLength" == binding.tracks[ 1 ].propertyName );
        ASSERT_TRUE( 1 == movieScene.cameraCuts.size() );
        ASSERT_TRUE( 0 == movieScene.cameraCuts[ 0 ].tick );
        ASSERT_TRUE( CameraGuid.ToString() == movieScene.cameraCuts[ 0 ].bindingGuid );
        ASSERT_TRUE( 0 == movieScene.masterTrackCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequence: the layouts of the packs of Unreal Engine 4.2x: binary frame ranges, the binding map keyed by Guid, AudioSections, AnimationSections, bool channel flags and the spawn default" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildClassicLayoutPackage( bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "levelsequence" ) );
        CUnrealMovieSceneReader reader;
        CUnrealMovieScene movieScene;
        ASSERT_TRUE( reader.Read( package, 0, movieScene ) );
        // the playback range is a binary range
        ASSERT_TRUE( 0 == movieScene.playbackStart && 24000 == movieScene.playbackEnd );
        // the possessable is bound through the map with the Guid key
        ASSERT_TRUE( 1 == movieScene.bindings.size() );
        const CUnrealMovieScene::SBinding& binding = movieScene.bindings[ 0 ];
        ASSERT_TRUE( binding.possessedPath.HasSubstr( "PersistentLevel.Cam_1" ) >= 0 && 1 == binding.references.size() );
        // the visibility channel: the key, the default that bHasDefaultValue announces, the external inversion
        ASSERT_TRUE( 1 == binding.tracks.size() && 1 == binding.tracks[ 0 ].sections.size() );
        const CUnrealMovieScene::SSection& visibility = binding.tracks[ 0 ].sections[ 0 ];
        ASSERT_TRUE( 1 == visibility.boolTimes.size() && 0 == visibility.boolTimes[ 0 ] && 0 == visibility.boolValues[ 0 ] );
        ASSERT_TRUE( visibility.hasBoolDefault && !visibility.boolDefault && visibility.boolExternallyInverted );
        // the master tracks: the spawn section without a channel is spawned, the sections of the audio and the skeletal animation track are read
        ASSERT_TRUE( 3 == movieScene.masterTracks.size() );
        ASSERT_TRUE( movieScene.masterTracks[ 0 ].className.HasSubstr( "SpawnTrack" ) >= 0 && 1 == movieScene.masterTracks[ 0 ].sections.size() );
        ASSERT_TRUE( movieScene.masterTracks[ 0 ].sections[ 0 ].hasBoolDefault && movieScene.masterTracks[ 0 ].sections[ 0 ].boolDefault );
        ASSERT_TRUE( movieScene.masterTracks[ 1 ].className.HasSubstr( "AudioTrack" ) >= 0 && 1 == movieScene.masterTracks[ 1 ].sections.size() );
        ASSERT_TRUE( 6000 == movieScene.masterTracks[ 1 ].sections[ 0 ].rangeStart && 18000 == movieScene.masterTracks[ 1 ].sections[ 0 ].rangeEnd );
        ASSERT_FALSE( movieScene.masterTracks[ 1 ].sections[ 0 ].rangeEndOpen );
        ASSERT_TRUE( movieScene.masterTracks[ 2 ].className.HasSubstr( "SkeletalAnimationTrack" ) >= 0 && 1 == movieScene.masterTracks[ 2 ].sections.size() );
        ASSERT_TRUE( 12000 == movieScene.masterTracks[ 2 ].sections[ 0 ].rangeEnd );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // UNVERIFIED LAYOUTS: no pack of the store holds event, sub or fade sections; the package is written from the property lists of the engine classes
    GUCEF_TESTFW_TESTCASE( "LevelSequence: event trigger, event repeater, sub, shot and fade sections are read (layouts written from the engine classes, unverified against real data)" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildEventSubFadePackage( bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "levelsequence" ) );
        CUnrealMovieSceneReader reader;
        CUnrealMovieScene movieScene;
        ASSERT_TRUE( reader.Read( package, 0, movieScene ) );
        ASSERT_TRUE( 0 == movieScene.bindings.size() && 4 == movieScene.masterTracks.size() );

        // the event track: two sections, the trigger keys with the function names, the repeater with its function; the firing flags
        const CUnrealMovieScene::STrack& events = movieScene.masterTracks[ 0 ];
        ASSERT_TRUE( events.className.HasSubstr( "EventTrack" ) >= 0 && 2 == events.sections.size() );
        ASSERT_TRUE( events.fireEventsForwards && events.fireEventsBackwards );
        const CUnrealMovieScene::SSection& trigger = events.sections[ 0 ];
        ASSERT_FALSE( trigger.eventRepeater );
        ASSERT_TRUE( 2 == trigger.eventKeys.size() );
        ASSERT_TRUE( 0 == trigger.eventKeys[ 0 ].tick && "OnOpen" == trigger.eventKeys[ 0 ].name );
        ASSERT_TRUE( 12000 == trigger.eventKeys[ 1 ].tick && "OnClose" == trigger.eventKeys[ 1 ].name );
        ASSERT_TRUE( 0 == trigger.rangeStart && EventSectionEnd == trigger.rangeEnd );
        const CUnrealMovieScene::SSection& repeater = events.sections[ 1 ];
        ASSERT_TRUE( repeater.eventRepeater && "OnTick" == repeater.eventName && repeater.eventKeys.empty() );
        ASSERT_TRUE( 24000 == repeater.rangeStart );

        // the sub section: the sequence it plays, the offset into it and the time scale; the shot section the same
        const CUnrealMovieScene::STrack& sub = movieScene.masterTracks[ 1 ];
        ASSERT_TRUE( 1 == sub.sections.size() );
        ASSERT_TRUE( sub.sections[ 0 ].assetPath.HasSubstr( "LS_Child" ) >= 0 );
        ASSERT_TRUE( 1200 == sub.sections[ 0 ].startOffset && Near( sub.sections[ 0 ].playRate, 2.0 ) );
        ASSERT_TRUE( 0 == sub.sections[ 0 ].rangeStart && 24000 == sub.sections[ 0 ].rangeEnd );
        const CUnrealMovieScene::STrack& shots = movieScene.masterTracks[ 2 ];
        ASSERT_TRUE( shots.className.HasSubstr( "CinematicShotTrack" ) >= 0 && 1 == shots.sections.size() );
        ASSERT_TRUE( shots.sections[ 0 ].assetPath.HasSubstr( "LS_Shot" ) >= 0 );
        ASSERT_TRUE( 0 == shots.sections[ 0 ].startOffset && Near( shots.sections[ 0 ].playRate, 0.5 ) );
        ASSERT_TRUE( 12000 == shots.sections[ 0 ].rangeStart && 36000 == shots.sections[ 0 ].rangeEnd );

        // the fade section: the channel, the colour and the audio flag
        const CUnrealMovieScene::STrack& fades = movieScene.masterTracks[ 3 ];
        ASSERT_TRUE( fades.className.HasSubstr( "FadeTrack" ) >= 0 && 1 == fades.sections.size() );
        const CUnrealMovieScene::SSection& fade = fades.sections[ 0 ];
        ASSERT_TRUE( fade.hasFadeColour && fade.fadeAudio );
        ASSERT_TRUE( Near( fade.fadeColour[ 0 ], 0.25 ) && Near( fade.fadeColour[ 1 ], 0.5 ) && Near( fade.fadeColour[ 2 ], 0.75 ) && Near( fade.fadeColour[ 3 ], 1.0 ) );
        GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator value = fade.channels.find( "Value" );
        ASSERT_TRUE( value != fade.channels.end() && 2 == (*value).second.times.size() );
        ASSERT_TRUE( Near( (*value).second.Evaluate( 12000 ), 0.5 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequence: converter of the camera flight" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildSequencePackage( SSequenceOptions(), bytes );
        CUnrealMovieScene movieScene;
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertSequence( bytes, movieScene, scene, report ) );
        ASSERT_TRUE( 2 == scene.nodes.size() );
        ASSERT_TRUE( "Seq" == scene.nodes[ 0 ].name );
        const Int32 camera = FindNode( scene, "CameraActor" );
        ASSERT_TRUE( camera >= 0 );
        ASSERT_TRUE( 1 == scene.animations.size() );
        const CAssetAnimation& animation = scene.animations[ 0 ];
        ASSERT_TRUE( "Seq" == animation.name );
        const CAssetAnimationChannel* translation = FindChannel( animation, (UInt32) camera, ANIMATIONPATH_TRANSLATION );
        ASSERT_TRUE( GUCEF_NULL != translation );
        ASSERT_TRUE( 31 == translation->times.size() );
        ASSERT_TRUE( 93 == translation->values.size() );
        ASSERT_TRUE( Near( translation->times[ 0 ], 0.0 ) && Near( translation->times[ 30 ], 1.0 ) );
        ASSERT_TRUE( Near( translation->times[ 15 ], 0.5 ) && Near( translation->values[ 15 * 3 ], 50.0 ) );
        ASSERT_TRUE( Near( translation->values[ 0 ], 0.0 ) && Near( translation->values[ 30 * 3 ], 100.0 ) );
        ASSERT_TRUE( Near( translation->values[ 15 * 3 + 1 ], 0.0 ) && Near( translation->values[ 15 * 3 + 2 ], 0.0 ) );
        ASSERT_TRUE( ANIMATIONINTERPOLATION_LINEAR == translation->interpolation );
        ASSERT_TRUE( Near( animation.frameRate, 30.0 ) );

        // yaw 90 degrees is a quaternion about Z
        const CAssetAnimationChannel* rotation = FindChannel( animation, (UInt32) camera, ANIMATIONPATH_ROTATION );
        ASSERT_TRUE( GUCEF_NULL != rotation );
        ASSERT_TRUE( 31 == rotation->times.size() && 124 == rotation->values.size() );
        ASSERT_TRUE( Near( rotation->values[ 0 ], 0.0 ) && Near( rotation->values[ 1 ], 0.0 ) && Near( rotation->values[ 2 ], 0.70711 ) && Near( rotation->values[ 3 ], 0.70711 ) );
        ASSERT_TRUE( GUCEF_NULL == FindChannel( animation, (UInt32) camera, ANIMATIONPATH_SCALE ) );

        // the float curve and the camera cuts in the extras
        const CORE::CDataNode* curves = scene.nodes[ (size_t) camera ].extras.FindChild( "propertyCurves" );
        ASSERT_TRUE( GUCEF_NULL != curves );
        const CORE::CDataNode* focal = curves->FindChild( "CurrentFocalLength" );
        ASSERT_TRUE( GUCEF_NULL != focal && GUCEF_NULL != focal->GetFirstChild() );
        ASSERT_TRUE( Near( focal->GetFirstChild()->GetAttributeValue( "value" ).AsFloat64(), 35.0 ) );
        const CORE::CDataNode* cuts = scene.nodes[ 0 ].extras.FindChild( "cameraCuts" );
        ASSERT_TRUE( GUCEF_NULL != cuts && GUCEF_NULL != cuts->GetFirstChild() );
        ASSERT_TRUE( CameraGuid.ToString() == cuts->GetFirstChild()->GetAttributeValue( "binding" ).AsString() );
        ASSERT_TRUE( "CameraActor" == cuts->GetFirstChild()->GetAttributeValue( "node" ).AsString() );
        ASSERT_TRUE( Near( cuts->GetFirstChild()->GetAttributeValue( "time" ).AsFloat64(), 0.0 ) );

        // the possessable is reported, nothing failed
        ASSERT_TRUE( CountItems( report, REPORTITEM_INFO, "possessable is bound to" ) >= 1 );
        ASSERT_TRUE( CountItems( report, REPORTITEM_APPROXIMATION, "Camera cuts and float property curves" ) >= 1 );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( "possessable" == scene.nodes[ (size_t) camera ].extras.GetAttributeValue( "binding" ).AsString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequence: the RichCurve form of UE4 gives the same channel" )
    try
    {
        SSequenceOptions options;
        options.oldForm = true;
        GUCEF::vector< UInt8 > bytes;
        BuildSequencePackage( options, bytes );
        CUnrealMovieScene movieScene;
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertSequence( bytes, movieScene, scene, report ) );
        ASSERT_TRUE( 24000 == movieScene.tickNumerator );
        ASSERT_TRUE( 1 == movieScene.bindings.size() && 2 == movieScene.bindings[ 0 ].tracks.size() );
        const CUnrealMovieScene::SSection& section = movieScene.bindings[ 0 ].tracks[ 0 ].sections[ 0 ];
        ASSERT_TRUE( 0 == section.rangeStart && 24000 == section.rangeEnd );
        GUCEF::map< CORE::CString, CUnrealMovieSceneChannel >::const_iterator x = section.channels.find( "Translation.0" );
        ASSERT_TRUE( x != section.channels.end() );
        ASSERT_TRUE( 2 == (*x).second.times.size() && 0 == (*x).second.times[ 0 ] && 24000 == (*x).second.times[ 1 ] );
        ASSERT_TRUE( Near( (*x).second.Evaluate( 12000 ), 50.0 ) );
        ASSERT_TRUE( 1 == movieScene.cameraCuts.size() && CameraGuid.ToString() == movieScene.cameraCuts[ 0 ].bindingGuid );

        const Int32 camera = FindNode( scene, "CameraActor" );
        ASSERT_TRUE( camera >= 0 && 1 == scene.animations.size() );
        const CAssetAnimationChannel* translation = FindChannel( scene.animations[ 0 ], (UInt32) camera, ANIMATIONPATH_TRANSLATION );
        ASSERT_TRUE( GUCEF_NULL != translation );
        ASSERT_TRUE( 31 == translation->times.size() );
        ASSERT_TRUE( Near( translation->values[ 15 * 3 ], 50.0 ) );
        const CORE::CDataNode* focal = scene.nodes[ (size_t) camera ].extras.FindChild( "propertyCurves" )->FindChild( "CurrentFocalLength" );
        ASSERT_TRUE( GUCEF_NULL != focal && GUCEF_NULL != focal->GetFirstChild() );
        ASSERT_TRUE( Near( focal->GetFirstChild()->GetAttributeValue( "value" ).AsFloat64(), 35.0 ) );
        const CAssetAnimationChannel* rotation = FindChannel( scene.animations[ 0 ], (UInt32) camera, ANIMATIONPATH_ROTATION );
        ASSERT_TRUE( GUCEF_NULL != rotation && Near( rotation->values[ 2 ], 0.70711 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequence: the range of a section limits the sampling" )
    try
    {
        SSequenceOptions options;
        options.sectionStart = 6000;
        options.sectionEnd = 18000;
        GUCEF::vector< UInt8 > bytes;
        BuildSequencePackage( options, bytes );
        CUnrealMovieScene movieScene;
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertSequence( bytes, movieScene, scene, report ) );
        const Int32 camera = FindNode( scene, "CameraActor" );
        ASSERT_TRUE( camera >= 0 && 1 == scene.animations.size() );
        const CAssetAnimationChannel* translation = FindChannel( scene.animations[ 0 ], (UInt32) camera, ANIMATIONPATH_TRANSLATION );
        ASSERT_TRUE( GUCEF_NULL != translation );
        ASSERT_TRUE( 16 == translation->times.size() );
        ASSERT_TRUE( Near( translation->times[ 0 ], 0.25 ) && Near( translation->times[ 15 ], 0.75 ) );
        ASSERT_TRUE( Near( translation->values[ 0 ], 25.0 ) && Near( translation->values[ 15 * 3 ], 75.0 ) );
        // the node stands at the first key
        ASSERT_TRUE( Near( scene.nodes[ (size_t) camera ].transform.position.x, 25.0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequence: spawnables place their template components" )
    try
    {
        SSequenceOptions options;
        options.spawnables = true;
        GUCEF::vector< UInt8 > bytes;
        BuildSequencePackage( options, bytes );
        CUnrealMovieScene movieScene;
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ConvertSequence( bytes, movieScene, scene, report ) );
        ASSERT_TRUE( 3 == movieScene.bindings.size() );
        ASSERT_TRUE( CUnrealMovieScene::BINDING_SPAWNABLE == movieScene.bindings[ 0 ].kind && movieScene.bindings[ 0 ].templateExport == 8 );
        const Int32 prop = FindNode( scene, "Prop" );
        const Int32 lens = FindNode( scene, "Lens" );
        ASSERT_TRUE( prop >= 0 && lens >= 0 );
        ASSERT_TRUE( "spawnable" == scene.nodes[ (size_t) prop ].extras.GetAttributeValue( "binding" ).AsString() );
        ASSERT_TRUE( "StaticMeshActor" == scene.nodes[ (size_t) prop ].extras.GetAttributeValue( "unrealClass" ).AsString() );
        const Int32 component = FindNode( scene, "StaticMeshComponent0" );
        ASSERT_TRUE( component >= 0 && scene.nodes[ (size_t) component ].parent == prop );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) component ].transform.position.x, 10.0 ) );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) component ].transform.position.y, 20.0 ) );
        ASSERT_TRUE( Near( scene.nodes[ (size_t) component ].transform.position.z, 30.0 ) );
        ASSERT_TRUE( CountItems( report, REPORTITEM_INFO, "names no mesh" ) >= 1 );
        const CORE::CDataNode* cameraExtras = scene.nodes[ (size_t) lens ].extras.FindChild( "camera" );
        ASSERT_TRUE( GUCEF_NULL != cameraExtras );
        ASSERT_TRUE( Near( cameraExtras->GetAttributeValue( "CurrentFocalLength" ).AsFloat64(), 35.0 ) );
        ASSERT_TRUE( Near( cameraExtras->GetAttributeValue( "FieldOfView" ).AsFloat64(), 90.0 ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequence: an inactive section is left out" )
    try
    {
        SSequenceOptions options;
        options.inactiveSection = true;
        GUCEF::vector< UInt8 > bytes;
        BuildSequencePackage( options, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "levelsequence" ) );
        CUnrealMovieSceneReader reader;
        CUnrealMovieScene movieScene;
        ASSERT_TRUE( reader.Read( package, 0, movieScene ) );
        ASSERT_TRUE( 1 == movieScene.bindings[ 0 ].tracks[ 0 ].sections.size() );
        bool noted = false;
        for ( size_t n=0; n<reader.GetNotes().size(); ++n )
            noted = noted || reader.GetNotes()[ n ].HasSubstr( "not active" ) >= 0;
        ASSERT_TRUE( noted );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequence: the importer converts a sequence package into nodes and one animation" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildSequencePackage( SSequenceOptions(), bytes );
        ASSERT_TRUE( WriteWorkFile( "levelsequence/Content/LS_Flight.uasset", bytes ) );
        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportSequencePackage( "Content/LS_Flight.uasset", scene, report ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_SKIPPED, "Class LevelSequence" ) );
        ASSERT_TRUE( 2 == scene.nodes.size() );
        ASSERT_TRUE( FindNode( scene, "CameraActor" ) >= 0 );
        ASSERT_TRUE( 1 == scene.animations.size() && 31 == scene.animations[ 0 ].channels[ 0 ].times.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LevelSequence: exports that are no sequence fail with a message" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildSequencePackage( SSequenceOptions(), bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "levelsequence" ) );
        CUnrealMovieSceneReader reader;
        CUnrealMovieScene movieScene;
        ASSERT_FALSE( reader.Read( package, 99, movieScene ) );
        ASSERT_FALSE( reader.GetError().IsNULLOrEmpty() );
        // the movie scene export has no MovieScene property
        ASSERT_FALSE( reader.Read( package, 1, movieScene ) );
        ASSERT_FALSE( reader.GetError().IsNULLOrEmpty() );
        // a scene without bindings is reported as skipped
        CAssetScene scene;
        CConversionReport report;
        CUnrealObjectPathResolver resolver;
        UInt32 root = 0;
        CUnrealMovieScene empty;
        empty.name = "Empty";
        ASSERT_FALSE( CUnrealLevelSequenceConverter::AddToScene( package, empty, resolver, scene, report, root ) );
        ASSERT_TRUE( CountItems( report, REPORTITEM_SKIPPED, "no object bindings" ) >= 1 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

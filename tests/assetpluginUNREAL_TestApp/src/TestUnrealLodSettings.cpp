/*
 *  assetpluginUNREAL_TestApp: Tests of the SkeletalMeshLODSettings reader and of what its settings do to a scene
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

#include "AssetConverterLib.h"
#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealReferenceSkeleton.h"
#include "assetpluginUNREAL_CUnrealSkeletalMeshLodSettingsReader.h"
#include "assetpluginUNREAL_CUnrealLodSettingsConverter.h"

#include "TestUnrealSupport.h"
#include "TestUnrealWriter.h"

#include "TestUnrealLodSettings.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

static CTestType T( const char* name ) { return CTestType( name ); }
static CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

static bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-4;
}

/** The names of the bones a filter removes, comma separated, in the order of the skeleton */
static CORE::CString
Joined( const CORE::CString::StringVector& names )
{GUCEF_TRACE;

    CORE::CString out;
    for ( size_t i=0; i<names.size(); ++i )
    {
        if ( i > 0 )
            out += ",";
        out += names[ i ];
    }
    return out;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      WRITERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A per platform value in the editor form: not cooked, the default and the table of the platforms that differ (one entry at most) */
static void
WritePerPlatform( CTestPackageWriter& writer, CTestPropertyWriter& p, const char* name, bool integer, double value, const char* platform, double platformValue )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( integer ? "PerPlatformInt" : "PerPlatformFloat" ), false, 0, p.IsNewLayout() );
    CTestByteWriter& b = p.Out();
    b.Bool32( false );
    if ( integer ) b.I32( (Int32) value ); else b.F32( (Float32) value );
    b.I32( GUCEF_NULL == platform ? 0 : 1 );
    if ( GUCEF_NULL != platform )
    {
        writer.names.WriteName( b, platform );
        if ( integer ) b.I32( (Int32) platformValue ); else b.F32( (Float32) platformValue );
    }
    p.End( o );
}

static void
WriteFloat( CTestPropertyWriter& p, const char* name, double value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "FloatProperty" ) );
    p.Out().F32( (Float32) value );
    p.End( o );
}

static void
WriteInt( CTestPropertyWriter& p, const char* name, Int32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "IntProperty" ) );
    p.Out().I32( value );
    p.End( o );
}

static void
WriteBool( CTestPropertyWriter& p, const char* name, bool value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "BoolProperty" ), value );
    p.End( o );
}

static void
WriteNameValue( CTestPackageWriter& writer, CTestPropertyWriter& p, const char* name, const char* value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "NameProperty" ) );
    writer.names.WriteName( p.Out(), value );
    p.End( o );
}

static void
WriteEnum( CTestPackageWriter& writer, CTestPropertyWriter& p, const char* name, const char* enumName, const char* value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ByteProperty", T( enumName ) ) );
    writer.names.WriteName( p.Out(), value );
    p.End( o );
}

/** The LOD groups of the test settings: a mesh with the filter removing hand_l and below, then one keeping the spine branch */
static void
WriteLodGroups( CTestPackageWriter& writer, CTestPropertyWriter& p, bool withReduction )
{
    CTestPropertyWriter::SOpen groups = p.Begin( "LODGroups", T( "ArrayProperty", StructType( "SkeletalMeshLODGroupSettings" ) ) );
    p.Out().I32( 2 );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "LODGroups", "SkeletalMeshLODGroupSettings" );

    // group 0: the first level, hands removed
    WritePerPlatform( writer, p, "ScreenSize", false, 0.6, "Android", 0.4 );
    WriteFloat( p, "LODHysteresis", 0.05 );
    WriteEnum( writer, p, "BoneFilterActionOption", "EBoneFilterActionOption", "EBoneFilterActionOption::Remove" );
    {
        CTestPropertyWriter::SOpen list = p.Begin( "BoneList", T( "ArrayProperty", StructType( "BoneFilter" ) ) );
        p.Out().I32( 2 );
        CTestPropertyWriter::SOpen listInner;
        if ( !p.IsNewLayout() )
            listInner = p.BeginInnerStructTag( "BoneList", "BoneFilter" );
        WriteNameValue( writer, p, "BoneName", "hand_l" ); WriteBool( p, "bExcludeSelf", false ); p.None();
        WriteNameValue( writer, p, "BoneName", "thumb" ); WriteBool( p, "bExcludeSelf", true ); p.None();
        if ( !p.IsNewLayout() )
            p.End( listInner );
        p.End( list );
    }
    {
        CTestPropertyWriter::SOpen prioritised = p.Begin( "BonesToPrioritize", T( "ArrayProperty", T( "NameProperty" ) ) );
        p.Out().I32( 1 );
        writer.names.WriteName( p.Out(), "pelvis" );
        p.End( prioritised );
    }
    WriteFloat( p, "WeightOfPrioritization", 2.0 );
    if ( withReduction )
    {
        CTestPropertyWriter::SOpen reduction = p.Begin( "ReductionSettings", StructType( "SkeletalMeshOptimizationSettings" ) );
        WriteEnum( writer, p, "TerminationCriterion", "SkeletalMeshTerminationCriterion", "SkeletalMeshTerminationCriterion::SMTC_NumOfTriangles" );
        WriteFloat( p, "NumOfTrianglesPercentage", 0.5 );
        WriteInt( p, "BaseLOD", 0 );
        WriteBool( p, "bRecalcNormals", true );
        p.None();
        p.End( reduction );
    }
    p.None();

    // group 1: only the spine branch stays
    WritePerPlatform( writer, p, "ScreenSize", false, 0.3, GUCEF_NULL, 0.0 );
    WriteFloat( p, "LODHysteresis", 0.0 );
    WriteEnum( writer, p, "BoneFilterActionOption", "EBoneFilterActionOption", "EBoneFilterActionOption::Keep" );
    {
        CTestPropertyWriter::SOpen list = p.Begin( "BoneList", T( "ArrayProperty", StructType( "BoneFilter" ) ) );
        p.Out().I32( 1 );
        CTestPropertyWriter::SOpen listInner;
        if ( !p.IsNewLayout() )
            listInner = p.BeginInnerStructTag( "BoneList", "BoneFilter" );
        WriteNameValue( writer, p, "BoneName", "spine" ); WriteBool( p, "bExcludeSelf", false ); p.None();
        if ( !p.IsNewLayout() )
            p.End( listInner );
        p.End( list );
    }
    p.None();

    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( groups );
}

/** The package of the LOD settings asset LODS_Test; 'withGroups' false leaves the group list out */
static void
BuildLodSettingsPackage( Int32 legacy, Int32 ue4, Int32 ue5, bool withGroups, bool withReduction, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( legacy, ue4, ue5 );
    writer.packageName = "/Game/Lod/LODS_Test";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/Engine" );
    const Int32 settingsClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "SkeletalMeshLODSettings" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    WritePerPlatform( writer, p, "MinLod", true, 1.0, "Android", 2.0 );
    if ( withGroups )
        WriteLodGroups( writer, p, withReduction );
    p.None();
    writer.AddExport( settingsClass, 0, "LODS_Test", body );
    writer.Build( bytes );
}

/** The skeleton of the settings test: root, pelvis, spine, hand_l, thumb (below hand_l), hand_r (below spine) */
static void
MakeSkeleton( CUnrealReferenceSkeleton& skeleton )
{GUCEF_TRACE;

    static const char* const names[ 6 ] = { "root", "pelvis", "spine", "hand_l", "thumb", "hand_r" };
    static const Int32 parents[ 6 ] = { -1, 0, 0, 2, 3, 2 };
    CUnrealReferenceSkeleton::TBoneVector bones;
    for ( UInt32 b=0; b<6; ++b )
    {
        CUnrealReferenceSkeleton::SBone bone;
        bone.name = names[ b ];
        bone.parent = parents[ b ];
        bone.rotation[ 0 ] = bone.rotation[ 1 ] = bone.rotation[ 2 ] = 0.0; bone.rotation[ 3 ] = 1.0;
        bone.translation[ 0 ] = bone.translation[ 1 ] = bone.translation[ 2 ] = 0.0;
        bone.scale[ 0 ] = bone.scale[ 1 ] = bone.scale[ 2 ] = 1.0;
        bones.push_back( bone );
    }
    skeleton.SetBones( bones );
}

/** Reads the settings of a package built by BuildLodSettingsPackage */
static bool
ReadSettings( const GUCEF::vector< UInt8 >& bytes, CUnrealSkeletalMeshLodSettingsReader& reader, CORE::CDataNode& settings )
{GUCEF_TRACE;

    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "lodsettings" ) )
        return false;
    return reader.Read( package, 0, settings );
}

/** The checks of the settings every layout gives the same */
static bool
CheckSettings( const CORE::CDataNode& settings, bool withReduction )
{GUCEF_TRACE;

    if ( "LODS_Test" != settings.GetAttributeValue( "name" ).AsString() )
        return false;
    const CORE::CDataNode* minLod = settings.FindChild( "minLod" );
    if ( GUCEF_NULL == minLod || 1 != minLod->GetAttributeValue( "default" ).AsInt32() )
        return false;
    const CORE::CDataNode* minLodPlatforms = minLod->FindChild( "platforms" );
    if ( GUCEF_NULL == minLodPlatforms || 2 != minLodPlatforms->GetAttributeValue( "Android" ).AsInt32() )
        return false;
    const CORE::CDataNode* groups = settings.FindChild( "groups" );
    if ( GUCEF_NULL == groups || 2 != groups->GetNrOfDirectChildNodes() )
        return false;

    const CORE::CDataNode* g0 = groups->GetFirstChild();
    const CORE::CDataNode* size0 = g0->FindChild( "screenSize" );
    if ( GUCEF_NULL == size0 || !Near( size0->GetAttributeValue( "default" ).AsFloat32(), 0.6 ) )
        return false;
    const CORE::CDataNode* sizePlatforms = size0->FindChild( "platforms" );
    if ( GUCEF_NULL == sizePlatforms || !Near( sizePlatforms->GetAttributeValue( "Android" ).AsFloat32(), 0.4 ) )
        return false;
    if ( !Near( g0->GetAttributeValue( "hysteresis" ).AsFloat32(), 0.05 ) || "remove" != g0->GetAttributeValue( "boneFilterAction" ).AsString() )
        return false;
    const CORE::CDataNode* bones = g0->FindChild( "bones" );
    if ( GUCEF_NULL == bones || 2 != bones->GetNrOfDirectChildNodes() )
        return false;
    const CORE::CDataNode* first = bones->GetFirstChild();
    const CORE::CDataNode* second = first->GetNext();
    if ( "hand_l" != first->GetAttributeValue( "bone" ).AsString() || first->GetAttributeValue( "excludeSelf" ).AsBool() )
        return false;
    if ( "thumb" != second->GetAttributeValue( "bone" ).AsString() || !second->GetAttributeValue( "excludeSelf" ).AsBool() )
        return false;
    const CORE::CDataNode* prioritised = g0->FindChild( "bonesToPrioritize" );
    if ( GUCEF_NULL == prioritised || 1 != prioritised->GetNrOfDirectChildNodes() || "pelvis" != prioritised->GetFirstChild()->GetValue().AsString() )
        return false;
    if ( !Near( g0->GetAttributeValue( "weightOfPrioritization" ).AsFloat32(), 2.0 ) )
        return false;
    const CORE::CDataNode* reduction = g0->FindChild( "reduction" );
    if ( withReduction )
    {
        if ( GUCEF_NULL == reduction || !Near( reduction->GetAttributeValue( "trianglesPercentage" ).AsFloat32(), 0.5 ) || 0 != reduction->GetAttributeValue( "baseLod" ).AsInt32() || !reduction->GetAttributeValue( "recalcNormals" ).AsBool() )
            return false;
        if ( reduction->GetAttributeValue( "terminationCriterion" ).AsString().HasSubstr( "SMTC_NumOfTriangles" ) < 0 )
            return false;
    }
    else
    if ( GUCEF_NULL != reduction )
        return false;

    const CORE::CDataNode* g1 = g0->GetNext();
    const CORE::CDataNode* size1 = g1->FindChild( "screenSize" );
    if ( GUCEF_NULL == size1 || !Near( size1->GetAttributeValue( "default" ).AsFloat32(), 0.3 ) || GUCEF_NULL != size1->FindChild( "platforms" ) )
        return false;
    return "keep" == g1->GetAttributeValue( "boneFilterAction" ).AsString();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealLodSettingsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.LodSettings" );

    GUCEF_TESTFW_TESTCASE( "LodSettings: the settings of UE 4.27 give the minimum LOD, the screen sizes per platform, the bone filters and the reduction" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildLodSettingsPackage( -7, 522, 0, true, true, bytes );
        CUnrealSkeletalMeshLodSettingsReader reader;
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( ReadSettings( bytes, reader, settings ) );
        ASSERT_TRUE( CheckSettings( settings, true ) );
        ASSERT_TRUE( reader.GetNotes().empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LodSettings: the settings of UE 5.3 with the complete type names give the same facts" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildLodSettingsPackage( -8, 522, 1012, true, true, bytes );
        CUnrealSkeletalMeshLodSettingsReader reader;
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( ReadSettings( bytes, reader, settings ) );
        ASSERT_TRUE( CheckSettings( settings, true ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LodSettings: groups without reduction settings have no reduction node and settings without groups give a note" )
    try
    {
        {
            GUCEF::vector< UInt8 > bytes;
            BuildLodSettingsPackage( -7, 522, 0, true, false, bytes );
            CUnrealSkeletalMeshLodSettingsReader reader;
            CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( ReadSettings( bytes, reader, settings ) );
            ASSERT_TRUE( CheckSettings( settings, false ) );
        }
        {
            GUCEF::vector< UInt8 > bytes;
            BuildLodSettingsPackage( -7, 522, 0, false, false, bytes );
            CUnrealSkeletalMeshLodSettingsReader reader;
            CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( ReadSettings( bytes, reader, settings ) );
            const CORE::CDataNode* groups = settings.FindChild( "groups" );
            ASSERT_TRUE( GUCEF_NULL != groups && 0 == groups->GetNrOfDirectChildNodes() );
            ASSERT_TRUE( 1 == reader.GetNotes().size() && reader.GetNotes()[ 0 ].HasSubstr( "no LOD groups" ) >= 0 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LodSettings: the reader fails for an export that does not exist and leaves the settings empty" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildLodSettingsPackage( -7, 522, 0, true, true, bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "lodsettings" ) );
        CUnrealSkeletalMeshLodSettingsReader reader;
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        ASSERT_FALSE( reader.Read( package, 77, settings ) );
        ASSERT_TRUE( reader.GetError().HasSubstr( "77 does not exist" ) >= 0 );
        ASSERT_TRUE( 0 == settings.GetNrOfDirectChildNodes() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LodSettings: a remove filter takes the named bone and the bones below it, excluding the bone itself when asked" )
    try
    {
        CUnrealReferenceSkeleton skeleton;
        MakeSkeleton( skeleton );
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        GUCEF::vector< UInt8 > bytes;
        BuildLodSettingsPackage( -7, 522, 0, true, false, bytes );
        CUnrealSkeletalMeshLodSettingsReader reader;
        ASSERT_TRUE( ReadSettings( bytes, reader, settings ) );
        const CORE::CDataNode* group = settings.FindChild( "groups" )->GetFirstChild();
        CORE::CString::StringVector removed;
        CORE::CString::StringVector notes;
        CUnrealLodSettingsConverter::FindRemovedBones( *group, skeleton, removed, notes );
        // hand_l and thumb: the thumb entry excludes itself but is below hand_l
        ASSERT_TRUE( "hand_l,thumb" == Joined( removed ) );
        ASSERT_TRUE( notes.empty() );

        // hand_l excluded: only the thumb goes
        CORE::CDataNode excluded( "group", GUCEF_DATATYPE_OBJECT );
        excluded.SetAttribute( "boneFilterAction", "remove" );
        CORE::CDataNode* list = excluded.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* entry = list->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "bone", "hand_l" );
        entry->SetAttribute( "excludeSelf", true );
        CUnrealLodSettingsConverter::FindRemovedBones( excluded, skeleton, removed, notes );
        ASSERT_TRUE( "thumb" == Joined( removed ) );

        // a bone the skeleton does not have is noted and removes nothing
        CORE::CDataNode* unknown = list->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
        unknown->SetAttribute( "bone", "wing" );
        unknown->SetAttribute( "excludeSelf", false );
        CUnrealLodSettingsConverter::FindRemovedBones( excluded, skeleton, removed, notes );
        ASSERT_TRUE( "thumb" == Joined( removed ) && 1 == notes.size() && notes[ 0 ].HasSubstr( "wing" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LodSettings: a keep filter removes every bone that is not listed, below a listed bone or above one" )
    try
    {
        CUnrealReferenceSkeleton skeleton;
        MakeSkeleton( skeleton );
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        GUCEF::vector< UInt8 > bytes;
        BuildLodSettingsPackage( -7, 522, 0, true, false, bytes );
        CUnrealSkeletalMeshLodSettingsReader reader;
        ASSERT_TRUE( ReadSettings( bytes, reader, settings ) );
        const CORE::CDataNode* group = settings.FindChild( "groups" )->GetFirstChild()->GetNext();
        CORE::CString::StringVector removed;
        CORE::CString::StringVector notes;
        CUnrealLodSettingsConverter::FindRemovedBones( *group, skeleton, removed, notes );
        // spine stays with everything below it and its ancestor root; the pelvis is a sibling branch
        ASSERT_TRUE( "pelvis" == Joined( removed ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LodSettings: applying settings writes the lodSettings fact, the removed bones per level and the missing screen sizes of the LOD group" )
    try
    {
        CUnrealReferenceSkeleton skeleton;
        MakeSkeleton( skeleton );
        CORE::CDataNode settings( "settings", GUCEF_DATATYPE_OBJECT );
        GUCEF::vector< UInt8 > bytes;
        BuildLodSettingsPackage( -7, 522, 0, true, true, bytes );
        CUnrealSkeletalMeshLodSettingsReader reader;
        ASSERT_TRUE( ReadSettings( bytes, reader, settings ) );

        CAssetScene scene;
        CAssetNode node;
        node.name = "mesh";
        node.lodGroup = 0;
        scene.nodes.push_back( node );
        CAssetLodGroup lodGroup;
        lodGroup.AddLevel( 0, -1.0f );     // no screen size: the settings give it
        lodGroup.AddLevel( 0, 0.2f );      // a size of its own stays
        scene.lodGroups.push_back( lodGroup );
        CConversionReport report;
        report.SelectAsset( "Content/SK_Test.uasset" );
        ASSERT_TRUE( 2 == CUnrealLodSettingsConverter::ApplyToScene( settings, skeleton, "SK_Test", 0, scene, report ) );

        const CORE::CDataNode* fact = scene.rig.FindChild( "lodSettings" );
        ASSERT_TRUE( GUCEF_NULL != fact && 2 == fact->FindChild( "groups" )->GetNrOfDirectChildNodes() );
        const CORE::CDataNode* removal = scene.rig.FindChild( "lodBoneRemoval" );
        ASSERT_TRUE( GUCEF_NULL != removal && 2 == removal->GetNrOfDirectChildNodes() );
        const CORE::CDataNode* level0 = removal->GetFirstChild();
        ASSERT_TRUE( 2 == level0->GetNrOfDirectChildNodes() && "hand_l" == level0->GetFirstChild()->GetValue().AsString() && "thumb" == level0->GetFirstChild()->GetNext()->GetValue().AsString() );
        const CORE::CDataNode* level1 = level0->GetNext();
        ASSERT_TRUE( 1 == level1->GetNrOfDirectChildNodes() && "pelvis" == level1->GetFirstChild()->GetValue().AsString() );
        ASSERT_TRUE( Near( scene.lodGroups[ 0 ].levels[ 0 ].screenRelativeHeight, 0.6 ) );
        ASSERT_TRUE( Near( scene.lodGroups[ 0 ].levels[ 1 ].screenRelativeHeight, 0.2 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

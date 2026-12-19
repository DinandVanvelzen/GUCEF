/*
 *  assetpluginUNREAL_TestApp: Tests of the Enhanced Input assets: keys, actions, modifiers, triggers and mapping contexts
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H
#include "assetpluginUNREAL_CUnrealInputKeyTable.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALINPUTKEYTABLE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#include "assetpluginUNREAL_UnrealVersions.h"
#define GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_UNREALVERSIONS_H ? */

#ifndef GUCEF_INPUT_CINPUTBINDINGSET_H
#include "gucefINPUT_CInputBindingSet.h"
#define GUCEF_INPUT_CINPUTBINDINGSET_H
#endif /* GUCEF_INPUT_CINPUTBINDINGSET_H ? */

#ifndef GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#include "gucefINPUT_CInputActionEvaluator.h"
#define GUCEF_INPUT_CINPUTACTIONEVALUATOR_H
#endif /* GUCEF_INPUT_CINPUTACTIONEVALUATOR_H ? */

#ifndef ASSETCONVERTERLIB_H
#include "AssetConverterLib.h"
#define ASSETCONVERTERLIB_H
#endif /* ASSETCONVERTERLIB_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#include "TestUnrealSupport.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALSUPPORT_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#include "TestUnrealWriter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_TESTAPP_TESTUNREALWRITER_H ? */

#include "TestUnrealInput.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;
using namespace GUCEF::ASSETCONVERTER;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

CTestType T( const char* name ) { return CTestType( name ); }
CTestType T( const char* name, const CTestType& a ) { return CTestType( name, a ); }

bool
Near( Float64 a, Float64 b )
{
    return fabs( a - b ) < 1e-4;
}

/** The versions the package tests run with: UE 5 with the classic tag layout, UE 5 with the complete type names, UE 4 */
struct SVersion { Int32 legacy; Int32 ue4; Int32 ue5; };
const SVersion Versions[] = { { -8, 522, 1008 }, { -9, 522, 1018 }, { -7, 517, 0 } };

/*-------------------------------------------------------------------------*/

void
WriteReal( CTestPackageWriter& package, CTestByteWriter& b, double value )
{
    if ( package.ue5 >= UE5_LARGE_WORLD_COORDINATES )
        b.F64( value );
    else
        b.F32( (Float32) value );
}

/*-------------------------------------------------------------------------*/

void
BoolProperty( CTestPropertyWriter& p, const char* name, bool value )
{
    p.End( p.Begin( name, T( "BoolProperty" ), value ) );
}

/*-------------------------------------------------------------------------*/

void
FloatProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Float32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "FloatProperty" ) );
    b.F32( value );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

void
IntProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 value )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "IntProperty" ) );
    b.I32( value );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

void
EnumProperty( CTestPropertyWriter& p, CTestPackageWriter& package, CTestByteWriter& b, const char* name, const char* enumName, const char* text )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ByteProperty", T( enumName ) ) );
    package.names.WriteName( b, text );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

void
VectorProperty( CTestPropertyWriter& p, CTestPackageWriter& package, CTestByteWriter& b, const char* name, double x, double y, double z )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, StructType( "Vector" ), false, 0, p.IsNewLayout() );
    WriteReal( package, b, x );
    WriteReal( package, b, y );
    WriteReal( package, b, z );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

void
ReferenceProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, Int32 reference )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ObjectProperty" ) );
    b.I32( reference );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** An array of references to the sub objects that have the given export numbers (the first export is 0) */
void
SubObjectList( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const Int32* exports, UInt32 count )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "ArrayProperty", T( "ObjectProperty" ) ) );
    b.I32( (Int32) count );
    for ( UInt32 i=0; i<count; ++i )
        b.I32( exports[ i ] + 1 );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** A property of the text type with the given source text, as the editor stores one */
void
TextProperty( CTestPropertyWriter& p, CTestByteWriter& b, const char* name, const char* text )
{
    CTestPropertyWriter::SOpen o = p.Begin( name, T( "TextProperty" ) );
    b.U32( 2 );
    b.U8( 0 );
    b.Str( "NS" );
    b.Str( CORE::CString( "Key" ) + name );
    b.Str( text );
    p.End( o );
}

/*-------------------------------------------------------------------------*/

/** The sub object of an export with the properties that 'content' writes */
class CSubObjectWriter
{
    public:

    CSubObjectWriter( CTestPackageWriter& package, Int32 scriptPackage, Int32 outerExport ) : m_package( package ), m_script( scriptPackage ), m_outer( outerExport ) {}

    Int32 ClassOf( const char* className )
    {
        for ( size_t i=0; i<m_classNames.size(); ++i )
            if ( m_classNames[ i ] == className )
                return m_classes[ i ];
        m_classNames.push_back( className );
        m_classes.push_back( m_package.AddImport( "/Script/CoreUObject", "Class", m_script, className ) );
        return m_classes.back();
    }

    /** Starts the body of a sub object */
    void Begin( CTestByteWriter& body ) { m_package.BeginBody( body ); }

    /** Adds the sub object as an export */
    void End( const char* className, const char* objectName, const CTestByteWriter& body ) { m_package.AddExport( ClassOf( className ), m_outer, objectName, body ); }

    private:

    CTestPackageWriter& m_package;
    Int32 m_script;
    Int32 m_outer;
    GUCEF::vector< CORE::CString > m_classNames;
    GUCEF::vector< Int32 > m_classes;
};

/*-------------------------------------------------------------------------*/

/** A sub object without properties */
void
AddEmptySub( CSubObjectWriter& subs, CTestPackageWriter& writer, const char* className, const char* objectName )
{
    CTestByteWriter body;
    subs.Begin( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    p.None();
    subs.End( className, objectName, body );
}

/*-------------------------------------------------------------------------*/

/** The package of an action with a dead zone modifier of the defaults of the engine */
void
BuildMoveActionPackage( const SVersion& version, const char* name, const char* valueType, bool withModifier, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( version.legacy, version.ue4, version.ue5 );
    writer.packageName = CORE::CString( "/Game/Input/Actions/" ) + name;
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/EnhancedInput" );
    const Int32 actionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "InputAction" );
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    if ( GUCEF_NULL != valueType )
        EnumProperty( p, writer, body, "ValueType", "EInputActionValueType", valueType );
    const Int32 modifier[ 1 ] = { 1 };
    if ( withModifier )
        SubObjectList( p, body, "Modifiers", modifier, 1 );
    p.None();
    writer.AddExport( actionClass, 0, name, body );
    if ( withModifier )
    {
        CSubObjectWriter subs( writer, scriptPackage, 1 );
        AddEmptySub( subs, writer, "InputModifierDeadZone", "InputModifierDeadZone_0" );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** An action with one of every modifier and trigger class and values that differ from the defaults */
void
BuildComplexActionPackage( const SVersion& version, GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( version.legacy, version.ue4, version.ue5 );
    writer.packageName = "/Game/Input/Actions/IA_Complex";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/EnhancedInput" );
    const Int32 actionClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "InputAction" );
    const Int32 jumpPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Game/Input/Actions/IA_Jump" );
    const Int32 jump = writer.AddImport( "/Script/EnhancedInput", "InputAction", jumpPackage, "IA_Jump" );

    // export 0 is the action, the modifiers are the exports 1 to 9, the triggers 10 to 19
    const Int32 modifiers[ 9 ] = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    const Int32 triggers[ 10 ] = { 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    EnumProperty( p, writer, body, "ValueType", "EInputActionValueType", "EInputActionValueType::Axis2D" );
    BoolProperty( p, "bConsumeInput", false );
    BoolProperty( p, "bTriggerWhenPaused", true );
    EnumProperty( p, writer, body, "AccumulationBehavior", "EInputActionAccumulationBehavior", "EInputActionAccumulationBehavior::Cumulative" );
    TextProperty( p, body, "ActionDescription", "Move the pawn" );
    SubObjectList( p, body, "Modifiers", modifiers, 9 );
    SubObjectList( p, body, "Triggers", triggers, 10 );
    p.None();
    writer.AddExport( actionClass, 0, "IA_Complex", body );

    CSubObjectWriter subs( writer, scriptPackage, 1 );
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        FloatProperty( q, b, "LowerThreshold", 0.3f );
        EnumProperty( q, writer, b, "Type", "EDeadZoneType", "EDeadZoneType::Axial" );
        q.None();
        subs.End( "InputModifierDeadZone", "InputModifierDeadZone_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        BoolProperty( q, "bY", false );
        q.None();
        subs.End( "InputModifierNegate", "InputModifierNegate_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        VectorProperty( q, writer, b, "Scalar", 2.0, 3.0, 4.0 );
        q.None();
        subs.End( "InputModifierScalar", "InputModifierScalar_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        EnumProperty( q, writer, b, "Order", "EInputAxisSwizzle", "EInputAxisSwizzle::ZYX" );
        q.None();
        subs.End( "InputModifierSwizzleAxis", "InputModifierSwizzleAxis_0", b );
    }
    AddEmptySub( subs, writer, "InputModifierSmooth", "InputModifierSmooth_0" );
    AddEmptySub( subs, writer, "InputModifierScaleByDeltaTime", "InputModifierScaleByDeltaTime_0" );
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        VectorProperty( q, writer, b, "CurveExponent", 1.5, 2.0, 1.0 );
        q.None();
        subs.End( "InputModifierResponseCurveExponential", "InputModifierResponseCurveExponential_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        FloatProperty( q, b, "FOVScale", 2.0f );
        q.None();
        subs.End( "InputModifierFOVScaling", "InputModifierFOVScaling_0", b );
    }
    AddEmptySub( subs, writer, "InputModifierToWorldSpace", "InputModifierToWorldSpace_0" );

    AddEmptySub( subs, writer, "InputTriggerDown", "InputTriggerDown_0" );
    AddEmptySub( subs, writer, "InputTriggerPressed", "InputTriggerPressed_0" );
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        FloatProperty( q, b, "ActuationThreshold", 0.25f );
        q.None();
        subs.End( "InputTriggerReleased", "InputTriggerReleased_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        FloatProperty( q, b, "HoldTimeThreshold", 2.0f );
        BoolProperty( q, "bIsOneShot", true );
        FloatProperty( q, b, "ActuationThreshold", 0.1f );
        q.None();
        subs.End( "InputTriggerHold", "InputTriggerHold_0", b );
    }
    AddEmptySub( subs, writer, "InputTriggerHoldAndRelease", "InputTriggerHoldAndRelease_0" );
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        FloatProperty( q, b, "TapReleaseTimeThreshold", 0.3f );
        q.None();
        subs.End( "InputTriggerTap", "InputTriggerTap_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        BoolProperty( q, "bTriggerOnStart", false );
        FloatProperty( q, b, "Interval", 0.25f );
        IntProperty( q, b, "TriggerLimit", 3 );
        q.None();
        subs.End( "InputTriggerPulse", "InputTriggerPulse_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        ReferenceProperty( q, b, "ChordAction", jump );
        q.None();
        subs.End( "InputTriggerChordAction", "InputTriggerChordAction_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        ReferenceProperty( q, b, "ChordAction", jump );
        q.None();
        subs.End( "InputTriggerChordBlocker", "InputTriggerChordBlocker_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        CTestPropertyWriter::SOpen o = q.Begin( "ComboActions", T( "ArrayProperty", StructType( "InputTriggerComboAction" ) ) );
        b.I32( 1 );
        CTestPropertyWriter::SOpen inner;
        if ( !q.IsNewLayout() )
            inner = q.BeginInnerStructTag( "ComboActions", "InputTriggerComboAction" );
        ReferenceProperty( q, b, "ComboAction", jump );
        FloatProperty( q, b, "TimeToPress", 0.4f );
        q.None();
        if ( !q.IsNewLayout() )
            q.End( inner );
        q.End( o );
        q.None();
        subs.End( "InputTriggerCombo", "InputTriggerCombo_0", b );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** A mapping of the context: the key, the action by import number and the sub objects by export number */
struct SMappingSpec
{
    const char* key;
    Int32 action;
    Int32 modifiers[ 2 ];
    UInt32 modifierCount;
    Int32 trigger;          /**< the export number of the trigger or -1 */
    bool isMappable;
};

/** The context of the tests: movement, look, jump on several keys and an action that is not in the pack */
void
BuildContextPackage( GUCEF::vector< UInt8 >& bytes )
{
    CTestPackageWriter writer( Versions[ 0 ].legacy, Versions[ 0 ].ue4, Versions[ 0 ].ue5 );
    writer.packageName = "/Game/Input/IMC_Default";
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/EnhancedInput" );
    const Int32 contextClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "InputMappingContext" );
    Int32 actions[ 4 ];
    const char* const actionNames[ 4 ] = { "IA_Move", "IA_Look", "IA_Jump", "IA_Missing" };
    for ( UInt32 i=0; i<4; ++i )
    {
        const Int32 package = writer.AddImport( "/Script/CoreUObject", "Package", 0, CORE::CString( "/Game/Input/Actions/" ) + actionNames[ i ] );
        actions[ i ] = writer.AddImport( "/Script/EnhancedInput", "InputAction", package, actionNames[ i ] );
    }

    // the sub objects: 1 swizzle, 2 negate, 3 scalar, 4 dead zone, 5 hold
    const SMappingSpec mappings[] =
    {
        { "W", actions[ 0 ], { 1, 0 }, 1, -1, false },
        { "S", actions[ 0 ], { 1, 2 }, 2, -1, false },
        { "A", actions[ 0 ], { 2, 0 }, 1, -1, false },
        { "D", actions[ 0 ], { 0, 0 }, 0, -1, false },
        { "Mouse2D", actions[ 1 ], { 3, 0 }, 1, -1, false },
        { "Gamepad_Left2D", actions[ 0 ], { 4, 0 }, 1, -1, false },
        { "SpaceBar", actions[ 2 ], { 0, 0 }, 0, 5, false },
        { "Vive_Right_Trigger_Axis", actions[ 2 ], { 0, 0 }, 0, -1, false },
        { "Bogus_Key", actions[ 2 ], { 0, 0 }, 0, -1, false },
        { "Gamepad_FaceButton_Bottom", actions[ 2 ], { 0, 0 }, 0, -1, true },
        { "E", actions[ 3 ], { 0, 0 }, 0, -1, false }
    };
    const UInt32 mappingCount = sizeof( mappings ) / sizeof( SMappingSpec );

    CTestByteWriter body;
    writer.BeginBody( body );
    CTestPropertyWriter p( body, writer.names, writer.ue4, writer.ue5 );
    CTestPropertyWriter::SOpen o = p.Begin( "Mappings", T( "ArrayProperty", StructType( "EnhancedActionKeyMapping" ) ) );
    body.I32( (Int32) mappingCount );
    CTestPropertyWriter::SOpen inner;
    if ( !p.IsNewLayout() )
        inner = p.BeginInnerStructTag( "Mappings", "EnhancedActionKeyMapping" );
    for ( UInt32 m=0; m<mappingCount; ++m )
    {
        const SMappingSpec& spec = mappings[ m ];
        ReferenceProperty( p, body, "Action", spec.action );
        CTestPropertyWriter::SOpen key = p.Begin( "Key", StructType( "Key" ) );
        CTestPropertyWriter::SOpen keyName = p.Begin( "KeyName", T( "NameProperty" ) );
        writer.names.WriteName( body, spec.key );
        p.End( keyName );
        p.None();
        p.End( key );
        SubObjectList( p, body, "Modifiers", spec.modifiers, spec.modifierCount );
        const Int32 trigger[ 1 ] = { spec.trigger };
        SubObjectList( p, body, "Triggers", trigger, spec.trigger >= 0 ? 1 : 0 );
        BoolProperty( p, "bIsPlayerMappable", spec.isMappable );
        if ( spec.isMappable )
        {
            CTestPropertyWriter::SOpen options = p.Begin( "PlayerMappableOptions", StructType( "PlayerMappableKeyOptions" ) );
            CTestPropertyWriter::SOpen name = p.Begin( "Name", T( "NameProperty" ) );
            writer.names.WriteName( body, "Jump" );
            p.End( name );
            TextProperty( p, body, "DisplayName", "Jump Action" );
            p.None();
            p.End( options );
        }
        p.None();
    }
    if ( !p.IsNewLayout() )
        p.End( inner );
    p.End( o );
    p.None();
    writer.AddExport( contextClass, 0, "IMC_Default", body );

    CSubObjectWriter subs( writer, scriptPackage, 1 );
    AddEmptySub( subs, writer, "InputModifierSwizzleAxis", "InputModifierSwizzleAxis_0" );
    AddEmptySub( subs, writer, "InputModifierNegate", "InputModifierNegate_0" );
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        VectorProperty( q, writer, b, "Scalar", 0.5, 0.5, 1.0 );
        q.None();
        subs.End( "InputModifierScalar", "InputModifierScalar_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        FloatProperty( q, b, "LowerThreshold", 0.25f );
        EnumProperty( q, writer, b, "Type", "EDeadZoneType", "EDeadZoneType::Axial" );
        q.None();
        subs.End( "InputModifierDeadZone", "InputModifierDeadZone_0", b );
    }
    {
        CTestByteWriter b; subs.Begin( b );
        CTestPropertyWriter q( b, writer.names, writer.ue4, writer.ue5 );
        FloatProperty( q, b, "HoldTimeThreshold", 2.0f );
        BoolProperty( q, "bIsOneShot", true );
        FloatProperty( q, b, "ActuationThreshold", 0.1f );
        q.None();
        subs.End( "InputTriggerHold", "InputTriggerHold_0", b );
    }
    writer.Build( bytes );
}

/*-------------------------------------------------------------------------*/

/** Imports the package file below the work folder with the importer unreal, as the pipeline does */
bool
ImportToScene( const CORE::CString& relativePath, const CORE::CString& pack, CAssetScene& scene, CConversionReport& report )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "unreal", importer ) )
        return false;
    CAssetPackManifest manifest;
    manifest.id = pack;
    manifest.source = WorkVfsPath( pack );
    manifest.importer = "unreal";
    manifest.intermediate = WorkVfsPath( pack + "_intermediate" );
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
        return false;
    importer->IndexPack( context );
    report.SelectAsset( relativePath );
    return importer->Import( context.ToVfsPath( relativePath ), context, scene, report );
}

/*-------------------------------------------------------------------------*/

UInt32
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

/** The key must give the path; 'known' whether the path is part of the vocabulary that gucefINPUT binds to a device */
bool
KeyMaps( const char* key, const char* expectedPath, bool expectedKnown )
{
    CORE::CString path;
    bool known = false;
    const bool hasRule = CUnrealInputKeyTable::GetControlPath( key, path, known );
    return hasRule && path == expectedPath && known == expectedKnown;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealInputTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.Input" );

    GUCEF_TESTFW_TESTCASE( "KeyTable: keyboard, mouse, gamepad, touch, headset and other keys become control paths of gucefINPUT, a key without a rule is kept under the device unreal" )
    try
    {
        ASSERT_TRUE( KeyMaps( "W", "keyboard/w", true ) );
        ASSERT_TRUE( KeyMaps( "SpaceBar", "keyboard/space", true ) );
        ASSERT_TRUE( KeyMaps( "Up", "keyboard/upArrow", true ) );
        ASSERT_TRUE( KeyMaps( "Zero", "keyboard/0", true ) );
        ASSERT_TRUE( KeyMaps( "NumPadSeven", "keyboard/numpad7", true ) );
        ASSERT_TRUE( KeyMaps( "LeftControl", "keyboard/leftCtrl", true ) );
        ASSERT_TRUE( KeyMaps( "F5", "keyboard/f5", true ) );
        ASSERT_TRUE( KeyMaps( "F20", "keyboard/f20", false ) );
        ASSERT_TRUE( KeyMaps( "MouseX", "mouse/delta/x", true ) );
        ASSERT_TRUE( KeyMaps( "Mouse2D", "mouse/delta", true ) );
        ASSERT_TRUE( KeyMaps( "LeftMouseButton", "mouse/leftButton", true ) );
        ASSERT_TRUE( KeyMaps( "MouseWheelAxis", "mouse/scroll/y", true ) );
        ASSERT_TRUE( KeyMaps( "Gamepad_Left2D", "gamepad/leftStick", true ) );
        ASSERT_TRUE( KeyMaps( "Gamepad_RightX", "gamepad/rightStick/x", true ) );
        ASSERT_TRUE( KeyMaps( "Gamepad_FaceButton_Bottom", "gamepad/buttonSouth", true ) );
        ASSERT_TRUE( KeyMaps( "Gamepad_Special_Right", "gamepad/start", true ) );
        ASSERT_TRUE( KeyMaps( "Gamepad_DPad_Left", "gamepad/dpad/left", true ) );
        ASSERT_TRUE( KeyMaps( "Gamepad_RightTriggerAxis", "gamepad/rightTrigger", true ) );
        ASSERT_TRUE( KeyMaps( "Touch1", "touch/0/press", true ) );
        ASSERT_TRUE( KeyMaps( "Touch10", "touch/9/press", true ) );
        ASSERT_TRUE( KeyMaps( "Gesture_Pinch", "touch/gesture/pinch", false ) );
        ASSERT_TRUE( KeyMaps( "Vive_Right_Trigger_Axis", "xr/right/trigger", false ) );
        ASSERT_TRUE( KeyMaps( "OculusTouch_Right_Trigger_Axis", "xr/right/trigger", false ) );
        ASSERT_TRUE( KeyMaps( "OculusTouch_Left_Thumbstick_X", "xr/left/thumbstick/x", false ) );
        ASSERT_TRUE( KeyMaps( "ValveIndex_Right_A_Click", "xr/right/aPressed", false ) );
        ASSERT_TRUE( KeyMaps( "MixedReality_Right_Grip_Click", "xr/right/gripPressed", false ) );
        ASSERT_TRUE( KeyMaps( "Vive_Left_Trackpad_X", "xr/left/trackpad/x", false ) );
        ASSERT_TRUE( KeyMaps( "Android_Back", "android/back", false ) );
        CORE::CString path;
        bool known = true;
        ASSERT_FALSE( CUnrealInputKeyTable::GetControlPath( "NoSuchKey", path, known ) );
        ASSERT_TRUE( "unreal/NoSuchKey" == path && !known );
        // the paths of the table are accepted by the path class of gucefINPUT
        ASSERT_TRUE( INPUT::CInputControlPath( "xr/right/gripPressed" ).IsValid() && INPUT::CInputControlPath( "touch/0/press" ).IsValid() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Input: an action with the defaults of the engine and one with a dead zone modifier, in the three layouts of the versions" )
    try
    {
        for ( UInt32 v=0; v<3; ++v )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildMoveActionPackage( Versions[ v ], "IA_Move", "EInputActionValueType::Axis2D", true, bytes );
            ASSERT_TRUE( WriteWorkFile( "input/Content/Input/Actions/IA_Move.uasset", bytes ) );
            BuildMoveActionPackage( Versions[ v ], "IA_Jump", GUCEF_NULL, false, bytes );
            ASSERT_TRUE( WriteWorkFile( "input/Content/Input/Actions/IA_Jump.uasset", bytes ) );

            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportToScene( "Content/Input/Actions/IA_Move.uasset", "input", scene, report ) );
            ASSERT_TRUE( 1 == scene.dataObjects.size() );
            const CAssetDataObject& object = scene.dataObjects[ 0 ];
            ASSERT_TRUE( "IA_Move" == object.name && CAssetDataObject::KindInputActions == object.kind && "InputAction" == object.className );
            INPUT::CInputBindingSet set;
            ASSERT_TRUE( set.LoadConfig( object.payload ) );
            ASSERT_TRUE( 1 == set.GetActions().size() && 0 == set.GetContexts().size() );
            const INPUT::CInputActionDefinition& action = set.GetActions()[ 0 ];
            ASSERT_TRUE( "IA_Move" == action.name && INPUT::INPUTVALUETYPE_AXIS2D == action.valueType );
            ASSERT_TRUE( action.consumeInput && !action.triggerWhenPaused && !action.reserveAllMappings && INPUT::INPUTACCUMULATION_HIGHEST_ABSOLUTE == action.accumulation );
            ASSERT_TRUE( 1 == action.modifiers.size() && INPUT::INPUTMODIFIER_DEADZONE == action.modifiers[ 0 ].type );
            ASSERT_TRUE( Near( 0.2, action.modifiers[ 0 ].lowerThreshold ) && Near( 1.0, action.modifiers[ 0 ].upperThreshold ) && INPUT::INPUTDEADZONE_RADIAL == action.modifiers[ 0 ].deadZoneType );
            ASSERT_TRUE( action.triggers.empty() );
            ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) && 1 == CountItems( report, REPORTITEM_INFO, "with 1 modifiers and 0 triggers" ) );

            // an action without stored properties is a Boolean action with the defaults
            CAssetScene jumpScene;
            CConversionReport jumpReport;
            ASSERT_TRUE( ImportToScene( "Content/Input/Actions/IA_Jump.uasset", "input", jumpScene, jumpReport ) );
            INPUT::CInputBindingSet jumpSet;
            ASSERT_TRUE( 1 == jumpScene.dataObjects.size() && jumpSet.LoadConfig( jumpScene.dataObjects[ 0 ].payload ) );
            ASSERT_TRUE( INPUT::INPUTVALUETYPE_BOOL == jumpSet.GetActions()[ 0 ].valueType && jumpSet.GetActions()[ 0 ].modifiers.empty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Input: every modifier and trigger class with values that differ from the defaults, and the actions that chords and combos name" )
    try
    {
        for ( UInt32 v=0; v<2; ++v )
        {
            GUCEF::vector< UInt8 > bytes;
            BuildComplexActionPackage( Versions[ v ], bytes );
            ASSERT_TRUE( WriteWorkFile( "input/Content/Input/Actions/IA_Complex.uasset", bytes ) );
            BuildMoveActionPackage( Versions[ v ], "IA_Jump", "EInputActionValueType::Boolean", false, bytes );
            ASSERT_TRUE( WriteWorkFile( "input/Content/Input/Actions/IA_Jump.uasset", bytes ) );

            CAssetScene scene;
            CConversionReport report;
            ASSERT_TRUE( ImportToScene( "Content/Input/Actions/IA_Complex.uasset", "input", scene, report ) );
            ASSERT_TRUE( 1 == scene.dataObjects.size() );
            INPUT::CInputBindingSet set;
            ASSERT_TRUE( set.LoadConfig( scene.dataObjects[ 0 ].payload ) );
            ASSERT_TRUE( 2 == set.GetActions().size() && GUCEF_NULL != set.FindAction( "IA_Jump" ) );
            const INPUT::CInputActionDefinition* action = set.FindAction( "IA_Complex" );
            ASSERT_TRUE( GUCEF_NULL != action );
            ASSERT_TRUE( INPUT::INPUTVALUETYPE_AXIS2D == action->valueType && !action->consumeInput && action->triggerWhenPaused && INPUT::INPUTACCUMULATION_CUMULATIVE == action->accumulation );
            ASSERT_TRUE( "Move the pawn" == action->description );

            ASSERT_TRUE( 9 == action->modifiers.size() );
            ASSERT_TRUE( INPUT::INPUTMODIFIER_DEADZONE == action->modifiers[ 0 ].type && Near( 0.3, action->modifiers[ 0 ].lowerThreshold ) && Near( 1.0, action->modifiers[ 0 ].upperThreshold ) && INPUT::INPUTDEADZONE_AXIAL == action->modifiers[ 0 ].deadZoneType );
            ASSERT_TRUE( INPUT::INPUTMODIFIER_NEGATE == action->modifiers[ 1 ].type && action->modifiers[ 1 ].negateX && !action->modifiers[ 1 ].negateY && action->modifiers[ 1 ].negateZ );
            ASSERT_TRUE( INPUT::INPUTMODIFIER_SCALAR == action->modifiers[ 2 ].type && Near( 2.0, action->modifiers[ 2 ].scalarX ) && Near( 3.0, action->modifiers[ 2 ].scalarY ) && Near( 4.0, action->modifiers[ 2 ].scalarZ ) );
            ASSERT_TRUE( INPUT::INPUTMODIFIER_SWIZZLE_AXIS == action->modifiers[ 3 ].type && INPUT::INPUTSWIZZLE_ZYX == action->modifiers[ 3 ].swizzleOrder );
            ASSERT_TRUE( INPUT::INPUTMODIFIER_SMOOTH == action->modifiers[ 4 ].type && INPUT::INPUTMODIFIER_SCALE_BY_DELTA_TIME == action->modifiers[ 5 ].type );
            ASSERT_TRUE( INPUT::INPUTMODIFIER_RESPONSE_CURVE_EXPONENTIAL == action->modifiers[ 6 ].type && Near( 1.5, action->modifiers[ 6 ].exponentX ) && Near( 2.0, action->modifiers[ 6 ].exponentY ) && Near( 1.0, action->modifiers[ 6 ].exponentZ ) );
            ASSERT_TRUE( INPUT::INPUTMODIFIER_FOV_SCALING == action->modifiers[ 7 ].type && Near( 2.0, action->modifiers[ 7 ].fovScale ) );
            ASSERT_TRUE( INPUT::INPUTMODIFIER_TO_WORLD_SPACE == action->modifiers[ 8 ].type );

            ASSERT_TRUE( 10 == action->triggers.size() );
            ASSERT_TRUE( INPUT::INPUTTRIGGER_DOWN == action->triggers[ 0 ].type && Near( 0.5, action->triggers[ 0 ].actuationThreshold ) );
            ASSERT_TRUE( INPUT::INPUTTRIGGER_PRESSED == action->triggers[ 1 ].type );
            ASSERT_TRUE( INPUT::INPUTTRIGGER_RELEASED == action->triggers[ 2 ].type && Near( 0.25, action->triggers[ 2 ].actuationThreshold ) );
            ASSERT_TRUE( INPUT::INPUTTRIGGER_HOLD == action->triggers[ 3 ].type && Near( 2.0, action->triggers[ 3 ].holdTimeThreshold ) && action->triggers[ 3 ].isOneShot && Near( 0.1, action->triggers[ 3 ].actuationThreshold ) );
            ASSERT_TRUE( INPUT::INPUTTRIGGER_HOLD_AND_RELEASE == action->triggers[ 4 ].type && Near( 0.5, action->triggers[ 4 ].holdTimeThreshold ) );
            ASSERT_TRUE( INPUT::INPUTTRIGGER_TAP == action->triggers[ 5 ].type && Near( 0.3, action->triggers[ 5 ].tapReleaseTimeThreshold ) );
            ASSERT_TRUE( INPUT::INPUTTRIGGER_PULSE == action->triggers[ 6 ].type && !action->triggers[ 6 ].triggerOnStart && Near( 0.25, action->triggers[ 6 ].interval ) && 3 == action->triggers[ 6 ].triggerLimit );
            ASSERT_TRUE( INPUT::INPUTTRIGGER_CHORD_ACTION == action->triggers[ 7 ].type && "IA_Jump" == action->triggers[ 7 ].chordAction && INPUT::INPUTTRIGGERKIND_IMPLICIT == action->triggers[ 7 ].kind );
            ASSERT_TRUE( INPUT::INPUTTRIGGER_CHORD_ACTION == action->triggers[ 8 ].type && INPUT::INPUTTRIGGERKIND_BLOCKER == action->triggers[ 8 ].kind );
            ASSERT_TRUE( INPUT::INPUTTRIGGER_COMBO == action->triggers[ 9 ].type && 1 == action->triggers[ 9 ].comboSteps.size() && "IA_Jump" == action->triggers[ 9 ].comboSteps[ 0 ].actionName && Near( 0.4, action->triggers[ 9 ].comboSteps[ 0 ].timeToPress ) );
            ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Input: a mapping context becomes bindings with its actions, WASD with swizzle and negate gives the move vector of the engine, the hold trigger runs" )
    try
    {
        GUCEF::vector< UInt8 > bytes;
        BuildMoveActionPackage( Versions[ 0 ], "IA_Move", "EInputActionValueType::Axis2D", true, bytes );
        ASSERT_TRUE( WriteWorkFile( "input/Content/Input/Actions/IA_Move.uasset", bytes ) );
        BuildMoveActionPackage( Versions[ 0 ], "IA_Look", "EInputActionValueType::Axis2D", false, bytes );
        ASSERT_TRUE( WriteWorkFile( "input/Content/Input/Actions/IA_Look.uasset", bytes ) );
        BuildMoveActionPackage( Versions[ 0 ], "IA_Jump", GUCEF_NULL, false, bytes );
        ASSERT_TRUE( WriteWorkFile( "input/Content/Input/Actions/IA_Jump.uasset", bytes ) );
        BuildContextPackage( bytes );
        ASSERT_TRUE( WriteWorkFile( "input/Content/Input/IMC_Default.uasset", bytes ) );

        CAssetScene scene;
        CConversionReport report;
        ASSERT_TRUE( ImportToScene( "Content/Input/IMC_Default.uasset", "input", scene, report ) );
        ASSERT_TRUE( 1 == scene.dataObjects.size() );
        const CAssetDataObject& object = scene.dataObjects[ 0 ];
        ASSERT_TRUE( "IMC_Default" == object.name && CAssetDataObject::KindInputActions == object.kind && "InputMappingContext" == object.className );
        ASSERT_TRUE( 3 == object.references.size() );

        INPUT::CInputBindingSet set;
        ASSERT_TRUE( set.LoadConfig( object.payload ) );
        CORE::CString problem;
        ASSERT_TRUE( set.Validate( problem ) );
        ASSERT_TRUE( 4 == set.GetActions().size() && 1 == set.GetContexts().size() );
        const INPUT::CInputMappingContext& context = set.GetContexts()[ 0 ];
        ASSERT_TRUE( "IMC_Default" == context.name && 11 == context.mappings.size() );
        ASSERT_TRUE( "keyboard/w" == context.mappings[ 0 ].control.GetPath() && 1 == context.mappings[ 0 ].modifiers.size() && INPUT::INPUTMODIFIER_SWIZZLE_AXIS == context.mappings[ 0 ].modifiers[ 0 ].type );
        ASSERT_TRUE( 2 == context.mappings[ 1 ].modifiers.size() && INPUT::INPUTMODIFIER_NEGATE == context.mappings[ 1 ].modifiers[ 1 ].type );
        ASSERT_TRUE( "mouse/delta" == context.mappings[ 4 ].control.GetPath() && INPUT::INPUTMODIFIER_SCALAR == context.mappings[ 4 ].modifiers[ 0 ].type && Near( 0.5, context.mappings[ 4 ].modifiers[ 0 ].scalarX ) );
        ASSERT_TRUE( "gamepad/leftStick" == context.mappings[ 5 ].control.GetPath() && INPUT::INPUTDEADZONE_AXIAL == context.mappings[ 5 ].modifiers[ 0 ].deadZoneType && Near( 0.25, context.mappings[ 5 ].modifiers[ 0 ].lowerThreshold ) );
        ASSERT_TRUE( "keyboard/space" == context.mappings[ 6 ].control.GetPath() && 1 == context.mappings[ 6 ].triggers.size() && INPUT::INPUTTRIGGER_HOLD == context.mappings[ 6 ].triggers[ 0 ].type );
        ASSERT_TRUE( "xr/right/trigger" == context.mappings[ 7 ].control.GetPath() && "unreal/Bogus_Key" == context.mappings[ 8 ].control.GetPath() );
        ASSERT_TRUE( context.mappings[ 0 ].mappableName.IsNULLOrEmpty() && "Jump" == context.mappings[ 9 ].mappableName && "Jump Action" == context.mappings[ 9 ].displayName );
        const INPUT::CInputActionDefinition* move = set.FindAction( "IA_Move" );
        ASSERT_TRUE( GUCEF_NULL != move && INPUT::INPUTVALUETYPE_AXIS2D == move->valueType && 1 == move->modifiers.size() );
        const INPUT::CInputActionDefinition* jump = set.FindAction( "IA_Jump" );
        ASSERT_TRUE( GUCEF_NULL != jump && INPUT::INPUTVALUETYPE_BOOL == jump->valueType );
        // the action that is not in the pack
        const INPUT::CInputActionDefinition* missing = set.FindAction( "IA_Missing" );
        ASSERT_TRUE( GUCEF_NULL != missing && INPUT::INPUTVALUETYPE_BOOL == missing->valueType && missing->modifiers.empty() && missing->triggers.empty() );

        ASSERT_TRUE( 0 == CountItems( report, REPORTITEM_ERROR, "" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "The action IA_Missing is not in the pack" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_WARNING, "1 mappings have a key that is not known" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "1 mappings have a key of a device that has no input driver yet" ) );
        ASSERT_TRUE( 1 == CountItems( report, REPORTITEM_INFO, "Input mapping context with 11 mappings of 4 actions" ) );

        // the bindings run: the move vector of the engine for the keys W, S, A, D
        INPUT::CInputActionEvaluator evaluator;
        evaluator.AddBindingSet( set, true );
        const char* const keys[ 4 ] = { "keyboard/w", "keyboard/s", "keyboard/a", "keyboard/d" };
        const Float32 expected[ 4 ][ 2 ] = { { 0.0f, 1.0f }, { 0.0f, -1.0f }, { -1.0f, 0.0f }, { 1.0f, 0.0f } };
        for ( UInt32 k=0; k<4; ++k )
        {
            evaluator.SetControlValue( INPUT::CInputControlPath( keys[ k ] ), INPUT::CInputValue( 1.0f ) );
            evaluator.Update( 0.016 );
            const INPUT::CInputValue value = evaluator.GetActionValue( "IA_Move" );
            ASSERT_TRUE( Near( expected[ k ][ 0 ], value.GetX() ) && Near( expected[ k ][ 1 ], value.GetY() ) );
            evaluator.SetControlValue( INPUT::CInputControlPath( keys[ k ] ), INPUT::CInputValue( 0.0f ) );
        }

        // the hold trigger of the space key: ongoing for two seconds, then triggered
        evaluator.SetControlValue( INPUT::CInputControlPath( "keyboard/space" ), INPUT::CInputValue( 1.0f ) );
        evaluator.Update( 1.0 );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_TRIGGERED != evaluator.GetActionState( "IA_Jump" ) );
        evaluator.Update( 1.1 );
        ASSERT_TRUE( INPUT::INPUTTRIGGERSTATE_TRIGGERED == evaluator.GetActionState( "IA_Jump" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

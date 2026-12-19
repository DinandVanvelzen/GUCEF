/*
 *  assetpluginUNREAL_TestApp: Tests of the RigHierarchy reader of Control Rig packages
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

#include "assetpluginUNREAL_CUnrealPackage.h"
#include "assetpluginUNREAL_CUnrealRigVMModel.h"
#include "assetpluginUNREAL_CUnrealRigHierarchyReader.h"
#include "assetpluginUNREAL_CUnrealCustomVersionIds.h"

#include "TestUnrealWriter.h"

#include "TestUnrealRigHierarchy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::UNREAL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

typedef CUnrealRigVMModel::SHierarchyElement TElement;
typedef CUnrealRigVMModel::THierarchyElementVector TElements;

/*-------------------------------------------------------------------------*/

/**
 *  Writes the bytes of a RigHierarchy export of a ControlRig custom version: the layout of the engine versions of the
 *  reader (21, 30 and 32 uncompressed, 38 with compact transforms). Elements are described first, the bytes come from
 *  Build(). The fields that start with 'bad' damage one place of the layout.
 */
class CHierarchyBuilder
{
    public:

    class CParent
    {
        public:

        CORE::CString type;
        CORE::CString name;
        Float32 weight;

        CParent( void ) : type(), name(), weight( 1.0f ) {}
        CParent( const char* parentType, const char* parentName, Float32 parentWeight ) : type( parentType ), name( parentName ), weight( parentWeight ) {}
    };

    class CElement
    {
        public:

        CORE::CString type;                     /**< "Bone", "Null", "Control" */
        CORE::CString name;
        GUCEF::vector< CParent > parents;       /**< bone: at most one, an empty list is the parent 'None' */
        Float64 x;                              /**< the initial local translation */
        Float64 y;
        Float64 z;
        bool isInitialLocalDirty;               /**< the initial local transform is not stored: the global one is */
        bool hasMetadata;                       /**< versions 20 to 27: one metadata entry of the element */
        bool isOffsetLocalDirty;                /**< control: the offset has no local transform */

        CElement( void ) : type(), name(), parents(), x( 0.0 ), y( 0.0 ), z( 0.0 ), isInitialLocalDirty( false ), hasMetadata( false ), isOffsetLocalDirty( false ) {}
    };

    Int32 version;
    GUCEF::vector< CElement > elements;
    bool isCompact;                             /**< from 35 */
    bool hasLocal;
    bool hasGlobal;
    bool hasInitial;
    bool hasCurrent;
    Int32 settingsVersion;                      /**< from 35: the version the serialisation settings state */
    Int32 badElementCount;                      /**< the element count written when it is not -2 */
    Int32 badParentCount;                       /**< the parent count of the controls written when it is not -2 */
    Int32 badLimitCount;                        /**< the count of the limit flags of the controls written when it is not -2 */
    Int32 badMetadataCount;                     /**< the metadata count of the elements written when it is not -2 */
    CORE::CString badKeyType;                   /**< the type of the key of the first element when not empty */
    CORE::CString badStaticName;                /**< the name the static data of the first element states when not empty */
    UInt32 extraBytes;                          /**< bytes written after the hierarchy */

    CHierarchyBuilder( Int32 hierarchyVersion )
        : version( hierarchyVersion ), elements(), isCompact( false ), hasLocal( true ), hasGlobal( true ), hasInitial( true ), hasCurrent( true )
        , settingsVersion( hierarchyVersion ), badElementCount( -2 ), badParentCount( -2 ), badLimitCount( -2 ), badMetadataCount( -2 )
        , badKeyType(), badStaticName(), extraBytes( 0 ), m_writer( GUCEF_NULL ), m_body( GUCEF_NULL )
    {GUCEF_TRACE;

    }

    CElement& Add( const char* type, const char* name, Float64 x, Float64 y, Float64 z )
    {GUCEF_TRACE;

        CElement element;
        element.type = type;
        element.name = name;
        element.x = x;
        element.y = y;
        element.z = z;
        elements.push_back( element );
        return elements.back();
    }

    /** The export body: the names go in the name table of the writer */
    void Build( CTestPackageWriter& writer, CTestByteWriter& body )
    {GUCEF_TRACE;

        m_writer = &writer;
        m_body = &body;
        if ( version >= 35 )
        {
            body.I32( settingsVersion );
            body.Bool32( false );                       // serialising to a package
            body.Bool32( false );                       // not compressed
            body.Bool32( isCompact );
            body.Bool32( hasLocal );
            body.Bool32( hasGlobal );
            body.Bool32( hasInitial );
            body.Bool32( hasCurrent );
            body.I32( 0 );
        }
        else
        if ( version >= 33 )
            body.Bool32( false );
        body.I32( -2 != badElementCount ? badElementCount : (Int32) elements.size() );
        const bool isPerElement = version < 32;
        for ( size_t i=0; i<elements.size(); ++i )
        {
            Key( 0 == i && !badKeyType.IsNULLOrEmpty() ? badKeyType : elements[ i ].type, elements[ i ].name );
            if ( isPerElement )
                WriteStatic( elements[ i ], 0 == i );
        }
        if ( !isPerElement )
            for ( size_t i=0; i<elements.size(); ++i )
                WriteStatic( elements[ i ], 0 == i );
        for ( size_t i=0; i<elements.size(); ++i )
            WriteParents( elements[ i ] );
        if ( version >= 25 )
        {
            body.I32( 0 );                              // previous names
            body.I32( 0 );                              // previous parents
        }
        if ( version >= 28 )
            body.I32( 0 );                              // element metadata
        if ( version >= 34 )
            body.I32( 0 );                              // components
        body.Zero( extraBytes );
    }

    private:

    void Name( const CORE::CString& text )
    {GUCEF_TRACE;

        m_writer->names.WriteName( *m_body, text );
    }

    void Key( const CORE::CString& type, const CORE::CString& name )
    {GUCEF_TRACE;

        Name( "ERigElementType::" + type );
        Name( name );
    }

    /** One computed transform: translation (x,y,z), identity rotation and scale, as the layout of the version stores it */
    void Transform( Float64 x, Float64 y, Float64 z, bool isDirty )
    {GUCEF_TRACE;

        CTestByteWriter& w = *m_body;
        if ( !isCompact )
        {
            w.F64( 0.0 ); w.F64( 0.0 ); w.F64( 0.0 ); w.F64( 1.0 );
            w.F64( x ); w.F64( y ); w.F64( z );
            w.F64( 1.0 ); w.F64( 1.0 ); w.F64( 1.0 );
            w.Bool32( isDirty );
            return;
        }
        w.Bool32( isDirty );
        if ( isDirty )
            return;
        // representation 9: float position and float rotation, no scale; the scale is one
        w.U8( 9 );
        w.F32( (Float32) x ); w.F32( (Float32) y ); w.F32( (Float32) z );
        w.F32( 0.0f ); w.F32( 0.0f ); w.F32( 0.0f ); w.F32( 1.0f );
    }

    /** Current (local, global) then initial (local, global); the initial local transform holds (x,y,z), the global one adds 10 */
    void TransformSet( Float64 x, Float64 y, Float64 z, bool isInitialLocalDirty )
    {GUCEF_TRACE;

        if ( hasCurrent )
        {
            if ( hasLocal ) Transform( x + 100.0, y, z, false );
            if ( hasGlobal ) Transform( x + 110.0, y, z, false );
        }
        if ( hasInitial )
        {
            if ( hasLocal ) Transform( x, y, z, isInitialLocalDirty );
            if ( hasGlobal ) Transform( x + 10.0, y, z, false );
        }
    }

    void WriteControlSettings( void )
    {GUCEF_TRACE;

        CTestByteWriter& w = *m_body;
        Name( "ERigControlAnimationType::AnimationControl" );
        Name( "ERigControlType::Float" );
        Name( "DisplayName" );
        Name( "ERigControlAxis::X" );
        w.Bool32( false );                              // curve
        w.I32( -2 != badLimitCount ? badLimitCount : 1 );
        if ( -2 == badLimitCount )
        {
            w.Bool32( true );
            w.Bool32( false );
        }
        w.Bool32( false );                              // draw limits
        w.Zero( version >= 10 ? 256 : 160 );            // minimum and maximum
        w.Bool32( true );                               // shape visible
        Name( "ERigControlVisibility::UserDefined" );
        Name( "DefaultShape" );
        w.Zero( 16 );                                   // colour
        w.Bool32( false );                              // transient
        w.Str( "" );                                    // enum path
        w.I32( 1 );                                     // available spaces
        Key( "Bone", "RootBone" );
        if ( version >= 37 )
            Name( "SpaceLabel" );
        w.I32( 0 );                                     // driven controls
        w.Bool32( false );                              // group with parent
        if ( version >= 22 )
            w.Bool32( false );
        if ( version >= 23 )
        {
            w.I32( 2 );                                 // filtered channels
            w.U8( 1 ); w.U8( 0 );
        }
        if ( version >= 26 )
            w.U8( 0 );
        if ( version >= 27 )
            w.Bool32( false );
    }

    void WriteStatic( const CElement& element, bool isFirst )
    {GUCEF_TRACE;

        CTestByteWriter& w = *m_body;
        Key( element.type, isFirst && !badStaticName.IsNULLOrEmpty() ? badStaticName : element.name );
        if ( version >= 20 && version < 28 )
        {
            if ( -2 != badMetadataCount )
                w.I32( badMetadataCount );
            else
            {
                w.I32( element.hasMetadata ? 1 : 0 );
                if ( element.hasMetadata )
                {
                    Name( "MetaOne" ); Name( "MetaTwo" ); Name( "MetaThree" );
                    Name( "ERigMetadataType::Float" );
                    w.F32( 0.5f );
                }
            }
        }
        TransformSet( element.x, element.y, element.z, element.isInitialLocalDirty );
        if ( "Bone" == element.type )
        {
            Name( "ERigBoneType::Imported" );
            return;
        }
        if ( version < 14 )
            TransformSet( 0.0, 0.0, 0.0, false );
        w.I32( -2 != badParentCount ? badParentCount : (Int32) element.parents.size() );
        if ( "Control" != element.type )
            return;
        WriteControlSettings();
        // the offset has the translation of the element plus 1, the shape transform is the identity
        TransformSet( element.x + 1.0, element.y, element.z, element.isOffsetLocalDirty );
        TransformSet( 0.0, 0.0, 0.0, false );
        if ( version >= 19 )
        {
            Name( "EEulerRotationOrder::XYZ" );
            w.Zero( 48 );
        }
    }

    void WriteParents( const CElement& element )
    {GUCEF_TRACE;

        CTestByteWriter& w = *m_body;
        if ( "Bone" == element.type )
        {
            if ( element.parents.empty() )
                Key( "None", "None" );
            else
                Key( element.parents[ 0 ].type, element.parents[ 0 ].name );
            return;
        }
        for ( size_t p=0; p<element.parents.size(); ++p )
        {
            Key( element.parents[ p ].type, element.parents[ p ].name );
            if ( version >= 8 )
                for ( UInt32 f=0; f<6; ++f )
                    w.F32( element.parents[ p ].weight );
            if ( version >= 37 )
                Name( "ParentLabel" );
        }
    }

    CTestPackageWriter* m_writer;
    CTestByteWriter* m_body;
};

/*-------------------------------------------------------------------------*/

/** A package of one export of the class RigHierarchy (the bytes of the builder, optionally cut to 'size' bytes), with the ControlRig custom version when it is not negative */
static bool
BuildHierarchyPackage( CHierarchyBuilder& builder, Int32 controlRigVersion, GUCEF::vector< UInt8 >& bytes, Int64 cutAt = -1 )
{GUCEF_TRACE;

    CTestPackageWriter writer( -8, 522, 1012 );
    writer.packageName = "/Game/A/CR_Hierarchy";
    if ( controlRigVersion >= 0 )
        writer.customVersions.push_back( CUnrealCustomVersion( CUnrealCustomVersionIds::ControlRigObjectVersion(), controlRigVersion ) );
    const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/ControlRig" );
    const Int32 hierarchyClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "RigHierarchy" );
    CTestByteWriter body;
    builder.Build( writer, body );
    if ( cutAt >= 0 && (size_t) cutAt < body.bytes.size() )
        body.bytes.resize( (size_t) cutAt );
    writer.AddExport( hierarchyClass, 0, "RigHierarchy", body );
    writer.Build( bytes );
    return !bytes.empty();
}

/*-------------------------------------------------------------------------*/

/** Reads the hierarchy export of the package bytes; the reader result, the error and the version go out */
static bool
ReadHierarchy( const GUCEF::vector< UInt8 >& bytes, TElements& out, CORE::CString& error, Int32& version )
{GUCEF_TRACE;

    CUnrealPackage package;
    if ( !package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "hierarchy" ) )
    {
        error = "package";
        return false;
    }
    CUnrealRigHierarchyReader reader;
    const bool isRead = reader.Read( package, 0, out );
    error = reader.GetError();
    version = reader.GetVersion();
    return isRead;
}

/*-------------------------------------------------------------------------*/

/** The elements of the layout tests: two bones, a null below a bone, a null without a parent, a control below the null and a control of two parents */
static void
FillElements( CHierarchyBuilder& builder )
{GUCEF_TRACE;

    builder.Add( "Bone", "root_b", 1.5, 2.5, -3.5 );
    CHierarchyBuilder::CElement& spine = builder.Add( "Bone", "spine_b", 4.0, 0.0, 0.0 );
    spine.parents.push_back( CHierarchyBuilder::CParent( "Bone", "root_b", 1.0f ) );
    spine.hasMetadata = true;
    CHierarchyBuilder::CElement& space = builder.Add( "Null", "space_n", 0.0, 7.0, 0.0 );
    space.parents.push_back( CHierarchyBuilder::CParent( "Bone", "spine_b", 1.0f ) );
    builder.Add( "Null", "free_n", 0.0, 0.0, 9.0 );
    CHierarchyBuilder::CElement& control = builder.Add( "Control", "hand_c", 2.0, 0.0, 0.0 );
    control.parents.push_back( CHierarchyBuilder::CParent( "Null", "space_n", 1.0f ) );
    CHierarchyBuilder::CElement& blended = builder.Add( "Control", "blend_c", 0.0, 3.0, 0.0 );
    blended.parents.push_back( CHierarchyBuilder::CParent( "Bone", "root_b", 0.0f ) );
    blended.parents.push_back( CHierarchyBuilder::CParent( "Null", "space_n", 0.5f ) );
}

/*-------------------------------------------------------------------------*/

static const TElement*
Find( const TElements& elements, const char* name )
{GUCEF_TRACE;

    for ( size_t i=0; i<elements.size(); ++i )
        if ( elements[ i ].name == name )
            return &elements[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** Records which check of IsExpectedElements failed */
static bool
Mismatch( CORE::CString& why, UInt32 check )
{GUCEF_TRACE;

    why = "check " + CORE::ToString( check );
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RigHierarchy elements: " << why );
    return false;
}

/*-------------------------------------------------------------------------*/

/** What every layout test checks of the elements of FillElements */
static bool
IsExpectedElements( const TElements& elements, bool isTranslationExact, CORE::CString& why )
{GUCEF_TRACE;

    if ( 6 != elements.size() )
        return Mismatch( why, 1 );
    const char* const order[ 6 ] = { "root_b", "spine_b", "space_n", "free_n", "hand_c", "blend_c" };
    const char* const types[ 6 ] = { "Bone", "Bone", "Null", "Null", "Control", "Control" };
    for ( UInt32 i=0; i<6; ++i )
        if ( elements[ i ].name != order[ i ] || elements[ i ].type != types[ i ] )
            return Mismatch( why, 2 );

    const TElement* root = Find( elements, "root_b" );
    const TElement* spine = Find( elements, "spine_b" );
    const TElement* space = Find( elements, "space_n" );
    const TElement* freeNull = Find( elements, "free_n" );
    const TElement* hand = Find( elements, "hand_c" );
    const TElement* blend = Find( elements, "blend_c" );
    if ( root->parentName.Length() > 0 || !root->parentType.IsNULLOrEmpty() )                 // the parent None is no parent
        return Mismatch( why, 3 );
    if ( "root_b" != spine->parentName || "Bone" != spine->parentType )
        return Mismatch( why, 4 );
    if ( "spine_b" != space->parentName || "Bone" != space->parentType || !space->otherParents.empty() )
        return Mismatch( why, 5 );
    if ( !freeNull->parentName.IsNULLOrEmpty() || !freeNull->otherParents.empty() )           // 0 parents
        return Mismatch( why, 6 );
    if ( "space_n" != hand->parentName || "Null" != hand->parentType )
        return Mismatch( why, 7 );
    // the parent of weight above zero drives the control, the other parent is kept with its weight
    if ( "space_n" != blend->parentName || 1 != blend->otherParents.size() || 0 != blend->otherParents[ 0 ].HasSubstr( "Bone:root_b:" ) )
        return Mismatch( why, 8 );

    // initial local transforms, as text
    if ( isTranslationExact && root->initial.HasSubstr( "Translation=(X=1.500000,Y=2.500000,Z=-3.500000)" ) < 0 )
        return Mismatch( why, 9 );
    if ( spine->initial.HasSubstr( "Translation=(X=4.000000," ) < 0 || space->initial.HasSubstr( "Y=7.000000," ) < 0 || freeNull->initial.HasSubstr( "Z=9.000000)" ) < 0 )
        return Mismatch( why, 10 );
    if ( root->isInitialGlobal || space->isInitialGlobal )
        return Mismatch( why, 11 );

    // controls: settings, offset (translation of the element plus 1)
    if ( "Float" != hand->controlType || "AnimationControl" != hand->animationType || "X" != hand->primaryAxis || !hand->isShapeVisible )
        return Mismatch( why, 12 );
    if ( hand->offset.HasSubstr( "Translation=(X=3.000000," ) < 0 || blend->offset.HasSubstr( "Translation=(X=1.000000," ) < 0 )
        return Mismatch( why, 13 );
    // bones and nulls have no control settings
    if ( !root->controlType.IsNULLOrEmpty() || !space->offset.IsNULLOrEmpty() )
        return Mismatch( why, 14 );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformUnrealRigHierarchyTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUNREAL.RigHierarchy" );

    GUCEF_TESTFW_TESTCASE( "RigHierarchy reader: version 32 (all keys, then the data of every element): bones, nulls with 0 and 1 parents, controls with settings and offsets" )
    try
    {
        CHierarchyBuilder builder( 32 );
        FillElements( builder );
        GUCEF::vector< UInt8 > bytes;
        ASSERT_TRUE( BuildHierarchyPackage( builder, 32, bytes ) );
        TElements elements;
        CORE::CString error;
        CORE::CString why;
        Int32 version = -1;
        ASSERT_TRUE( ReadHierarchy( bytes, elements, error, version ) );
        ASSERT_TRUE( 32 == version && error.IsNULLOrEmpty() );
        ASSERT_TRUE( IsExpectedElements( elements, true, why ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigHierarchy reader: versions 21 and 30 (the data after each key; 21 has the metadata count of every element, 30 has the previous name maps)" )
    try
    {
        const Int32 versions[ 2 ] = { 21, 30 };
        for ( UInt32 v=0; v<2; ++v )
        {
            CHierarchyBuilder builder( versions[ v ] );
            FillElements( builder );
            GUCEF::vector< UInt8 > bytes;
            ASSERT_TRUE( BuildHierarchyPackage( builder, versions[ v ], bytes ) );
            TElements elements;
            CORE::CString error;
            CORE::CString why;
            Int32 version = -1;
            ASSERT_TRUE( ReadHierarchy( bytes, elements, error, version ) );
            ASSERT_TRUE( versions[ v ] == version && error.IsNULLOrEmpty() );
            ASSERT_TRUE( IsExpectedElements( elements, true, why ) );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigHierarchy reader: version 38 with serialisation settings and compact transforms of the initial local transform only" )
    try
    {
        CHierarchyBuilder builder( 38 );
        builder.isCompact = true;
        builder.hasGlobal = false;
        builder.hasCurrent = false;
        FillElements( builder );
        GUCEF::vector< UInt8 > bytes;
        ASSERT_TRUE( BuildHierarchyPackage( builder, 38, bytes ) );
        TElements elements;
        CORE::CString error;
        CORE::CString why;
        Int32 version = -1;
        ASSERT_TRUE( ReadHierarchy( bytes, elements, error, version ) );
        ASSERT_TRUE( 38 == version && error.IsNULLOrEmpty() );
        ASSERT_TRUE( IsExpectedElements( elements, true, why ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigHierarchy reader: an initial local transform that is not stored gives the global one, a control without a local offset is refused" )
    try
    {
        CHierarchyBuilder builder( 32 );
        builder.Add( "Bone", "root_b", 1.0, 0.0, 0.0 ).isInitialLocalDirty = true;
        GUCEF::vector< UInt8 > bytes;
        ASSERT_TRUE( BuildHierarchyPackage( builder, 32, bytes ) );
        TElements elements;
        CORE::CString error;
        Int32 version = -1;
        ASSERT_TRUE( ReadHierarchy( bytes, elements, error, version ) );
        ASSERT_TRUE( 1 == elements.size() && elements[ 0 ].isInitialGlobal );
        ASSERT_TRUE( elements[ 0 ].initial.HasSubstr( "Translation=(X=11.000000," ) >= 0 );

        CHierarchyBuilder noOffset( 32 );
        CHierarchyBuilder::CElement& control = noOffset.Add( "Control", "c_c", 0.0, 0.0, 0.0 );
        control.isOffsetLocalDirty = true;
        bytes.clear();
        ASSERT_TRUE( BuildHierarchyPackage( noOffset, 32, bytes ) );
        ASSERT_FALSE( ReadHierarchy( bytes, elements, error, version ) );
        ASSERT_TRUE( error.HasSubstr( "no local offset" ) >= 0 && elements.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigHierarchy reader: a version the reader does not know is refused with the version, a package without the version too" )
    try
    {
        const Int32 refused[ 3 ] = { 6, 45, 1000 };
        for ( UInt32 r=0; r<3; ++r )
        {
            CHierarchyBuilder builder( 32 );
            FillElements( builder );
            GUCEF::vector< UInt8 > bytes;
            ASSERT_TRUE( BuildHierarchyPackage( builder, refused[ r ], bytes ) );
            TElements elements;
            CORE::CString error;
            Int32 version = -1;
            ASSERT_FALSE( ReadHierarchy( bytes, elements, error, version ) );
            ASSERT_TRUE( elements.empty() && error.HasSubstr( CORE::ToString( refused[ r ] ) ) >= 0 && error.HasSubstr( "not supported" ) >= 0 );
        }
        CHierarchyBuilder builder( 32 );
        FillElements( builder );
        GUCEF::vector< UInt8 > bytes;
        ASSERT_TRUE( BuildHierarchyPackage( builder, -1, bytes ) );
        TElements elements;
        CORE::CString error;
        Int32 version = 0;
        ASSERT_FALSE( ReadHierarchy( bytes, elements, error, version ) );
        ASSERT_TRUE( -1 == version && error.HasSubstr( "-1" ) >= 0 );

        // the serialisation settings of version 38 state another version than the package
        CHierarchyBuilder mismatch( 38 );
        mismatch.settingsVersion = 37;
        FillElements( mismatch );
        bytes.clear();
        ASSERT_TRUE( BuildHierarchyPackage( mismatch, 38, bytes ) );
        ASSERT_FALSE( ReadHierarchy( bytes, elements, error, version ) );
        ASSERT_TRUE( error.HasSubstr( "37" ) >= 0 && error.HasSubstr( "38" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigHierarchy reader: a hierarchy of zero length and truncations of the bytes of each layout are refused without a result" )
    try
    {
        const Int32 versions[ 4 ] = { 21, 30, 32, 38 };
        for ( UInt32 v=0; v<4; ++v )
        {
            CHierarchyBuilder builder( versions[ v ] );
            FillElements( builder );
            builder.isCompact = ( 38 == versions[ v ] );
            GUCEF::vector< UInt8 > full;
            ASSERT_TRUE( BuildHierarchyPackage( builder, versions[ v ], full ) );
            TElements elements;
            CORE::CString error;
            Int32 version = -1;
            ASSERT_TRUE( ReadHierarchy( full, elements, error, version ) && 6 == elements.size() );

            // the length of the body: build once without a cut to learn it
            CTestPackageWriter probeWriter( -8, 522, 1012 );
            CTestByteWriter probe;
            CHierarchyBuilder probeBuilder( versions[ v ] );
            FillElements( probeBuilder );
            probeBuilder.isCompact = ( 38 == versions[ v ] );
            probeBuilder.Build( probeWriter, probe );
            ASSERT_TRUE( probe.bytes.size() > 64 );
            // every length of the first and the last 48 bytes, about 200 lengths in between
            const Int64 total = (Int64) probe.bytes.size();
            const Int64 stride = total / 200 > 1 ? total / 200 : 1;
            for ( Int64 cut=0; cut<total; cut += ( cut < 48 || cut >= total - 48 ? 1 : stride ) )
            {
                GUCEF::vector< UInt8 > bytes;
                ASSERT_TRUE( BuildHierarchyPackage( builder, versions[ v ], bytes, cut ) );
                TElements partial;
                ASSERT_FALSE( ReadHierarchy( bytes, partial, error, version ) );
                ASSERT_TRUE( partial.empty() && !error.IsNULLOrEmpty() );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigHierarchy reader: counts that do not fit in the bytes that remain are refused: elements, parents, control limits, metadata" )
    try
    {
        const Int32 counts[ 3 ] = { 0x7FFFFFFF, 1000000, -1 };
        for ( UInt32 c=0; c<3; ++c )
        {
            for ( UInt32 place=0; place<4; ++place )
            {
                CHierarchyBuilder builder( 21 );
                FillElements( builder );
                if ( 0 == place ) builder.badElementCount = counts[ c ];
                if ( 1 == place ) builder.badParentCount = counts[ c ];
                if ( 2 == place ) builder.badLimitCount = counts[ c ];
                if ( 3 == place ) builder.badMetadataCount = counts[ c ];
                GUCEF::vector< UInt8 > bytes;
                ASSERT_TRUE( BuildHierarchyPackage( builder, 21, bytes ) );
                TElements elements;
                CORE::CString error;
                Int32 version = -1;
                ASSERT_FALSE( ReadHierarchy( bytes, elements, error, version ) );
                ASSERT_TRUE( elements.empty() && !error.IsNULLOrEmpty() );
            }
        }

        // the same bound in the layout with all keys first
        CHierarchyBuilder indirect( 32 );
        FillElements( indirect );
        indirect.badElementCount = 0x7FFFFFFF;
        GUCEF::vector< UInt8 > bytes;
        ASSERT_TRUE( BuildHierarchyPackage( indirect, 32, bytes ) );
        TElements elements;
        CORE::CString error;
        Int32 version = -1;
        ASSERT_FALSE( ReadHierarchy( bytes, elements, error, version ) );
        ASSERT_TRUE( error.HasSubstr( "hierarchy elements" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigHierarchy reader: an unknown element type, data of another element than its key, and bytes after the hierarchy are refused" )
    try
    {
        {
            CHierarchyBuilder builder( 32 );
            FillElements( builder );
            builder.badKeyType = "Banana";
            GUCEF::vector< UInt8 > bytes;
            ASSERT_TRUE( BuildHierarchyPackage( builder, 32, bytes ) );
            TElements elements;
            CORE::CString error;
            Int32 version = -1;
            ASSERT_FALSE( ReadHierarchy( bytes, elements, error, version ) );
            ASSERT_TRUE( elements.empty() && !error.IsNULLOrEmpty() );
        }
        {
            CHierarchyBuilder builder( 32 );
            FillElements( builder );
            builder.badStaticName = "somebody_else";
            GUCEF::vector< UInt8 > bytes;
            ASSERT_TRUE( BuildHierarchyPackage( builder, 32, bytes ) );
            TElements elements;
            CORE::CString error;
            Int32 version = -1;
            ASSERT_FALSE( ReadHierarchy( bytes, elements, error, version ) );
            ASSERT_TRUE( error.HasSubstr( "root_b" ) >= 0 && error.HasSubstr( "somebody_else" ) >= 0 );
        }
        {
            CHierarchyBuilder builder( 32 );
            FillElements( builder );
            builder.extraBytes = 12;
            GUCEF::vector< UInt8 > bytes;
            ASSERT_TRUE( BuildHierarchyPackage( builder, 32, bytes ) );
            TElements elements;
            CORE::CString error;
            Int32 version = -1;
            ASSERT_FALSE( ReadHierarchy( bytes, elements, error, version ) );
            ASSERT_TRUE( error.HasSubstr( "12 bytes after the hierarchy" ) >= 0 && elements.empty() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RigHierarchy reader: the hierarchy export of a Control Rig is the RigHierarchy export with the blueprint as outer, else any, else none" )
    try
    {
        CTestPackageWriter writer( -8, 522, 1012 );
        writer.packageName = "/Game/A/CR_Find";
        const Int32 scriptPackage = writer.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/ControlRig" );
        const Int32 blueprintClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "ControlRigBlueprint" );
        const Int32 hierarchyClass = writer.AddImport( "/Script/CoreUObject", "Class", scriptPackage, "RigHierarchy" );
        CTestByteWriter empty;
        const Int32 blueprint = writer.AddExport( blueprintClass, 0, "CR_Find", empty );
        writer.AddExport( hierarchyClass, 0, "LooseHierarchy", empty );
        writer.AddExport( hierarchyClass, blueprint, "RigHierarchy", empty );
        GUCEF::vector< UInt8 > bytes;
        writer.Build( bytes );
        CUnrealPackage package;
        ASSERT_TRUE( package.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "find" ) );
        ASSERT_TRUE( 2 == CUnrealRigHierarchyReader::FindHierarchyExport( package, 0 ) );
        ASSERT_TRUE( 1 == CUnrealRigHierarchyReader::FindHierarchyExport( package, 7 ) );

        CTestPackageWriter bare( -8, 522, 1012 );
        bare.packageName = "/Game/A/CR_Bare";
        const Int32 bareScript = bare.AddImport( "/Script/CoreUObject", "Package", 0, "/Script/ControlRig" );
        const Int32 bareClass = bare.AddImport( "/Script/CoreUObject", "Class", bareScript, "ControlRigBlueprint" );
        bare.AddExport( bareClass, 0, "CR_Bare", empty );
        bytes.clear();
        bare.Build( bytes );
        CUnrealPackage barePackage;
        ASSERT_TRUE( barePackage.OpenMemory( &bytes[ 0 ], (UInt32) bytes.size(), "bare" ) );
        ASSERT_TRUE( -1 == CUnrealRigHierarchyReader::FindHierarchyExport( barePackage, 0 ) );

        // an empty export is no hierarchy
        CUnrealRigHierarchyReader reader;
        TElements elements;
        ASSERT_FALSE( reader.Read( package, 2, elements ) );
        ASSERT_TRUE( elements.empty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*
 *  assetpluginUNREAL: Reads an IKRetargeter export into a retargeter document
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRETARGETERREADER_H
#include "assetpluginUNREAL_CUnrealRetargeterReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRETARGETERREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRETARGETERREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#include "assetpluginUNREAL_CUnrealExportPropertyCache.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPROPERTIES_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#include "assetpluginUNREAL_CUnrealTransformMath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALTRANSFORMMATH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#include "gucefANIMATION_CRetargeterDefinition.h"
#define GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#endif /* GUCEF_ANIMATION_CRETARGETERDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#include "gucefANIMATION_CFullBodyIkSolver.h"
#define GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#endif /* GUCEF_ANIMATION_CFULLBODYIKSOLVER_H ? */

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

namespace {

typedef ANIMATION::CRetargeterDefinition TRetargeter;

/** The enumerator of a value such as "ERetargetRotationMode::OneToOne" with the first letter in lower case: "oneToOne" */
CORE::CString
EnumToken( const CORE::CString& text, const char* fallback )
{GUCEF_TRACE;

    const char* raw = text.C_String();
    const char* colon = GUCEF_NULL == raw ? GUCEF_NULL : strrchr( raw, ':' );
    CORE::CString token( GUCEF_NULL == colon ? ( GUCEF_NULL == raw ? "" : raw ) : colon + 1 );
    if ( token.IsNULLOrEmpty() )
        return fallback;
    return token.SubstrToIndex( 1, true ).Lowercase() + token.SubstrFromRange( 1, token.Length() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
NameOrEmpty( const CORE::CString& name )
{GUCEF_TRACE;

    return "None" == name ? CORE::CString::Empty : name;
}

/*-------------------------------------------------------------------------*/

Float32
ReadFloat( const CUnrealObjectProperties& values, const CORE::CString& path, Float32 fallback )
{GUCEF_TRACE;

    return (Float32) values.GetDouble( path, fallback );
}

/*-------------------------------------------------------------------------*/

void
AddNumberList( CORE::CDataNode& node, const char* name, Float32 x, Float32 y, Float32 z )
{GUCEF_TRACE;

    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( x ) );
    list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( y ) );
    list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( z ) );
}

/*-------------------------------------------------------------------------*/

/** A vector struct as a list of three numbers: 'fallback' for each component the struct lacks, all of them when it is absent */
void
AddVector( const CUnrealObjectProperties& values, const CORE::CString& path, CORE::CDataNode& node, const char* name, Float32 fallback )
{GUCEF_TRACE;

    AddNumberList( node, name, (Float32) values.GetComponent( path, "x", fallback ),
                               (Float32) values.GetComponent( path, "y", fallback ),
                               (Float32) values.GetComponent( path, "z", fallback ) );
}

/*-------------------------------------------------------------------------*/

/** A rotator struct as euler angles in degrees of the order of CFullBodyIkSolver, as a list of three numbers */
void
AddRotator( const CUnrealObjectProperties& values, const CORE::CString& path, CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    Float64 quat[ 4 ];
    CUnrealTransformMath::ReadRotatorAsQuat( values, path, quat );
    Float32 x = 0.0f, y = 0.0f, z = 0.0f;
    ANIMATION::CFullBodyIkSolver::ToEulerDegrees( MATH::TFloat32Quaternion::FromXYZW( (Float32) quat[ 0 ], (Float32) quat[ 1 ], (Float32) quat[ 2 ], (Float32) quat[ 3 ] ), x, y, z );
    AddNumberList( node, name, x, y, z );
}

/*-------------------------------------------------------------------------*/

/** "EBasicAxis::NegY" as "-y" */
CORE::CString
AxisToken( const CORE::CString& text, const char* fallback )
{GUCEF_TRACE;

    const CORE::CString token = EnumToken( text, fallback );
    const char* raw = token.C_String();
    if ( 4 == token.Length() && 0 == strncmp( raw, "neg", 3 ) )
    {
        const char axis[ 2 ] = { raw[ 3 ] >= 'A' && raw[ 3 ] <= 'Z' ? (char) ( raw[ 3 ] - 'A' + 'a' ) : raw[ 3 ], '\0' };
        return CORE::CString( "-" ) + axis;
    }
    return token.Lowercase();
}

/*-------------------------------------------------------------------------*/

/** The first existing of two paths below a prefix: the members were renamed between releases */
CORE::CString
EitherPath( const CUnrealObjectProperties& values, const CORE::CString& prefix, const char* first, const char* second )
{GUCEF_TRACE;

    return values.Has( prefix + first ) ? prefix + first : prefix + second;
}

/*-------------------------------------------------------------------------*/

/** The path of the settings: below "Settings/" when the object or struct has that member, else the prefix itself */
CORE::CString
SettingsPrefix( const CUnrealObjectProperties& values, const CORE::CString& prefix )
{GUCEF_TRACE;

    return values.Has( prefix + "Settings" ) ? prefix + "Settings/" : prefix;
}

/*-------------------------------------------------------------------------*/
/*  The chain entries of the operations                                    */
/*-------------------------------------------------------------------------*/

/** The names of the members of a chain setting: the first releases kept them in one flat object, the later ones in groups */
class SChainKeys
{
    public:

    const char* fkEnable;
    const char* ikEnable;
    const char* speedEnable;
    const char* speedThreshold;
    const char* stiffness;
    const char* damping;
};

const SChainKeys FlatKeys = { "CopyPoseUsingFK", "DriveIKGoal", "bUseSpeedCurveToPlantIK", "VelocityThreshold", "UnplantStiffness", "UnplantCriticalDamping" };
const SChainKeys GroupedKeys = { "EnableFK", "EnableIK", "EnableSpeedPlanting", "SpeedThreshold", "UnplantStiffness", "UnplantCriticalDamping" };

/*-------------------------------------------------------------------------*/

void
ReadFkChain( const CUnrealObjectProperties& values, const CORE::CString& prefix, const char* enableKey, const CORE::CString& targetChain, CORE::CDataNode& chains )
{GUCEF_TRACE;

    CORE::CDataNode* chain = chains.AddChild( "chain", GUCEF_DATATYPE_OBJECT );
    chain->SetAttribute( "targetChain", targetChain );
    chain->SetAttribute( "enableFK", values.GetBool( prefix + enableKey, true ) );
    chain->SetAttribute( "rotationMode", EnumToken( values.GetString( prefix + "RotationMode" ), "interpolated" ) );
    chain->SetAttribute( "rotationAlpha", ReadFloat( values, prefix + "RotationAlpha", 1.0f ) );
    chain->SetAttribute( "translationMode", EnumToken( values.GetString( prefix + "TranslationMode" ), "none" ) );
    chain->SetAttribute( "translationAlpha", ReadFloat( values, prefix + "TranslationAlpha", 1.0f ) );
}

/*-------------------------------------------------------------------------*/

void
ReadIkChain( const CUnrealObjectProperties& values, const CORE::CString& prefix, const char* enableKey, const CORE::CString& targetChain, CORE::CDataNode& chains )
{GUCEF_TRACE;

    CORE::CDataNode* chain = chains.AddChild( "chain", GUCEF_DATATYPE_OBJECT );
    chain->SetAttribute( "targetChain", targetChain );
    chain->SetAttribute( "enableIK", values.GetBool( prefix + enableKey, true ) );
    chain->SetAttribute( "blendToSource", ReadFloat( values, prefix + "BlendToSource", 0.0f ) );
    chain->SetAttribute( "blendToSourceTranslation", ReadFloat( values, prefix + "BlendToSourceTranslation", 1.0f ) );
    chain->SetAttribute( "blendToSourceRotation", ReadFloat( values, prefix + "BlendToSourceRotation", 0.0f ) );
    AddVector( values, prefix + "BlendToSourceWeights", *chain, "blendToSourceWeights", 1.0f );
    AddVector( values, prefix + "StaticOffset", *chain, "staticOffset", 0.0f );
    AddVector( values, prefix + "StaticLocalOffset", *chain, "staticLocalOffset", 0.0f );
    AddRotator( values, prefix + "StaticRotationOffset", *chain, "staticRotationOffset" );
    chain->SetAttribute( "scaleVertical", ReadFloat( values, prefix + "ScaleVertical", 1.0f ) );
    chain->SetAttribute( "extension", ReadFloat( values, prefix + "Extension", 1.0f ) );
}

/*-------------------------------------------------------------------------*/

void
ReadPoleChain( const CUnrealObjectProperties& values, const CORE::CString& prefix, const CORE::CString& targetChain, CORE::CDataNode& chains )
{GUCEF_TRACE;

    CORE::CDataNode* chain = chains.AddChild( "chain", GUCEF_DATATYPE_OBJECT );
    chain->SetAttribute( "targetChain", targetChain );
    chain->SetAttribute( "enabled", values.GetBool( prefix + "bEnabled", true ) );
    chain->SetAttribute( "alignAlpha", ReadFloat( values, prefix + "AlignAlpha", 1.0f ) );
    chain->SetAttribute( "staticAngularOffset", ReadFloat( values, prefix + "StaticAngularOffset", 0.0f ) );
    chain->SetAttribute( "maintainOffset", values.GetBool( prefix + "MaintainOffset", false ) );
}

/*-------------------------------------------------------------------------*/
/*  The operations                                                         */
/*-------------------------------------------------------------------------*/

/** The root settings (the pelvis motion): the members of the object of 5.1 to 5.5 or of the settings struct of 5.6 */
void
ReadPelvisSettings( const CUnrealObjectProperties& values, const CORE::CString& prefix, CORE::CDataNode& settings )
{GUCEF_TRACE;

    const CORE::CString source = NameOrEmpty( values.GetString( prefix + "SourcePelvisBone/BoneName" ) );
    const CORE::CString target = NameOrEmpty( values.GetString( prefix + "TargetPelvisBone/BoneName" ) );
    if ( !source.IsNULLOrEmpty() )
        settings.SetAttribute( "sourcePelvisBone", source );
    if ( !target.IsNULLOrEmpty() )
        settings.SetAttribute( "targetPelvisBone", target );
    settings.SetAttribute( "rotationAlpha", ReadFloat( values, prefix + "RotationAlpha", 1.0f ) );
    AddRotator( values, prefix + "RotationOffset", settings, "rotationOffset" );
    settings.SetAttribute( "translationAlpha", ReadFloat( values, prefix + "TranslationAlpha", 1.0f ) );
    AddVector( values, prefix + "TranslationOffset", settings, "translationOffset", 0.0f );
    settings.SetAttribute( "blendToSourceTranslation", ReadFloat( values, EitherPath( values, prefix, "BlendToSourceTranslation", "BlendToSource" ), 0.0f ) );
    AddVector( values, EitherPath( values, prefix, "BlendToSourceTranslationWeights", "BlendToSourceWeights" ), settings, "blendToSourceTranslationWeights", 1.0f );
    settings.SetAttribute( "scaleHorizontal", ReadFloat( values, prefix + "ScaleHorizontal", 1.0f ) );
    settings.SetAttribute( "scaleVertical", ReadFloat( values, prefix + "ScaleVertical", 1.0f ) );
    settings.SetAttribute( "affectIKHorizontal", ReadFloat( values, prefix + "AffectIKHorizontal", 1.0f ) );
    settings.SetAttribute( "affectIKVertical", ReadFloat( values, prefix + "AffectIKVertical", 0.0f ) );
}

/*-------------------------------------------------------------------------*/

void
ReadStrideSettings( const CUnrealObjectProperties& values, const CORE::CString& prefix, CORE::CDataNode& settings )
{GUCEF_TRACE;

    settings.SetAttribute( "directionSource", EnumToken( values.GetString( prefix + "DirectionSource" ), "goals" ) );
    settings.SetAttribute( "forwardDirection", AxisToken( values.GetString( prefix + "ForwardDirection" ), "y" ) );
    const CORE::CString directionChain = NameOrEmpty( values.GetString( prefix + "DirectionChain" ) );
    if ( !directionChain.IsNULLOrEmpty() )
        settings.SetAttribute( "directionChain", directionChain );
    settings.SetAttribute( "warpForwards", ReadFloat( values, prefix + "WarpForwards", 1.0f ) );
    settings.SetAttribute( "sidewaysOffset", ReadFloat( values, prefix + "SidewaysOffset", 0.0f ) );
    settings.SetAttribute( "warpSplay", ReadFloat( values, prefix + "WarpSplay", 1.0f ) );
}

/*-------------------------------------------------------------------------*/

TRetargeter::SOp
MakeOp( const char* type, const char* name, const char* parent, bool enabled )
{GUCEF_TRACE;

    TRetargeter::SOp op;
    op.type = type;
    op.name = name;
    op.parent = parent;
    op.enabled = enabled;
    op.settings.SetNodeType( GUCEF_DATATYPE_OBJECT );
    return op;
}

/*-------------------------------------------------------------------------*/

/** A prefix that no property has: the readers of the settings then give the defaults */
const char* const NoMembers = "NoMembers/";

const char* const NamePelvis = "Pelvis Motion";
const char* const NameFk = "Retarget FK Chains";
const char* const NameIk = "Retarget IK Goals";
const char* const NameStride = "Stride Warp IK Goals";
const char* const NameSpeed = "Speed Plant IK Goals";
const char* const NameRunIk = "Run IK Rig";
const char* const NamePole = "Pole Vector Alignment";

/*-------------------------------------------------------------------------*/

/** The data of one target chain in the retargeters of 5.0 to 5.5: the object that holds its settings */
class SChainObject
{
    public:

    CORE::CString sourceChain;
    CORE::CString targetChain;
    const CORE::CDataNode* root;
    bool grouped;                   /**< the settings sit in the groups FK, IK and SpeedPlanting below "Settings" */
};

typedef GUCEF::vector< SChainObject > TChainObjectVector;

/*-------------------------------------------------------------------------*/

/** The numbers of the speed planting of a chain that a single operation holds: the first chain that plants gives them */
class SSpeedValues
{
    public:

    Float32 threshold;
    Float32 stiffness;
    Float32 damping;
    bool taken;
    bool differs;
};

}

/*-------------------------------------------------------------------------*/

CUnrealRetargeterReader::CUnrealRetargeterReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/** The object an object property at the path points to: its properties, NULL for no object */
static const CORE::CDataNode*
ResolveObject( CUnrealPackage& package, CUnrealExportPropertyCache& cache, const CUnrealObjectProperties& values, const CORE::CString& path )
{GUCEF_TRACE;

    if ( !values.Has( path ) )
        return GUCEF_NULL;
    const Int32 index = values.GetInt32( path, 0 );
    if ( index <= 0 )
        return GUCEF_NULL;
    const CUnrealPackageIndex packageIndex( index );
    if ( packageIndex.ToExportIndex() >= package.GetExports().size() )
        return GUCEF_NULL;
    return cache.Get( package, (Int32) packageIndex.ToExportIndex() );
}

/*-------------------------------------------------------------------------*/

/** The retarget pose that is current: its name, the root translation offset and the rotation offsets per bone */
static void
ReadPose( const CUnrealObjectProperties& values, const CORE::CString& mapPath, const CORE::CString& currentName, TRetargeter::SPose& pose, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    pose = TRetargeter::SPose();
    const CORE::CString wanted = NameOrEmpty( currentName ).IsNULLOrEmpty() ? CORE::CString( "Default Pose" ) : currentName;
    pose.name = wanted;
    const UInt32 count = values.GetCount( mapPath );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString at = mapPath + "/" + CORE::UInt32ToString( i );
        if ( values.GetString( at + "/key" ) != wanted )
            continue;
        const CORE::CString valuePath = at + "/value";
        pose.rootTranslationOffset = MATH::TFloat32Vector3D( (Float32) values.GetComponent( valuePath + "/RootTranslationOffset", "x", 0.0 ),
                                                              (Float32) values.GetComponent( valuePath + "/RootTranslationOffset", "y", 0.0 ),
                                                              (Float32) values.GetComponent( valuePath + "/RootTranslationOffset", "z", 0.0 ) );
        const CORE::CString offsets = valuePath + "/BoneRotationOffsets";
        const CORE::CDataNode* offsetsNode = values.Find( offsets );
        if ( GUCEF_NULL != offsetsNode && offsetsNode->GetAttributeValue( "unread" ).AsBool( false, true ) )
            notes.push_back( "the bone rotation offsets of the retarget pose " + wanted + " could not be read and are left out" );
        const UInt32 offsetCount = values.GetCount( offsets );
        for ( UInt32 o=0; o<offsetCount; ++o )
        {
            const CORE::CString entry = offsets + "/" + CORE::UInt32ToString( o );
            const CORE::CString bone = values.GetString( entry + "/key" );
            if ( bone.IsNULLOrEmpty() )
                continue;
            pose.boneRotationOffsets[ bone ] = MATH::TFloat32Quaternion::FromXYZW( (Float32) values.GetComponent( entry + "/value", "x", 0.0 ),
                                                                                    (Float32) values.GetComponent( entry + "/value", "y", 0.0 ),
                                                                                    (Float32) values.GetComponent( entry + "/value", "z", 0.0 ),
                                                                                    (Float32) values.GetComponent( entry + "/value", "w", 1.0 ) );
        }
        return;
    }
    if ( wanted != "Default Pose" )
        notes.push_back( "the retarget pose " + wanted + " is not stored: the default pose is used" );
}

/*-------------------------------------------------------------------------*/

/** The chain objects of the retargeters of 5.0 to 5.5: the objects of ChainSettings with their source and target chain names */
static void
ReadChainObjects( CUnrealPackage& package, CUnrealExportPropertyCache& cache, const CUnrealObjectProperties& values, TChainObjectVector& chains, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const UInt32 count = values.GetCount( "ChainSettings" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CDataNode* node = ResolveObject( package, cache, values, "ChainSettings/" + CORE::UInt32ToString( i ) );
        if ( GUCEF_NULL == node )
        {
            notes.push_back( "chain settings " + CORE::UInt32ToString( i ) + " is not an object of this package and is left out" );
            continue;
        }
        const CUnrealObjectProperties chainValues( *node );
        SChainObject chain;
        chain.sourceChain = NameOrEmpty( chainValues.GetString( "SourceChain" ) );
        chain.targetChain = NameOrEmpty( chainValues.GetString( "TargetChain" ) );
        chain.root = node;
        chain.grouped = chainValues.Has( "Settings" );
        if ( chain.targetChain.IsNULLOrEmpty() )
            continue;
        chains.push_back( chain );
    }
}

/*-------------------------------------------------------------------------*/

/** One note for all target chains without a source chain */
static void
AddUnmappedNote( const CORE::CString::StringVector& unmapped, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    if ( unmapped.empty() )
        return;
    CORE::CString names;
    for ( size_t i=0; i<unmapped.size(); ++i )
    {
        if ( i > 0 )
            names += ", ";
        names += unmapped[ i ];
    }
    notes.push_back( "target chains without a source chain are not mapped (" + CORE::UInt32ToString( (UInt32) unmapped.size() ) + "): " + names );
}

/*-------------------------------------------------------------------------*/

/** The operations of the retargeters of 5.0 to 5.5 in the order of the operation stack of 5.6 */
static void
BuildOpsFromChains( CUnrealPackage& package, CUnrealExportPropertyCache& cache, const CUnrealObjectProperties& values, const TChainObjectVector& chains, TRetargeter& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    // the switches of the retargeter: the root, the FK chains and the IK chains
    bool enableRoot = values.GetBool( "bRetargetRoot", true );
    bool enableFk = values.GetBool( "bRetargetFK", true );
    bool enableIk = values.GetBool( "bRetargetIK", true );
    bool warping = false;
    CORE::CString globalPrefix;
    const CORE::CDataNode* globalNode = ResolveObject( package, cache, values, "GlobalSettings" );
    CUnrealObjectProperties globalValues( GUCEF_NULL == globalNode ? *values.Find( CORE::CString::Empty ) : *globalNode );
    if ( GUCEF_NULL != globalNode )
    {
        globalPrefix = SettingsPrefix( globalValues, CORE::CString::Empty );
        enableRoot = globalValues.GetBool( globalPrefix + "bEnableRoot", true );
        enableFk = globalValues.GetBool( globalPrefix + "bEnableFK", true );
        enableIk = globalValues.GetBool( globalPrefix + "bEnableIK", true );
        warping = globalValues.GetBool( globalPrefix + "bWarping", false );
    }

    // the pelvis motion from the root settings
    TRetargeter::SOp pelvis = MakeOp( TRetargeter::TypePelvisMotion, NamePelvis, "", enableRoot );
    const CORE::CDataNode* rootNode = ResolveObject( package, cache, values, "RootSettings" );
    if ( GUCEF_NULL != rootNode )
    {
        const CUnrealObjectProperties rootValues( *rootNode );
        ReadPelvisSettings( rootValues, SettingsPrefix( rootValues, CORE::CString::Empty ), pelvis.settings );
    }
    else
        ReadPelvisSettings( values, NoMembers, pelvis.settings );
    out.ops.push_back( pelvis );

    // the FK chains
    TRetargeter::SOp fk = MakeOp( TRetargeter::TypeFkChains, NameFk, "", enableFk );
    CORE::CDataNode* fkChains = fk.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
    TRetargeter::SOp ik = MakeOp( TRetargeter::TypeIkChains, NameIk, NameRunIk, enableIk );
    CORE::CDataNode* ikChains = ik.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
    TRetargeter::SOp stride = MakeOp( TRetargeter::TypeStrideWarping, NameStride, NameRunIk, warping );
    CORE::CDataNode* strideChains = stride.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
    TRetargeter::SOp speed = MakeOp( TRetargeter::TypeSpeedPlanting, NameSpeed, NameRunIk, enableIk );
    CORE::CDataNode* speedChains = speed.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
    TRetargeter::SOp pole = MakeOp( TRetargeter::TypeAlignPoleVector, NamePole, "", enableFk );
    CORE::CDataNode* poleChains = pole.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
    SSpeedValues speedValues;
    speedValues.threshold = 15.0f;
    speedValues.stiffness = 250.0f;
    speedValues.damping = 1.0f;
    speedValues.taken = false;
    speedValues.differs = false;

    for ( size_t c=0; c<chains.size(); ++c )
    {
        const CUnrealObjectProperties chainValues( *chains[ c ].root );
        const SChainKeys& keys = chains[ c ].grouped ? GroupedKeys : FlatKeys;
        const CORE::CString fkPrefix = chains[ c ].grouped ? "Settings/FK/" : "";
        const CORE::CString ikPrefix = chains[ c ].grouped ? "Settings/IK/" : "";
        const CORE::CString speedPrefix = chains[ c ].grouped ? "Settings/SpeedPlanting/" : "";
        const CORE::CString& target = chains[ c ].targetChain;

        ReadFkChain( chainValues, fkPrefix, keys.fkEnable, target, *fkChains );
        ReadIkChain( chainValues, ikPrefix, keys.ikEnable, target, *ikChains );
        if ( chains[ c ].grouped )
        {
            // the pole vector matching of the FK settings is an operation of its own, the warping flag of the IK settings a chain of the stride warping
            const Float32 matching = ReadFloat( chainValues, fkPrefix + "PoleVectorMatching", 0.0f );
            if ( matching > 0.0f )
            {
                CORE::CDataNode* poleChain = poleChains->AddChild( "chain", GUCEF_DATATYPE_OBJECT );
                poleChain->SetAttribute( "targetChain", target );
                poleChain->SetAttribute( "enabled", true );
                poleChain->SetAttribute( "alignAlpha", matching );
                poleChain->SetAttribute( "staticAngularOffset", ReadFloat( chainValues, fkPrefix + "PoleVectorOffset", 0.0f ) );
                poleChain->SetAttribute( "maintainOffset", chainValues.GetBool( fkPrefix + "bMaintainPoleVectorOffset", false ) );
            }
            CORE::CDataNode* strideChain = strideChains->AddChild( "chain", GUCEF_DATATYPE_OBJECT );
            strideChain->SetAttribute( "targetChain", target );
            strideChain->SetAttribute( "enabled", chainValues.GetBool( ikPrefix + "bAffectedByIKWarping", true ) );
        }
        if ( chainValues.GetBool( speedPrefix + keys.speedEnable, false ) )
        {
            CORE::CDataNode* speedChain = speedChains->AddChild( "chain", GUCEF_DATATYPE_OBJECT );
            speedChain->SetAttribute( "targetChain", target );
            speedChain->SetAttribute( "speedCurveName", NameOrEmpty( chainValues.GetString( speedPrefix + "SpeedCurveName" ) ) );
            const Float32 threshold = ReadFloat( chainValues, speedPrefix + keys.speedThreshold, 15.0f );
            const Float32 stiffness = ReadFloat( chainValues, speedPrefix + keys.stiffness, 250.0f );
            const Float32 damping = ReadFloat( chainValues, speedPrefix + keys.damping, 1.0f );
            if ( !speedValues.taken )
            {
                speedValues.threshold = threshold;
                speedValues.stiffness = stiffness;
                speedValues.damping = damping;
                speedValues.taken = true;
            }
            else
            if ( threshold != speedValues.threshold || stiffness != speedValues.stiffness || damping != speedValues.damping )
                speedValues.differs = true;
        }
    }

    // the global settings of the stride warping
    if ( GUCEF_NULL != globalNode )
        ReadStrideSettings( globalValues, globalPrefix, stride.settings );
    else
        ReadStrideSettings( values, NoMembers, stride.settings );
    speed.settings.SetAttribute( "speedThreshold", speedValues.threshold );
    speed.settings.SetAttribute( "stiffness", speedValues.stiffness );
    speed.settings.SetAttribute( "criticalDamping", speedValues.damping );
    if ( speedValues.differs )
        notes.push_back( "the chains plant with different speed thresholds or stiffnesses: the values of the first planting chain apply to all" );
    if ( !speedValues.taken )
        speed.enabled = false;
    if ( 0 == poleChains->GetNrOfDirectChildNodes() )
        pole.enabled = false;

    TRetargeter::SOp runIk = MakeOp( TRetargeter::TypeRunIkRig, NameRunIk, "", enableIk );
    runIk.settings.AddChild( "excludedGoals", GUCEF_DATATYPE_ARRAY );

    out.ops.push_back( fk );
    out.ops.push_back( ik );
    out.ops.push_back( stride );
    out.ops.push_back( speed );
    out.ops.push_back( runIk );
    out.ops.push_back( pole );

    CORE::CString::StringVector unmapped;
    for ( size_t c=0; c<chains.size(); ++c )
    {
        if ( chains[ c ].sourceChain.IsNULLOrEmpty() )
        {
            unmapped.push_back( chains[ c ].targetChain );
            continue;
        }
        TRetargeter::SChainPair pair;
        pair.source = chains[ c ].sourceChain;
        pair.target = chains[ c ].targetChain;
        out.chainMap.push_back( pair );
    }
    AddUnmappedNote( unmapped, notes );
}

/*-------------------------------------------------------------------------*/

/** The pin bones operations of the operation stack of 5.4 and 5.5 (objects in OpStack) */
static void
ReadOpStack( CUnrealPackage& package, CUnrealExportPropertyCache& cache, const CUnrealObjectProperties& values, TRetargeter& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const CORE::CDataNode* stackNode = ResolveObject( package, cache, values, "OpStack" );
    if ( GUCEF_NULL == stackNode )
        return;
    const CUnrealObjectProperties stack( *stackNode );
    const CUnrealPackage::TExportVector& exports = package.GetExports();
    const UInt32 count = stack.GetCount( "RetargetOps" );
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString at = "RetargetOps/" + CORE::UInt32ToString( i );
        const Int32 index = stack.GetInt32( at, 0 );
        const CORE::CDataNode* opNode = ResolveObject( package, cache, stack, at );
        if ( GUCEF_NULL == opNode || index <= 0 )
        {
            notes.push_back( "operation " + CORE::UInt32ToString( i ) + " of the operation stack is not an object of this package and is left out" );
            continue;
        }
        const CUnrealPackageIndex packageIndex( index );
        const CUnrealObjectExport& object = exports[ packageIndex.ToExportIndex() ];
        const CORE::CString className = package.GetClassName( object );
        const CUnrealObjectProperties opValues( *opNode );
        const bool enabled = opValues.GetBool( "bIsEnabled", true );
        if ( className.HasSubstr( "PinBone" ) >= 0 )
        {
            TRetargeter::SOp op = MakeOp( TRetargeter::TypePinBones, object.objectName.C_String(), "", enabled );
            op.settings.SetAttribute( "pinTo", EnumToken( opValues.GetString( "PinTo" ), "target" ) );
            op.settings.SetAttribute( "maintainOffset", opValues.GetBool( "bMaintainOffset", false ) );
            CORE::CDataNode* bones = op.settings.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
            const UInt32 pinCount = opValues.GetCount( "BonesToPin" );
            for ( UInt32 p=0; p<pinCount; ++p )
            {
                const CORE::CString pin = "BonesToPin/" + CORE::UInt32ToString( p ) + "/";
                CORE::CDataNode* bone = bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
                bone->SetAttribute( "bone", NameOrEmpty( opValues.GetString( pin + "BoneToPin" ) ) );
                bone->SetAttribute( "pinToBone", NameOrEmpty( opValues.GetString( pin + "BoneToPinTo" ) ) );
            }
            out.ops.push_back( op );
        }
        else
        {
            TRetargeter::SOp op = MakeOp( className.C_String(), object.objectName.C_String(), "", enabled );
            out.ops.push_back( op );
            notes.push_back( "operation " + object.objectName + " of class " + className + " is kept without its settings: the class is not converted" );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The operations of 5.6: the instanced structs of RetargetOps, and the chain map of the first operation that carries one */
static void
ReadOpStructs( const CUnrealObjectProperties& values, TRetargeter& out, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const UInt32 count = values.GetCount( "RetargetOps" );
    bool haveMap = false;
    CORE::CString::StringVector unmapped;
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString at = "RetargetOps/" + CORE::UInt32ToString( i );
        const CORE::CDataNode* node = values.Find( at );
        const CORE::CString structName = GUCEF_NULL == node ? CORE::CString::Empty : node->GetAttributeValue( "struct" ).AsString( CORE::CString::Empty, true );
        if ( structName.IsNULLOrEmpty() )
        {
            notes.push_back( "operation " + CORE::UInt32ToString( i ) + " is empty and is left out" );
            continue;
        }
        const bool enabled = values.GetBool( at + "/bIsEnabled", true );
        const CORE::CString opName = values.GetString( at + "/Name" );
        const CORE::CString parent = NameOrEmpty( values.GetString( at + "/ParentOpName" ) );
        const CORE::CString settings = at + "/Settings/";

        CORE::CString type;
        if ( structName.HasSubstr( "PelvisMotion" ) >= 0 ) type = TRetargeter::TypePelvisMotion;
        else if ( structName.HasSubstr( "FKChains" ) >= 0 ) type = TRetargeter::TypeFkChains;
        else if ( structName.HasSubstr( "IKChains" ) >= 0 ) type = TRetargeter::TypeIkChains;
        else if ( structName.HasSubstr( "StrideWarping" ) >= 0 ) type = TRetargeter::TypeStrideWarping;
        else if ( structName.HasSubstr( "SpeedPlanting" ) >= 0 ) type = TRetargeter::TypeSpeedPlanting;
        else if ( structName.HasSubstr( "RunIKRig" ) >= 0 ) type = TRetargeter::TypeRunIkRig;
        else if ( structName.HasSubstr( "AlignPoleVector" ) >= 0 ) type = TRetargeter::TypeAlignPoleVector;
        else if ( structName.HasSubstr( "PinBone" ) >= 0 ) type = TRetargeter::TypePinBones;
        else type = structName;

        TRetargeter::SOp op = MakeOp( type.C_String(), opName.C_String(), parent.C_String(), enabled );
        if ( TRetargeter::TypePelvisMotion == type )
        {
            ReadPelvisSettings( values, settings, op.settings );
        }
        else
        if ( TRetargeter::TypeFkChains == type )
        {
            CORE::CDataNode* chains = op.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
            const UInt32 chainCount = values.GetCount( settings + "ChainsToRetarget" );
            for ( UInt32 c=0; c<chainCount; ++c )
            {
                const CORE::CString chainAt = settings + "ChainsToRetarget/" + CORE::UInt32ToString( c ) + "/";
                ReadFkChain( values, chainAt, "EnableFK", NameOrEmpty( values.GetString( chainAt + "TargetChainName" ) ), *chains );
            }
        }
        else
        if ( TRetargeter::TypeIkChains == type )
        {
            CORE::CDataNode* chains = op.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
            const UInt32 chainCount = values.GetCount( settings + "ChainsToRetarget" );
            for ( UInt32 c=0; c<chainCount; ++c )
            {
                const CORE::CString chainAt = settings + "ChainsToRetarget/" + CORE::UInt32ToString( c ) + "/";
                ReadIkChain( values, chainAt, "EnableIK", NameOrEmpty( values.GetString( chainAt + "TargetChainName" ) ), *chains );
            }
        }
        else
        if ( TRetargeter::TypeStrideWarping == type )
        {
            CORE::CDataNode* chains = op.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
            const UInt32 chainCount = values.GetCount( settings + "ChainSettings" );
            for ( UInt32 c=0; c<chainCount; ++c )
            {
                const CORE::CString chainAt = settings + "ChainSettings/" + CORE::UInt32ToString( c ) + "/";
                CORE::CDataNode* chain = chains->AddChild( "chain", GUCEF_DATATYPE_OBJECT );
                chain->SetAttribute( "targetChain", NameOrEmpty( values.GetString( chainAt + "TargetChainName" ) ) );
                chain->SetAttribute( "enabled", values.GetBool( chainAt + "EnableStrideWarping", true ) );
            }
            ReadStrideSettings( values, settings, op.settings );
        }
        else
        if ( TRetargeter::TypeSpeedPlanting == type )
        {
            CORE::CDataNode* chains = op.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
            const UInt32 chainCount = values.GetCount( settings + "ChainsToSpeedPlant" );
            for ( UInt32 c=0; c<chainCount; ++c )
            {
                const CORE::CString chainAt = settings + "ChainsToSpeedPlant/" + CORE::UInt32ToString( c ) + "/";
                CORE::CDataNode* chain = chains->AddChild( "chain", GUCEF_DATATYPE_OBJECT );
                chain->SetAttribute( "targetChain", NameOrEmpty( values.GetString( chainAt + "TargetChainName" ) ) );
                chain->SetAttribute( "speedCurveName", NameOrEmpty( values.GetString( chainAt + "SpeedCurveName" ) ) );
            }
            op.settings.SetAttribute( "speedThreshold", ReadFloat( values, settings + "SpeedThreshold", 15.0f ) );
            op.settings.SetAttribute( "stiffness", ReadFloat( values, settings + "Stiffness", 250.0f ) );
            op.settings.SetAttribute( "criticalDamping", ReadFloat( values, settings + "CriticalDamping", 1.0f ) );
        }
        else
        if ( TRetargeter::TypeRunIkRig == type )
        {
            CORE::CDataNode* excluded = op.settings.AddChild( "excludedGoals", GUCEF_DATATYPE_ARRAY );
            const UInt32 goalCount = values.GetCount( settings + "ExcludedGoals" );
            for ( UInt32 g=0; g<goalCount; ++g )
                excluded->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( values.GetString( settings + "ExcludedGoals/" + CORE::UInt32ToString( g ) ) ) );
        }
        else
        if ( TRetargeter::TypeAlignPoleVector == type )
        {
            CORE::CDataNode* chains = op.settings.AddChild( "chains", GUCEF_DATATYPE_ARRAY );
            const UInt32 chainCount = values.GetCount( settings + "ChainsToAlign" );
            for ( UInt32 c=0; c<chainCount; ++c )
            {
                const CORE::CString chainAt = settings + "ChainsToAlign/" + CORE::UInt32ToString( c ) + "/";
                ReadPoleChain( values, chainAt, NameOrEmpty( values.GetString( chainAt + "TargetChainName" ) ), *chains );
            }
        }
        else
        if ( TRetargeter::TypePinBones == type )
        {
            op.settings.SetAttribute( "pinTo", EnumToken( values.GetString( settings + "PinTo" ), "target" ) );
            op.settings.SetAttribute( "maintainOffset", values.GetBool( settings + "bMaintainOffset", false ) );
            CORE::CDataNode* bones = op.settings.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
            const UInt32 pinCount = values.GetCount( settings + "BonesToPin" );
            for ( UInt32 p=0; p<pinCount; ++p )
            {
                const CORE::CString pin = settings + "BonesToPin/" + CORE::UInt32ToString( p ) + "/";
                CORE::CDataNode* bone = bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
                bone->SetAttribute( "bone", NameOrEmpty( values.GetString( pin + "BoneToPin" ) ) );
                bone->SetAttribute( "pinToBone", NameOrEmpty( values.GetString( pin + "BoneToPinTo" ) ) );
            }
        }
        else
            notes.push_back( "operation " + opName + " of struct " + structName + " is kept without its settings: the struct is not converted" );
        out.ops.push_back( op );

        // the chain map belongs to the operations that carry one
        if ( !haveMap && values.Has( at + "/ChainMapping/ChainMap" ) )
        {
            const UInt32 mapCount = values.GetCount( at + "/ChainMapping/ChainMap" );
            for ( UInt32 m=0; m<mapCount; ++m )
            {
                const CORE::CString pairAt = at + "/ChainMapping/ChainMap/" + CORE::UInt32ToString( m ) + "/";
                TRetargeter::SChainPair pair;
                pair.source = NameOrEmpty( values.GetString( pairAt + "SourceChainName" ) );
                pair.target = NameOrEmpty( values.GetString( pairAt + "TargetChainName" ) );
                if ( pair.target.IsNULLOrEmpty() )
                    continue;
                if ( pair.source.IsNULLOrEmpty() )
                {
                    unmapped.push_back( pair.target );
                    continue;
                }
                out.chainMap.push_back( pair );
            }
            haveMap = true;
        }
    }
    AddUnmappedNote( unmapped, notes );
}

/*-------------------------------------------------------------------------*/

/** The path of the IK rig at an object or soft object property: the object path with the package name and the object name */
static CORE::CString
ReadRigPath( const CUnrealObjectProperties& values, const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString text = values.GetString( path );
    return "None" == text ? CORE::CString::Empty : text;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealRetargeterReader::Read( CUnrealPackage& package, UInt32 exportIndex, ASSETCONVERTER::CAssetRigDocument& out )
{GUCEF_TRACE;

    m_notes.clear();
    m_error = CORE::CString();
    out = ASSETCONVERTER::CAssetRigDocument();

    const CUnrealPackage::TExportVector& exports = package.GetExports();
    if ( exportIndex >= exports.size() )
    {
        m_error = "The export " + CORE::UInt32ToString( exportIndex ) + " does not exist";
        return false;
    }
    CUnrealExportPropertyCache cache;
    const CORE::CDataNode* root = cache.Get( package, (Int32) exportIndex );
    if ( GUCEF_NULL == root )
    {
        m_error = cache.GetError();
        return false;
    }
    const CUnrealObjectProperties values( *root );

    TRetargeter retargeter;
    retargeter.sourceIkRig = ReadRigPath( values, "SourceIKRigAsset" );
    retargeter.targetIkRig = ReadRigPath( values, "TargetIKRigAsset" );

    // the form of the file: the retarget poses and the operations differ between the releases
    CORE::CString form;
    if ( values.Has( "RetargetOps" ) )
        form = "F4";
    else
    if ( values.Has( "OpStack" ) )
        form = "F3";
    else
    if ( values.Has( "SourceRetargetPoses" ) || values.Has( "TargetRetargetPoses" ) || values.Has( "RootSettings" ) || values.Has( "GlobalSettings" ) || values.Has( "CurrentSourceRetargetPose" ) || values.Has( "CurrentTargetRetargetPose" ) )
        form = "F2";
    else
        form = values.Has( "RetargetPoses" ) || values.Has( "CurrentRetargetPose" ) ? "F1" : "F2";

    if ( "F1" == form )
    {
        ReadPose( values, "RetargetPoses", values.GetString( "CurrentRetargetPose" ), retargeter.targetPose, m_notes );
        retargeter.sourcePose.name = "Default Pose";
    }
    else
    {
        ReadPose( values, "SourceRetargetPoses", values.GetString( "CurrentSourceRetargetPose" ), retargeter.sourcePose, m_notes );
        ReadPose( values, "TargetRetargetPoses", values.GetString( "CurrentTargetRetargetPose" ), retargeter.targetPose, m_notes );
    }

    if ( "F4" == form )
    {
        ReadOpStructs( values, retargeter, m_notes );
        const CORE::CDataNode* opsNode = values.Find( "RetargetOps" );
        if ( GUCEF_NULL != opsNode && opsNode->GetAttributeValue( "unread" ).AsBool( false, true ) )
        {
            m_error = "The operations of the retargeter could not be read";
            return false;
        }
    }
    else
    {
        TChainObjectVector chains;
        ReadChainObjects( package, cache, values, chains, m_notes );
        BuildOpsFromChains( package, cache, values, chains, retargeter, m_notes );
        if ( "F3" == form )
            ReadOpStack( package, cache, values, retargeter, m_notes );
    }

    // the rigs of the operations stand in for the rigs of the root when that has none
    if ( retargeter.sourceIkRig.IsNULLOrEmpty() )
        retargeter.sourceIkRig = ReadRigPath( values, "RetargetOps/0/ChainMapping/SourceIKRig" );
    if ( retargeter.targetIkRig.IsNULLOrEmpty() )
        retargeter.targetIkRig = ReadRigPath( values, "RetargetOps/0/ChainMapping/TargetIKRig" );

    CORE::CString problem;
    if ( !retargeter.Validate( problem ) )
    {
        m_error = "The retargeter is not valid: " + problem;
        return false;
    }
    CORE::CDataNode document;
    if ( !retargeter.Serialize( document, CORE::CDataNodeSerializableSettings() ) )
    {
        m_error = "The retargeter could not be put in its document form";
        return false;
    }

    // the rigs are the object paths of the assets; the converter resolves them to the assets of the pack
    const CORE::CString sourceObject = CUnrealObjectPathResolver::ObjectNameOf( retargeter.sourceIkRig );
    const CORE::CString targetObject = CUnrealObjectPathResolver::ObjectNameOf( retargeter.targetIkRig );
    if ( !sourceObject.IsNULLOrEmpty() )
        document.SetAttribute( "sourceIkRigObject", sourceObject );
    if ( !targetObject.IsNULLOrEmpty() )
        document.SetAttribute( "targetIkRigObject", targetObject );
    document.SetAttribute( "unrealForm", form );
    const CORE::CString sourceMesh = values.GetString( "SourcePreviewMesh" );
    const CORE::CString targetMesh = values.GetString( "TargetPreviewMesh" );
    if ( !sourceMesh.IsNULLOrEmpty() && "None" != sourceMesh )
        document.SetAttribute( "sourcePreviewMesh", sourceMesh );
    if ( !targetMesh.IsNULLOrEmpty() && "None" != targetMesh )
        document.SetAttribute( "targetPreviewMesh", targetMesh );

    out.kind = ASSETCONVERTER::CAssetRigDocument::KindRetargeter;
    out.name = exports[ exportIndex ].objectName;
    out.document = document;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealRetargeterReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealRetargeterReader::GetNotes( void ) const
{GUCEF_TRACE;

    return m_notes;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

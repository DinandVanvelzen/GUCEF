/*
 *  assetpluginUNREAL: Reads an IKRigDefinition export into an IK rig document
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALIKRIGREADER_H
#include "assetpluginUNREAL_CUnrealIkRigReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALIKRIGREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALIKRIGREADER_H ? */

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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#include "assetpluginUNREAL_CUnrealPackageIndex.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGEINDEX_H ? */

#ifndef GUCEF_ANIMATION_CIKRIGDEFINITION_H
#include "gucefANIMATION_CIkRigDefinition.h"
#define GUCEF_ANIMATION_CIKRIGDEFINITION_H
#endif /* GUCEF_ANIMATION_CIKRIGDEFINITION_H ? */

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

/** The enumerator of a value such as "EPBIKRootBehavior::PinToInput" with the first letter in lower case: "pinToInput" */
CORE::CString
EnumToken( const CORE::CString& text )
{GUCEF_TRACE;

    const char* raw = text.C_String();
    const char* colon = GUCEF_NULL == raw ? GUCEF_NULL : strrchr( raw, ':' );
    CORE::CString token( GUCEF_NULL == colon ? ( GUCEF_NULL == raw ? "" : raw ) : colon + 1 );
    if ( token.IsNULLOrEmpty() )
        return token;
    CORE::CString first = token.SubstrToIndex( 1, true ).Lowercase();
    return first + token.SubstrFromRange( 1, token.Length() );
}

/*-------------------------------------------------------------------------*/

/** A name property that holds "None" is no name */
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

/** The export an object property at the path points to; false for no object or an object that is not in this package */
bool
ResolveExport( const CUnrealObjectProperties& values, const CORE::CString& path, const CUnrealPackage& package, UInt32& exportIndex )
{GUCEF_TRACE;

    if ( !values.Has( path ) )
        return false;
    const Int32 index = values.GetInt32( path, 0 );
    if ( index <= 0 )
        return false;
    const CUnrealPackageIndex packageIndex( index );
    if ( packageIndex.ToExportIndex() >= package.GetExports().size() )
        return false;
    exportIndex = packageIndex.ToExportIndex();
    return true;
}

/*-------------------------------------------------------------------------*/

/** One goal of a full body IK solver: an effector of the object solvers or a goal settings struct of the solver of 5.6 */
void
ReadSolverGoal( const CUnrealObjectProperties& values, const CORE::CString& prefix, CORE::CDataNode& goals )
{GUCEF_TRACE;

    CORE::CDataNode* goal = goals.AddChild( "goal", GUCEF_DATATYPE_OBJECT );
    goal->SetAttribute( "goal", NameOrEmpty( values.GetString( prefix + ( values.Has( prefix + "GoalName" ) ? "GoalName" : "Goal" ) ) ) );
    goal->SetAttribute( "bone", NameOrEmpty( values.GetString( prefix + "BoneName" ) ) );
    goal->SetAttribute( "chainDepth", (Int32) values.GetInt32( prefix + "ChainDepth", 0 ) );
    goal->SetAttribute( "strengthAlpha", ReadFloat( values, prefix + "StrengthAlpha", 1.0f ) );
    goal->SetAttribute( "pullChainAlpha", ReadFloat( values, prefix + "PullChainAlpha", 1.0f ) );
    goal->SetAttribute( "pinRotation", ReadFloat( values, prefix + "PinRotation", 1.0f ) );
}

/*-------------------------------------------------------------------------*/

/** One bone settings struct or object of a full body IK solver */
void
ReadSolverBone( const CUnrealObjectProperties& values, const CORE::CString& prefix, CORE::CDataNode& bones )
{GUCEF_TRACE;

    static const char* const axes[ 3 ] = { "X", "Y", "Z" };
    static const char* const lowerAxes[ 3 ] = { "x", "y", "z" };
    CORE::CDataNode* bone = bones.AddChild( "bone", GUCEF_DATATYPE_OBJECT );
    bone->SetAttribute( "bone", NameOrEmpty( values.GetString( prefix + "Bone" ) ) );
    bone->SetAttribute( "rotationStiffness", ReadFloat( values, prefix + "RotationStiffness", 0.0f ) );
    bone->SetAttribute( "positionStiffness", ReadFloat( values, prefix + "PositionStiffness", 0.0f ) );
    for ( UInt32 a=0; a<3; ++a )
    {
        const CORE::CString axis = axes[ a ];
        const CORE::CString limit = values.Has( prefix + axis ) ? EnumToken( values.GetString( prefix + axis ) ) : CORE::CString( "free" );
        bone->SetAttribute( lowerAxes[ a ], limit.IsNULLOrEmpty() ? CORE::CString( "free" ) : limit );
        bone->SetAttribute( ( CORE::CString( "min" ) + axis ).C_String(), ReadFloat( values, prefix + "Min" + axis, 0.0f ) );
        bone->SetAttribute( ( CORE::CString( "max" ) + axis ).C_String(), ReadFloat( values, prefix + "Max" + axis, 0.0f ) );
    }
    bone->SetAttribute( "usePreferredAngles", values.GetBool( prefix + "bUsePreferredAngles", false ) );
    AddNumberList( *bone, "preferredAngles", (Float32) values.GetComponent( prefix + "PreferredAngles", "x", 0.0 ),
                                             (Float32) values.GetComponent( prefix + "PreferredAngles", "y", 0.0 ),
                                             (Float32) values.GetComponent( prefix + "PreferredAngles", "z", 0.0 ) );
}

/*-------------------------------------------------------------------------*/

/** The settings of a full body IK solver: the members that sit at 'prefix' (the object itself, or the Settings struct of 5.6) */
void
ReadSolverSettings( const CUnrealObjectProperties& values, const CORE::CString& prefix, CORE::CDataNode& solver )
{GUCEF_TRACE;

    solver.SetAttribute( "rootBone", NameOrEmpty( values.GetString( prefix + "RootBone" ) ) );
    solver.SetAttribute( "iterations", (Int32) values.GetInt32( prefix + "Iterations", 20 ) );
    solver.SetAttribute( "subIterations", (Int32) values.GetInt32( prefix + "SubIterations", 0 ) );
    solver.SetAttribute( "massMultiplier", ReadFloat( values, prefix + "MassMultiplier", 1.0f ) );
    solver.SetAttribute( "allowStretch", values.GetBool( prefix + "bAllowStretch", false ) );
    solver.SetAttribute( "globalPullChainAlpha", ReadFloat( values, prefix + "GlobalPullChainAlpha", 1.0f ) );
    solver.SetAttribute( "maxAngle", ReadFloat( values, prefix + "MaxAngle", 30.0f ) );
    solver.SetAttribute( "overRelaxation", ReadFloat( values, prefix + "OverRelaxation", 1.3f ) );
    const CORE::CString behavior = values.Has( prefix + "RootBehavior" ) ? EnumToken( values.GetString( prefix + "RootBehavior" ) ) : CORE::CString( "pinToInput" );
    solver.SetAttribute( "rootBehavior", behavior.IsNULLOrEmpty() ? CORE::CString( "pinToInput" ) : behavior );

    CORE::CDataNode* prePull = solver.AddChild( "prePull", GUCEF_DATATYPE_OBJECT );
    const CORE::CString pre = prefix + "PrePullRootSettings/";
    prePull->SetAttribute( "rotationAlpha", ReadFloat( values, pre + "RotationAlpha", 0.0f ) );
    prePull->SetAttribute( "rotationAlphaX", ReadFloat( values, pre + "RotationAlphaX", 1.0f ) );
    prePull->SetAttribute( "rotationAlphaY", ReadFloat( values, pre + "RotationAlphaY", 1.0f ) );
    prePull->SetAttribute( "rotationAlphaZ", ReadFloat( values, pre + "RotationAlphaZ", 1.0f ) );
    prePull->SetAttribute( "positionAlpha", ReadFloat( values, pre + "PositionAlpha", 1.0f ) );
    prePull->SetAttribute( "positionAlphaX", ReadFloat( values, pre + "PositionAlphaX", 1.0f ) );
    prePull->SetAttribute( "positionAlphaY", ReadFloat( values, pre + "PositionAlphaY", 1.0f ) );
    prePull->SetAttribute( "positionAlphaZ", ReadFloat( values, pre + "PositionAlphaZ", 1.0f ) );
}

/*-------------------------------------------------------------------------*/

bool
IsFullBodyIkClass( const CORE::CString& className )
{GUCEF_TRACE;

    return "IKRigPBIKSolver" == className || "IKRigFBIKSolver" == className || "IKRigFullBodyIKSolver" == className;
}

}

/*-------------------------------------------------------------------------*/

CUnrealIkRigReader::CUnrealIkRigReader( void )
    : m_error()
    , m_notes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

/** The solvers of the rig: the objects of 5.0 to 5.5 (property Solvers) and the instanced structs of 5.6 (SolverStack) */
static void
ReadSolvers( CUnrealPackage& package, CUnrealExportPropertyCache& cache, const CUnrealObjectProperties& values, ANIMATION::CIkRigDefinition& rig, CORE::CString::StringVector& notes )
{GUCEF_TRACE;

    const CUnrealPackage::TExportVector& exports = package.GetExports();

    const UInt32 objectCount = values.GetCount( "Solvers" );
    for ( UInt32 i=0; i<objectCount; ++i )
    {
        UInt32 exportIndex = 0;
        if ( !ResolveExport( values, "Solvers/" + CORE::UInt32ToString( i ), package, exportIndex ) )
        {
            notes.push_back( "solver " + CORE::UInt32ToString( i ) + " is not an object of this package and is left out" );
            continue;
        }
        const CORE::CString className = package.GetClassName( exports[ exportIndex ] );
        const CORE::CDataNode* root = cache.Get( package, (Int32) exportIndex );
        if ( GUCEF_NULL == root )
        {
            notes.push_back( "solver " + exports[ exportIndex ].objectName + " could not be read (" + cache.GetError() + ") and is left out" );
            continue;
        }
        const CUnrealObjectProperties solverValues( *root );
        CORE::CDataNode solver( "solver", GUCEF_DATATYPE_OBJECT );
        if ( IsFullBodyIkClass( className ) )
        {
            solver.SetAttribute( "type", CORE::CString( ANIMATION::CIkRigDefinition::FullBodyIkSolverType ) );
            solver.SetAttribute( "enabled", solverValues.GetBool( "bIsEnabled", true ) );
            ReadSolverSettings( solverValues, CORE::CString::Empty, solver );
            CORE::CDataNode* goals = solver.AddChild( "goals", GUCEF_DATATYPE_ARRAY );
            const UInt32 effectorCount = solverValues.GetCount( "Effectors" );
            for ( UInt32 g=0; g<effectorCount; ++g )
            {
                UInt32 effector = 0;
                if ( !ResolveExport( solverValues, "Effectors/" + CORE::UInt32ToString( g ), package, effector ) )
                    continue;
                const CORE::CDataNode* effectorRoot = cache.Get( package, (Int32) effector );
                if ( GUCEF_NULL == effectorRoot )
                    continue;
                ReadSolverGoal( CUnrealObjectProperties( *effectorRoot ), CORE::CString::Empty, *goals );
            }
            CORE::CDataNode* bones = solver.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
            const UInt32 boneCount = solverValues.GetCount( "BoneSettings" );
            for ( UInt32 b=0; b<boneCount; ++b )
            {
                UInt32 boneExport = 0;
                if ( !ResolveExport( solverValues, "BoneSettings/" + CORE::UInt32ToString( b ), package, boneExport ) )
                    continue;
                const CORE::CDataNode* boneRoot = cache.Get( package, (Int32) boneExport );
                if ( GUCEF_NULL == boneRoot )
                    continue;
                ReadSolverBone( CUnrealObjectProperties( *boneRoot ), CORE::CString::Empty, *bones );
            }
        }
        else
        {
            solver.SetAttribute( "type", className );
            solver.SetAttribute( "enabled", solverValues.GetBool( "bIsEnabled", true ) );
            notes.push_back( "solver " + exports[ exportIndex ].objectName + " of class " + className + " is kept without its settings: only the full body IK solver is converted" );
        }
        rig.solvers.push_back( solver );
    }

    const UInt32 structCount = values.GetCount( "SolverStack" );
    for ( UInt32 i=0; i<structCount; ++i )
    {
        const CORE::CString at = "SolverStack/" + CORE::UInt32ToString( i );
        const CORE::CDataNode* structNode = values.Find( at );
        const CORE::CString structName = GUCEF_NULL == structNode ? CORE::CString::Empty : structNode->GetAttributeValue( "struct" ).AsString( CORE::CString::Empty, true );
        CORE::CDataNode solver( "solver", GUCEF_DATATYPE_OBJECT );
        solver.SetAttribute( "enabled", values.GetBool( at + "/bIsEnabled", true ) );
        if ( IsFullBodyIkClass( structName ) )
        {
            solver.SetAttribute( "type", CORE::CString( ANIMATION::CIkRigDefinition::FullBodyIkSolverType ) );
            ReadSolverSettings( values, at + "/Settings/", solver );
            CORE::CDataNode* goals = solver.AddChild( "goals", GUCEF_DATATYPE_ARRAY );
            const UInt32 goalCount = values.GetCount( at + "/AllGoalSettings" );
            for ( UInt32 g=0; g<goalCount; ++g )
                ReadSolverGoal( values, at + "/AllGoalSettings/" + CORE::UInt32ToString( g ) + "/", *goals );
            CORE::CDataNode* bones = solver.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
            const UInt32 boneCount = values.GetCount( at + "/AllBoneSettings" );
            for ( UInt32 b=0; b<boneCount; ++b )
                ReadSolverBone( values, at + "/AllBoneSettings/" + CORE::UInt32ToString( b ) + "/", *bones );
        }
        else
        {
            if ( structName.IsNULLOrEmpty() )
            {
                notes.push_back( "solver " + CORE::UInt32ToString( i ) + " of the solver stack is empty and is left out" );
                continue;
            }
            solver.SetAttribute( "type", structName );
            notes.push_back( "solver " + CORE::UInt32ToString( i ) + " of the solver stack, of struct " + structName + ", is kept without its settings: only the full body IK solver is converted" );
        }
        rig.solvers.push_back( solver );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnrealIkRigReader::Read( CUnrealPackage& package, UInt32 exportIndex, ASSETCONVERTER::CAssetRigDocument& out )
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

    ANIMATION::CIkRigDefinition rig;

    // the skeleton the rig was made for: bone names, parents and the reference pose in model space
    CORE::CString::StringVector names;
    const UInt32 nameCount = values.GetCount( "Skeleton/BoneNames" );
    for ( UInt32 i=0; i<nameCount; ++i )
        names.push_back( values.GetString( "Skeleton/BoneNames/" + CORE::UInt32ToString( i ) ) );
    if ( names.empty() )
    {
        m_error = "The IK rig has no bones";
        return false;
    }
    GUCEF::vector< Int32 > parents;
    if ( !values.GetInt32List( "Skeleton/ParentIndices", parents ) )
    {
        m_error = "The parent indices of the IK rig are stored in a form that is not known";
        return false;
    }
    if ( parents.size() != names.size() )
    {
        m_error = "The IK rig has " + CORE::UInt32ToString( (UInt32) names.size() ) + " bone names and " + CORE::UInt32ToString( (UInt32) parents.size() ) + " parent indices";
        return false;
    }
    const CORE::CString poseName = values.Has( "Skeleton/RefPoseGlobal" ) ? "Skeleton/RefPoseGlobal" : "Skeleton/CurrentPoseGlobal";
    GUCEF::vector< Float64 > pose;
    if ( !CUnrealTransformMath::ReadTransformList( values, poseName, pose ) )
    {
        m_error = "The reference pose of the IK rig is stored in a form that is not known";
        return false;
    }
    if ( pose.size() != names.size() * 10 )
    {
        if ( !pose.empty() )
            m_notes.push_back( "the reference pose holds " + CORE::UInt32ToString( (UInt32) ( pose.size() / 10 ) ) + " transforms for " + CORE::UInt32ToString( (UInt32) names.size() ) + " bones: the bones take the identity" );
        pose.clear();
    }
    else
    if ( "Skeleton/CurrentPoseGlobal" == poseName )
        m_notes.push_back( "the rig stores no reference pose: the current pose is used" );
    for ( size_t i=0; i<names.size(); ++i )
    {
        ANIMATION::CIkRigDefinition::SBone bone;
        bone.name = names[ i ];
        bone.parent = parents[ i ];
        if ( !pose.empty() )
        {
            const Float64* t = &pose[ i * 10 ];
            bone.refGlobal.position = MATH::TFloat32Vector3D( (Float32) t[ 0 ], (Float32) t[ 1 ], (Float32) t[ 2 ] );
            bone.refGlobal.rotation = MATH::TFloat32Quaternion::FromXYZW( (Float32) t[ 3 ], (Float32) t[ 4 ], (Float32) t[ 5 ], (Float32) t[ 6 ] );
            bone.refGlobal.scale = MATH::TFloat32Vector3D( (Float32) t[ 7 ], (Float32) t[ 8 ], (Float32) t[ 9 ] );
        }
        rig.bones.push_back( bone );
    }

    // the goals and the retarget definition: the root bone and the chains
    const UInt32 goalCount = values.GetCount( "Goals" );
    for ( UInt32 i=0; i<goalCount; ++i )
    {
        UInt32 goalExport = 0;
        if ( !ResolveExport( values, "Goals/" + CORE::UInt32ToString( i ), package, goalExport ) )
        {
            m_notes.push_back( "goal " + CORE::UInt32ToString( i ) + " is not an object of this package and is left out" );
            continue;
        }
        const CORE::CDataNode* goalRoot = cache.Get( package, (Int32) goalExport );
        if ( GUCEF_NULL == goalRoot )
        {
            m_notes.push_back( "goal " + exports[ goalExport ].objectName + " could not be read (" + cache.GetError() + ") and is left out" );
            continue;
        }
        const CUnrealObjectProperties goalValues( *goalRoot );
        ANIMATION::CIkRigDefinition::SGoal goal;
        goal.name = NameOrEmpty( goalValues.GetString( "GoalName" ) );
        goal.bone = NameOrEmpty( goalValues.GetString( "BoneName" ) );
        rig.goals.push_back( goal );
    }

    rig.retargetRoot = NameOrEmpty( values.Has( "RetargetDefinition/RootBone/BoneName" ) ? values.GetString( "RetargetDefinition/RootBone/BoneName" ) : values.GetString( "RetargetDefinition/RootBone" ) );
    const UInt32 chainCount = values.GetCount( "RetargetDefinition/BoneChains" );
    for ( UInt32 i=0; i<chainCount; ++i )
    {
        const CORE::CString at = "RetargetDefinition/BoneChains/" + CORE::UInt32ToString( i ) + "/";
        ANIMATION::CIkRigDefinition::SChain chain;
        chain.name = NameOrEmpty( values.GetString( at + "ChainName" ) );
        chain.start = NameOrEmpty( values.Has( at + "StartBone/BoneName" ) ? values.GetString( at + "StartBone/BoneName" ) : values.GetString( at + "StartBone" ) );
        chain.end = NameOrEmpty( values.Has( at + "EndBone/BoneName" ) ? values.GetString( at + "EndBone/BoneName" ) : values.GetString( at + "EndBone" ) );
        chain.goal = NameOrEmpty( values.GetString( at + "IKGoalName" ) );
        if ( !chain.goal.IsNULLOrEmpty() && GUCEF_NULL == rig.FindGoal( chain.goal ) )
        {
            m_notes.push_back( "chain " + chain.name + " names the goal " + chain.goal + " that the rig does not have: the chain has no goal" );
            chain.goal = CORE::CString::Empty;
        }
        rig.chains.push_back( chain );
    }

    ReadSolvers( package, cache, values, rig, m_notes );

    CORE::CString problem;
    if ( !rig.Validate( problem ) )
    {
        m_error = "The IK rig is not valid: " + problem;
        return false;
    }
    CORE::CDataNode document;
    if ( !rig.Serialize( document, CORE::CDataNodeSerializableSettings() ) )
    {
        m_error = "The IK rig could not be put in its document form";
        return false;
    }
    const CORE::CString preview = values.GetString( "PreviewSkeletalMesh" );
    if ( !preview.IsNULLOrEmpty() && "None" != preview )
        document.SetAttribute( "previewMesh", preview );
    out.kind = ASSETCONVERTER::CAssetRigDocument::KindIkRig;
    out.name = exports[ exportIndex ].objectName;
    out.document = document;
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealIkRigReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringVector&
CUnrealIkRigReader::GetNotes( void ) const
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

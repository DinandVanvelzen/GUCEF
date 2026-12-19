/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ANIMATION_CRIGLITERALPARSER_H
#include "gucefANIMATION_CRigLiteralParser.h"
#define GUCEF_ANIMATION_CRIGLITERALPARSER_H
#endif /* GUCEF_ANIMATION_CRIGLITERALPARSER_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#include "gucefANIMATION_CRigUnitRegistry.h"
#define GUCEF_ANIMATION_CRIGUNITREGISTRY_H
#endif /* GUCEF_ANIMATION_CRIGUNITREGISTRY_H ? */

#include "gucefANIMATION_CRigUnitsIk.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 MaxEffectors = 64;

/** The pin names of the settings that are numbers, and the member of the solver settings they set */
static const char* const NumberSettings[][ 2 ] =
{
    { "Settings.Iterations", "iterations" }, { "Settings.SubIterations", "subIterations" }, { "Settings.MassMultiplier", "massMultiplier" },
    { "Settings.MaxAngle", "maxAngle" }, { "Settings.OverRelaxation", "overRelaxation" }, { "Settings.GlobalPullChainAlpha", "globalPullChainAlpha" }
};

static const char* const PrePullSettings[][ 2 ] =
{
    { "Settings.PrePull.RotationAlpha", "rotationAlpha" }, { "Settings.PrePull.RotationAlphaX", "rotationAlphaX" },
    { "Settings.PrePull.RotationAlphaY", "rotationAlphaY" }, { "Settings.PrePull.RotationAlphaZ", "rotationAlphaZ" },
    { "Settings.PrePull.PositionAlpha", "positionAlpha" }, { "Settings.PrePull.PositionAlphaX", "positionAlphaX" },
    { "Settings.PrePull.PositionAlphaY", "positionAlphaY" }, { "Settings.PrePull.PositionAlphaZ", "positionAlphaZ" }
};

static const char* const BoneNumberSettings[][ 2 ] =
{
    { "RotationStiffness", "rotationStiffness" }, { "PositionStiffness", "positionStiffness" },
    { "MinX", "minX" }, { "MaxX", "maxX" }, { "MinY", "minY" }, { "MaxY", "maxY" }, { "MinZ", "minZ" }, { "MaxZ", "maxZ" }
};

/*-------------------------------------------------------------------------*/

/** The text of an input that is not a link; false when the node has no such input or it is linked */
static bool
FindLiteral( const CRigProgramDefinition::SNode& node, const CORE::CString& pin, CORE::CString& text )
{GUCEF_TRACE;

    const CRigProgramDefinition::SInput* input = node.FindInput( pin );
    if ( GUCEF_NULL == input || input->IsLink() )
        return false;
    text = input->literal;
    return true;
}

/*-------------------------------------------------------------------------*/

/** The bone name an item pin of a node holds as a literal: the pin itself or its sub pin Name */
static CORE::CString
FindItemName( const CRigProgramDefinition::SNode& node, const CORE::CString& pin )
{GUCEF_TRACE;

    CORE::CString text;
    CORE::CString name;
    CORE::CString typeName;
    if ( FindLiteral( node, pin, text ) && CRigLiteralParser::ParseItem( text, name, typeName ) )
        return name;
    if ( FindLiteral( node, pin + ".Name", text ) )
        return CRigLiteralParser::Unquote( text );
    return CORE::CString();
}

/*-------------------------------------------------------------------------*/

static bool
SetNumberAttribute( CORE::CDataNode& target, const char* member, const CRigProgramDefinition::SNode& node, const CORE::CString& pin, CORE::CString& problem )
{GUCEF_TRACE;

    CORE::CString text;
    if ( !FindLiteral( node, pin, text ) )
        return true;
    Float64 number = 0.0;
    if ( !CRigLiteralParser::ParseNumber( text, number ) )
    {
        problem = "pin \"" + pin + "\" is not a number";
        return false;
    }
    target.SetAttribute( member, static_cast< Float32 >( number ) );
    return true;
}

/*-------------------------------------------------------------------------*/

static void
SetTextAttribute( CORE::CDataNode& target, const char* member, const CRigProgramDefinition::SNode& node, const CORE::CString& pin )
{GUCEF_TRACE;

    CORE::CString text;
    if ( FindLiteral( node, pin, text ) )
        target.SetAttribute( member, CRigLiteralParser::Unquote( text ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRigUnitsIk::CRigUnitsIk( void )
    : CIRigUnit()
    , m_solver()
    , m_local()
    , m_model()
    , m_goals()
    , m_transforms()
    , m_positionAlphas()
    , m_rotationAlphas()
    , m_strengthAlphas()
    , m_pullChainAlphas()
    , m_pinRotations()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRigUnitsIk::~CRigUnitsIk()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRigUnitsIk::GetUnitNames( CORE::CString::StringVector& names )
{GUCEF_TRACE;

    names.push_back( "PBIK" );
}

/*-------------------------------------------------------------------------*/

bool
CRigUnitsIk::Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CRigUnitRegistry::NormalizeName( node.unit ).Equals( "PBIK", false ) )
    {
        problem = "\"" + node.unit + "\" is not an IK unit";
        return false;
    }
    if ( CRigProgramInstance::HasInput( node, "ExcludedBones" ) )
        program.AddBindWarning( "the full body IK solver has no excluded bones: ExcludedBones of \"" + node.id + "\" is left out" );
    const CORE::CString root = FindItemName( node, "Root" );
    if ( root.IsNULLOrEmpty() )
    {
        problem = "the pin Root names no bone";
        return false;
    }

    CORE::CDataNode settings;
    settings.SetNodeType( GUCEF_DATATYPE_OBJECT );
    settings.SetAttribute( "type", CFullBodyIkSolver::TypeName );
    settings.SetAttribute( "rootBone", root );
    for ( UInt32 i=0; i<sizeof( NumberSettings ) / sizeof( NumberSettings[ 0 ] ); ++i )
    {
        if ( !SetNumberAttribute( settings, NumberSettings[ i ][ 1 ], node, NumberSettings[ i ][ 0 ], problem ) )
            return false;
    }
    SetTextAttribute( settings, "rootBehavior", node, "Settings.RootBehavior" );
    CORE::CString text;
    if ( FindLiteral( node, "bAllowStretch", text ) )
    {
        bool allow = false;
        if ( !CRigLiteralParser::ParseBool( text, allow ) )
        {
            problem = "pin \"bAllowStretch\" is not a boolean";
            return false;
        }
        settings.SetAttribute( "allowStretch", allow );
    }
    CORE::CDataNode* prePull = GUCEF_NULL;
    for ( UInt32 i=0; i<sizeof( PrePullSettings ) / sizeof( PrePullSettings[ 0 ] ); ++i )
    {
        if ( !CRigProgramInstance::HasInput( node, PrePullSettings[ i ][ 0 ] ) )
            continue;
        if ( GUCEF_NULL == prePull )
            prePull = settings.AddChild( "prePull", GUCEF_DATATYPE_OBJECT );
        if ( !SetNumberAttribute( *prePull, PrePullSettings[ i ][ 1 ], node, PrePullSettings[ i ][ 0 ], problem ) )
            return false;
    }

    // the effectors become the goals, in order
    CORE::CDataNode* goals = settings.AddChild( "goals", GUCEF_DATATYPE_ARRAY );
    UInt32 effectorCount = 0;
    m_transforms.clear(); m_positionAlphas.clear(); m_rotationAlphas.clear(); m_strengthAlphas.clear(); m_pullChainAlphas.clear(); m_pinRotations.clear();
    for ( ; effectorCount<MaxEffectors; ++effectorCount )
    {
        const CORE::CString base = "Effectors." + CORE::UInt32ToString( effectorCount );
        if ( !CRigProgramInstance::HasInput( node, base ) )
            break;
        const CORE::CString bone = FindItemName( node, base + ".Bone" );
        if ( bone.IsNULLOrEmpty() )
        {
            problem = "the pin " + base + ".Bone names no bone";
            return false;
        }
        CORE::CDataNode* goal = goals->AddChild( "goal", GUCEF_DATATYPE_OBJECT );
        goal->SetAttribute( "goal", base );
        goal->SetAttribute( "bone", bone );
        if ( !SetNumberAttribute( *goal, "chainDepth", node, base + ".ChainDepth", problem ) )
            return false;

        const CRigValue* values[ 6 ] = { GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL };
        const char* pins[ 6 ] = { ".Transform", ".PositionAlpha", ".RotationAlpha", ".StrengthAlpha", ".PullChainAlpha", ".PinRotation" };
        for ( UInt32 p=0; p<6; ++p )
        {
            const CORE::CString pin = base + pins[ p ];
            if ( !program.ResolveInput( node, pin.C_String(), 0 == p ? RIGVALUE_TRANSFORM : RIGVALUE_FLOAT, CRigProgramInstance::LITERALKIND_PLAIN, 0 == p ? "" : "1", values[ p ], problem ) )
                return false;
        }
        m_transforms.push_back( values[ 0 ] );
        m_positionAlphas.push_back( values[ 1 ] );
        m_rotationAlphas.push_back( values[ 2 ] );
        m_strengthAlphas.push_back( values[ 3 ] );
        m_pullChainAlphas.push_back( values[ 4 ] );
        m_pinRotations.push_back( values[ 5 ] );
    }
    if ( 0 == effectorCount )
    {
        problem = "the unit has no effectors (Effectors.0...)";
        return false;
    }

    CORE::CDataNode* bones = GUCEF_NULL;
    for ( UInt32 n=0; n<MaxEffectors * 4; ++n )
    {
        const CORE::CString base = "BoneSettings." + CORE::UInt32ToString( n );
        if ( !CRigProgramInstance::HasInput( node, base ) )
            break;
        const CORE::CString bone = FindItemName( node, base + ".Bone" );
        if ( bone.IsNULLOrEmpty() )
        {
            problem = "the pin " + base + ".Bone names no bone";
            return false;
        }
        if ( GUCEF_NULL == bones )
            bones = settings.AddChild( "bones", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* entry = bones->AddChild( "bone", GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "bone", bone );
        for ( UInt32 i=0; i<sizeof( BoneNumberSettings ) / sizeof( BoneNumberSettings[ 0 ] ); ++i )
        {
            if ( !SetNumberAttribute( *entry, BoneNumberSettings[ i ][ 1 ], node, base + "." + BoneNumberSettings[ i ][ 0 ], problem ) )
                return false;
        }
        SetTextAttribute( *entry, "x", node, base + ".X" );
        SetTextAttribute( *entry, "y", node, base + ".Y" );
        SetTextAttribute( *entry, "z", node, base + ".Z" );
        if ( FindLiteral( node, base + ".bUsePreferredAngles", text ) )
        {
            bool use = false;
            CRigLiteralParser::ParseBool( text, use );
            entry->SetAttribute( "usePreferredAngles", use );
        }
        if ( CRigProgramInstance::HasInput( node, base + ".PreferredAngles" ) )
        {
            CORE::CDataNode* angles = entry->AddChild( "preferredAngles", GUCEF_DATATYPE_ARRAY );
            const char* axes[ 3 ] = { ".X", ".Y", ".Z" };
            for ( UInt32 a=0; a<3; ++a )
            {
                Float64 number = 0.0;
                CORE::CString angleText;
                if ( FindLiteral( node, base + ".PreferredAngles" + axes[ a ], angleText ) )
                    CRigLiteralParser::ParseNumber( angleText, number );
                angles->AddChild( "angle", GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( static_cast< Float32 >( number ) ) );
            }
        }
    }

    if ( !m_solver.Bind( program.GetSkeleton(), settings, problem ) )
        return false;
    m_goals.clear();
    for ( UInt32 slot=0; slot<effectorCount; ++slot )
    {
        CFullBodyIkSolver::SGoal goal;
        m_solver.GetGoalDefaults( slot, goal );
        m_goals.push_back( goal );
    }
    m_local = CPose( program.GetSkeleton().GetBoneCount() );
    m_model = CModelSpacePose( program.GetSkeleton().GetBoneCount() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRigUnitsIk::Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CRigHierarchy& hierarchy = program.GetHierarchy( false );
    if ( !hierarchy.ExportPoses( m_local, m_model ) )
        return;
    for ( size_t k=0; k<m_goals.size(); ++k )
    {
        CFullBodyIkSolver::SGoal& goal = m_goals[ k ];
        const CRigValue::TTransform& target = m_transforms[ k ]->GetTransform();
        goal.position = target.position;
        goal.rotation = target.rotation;
        goal.strengthAlpha = static_cast< Float32 >( m_strengthAlphas[ k ]->GetNumber() * m_positionAlphas[ k ]->GetNumber() );
        goal.pullChainAlpha = static_cast< Float32 >( m_pullChainAlphas[ k ]->GetNumber() );
        goal.pinRotation = static_cast< Float32 >( m_pinRotations[ k ]->GetNumber() * m_rotationAlphas[ k ]->GetNumber() );
        goal.enabled = goal.bone >= 0 && ( goal.strengthAlpha > 0.0f || goal.pinRotation > 0.0f );
    }
    m_solver.Solve( m_model, m_local, &m_goals[ 0 ], static_cast< UInt32 >( m_goals.size() ) );
    UInt32 count = 0;
    const UInt32* bones = m_solver.GetBodyBones( count );
    hierarchy.ImportLocalTransforms( m_local, bones, count );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

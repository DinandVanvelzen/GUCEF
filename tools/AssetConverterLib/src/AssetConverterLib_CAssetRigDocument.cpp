/*
 *  AssetConverterLib: a rig document (IK rig, retargeter, rig program) of the intermediate model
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

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ANIMATION_CIKRIGDEFINITION_H
#include "gucefANIMATION_CIkRigDefinition.h"
#define GUCEF_ANIMATION_CIKRIGDEFINITION_H
#endif /* GUCEF_ANIMATION_CIKRIGDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#include "gucefANIMATION_CRetargeterDefinition.h"
#define GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#endif /* GUCEF_ANIMATION_CRETARGETERDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#include "gucefANIMATION_CFullBodyIkSolver.h"
#define GUCEF_ANIMATION_CFULLBODYIKSOLVER_H
#endif /* GUCEF_ANIMATION_CFULLBODYIKSOLVER_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#include "AssetConverterLib_CAssetRigDocument.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The signed axis permutation of a conversion: v' = scale * P v, P given column-major; the rotations follow with det * P */
class CSpaceConversion
{
    public:

    CSpaceConversion( const Float32* p, Float32 scale, Float32 determinant )
        : m_scale( scale )
        , m_determinant( determinant )
    {
        for ( UInt32 i=0; i<9; ++i )
            m_p[ i ] = p[ i ];
    }

    /** A length vector: permuted and scaled */
    MATH::TFloat32Vector3D Vector( const MATH::TFloat32Vector3D& v ) const
    {
        Float32 in[ 3 ] = { v.x, v.y, v.z };
        Float32 out[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
            out[ r ] = m_scale * ( m_p[ r ] * in[ 0 ] + m_p[ 3 + r ] * in[ 1 ] + m_p[ 6 + r ] * in[ 2 ] );
        return MATH::TFloat32Vector3D( out[ 0 ], out[ 1 ], out[ 2 ] );
    }

    /** The scale of a transform: permuted, never negative */
    MATH::TFloat32Vector3D ScaleVector( const MATH::TFloat32Vector3D& v ) const
    {
        Float32 in[ 3 ] = { v.x, v.y, v.z };
        Float32 out[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
            out[ r ] = ( 0.0f != m_p[ r ] ? in[ 0 ] : 0.0f ) + ( 0.0f != m_p[ 3 + r ] ? in[ 1 ] : 0.0f ) + ( 0.0f != m_p[ 6 + r ] ? in[ 2 ] : 0.0f );
        return MATH::TFloat32Vector3D( out[ 0 ], out[ 1 ], out[ 2 ] );
    }

    /** A rotation: the vector part is permuted, and flipped for a mirror */
    MATH::TFloat32Quaternion Rotation( const MATH::TFloat32Quaternion& q ) const
    {
        Float32 in[ 3 ] = { q.x, q.y, q.z };
        Float32 out[ 3 ];
        for ( UInt32 r=0; r<3; ++r )
            out[ r ] = m_determinant * ( m_p[ r ] * in[ 0 ] + m_p[ 3 + r ] * in[ 1 ] + m_p[ 6 + r ] * in[ 2 ] );
        return MATH::TFloat32Quaternion::FromXYZW( out[ 0 ], out[ 1 ], out[ 2 ], q.w );
    }

    /** Euler angles in degrees of the order of CFullBodyIkSolver: converted as a rotation */
    MATH::TFloat32Vector3D EulerDegrees( const MATH::TFloat32Vector3D& angles ) const
    {
        const MATH::TFloat32Quaternion q = ANIMATION::CFullBodyIkSolver::FromEulerDegrees( angles.x, angles.y, angles.z );
        Float32 x = 0.0f, y = 0.0f, z = 0.0f;
        ANIMATION::CFullBodyIkSolver::ToEulerDegrees( Rotation( q ), x, y, z );
        return MATH::TFloat32Vector3D( x, y, z );
    }

    /** The axis of the new frame an old axis becomes: its index and the sign of the vector component */
    void MapAxis( UInt32 oldAxis, UInt32& newAxis, Float32& sign ) const
    {
        newAxis = oldAxis;
        sign = 1.0f;
        for ( UInt32 r=0; r<3; ++r )
            if ( 0.0f != m_p[ 3 * oldAxis + r ] )
            {
                newAxis = r;
                sign = m_p[ 3 * oldAxis + r ];
            }
    }

    /** The per axis angle (degrees) of the old axis in the new one: the sign of a rotation, which flips with a mirror */
    Float32 AngleSign( UInt32 oldAxis ) const
    {
        UInt32 newAxis = 0;
        Float32 sign = 1.0f;
        MapAxis( oldAxis, newAxis, sign );
        return sign * m_determinant;
    }

    Float32 GetScale( void ) const { return m_scale; }
    Float32 GetDeterminant( void ) const { return m_determinant; }

    private:

    Float32 m_p[ 9 ];
    Float32 m_scale;
    Float32 m_determinant;
};

/*-------------------------------------------------------------------------*/

void
SetVector( CORE::CDataNode& node, const char* name, const MATH::TFloat32Vector3D& v )
{GUCEF_TRACE;

    node.DelChild( name );
    CORE::CDataNode* list = node.AddChild( name, GUCEF_DATATYPE_ARRAY );
    list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( v.x ) );
    list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( v.y ) );
    list->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_FLOAT32 )->SetValue( CORE::CVariant( v.z ) );
}

/*-------------------------------------------------------------------------*/

/** Applies 'convert' to a vector member of the node, when it has one */
template< typename TConvert >
void
ConvertVectorMember( CORE::CDataNode& node, const char* name, const TConvert& convert )
{GUCEF_TRACE;

    if ( !ANIMATION::CProceduralSetup::HasSetting( node, name ) )
        return;
    MATH::TFloat32Vector3D value;
    if ( ANIMATION::CProceduralSetup::ReadVector3( node, name, MATH::TFloat32Vector3D(), value ) )
        SetVector( node, name, convert( value ) );
}

/*-------------------------------------------------------------------------*/

void
ConvertNumberMember( CORE::CDataNode& node, const char* name, Float32 factor )
{GUCEF_TRACE;

    Float32 value = 0.0f;
    if ( !ANIMATION::CProceduralSetup::HasSetting( node, name ) || !ANIMATION::CProceduralSetup::ReadNumber( node, name, 0.0f, value ) )
        return;
    node.SetAttribute( name, CORE::CVariant( value * factor ) );
}

/*-------------------------------------------------------------------------*/

/** The members "x", "y", "z", "minX".., "maxX".. and "preferredAngles" of a bone setting of the full body IK solver, on the new axes */
void
ConvertBoneLimits( CORE::CDataNode& bone, const CSpaceConversion& space )
{GUCEF_TRACE;

    static const char* const typeNames[ 3 ] = { "x", "y", "z" };
    static const char* const minNames[ 3 ] = { "minX", "minY", "minZ" };
    static const char* const maxNames[ 3 ] = { "maxX", "maxY", "maxZ" };
    CORE::CString types[ 3 ];
    Float32 minimum[ 3 ] = { 0.0f, 0.0f, 0.0f };
    Float32 maximum[ 3 ] = { 0.0f, 0.0f, 0.0f };
    bool any = false;
    for ( UInt32 a=0; a<3; ++a )
    {
        types[ a ] = ANIMATION::CProceduralSetup::ReadText( bone, typeNames[ a ] );
        ANIMATION::CProceduralSetup::ReadNumber( bone, minNames[ a ], 0.0f, minimum[ a ] );
        ANIMATION::CProceduralSetup::ReadNumber( bone, maxNames[ a ], 0.0f, maximum[ a ] );
        any = any || !types[ a ].IsNULLOrEmpty() || ANIMATION::CProceduralSetup::HasSetting( bone, minNames[ a ] ) || ANIMATION::CProceduralSetup::HasSetting( bone, maxNames[ a ] );
    }
    if ( any )
    {
        CORE::CString newTypes[ 3 ];
        Float32 newMinimum[ 3 ] = { 0.0f, 0.0f, 0.0f };
        Float32 newMaximum[ 3 ] = { 0.0f, 0.0f, 0.0f };
        for ( UInt32 a=0; a<3; ++a )
        {
            UInt32 target = 0;
            Float32 vectorSign = 1.0f;
            space.MapAxis( a, target, vectorSign );
            const Float32 sign = space.AngleSign( a );
            newTypes[ target ] = types[ a ];
            newMinimum[ target ] = sign > 0.0f ? minimum[ a ] : -maximum[ a ];
            newMaximum[ target ] = sign > 0.0f ? maximum[ a ] : -minimum[ a ];
        }
        for ( UInt32 a=0; a<3; ++a )
        {
            if ( !newTypes[ a ].IsNULLOrEmpty() )
                bone.SetAttribute( typeNames[ a ], newTypes[ a ] );
            else
                bone.DelAttribute( typeNames[ a ] );
            bone.SetAttribute( minNames[ a ], CORE::CVariant( newMinimum[ a ] ) );
            bone.SetAttribute( maxNames[ a ], CORE::CVariant( newMaximum[ a ] ) );
        }
    }
    if ( ANIMATION::CProceduralSetup::HasSetting( bone, "preferredAngles" ) )
    {
        MATH::TFloat32Vector3D preferred;
        if ( ANIMATION::CProceduralSetup::ReadVector3( bone, "preferredAngles", MATH::TFloat32Vector3D(), preferred ) )
        {
            const Float32 old[ 3 ] = { preferred.x, preferred.y, preferred.z };
            Float32 moved[ 3 ] = { 0.0f, 0.0f, 0.0f };
            for ( UInt32 a=0; a<3; ++a )
            {
                UInt32 target = 0;
                Float32 vectorSign = 1.0f;
                space.MapAxis( a, target, vectorSign );
                moved[ target ] = space.AngleSign( a ) * old[ a ];
            }
            SetVector( bone, "preferredAngles", MATH::TFloat32Vector3D( moved[ 0 ], moved[ 1 ], moved[ 2 ] ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The per axis alphas "<prefix>X", "<prefix>Y", "<prefix>Z" of a node: moved to the axes the old ones became */
void
ConvertAxisMembers( CORE::CDataNode& node, const char* prefix, const CSpaceConversion& space )
{GUCEF_TRACE;

    static const char* const suffix[ 3 ] = { "X", "Y", "Z" };
    Float32 old[ 3 ] = { 1.0f, 1.0f, 1.0f };
    bool any = false;
    for ( UInt32 a=0; a<3; ++a )
    {
        const CORE::CString name = CORE::CString( prefix ) + suffix[ a ];
        ANIMATION::CProceduralSetup::ReadNumber( node, name.C_String(), 1.0f, old[ a ] );
        any = any || ANIMATION::CProceduralSetup::HasSetting( node, name.C_String() );
    }
    if ( !any )
        return;
    for ( UInt32 a=0; a<3; ++a )
    {
        UInt32 target = 0;
        Float32 vectorSign = 1.0f;
        space.MapAxis( a, target, vectorSign );
        node.SetAttribute( ( CORE::CString( prefix ) + suffix[ target ] ).C_String(), CORE::CVariant( old[ a ] ) );
    }
}

/*-------------------------------------------------------------------------*/

/** A per axis weight vector moves with its axes, whatever the signs */
MATH::TFloat32Vector3D
MoveWeights( const MATH::TFloat32Vector3D& weights, const CSpaceConversion& space )
{GUCEF_TRACE;

    const Float32 old[ 3 ] = { weights.x, weights.y, weights.z };
    Float32 moved[ 3 ] = { 1.0f, 1.0f, 1.0f };
    for ( UInt32 a=0; a<3; ++a )
    {
        UInt32 target = 0;
        Float32 sign = 1.0f;
        space.MapAxis( a, target, sign );
        moved[ target ] = old[ a ];
    }
    return MATH::TFloat32Vector3D( moved[ 0 ], moved[ 1 ], moved[ 2 ] );
}

/*-------------------------------------------------------------------------*/

/** "x", "-y": the axis name of the old frame as the name in the new frame */
CORE::CString
MoveAxisName( const CORE::CString& name, const CSpaceConversion& space )
{GUCEF_TRACE;

    const CORE::CString lower = name.Lowercase();
    const bool negative = lower.Length() > 0 && '-' == lower.C_String()[ 0 ];
    const char letter = lower.Length() > 0 ? lower.C_String()[ lower.Length() - 1 ] : 'x';
    const UInt32 axis = 'y' == letter ? 1 : ( 'z' == letter ? 2 : 0 );
    UInt32 target = 0;
    Float32 sign = 1.0f;
    space.MapAxis( axis, target, sign );
    static const char* const names[ 3 ] = { "x", "y", "z" };
    const bool flip = negative != ( sign < 0.0f );
    return CORE::CString( flip ? "-" : "" ) + names[ target ];
}

/*-------------------------------------------------------------------------*/

void
ConvertSolver( CORE::CDataNode& solver, const CSpaceConversion& space )
{GUCEF_TRACE;

    if ( ANIMATION::CProceduralSetup::ReadText( solver, "type" ) != ANIMATION::CFullBodyIkSolver::TypeName )
        return;
    CORE::CDataNode* prePull = solver.FindChild( "prePull" );
    if ( GUCEF_NULL != prePull )
    {
        ConvertAxisMembers( *prePull, "rotationAlpha", space );
        ConvertAxisMembers( *prePull, "positionAlpha", space );
    }
    CORE::CDataNode* bones = solver.FindChild( "bones" );
    if ( GUCEF_NULL == bones )
        return;
    for ( CORE::CDataNode* bone = bones->GetFirstChild(); GUCEF_NULL != bone; bone = bone->GetNext() )
        ConvertBoneLimits( *bone, space );
}

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CAssetRigDocument::KindIkRig = "ikrig";
const CORE::CString CAssetRigDocument::KindRetargeter = "retargeter";
const CORE::CString CAssetRigDocument::KindRigProgram = "rigprogram";

/*-------------------------------------------------------------------------*/

CAssetRigDocument::CAssetRigDocument( void )
    : kind()
    , name()
    , document( "document", GUCEF_DATATYPE_OBJECT )
    , references()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetRigDocument::IsKnownKind( const CORE::CString& kind )
{GUCEF_TRACE;

    return KindIkRig == kind || KindRetargeter == kind || KindRigProgram == kind;
}

/*-------------------------------------------------------------------------*/

namespace {

/** Puts the root members of 'old' that 'converted' lacks into it: what the typed form does not write */
void
KeepForeignMembers( const CORE::CDataNode& old, CORE::CDataNode& converted )
{GUCEF_TRACE;

    for ( UInt32 a=0; a<old.GetAttCount(); ++a )
    {
        const CORE::CDataNode::TKeyValuePair* attribute = old.GetAttribute( a );
        if ( GUCEF_NULL != attribute && GUCEF_NULL == converted.GetAttribute( attribute->first ) )
            converted.SetAttribute( attribute->first, attribute->second );
    }
}

/*-------------------------------------------------------------------------*/

bool
ConvertIkRig( CORE::CDataNode& document, const CSpaceConversion& space, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CDataNodeSerializableSettings settings;
    ANIMATION::CIkRigDefinition rig;
    if ( !rig.Deserialize( document, settings ) || !rig.Validate( problem ) )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "the ik rig document cannot be read";
        return false;
    }
    for ( size_t b=0; b<rig.bones.size(); ++b )
    {
        MATH::TFloat32Transform3D& transform = rig.bones[ b ].refGlobal;
        transform.position = space.Vector( transform.position );
        transform.rotation = space.Rotation( transform.rotation ).Normalized();
        transform.scale = space.ScaleVector( transform.scale );
    }
    for ( size_t s=0; s<rig.solvers.size(); ++s )
        ConvertSolver( rig.solvers[ s ], space );
    CORE::CDataNode converted( "document", GUCEF_DATATYPE_OBJECT );
    if ( !rig.Serialize( converted, settings ) )
    {
        problem = "the converted ik rig cannot be written";
        return false;
    }
    KeepForeignMembers( document, converted );
    document = converted;
    return true;
}

/*-------------------------------------------------------------------------*/

void
ConvertPoseOffsets( ANIMATION::CRetargeterDefinition::SPose& pose, const CSpaceConversion& space )
{GUCEF_TRACE;

    pose.rootTranslationOffset = space.Vector( pose.rootTranslationOffset );
    for ( GUCEF::map< CORE::CString, MATH::TFloat32Quaternion >::iterator i = pose.boneRotationOffsets.begin(); i != pose.boneRotationOffsets.end(); ++i )
        i->second = space.Rotation( i->second ).Normalized();
}

/*-------------------------------------------------------------------------*/

class SLengthVector
{
    public:

    const CSpaceConversion* space;
    MATH::TFloat32Vector3D operator()( const MATH::TFloat32Vector3D& v ) const { return space->Vector( v ); }
};

class SEulerVector
{
    public:

    const CSpaceConversion* space;
    MATH::TFloat32Vector3D operator()( const MATH::TFloat32Vector3D& v ) const { return space->EulerDegrees( v ); }
};

class SWeightVector
{
    public:

    const CSpaceConversion* space;
    MATH::TFloat32Vector3D operator()( const MATH::TFloat32Vector3D& v ) const { return MoveWeights( v, *space ); }
};

/*-------------------------------------------------------------------------*/

void
ConvertChainMembers( CORE::CDataNode& settings, const CSpaceConversion& space, bool ikChains )
{GUCEF_TRACE;

    CORE::CDataNode* chains = settings.FindChild( "chains" );
    if ( GUCEF_NULL == chains )
        return;
    SLengthVector length = { &space };
    SEulerVector euler = { &space };
    SWeightVector weights = { &space };
    for ( CORE::CDataNode* chain = chains->GetFirstChild(); GUCEF_NULL != chain; chain = chain->GetNext() )
    {
        if ( ikChains )
        {
            ConvertVectorMember( *chain, "staticOffset", length );
            ConvertVectorMember( *chain, "staticLocalOffset", length );
            ConvertVectorMember( *chain, "staticRotationOffset", euler );
            ConvertVectorMember( *chain, "blendToSourceWeights", weights );
        }
        else
            ConvertNumberMember( *chain, "staticAngularOffset", space.GetDeterminant() );
    }
}

/*-------------------------------------------------------------------------*/

void
ConvertOp( ANIMATION::CRetargeterDefinition::SOp& op, const CSpaceConversion& space )
{GUCEF_TRACE;

    SLengthVector length = { &space };
    SEulerVector euler = { &space };
    SWeightVector weights = { &space };
    CORE::CDataNode& settings = op.settings;
    if ( op.type == ANIMATION::CRetargeterDefinition::TypePelvisMotion )
    {
        ConvertVectorMember( settings, "translationOffset", length );
        ConvertVectorMember( settings, "rotationOffset", euler );
        ConvertVectorMember( settings, "blendToSourceTranslationWeights", weights );
    }
    else
    if ( op.type == ANIMATION::CRetargeterDefinition::TypeIkChains )
        ConvertChainMembers( settings, space, true );
    else
    if ( op.type == ANIMATION::CRetargeterDefinition::TypeAlignPoleVector )
        ConvertChainMembers( settings, space, false );
    else
    if ( op.type == ANIMATION::CRetargeterDefinition::TypeSpeedPlanting )
        ConvertNumberMember( settings, "speedThreshold", space.GetScale() );
    else
    if ( op.type == ANIMATION::CRetargeterDefinition::TypeStrideWarping )
    {
        ConvertNumberMember( settings, "sidewaysOffset", space.GetScale() );
        const CORE::CString direction = ANIMATION::CProceduralSetup::ReadText( settings, "forwardDirection" );
        if ( !direction.IsNULLOrEmpty() )
            settings.SetAttribute( "forwardDirection", MoveAxisName( direction, space ) );
    }
}

/*-------------------------------------------------------------------------*/

bool
ConvertRetargeter( CORE::CDataNode& document, const CSpaceConversion& space, CORE::CString& problem )
{GUCEF_TRACE;

    const CORE::CDataNodeSerializableSettings settings;
    ANIMATION::CRetargeterDefinition retargeter;
    if ( !retargeter.Deserialize( document, settings ) || !retargeter.Validate( problem ) )
    {
        if ( problem.IsNULLOrEmpty() )
            problem = "the retargeter document cannot be read";
        return false;
    }
    ConvertPoseOffsets( retargeter.sourcePose, space );
    ConvertPoseOffsets( retargeter.targetPose, space );
    for ( size_t o=0; o<retargeter.ops.size(); ++o )
        ConvertOp( retargeter.ops[ o ], space );
    CORE::CDataNode converted( "document", GUCEF_DATATYPE_OBJECT );
    if ( !retargeter.Serialize( converted, settings ) )
    {
        problem = "the converted retargeter cannot be written";
        return false;
    }
    KeepForeignMembers( document, converted );
    document = converted;
    return true;
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------*/

bool
CAssetRigDocument::ConvertSpace( const Float32* p, Float32 scale, Float32 determinant, CORE::CString& problem )
{GUCEF_TRACE;

    problem.Clear();
    const CSpaceConversion space( p, scale, determinant );
    if ( KindIkRig == kind )
        return ConvertIkRig( document, space, problem );
    if ( KindRetargeter == kind )
        return ConvertRetargeter( document, space, problem );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetRigDocument::SerializeFacts( CORE::CDataNode& node ) const
{GUCEF_TRACE;

    node.SetAttribute( "kind", kind );
    node.SetAttribute( "name", name );
    if ( !exportedPath.IsNULLOrEmpty() )
        node.SetAttribute( "file", exportedPath );
    CORE::CDataNode* referenceList = node.AddChild( "references", GUCEF_DATATYPE_ARRAY );
    for ( size_t r=0; r<references.size(); ++r )
        referenceList->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_STRING )->SetValue( CORE::CVariant( references[ r ] ) );

    // what the document holds, from its typed form
    const CORE::CDataNodeSerializableSettings settings;
    CORE::CString problem;
    if ( KindIkRig == kind )
    {
        ANIMATION::CIkRigDefinition rig;
        if ( rig.Deserialize( document, settings ) )
        {
            node.SetAttribute( "bones", (UInt32) rig.bones.size() );
            node.SetAttribute( "chains", (UInt32) rig.chains.size() );
            node.SetAttribute( "goals", (UInt32) rig.goals.size() );
            node.SetAttribute( "solvers", (UInt32) rig.solvers.size() );
        }
    }
    else
    if ( KindRetargeter == kind )
    {
        ANIMATION::CRetargeterDefinition retargeter;
        if ( retargeter.Deserialize( document, settings ) )
        {
            node.SetAttribute( "chainPairs", (UInt32) retargeter.chainMap.size() );
            node.SetAttribute( "ops", (UInt32) retargeter.ops.size() );
            node.SetAttribute( "sourceIkRig", retargeter.sourceIkRig );
            node.SetAttribute( "targetIkRig", retargeter.targetIkRig );
        }
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

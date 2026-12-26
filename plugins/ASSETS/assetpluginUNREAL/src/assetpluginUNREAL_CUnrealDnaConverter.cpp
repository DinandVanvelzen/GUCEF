/*
 *  assetpluginUNREAL: turns the DNA of a MetaHuman into a skinned face with blend shapes and a rig logic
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

#include <math.h>
#include <algorithm>

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNACONVERTER_H
#include "assetpluginUNREAL_CUnrealDnaConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNACONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALDNACONVERTER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H
#include "assetpluginUNREAL_CUnrealSkeletalMeshConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSKELETALMESHCONVERTER_H ? */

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

static const char* SourceName = "unreal";

/*-------------------------------------------------------------------------*/

CUnrealDnaConverter::SFaceResult::SFaceResult( void )
    : rootNode( 0 ), skinIndex( 0 ), holderNode( 0 ), meshFirst( 0 ), levelCount( 0 ), skinJointOfDnaJoint(), mergedJoints( 0 ), addedJoints( 0 )
    , morphTargets( 0 ), rigLogic( -1 ), headMaterial( -1 ), worldTranslations( false ), frameConverted( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealDnaConverter::GetMeshKind( const CORE::CString& meshName )
{GUCEF_TRACE;

    const Int32 lod = meshName.HasSubstr( "_lod" );
    return lod > 0 ? meshName.SubstrToIndex( (UInt32) lod, true ) : meshName;
}

/*-------------------------------------------------------------------------*/

void
CUnrealDnaConverter::ComputeNormals( const TFloatVector& positions, const TUInt32Vector& indices, TFloatVector& normals )
{GUCEF_TRACE;

    normals.assign( positions.size(), 0.0f );
    const size_t count = positions.size() / 3;
    for ( size_t t=0; t+2<indices.size(); t+=3 )
    {
        if ( indices[ t ] >= count || indices[ t + 1 ] >= count || indices[ t + 2 ] >= count )
            continue;
        const Float32* a = &positions[ (size_t) indices[ t ] * 3 ];
        const Float32* b = &positions[ (size_t) indices[ t + 1 ] * 3 ];
        const Float32* c = &positions[ (size_t) indices[ t + 2 ] * 3 ];
        const Float32 u[ 3 ] = { b[ 0 ] - a[ 0 ], b[ 1 ] - a[ 1 ], b[ 2 ] - a[ 2 ] };
        const Float32 v[ 3 ] = { c[ 0 ] - a[ 0 ], c[ 1 ] - a[ 1 ], c[ 2 ] - a[ 2 ] };
        // the cross product has the area of the triangle as its length: the weighting by area
        const Float32 n[ 3 ] = { u[ 1 ] * v[ 2 ] - u[ 2 ] * v[ 1 ], u[ 2 ] * v[ 0 ] - u[ 0 ] * v[ 2 ], u[ 0 ] * v[ 1 ] - u[ 1 ] * v[ 0 ] };
        for ( UInt32 k=0; k<3; ++k )
            for ( UInt32 a2=0; a2<3; ++a2 )
                normals[ (size_t) indices[ t + k ] * 3 + a2 ] += n[ a2 ];
    }
    for ( size_t v=0; v<count; ++v )
    {
        Float32* n = &normals[ v * 3 ];
        const Float32 length = sqrtf( n[ 0 ] * n[ 0 ] + n[ 1 ] * n[ 1 ] + n[ 2 ] * n[ 2 ] );
        if ( length > 0.0f )
            for ( UInt32 a=0; a<3; ++a )
                n[ a ] /= length;
    }
}

/*-------------------------------------------------------------------------*/

/** The matrix of a local pose: translation x, y, z and a rotation quaternion x, y, z, w */
static MATH::TFloat32Matrix4D
PoseMatrix( const Float32* translation, const Float32* rotation )
{GUCEF_TRACE;

    MATH::TFloat32Transform3D transform;
    transform.position = MATH::TFloat32Transform3D::TPositionVector( translation[ 0 ], translation[ 1 ], translation[ 2 ] );
    transform.rotation.x = rotation[ 0 ];
    transform.rotation.y = rotation[ 1 ];
    transform.rotation.z = rotation[ 2 ];
    transform.rotation.w = rotation[ 3 ];
    transform.scale.x = transform.scale.y = transform.scale.z = 1.0f;
    return transform.ToMatrix();
}

/*-------------------------------------------------------------------------*/

/** Orders joints by the depth of their place in the hierarchy */
struct SDepthLess
{
    const GUCEF::vector< UInt32 >* depth;
    explicit SDepthLess( const GUCEF::vector< UInt32 >& depths ) : depth( &depths ) {}
    bool operator()( UInt32 a, UInt32 b ) const { return (*depth)[ a ] < (*depth)[ b ]; }
};

/** The joints in an order that has every parent before its children; false for a hierarchy with a cycle */
static bool
OrderJoints( const CUnrealDnaReader::TUInt16Vector& hierarchy, GUCEF::vector< UInt32 >& order )
{GUCEF_TRACE;

    const size_t n = hierarchy.size();
    GUCEF::vector< UInt32 > depth( n, 0 );
    for ( size_t j=0; j<n; ++j )
    {
        size_t at = j;
        UInt32 steps = 0;
        while ( hierarchy[ at ] != at )
        {
            at = hierarchy[ at ];
            if ( ++steps > n )
                return false;
        }
        depth[ j ] = steps;
    }
    order.resize( n );
    for ( size_t j=0; j<n; ++j )
        order[ j ] = (UInt32) j;
    std::stable_sort( order.begin(), order.end(), SDepthLess( depth ) );
    return true;
}

/*-------------------------------------------------------------------------*/

/** How well the neutral pose of a DNA agrees with the joints the skin of the scene already has */
struct SPoseFit
{
    UInt32 matched;                 /**< joints of the DNA that the skin has */
    Float64 errorLocal;             /**< sum of the distances (cm) of the positions under the reading local to the parent */
    Float64 errorWorld;             /**< the same under the reading as world space */
    Float64 angleError;             /**< sum of the angles (radians) between the world rotations of the DNA and of the skin, on the local reading */
    GUCEF::vector< Float32 > frameOffsets;  /**< per matched joint the rotation O (row major, 9 values) with skin world rotation = DNA world rotation * O, on the local reading */

    SPoseFit( void ) : matched( 0 ), errorLocal( 0.0 ), errorWorld( 0.0 ), angleError( 0.0 ), frameOffsets() {}
};

/** Compares the neutral pose of 'rig' (translations, rotations as quaternions, engine axes) with the joints of the skin that have the name of a joint of the DNA */
static void
FitNeutralPose( const CUnrealDnaReader::SDefinition& definition, const GUCEF::vector< UInt32 >& order, const ASSETCONVERTER::CAssetRigLogic& rig,
                const GUCEF::map< CORE::CString, UInt32 >& jointByName, const ASSETCONVERTER::CAssetScene& scene, UInt32 skinIndex, SPoseFit& fit )
{GUCEF_TRACE;

    const size_t jointCount = definition.joints.size();
    GUCEF::vector< Float32 > quaternions( jointCount * 4 );
    for ( size_t j=0; j<jointCount; ++j )
        rig.GetNeutralRotation( (UInt32) j, &quaternions[ j * 4 ] );
    GUCEF::vector< MATH::TFloat32Matrix4D > local( jointCount ), rotations( jointCount );
    fit = SPoseFit();
    for ( size_t k=0; k<jointCount; ++k )
    {
        const UInt32 j = order[ k ];
        const UInt32 p = definition.jointHierarchy[ j ];
        const Float32* t = &rig.neutralTranslations[ (size_t) j * 3 ];
        const Float32 noTranslation[ 3 ] = { 0, 0, 0 };
        const MATH::TFloat32Matrix4D pose = PoseMatrix( t, &quaternions[ (size_t) j * 4 ] );
        const MATH::TFloat32Matrix4D rotation = PoseMatrix( noTranslation, &quaternions[ (size_t) j * 4 ] );
        local[ j ] = p == j ? pose : local[ p ] * pose;
        rotations[ j ] = p == j ? rotation : rotations[ p ] * rotation;
        GUCEF::map< CORE::CString, UInt32 >::const_iterator found = jointByName.find( definition.joints[ j ].Lowercase() );
        if ( found == jointByName.end() )
            continue;
        const MATH::TFloat32Matrix4D actual = scene.GetWorldMatrix( scene.m_skins[ skinIndex ].joints[ (*found).second ] );
        Float64 dl = 0.0, dw = 0.0, trace = 0.0;
        for ( UInt32 a=0; a<3; ++a )
        {
            dl += ( actual( a, 3 ) - local[ j ]( a, 3 ) ) * ( actual( a, 3 ) - local[ j ]( a, 3 ) );
            dw += ( actual( a, 3 ) - t[ a ] ) * ( actual( a, 3 ) - t[ a ] );
            for ( UInt32 b=0; b<3; ++b )
                trace += actual( a, b ) * rotations[ j ]( a, b );
        }
        const Float64 cosine = std::max( -1.0, std::min( 1.0, ( trace - 1.0 ) * 0.5 ) );
        // the offset of the frames: O = (DNA world rotation)^T * (rotation of the skin joint, without its scale)
        Float64 columnLength[ 3 ];
        for ( UInt32 b=0; b<3; ++b )
        {
            columnLength[ b ] = sqrt( (Float64) actual( 0, b ) * actual( 0, b ) + (Float64) actual( 1, b ) * actual( 1, b ) + (Float64) actual( 2, b ) * actual( 2, b ) );
            if ( columnLength[ b ] <= 0.0 )
                columnLength[ b ] = 1.0;
        }
        for ( UInt32 r=0; r<3; ++r )
            for ( UInt32 b=0; b<3; ++b )
            {
                Float64 sum = 0.0;
                for ( UInt32 a=0; a<3; ++a )
                    sum += (Float64) rotations[ j ]( a, r ) * actual( a, b ) / columnLength[ b ];
                fit.frameOffsets.push_back( (Float32) sum );
            }
        fit.errorLocal += sqrt( dl );
        fit.errorWorld += sqrt( dw );
        fit.angleError += acos( cosine );
        ++fit.matched;
    }
}

/*-------------------------------------------------------------------------*/

/** How well the neutral pose of a DNA agrees with the vertices that only one joint of the DNA moves */
struct SVertexFit
{
    UInt32 joints;                  /**< joints that are the only influence on at least MinVertices vertices of the first level */
    Float64 errorLocal;             /**< sum of the distances (cm) of those joints to the centre of their vertices under the reading local to the parent */
    Float64 errorWorld;             /**< the same under the reading as world space */

    SVertexFit( void ) : joints( 0 ), errorLocal( 0.0 ), errorWorld( 0.0 ) {}
};

/**
 *  A DNA that shares no joint with a skin can still say how its neutral translations are to be read: the positions of the neutral mesh are in
 *  world space, and a joint that alone moves a set of vertices (an eye, the teeth of the jaw) lies in the middle of that set. The reading under
 *  which the joints lie closest to the middle of their vertices is the one of the DNA.
 */
static void
FitNeutralPoseToVertices( const CUnrealDnaReader& dna, const GUCEF::vector< UInt32 >& order, const ASSETCONVERTER::CAssetRigLogic& rig, SVertexFit& fit )
{GUCEF_TRACE;

    static const UInt32 MinVertices = 8;
    fit = SVertexFit();
    const CUnrealDnaReader::SDefinition& definition = dna.GetDefinition();
    const size_t jointCount = definition.joints.size();
    if ( !dna.HasGeometry() || definition.meshLods.lods.empty() || definition.meshLods.lods[ 0 ] >= definition.meshLods.indices.size() )
        return;
    GUCEF::vector< Float64 > sums( jointCount * 3, 0.0 );
    GUCEF::vector< UInt32 > counts( jointCount, 0 );
    const CUnrealDnaReader::TUInt16Vector& meshes = definition.meshLods.indices[ definition.meshLods.lods[ 0 ] ];
    for ( size_t i=0; i<meshes.size(); ++i )
    {
        if ( meshes[ i ] >= dna.GetMeshes().size() )
            continue;
        const CUnrealDnaReader::SMesh& mesh = dna.GetMeshes()[ meshes[ i ] ];
        const UInt32 positionCount = mesh.GetPositionCount();
        if ( mesh.skinStarts.size() != (size_t) positionCount + 1 )
            continue;
        for ( UInt32 p=0; p<positionCount; ++p )
            for ( UInt32 k=mesh.skinStarts[ p ]; k<mesh.skinStarts[ p + 1 ] && k<mesh.skinWeights.size() && k<mesh.skinJoints.size(); ++k )
                if ( mesh.skinWeights[ k ] >= 0.99f && mesh.skinJoints[ k ] < jointCount )
                {
                    const UInt32 j = mesh.skinJoints[ k ];
                    sums[ (size_t) j * 3 ] += mesh.positions[ 0 ][ p ];
                    sums[ (size_t) j * 3 + 1 ] += mesh.positions[ 2 ][ p ];      // (x, y, z) of the DNA is (x, z, y) in the engine
                    sums[ (size_t) j * 3 + 2 ] += mesh.positions[ 1 ][ p ];
                    ++counts[ j ];
                }
    }
    GUCEF::vector< Float32 > quaternions( jointCount * 4 );
    for ( size_t j=0; j<jointCount; ++j )
        rig.GetNeutralRotation( (UInt32) j, &quaternions[ j * 4 ] );
    GUCEF::vector< MATH::TFloat32Matrix4D > local( jointCount );
    for ( size_t k=0; k<jointCount; ++k )
    {
        const UInt32 j = order[ k ];
        const UInt32 p = definition.jointHierarchy[ j ];
        const Float32* t = &rig.neutralTranslations[ (size_t) j * 3 ];
        const MATH::TFloat32Matrix4D pose = PoseMatrix( t, &quaternions[ (size_t) j * 4 ] );
        local[ j ] = p == j ? pose : local[ p ] * pose;
        if ( counts[ j ] < MinVertices )
            continue;
        Float64 dl = 0.0, dw = 0.0;
        for ( UInt32 a=0; a<3; ++a )
        {
            const Float64 centre = sums[ (size_t) j * 3 + a ] / counts[ j ];
            dl += ( centre - local[ j ]( a, 3 ) ) * ( centre - local[ j ]( a, 3 ) );
            dw += ( centre - t[ a ] ) * ( centre - t[ a ] );
        }
        fit.errorLocal += sqrt( dl );
        fit.errorWorld += sqrt( dw );
        ++fit.joints;
    }
}

/*-------------------------------------------------------------------------*/

/** The angle in degrees of the rotation A^T * B of two row major 3x3 rotation matrices */
static Float64
AngleBetween( const Float32* a, const Float32* b )
{GUCEF_TRACE;

    Float64 trace = 0.0;
    for ( UInt32 i=0; i<9; ++i )
        trace += (Float64) a[ i ] * b[ i ];
    return acos( std::max( -1.0, std::min( 1.0, ( trace - 1.0 ) * 0.5 ) ) ) * 180.0 / 3.14159265358979;
}

enum EFrameOffset
{
    FRAMEOFFSET_NONE = 0,       /**< no joint to measure, or the joints do not agree on one rotation of a signed permutation */
    FRAMEOFFSET_IDENTITY,       /**< the frames of the skin are those of the DNA */
    FRAMEOFFSET_CONSTANT        /**< one rotation, a turn by multiples of 90 degrees about the axes, for every joint */
};

/**
 *  The rotation O that turns the frame of every joint of the DNA into the frame of the joint of the skin of that name. It must be
 *  the same for all joints (within 'tolerance' degrees) and map axes onto axes, so that rows of the joint matrix convert exactly.
 *  'offset' receives O row major, snapped to entries of 0, 1 and -1; 'deviation' the largest angle in degrees between the O of a joint and the first.
 */
static EFrameOffset
DeriveFrameOffset( const SPoseFit& fit, Float64 tolerance, Float32 offset[ 9 ], Float64& deviation )
{GUCEF_TRACE;

    deviation = 0.0;
    if ( 0 == fit.matched || fit.frameOffsets.size() != (size_t) fit.matched * 9 )
        return FRAMEOFFSET_NONE;
    for ( UInt32 m=1; m<fit.matched; ++m )
        deviation = std::max( deviation, AngleBetween( &fit.frameOffsets[ 0 ], &fit.frameOffsets[ (size_t) m * 9 ] ) );
    if ( deviation > tolerance )
        return FRAMEOFFSET_NONE;
    // an exact signed permutation: one entry of absolute value 1 per row and per column
    UInt32 columnUsed = 0;
    for ( UInt32 r=0; r<3; ++r )
    {
        UInt32 best = 0;
        for ( UInt32 c=1; c<3; ++c )
            if ( fabsf( fit.frameOffsets[ r * 3 + c ] ) > fabsf( fit.frameOffsets[ r * 3 + best ] ) )
                best = c;
        if ( fabsf( fit.frameOffsets[ r * 3 + best ] ) < 0.999f || ( columnUsed & ( 1u << best ) ) )
            return FRAMEOFFSET_NONE;
        columnUsed |= 1u << best;
        for ( UInt32 c=0; c<3; ++c )
            offset[ r * 3 + c ] = c == best ? ( fit.frameOffsets[ r * 3 + best ] > 0.0f ? 1.0f : -1.0f ) : 0.0f;
    }
    const Float32 determinant = offset[ 0 ] * ( offset[ 4 ] * offset[ 8 ] - offset[ 5 ] * offset[ 7 ] ) - offset[ 1 ] * ( offset[ 3 ] * offset[ 8 ] - offset[ 5 ] * offset[ 6 ] ) + offset[ 2 ] * ( offset[ 3 ] * offset[ 7 ] - offset[ 4 ] * offset[ 6 ] );
    if ( determinant < 0.5f )
        return FRAMEOFFSET_NONE;
    return ( 1.0f == offset[ 0 ] && 1.0f == offset[ 4 ] && 1.0f == offset[ 8 ] ) ? FRAMEOFFSET_IDENTITY : FRAMEOFFSET_CONSTANT;
}

/** The quaternion xyzw of a rotation matrix (row major) */
static void
MatrixToQuaternion( const Float32 m[ 9 ], Float32 q[ 4 ] )
{GUCEF_TRACE;

    const Float32 trace = m[ 0 ] + m[ 4 ] + m[ 8 ];
    if ( trace > 0.0f )
    {
        const Float32 s = sqrtf( trace + 1.0f ) * 2.0f;
        q[ 3 ] = 0.25f * s;
        q[ 0 ] = ( m[ 7 ] - m[ 5 ] ) / s;
        q[ 1 ] = ( m[ 2 ] - m[ 6 ] ) / s;
        q[ 2 ] = ( m[ 3 ] - m[ 1 ] ) / s;
    }
    else if ( m[ 0 ] > m[ 4 ] && m[ 0 ] > m[ 8 ] )
    {
        const Float32 s = sqrtf( 1.0f + m[ 0 ] - m[ 4 ] - m[ 8 ] ) * 2.0f;
        q[ 3 ] = ( m[ 7 ] - m[ 5 ] ) / s;
        q[ 0 ] = 0.25f * s;
        q[ 1 ] = ( m[ 1 ] + m[ 3 ] ) / s;
        q[ 2 ] = ( m[ 2 ] + m[ 6 ] ) / s;
    }
    else if ( m[ 4 ] > m[ 8 ] )
    {
        const Float32 s = sqrtf( 1.0f + m[ 4 ] - m[ 0 ] - m[ 8 ] ) * 2.0f;
        q[ 3 ] = ( m[ 2 ] - m[ 6 ] ) / s;
        q[ 0 ] = ( m[ 1 ] + m[ 3 ] ) / s;
        q[ 1 ] = 0.25f * s;
        q[ 2 ] = ( m[ 5 ] + m[ 7 ] ) / s;
    }
    else
    {
        const Float32 s = sqrtf( 1.0f + m[ 8 ] - m[ 0 ] - m[ 4 ] ) * 2.0f;
        q[ 3 ] = ( m[ 3 ] - m[ 1 ] ) / s;
        q[ 0 ] = ( m[ 2 ] + m[ 6 ] ) / s;
        q[ 1 ] = ( m[ 5 ] + m[ 7 ] ) / s;
        q[ 2 ] = 0.25f * s;
    }
}

/**
 *  The number of joints without parent in the DNA that have a rotation row of the joint matrix with a value that is not 0 (a joint that is
 *  not a quaternion joint: those compose their rotation delta on the neutral rotation). Turning the neutral rotation of such a joint by O only
 *  on the right is exact for a rotation that is the neutral one alone, not for Euler angles that are summed with rows.
 */
static UInt32
CountRootsWithRotationRows( const ASSETCONVERTER::CAssetRigLogic& rig, const CUnrealDnaReader::SDefinition& definition )
{GUCEF_TRACE;

    GUCEF::vector< UInt32 > found;
    for ( size_t g=0; g<rig.jointGroups.size(); ++g )
    {
        const ASSETCONVERTER::CAssetRigLogic::SJointGroup& group = rig.jointGroups[ g ];
        const size_t columns = group.inputs.size();
        for ( size_t r=0; r<group.outputs.size(); ++r )
        {
            const UInt32 joint = group.outputs[ r ] / ASSETCONVERTER::CAssetRigLogic::OutputsPerJoint;
            const UInt32 attribute = group.outputs[ r ] % ASSETCONVERTER::CAssetRigLogic::OutputsPerJoint;
            if ( attribute < 3 || attribute > 5 || joint >= definition.joints.size() || definition.jointHierarchy[ joint ] != joint )
                continue;
            if ( joint < rig.jointRotationRepresentations.size() && 1 == rig.jointRotationRepresentations[ joint ] )
                continue;
            bool nonZero = false;
            for ( size_t c=0; c<columns && !nonZero && ( r + 1 ) * columns <= group.values.size(); ++c )
                nonZero = 0.0f != group.values[ r * columns + c ];
            if ( nonZero )
            {
                bool listed = false;
                for ( size_t f=0; f<found.size(); ++f )
                    listed = listed || found[ f ] == joint;
                if ( !listed )
                    found.push_back( joint );
            }
        }
    }
    return (UInt32) found.size();
}

/**
 *  Puts the rig in the frames of the skin: every joint frame of the skin is the frame of the DNA turned by O (skin = DNA * O), so a pose
 *  in the parent frame of the DNA, v, is O^T v in the frame of the skin and a rotation R is O^T R O: the neutral translations and rotations,
 *  and the translation, rotation and scale rows of the joint matrix. A joint without parent in the DNA has its pose in the space of the scene,
 *  not in a frame of a parent: its translation stays and its rotation is turned by O only on the right.
 */
static void
ConvertRigToSkinFrames( ASSETCONVERTER::CAssetRigLogic& rig, const CUnrealDnaReader::SDefinition& definition, const Float32 offset[ 9 ] )
{GUCEF_TRACE;

    GUCEF::vector< Float32 > rootTranslations;
    for ( size_t j=0; j<definition.joints.size(); ++j )
        if ( definition.jointHierarchy[ j ] == j )
            rootTranslations.insert( rootTranslations.end(), &rig.neutralTranslations[ j * 3 ], &rig.neutralTranslations[ j * 3 ] + 3 );
    Float32 transposed[ 9 ];    // column major P with P v = O^T v: P( r, k ) = O( k, r )
    for ( UInt32 r=0; r<3; ++r )
        for ( UInt32 k=0; k<3; ++k )
            transposed[ r + 3 * k ] = offset[ k * 3 + r ];
    rig.ConvertSpace( transposed, 1.0f, 1.0f );

    Float32 offsetQuaternion[ 4 ];
    MatrixToQuaternion( offset, offsetQuaternion );
    size_t root = 0;
    for ( size_t j=0; j<definition.joints.size(); ++j )
    {
        if ( definition.jointHierarchy[ j ] != j )
            continue;
        for ( UInt32 a=0; a<3; ++a )
            rig.neutralTranslations[ j * 3 + a ] = rootTranslations[ root * 3 + a ];
        ++root;
        // O^T R O turned into R O: O * (O^T R O)
        Float32 converted[ 4 ], product[ 4 ];
        rig.GetNeutralRotation( (UInt32) j, converted );
        const Float32* b = converted;
        const Float32* a = offsetQuaternion;
        product[ 0 ] = a[ 3 ] * b[ 0 ] + a[ 0 ] * b[ 3 ] + a[ 1 ] * b[ 2 ] - a[ 2 ] * b[ 1 ];
        product[ 1 ] = a[ 3 ] * b[ 1 ] - a[ 0 ] * b[ 2 ] + a[ 1 ] * b[ 3 ] + a[ 2 ] * b[ 0 ];
        product[ 2 ] = a[ 3 ] * b[ 2 ] + a[ 0 ] * b[ 1 ] - a[ 1 ] * b[ 0 ] + a[ 2 ] * b[ 3 ];
        product[ 3 ] = a[ 3 ] * b[ 3 ] - a[ 0 ] * b[ 0 ] - a[ 1 ] * b[ 1 ] - a[ 2 ] * b[ 2 ];
        rig.SetNeutralRotation( (UInt32) j, product );
    }
}

/*-------------------------------------------------------------------------*/

/** One mesh of the DNA as a submesh of the scene: the vertices are the layouts, the faces fans, the skin by position */
typedef GUCEF::vector< Float32 > TFloatVector;

static bool
BuildSubMesh( const CUnrealDnaReader::SMesh& source, const CUnrealDnaReader::SDefinition& definition, const GUCEF::vector< UInt32 >& skinJoint, ASSETCONVERTER::CAssetSubMesh& out, UInt32& morphCount )
{GUCEF_TRACE;

    const UInt32 vertexCount = (UInt32) source.layoutPositions.size();
    const UInt32 positionCount = source.GetPositionCount();
    out.m_positions.resize( (size_t) vertexCount * 3 );
    out.m_normals.resize( (size_t) vertexCount * 3 );
    out.m_uvSets[ 0 ].resize( (size_t) vertexCount * 2 );
    const UInt32 normalCount = (UInt32) source.normals[ 0 ].size();
    const UInt32 texCoordCount = (UInt32) source.texCoords[ 0 ].size();
    for ( UInt32 v=0; v<vertexCount; ++v )
    {
        const UInt32 p = source.layoutPositions[ v ], t = source.layoutTexCoords[ v ], n = source.layoutNormals[ v ];
        if ( p >= positionCount || t >= texCoordCount || n >= normalCount )
            return false;
        // (x, y, z) of the DNA is (x, z, y) of the engine; the V of the texture coordinates runs down in the engine
        out.m_positions[ v * 3 ] = source.positions[ 0 ][ p ];
        out.m_positions[ v * 3 + 1 ] = source.positions[ 2 ][ p ];
        out.m_positions[ v * 3 + 2 ] = source.positions[ 1 ][ p ];
        out.m_normals[ v * 3 ] = source.normals[ 0 ][ n ];
        out.m_normals[ v * 3 + 1 ] = source.normals[ 2 ][ n ];
        out.m_normals[ v * 3 + 2 ] = source.normals[ 1 ][ n ];
        out.m_uvSets[ 0 ][ v * 2 ] = source.texCoords[ 0 ][ t ];
        out.m_uvSets[ 0 ][ v * 2 + 1 ] = 1.0f - source.texCoords[ 1 ][ t ];
    }
    for ( UInt32 f=0; f<source.GetFaceCount(); ++f )
    {
        const UInt32 first = source.faceStarts[ f ];
        const UInt32 corners = source.faceStarts[ f + 1 ] - first;
        for ( UInt32 k=1; k+1<corners; ++k )
        {
            // the axis swap (x, y, z) -> (x, z, y) mirrors the mesh: the corner order is reversed so the front side stays the outside
            const UInt32 c[ 3 ] = { source.faceCorners[ first ], source.faceCorners[ first + k + 1 ], source.faceCorners[ first + k ] };
            for ( UInt32 i=0; i<3; ++i )
            {
                if ( c[ i ] >= vertexCount )
                    return false;
                out.m_indices.push_back( c[ i ] );
            }
        }
    }

    // the skin: by position, all the influences the DNA has
    if ( source.skinStarts.size() == (size_t) positionCount + 1 )
    {
        UInt32 influences = source.maxInfluences;
        for ( UInt32 p=0; p<positionCount; ++p )
            influences = std::max( influences, source.skinStarts[ p + 1 ] - source.skinStarts[ p ] );
        if ( influences > 0 )
        {
            out.m_influencesPerVertex = influences;
            out.m_joints.assign( (size_t) vertexCount * influences, 0 );
            out.m_weights.assign( (size_t) vertexCount * influences, 0.0f );
            for ( UInt32 v=0; v<vertexCount; ++v )
            {
                const UInt32 p = source.layoutPositions[ v ];
                UInt32 slot = 0;
                for ( UInt32 k=source.skinStarts[ p ]; k<source.skinStarts[ p + 1 ]; ++k )
                {
                    if ( source.skinJoints[ k ] >= skinJoint.size() )
                        return false;
                    out.m_joints[ (size_t) v * influences + slot ] = skinJoint[ source.skinJoints[ k ] ];
                    out.m_weights[ (size_t) v * influences + slot ] = source.skinWeights[ k ];
                    ++slot;
                }
            }
        }
    }

    // the blend shape targets: the deltas of the positions to the vertices that use them; the normals by recomputing them
    if ( !source.targets.empty() )
    {
        TFloatVector baseNormals;
        CUnrealDnaConverter::ComputeNormals( out.m_positions, out.m_indices, baseNormals );
        for ( size_t t=0; t<source.targets.size(); ++t )
        {
            const CUnrealDnaReader::SBlendShapeTarget& target = source.targets[ t ];
            TFloatVector delta( (size_t) positionCount * 3, 0.0f );
            for ( size_t e=0; e<target.vertices.size(); ++e )
            {
                if ( target.vertices[ e ] >= positionCount )
                    return false;
                const size_t p = target.vertices[ e ];
                delta[ p * 3 ] = target.deltas[ 0 ][ e ];
                delta[ p * 3 + 1 ] = target.deltas[ 2 ][ e ];
                delta[ p * 3 + 2 ] = target.deltas[ 1 ][ e ];
            }
            ASSETCONVERTER::CAssetMorphTarget morph;
            morph.name = target.channel < definition.blendShapes.size() ? definition.blendShapes[ target.channel ] : "blendShape" + CORE::UInt32ToString( target.channel );
            morph.positionDeltas.resize( (size_t) vertexCount * 3 );
            TFloatVector moved( out.m_positions );
            for ( UInt32 v=0; v<vertexCount; ++v )
                for ( UInt32 a=0; a<3; ++a )
                {
                    morph.positionDeltas[ v * 3 + a ] = delta[ (size_t) source.layoutPositions[ v ] * 3 + a ];
                    moved[ v * 3 + a ] += morph.positionDeltas[ v * 3 + a ];
                }
            TFloatVector movedNormals;
            CUnrealDnaConverter::ComputeNormals( moved, out.m_indices, movedNormals );
            morph.normalDeltas.resize( movedNormals.size() );
            for ( size_t i=0; i<movedNormals.size(); ++i )
                morph.normalDeltas[ i ] = movedNormals[ i ] - baseNormals[ i ];
            out.m_morphTargets.push_back( morph );
            ++morphCount;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The indices of a LOD mapping at 'lod' (the 'lods' entry names the list), empty past the mapping */
static CUnrealDnaReader::TUInt16Vector
IndicesAtLod( const CUnrealDnaReader::SLodMapping& mapping, size_t lod )
{GUCEF_TRACE;
    if ( lod >= mapping.lods.size() || mapping.lods[ lod ] >= mapping.indices.size() )
        return CUnrealDnaReader::TUInt16Vector();
    return mapping.indices[ mapping.lods[ lod ] ];
}

/*-------------------------------------------------------------------------*/

/**
 *  Leaves out the ML joint rotation attributes that are Euler angles into a joint with Euler angles, with a warning that names them: RigLogic
 *  runs them through its quaternion adapter, which reads 4 values of a 3 value attribute, which the public source does not define
 */
static void
RefuseEulerIntoEulerRotations( ASSETCONVERTER::CAssetRigLogic& rig, ASSETCONVERTER::CConversionReport& report, const CORE::CString& subject )
{GUCEF_TRACE;

    typedef ANIMATION::CRigLogicDefinition D;
    D::SMlBehavior& ml = rig.ml;
    const size_t pairs = ml.jointParameterKeys.size() < ml.jointParameterValues.size() ? ml.jointParameterKeys.size() : ml.jointParameterValues.size();
    bool quaternionValues = false;
    for ( size_t i=0; i<pairs; ++i )
        if ( D::MLJOINTPARAMETER_ROTATIONTYPE == ml.jointParameterKeys[ i ] && ml.jointParameterValues[ i ] <= D::ROTATION_QUATERNION )
        {
            quaternionValues = D::ROTATION_QUATERNION == ml.jointParameterValues[ i ];
            break;
        }
    if ( quaternionValues )
        return;
    const UInt32 attributeCount = 9;
    D::TUInt16Vector inputs, outputs;
    UInt32 refused = 0;
    for ( size_t i=0; i<ml.jointInputs.size() && i<ml.jointOutputs.size(); ++i )
    {
        const UInt32 joint = ml.jointOutputs[ i ] / attributeCount;
        const UInt32 attribute = ml.jointOutputs[ i ] % attributeCount;
        const bool quaternionJoint = joint < rig.jointRotationRepresentations.size() && D::ROTATION_QUATERNION == rig.jointRotationRepresentations[ joint ];
        if ( attribute >= 3 && attribute < 6 && !quaternionJoint )
        {
            ++refused;
            continue;
        }
        inputs.push_back( ml.jointInputs[ i ] );
        outputs.push_back( ml.jointOutputs[ i ] );
    }
    if ( 0 == refused )
        return;
    ml.jointInputs = inputs;
    ml.jointOutputs = outputs;
    report.AddWarning( SourceName, subject, "The DNA layer mlbe has " + CORE::UInt32ToString( refused ) + " machine learned joint rotation attributes of Euler angles into joints with Euler angles: "
                       "left out, since RigLogic runs them through its quaternion adapter, which reads 4 values of a 3 value attribute, and the public source defines no other evaluation" );
}

/*-------------------------------------------------------------------------*/

/**
 *  The machine learned behaviour of the DNA in the form of the runtime, as the DNA reader of RigLogic presents it: the operation sets of
 *  mlbe when it holds types (with its joints), else, when mlbh holds networks, one type of 3 sets with an operation per network: set 0
 *  gathers the inputs of the network, set 1 runs it (depending on its gather), set 2 scatters its outputs (depending on it), each set
 *  with the LOD mapping of the networks; the joints of mlbe are not used then. The ML joints get the coordinate system, rotation unit and
 *  joint LOD mapping of the DNA. The mask of a network is the first mesh region (meshes
 *  in order, regions in order) that lists it; the regions are named "<mesh>/<region>".
 */
static void
BuildMachineLearning( const CUnrealDnaReader& dna, UInt32 lodCount, ANIMATION::CRigLogicDefinition::SMlBehavior& ml )
{GUCEF_TRACE;

    typedef ANIMATION::CRigLogicDefinition D;
    const CUnrealDnaReader::SMachineLearning& source = dna.GetMachineLearning();
    ml = D::SMlBehavior();
    const size_t meshCount = dna.HasDefinition() ? dna.GetDefinition().meshes.size() : 0;
    const size_t regionMeshes = meshCount < source.regionNames.size() ? meshCount : source.regionNames.size();
    for ( size_t m=0; m<regionMeshes; ++m )
        for ( size_t r=0; r<source.regionNames[ m ].size(); ++r )
            ml.regionNames.push_back( dna.GetDefinition().meshes[ m ] + "/" + source.regionNames[ m ][ r ] );
    for ( size_t n=0; n<source.networks.size(); ++n )
    {
        D::SMlNetwork network;
        network.layers = source.networks[ n ].layers;
        UInt32 flat = 0;
        for ( size_t m=0; m<regionMeshes && D::InvalidIndex == network.maskIndex; ++m )
            for ( size_t r=0; r<source.regionNames[ m ].size() && D::InvalidIndex == network.maskIndex; ++r, ++flat )
                if ( m < source.regionNetworks.size() && r < source.regionNetworks[ m ].size() )
                    for ( size_t k=0; k<source.regionNetworks[ m ][ r ].size(); ++k )
                        if ( source.regionNetworks[ m ][ r ][ k ] == n )
                            network.maskIndex = flat;
        ml.networks.push_back( network );
    }
    if ( !source.types.empty() )
    {
        for ( size_t t=0; t<source.types.size(); ++t )
        {
            D::SMlType type;
            for ( size_t s=0; s<source.types[ t ].sets.size(); ++s )
            {
                D::SMlOperationSet set;
                set.operations = source.types[ t ].sets[ s ];
                for ( UInt32 lod=0; lod<lodCount; ++lod )
                    set.lodOperations.push_back( s < source.types[ t ].setLods.size() ? IndicesAtLod( source.types[ t ].setLods[ s ], lod ) : CUnrealDnaReader::TUInt16Vector() );
                type.sets.push_back( set );
            }
            ml.types.push_back( type );
        }
        ml.jointInputs = source.jointInputs;
        ml.jointOutputs = source.jointOutputs;
        ml.jointParameterKeys = source.jointParameterKeys;
        ml.jointParameterValues = source.jointParameterValues;
        if ( !ml.jointInputs.empty() )
        {
            // the axes, the rotation unit and the joint LOD mapping of the DNA, which the ML joints are evaluated against
            const CUnrealDnaReader::SDescriptor& descriptor = dna.GetDescriptor();
            ml.coordinateSystem.assign( descriptor.coordinateSystem, descriptor.coordinateSystem + 3 );
            ml.rotationsInRadians = 1 == descriptor.rotationUnit;
            if ( dna.HasDefinition() )
                for ( UInt32 lod=0; lod<lodCount; ++lod )
                    ml.lodJoints.push_back( IndicesAtLod( dna.GetDefinition().jointLods, lod ) );
        }
    }
    else if ( !source.networks.empty() )
    {
        D::SMlType type;
        type.sets.resize( 3 );
        for ( size_t n=0; n<source.networks.size(); ++n )
        {
            D::SMlOperation gather, mlp, scatter;
            gather.type = D::MLOPERATION_GATHER;
            gather.parameters.assign( source.networks[ n ].inputIndices.begin(), source.networks[ n ].inputIndices.end() );
            mlp.type = D::MLOPERATION_MLP;
            mlp.parameters.push_back( (UInt32) n );
            mlp.dependencySets.push_back( 0 );
            mlp.dependencyOperations.push_back( (UInt16) n );
            scatter.type = D::MLOPERATION_SCATTER;
            scatter.parameters.assign( source.networks[ n ].outputIndices.begin(), source.networks[ n ].outputIndices.end() );
            scatter.dependencySets.push_back( 1 );
            scatter.dependencyOperations.push_back( (UInt16) n );
            type.sets[ 0 ].operations.push_back( gather );
            type.sets[ 1 ].operations.push_back( mlp );
            type.sets[ 2 ].operations.push_back( scatter );
        }
        for ( size_t s=0; s<3; ++s )
            for ( UInt32 lod=0; lod<lodCount; ++lod )
                type.sets[ s ].lodOperations.push_back( IndicesAtLod( source.networkLods, lod ) );
        ml.types.push_back( type );
    }
}

/*-------------------------------------------------------------------------*/

/**
 *  The joint matrix of a DNA lists only the rows that have values: an output that no input moves is left out, so a triple
 *  (the translation, the rotation or the scale of a joint) can have one or two rows. Converting the axes recombines the three
 *  rows of a triple, so the rows that are not there are added as rows of zeros, in the group of the other rows of the triple, right
 *  after the last of them (in the levels of detail that use that row).
 *  @return the number of rows that were added
 */
static UInt32
CompleteTriples( ASSETCONVERTER::CAssetRigLogic& rig )
{GUCEF_TRACE;

    UInt32 added = 0;
    for ( size_t g=0; g<rig.jointGroups.size(); ++g )
    {
        ASSETCONVERTER::CAssetRigLogic::SJointGroup& group = rig.jointGroups[ g ];
        const size_t columns = group.inputs.size();
        if ( group.values.size() != group.outputs.size() * columns )
            continue;
        for ( size_t r=0; r<group.outputs.size(); ++r )
        {
            const UInt32 base = ( group.outputs[ r ] / 3 ) * 3;
            for ( UInt32 k=0; k<3; ++k )
            {
                if ( std::find( group.outputs.begin(), group.outputs.end(), (UInt16) ( base + k ) ) != group.outputs.end() )
                    continue;
                // the new row follows the last row of its triple that is in the group; the levels of detail that use that row use it too
                size_t last = r;
                for ( size_t o=0; o<group.outputs.size(); ++o )
                    if ( group.outputs[ o ] / 3 == base / 3 && o > last )
                        last = o;
                group.outputs.insert( group.outputs.begin() + last + 1, (UInt16) ( base + k ) );
                group.values.insert( group.values.begin() + ( last + 1 ) * columns, columns, 0.0f );
                for ( size_t l=0; l<group.lods.size(); ++l )
                    if ( group.lods[ l ] > last )
                        ++group.lods[ l ];
                ++added;
            }
        }
    }
    return added;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaConverter::AddFace( const CUnrealDnaReader& dna                          ,
                              const CORE::CString& characterName                   ,
                              const CUnrealCharacterAssembler::SResult* assembly   ,
                              ASSETCONVERTER::CAssetScene& scene                   ,
                              ASSETCONVERTER::CConversionReport& report            ,
                              SFaceResult& out                                     )
{GUCEF_TRACE;

    return AddDna( dna, characterName, assembly, false, scene, report, out );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaConverter::AddBodyRig( const CUnrealDnaReader& dna                          ,
                                 const CORE::CString& characterName                   ,
                                 const CUnrealCharacterAssembler::SResult& assembly   ,
                                 ASSETCONVERTER::CAssetScene& scene                   ,
                                 ASSETCONVERTER::CConversionReport& report            ,
                                 SFaceResult& out                                     )
{GUCEF_TRACE;

    return AddDna( dna, characterName, &assembly, true, scene, report, out );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealDnaConverter::AddDna( const CUnrealDnaReader& dna                          ,
                             const CORE::CString& characterName                   ,
                             const CUnrealCharacterAssembler::SResult* assembly   ,
                             bool rigOnly                                         ,
                             ASSETCONVERTER::CAssetScene& scene                   ,
                             ASSETCONVERTER::CConversionReport& report            ,
                             SFaceResult& out                                     )
{GUCEF_TRACE;

    out = SFaceResult();
    const CORE::CString subject = characterName + ( rigOnly ? " body DNA" : " face DNA" );
    const CUnrealDnaReader::SDescriptor& descriptor = dna.GetDescriptor();
    if ( !dna.HasDefinition() || ( !rigOnly && !dna.HasGeometry() ) )
    {
        report.AddError( SourceName, subject, "The DNA has no " + CORE::CString( dna.HasDefinition() ? "geometry" : "definition" ) + " layer: no " + CORE::CString( rigOnly ? "rig" : "face" ) + " can be made from it" );
        return false;
    }
    if ( rigOnly && GUCEF_NULL == assembly )
    {
        report.AddError( SourceName, subject, "The rig of a body DNA is put on the skin of an assembled character, there is none" );
        return false;
    }
    if ( 0 != descriptor.translationUnit || 0 != descriptor.rotationUnit )
    {
        report.AddError( SourceName, subject, "The DNA states its units as translation " + CORE::UInt32ToString( descriptor.translationUnit ) + " and rotation " + CORE::UInt32ToString( descriptor.rotationUnit ) +
                         ": only centimetres and degrees (0 and 0) are converted" );
        return false;
    }
    if ( 0 != descriptor.coordinateSystem[ 0 ] || 2 != descriptor.coordinateSystem[ 1 ] || 4 != descriptor.coordinateSystem[ 2 ] )
    {
        report.AddError( SourceName, subject, "The DNA states the coordinate system x " + CORE::UInt32ToString( descriptor.coordinateSystem[ 0 ] ) + ", y " + CORE::UInt32ToString( descriptor.coordinateSystem[ 1 ] ) + ", z " +
                         CORE::UInt32ToString( descriptor.coordinateSystem[ 2 ] ) + ": only left, up, front (0, 2, 4) is converted" );
        return false;
    }
    const CUnrealDnaReader::SDefinition& definition = dna.GetDefinition();
    const size_t jointCount = definition.joints.size();
    GUCEF::vector< UInt32 > order;
    if ( 0 == jointCount || !OrderJoints( definition.jointHierarchy, order ) )
    {
        report.AddError( SourceName, subject, CORE::CString( "The DNA " ) + ( 0 == jointCount ? "has no joints" : "has a joint hierarchy with a cycle" ) );
        return false;
    }

    // the rig logic holds the neutral pose; converting it to the axes of the engine gives the quaternions for the joints below
    ASSETCONVERTER::CAssetRigLogic rig;
    rig.name = characterName + ( rigOnly ? "_body" : "_face" );
    rig.lodCount = descriptor.lodCount;
    rig.guiControls = definition.guiControls;
    rig.rawControls = definition.rawControls;
    rig.blendShapes = definition.blendShapes;
    rig.animatedMaps = definition.animatedMaps;
    rig.rotationOrder = "XYZ";
    rig.jointOfOutput.assign( jointCount, ASSETCONVERTER::CAssetRigLogic::NoJoint );    // the joints of the rig, from which the size of the neutral pose is known
    for ( size_t j=0; j<jointCount; ++j )
        for ( UInt32 a=0; a<3; ++a )
        {
            rig.neutralTranslations.push_back( definition.neutralTranslations[ a ][ j ] );
            rig.neutralRotations.push_back( definition.neutralRotations[ a ][ j ] );
        }
    if ( dna.HasBehavior() )
    {
        const CUnrealDnaReader::SBehavior& behavior = dna.GetBehavior();
        rig.guiToRaw = behavior.guiToRaw;
        rig.rawToAnimatedMaps = behavior.rawToAnimatedMaps;
        rig.psdCount = behavior.psdCount;
        rig.psdRows = behavior.psdRows;
        // the PSD matrix of a DNA names its rows as inputs of the behaviour (the raw controls come first); the rig names the PSD itself
        bool rowsAreInputs = !rig.psdRows.empty();
        for ( size_t r=0; r<rig.psdRows.size(); ++r )
            rowsAreInputs = rowsAreInputs && rig.psdRows[ r ] >= definition.rawControls.size();
        if ( rowsAreInputs )
            for ( size_t r=0; r<rig.psdRows.size(); ++r )
                rig.psdRows[ r ] = (UInt16) ( rig.psdRows[ r ] - definition.rawControls.size() );
        rig.psdColumns = behavior.psdColumns;
        rig.psdValues = behavior.psdValues;
        rig.jointRows = behavior.jointRows;
        rig.jointColumns = behavior.jointColumns;
        rig.jointGroups = behavior.jointGroups;
        rig.blendShapeLods = behavior.blendShapeLods;
        rig.blendShapeInputs = behavior.blendShapeInputs;
        rig.blendShapeOutputs = behavior.blendShapeOutputs;
        rig.animatedMapLods = behavior.animatedMapLods;
    }
    rig.mlControls = dna.GetMlControlNames();
    rig.rbfPoseControls = dna.GetSolverPoseNames();
    rig.solverInputCount = (UInt32) ( rig.mlControls.size() + rig.rbfPoseControls.size() );
    if ( dna.HasRbf() )
    {
        // the radius of a solver is in the rotation unit of the DNA (degrees here, see above), the runtime states it in radians
        const Float32 toRadians = 0 == descriptor.rotationUnit ? 3.14159265358979f / 180.0f : 1.0f;
        const CUnrealDnaReader::SRbf& rbf = dna.GetRbf();
        rig.rbfSolvers = rbf.solvers;
        for ( size_t s=0; s<rig.rbfSolvers.size(); ++s )
            rig.rbfSolvers[ s ].radius *= toRadians;
        rig.rbfPoses = rbf.poses;
        for ( size_t l=0; l<rbf.solverLods.lods.size(); ++l )
            rig.rbfLodSolvers.push_back( rbf.solverLods.lods[ l ] < rbf.solverLods.indices.size() ? rbf.solverLods.indices[ rbf.solverLods.lods[ l ] ] : CUnrealDnaReader::TUInt16Vector() );
    }
    BuildMachineLearning( dna, descriptor.lodCount, rig.ml );
    CORE::CString unevaluated;
    if ( dna.HasJointRepresentations() )
    {
        // translation and scale are vectors in the runtime, a rotation is Euler angles or a quaternion
        const CUnrealDnaReader::SJointRepresentations& representations = dna.GetJointRepresentations();
        UInt32 unsupported = 0, quaternions = 0;
        for ( size_t j=0; j<representations.rotation.size(); ++j )
        {
            if ( 0 != representations.translation[ j ] || representations.rotation[ j ] > 1 || 0 != representations.scale[ j ] )
                ++unsupported;
            if ( 1 == representations.rotation[ j ] )
                ++quaternions;
        }
        if ( unsupported > 0 )
        {
            rig.extras.SetAttribute( "jointRepresentationNonDefault", true );
            unevaluated += "jbmd (" + CORE::UInt32ToString( unsupported ) + " of " + CORE::UInt64ToString( representations.rotation.size() ) + " joints state a translation or scale representation other than a vector, or a rotation representation that is neither Euler angles nor a quaternion: the runtime has no evaluation for them)";
            rig.extras.SetAttribute( "unevaluatedLayers", unevaluated );
            report.AddWarning( SourceName, subject, "The DNA layer " + unevaluated );
        }
        if ( quaternions > 0 && representations.rotation.size() == jointCount )
            rig.jointRotationRepresentations = representations.rotation;
    }
    RefuseEulerIntoEulerRotations( rig, report, subject );
    if ( dna.HasDescriptorExt() )
    {
        static const char* const sequences[ 6 ] = { "XYZ", "XZY", "YXZ", "YZX", "ZXY", "ZYX" };
        rig.rotationOrder = sequences[ dna.GetRotationSequence() < 6 ? dna.GetRotationSequence() : 0 ];
        rig.rotationSigns.assign( dna.GetRotationSigns(), dna.GetRotationSigns() + 3 );
    }
    if ( dna.HasTwistSwing() )
        for ( int pass=0; pass<2; ++pass )
        {
            const CUnrealDnaReader::TTwistSwingVector& from = 0 == pass ? dna.GetTwists() : dna.GetSwings();
            ASSETCONVERTER::CAssetRigLogic::SRotationSetup::TVector& to = 0 == pass ? rig.twists : rig.swings;
            for ( size_t s=0; s<from.size(); ++s )
            {
                ASSETCONVERTER::CAssetRigLogic::SRotationSetup setup;
                setup.twistAxis = from[ s ].twistAxis;
                setup.blendWeights = from[ s ].blendWeights;
                setup.outputJoints = from[ s ].outputJoints;
                setup.inputControls = from[ s ].inputControls;
                to.push_back( setup );
            }
        }
    const UInt32 completed = CompleteTriples( rig );
    const Float32 swap[ 9 ] = { 1, 0, 0,  0, 0, 1,  0, 1, 0 };    // (x, y, z) to (x, z, y), column major
    if ( !rig.ConvertSpace( swap, 1.0f, -1.0f ) )
        report.AddWarning( SourceName, subject, "The joint matrix of the rig has output triples that are split over groups: those rows keep the axes of the DNA" );

    // the skin: the one of the character, or one of the face's own
    UInt32 attachNode;
    if ( GUCEF_NULL != assembly )
    {
        out.skinIndex = assembly->skinIndex;
        out.rootNode = assembly->rootNode;
        attachNode = assembly->rootNode;
    }
    else
    {
        out.rootNode = scene.AddNode( characterName );
        attachNode = out.rootNode;
        ASSETCONVERTER::CAssetSkin skin;
        skin.name = characterName;
        skin.skeletonRoot = -1;
        scene.m_skins.push_back( skin );
        out.skinIndex = (UInt32) scene.m_skins.size() - 1;
    }
    GUCEF::map< CORE::CString, UInt32 > jointByName;
    {
        const ASSETCONVERTER::CAssetSkin& skin = scene.m_skins[ out.skinIndex ];
        for ( size_t j=0; j<skin.joints.size(); ++j )
            jointByName[ scene.m_nodes[ skin.joints[ j ] ].name.Lowercase() ] = (UInt32) j;
    }

    // local or world neutral translations: the joints the skin has say which reading puts them where they are
    GUCEF::vector< Float32 > quaternions( jointCount * 4 );
    for ( size_t j=0; j<jointCount; ++j )
        rig.GetNeutralRotation( (UInt32) j, &quaternions[ j * 4 ] );
    {
        SPoseFit fit;
        FitNeutralPose( definition, order, rig, jointByName, scene, out.skinIndex, fit );
        out.worldTranslations = fit.matched > 0 && fit.errorWorld < fit.errorLocal;
        if ( fit.matched > 0 )
        {
            report.AddInfo( SourceName, subject, "The neutral translations of the joints are read as " + CORE::CString( out.worldTranslations ? "world space" : "local to the parent" ) + ": the " + CORE::UInt32ToString( fit.matched ) +
                            " joints that the skin has lie " + CORE::FloatToString( (Float32) ( ( out.worldTranslations ? fit.errorWorld : fit.errorLocal ) / fit.matched ) ) + " cm from their place on average under it, " +
                            CORE::FloatToString( (Float32) ( ( out.worldTranslations ? fit.errorLocal : fit.errorWorld ) / fit.matched ) ) + " cm under the other reading; their neutral rotations differ " +
                            CORE::FloatToString( (Float32) ( fit.angleError / fit.matched * 180.0 / 3.14159265358979 ) ) + " degrees on average from those of the skin" );
            const Float64 degreesBefore = fit.angleError / fit.matched * 180.0 / 3.14159265358979;
            if ( degreesBefore > 1.0 )
            {
                // the frames of the joints of the skin are those of the DNA turned by one rotation: the rig is put in the frames of the skin
                Float32 offset[ 9 ];
                Float64 deviation = 0.0;
                const EFrameOffset kind = out.worldTranslations ? FRAMEOFFSET_NONE : DeriveFrameOffset( fit, 0.05, offset, deviation );
                const UInt32 rootsWithRows = CountRootsWithRotationRows( rig, definition );
                if ( FRAMEOFFSET_CONSTANT == kind && rootsWithRows > 0 )
                    report.AddApproximation( SourceName, subject, "The joint frames of the skin are those of the DNA turned by one rotation, but " + CORE::UInt32ToString( rootsWithRows ) +
                                             " joints without parent have Euler rotation rows in the joint matrix: turning their neutral rotation by O only on the right is exact for the neutral rotation alone, so the rig is not converted to the frames of the skin" );
                else if ( FRAMEOFFSET_CONSTANT == kind )
                {
                    const SPoseFit before = fit;
                    ConvertRigToSkinFrames( rig, definition, offset );
                    for ( size_t j=0; j<jointCount; ++j )
                        rig.GetNeutralRotation( (UInt32) j, &quaternions[ j * 4 ] );
                    FitNeutralPose( definition, order, rig, jointByName, scene, out.skinIndex, fit );
                    out.frameConverted = true;
                    report.AddInfo( SourceName, subject, "The joint frames of the skin are those of the DNA turned by one rotation (rows of the matrix O: " +
                                    CORE::FloatToString( offset[ 0 ] ) + " " + CORE::FloatToString( offset[ 1 ] ) + " " + CORE::FloatToString( offset[ 2 ] ) + " / " +
                                    CORE::FloatToString( offset[ 3 ] ) + " " + CORE::FloatToString( offset[ 4 ] ) + " " + CORE::FloatToString( offset[ 5 ] ) + " / " +
                                    CORE::FloatToString( offset[ 6 ] ) + " " + CORE::FloatToString( offset[ 7 ] ) + " " + CORE::FloatToString( offset[ 8 ] ) + ") on all " + CORE::UInt32ToString( before.matched ) +
                                    " joints they share (largest difference between the joints " + CORE::FloatToString( (Float32) deviation ) + " degrees, " + CORE::FloatToString( (Float32) degreesBefore ) +
                                    " degrees from the skin on average before): the neutral pose, the added joints and the translation, rotation and scale rows of the joint matrix are converted to the frames of the skin; the rotations are " +
                                    CORE::FloatToString( (Float32) ( fit.angleError / fit.matched * 180.0 / 3.14159265358979 ) ) + " degrees from the skin on average and the positions " +
                                    CORE::FloatToString( (Float32) ( fit.errorLocal / fit.matched ) ) + " cm after" );
                }
                else
                    report.AddApproximation( SourceName, subject, "The joint frames of the skin differ from those of the DNA by " + CORE::FloatToString( (Float32) degreesBefore ) +
                                             " degrees on average (measured on the " + CORE::UInt32ToString( fit.matched ) + " joints they share, with the Euler order XYZ of the DNA, the only one of the six orders under which their positions agree) and not by one rotation that maps axes onto axes: the deltas of the joint matrix of the joints the skin has, and the local rotations of the joints added below them, are applied in the frame of the skin" );
            }
        }
        else
        {
            // no joint of the skin to compare with: the vertices of the DNA say which reading puts its joints in the middle of what they move
            SVertexFit vertexFit;
            if ( !rigOnly )
                FitNeutralPoseToVertices( dna, order, rig, vertexFit );
            if ( vertexFit.joints > 0 )
            {
                out.worldTranslations = vertexFit.errorWorld < vertexFit.errorLocal;
                report.AddInfo( SourceName, subject, "The skin shares no joint with the DNA; the neutral translations of the joints are read as " + CORE::CString( out.worldTranslations ? "world space" : "local to the parent" ) + ": the " + CORE::UInt32ToString( vertexFit.joints ) +
                                " joints that alone move at least 8 vertices lie " + CORE::FloatToString( (Float32) ( ( out.worldTranslations ? vertexFit.errorWorld : vertexFit.errorLocal ) / vertexFit.joints ) ) + " cm from the centre of those vertices on average under it, " +
                                CORE::FloatToString( (Float32) ( ( out.worldTranslations ? vertexFit.errorLocal : vertexFit.errorWorld ) / vertexFit.joints ) ) + " cm under the other reading" );
            }
            else
                report.AddApproximation( SourceName, subject, "The skin shares no joint with the DNA and no joint alone moves enough vertices to measure: its neutral translations are read as local to the parent, which nothing here confirms" );
        }
        if ( completed > 0 )
            report.AddInfo( SourceName, subject, CORE::UInt32ToString( completed ) + " rows of zeros were added to the joint matrix: the DNA leaves out the rows that no input moves, converting the axes needs the three rows of a translation, rotation or scale" );
    }

    // the joints: merged by name, the others added below their parent with the neutral pose of the DNA
    out.skinJointOfDnaJoint.assign( jointCount, 0 );
    GUCEF::vector< UInt32 > nodeOfJoint( jointCount, 0 );
    for ( size_t k=0; k<jointCount; ++k )
    {
        const UInt32 j = order[ k ];
        const UInt32 p = definition.jointHierarchy[ j ];
        GUCEF::map< CORE::CString, UInt32 >::const_iterator found = jointByName.find( definition.joints[ j ].Lowercase() );
        if ( found != jointByName.end() )
        {
            out.skinJointOfDnaJoint[ j ] = (*found).second;
            nodeOfJoint[ j ] = scene.m_skins[ out.skinIndex ].joints[ (*found).second ];
            ++out.mergedJoints;
            continue;
        }
        const UInt32 parentNode = p == j ? attachNode : nodeOfJoint[ p ];
        const UInt32 node = scene.AddNode( definition.joints[ j ], (Int32) parentNode );
        const Float32* t = &rig.neutralTranslations[ (size_t) j * 3 ];
        Float32 local[ 3 ] = { t[ 0 ], t[ 1 ], t[ 2 ] };
        if ( out.worldTranslations )
        {
            const MATH::TFloat32Matrix4D inverse = scene.GetWorldMatrix( parentNode ).InverseAffine();
            for ( UInt32 a=0; a<3; ++a )
                local[ a ] = inverse( a, 0 ) * t[ 0 ] + inverse( a, 1 ) * t[ 1 ] + inverse( a, 2 ) * t[ 2 ] + inverse( a, 3 );
        }
        MATH::TFloat32Transform3D& transform = scene.m_nodes[ node ].transform;
        transform.position = MATH::TFloat32Transform3D::TPositionVector( local[ 0 ], local[ 1 ], local[ 2 ] );
        transform.rotation.x = quaternions[ (size_t) j * 4 ];
        transform.rotation.y = quaternions[ (size_t) j * 4 + 1 ];
        transform.rotation.z = quaternions[ (size_t) j * 4 + 2 ];
        transform.rotation.w = quaternions[ (size_t) j * 4 + 3 ];
        transform.scale.x = transform.scale.y = transform.scale.z = 1.0f;
        ASSETCONVERTER::CAssetSkin& skin = scene.m_skins[ out.skinIndex ];
        skin.joints.push_back( node );
        skin.inverseBindMatrices.push_back( scene.GetWorldMatrix( node ).InverseAffine() );
        if ( skin.skeletonRoot < 0 )
            skin.skeletonRoot = (Int32) node;
        out.skinJointOfDnaJoint[ j ] = (UInt32) skin.joints.size() - 1;
        nodeOfJoint[ j ] = node;
        ++out.addedJoints;
    }

    // the levels of detail: a mesh per level with a submesh per DNA mesh of the level; the rig of a body DNA has none, the body is the skeletal mesh of the character
    UInt32 levels = 0;
    UInt32 vertices0 = 0;
    if ( !rigOnly )
    {
        // 'lods' of a mapping holds, per level of detail, the index of the list of the mapping that the level uses
        levels = (UInt32) definition.meshLods.lods.size();
        if ( 0 == levels )
        {
            report.AddError( SourceName, subject, "The DNA maps no meshes to levels of detail" );
            return false;
        }
        out.holderNode = scene.AddNode( characterName + "_face", (Int32) out.rootNode );
        out.meshFirst = (UInt32) scene.m_meshes.size();
        out.levelCount = levels;
        GUCEF::map< CORE::CString, Int32 > materialOfKind;
        ASSETCONVERTER::CAssetLodGroup group;
        for ( UInt32 l=0; l<levels; ++l )
        {
            ASSETCONVERTER::CAssetMesh mesh;
            mesh.name = levels > 1 ? characterName + "_face_LOD" + CORE::UInt32ToString( l ) : characterName + "_face";
            if ( definition.meshLods.lods[ l ] >= definition.meshLods.indices.size() )
            {
                report.AddError( SourceName, subject, "The level " + CORE::UInt32ToString( l ) + " uses the mesh list " + CORE::UInt32ToString( definition.meshLods.lods[ l ] ) + " of " + CORE::UInt64ToString( definition.meshLods.indices.size() ) );
                return false;
            }
            const CUnrealDnaReader::TUInt16Vector& levelMeshes = definition.meshLods.indices[ definition.meshLods.lods[ l ] ];
            for ( size_t i=0; i<levelMeshes.size(); ++i )
            {
                const UInt32 index = levelMeshes[ i ];
                if ( index >= dna.GetMeshes().size() || index >= definition.meshes.size() )
                {
                    report.AddError( SourceName, subject, "The level " + CORE::UInt32ToString( l ) + " names the mesh " + CORE::UInt32ToString( index ) + " of " + CORE::UInt64ToString( dna.GetMeshes().size() ) );
                    return false;
                }
                ASSETCONVERTER::CAssetSubMesh subMesh;
                if ( !BuildSubMesh( dna.GetMeshes()[ index ], definition, out.skinJointOfDnaJoint, subMesh, out.morphTargets ) )
                {
                    report.AddError( SourceName, subject, "The mesh " + definition.meshes[ index ] + " names positions, texture coordinates, normals, corners or joints beyond its data" );
                    return false;
                }
                const CORE::CString kind = GetMeshKind( definition.meshes[ index ] );
                GUCEF::map< CORE::CString, Int32 >::const_iterator material = materialOfKind.find( kind );
                if ( material == materialOfKind.end() )
                {
                    ASSETCONVERTER::CAssetMaterial created;
                    created.m_name = characterName + "_" + kind;
                    scene.m_materials.push_back( created );
                    material = materialOfKind.insert( std::pair< CORE::CString, Int32 >( kind, (Int32) scene.m_materials.size() - 1 ) ).first;
                    if ( "head" == kind )
                        out.headMaterial = (*material).second;
                }
                subMesh.m_materialIndex = (*material).second;
                if ( 0 == l )
                    vertices0 += subMesh.GetVertexCount();
                mesh.subMeshes.push_back( subMesh );
            }
            scene.m_meshes.push_back( mesh );
            const UInt32 meshNode = scene.AddNode( mesh.name, (Int32) out.holderNode );
            scene.m_nodes[ meshNode ].mesh = (Int32) scene.m_meshes.size() - 1;
            scene.m_nodes[ meshNode ].skin = (Int32) out.skinIndex;
            group.AddLevel( meshNode, -1.0f );
        }
        if ( levels > 1 )
        {
            scene.m_lodGroups.push_back( group );
            scene.m_nodes[ out.holderNode ].lodGroup = (Int32) scene.m_lodGroups.size() - 1;
            report.AddApproximation( SourceName, subject, "the DNA states no screen sizes for its levels of detail: the levels are in the order of the DNA" );
        }
    }

    // the rig logic of the skin: the output joints are those of the skin
    rig.skin = (Int32) out.skinIndex;
    rig.jointOfOutput = out.skinJointOfDnaJoint;
    rig.blendShapeToMorph.assign( rig.blendShapes.size(), -1 );
    for ( size_t s=0; s<dna.GetSections().size(); ++s )
    {
        const CUnrealDnaReader::SSection& section = dna.GetSections()[ s ];
        if ( section.decoded || section.empty )
            continue;
        CORE::CDataNode* node = rig.solvers.AddChild( section.id, GUCEF_DATATYPE_OBJECT );
        node->SetAttribute( "versionA", section.versionA );
        node->SetAttribute( "versionB", section.versionB );
        node->SetAttribute( "bytes", section.size );
        node->SetAttribute( "decoded", false );
    }
    CORE::CString problem;
    if ( !rig.IsValid( problem ) )
        report.AddWarning( SourceName, subject, "The rig logic of the DNA is not consistent: " + problem );
    scene.m_rigLogics.push_back( rig );
    out.rigLogic = (Int32) scene.m_rigLogics.size() - 1;

    if ( rigOnly )
    {
        report.AddInfo( SourceName, subject, "Rig of the body from the DNA " + CORE::UInt32ToString( dna.GetGeneration() ) + "." + CORE::UInt32ToString( dna.GetVersion() ) + " (" + descriptor.databaseName + "): " + CORE::UInt64ToString( jointCount ) + " joints (" +
                        CORE::UInt32ToString( out.mergedJoints ) + " in the skin already, " + CORE::UInt32ToString( out.addedJoints ) + " added), " + CORE::UInt64ToString( definition.rawControls.size() ) + " raw controls, " + CORE::UInt64ToString( rig.rbfSolvers.size() ) + " RBF solvers, " +
                        CORE::UInt64ToString( rig.twists.size() ) + " twists and " + CORE::UInt64ToString( rig.swings.size() ) + " swings in the rig logic; the " + CORE::UInt64ToString( dna.GetMeshes().size() ) + " body meshes of the DNA are not added: the skeletal mesh of the character is its body" );
    }
    else
    {
        report.AddInfo( SourceName, subject, "Face from the DNA " + CORE::UInt32ToString( dna.GetGeneration() ) + "." + CORE::UInt32ToString( dna.GetVersion() ) + " (" + descriptor.databaseName + "): " + CORE::UInt32ToString( levels ) + " levels, " +
                        CORE::UInt32ToString( vertices0 ) + " vertices on level 0, " + CORE::UInt64ToString( jointCount ) + " joints (" + CORE::UInt32ToString( out.mergedJoints ) + " in the skin already, " + CORE::UInt32ToString( out.addedJoints ) + " added), " +
                        CORE::UInt32ToString( out.morphTargets ) + " blend shape targets as morph targets, " + CORE::UInt64ToString( definition.guiControls.size() ) + " GUI controls and " + CORE::UInt64ToString( definition.rawControls.size() ) + " raw controls in the rig logic" +
                        ( dna.GetFaceWindingOrder() >= 0 ? ", face winding order byte " + CORE::Int32ToString( dna.GetFaceWindingOrder() ) : CORE::CString() ) );
    }
    const CORE::CString undecoded = dna.GetUndecodedSectionIds();
    if ( !undecoded.IsNULLOrEmpty() )
        report.AddWarning( SourceName, subject, "The DNA layers " + undecoded + " are not decoded and not evaluated: the joint and blend shape values that depend on them are missing" );

    if ( !rigOnly )
        report.AddApproximation( SourceName, subject, "the texture coordinates are taken as DNA V up, flipped to V down and the corner order of the faces is reversed for the axis swap: both agree with the engine mesh of the same head in a real character, no reference render of the DNA itself exists" );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealDnaConverter::HideBodyHead( const CUnrealCharacterAssembler::SResult& assembly, const CORE::CString& setName, ASSETCONVERTER::CAssetScene& scene, ASSETCONVERTER::CConversionReport& report )
{GUCEF_TRACE;

    if ( scene.m_hiddenFaceSets.size() >= ASSETCONVERTER::CAssetHiddenFaceSet::MaxSets )
    {
        report.AddSkipped( SourceName, setName, "The head of the body is not hidden: the scene has " + CORE::UInt32ToString( ASSETCONVERTER::CAssetHiddenFaceSet::MaxSets ) + " hidden face sets already" );
        return 0;
    }
    const UInt32 bit = ASSETCONVERTER::CAssetHiddenFaceSet::BitOf( (UInt32) scene.m_hiddenFaceSets.size() );
    UInt32 hidden = 0;
    GUCEF::vector< UInt32 > seen;
    for ( size_t n=0; n<scene.m_nodes.size(); ++n )
    {
        const Int32 mesh = scene.m_nodes[ n ].mesh;
        if ( mesh < 0 || (size_t) mesh >= scene.m_meshes.size() || !scene.IsInSubtree( (UInt32) n, assembly.bodyHolderNode ) || std::find( seen.begin(), seen.end(), (UInt32) mesh ) != seen.end() )
            continue;
        seen.push_back( (UInt32) mesh );
        for ( size_t s=0; s<scene.m_meshes[ mesh ].subMeshes.size(); ++s )
        {
            ASSETCONVERTER::CAssetSubMesh& subMesh = scene.m_meshes[ mesh ].subMeshes[ s ];
            const Int32 material = subMesh.m_materialIndex;
            if ( material < 0 || (size_t) material >= scene.m_materials.size() )
                continue;
            const CORE::CString& name = scene.m_materials[ (size_t) material ].m_name;
            if ( name.HasSubstr( "_UDIM1001" ) < 0 )
                continue;
            subMesh.m_hiddenBy |= bit;
            hidden += subMesh.GetTriangleCount();
        }
    }
    if ( 0 == hidden )
    {
        report.AddWarning( SourceName, setName, "The body has no submesh with the head tile of the combined body (material name _UDIM1001): the head of the body shows next to the face of the DNA" );
        return 0;
    }
    ASSETCONVERTER::CAssetHiddenFaceSet set;
    set.name = setName;
    set.active = true;
    set.hiddenTriangles = hidden;
    set.source = "the submeshes of the body with the head tile of the combined body: the face of the DNA replaces them";
    scene.m_hiddenFaceSets.push_back( set );
    report.AddInfo( SourceName, setName, "Hidden face set, active: " + CORE::UInt32ToString( hidden ) + " triangles of the head tile of the body, which the face of the DNA replaces" );
    return hidden;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

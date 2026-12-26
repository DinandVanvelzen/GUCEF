/*
 *  assetpluginUNREAL: turns the cloth collections of Chaos outfit and cloth assets into garments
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
#include <math.h>
#include <algorithm>

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_POINTS_H
#include "gucefMATH_points.h"
#define GUCEF_MATH_POINTS_H
#endif /* GUCEF_MATH_POINTS_H ? */

#ifndef GUCEF_GEOMETRY_SHAPES_H
#include "gucefGEOMETRY_shapes.h"
#define GUCEF_GEOMETRY_SHAPES_H
#endif /* GUCEF_GEOMETRY_SHAPES_H ? */

#ifndef GUCEF_GEOMETRY_CTMESHBVH_H
#include "gucefGEOMETRY_CTMeshBvh.h"
#define GUCEF_GEOMETRY_CTMESHBVH_H
#endif /* GUCEF_GEOMETRY_CTMESHBVH_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H
#include "assetpluginUNREAL_CUnrealOutfitConverter.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOUTFITCONVERTER_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CUnrealManagedArrayCollection::TFloatVector TFloatVector;
typedef CUnrealManagedArrayCollection::TInt32Vector TInt32Vector;
typedef CUnrealManagedArrayCollection::TUInt32Vector TUInt32Vector;

/** The value of an inclusive Start/End pair as a range [first, first + count); false when only one of them is set or End < Start */
static bool
RangeOf( const TInt32Vector& starts, const TInt32Vector& ends, size_t index, UInt32& first, UInt32& count )
{
    first = 0;
    count = 0;
    if ( index >= starts.size() || index >= ends.size() )
        return false;
    if ( starts[ index ] < 0 && ends[ index ] < 0 )
        return true;
    if ( starts[ index ] < 0 || ends[ index ] < starts[ index ] )
        return false;
    first = (UInt32) starts[ index ];
    count = (UInt32) ( ends[ index ] - starts[ index ] + 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

static UInt8
ColourByte( Float32 value )
{
    if ( !( value > 0.0f ) )
        return 0;
    if ( value >= 1.0f )
        return 255;
    return (UInt8) ( value * 255.0f + 0.5f );
}

/*-------------------------------------------------------------------------*/

typedef MATH::TFloat32Vector3D TVector;
typedef MATH::TFloat32Point3D TPoint;
typedef GEOMETRY::TFloat32Triangle3D TTriangle;

/** The attributes of SimVertices3D that the cloth collection has for itself: every other float attribute is a weight map */
static const char* const OwnSimVertexAttributes[] = { "SimPosition3D", "SimNormal", "SimBoneIndices", "SimBoneWeights", "TetherKinematicIndex", "TetherReferenceLength",
                                                      "SimVertex2DLookup", "SeamStitchLookup", "SimCustomResizingBlend", "PreResizedSimPosition3D" };
static const UInt32 OwnSimVertexAttributeCount = sizeof( OwnSimVertexAttributes ) / sizeof( OwnSimVertexAttributes[ 0 ] );

/**
 *  The simulation properties of Chaos whose quantity the cloth solver has under its own name: the value of a property
 *  is the X of LowValue (HighValue for the weight map value 1); distances are centimetres.
 */
static const char* const PropertyKeys[] = { "MaxDistance", "BackstopDistance", "BackstopRadius", "TetherScale", "TetherStiffness", "EdgeSpringStiffness", "BendingSpringStiffness",
                                            "AnimDriveStiffness", "GravityScale", "CollisionThickness", "FrictionCoefficient", "SelfCollisionThickness", "SelfCollisionStiffness",
                                            "AngularVelocityScale", "NumIterations" };
static const char* const SolverParameters[] = { "maxDistance", "backstopDistance", "backstopRadius", "tetherScale", "tetherStiffness", "edgeStiffness", "bendingStiffness",
                                                "animDrive", "gravityScale", "collisionThickness", "friction", "selfCollisionThickness", "selfCollisionStiffness",
                                                "angularVelocityScale", "solverIterations" };
static const bool PropertyIsDistance[] = { true, true, true, false, false, false, false,
                                           false, false, true, false, true, false,
                                           false, false };
static const UInt32 PropertyKeyCount = sizeof( PropertyKeys ) / sizeof( PropertyKeys[ 0 ] );

/** The groups of a cloth collection that the cloth has no counterpart for; their entries are counted in the extras and reported */
static const char* const UnconvertedSimGroups[] = { "SimMorphTargets", "SimAccessoryMeshes", "PositionTargets", "SpringConstraint" };
static const UInt32 UnconvertedSimGroupCount = sizeof( UnconvertedSimGroups ) / sizeof( UnconvertedSimGroups[ 0 ] );

/** The bit of ECollectionPropertyFlags that enables a property */
static const Int32 PropertyEnabledFlag = 1;

/*-------------------------------------------------------------------------*/

static bool
IsOwnSimVertexAttribute( const CORE::CString& name )
{
    for ( UInt32 i=0; i<OwnSimVertexAttributeCount; ++i )
        if ( name == OwnSimVertexAttributes[ i ] )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

static TVector
VectorAt( const TFloatVector& values, size_t index )
{
    return TVector( values[ index * 3 ], values[ index * 3 + 1 ], values[ index * 3 + 2 ] );
}

/*-------------------------------------------------------------------------*/

/**
 *  The render vertices of the render patterns that become submeshes of the garment (the patterns with vertices and
 *  faces, in their order): the first vertex and the number of vertices of each
 */
static bool
GetGarmentPatterns( const CUnrealManagedArrayCollection& c, TUInt32Vector& firsts, TUInt32Vector& counts )
{
    firsts.clear();
    counts.clear();
    TInt32Vector vertexStarts, vertexEnds, faceStarts, faceEnds;
    if ( !c.GetInts( "RenderPatterns", "RenderVerticesStart", 1, vertexStarts ) || !c.GetInts( "RenderPatterns", "RenderVerticesEnd", 1, vertexEnds ) ||
         !c.GetInts( "RenderPatterns", "RenderFacesStart", 1, faceStarts ) || !c.GetInts( "RenderPatterns", "RenderFacesEnd", 1, faceEnds ) )
        return false;
    for ( size_t p=0; p<vertexStarts.size(); ++p )
    {
        UInt32 firstVertex = 0, patternVertices = 0, firstFace = 0, patternFaces = 0;
        if ( !RangeOf( vertexStarts, vertexEnds, p, firstVertex, patternVertices ) || !RangeOf( faceStarts, faceEnds, p, firstFace, patternFaces ) )
            return false;
        if ( 0 == patternFaces || 0 == patternVertices )
            continue;
        firsts.push_back( firstVertex );
        counts.push_back( patternVertices );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Copies triangles of three indices, turned from the clockwise order of the engine into the counter-clockwise order of the scene */
static bool
TrianglesOf( const TInt32Vector& indices, UInt32 vertexCount, TUInt32Vector& out )
{
    out.resize( indices.size() );
    for ( size_t t=0; t+2<indices.size(); t+=3 )
    {
        for ( UInt32 k=0; k<3; ++k )
            if ( indices[ t + k ] < 0 || (UInt32) indices[ t + k ] >= vertexCount )
                return false;
        out[ t ] = (UInt32) indices[ t ];
        out[ t + 1 ] = (UInt32) indices[ t + 2 ];
        out[ t + 2 ] = (UInt32) indices[ t + 1 ];
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The triangle t of a list of three indices per triangle over positions of three floats per vertex */
static TTriangle
TriangleOf( const TFloatVector& positions, const TUInt32Vector& triangles, UInt32 t )
{
    return TTriangle( TPoint( VectorAt( positions, triangles[ (size_t) t * 3 ] ) ), TPoint( VectorAt( positions, triangles[ (size_t) t * 3 + 1 ] ) ),
                      TPoint( VectorAt( positions, triangles[ (size_t) t * 3 + 2 ] ) ) );
}

/*-------------------------------------------------------------------------*/

/**
 *  The barycentrics (b0, b1, b2) and the distance d along the normalised blend of the vertex normals with which the
 *  triangle gives the point back: b0 A + b1 B + b2 C + d n( b ), as the solver resolves a proxy entry. Solved by
 *  alternating d and b from the closest point of the triangle; returns the distance that remains.
 */
static Float32
SolveProxyEntry( const TTriangle& triangle, const TVector normals[ 3 ], const TVector& point, Float32 out[ 4 ] )
{
    TVector b;
    if ( !triangle.TryGetBarycentric( triangle.ClosestPoint( TPoint( point ) ), b ) )
        b = TVector( 1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 3.0f );
    const TVector a( triangle.a.x, triangle.a.y, triangle.a.z );
    const TVector bb( triangle.b.x, triangle.b.y, triangle.b.z );
    const TVector c( triangle.c.x, triangle.c.y, triangle.c.z );
    const TVector faceNormal = triangle.GetNormalVector();
    Float32 d = 0.0f;
    TVector n;
    for ( UInt32 iteration=0; iteration<32; ++iteration )
    {
        n = normals[ 0 ] * b.x + normals[ 1 ] * b.y + normals[ 2 ] * b.z;
        Float32 length = n.GetLength();
        if ( !( length > 1e-12f ) )
        {
            n = faceNormal;
            length = n.GetLength();
        }
        if ( length > 0.0f )
            n = n * ( 1.0f / length );
        const TVector onTriangle = a * b.x + bb * b.y + c * b.z;
        d = ( point - onTriangle ).Dot( n );
        TVector next;
        if ( !triangle.TryGetBarycentric( TPoint( point - n * d ), next ) )
            break;
        const TVector change = next - b;
        b = next;
        if ( change.GetLength() < 1e-7f )
            break;
    }
    n = normals[ 0 ] * b.x + normals[ 1 ] * b.y + normals[ 2 ] * b.z;
    const Float32 length = n.GetLength();
    n = length > 1e-12f ? n * ( 1.0f / length ) : faceNormal * ( faceNormal.GetLength() > 0.0f ? 1.0f / faceNormal.GetLength() : 0.0f );
    const TVector onTriangle = a * b.x + bb * b.y + c * b.z;
    d = ( point - onTriangle ).Dot( n );
    out[ 0 ] = b.x;
    out[ 1 ] = b.y;
    out[ 2 ] = b.z;
    out[ 3 ] = d;
    return ( onTriangle + n * d - point ).GetLength();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CUnrealOutfitConverter::GetSimVertexCount( const CUnrealManagedArrayCollection& collection )
{GUCEF_TRACE;

    return collection.GetGroupSize( "SimVertices3D" );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealOutfitConverter::ToLod( const CUnrealManagedArrayCollection& c, const CUnrealChaosClothReader& outfit, CUnrealSkeletalMesh& garment, CUnrealSkeletalMesh::SLod& lod, UInt32& largestInfluences, CORE::CString& error )
{GUCEF_TRACE;

    const UInt32 vertexCount = c.GetGroupSize( "RenderVertices" );
    const UInt32 faceCount = c.GetGroupSize( "RenderFaces" );
    const UInt32 patternCount = c.GetGroupSize( "RenderPatterns" );
    TInt32Vector vertexStarts, vertexEnds, faceStarts, faceEnds, indices;
    TFloatVector positions, normals, tangentsU, tangentsV, colours;
    if ( !c.GetInts( "RenderPatterns", "RenderVerticesStart", 1, vertexStarts ) || !c.GetInts( "RenderPatterns", "RenderVerticesEnd", 1, vertexEnds ) ||
         !c.GetInts( "RenderPatterns", "RenderFacesStart", 1, faceStarts ) || !c.GetInts( "RenderPatterns", "RenderFacesEnd", 1, faceEnds ) ||
         !c.GetInts( "RenderFaces", "RenderIndices", 3, indices ) || !c.GetFloats( "RenderVertices", "RenderPosition", 3, positions ) )
    {
        error = "the cloth collection lacks the render patterns, faces or positions";
        return false;
    }
    if ( vertexStarts.size() != patternCount || indices.size() != (size_t) faceCount * 3 || positions.size() != (size_t) vertexCount * 3 )
    {
        error = "the render arrays of the cloth collection do not match the sizes of their groups";
        return false;
    }
    const bool haveNormals = c.GetFloats( "RenderVertices", "RenderNormal", 3, normals ) && normals.size() == positions.size();
    const bool haveTangents = c.GetFloats( "RenderVertices", "RenderTangentU", 3, tangentsU ) && c.GetFloats( "RenderVertices", "RenderTangentV", 3, tangentsV ) &&
                              tangentsU.size() == positions.size() && tangentsV.size() == positions.size();
    const bool haveColours = c.GetFloats( "RenderVertices", "RenderColor", 4, colours ) && colours.size() == (size_t) vertexCount * 4;
    TUInt32Vector uvStarts, boneStarts, weightStarts;
    TFloatVector uvs, weights;
    TInt32Vector bones;
    const bool haveUvs = c.GetFloatArrays( "RenderVertices", "RenderUVs", uvStarts, uvs ) && uvStarts.size() == (size_t) vertexCount + 1;
    if ( !c.GetIntArrays( "RenderVertices", "RenderBoneIndices", boneStarts, bones ) || !c.GetFloatArrays( "RenderVertices", "RenderBoneWeights", weightStarts, weights ) ||
         boneStarts.size() != (size_t) vertexCount + 1 || boneStarts != weightStarts )
    {
        error = "the bone indices and weights of the render vertices are missing or do not pair up";
        return false;
    }

    // the pattern materials: paths up to 5.6, soft object paths from 5.7
    CORE::CString::StringVector patternMaterials;
    if ( !c.GetStrings( "RenderPatterns", "RenderMaterialSoftObjectPathName", patternMaterials ) )
        c.GetStrings( "RenderPatterns", "RenderMaterialPathName", patternMaterials );

    const UInt32 boneCount = (UInt32) outfit.GetSkeleton().GetBones().size();
    lod.uvSetCount = 1;
    lod.screenSize = 0.0f;
    UInt32 vertexBase = 0;
    for ( UInt32 p=0; p<patternCount; ++p )
    {
        UInt32 firstVertex = 0, patternVertices = 0, firstFace = 0, patternFaces = 0;
        if ( !RangeOf( vertexStarts, vertexEnds, p, firstVertex, patternVertices ) || !RangeOf( faceStarts, faceEnds, p, firstFace, patternFaces ) ||
             firstVertex + patternVertices > vertexCount || firstFace + patternFaces > faceCount )
        {
            error = "the render pattern " + CORE::UInt32ToString( p ) + " has a vertex or face range outside the collection";
            return false;
        }
        if ( 0 == patternFaces || 0 == patternVertices )
            continue;

        CUnrealSkeletalMesh::SSection section;
        section.materialIndex = 0;
        section.baseIndex = (UInt32) lod.indices.size();
        section.triangleCount = patternFaces;
        section.baseVertexIndex = vertexBase;
        section.maxInfluences = 0;
        section.castShadow = true;
        section.disabled = false;

        // the material slot of the pattern
        const CORE::CString materialPath = p < patternMaterials.size() ? patternMaterials[ p ] : CORE::CString::Empty;
        Int32 slot = -1;
        for ( size_t m=0; m<garment.GetMaterialSlots().size() && slot < 0; ++m )
            if ( !materialPath.IsNULLOrEmpty() && outfit.GetMaterials()[ m ].GetMaterialPath() == materialPath )
                slot = (Int32) m;
        if ( slot < 0 )
        {
            if ( garment.GetMaterialSlots().size() == patternCount )
                slot = (Int32) p;
            else
            {
                error = "the material " + materialPath + " of render pattern " + CORE::UInt32ToString( p ) + " is not among the " + CORE::UInt64ToString( garment.GetMaterialSlots().size() ) + " materials of the asset";
                return false;
            }
        }
        section.materialIndex = (UInt32) slot;

        // the faces: the indices count render vertices of the whole collection, a face stays inside its pattern
        for ( UInt32 f=firstFace; f<firstFace+patternFaces; ++f )
        {
            for ( UInt32 k=0; k<3; ++k )
            {
                const Int32 index = indices[ (size_t) f * 3 + k ];
                if ( index < (Int32) firstVertex || index >= (Int32) ( firstVertex + patternVertices ) )
                {
                    error = "the face " + CORE::UInt32ToString( f ) + " of render pattern " + CORE::UInt32ToString( p ) + " uses the vertex " + CORE::Int32ToString( index ) + " outside its pattern";
                    return false;
                }
                lod.indices.push_back( vertexBase + (UInt32) index - firstVertex );
            }
        }

        // the vertices
        GUCEF::map< UInt32, UInt16 > localBones;
        section.vertices.resize( patternVertices );
        for ( UInt32 i=0; i<patternVertices; ++i )
        {
            const UInt32 v = firstVertex + i;
            CUnrealSkeletalMesh::SVertex& vertex = section.vertices[ i ];
            memset( &vertex, 0, sizeof( vertex ) );
            for ( UInt32 k=0; k<3; ++k )
            {
                vertex.position[ k ] = positions[ (size_t) v * 3 + k ];
                vertex.tangentZ[ k ] = haveNormals ? normals[ (size_t) v * 3 + k ] : 0.0f;
                vertex.tangentX[ k ] = haveTangents ? tangentsU[ (size_t) v * 3 + k ] : 0.0f;
                vertex.tangentY[ k ] = haveTangents ? tangentsV[ (size_t) v * 3 + k ] : 0.0f;
            }
            // the handedness: the sign of the determinant of the basis (X, Y, Z)
            const Float32* x = vertex.tangentX;
            const Float32* y = vertex.tangentY;
            const Float32* z = vertex.tangentZ;
            const Float32 determinant = x[ 0 ] * ( y[ 1 ] * z[ 2 ] - y[ 2 ] * z[ 1 ] ) - x[ 1 ] * ( y[ 0 ] * z[ 2 ] - y[ 2 ] * z[ 0 ] ) + x[ 2 ] * ( y[ 0 ] * z[ 1 ] - y[ 1 ] * z[ 0 ] );
            vertex.tangentZ[ 3 ] = determinant < 0.0f ? -1.0f : 1.0f;
            if ( haveUvs )
            {
                const UInt32 channels = uvStarts[ v + 1 ] - uvStarts[ v ];
                if ( channels > CUnrealSkeletalMesh::MaxUvSets )
                {
                    error = "the render vertex " + CORE::UInt32ToString( v ) + " has " + CORE::UInt32ToString( channels ) + " UV channels, more than the " + CORE::UInt32ToString( CUnrealSkeletalMesh::MaxUvSets ) + " a garment carries";
                    return false;
                }
                for ( UInt32 ch=0; ch<channels; ++ch )
                {
                    vertex.uv[ ch ][ 0 ] = uvs[ ( (size_t) uvStarts[ v ] + ch ) * 2 ];
                    vertex.uv[ ch ][ 1 ] = uvs[ ( (size_t) uvStarts[ v ] + ch ) * 2 + 1 ];
                }
                if ( channels > lod.uvSetCount )
                    lod.uvSetCount = channels;
            }
            for ( UInt32 k=0; k<4; ++k )
                vertex.colour[ k ] = haveColours ? ColourByte( colours[ (size_t) v * 4 + k ] ) : 255;

            // the influences: every one with a weight, 16 bit weights that sum to 65535
            const UInt32 influences = boneStarts[ v + 1 ] - boneStarts[ v ];
            UInt32 used = 0;
            Float32 sum = 0.0f;
            for ( UInt32 n=0; n<influences; ++n )
                if ( weights[ boneStarts[ v ] + n ] > 0.0f )
                    sum += weights[ boneStarts[ v ] + n ];
            UInt32 total = 0;
            UInt32 largest = 0;
            for ( UInt32 n=0; n<influences; ++n )
            {
                const Int32 bone = bones[ boneStarts[ v ] + n ];
                const Float32 weight = weights[ boneStarts[ v ] + n ];
                if ( !( weight > 0.0f ) )
                    continue;
                if ( bone < 0 || (UInt32) bone >= boneCount )
                {
                    error = "the render vertex " + CORE::UInt32ToString( v ) + " names the bone " + CORE::Int32ToString( bone ) + ", the skeleton has " + CORE::UInt32ToString( boneCount );
                    return false;
                }
                if ( used >= CUnrealSkeletalMesh::MaxInfluences )
                {
                    error = "the render vertex " + CORE::UInt32ToString( v ) + " has more than " + CORE::UInt32ToString( CUnrealSkeletalMesh::MaxInfluences ) + " bone influences";
                    return false;
                }
                GUCEF::map< UInt32, UInt16 >::iterator local = localBones.find( (UInt32) bone );
                if ( local == localBones.end() )
                {
                    local = localBones.insert( std::pair< UInt32, UInt16 >( (UInt32) bone, (UInt16) section.boneMap.size() ) ).first;
                    section.boneMap.push_back( (UInt16) bone );
                }
                vertex.bones[ used ] = local->second;
                const UInt32 quantised = (UInt32) ( weight / sum * 65535.0f + 0.5f );
                vertex.weights[ used ] = (UInt16) ( quantised > 65535u ? 65535u : quantised );
                total += vertex.weights[ used ];
                if ( vertex.weights[ used ] > vertex.weights[ largest ] )
                    largest = used;
                ++used;
            }
            if ( used > 0 && total != 65535u )
                vertex.weights[ largest ] = (UInt16) ( (Int32) vertex.weights[ largest ] + ( 65535 - (Int32) total ) );
            if ( used > section.maxInfluences )
                section.maxInfluences = used;
        }
        if ( section.maxInfluences > largestInfluences )
            largestInfluences = section.maxInfluences;
        vertexBase += patternVertices;
        lod.sections.push_back( section );
    }
    if ( lod.sections.empty() )
    {
        error = "the cloth collection has no render pattern with faces";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealOutfitConverter::ToGarment( const CUnrealChaosClothReader& outfit, UInt32 piece, CUnrealSkeletalMesh& garment, CORE::CString::StringVector& notes, CORE::CString& error )
{GUCEF_TRACE;

    garment.Clear();
    if ( piece >= outfit.GetPieces().size() )
    {
        error = outfit.GetName() + " has no piece " + CORE::UInt32ToString( piece );
        return false;
    }
    const CUnrealChaosClothReader::CPiece& source = outfit.GetPieces()[ piece ];
    garment.SetName( outfit.GetPieces().size() > 1 ? outfit.GetName() + "_" + source.GetName() : outfit.GetName() );
    garment.SetSkeleton( outfit.GetSkeleton() );
    for ( size_t m=0; m<outfit.GetMaterials().size(); ++m )
    {
        CUnrealSkeletalMesh::SMaterialSlot slot;
        slot.material = outfit.GetMaterials()[ m ].GetMaterial();
        slot.slotName = outfit.GetMaterials()[ m ].GetSlotName();
        for ( UInt32 d=0; d<4; ++d )
            slot.uvDensities[ d ] = 0.0f;
        garment.GetMaterialSlots().push_back( slot );
    }
    if ( garment.GetSkeleton().GetBones().empty() )
    {
        error = outfit.GetName() + " has no reference skeleton";
        return false;
    }

    UInt32 largestInfluences = 0;
    for ( size_t l=0; l<source.GetLods().size(); ++l )
    {
        CUnrealSkeletalMesh::SLod lod;
        CORE::CString problem;
        if ( !ToLod( source.GetLods()[ l ], outfit, garment, lod, largestInfluences, problem ) )
        {
            error = outfit.GetName() + " piece " + source.GetName() + " LOD " + CORE::UInt64ToString( l ) + ": " + problem;
            return false;
        }
        const UInt32 simVertices = GetSimVertexCount( source.GetLods()[ l ] );
        if ( simVertices > 0 )
            notes.push_back( "LOD " + CORE::UInt64ToString( l ) + " has a simulation mesh of " + CORE::UInt32ToString( simVertices ) + " vertices" );
        garment.GetLods().push_back( lod );
    }
    if ( garment.GetLods().empty() )
    {
        error = outfit.GetName() + " piece " + source.GetName() + " has no cloth collection";
        return false;
    }

    // the bounds of LOD 0
    Float64 low[ 3 ] = { 0.0, 0.0, 0.0 };
    Float64 high[ 3 ] = { 0.0, 0.0, 0.0 };
    bool first = true;
    const CUnrealSkeletalMesh::SLod& lod0 = garment.GetLods()[ 0 ];
    for ( size_t s=0; s<lod0.sections.size(); ++s )
        for ( size_t v=0; v<lod0.sections[ s ].vertices.size(); ++v )
            for ( UInt32 k=0; k<3; ++k )
            {
                const Float64 value = lod0.sections[ s ].vertices[ v ].position[ k ];
                if ( first || value < low[ k ] ) low[ k ] = value;
                if ( first || value > high[ k ] ) high[ k ] = value;
                if ( 2 == k ) first = false;
            }
    Float64 radius = 0.0;
    for ( UInt32 k=0; k<3; ++k )
    {
        garment.SetBoundsOrigin( k, ( low[ k ] + high[ k ] ) * 0.5 );
        garment.SetBoundsExtent( k, ( high[ k ] - low[ k ] ) * 0.5 );
        radius += garment.GetBoundsExtent( k ) * garment.GetBoundsExtent( k );
    }
    garment.SetBoundsRadius( radius > 0.0 ? sqrt( radius ) : 0.0 );
    notes.push_back( CORE::UInt32ToString( garment.GetVertexCount( 0 ) ) + " vertices, " + CORE::UInt32ToString( garment.GetTriangleCount( 0 ) ) + " triangles in " +
                     CORE::UInt64ToString( lod0.sections.size() ) + " render patterns, skinned with up to " + CORE::UInt32ToString( largestInfluences ) + " influences" );
    return true;
}

/*-------------------------------------------------------------------------*/

const Float32 CUnrealOutfitConverter::DirectMappingTolerance = 1e-4f;
const char* CUnrealOutfitConverter::PropertyGroupName = "Property";
const char* CUnrealOutfitConverter::BodyPartGroupName = "OutfitCollection::BodyParts";
const Float64 CUnrealOutfitConverter::ResizeKernelConstant = 1.0;

/*-------------------------------------------------------------------------*/

UInt32
CUnrealOutfitConverter::GetBodyPartCount( const CUnrealManagedArrayCollection& outfitCollection )
{GUCEF_TRACE;

    return outfitCollection.GetGroupSize( BodyPartGroupName );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealOutfitConverter::HasCustomResizing( const CUnrealManagedArrayCollection& collection )
{GUCEF_TRACE;

    TFloatVector blend;
    if ( collection.GetFloats( "RenderVertices", "RenderCustomResizingBlend", 1, blend ) )
        for ( size_t i=0; i<blend.size(); ++i )
            if ( 0.0f != blend[ i ] )
                return true;
    if ( collection.GetFloats( "SimVertices3D", "SimCustomResizingBlend", 1, blend ) )
        for ( size_t i=0; i<blend.size(); ++i )
            if ( 0.0f != blend[ i ] )
                return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CUnrealOutfitConverter::CResizeField::CResizeField( void )
    : m_samples( 0 )
    , m_rest()
    , m_coefficients()
    , m_largest( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Float64
CUnrealOutfitConverter::CResizeField::GetLargestSampleDisplacement( void ) const
{GUCEF_TRACE;

    return m_largest;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealOutfitConverter::CResizeField::GetSampleCount( void ) const
{GUCEF_TRACE;

    return m_samples;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealOutfitConverter::CResizeField::Prepare( const CUnrealManagedArrayCollection& outfitCollection ,
                                               UInt32 bodyPart                                      ,
                                               const TFloatVector& targetBodyPositions              ,
                                               CORE::CString& error                                 )
{GUCEF_TRACE;

    m_samples = 0;
    m_rest.clear();
    m_coefficients.clear();
    m_largest = 0.0;
    const CORE::CString part = "The body part " + CORE::UInt32ToString( bodyPart );
    CUnrealManagedArrayCollection::TUInt32Vector indexStarts, restStarts, weightStarts;
    CUnrealManagedArrayCollection::TInt32Vector indices;
    TFloatVector rest, weights;
    if ( bodyPart >= GetBodyPartCount( outfitCollection ) ||
         !outfitCollection.GetIntArrays( BodyPartGroupName, "RBFInterpolationSampleIndices", indexStarts, indices ) ||
         !outfitCollection.GetFloatArrays( BodyPartGroupName, "RBFInterpolationSampleRestPositions", restStarts, rest ) ||
         !outfitCollection.GetFloatArrays( BodyPartGroupName, "RBFInterpolationWeights", weightStarts, weights ) ||
         indexStarts.size() <= bodyPart + 1 || restStarts.size() <= bodyPart + 1 || weightStarts.size() <= bodyPart + 1 )
    {
        error = part + " has no resizing RBF (RBFInterpolationSampleIndices, RBFInterpolationSampleRestPositions, RBFInterpolationWeights)";
        return false;
    }
    const UInt32 first = indexStarts[ bodyPart ];
    const UInt32 n = indexStarts[ bodyPart + 1 ] - first;
    const UInt32 m = n + 4;
    if ( 0 == n || restStarts[ bodyPart + 1 ] - restStarts[ bodyPart ] != n || (UInt64) weightStarts[ bodyPart + 1 ] - weightStarts[ bodyPart ] != (UInt64) m * m ||
         (UInt64) restStarts[ bodyPart + 1 ] * 3 > rest.size() || weightStarts[ bodyPart + 1 ] > weights.size() || indexStarts[ bodyPart + 1 ] > indices.size() )
    {
        error = part + " has " + CORE::UInt32ToString( n ) + " samples with " + CORE::UInt32ToString( restStarts[ bodyPart + 1 ] - restStarts[ bodyPart ] ) +
                " rest positions and " + CORE::UInt32ToString( weightStarts[ bodyPart + 1 ] - weightStarts[ bodyPart ] ) + " weights: (samples + 4)^2 weights are needed";
        return false;
    }
    if ( 0 != targetBodyPositions.size() % 3 )
    {
        error = part + ": the positions of the target body are not x, y, z triples";
        return false;
    }
    const Float32* s = &rest[ (size_t) restStarts[ bodyPart ] * 3 ];
    const Float32* w = &weights[ weightStarts[ bodyPart ] ];
    const UInt64 bodyVertices = targetBodyPositions.size() / 3;

    // the displacement of the samples, then the coefficients per axis; the last four entries of the right side are 0
    GUCEF::vector< Float64 > displacement( (size_t) n * 3 );
    for ( UInt32 i=0; i<n; ++i )
    {
        const Int32 vertex = indices[ first + i ];
        if ( vertex < 0 || (UInt64) vertex >= bodyVertices )
        {
            error = part + ": sample " + CORE::UInt32ToString( i ) + " is vertex " + CORE::Int32ToString( vertex ) + " of the body the outfit was made on; the target body has " +
                    CORE::UInt64ToString( bodyVertices ) + " vertices: the body has another topology";
            return false;
        }
        Float64 squared = 0.0;
        for ( UInt32 a=0; a<3; ++a )
        {
            displacement[ i * 3 + a ] = (Float64) targetBodyPositions[ (size_t) vertex * 3 + a ] - (Float64) s[ i * 3 + a ];
            squared += displacement[ i * 3 + a ] * displacement[ i * 3 + a ];
        }
        if ( sqrt( squared ) > m_largest )
            m_largest = sqrt( squared );
    }
    m_coefficients.assign( (size_t) m * 3, 0.0 );
    for ( UInt32 r=0; r<m; ++r )
        for ( UInt32 k=0; k<n; ++k )
        {
            const Float64 weight = w[ (size_t) r * m + k ];
            for ( UInt32 a=0; a<3; ++a )
                m_coefficients[ r * 3 + a ] += weight * displacement[ k * 3 + a ];
        }
    m_rest.assign( s, s + (size_t) n * 3 );
    m_samples = n;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitConverter::CResizeField::Evaluate( const Float64* position, Float64* move, Float64* jacobian ) const
{GUCEF_TRACE;

    const UInt32 n = m_samples;
    const Float64 c2 = ResizeKernelConstant * ResizeKernelConstant;
    const Float64* c = &m_coefficients[ 0 ];
    for ( UInt32 a=0; a<3; ++a )
        move[ a ] = c[ n * 3 + a ] + c[ ( n + 1 ) * 3 + a ] * position[ 0 ] + c[ ( n + 2 ) * 3 + a ] * position[ 1 ] + c[ ( n + 3 ) * 3 + a ] * position[ 2 ];
    if ( GUCEF_NULL != jacobian )
        for ( UInt32 a=0; a<3; ++a )
            for ( UInt32 b=0; b<3; ++b )
                jacobian[ a * 3 + b ] = c[ ( n + 1 + b ) * 3 + a ];
    for ( UInt32 i=0; i<n; ++i )
    {
        const Float64 d[ 3 ] = { position[ 0 ] - m_rest[ i * 3 ], position[ 1 ] - m_rest[ i * 3 + 1 ], position[ 2 ] - m_rest[ i * 3 + 2 ] };
        const Float64 phi = sqrt( d[ 0 ] * d[ 0 ] + d[ 1 ] * d[ 1 ] + d[ 2 ] * d[ 2 ] + c2 );
        for ( UInt32 a=0; a<3; ++a )
            move[ a ] += c[ i * 3 + a ] * phi;
        if ( GUCEF_NULL != jacobian )
            for ( UInt32 a=0; a<3; ++a )
                for ( UInt32 b=0; b<3; ++b )
                    jacobian[ a * 3 + b ] += c[ i * 3 + a ] * d[ b ] / phi;
    }
}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitConverter::CResizeField::MovePositions( TFloatVector& positions ) const
{GUCEF_TRACE;

    const size_t count = positions.size() / 3;
    for ( size_t v=0; v<count; ++v )
    {
        const Float64 p[ 3 ] = { positions[ v * 3 ], positions[ v * 3 + 1 ], positions[ v * 3 + 2 ] };
        Float64 move[ 3 ];
        Evaluate( p, move, GUCEF_NULL );
        for ( UInt32 a=0; a<3; ++a )
            positions[ v * 3 + a ] = (Float32) ( p[ a ] + move[ a ] );
    }
}

/*-------------------------------------------------------------------------*/

/** The inverse transpose of a row major 3x3 matrix with the determinant of it; false when it is singular */
static bool
InverseTranspose( const Float64* m, Float64* out )
{GUCEF_TRACE;

    const Float64 c0 = m[ 4 ] * m[ 8 ] - m[ 5 ] * m[ 7 ];
    const Float64 c1 = m[ 5 ] * m[ 6 ] - m[ 3 ] * m[ 8 ];
    const Float64 c2 = m[ 3 ] * m[ 7 ] - m[ 4 ] * m[ 6 ];
    const Float64 det = m[ 0 ] * c0 + m[ 1 ] * c1 + m[ 2 ] * c2;
    if ( fabs( det ) < 1e-12 )
        return false;
    // the inverse transpose is the cofactor matrix over the determinant
    out[ 0 ] = c0 / det;
    out[ 1 ] = c1 / det;
    out[ 2 ] = c2 / det;
    out[ 3 ] = ( m[ 2 ] * m[ 7 ] - m[ 1 ] * m[ 8 ] ) / det;
    out[ 4 ] = ( m[ 0 ] * m[ 8 ] - m[ 2 ] * m[ 6 ] ) / det;
    out[ 5 ] = ( m[ 1 ] * m[ 6 ] - m[ 0 ] * m[ 7 ] ) / det;
    out[ 6 ] = ( m[ 1 ] * m[ 5 ] - m[ 2 ] * m[ 4 ] ) / det;
    out[ 7 ] = ( m[ 2 ] * m[ 3 ] - m[ 0 ] * m[ 5 ] ) / det;
    out[ 8 ] = ( m[ 0 ] * m[ 4 ] - m[ 1 ] * m[ 3 ] ) / det;
    return true;
}

/*-------------------------------------------------------------------------*/

/** Turns the direction at 'at' by a row major 3x3 matrix and gives it its unit length back; a direction of length 0 stays */
static void
TurnDirection( const Float64* matrix, Float32* at )
{GUCEF_TRACE;

    Float64 turned[ 3 ];
    for ( UInt32 a=0; a<3; ++a )
        turned[ a ] = matrix[ a * 3 ] * at[ 0 ] + matrix[ a * 3 + 1 ] * at[ 1 ] + matrix[ a * 3 + 2 ] * at[ 2 ];
    const Float64 length = sqrt( turned[ 0 ] * turned[ 0 ] + turned[ 1 ] * turned[ 1 ] + turned[ 2 ] * turned[ 2 ] );
    if ( length > 0.0 )
        for ( UInt32 a=0; a<3; ++a )
            at[ a ] = (Float32) ( turned[ a ] / length );
}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitConverter::CResizeField::MoveVertex( Float32* position, Float32* normal, Float32* tangentU, Float32* tangentV ) const
{GUCEF_TRACE;

    const Float64 p[ 3 ] = { position[ 0 ], position[ 1 ], position[ 2 ] };
    const bool directions = GUCEF_NULL != normal || GUCEF_NULL != tangentU || GUCEF_NULL != tangentV;
    Float64 move[ 3 ];
    Float64 jacobian[ 9 ];
    Evaluate( p, move, directions ? jacobian : GUCEF_NULL );
    for ( UInt32 a=0; a<3; ++a )
        position[ a ] = (Float32) ( p[ a ] + move[ a ] );
    if ( !directions )
        return;

    // the gradient of the deformation: identity plus the gradient of the displacement
    for ( UInt32 a=0; a<3; ++a )
        jacobian[ a * 4 ] += 1.0;
    if ( GUCEF_NULL != tangentU )
        TurnDirection( jacobian, tangentU );
    if ( GUCEF_NULL != tangentV )
        TurnDirection( jacobian, tangentV );
    Float64 inverseTranspose[ 9 ];
    if ( GUCEF_NULL != normal && InverseTranspose( jacobian, inverseTranspose ) )
        TurnDirection( inverseTranspose, normal );
}

/*-------------------------------------------------------------------------*/

void
CUnrealOutfitConverter::CResizeField::MoveVertices( TFloatVector& positions, TFloatVector& normals, TFloatVector& tangents ) const
{GUCEF_TRACE;

    const size_t count = positions.size() / 3;
    const bool turnNormals = normals.size() == positions.size();
    const bool turnTangents = tangents.size() == positions.size();
    for ( size_t v=0; v<count; ++v )
        MoveVertex( &positions[ v * 3 ], turnNormals ? &normals[ v * 3 ] : GUCEF_NULL, turnTangents ? &tangents[ v * 3 ] : GUCEF_NULL, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealOutfitConverter::ResizeToBody( const CUnrealManagedArrayCollection& outfitCollection ,
                                      UInt32 bodyPart                                      ,
                                      const TFloatVector& targetBodyPositions              ,
                                      TFloatVector& positions                              ,
                                      CORE::CString& error                                 )
{GUCEF_TRACE;

    if ( 0 != positions.size() % 3 )
    {
        error = "The body part " + CORE::UInt32ToString( bodyPart ) + ": the positions are not x, y, z triples";
        return false;
    }
    CResizeField field;
    if ( !field.Prepare( outfitCollection, bodyPart, targetBodyPositions, error ) )
        return false;
    field.MovePositions( positions );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealOutfitConverter::GetPhysicsAssetPath( const CUnrealManagedArrayCollection& collection )
{GUCEF_TRACE;

    CORE::CString::StringVector paths;
    if ( !collection.GetStrings( "Lods", "PhysicsAssetSoftObjectPathName", paths ) )
        collection.GetStrings( "Lods", "PhysicsAssetPathName", paths );
    for ( size_t i=0; i<paths.size(); ++i )
        if ( !paths[ i ].IsNULLOrEmpty() && "None" != paths[ i ] )
            return paths[ i ];
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealOutfitConverter::AddCloth( const CUnrealChaosClothReader& outfit                        ,
                                  UInt32 piece                                                 ,
                                  UInt32 lod                                                   ,
                                  UInt32 meshIndex                                             ,
                                  UInt32 skinIndex                                             ,
                                  const TUInt32Vector& colliderNodes                           ,
                                  const CUnrealCharacterAssembler::SResult* assembly           ,
                                  ASSETCONVERTER::CAssetScene& scene                           ,
                                  ASSETCONVERTER::CConversionReport& report                    ,
                                  Int32& clothIndex                                            ,
                                  const CResizeField* resize                                   )
{GUCEF_TRACE;

    clothIndex = -1;
    if ( piece >= outfit.GetPieces().size() || lod >= outfit.GetPieces()[ piece ].GetLods().size() )
    {
        report.AddError( "unreal", outfit.GetName(), "The outfit has no piece " + CORE::UInt32ToString( piece ) + " with a LOD " + CORE::UInt32ToString( lod ) );
        return false;
    }
    const CUnrealChaosClothReader::CPiece& source = outfit.GetPieces()[ piece ];
    const CUnrealManagedArrayCollection& c = source.GetLods()[ lod ];
    const UInt32 simCount = c.GetGroupSize( "SimVertices3D" );
    if ( 0 == simCount )
        return true;
    if ( meshIndex >= scene.m_meshes.size() || skinIndex >= scene.m_skins.size() )
    {
        report.AddError( "unreal", outfit.GetName(), "The mesh or the skin of the garment is not in the scene: the cloth cannot be added" );
        return false;
    }
    const CORE::CString subject = outfit.GetName() + ( outfit.GetPieces().size() > 1 ? " piece " + source.GetName() : CORE::CString::Empty ) + " LOD " + CORE::UInt32ToString( lod );
    ASSETCONVERTER::CAssetCloth cloth;
    cloth.name = scene.m_meshes[ meshIndex ].name;
    cloth.source = ASSETCONVERTER::CLOTHSOURCE_CHAOS;
    cloth.mesh = (Int32) meshIndex;
    cloth.skin = (Int32) skinIndex;
    cloth.colliderNodes = colliderNodes;

    // the engine's own proxy deformer data is not converted: a cloth without it would draw its render vertices otherwise
    const CUnrealManagedArrayCollection::TAttributeVector& attributes = c.GetAttributes();
    for ( size_t a=0; a<attributes.size(); ++a )
    {
        if ( "RenderVertices" == attributes[ a ].GetGroup() && 0 == attributes[ a ].GetName().HasSubstr( "RenderDeformer" ) && attributes[ a ].GetCount() > 0 )
        {
            report.AddError( "unreal", subject, "The render vertices carry the proxy deformer data of the engine (" + attributes[ a ].GetName() + "), which is not converted: the garment is drawn skinned, without the cloth" );
            return false;
        }
    }

    // the simulation vertices: positions, normals, skinning on the joints of the skin by bone name
    if ( !c.GetFloats( "SimVertices3D", "SimPosition3D", 3, cloth.simPositions ) || cloth.simPositions.size() != (size_t) simCount * 3 )
    {
        report.AddError( "unreal", subject, "The simulation vertices have no positions of the size of their group" );
        return false;
    }
    if ( c.GetFloats( "SimVertices3D", "SimNormal", 3, cloth.simNormals ) && cloth.simNormals.size() != cloth.simPositions.size() )
    {
        report.AddError( "unreal", subject, "The simulation normals do not match the simulation vertices" );
        return false;
    }
    if ( GUCEF_NULL != resize )
    {
        // the simulation vertices follow the garment to the body of the character, their normals turn with them
        TFloatVector noTangents;
        TFloatVector noNormals;
        resize->MoveVertices( cloth.simPositions, cloth.simNormals.empty() ? noNormals : cloth.simNormals, noTangents );
    }
    {
        TUInt32Vector boneStarts, weightStarts;
        TInt32Vector bones;
        TFloatVector weights;
        if ( !c.GetIntArrays( "SimVertices3D", "SimBoneIndices", boneStarts, bones ) || !c.GetFloatArrays( "SimVertices3D", "SimBoneWeights", weightStarts, weights ) ||
             boneStarts.size() != (size_t) simCount + 1 || boneStarts != weightStarts || bones.size() != weights.size() )
        {
            report.AddError( "unreal", subject, "The bone indices and weights of the simulation vertices are missing or do not pair up" );
            return false;
        }
        GUCEF::map< CORE::CString, UInt32 > jointByName;
        const ASSETCONVERTER::CAssetSkin& skin = scene.m_skins[ skinIndex ];
        for ( size_t j=0; j<skin.joints.size(); ++j )
            if ( skin.joints[ j ] < scene.m_nodes.size() )
                jointByName.insert( std::pair< CORE::CString, UInt32 >( scene.m_nodes[ skin.joints[ j ] ].name.Lowercase(), (UInt32) j ) );
        const CUnrealReferenceSkeleton::TBoneVector& skeletonBones = outfit.GetSkeleton().GetBones();
        UInt32 influences = 1;
        for ( UInt32 v=0; v<simCount; ++v )
            if ( boneStarts[ v + 1 ] - boneStarts[ v ] > influences )
                influences = boneStarts[ v + 1 ] - boneStarts[ v ];
        cloth.simInfluencesPerVertex = influences;
        cloth.simJoints.assign( (size_t) simCount * influences, 0 );
        cloth.simWeights.assign( (size_t) simCount * influences, 0.0f );
        for ( UInt32 v=0; v<simCount; ++v )
        {
            for ( UInt32 n=0; n<boneStarts[ v + 1 ] - boneStarts[ v ]; ++n )
            {
                const Int32 bone = bones[ boneStarts[ v ] + n ];
                GUCEF::map< CORE::CString, UInt32 >::const_iterator joint = bone >= 0 && (size_t) bone < skeletonBones.size() ? jointByName.find( skeletonBones[ (size_t) bone ].name.Lowercase() ) : jointByName.end();
                if ( joint == jointByName.end() )
                {
                    report.AddError( "unreal", subject, "The simulation vertex " + CORE::UInt32ToString( v ) + " names the bone " + CORE::Int32ToString( bone ) + ", which is not a joint of the skin of the garment" );
                    return false;
                }
                cloth.simJoints[ (size_t) v * influences + n ] = (*joint).second;
                cloth.simWeights[ (size_t) v * influences + n ] = weights[ boneStarts[ v ] + n ];
            }
        }
    }

    // the 3D faces and the 2D pattern, both turned into the counter-clockwise order of the scene
    TInt32Vector indices;
    if ( !c.GetInts( "SimFaces", "SimIndices3D", 3, indices ) || !TrianglesOf( indices, simCount, cloth.simTriangles ) )
    {
        report.AddError( "unreal", subject, "The simulation faces are missing or name a vertex beyond the " + CORE::UInt32ToString( simCount ) + " simulation vertices" );
        return false;
    }
    const UInt32 patternCount = c.GetGroupSize( "SimVertices2D" );
    if ( patternCount > 0 )
    {
        TInt32Vector lookup;
        if ( !c.GetFloats( "SimVertices2D", "SimPosition2D", 2, cloth.simPatternPositions ) || !c.GetInts( "SimVertices2D", "SimVertex3DLookup", 1, lookup ) ||
             cloth.simPatternPositions.size() != (size_t) patternCount * 2 || lookup.size() != patternCount ||
             !c.GetInts( "SimFaces", "SimIndices2D", 3, indices ) || !TrianglesOf( indices, patternCount, cloth.simPatternTriangles ) )
        {
            report.AddError( "unreal", subject, "The 2D pattern of the simulation mesh is incomplete" );
            return false;
        }
        cloth.simPatternToSim.resize( patternCount );
        for ( UInt32 i=0; i<patternCount; ++i )
        {
            if ( lookup[ i ] < 0 || (UInt32) lookup[ i ] >= simCount )
            {
                report.AddError( "unreal", subject, "The pattern vertex " + CORE::UInt32ToString( i ) + " names the simulation vertex " + CORE::Int32ToString( lookup[ i ] ) + " of " + CORE::UInt32ToString( simCount ) );
                return false;
            }
            cloth.simPatternToSim[ i ] = (UInt32) lookup[ i ];
        }
    }

    // the long range tethers: per simulation vertex its kinematic anchors and their reference lengths
    {
        TUInt32Vector anchorStarts, lengthStarts;
        TInt32Vector anchors;
        const bool haveAnchors = c.GetIntArrays( "SimVertices3D", "TetherKinematicIndex", anchorStarts, anchors );
        const bool haveLengths = c.GetFloatArrays( "SimVertices3D", "TetherReferenceLength", lengthStarts, cloth.tetherLengths );
        if ( haveAnchors != haveLengths || ( haveAnchors && ( anchorStarts != lengthStarts || anchorStarts.size() != (size_t) simCount + 1 || anchors.size() != cloth.tetherLengths.size() ) ) )
        {
            report.AddError( "unreal", subject, "The tether anchors and reference lengths of the simulation vertices do not pair up" );
            return false;
        }
        if ( haveAnchors && !anchors.empty() )
        {
            cloth.tetherStarts = anchorStarts;
            cloth.tetherAnchors.resize( anchors.size() );
            for ( size_t i=0; i<anchors.size(); ++i )
            {
                if ( anchors[ i ] < 0 || (UInt32) anchors[ i ] >= simCount )
                {
                    report.AddError( "unreal", subject, "A tether names the simulation vertex " + CORE::Int32ToString( anchors[ i ] ) + " of " + CORE::UInt32ToString( simCount ) );
                    return false;
                }
                cloth.tetherAnchors[ i ] = (UInt32) anchors[ i ];
            }
        }
        else
            cloth.tetherLengths.clear();
    }

    // the weight maps: every float attribute of the simulation vertices that the collection does not have for itself
    for ( size_t a=0; a<attributes.size(); ++a )
    {
        const CUnrealManagedArrayCollection::CAttribute& attribute = attributes[ a ];
        if ( "SimVertices3D" != attribute.GetGroup() || 9 != attribute.GetType() || IsOwnSimVertexAttribute( attribute.GetName() ) )
            continue;
        ASSETCONVERTER::CAssetClothWeightMap map;
        map.name = attribute.GetName();
        if ( !c.GetFloats( "SimVertices3D", attribute.GetName(), 1, map.values ) || map.values.size() != simCount )
        {
            report.AddError( "unreal", subject, "The weight map " + attribute.GetName() + " does not have a value per simulation vertex" );
            return false;
        }
        cloth.weightMaps.push_back( map );
    }

    // the simulation properties: those of a quantity the solver has under its name, the others kept and reported
    CORE::CDataNode* facts = cloth.extras.FindOrAddChild( "unreal", GUCEF_DATATYPE_OBJECT );
    facts->SetAttribute( "asset", outfit.GetName() );
    facts->SetAttribute( "class", outfit.GetClassName() );
    facts->SetAttribute( "piece", source.GetName() );
    facts->SetAttribute( "lod", lod );
    CORE::CString unmapped;
    CORE::CString disabled;
    UInt32 propertyCount = 0;
    {
        CORE::CString::StringVector keys, strings;
        TFloatVector lows, highs;
        TInt32Vector flags;
        const UInt32 count = c.GetGroupSize( PropertyGroupName );
        if ( count > 0 && ( !c.GetStrings( PropertyGroupName, "Key", keys ) || keys.size() != count ) )
        {
            report.AddError( "unreal", subject, "The simulation properties have no key per property" );
            return false;
        }
        const bool haveLows = c.GetFloats( PropertyGroupName, "LowValue", 3, lows ) && lows.size() == (size_t) count * 3;
        const bool haveHighs = c.GetFloats( PropertyGroupName, "HighValue", 3, highs ) && highs.size() == (size_t) count * 3;
        const bool haveStrings = c.GetStrings( PropertyGroupName, "StringValue", strings ) && strings.size() == count;
        const bool haveFlags = c.GetInts( PropertyGroupName, "Flags", 1, flags ) && flags.size() == count;
        propertyCount = count;

        // the settings that decide how other properties read
        bool legacyBackstop = false;
        bool gravityOverride = false;
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( haveFlags && 0 == ( flags[ i ] & PropertyEnabledFlag ) )
                continue;
            if ( "UseLegacyBackstop" == keys[ i ] && haveLows )
                legacyBackstop = lows[ (size_t) i * 3 ] != 0.0f;
            if ( "UseGravityOverride" == keys[ i ] && haveLows )
                gravityOverride = lows[ (size_t) i * 3 ] != 0.0f;
        }

        CORE::CDataNode* kept = GUCEF_NULL;
        for ( UInt32 i=0; i<count; ++i )
        {
            const CORE::CString& key = keys[ i ];
            if ( haveFlags && 0 == ( flags[ i ] & PropertyEnabledFlag ) )
            {
                disabled += ( disabled.IsNULLOrEmpty() ? "" : ", " ) + key;
                continue;
            }
            const Float32 low = haveLows ? lows[ (size_t) i * 3 ] : 0.0f;
            const Float32 high = haveHighs ? highs[ (size_t) i * 3 ] : low;
            const CORE::CString text = haveStrings ? strings[ i ] : CORE::CString::Empty;
            Int32 mapped = -1;
            for ( UInt32 k=0; k<PropertyKeyCount && mapped < 0; ++k )
                if ( key == PropertyKeys[ k ] )
                    mapped = (Int32) k;
            if ( legacyBackstop && ( "BackstopDistance" == key || "BackstopRadius" == key ) )
                mapped = -1;

            ASSETCONVERTER::CAssetClothParameter parameter;
            parameter.low = low;
            parameter.high = high;
            bool done = false;
            if ( mapped >= 0 )
            {
                parameter.name = SolverParameters[ mapped ];
                parameter.isDistance = PropertyIsDistance[ mapped ];
                done = true;
            }
            else
            if ( "LinearVelocityScale" == key && haveLows && haveHighs && lows[ (size_t) i * 3 ] == lows[ (size_t) i * 3 + 1 ] && lows[ (size_t) i * 3 ] == lows[ (size_t) i * 3 + 2 ] &&
                 highs[ (size_t) i * 3 ] == highs[ (size_t) i * 3 + 1 ] && highs[ (size_t) i * 3 ] == highs[ (size_t) i * 3 + 2 ] )
            {
                // the solver scales the linear motion by one value for all axes
                parameter.name = "linearVelocityScale";
                done = true;
            }
            else
            if ( "GravityOverride" == key && gravityOverride && haveLows && 0.0f == lows[ (size_t) i * 3 ] && 0.0f == lows[ (size_t) i * 3 + 1 ] && lows[ (size_t) i * 3 + 2 ] < 0.0f )
            {
                // the solver's gravity points down the up axis of the scene: Unreal's -Z
                parameter.name = "gravity";
                parameter.low = -lows[ (size_t) i * 3 + 2 ];
                parameter.high = parameter.low;
                parameter.isDistance = true;
                done = true;
            }
            else
            if ( "UseLegacyBackstop" == key || "UseGravityOverride" == key )
                done = !( "UseLegacyBackstop" == key && legacyBackstop );

            if ( done && !parameter.name.IsNULLOrEmpty() )
            {
                if ( !text.IsNULLOrEmpty() )
                {
                    if ( cloth.FindWeightMap( text ) >= 0 )
                        parameter.weightMap = text;
                    else
                        report.AddWarning( "unreal", subject, "The simulation property " + key + " names the weight map " + text + ", which the simulation vertices do not have: the value " + CORE::FloatToString( low ) + " holds for every vertex" );
                }
                if ( cloth.FindParameter( parameter.name ) >= 0 )
                {
                    report.AddError( "unreal", subject, "The simulation property " + key + " is set twice" );
                    return false;
                }
                cloth.parameters.push_back( parameter );
            }
            else
            if ( !done )
            {
                unmapped += ( unmapped.IsNULLOrEmpty() ? "" : ", " ) + key;
                if ( GUCEF_NULL == kept )
                    kept = facts->FindOrAddChild( "properties", GUCEF_DATATYPE_ARRAY );
                CORE::CDataNode* entry = kept->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                entry->SetAttribute( "key", key );
                if ( haveLows )
                {
                    entry->SetAttribute( "lowX", lows[ (size_t) i * 3 ] );
                    entry->SetAttribute( "lowY", lows[ (size_t) i * 3 + 1 ] );
                    entry->SetAttribute( "lowZ", lows[ (size_t) i * 3 + 2 ] );
                }
                if ( haveHighs )
                {
                    entry->SetAttribute( "highX", highs[ (size_t) i * 3 ] );
                    entry->SetAttribute( "highY", highs[ (size_t) i * 3 + 1 ] );
                    entry->SetAttribute( "highZ", highs[ (size_t) i * 3 + 2 ] );
                }
                if ( !text.IsNULLOrEmpty() )
                    entry->SetAttribute( "string", text );
                if ( haveFlags )
                    entry->SetAttribute( "flags", flags[ i ] );
            }
        }
    }

    // the groups the cloth has no counterpart for
    CORE::CString unconverted;
    for ( UInt32 g=0; g<UnconvertedSimGroupCount; ++g )
    {
        const UInt32 size = c.GetGroupSize( UnconvertedSimGroups[ g ] );
        if ( 0 == size )
            continue;
        facts->SetAttribute( UnconvertedSimGroups[ g ], size );
        unconverted += ( unconverted.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( UnconvertedSimGroups[ g ] ) + " (" + CORE::UInt32ToString( size ) + ")";
    }
    const CORE::CString physicsAsset = GetPhysicsAssetPath( c );
    if ( !physicsAsset.IsNULLOrEmpty() )
        facts->SetAttribute( "physicsAsset", physicsAsset );

    // the render vertices of the garment: those of the render patterns with faces, in the order of the submeshes
    TUInt32Vector patternFirsts, patternCounts;
    TFloatVector renderPositions;
    if ( !GetGarmentPatterns( c, patternFirsts, patternCounts ) || !c.GetFloats( "RenderVertices", "RenderPosition", 3, renderPositions ) )
    {
        report.AddError( "unreal", subject, "The render patterns of the cloth collection cannot be read" );
        return false;
    }
    if ( GUCEF_NULL != resize )
        resize->MovePositions( renderPositions );
    ASSETCONVERTER::CAssetMesh& mesh = scene.m_meshes[ meshIndex ];
    if ( mesh.subMeshes.size() != patternFirsts.size() )
    {
        report.AddError( "unreal", subject, "The garment mesh has " + CORE::UInt64ToString( mesh.subMeshes.size() ) + " submeshes for " + CORE::UInt64ToString( patternFirsts.size() ) + " render patterns" );
        return false;
    }
    TUInt32Vector renderVertices;
    bool moved = false;
    for ( size_t p=0; p<patternFirsts.size(); ++p )
    {
        const ASSETCONVERTER::CAssetSubMesh& subMesh = mesh.subMeshes[ p ];
        if ( subMesh.GetVertexCount() != patternCounts[ p ] || (size_t) ( patternFirsts[ p ] + patternCounts[ p ] ) * 3 > renderPositions.size() )
        {
            report.AddError( "unreal", subject, "The submesh " + CORE::UInt64ToString( p ) + " of the garment does not hold the render vertices of its pattern" );
            return false;
        }
        cloth.subMeshes.push_back( (UInt32) p );
        for ( UInt32 i=0; i<patternCounts[ p ]; ++i )
        {
            const UInt32 v = patternFirsts[ p ] + i;
            renderVertices.push_back( v );
            for ( UInt32 k=0; k<3 && !moved; ++k )
                moved = subMesh.m_positions[ (size_t) i * 3 + k ] != renderPositions[ (size_t) v * 3 + k ];
        }
    }

    // direct: every render vertex has a simulation vertex at its place
    {
        GUCEF::vector< std::pair< Float32, UInt32 > > byX( simCount );
        for ( UInt32 s=0; s<simCount; ++s )
            byX[ s ] = std::pair< Float32, UInt32 >( cloth.simPositions[ (size_t) s * 3 ], s );
        std::sort( byX.begin(), byX.end() );
        cloth.mapping = ASSETCONVERTER::CLOTHMAPPING_DIRECT;
        cloth.renderToSim.assign( renderVertices.size(), ASSETCONVERTER::CAssetCloth::RenderKinematic );
        const Float32 tolerance = DirectMappingTolerance;
        for ( size_t r=0; r<renderVertices.size(); ++r )
        {
            const TVector point = VectorAt( renderPositions, renderVertices[ r ] );
            GUCEF::vector< std::pair< Float32, UInt32 > >::const_iterator s = std::lower_bound( byX.begin(), byX.end(), std::pair< Float32, UInt32 >( point.x - tolerance, 0 ) );
            Float32 best = tolerance * tolerance;
            for ( ; s != byX.end() && (*s).first <= point.x + tolerance; ++s )
            {
                const Float32 distance = ( VectorAt( cloth.simPositions, (*s).second ) - point ).GetSquaredLength();
                if ( distance < best || ( distance == best && ( ASSETCONVERTER::CAssetCloth::RenderKinematic == cloth.renderToSim[ r ] || (*s).second < cloth.renderToSim[ r ] ) ) )
                {
                    best = distance;
                    cloth.renderToSim[ r ] = (*s).second;
                }
            }
            if ( ASSETCONVERTER::CAssetCloth::RenderKinematic == cloth.renderToSim[ r ] )
            {
                cloth.mapping = ASSETCONVERTER::CLOTHMAPPING_PROXY;
                cloth.renderToSim.clear();
                break;
            }
        }
    }

    // proxy: every render vertex on its nearest simulation triangle
    Float32 largestResidual = 0.0f;
    if ( ASSETCONVERTER::CLOTHMAPPING_PROXY == cloth.mapping )
    {
        if ( cloth.simNormals.empty() )
        {
            report.AddError( "unreal", subject, "The render vertices are not the simulation vertices and the simulation mesh has no normals to map them with" );
            return false;
        }
        GEOMETRY::TFloat32TriangleMesh simMesh;
        simMesh.Reserve( simCount, (UInt32) ( cloth.simTriangles.size() / 3 ) );
        for ( UInt32 v=0; v<simCount; ++v )
            simMesh.AddVertex( TPoint( VectorAt( cloth.simPositions, v ) ) );
        for ( size_t t=0; t+2<cloth.simTriangles.size(); t+=3 )
            simMesh.AddTriangle( cloth.simTriangles[ t ], cloth.simTriangles[ t + 1 ], cloth.simTriangles[ t + 2 ] );
        GEOMETRY::TFloat32MeshBvh hierarchy;
        if ( cloth.simTriangles.empty() || !hierarchy.Build( simMesh ) )
        {
            report.AddError( "unreal", subject, "The simulation mesh has no triangles to map the render vertices onto" );
            return false;
        }
        cloth.proxyInfluences = 1;
        cloth.proxyTriangles.resize( renderVertices.size() );
        cloth.proxyData.resize( renderVertices.size() * ASSETCONVERTER::CAssetCloth::ProxyDataStride );
        for ( size_t r=0; r<renderVertices.size(); ++r )
        {
            const TVector point = VectorAt( renderPositions, renderVertices[ r ] );
            GEOMETRY::TFloat32MeshBvh::TClosestPoint closest;
            if ( !hierarchy.GetClosestPoint( TPoint( point ), GUCEFCORE_FLOAT32MAX, closest ) )
            {
                report.AddError( "unreal", subject, "No simulation triangle is found for the render vertex " + CORE::UInt32ToString( renderVertices[ r ] ) );
                return false;
            }
            const Int32 triangle = (Int32) closest.triangle;
            TVector normals[ 3 ];
            for ( UInt32 k=0; k<3; ++k )
                normals[ k ] = VectorAt( cloth.simNormals, cloth.simTriangles[ (size_t) triangle * 3 + k ] );
            Float32* data = &cloth.proxyData[ r * ASSETCONVERTER::CAssetCloth::ProxyDataStride ];
            const Float32 residual = SolveProxyEntry( TriangleOf( cloth.simPositions, cloth.simTriangles, (UInt32) triangle ), normals, point, data );
            data[ 4 ] = 1.0f;
            cloth.proxyTriangles[ r ] = (UInt32) triangle;
            if ( residual > largestResidual )
                largestResidual = residual;
        }
    }

    // the simulation vertices follow the render vertices into the shared bind pose of the assembly
    if ( moved && GUCEF_NULL != assembly )
    {
        ASSETCONVERTER::CAssetSubMesh simulation;
        simulation.m_positions = cloth.simPositions;
        simulation.m_normals = cloth.simNormals;
        simulation.m_joints = cloth.simJoints;
        simulation.m_weights = cloth.simWeights;
        simulation.m_influencesPerVertex = cloth.simInfluencesPerVertex;
        GUCEF::vector< UInt32 > jointMap( outfit.GetSkeleton().GetBones().size(), 0 );
        const ASSETCONVERTER::CAssetSkin& skin = scene.m_skins[ skinIndex ];
        for ( size_t b=0; b<jointMap.size(); ++b )
            for ( size_t j=0; j<skin.joints.size(); ++j )
                if ( skin.joints[ j ] < scene.m_nodes.size() && scene.m_nodes[ skin.joints[ j ] ].name.Equals( outfit.GetSkeleton().GetBones()[ b ].name, false ) )
                {
                    jointMap[ b ] = (UInt32) j;
                    break;
                }
        Float32 largestMove = 0.0f;
        const UInt32 movedCount = CUnrealCharacterAssembler::MoveIntoSharedBindPose( outfit.GetSkeleton(), jointMap, *assembly, scene, simulation, largestMove );
        cloth.simPositions = simulation.m_positions;
        cloth.simNormals = simulation.m_normals;
        report.AddInfo( "unreal", subject, CORE::UInt32ToString( movedCount ) + " simulation vertices moved into the bind pose of the body with the render vertices (up to " + CORE::FloatToString( largestMove ) + " cm)" );
    }

    CORE::CString problem;
    if ( !cloth.IsValid( problem ) )
    {
        report.AddError( "unreal", subject, "The cloth of the simulation mesh is not consistent: " + problem );
        return false;
    }
    scene.m_cloths.push_back( cloth );
    clothIndex = (Int32) scene.m_cloths.size() - 1;

    report.AddInfo( "unreal", subject, "Cloth " + cloth.name + ": " + CORE::UInt32ToString( simCount ) + " simulation vertices, " + CORE::UInt64ToString( cloth.simTriangles.size() / 3 ) + " triangles, " +
                    CORE::UInt64ToString( cloth.tetherAnchors.size() ) + " tethers, " + CORE::UInt64ToString( cloth.weightMaps.size() ) + " weight maps, " + CORE::UInt64ToString( cloth.parameters.size() ) + " of " +
                    CORE::UInt32ToString( propertyCount ) + " properties as solver parameters, " + CORE::UInt64ToString( colliderNodes.size() ) + " collider nodes, " +
                    ( ASSETCONVERTER::CLOTHMAPPING_DIRECT == cloth.mapping ? CORE::CString( "render vertices on simulation vertices" ) : "render vertices on their nearest simulation triangle (up to " + CORE::FloatToString( largestResidual ) + " cm from the reference pose)" ) );
    if ( ASSETCONVERTER::CLOTHMAPPING_PROXY == cloth.mapping )
        report.AddApproximation( "unreal", subject, "The render vertices follow their nearest simulation triangle: the engine computes its own mesh to mesh data, with more triangles per vertex, so a deformed cloth bends the render mesh more smoothly there" );
    if ( !unmapped.IsNULLOrEmpty() )
        report.AddWarning( "unreal", subject, "Simulation properties that the solver has no counterpart for, kept in the extras of the cloth: " + unmapped );
    if ( !disabled.IsNULLOrEmpty() )
        report.AddInfo( "unreal", subject, "Simulation properties that are not enabled: " + disabled );
    if ( !unconverted.IsNULLOrEmpty() )
        report.AddWarning( "unreal", subject, "Simulation data that the cloth has no counterpart for, counted in the extras: " + unconverted );
    return true;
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

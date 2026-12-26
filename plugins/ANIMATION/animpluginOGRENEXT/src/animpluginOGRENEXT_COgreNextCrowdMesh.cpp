/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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
#include <string.h>

#include "OgreBitwise.h"
#include "OgreLodStrategy.h"
#include "OgreLodStrategyManager.h"
#include "OgreMatrix3.h"
#include "OgreMeshManager2.h"
#include "OgreQuaternion.h"
#include "OgreRenderSystem.h"
#include "OgreRoot.h"
#include "OgreSubMesh2.h"
#include "Animation/OgreSkeletonDef.h"
#include "Vao/OgreAsyncTicket.h"
#include "Vao/OgreIndexBufferPacked.h"
#include "Vao/OgreVaoManager.h"
#include "Vao/OgreVertexArrayObject.h"


#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "animpluginOGRENEXT_COgreNextCrowdMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::vector< UInt8 >      TByteVector;
typedef GUCEF::vector< UInt32 >     TIndexVector;

const UInt32 InfluenceCount = 4;

/*-------------------------------------------------------------------------*/

/** The values of a vertex element as floats; false for a type that vertices of characters do not have */
bool
ReadElement( const UInt8* source, Ogre::VertexElementType type, Float32* values )
{GUCEF_TRACE;

    values[ 0 ] = values[ 1 ] = values[ 2 ] = 0.0f;
    values[ 3 ] = 1.0f;
    const UInt32 count = Ogre::v1::VertexElement::getTypeCount( type );
    switch ( type )
    {
        case Ogre::VET_FLOAT1:
        case Ogre::VET_FLOAT2:
        case Ogre::VET_FLOAT3:
        case Ogre::VET_FLOAT4:
        {
            memcpy( values, source, count * sizeof( Float32 ) );
            return true;
        }
        case Ogre::VET_HALF2:
        case Ogre::VET_HALF4:
        {
            Ogre::uint16 halves[ 4 ];
            memcpy( halves, source, count * sizeof( Ogre::uint16 ) );
            for ( UInt32 i=0; i<count; ++i )
                values[ i ] = Ogre::Bitwise::halfToFloat( halves[ i ] );
            return true;
        }
        case Ogre::VET_SHORT2_SNORM:
        case Ogre::VET_SHORT4_SNORM:
        {
            Ogre::int16 shorts[ 4 ];
            memcpy( shorts, source, count * sizeof( Ogre::int16 ) );
            for ( UInt32 i=0; i<count; ++i )
                values[ i ] = Ogre::Bitwise::snorm16ToFloat( shorts[ i ] );
            return true;
        }
        case Ogre::VET_USHORT2:
        case Ogre::VET_USHORT4:
        case Ogre::VET_USHORT2_NORM:
        case Ogre::VET_USHORT4_NORM:
        {
            Ogre::uint16 shorts[ 4 ];
            memcpy( shorts, source, count * sizeof( Ogre::uint16 ) );
            const Float32 scale = Ogre::VET_USHORT2_NORM == type || Ogre::VET_USHORT4_NORM == type ? 1.0f / 65535.0f : 1.0f;
            for ( UInt32 i=0; i<count; ++i )
                values[ i ] = (Float32) shorts[ i ] * scale;
            return true;
        }
        case Ogre::VET_UBYTE4:
        case Ogre::VET_UBYTE4_NORM:
        {
            const Float32 scale = Ogre::VET_UBYTE4_NORM == type ? 1.0f / 255.0f : 1.0f;
            for ( UInt32 i=0; i<4; ++i )
                values[ i ] = (Float32) source[ i ] * scale;
            return true;
        }
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

/** The rotation from the axes X, Y, Z to the normal, the tangent and their cross product, as 4 signed normalised shorts whose sign of w is that of the bitangent */
void
WriteQTangent( const Ogre::Vector3& normal, const Ogre::Vector3& tangent, Float32 reflection, Ogre::int16* target )
{GUCEF_TRACE;

    const Ogre::Vector3 n = normal.normalisedCopy();
    Ogre::Vector3 t = tangent - n * n.dotProduct( tangent );
    if ( t.squaredLength() < 1.0e-10f )
        t = n.perpendicular();
    t.normalise();
    Ogre::Matrix3 axes;
    axes.SetColumn( 0, n );
    axes.SetColumn( 1, t );
    axes.SetColumn( 2, n.crossProduct( t ) );
    Ogre::Quaternion rotation( axes );
    rotation.normalise();
    if ( rotation.w < 0.0f )
        rotation = -rotation;
    // the shaders take the sign from w, so it is never 0
    const Float32 least = 1.0f / 32767.0f;
    if ( rotation.w < least )
    {
        const Float32 rest = sqrtf( 1.0f - least * least );
        rotation = Ogre::Quaternion( least, rotation.x * rest, rotation.y * rest, rotation.z * rest );
    }
    if ( reflection < 0.0f )
        rotation = -rotation;
    target[ 0 ] = Ogre::Bitwise::floatToSnorm16( rotation.x );
    target[ 1 ] = Ogre::Bitwise::floatToSnorm16( rotation.y );
    target[ 2 ] = Ogre::Bitwise::floatToSnorm16( rotation.z );
    target[ 3 ] = Ogre::Bitwise::floatToSnorm16( rotation.w );
}

/*-------------------------------------------------------------------------*/

/** The elements of the vertices of a vertex array, copied from the render system */
class CVertexReader
{
    public:

    explicit CVertexReader( const Ogre::VertexArrayObject& vao )
        : m_buffers( vao.getVertexBuffers() )
        , m_data( vao.getVertexBuffers().size() )
    {GUCEF_TRACE;

        for ( size_t b=0; b<m_buffers.size(); ++b )
        {
            const size_t size = m_buffers[ b ]->getNumElements() * m_buffers[ b ]->getBytesPerElement();
            m_data[ b ].resize( size );
            Ogre::AsyncTicketPtr ticket = m_buffers[ b ]->readRequest( 0, m_buffers[ b ]->getNumElements() );
            memcpy( &m_data[ b ][ 0 ], ticket->map(), size );
            ticket->unmap();
        }
    }

    size_t GetVertexCount( void ) const
    {GUCEF_TRACE;

        return m_buffers.empty() ? 0 : m_buffers[ 0 ]->getNumElements();
    }

    /** The number of elements of a semantic */
    UInt32 GetCount( Ogre::VertexElementSemantic semantic ) const
    {GUCEF_TRACE;

        UInt32 count = 0;
        for ( size_t b=0; b<m_buffers.size(); ++b )
            for ( size_t e=0; e<m_buffers[ b ]->getVertexElements().size(); ++e )
                count += semantic == m_buffers[ b ]->getVertexElements()[ e ].mSemantic ? 1 : 0;
        return count;
    }

    /** The place of the first vertex of the element 'index' of a semantic, NULL without it */
    const UInt8* Find( Ogre::VertexElementSemantic semantic, UInt32 index, Ogre::VertexElementType& type, size_t& stride ) const
    {GUCEF_TRACE;

        for ( size_t b=0; b<m_buffers.size(); ++b )
        {
            const Ogre::VertexElement2Vec& elements = m_buffers[ b ]->getVertexElements();
            size_t offset = 0;
            for ( size_t e=0; e<elements.size(); ++e )
            {
                if ( semantic == elements[ e ].mSemantic && 0 == index-- )
                {
                    type = elements[ e ].mType;
                    stride = m_buffers[ b ]->getBytesPerElement();
                    return &m_data[ b ][ offset ];
                }
                offset += Ogre::v1::VertexElement::getTypeSize( elements[ e ].mType );
            }
        }
        return GUCEF_NULL;
    }

    private:

    Ogre::VertexBufferPackedVec m_buffers;
    GUCEF::vector< TByteVector > m_data;
};

/*-------------------------------------------------------------------------*/

/** An element of all vertices of a reader */
class CElement
{
    public:

    CElement( const CVertexReader& reader, Ogre::VertexElementSemantic semantic, UInt32 index = 0 )
        : m_first( GUCEF_NULL )
        , m_type( Ogre::VET_FLOAT1 )
        , m_stride( 0 )
    {GUCEF_TRACE;

        m_first = reader.Find( semantic, index, m_type, m_stride );
    }

    bool IsThere( void ) const {GUCEF_TRACE; return GUCEF_NULL != m_first;}

    Ogre::VertexElementType GetType( void ) const {GUCEF_TRACE; return m_type;}

    bool Read( size_t vertex, Float32* values ) const {GUCEF_TRACE; return ReadElement( m_first + vertex * m_stride, m_type, values );}

    const UInt8* GetBytes( size_t vertex ) const {GUCEF_TRACE; return m_first + vertex * m_stride;}

    private:

    const UInt8* m_first;
    Ogre::VertexElementType m_type;
    size_t m_stride;
};

/*-------------------------------------------------------------------------*/

/** Converts the vertex and index buffers of the sub meshes */
class CConverter
{
    public:

    typedef COgreNextCrowdMesh::TBoxVector  TBoxVector;

    CConverter( Ogre::VaoManager& vaoManager, UInt32 boneCount )
        : m_vaoManager( vaoManager )
        , m_buffers()
        , m_boxes( boneCount )
        , m_mainBoxes( boneCount )
    {GUCEF_TRACE;

        for ( UInt32 b=0; b<boneCount; ++b )
            m_boxes[ b ] = m_mainBoxes[ b ] = Ogre::Aabb::newFromExtents( Ogre::Vector3( 1.0f, 1.0f, 1.0f ), Ogre::Vector3( -1.0f, -1.0f, -1.0f ) );
    }

    /** The boxes of all vertices that a bone moves at all */
    const TBoxVector& GetBoxes( void ) const {GUCEF_TRACE; return m_boxes;}

    /** The boxes of the vertices that follow a bone most */
    const TBoxVector& GetMainBoxes( void ) const {GUCEF_TRACE; return m_mainBoxes;}

    /** The next sub mesh has buffers of its own */
    void StartSubMesh( void ) {GUCEF_TRACE; m_buffers.clear();}

    /** The vertex array of a crowd mesh for one of a character. 'bones' has the bone of the skeleton definition for each blend index. NULL with the reason */
    Ogre::VertexArrayObject* Convert( const Ogre::VertexArrayObject& source, const TIndexVector& bones, CORE::CString& problem )
    {GUCEF_TRACE;

        if ( GUCEF_NULL == source.getIndexBuffer() || Ogre::OT_TRIANGLE_LIST != source.getOperationType() || source.getVertexBuffers().empty() )
        {
            problem = "a sub mesh is no list of triangles with indices";
            return GUCEF_NULL;
        }
        // levels that share their vertices do so here too
        Ogre::VertexBufferPacked*& vertices = m_buffers[ source.getVertexBuffers()[ 0 ] ];
        if ( GUCEF_NULL == vertices )
            vertices = MakeVertices( CVertexReader( source ), bones, problem );
        if ( GUCEF_NULL == vertices )
            return GUCEF_NULL;

        Ogre::IndexBufferPacked* sourceIndices = source.getIndexBuffer();
        const size_t size = (size_t) source.getPrimitiveCount() * sourceIndices->getBytesPerElement();
        Ogre::AsyncTicketPtr ticket = sourceIndices->readRequest( source.getPrimitiveStart(), source.getPrimitiveCount() );
        TByteVector indices( size );
        memcpy( &indices[ 0 ], ticket->map(), size );
        ticket->unmap();
        Ogre::IndexBufferPacked* indexBuffer = m_vaoManager.createIndexBuffer( sourceIndices->getIndexType(), source.getPrimitiveCount(), Ogre::BT_IMMUTABLE, &indices[ 0 ], false );
        return m_vaoManager.createVertexArrayObject( Ogre::VertexBufferPackedVec( 1, vertices ), indexBuffer, Ogre::OT_TRIANGLE_LIST );
    }

    private:

    typedef GUCEF::map< const Ogre::VertexBufferPacked*, Ogre::VertexBufferPacked* > TBufferMap;

    static void Extend( Ogre::Aabb& box, const Ogre::Vector3& point )
    {GUCEF_TRACE;

        if ( box.mHalfSize.x < 0.0f )
            box = Ogre::Aabb( point, Ogre::Vector3::ZERO );
        else
            box.merge( point );
    }

    Ogre::VertexBufferPacked* MakeVertices( const CVertexReader& reader, const TIndexVector& bones, CORE::CString& problem )
    {GUCEF_TRACE;

        const CElement position( reader, Ogre::VES_POSITION );
        const CElement normal( reader, Ogre::VES_NORMAL );
        const CElement tangent( reader, Ogre::VES_TANGENT );
        const CElement binormal( reader, Ogre::VES_BINORMAL );
        const CElement indices( reader, Ogre::VES_BLEND_INDICES );
        const CElement weights( reader, Ogre::VES_BLEND_WEIGHTS );
        if ( !position.IsThere() || !normal.IsThere() || !indices.IsThere() || !weights.IsThere() )
        {
            problem = "its vertices need a position, a normal, bones and weights";
            return GUCEF_NULL;
        }

        Ogre::VertexElement2Vec elements;
        elements.push_back( Ogre::VertexElement2( Ogre::VET_FLOAT3, Ogre::VES_POSITION ) );
        elements.push_back( Ogre::VertexElement2( Ogre::VET_SHORT4_SNORM, Ogre::VES_NORMAL ) );
        elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4, Ogre::VES_BLEND_INDICES ) );
        elements.push_back( Ogre::VertexElement2( Ogre::VET_UBYTE4_NORM, Ogre::VES_BLEND_WEIGHTS ) );
        const UInt32 coordinateCount = reader.GetCount( Ogre::VES_TEXTURE_COORDINATES );
        for ( UInt32 c=0; c<coordinateCount; ++c )
            elements.push_back( Ogre::VertexElement2( CElement( reader, Ogre::VES_TEXTURE_COORDINATES, c ).GetType(), Ogre::VES_TEXTURE_COORDINATES ) );
        const size_t stride = Ogre::VaoManager::calculateVertexSize( elements );

        const size_t count = reader.GetVertexCount();
        TByteVector data( count * stride );
        const UInt32 weightCount = Ogre::v1::VertexElement::getTypeCount( weights.GetType() );
        const UInt32 influences = weightCount < InfluenceCount ? weightCount : InfluenceCount;
        for ( size_t v=0; v<count; ++v )
        {
            UInt8* target = &data[ v * stride ];
            Float32 p[ 4 ], n[ 4 ], t[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f }, b[ 4 ], i[ 4 ], w[ 4 ];
            if ( !position.Read( v, p ) || !normal.Read( v, n ) || !indices.Read( v, i ) || !weights.Read( v, w ) || ( tangent.IsThere() && !tangent.Read( v, t ) ) )
            {
                problem = "its vertices have an element of a type that is not known";
                return GUCEF_NULL;
            }
            memcpy( target, p, 3 * sizeof( Float32 ) );
            target += 3 * sizeof( Float32 );

            if ( Ogre::VET_SHORT4_SNORM == normal.GetType() )
                memcpy( target, normal.GetBytes( v ), 4 * sizeof( Ogre::int16 ) );
            else
            {
                const Ogre::Vector3 vertexNormal( n[ 0 ], n[ 1 ], n[ 2 ] );
                const Ogre::Vector3 vertexTangent( t[ 0 ], t[ 1 ], t[ 2 ] );
                Float32 reflection = Ogre::VET_FLOAT4 == tangent.GetType() ? t[ 3 ] : 1.0f;
                if ( binormal.IsThere() && binormal.Read( v, b ) )
                    reflection = vertexTangent.crossProduct( vertexNormal ).dotProduct( Ogre::Vector3( b[ 0 ], b[ 1 ], b[ 2 ] ) ) <= 0.0f ? -1.0f : 1.0f;
                Ogre::int16 packed[ 4 ];
                WriteQTangent( vertexNormal, vertexTangent, reflection, packed );
                memcpy( target, packed, sizeof( packed ) );
            }
            target += 4 * sizeof( Ogre::int16 );

            if ( !WriteInfluences( Ogre::Vector3( p[ 0 ], p[ 1 ], p[ 2 ] ), i, w, influences, bones, target ) )
            {
                problem = "a vertex has no weight or a bone that the skeleton definition does not have";
                return GUCEF_NULL;
            }
            target += 2 * InfluenceCount;

            for ( UInt32 c=0; c<coordinateCount; ++c )
            {
                const CElement coordinates( reader, Ogre::VES_TEXTURE_COORDINATES, c );
                const size_t size = Ogre::v1::VertexElement::getTypeSize( coordinates.GetType() );
                memcpy( target, coordinates.GetBytes( v ), size );
                target += size;
            }
        }
        return m_vaoManager.createVertexBuffer( elements, count, Ogre::BT_IMMUTABLE, &data[ 0 ], false );
    }

    /** Writes the bones and the weights as bytes whose sum is that of a full weight, and adds the vertex to the boxes of its bones */
    bool WriteInfluences( const Ogre::Vector3& position, const Float32* indices, Float32* weights, UInt32 count, const TIndexVector& bones, UInt8* target )
    {GUCEF_TRACE;

        Float32 sum = 0.0f;
        UInt32 heaviest = 0;
        for ( UInt32 j=0; j<count; ++j )
        {
            sum += weights[ j ];
            heaviest = weights[ j ] > weights[ heaviest ] ? j : heaviest;
        }
        if ( sum <= 0.0f )
            return false;
        Int32 rest = 255;
        for ( UInt32 j=0; j<InfluenceCount; ++j )
        {
            const UInt32 weight = j < count ? (UInt32) ( weights[ j ] * 255.0f / sum + 0.5f ) : 0;
            const UInt32 blendIndex = 0 != weight ? (UInt32) indices[ j ] : 0;
            if ( 0 != weight && ( blendIndex >= bones.size() || bones[ blendIndex ] >= m_boxes.size() ) )
                return false;
            const UInt32 bone = 0 != weight ? bones[ blendIndex ] : 0;
            target[ j ] = (UInt8) bone;
            target[ InfluenceCount + j ] = (UInt8) weight;
            rest -= (Int32) weight;
            if ( 0 == weight )
                continue;
            Extend( m_boxes[ bone ], position );
            if ( j == heaviest )
                Extend( m_mainBoxes[ bone ], position );
        }
        target[ InfluenceCount + heaviest ] = (UInt8) ( (Int32) target[ InfluenceCount + heaviest ] + rest );
        return true;
    }

    private:

    Ogre::VaoManager& m_vaoManager;
    TBufferMap m_buffers;       /**< the made vertex buffer for each of the character */
    TBoxVector m_boxes;
    TBoxVector m_mainBoxes;
};

/*-------------------------------------------------------------------------*/

/** The bone of the skeleton definition for each blend index of a sub mesh. False with the reason when a bone is missing or has another bind pose */
bool
GetBones( const Ogre::SubMesh& subMesh, const Ogre::SkeletonDef& skeleton, const ANIMATION::CSkeletonDefinition& definition, TIndexVector& bones, CORE::CString& problem )
{GUCEF_TRACE;

    bones.clear();
    const Ogre::SkeletonDef::BoneDataVec& skeletonBones = skeleton.getBones();
    for ( size_t i=0; i<subMesh.mBlendIndexToBoneIndexMap.size(); ++i )
    {
        const Ogre::SkeletonDef::BoneData& bone = skeletonBones[ subMesh.mBlendIndexToBoneIndexMap[ i ] ];
        const Int32 index = definition.FindBone( bone.name.c_str() );
        if ( index < 0 )
        {
            problem = "the skeleton definition has no bone " + CORE::CString( bone.name );
            return false;
        }
        const MATH::TFloat32Transform3D& bind = definition.GetBone( (UInt32) index ).bindLocal;
        const Ogre::Vector3 position( (Ogre::Real) bind.position.x, (Ogre::Real) bind.position.y, (Ogre::Real) bind.position.z );
        const Ogre::Quaternion rotation( bind.rotation.w, bind.rotation.x, bind.rotation.y, bind.rotation.z );
        const Float32 tolerance = 0.001f * ( 1.0f + position.length() );
        if ( position.distance( bone.vPos ) > tolerance || fabsf( rotation.Dot( bone.qRot ) ) < 0.9999f )
        {
            problem = "the bone " + CORE::CString( bone.name ) + " has another bind pose than in the skeleton definition";
            return false;
        }
        bones.push_back( (UInt32) index );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** The bounds of the vertices in all frames: a vertex is within the hull of the boxes of its bones */
Ogre::Aabb
GetPosedBounds( const COgreNextCrowdMesh::TBoxVector& boxes, const CCrowdClipBaker& clips )
{GUCEF_TRACE;

    Ogre::Vector3 low( 1.0e30f, 1.0e30f, 1.0e30f ), high = -low;
    const UInt32 boneCount = clips.GetBoneCount();
    const Float32* rows = clips.GetFrames();
    for ( UInt32 f=0; f<clips.GetFrameCount(); ++f )
        for ( UInt32 b=0; b<boneCount; ++b, rows+=CCrowdClipBaker::ValuesPerBone )
        {
            const Ogre::Aabb& box = boxes[ b ];
            if ( box.mHalfSize.x < 0.0f )
                continue;
            for ( UInt32 axis=0; axis<3; ++axis )
            {
                const Float32* row = rows + 4 * axis;
                const Float32 centre = row[ 0 ] * box.mCenter.x + row[ 1 ] * box.mCenter.y + row[ 2 ] * box.mCenter.z + row[ 3 ];
                const Float32 half = fabsf( row[ 0 ] ) * box.mHalfSize.x + fabsf( row[ 1 ] ) * box.mHalfSize.y + fabsf( row[ 2 ] ) * box.mHalfSize.z;
                low[ axis ] = low[ axis ] < centre - half ? low[ axis ] : centre - half;
                high[ axis ] = high[ axis ] > centre + half ? high[ axis ] : centre + half;
            }
        }
    return Ogre::Aabb::newFromExtents( low, high );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

COgreNextCrowdMesh::CLevel::CLevel( void )
    : m_mesh()
    , m_screenShare( 0.0f )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

COgreNextCrowdMesh::CLevel::CLevel( const Ogre::MeshPtr& mesh, Float32 screenShare )
    : m_mesh( mesh )
    , m_screenShare( screenShare )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const Ogre::MeshPtr&
COgreNextCrowdMesh::CLevel::GetMesh( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

Float32
COgreNextCrowdMesh::CLevel::GetScreenShare( void ) const
{GUCEF_TRACE;

    return m_screenShare;
}

/*-------------------------------------------------------------------------*/

Ogre::MeshPtr
COgreNextCrowdMesh::Create( const CORE::CString& name, const CORE::CString& resourceGroup, const TLevelVector& levels, const CCrowdClipBaker& clips, TBoxVector& boneBoxes, CORE::CString& problem )
{GUCEF_TRACE;

    if ( levels.empty() || !levels[ 0 ].GetMesh() || 0 == clips.GetFrameCount() )
    {
        problem = "there is no mesh or no clip";
        return Ogre::MeshPtr();
    }
    if ( clips.GetBoneCount() > 256 )
    {
        problem = "the skeleton has more than 256 bones";
        return Ogre::MeshPtr();
    }
    const Ogre::LodStrategy* strategy = Ogre::LodStrategyManager::getSingleton().getDefaultStrategy();
    if ( levels.size() > 1 && strategy->getBaseValue() >= 0.0f )
    {
        problem = "levels of detail need the strategy screen_ratio_pixel_count as the default one";
        return Ogre::MeshPtr();
    }
    const unsigned partCount = levels[ 0 ].GetMesh()->getNumSubMeshes();
    for ( size_t l=0; l<levels.size(); ++l )
    {
        const Ogre::MeshPtr& mesh = levels[ l ].GetMesh();
        if ( mesh )
            mesh->load();
        if ( !mesh || mesh->getNumSubMeshes() != partCount || !mesh->hasSkeleton() || !mesh->getSkeleton() )
        {
            problem = "the level " + CORE::ToString( (UInt32) l ) + " has no skeleton or another number of sub meshes than the first";
            return Ogre::MeshPtr();
        }
        if ( l > 1 && levels[ l ].GetScreenShare() >= levels[ l - 1 ].GetScreenShare() )
        {
            problem = "the levels are not in the order of their sizes on the screen";
            return Ogre::MeshPtr();
        }
    }

    Ogre::MeshPtr made = Ogre::MeshManager::getSingleton().createManual( name.STL_String(), resourceGroup.STL_String() );
    // the array that the mesh hands out for reading is the only way to the values of the levels
    Ogre::Mesh::LodValueArray& values = const_cast< Ogre::Mesh::LodValueArray& >( *made->_getLodValueArray() );
    if ( 1 == levels.size() )
        values = *levels[ 0 ].GetMesh()->_getLodValueArray();
    else
    {
        values.clear();
        values.push_back( strategy->getBaseValue() );
        for ( size_t l=1; l<levels.size(); ++l )
            values.push_back( -levels[ l ].GetScreenShare() );
    }

    CConverter converter( *Ogre::Root::getSingleton().getRenderSystem()->getVaoManager(), clips.GetBoneCount() );
    TIndexVector bones;
    bool isMade = true;
    for ( unsigned s=0; s<partCount && isMade; ++s )
    {
        Ogre::SubMesh* part = made->createSubMesh();
        part->setMaterialName( levels[ 0 ].GetMesh()->getSubMesh( s )->getMaterialName() );
        converter.StartSubMesh();
        for ( size_t l=0; l<levels.size() && isMade; ++l )
        {
            const Ogre::MeshPtr& mesh = levels[ l ].GetMesh();
            const Ogre::SubMesh& source = *mesh->getSubMesh( s );
            isMade = GetBones( source, *mesh->getSkeleton(), *clips.GetSkeleton(), bones, problem );
            const size_t count = 1 == levels.size() ? source.mVao[ Ogre::VpNormal ].size() : 1;
            for ( size_t v=0; v<count && isMade; ++v )
            {
                Ogre::VertexArrayObject* vao = converter.Convert( *source.mVao[ Ogre::VpNormal ][ v ], bones, problem );
                isMade = GUCEF_NULL != vao;
                if ( isMade )
                    part->mVao[ Ogre::VpNormal ].push_back( vao );
            }
        }
        // what is there of the levels is destroyed with the mesh
        if ( isMade )
            part->_prepareForShadowMapping( false );
        else
            part->mVao[ Ogre::VpShadow ] = part->mVao[ Ogre::VpNormal ];
    }
    if ( !isMade )
    {
        Ogre::MeshManager::getSingleton().remove( made );
        return Ogre::MeshPtr();
    }

    const Ogre::Aabb bounds = GetPosedBounds( converter.GetBoxes(), clips );
    made->_setBounds( bounds, false );
    made->_setBoundingSphereRadius( bounds.getRadius() );
    made->setToLoaded();
    boneBoxes = converter.GetMainBoxes();
    return made;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

/*
 *  assetcookerOGRENEXT: Asset converter plugin: the cooker for OgreNext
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

#include <algorithm>
#include <math.h>
#include <string.h>

#include <OgreBitwise.h>
#include <OgreMatrix3.h>
#include <OgreQuaternion.h>
#include <OgreSubMesh2.h>
#include <Vao/OgreAsyncTicket.h>
#include <Vao/OgreVaoManager.h>
#include <Vao/OgreVertexArrayObject.h>
#include <Vao/OgreVertexBufferPacked.h>

#include "assetcookerOGRENEXT_CVertexPacker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Texture coordinates this far beyond the range of a type are rounded to its end: the step of the type itself */
const Float32 RangeTolerance = 1.0f / 65535.0f;

/** An element of the vertices: where it is before and after, and as what */
class CElement
{
    public:

    CElement( Ogre::VertexElementType type, Ogre::VertexElementSemantic semantic, size_t offset )
        : source( type )
        , packed( type )
        , semantic( semantic )
        , offset( offset )
        , dropped( false )
    {GUCEF_TRACE;

    }

    Ogre::VertexElementType source;
    Ogre::VertexElementType packed;
    Ogre::VertexElementSemantic semantic;
    size_t offset;
    bool dropped;           /**< its values are in another element */
};

typedef GUCEF::vector< CElement > TElementVector;

/*-------------------------------------------------------------------------*/

const CElement*
Find( const TElementVector& elements, Ogre::VertexElementSemantic semantic )
{GUCEF_TRACE;

    for ( size_t e=0; e<elements.size(); ++e )
        if ( elements[ e ].semantic == semantic )
            return &elements[ e ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The type that holds the texture coordinates of every vertex */
Ogre::VertexElementType
SelectUvType( const UInt8* vertices, size_t vertexCount, size_t stride, const CElement& element )
{GUCEF_TRACE;

    Float32 least = 0.0f, most = 0.0f;
    for ( size_t v=0; v<vertexCount; ++v )
    {
        Float32 uv[ 2 ];
        memcpy( uv, vertices + v * stride + element.offset, sizeof( uv ) );
        for ( UInt32 c=0; c<2; ++c )
        {
            if ( !( uv[ c ] >= -2.0f && uv[ c ] <= 2.0f ) )
                return element.source;
            least = std::min( least, uv[ c ] );
            most = std::max( most, uv[ c ] );
        }
    }
    if ( most > 1.0f + RangeTolerance || least < -1.0f - RangeTolerance )
        return element.source;
    return least < -RangeTolerance ? Ogre::VET_SHORT2_SNORM : Ogre::VET_USHORT2_NORM;
}

/*-------------------------------------------------------------------------*/

void
WriteUv( const UInt8* source, UInt8* destination, bool isSigned )
{GUCEF_TRACE;

    Float32 uv[ 2 ];
    memcpy( uv, source, sizeof( uv ) );
    for ( UInt32 c=0; c<2; ++c )
    {
        if ( isSigned )
        {
            const Int16 value = (Int16) floor( std::min( std::max( uv[ c ], -1.0f ), 1.0f ) * 32767.0 + 0.5 );
            memcpy( destination + c * 2, &value, 2 );
        }
        else
        {
            const UInt16 value = (UInt16) ( std::min( std::max( uv[ c ], 0.0f ), 1.0f ) * 65535.0 + 0.5 );
            memcpy( destination + c * 2, &value, 2 );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The weights in 16 bits with a sum of 65535: the rounding goes to the biggest. Bones without a weight become those of the first */
void
WriteWeights( const UInt8* source, UInt32 count, UInt8* destination, UInt32 packedCount, UInt8* bones )
{GUCEF_TRACE;

    Float32 weights[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
    memcpy( weights, source, count * sizeof( Float32 ) );
    UInt16 packed[ 4 ] = { 0, 0, 0, 0 };
    Int32 sum = 0;
    UInt32 biggest = 0;
    for ( UInt32 i=0; i<count; ++i )
    {
        packed[ i ] = (UInt16) ( std::min( std::max( weights[ i ], 0.0f ), 1.0f ) * 65535.0 + 0.5 );
        sum += packed[ i ];
        if ( packed[ i ] > packed[ biggest ] )
            biggest = i;
    }
    if ( sum > 0 )
        packed[ biggest ] = (UInt16) std::max( (Int32) packed[ biggest ] + 65535 - sum, 0 );
    memcpy( destination, packed, packedCount * sizeof( UInt16 ) );
    for ( UInt32 i=1; i<4 && GUCEF_NULL != bones; ++i )
        if ( 0 == packed[ i ] )
            bones[ i ] = bones[ 0 ];
}

/*-------------------------------------------------------------------------*/

/** The frame of the normal and the tangent as the quaternion that the HLMS decode: its sign is that of the bitangent */
void
WriteQTangent( const UInt8* normalSource, const UInt8* tangentSource, UInt8* destination )
{GUCEF_TRACE;

    Float32 n[ 3 ], t[ 4 ];
    memcpy( n, normalSource, sizeof( n ) );
    memcpy( t, tangentSource, sizeof( t ) );
    Ogre::Vector3 normal( n[ 0 ], n[ 1 ], n[ 2 ] );
    if ( !( normal.squaredLength() > 1e-12f ) )
        normal = Ogre::Vector3::UNIT_Y;
    normal.normalise();
    Ogre::Vector3 tangent( t[ 0 ], t[ 1 ], t[ 2 ] );
    tangent = tangent - normal * normal.dotProduct( tangent );
    if ( !( tangent.squaredLength() > 1e-12f ) )
        tangent = normal.perpendicular();
    tangent.normalise();

    Ogre::Matrix3 frame;
    frame.SetColumn( 0, normal );
    frame.SetColumn( 1, tangent );
    frame.SetColumn( 2, normal.crossProduct( tangent ) );
    Ogre::Quaternion q( frame );
    q.normalise();
    if ( q.w < 0.0f )
        q = -q;
    // the shader reads the sign of w: it is never 0
    const Ogre::Real least = 1.0f / 32767.0f;
    if ( q.w < least )
    {
        const Ogre::Real scale = Ogre::Math::Sqrt( 1.0f - least * least );
        q = Ogre::Quaternion( least, q.x * scale, q.y * scale, q.z * scale );
    }
    if ( t[ 3 ] < 0.0f )
        q = -q;
    const Int16 packed[ 4 ] = { Ogre::Bitwise::floatToSnorm16( q.x ), Ogre::Bitwise::floatToSnorm16( q.y ), Ogre::Bitwise::floatToSnorm16( q.z ), Ogre::Bitwise::floatToSnorm16( q.w ) };
    memcpy( destination, packed, sizeof( packed ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CVertexPacker::Pack( Ogre::Mesh& mesh, size_t& bytesBefore, size_t& bytesAfter )
{GUCEF_TRACE;

    bytesBefore = 0;
    bytesAfter = 0;
    if ( mesh.hasIndependentShadowMappingVaos() )
        return;
    for ( unsigned s=0; s<mesh.getNumSubMeshes(); ++s )
        PackSubMesh( *mesh.getSubMesh( s ), *mesh._getVaoManager(), bytesBefore, bytesAfter );
}

/*-------------------------------------------------------------------------*/

void
CVertexPacker::PackSubMesh( Ogre::SubMesh& subMesh, Ogre::VaoManager& vaoManager, size_t& bytesBefore, size_t& bytesAfter )
{GUCEF_TRACE;

    Ogre::VertexArrayObjectArray& vaos = subMesh.mVao[ Ogre::VpNormal ];
    if ( vaos.empty() || 1 != vaos[ 0 ]->getVertexBuffers().size() )
        return;
    Ogre::VertexBufferPacked* const source = vaos[ 0 ]->getVertexBuffers()[ 0 ];
    for ( size_t l=1; l<vaos.size(); ++l )
        if ( 1 != vaos[ l ]->getVertexBuffers().size() || source != vaos[ l ]->getVertexBuffers()[ 0 ] )
            return;
    const size_t vertexCount = source->getNumElements();
    const size_t stride = source->getBytesPerElement();
    bytesBefore += vertexCount * stride;
    bytesAfter += vertexCount * stride;
    if ( 0 == vertexCount )
        return;

    GUCEF::vector< UInt8 > vertices( vertexCount * stride );
    if ( GUCEF_NULL != source->getShadowCopy() )
    {
        memcpy( &vertices[ 0 ], source->getShadowCopy(), vertices.size() );
    }
    else
    {
        Ogre::AsyncTicketPtr ticket = source->readRequest( 0, vertexCount );
        memcpy( &vertices[ 0 ], ticket->map(), vertices.size() );
        ticket->unmap();
    }

    TElementVector elements;
    const Ogre::VertexElement2Vec& declared = source->getVertexElements();
    size_t offset = 0;
    for ( size_t e=0; e<declared.size(); ++e )
    {
        elements.push_back( CElement( declared[ e ].mType, declared[ e ].mSemantic, offset ) );
        offset += Ogre::v1::VertexElement::getTypeSize( declared[ e ].mType );
    }

    const CElement* const normal = Find( elements, Ogre::VES_NORMAL );
    const CElement* const tangent = Find( elements, Ogre::VES_TANGENT );
    const bool packsFrame = GUCEF_NULL != normal && GUCEF_NULL != tangent && Ogre::VET_FLOAT3 == normal->source && Ogre::VET_FLOAT4 == tangent->source &&
                            GUCEF_NULL == Find( elements, Ogre::VES_BINORMAL ) && !( subMesh.getNumPoses() > 0 && subMesh.getPoseNormals() );
    bool changed = false;
    for ( size_t e=0; e<elements.size(); ++e )
    {
        CElement& element = elements[ e ];
        if ( packsFrame && Ogre::VES_NORMAL == element.semantic )
            element.packed = Ogre::VET_SHORT4_SNORM;
        else
        if ( packsFrame && Ogre::VES_TANGENT == element.semantic )
            element.dropped = true;
        else
        if ( Ogre::VES_TEXTURE_COORDINATES == element.semantic && Ogre::VET_FLOAT2 == element.source )
            element.packed = SelectUvType( &vertices[ 0 ], vertexCount, stride, element );
        else
        if ( Ogre::VES_BLEND_WEIGHTS == element.semantic && Ogre::VET_FLOAT2 == element.source )
            element.packed = Ogre::VET_USHORT2_NORM;
        else
        if ( Ogre::VES_BLEND_WEIGHTS == element.semantic && ( Ogre::VET_FLOAT3 == element.source || Ogre::VET_FLOAT4 == element.source ) )
            element.packed = Ogre::VET_USHORT4_NORM;
        changed = changed || element.dropped || element.packed != element.source;
    }
    if ( !changed )
        return;

    Ogre::VertexElement2Vec packedElements;
    GUCEF::vector< size_t > packedOffsets( elements.size(), 0 );
    size_t packedStride = 0;
    size_t bonesOffset = 0;
    bool hasBones = false;
    for ( size_t e=0; e<elements.size(); ++e )
    {
        if ( elements[ e ].dropped )
            continue;
        packedOffsets[ e ] = packedStride;
        if ( Ogre::VES_BLEND_INDICES == elements[ e ].semantic && Ogre::VET_UBYTE4 == elements[ e ].source )
        {
            hasBones = true;
            bonesOffset = packedStride;
        }
        packedElements.push_back( Ogre::VertexElement2( elements[ e ].packed, elements[ e ].semantic ) );
        packedStride += Ogre::v1::VertexElement::getTypeSize( elements[ e ].packed );
    }

    UInt8* const packed = static_cast< UInt8* >( OGRE_MALLOC_SIMD( vertexCount * packedStride, Ogre::MEMCATEGORY_GEOMETRY ) );
    Ogre::FreeOnDestructor packedOwner( packed );
    for ( size_t v=0; v<vertexCount; ++v )
    {
        const UInt8* const from = &vertices[ v * stride ];
        UInt8* const to = packed + v * packedStride;
        // the values that stay as they are first: the weights change the bones
        for ( size_t e=0; e<elements.size(); ++e )
            if ( !elements[ e ].dropped && elements[ e ].packed == elements[ e ].source )
                memcpy( to + packedOffsets[ e ], from + elements[ e ].offset, Ogre::v1::VertexElement::getTypeSize( elements[ e ].source ) );
        for ( size_t e=0; e<elements.size(); ++e )
        {
            const CElement& element = elements[ e ];
            if ( element.dropped || element.packed == element.source )
                continue;
            if ( Ogre::VES_NORMAL == element.semantic )
                WriteQTangent( from + element.offset, from + tangent->offset, to + packedOffsets[ e ] );
            else
            if ( Ogre::VES_TEXTURE_COORDINATES == element.semantic )
                WriteUv( from + element.offset, to + packedOffsets[ e ], Ogre::VET_SHORT2_SNORM == element.packed );
            else
                WriteWeights( from + element.offset, Ogre::v1::VertexElement::getTypeCount( element.source ), to + packedOffsets[ e ],
                              Ogre::v1::VertexElement::getTypeCount( element.packed ), hasBones ? to + bonesOffset : GUCEF_NULL );
        }
    }

    const bool keepAsShadow = GUCEF_NULL != source->getShadowCopy();
    Ogre::VertexBufferPacked* const target = vaoManager.createVertexBuffer( packedElements, vertexCount, source->getBufferType(), packed, keepAsShadow );
    if ( keepAsShadow )
        packedOwner.ptr = GUCEF_NULL;       // the buffer frees it
    const Ogre::VertexBufferPackedVec buffers( 1, target );
    for ( size_t l=0; l<vaos.size(); ++l )
    {
        Ogre::VertexArrayObject* const old = vaos[ l ];
        vaos[ l ] = vaoManager.createVertexArrayObject( buffers, old->getIndexBuffer(), old->getOperationType() );
        vaoManager.destroyVertexArrayObject( old );
    }
    vaoManager.destroyVertexBuffer( source );
    subMesh.mVao[ Ogre::VpShadow ] = vaos;
    bytesAfter -= vertexCount * ( stride - packedStride );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

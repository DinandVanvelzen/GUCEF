/*
 *  assetcookerOGRE: GUCEF asset converter plugin: the cooker of the intermediate into Ogre 1.x runtime files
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
#include <algorithm>

#include "OgreHardwareBufferManager.h"
#include "OgreSubMesh.h"
#include "OgreVertexIndexData.h"

#include "assetcookerOGRE_CVertexPacker.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** How far beyond its range a texture coordinate may be for the range to hold it: rounding of the source */
static const Float32 RangeTolerance = 1.0f / 65536.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The type that holds the texture coordinates of every vertex */
Ogre::VertexElementType
SelectUvType( const UInt8* vertices, size_t vertexCount, size_t stride, size_t offset )
{GUCEF_TRACE;

    Float32 least = 0.0f, most = 0.0f;
    for ( size_t v=0; v<vertexCount; ++v )
    {
        Float32 uv[ 2 ];
        memcpy( uv, vertices + v * stride + offset, sizeof( uv ) );
        for ( UInt32 c=0; c<2; ++c )
        {
            if ( !( uv[ c ] >= -2.0f && uv[ c ] <= 2.0f ) )
                return Ogre::VET_FLOAT2;
            least = std::min( least, uv[ c ] );
            most = std::max( most, uv[ c ] );
        }
    }
    if ( most > 1.0f + RangeTolerance || least < -1.0f - RangeTolerance )
        return Ogre::VET_FLOAT2;
    return least < -RangeTolerance ? Ogre::VET_SHORT2_NORM : Ogre::VET_USHORT2_NORM;
}

/*-------------------------------------------------------------------------*/

void
WriteElement( const UInt8* from, Ogre::VertexElementType type, UInt8* to, Ogre::VertexElementType packedType )
{GUCEF_TRACE;

    Float32 values[ 4 ] = { 0.0f, 0.0f, 0.0f, 1.0f };
    memcpy( values, from, Ogre::VertexElement::getTypeSize( type ) );
    if ( Ogre::VET_INT_10_10_10_2_NORM == packedType )
    {
        const UInt32 packed = CVertexPacker::PackUnitVector( values, values[ 3 ] );
        memcpy( to, &packed, sizeof( packed ) );
        return;
    }
    for ( UInt32 c=0; c<2; ++c )
    {
        if ( Ogre::VET_SHORT2_NORM == packedType )
        {
            const Int16 value = (Int16) floor( std::min( std::max( values[ c ], -1.0f ), 1.0f ) * 32767.0 + 0.5 );
            memcpy( to + c * 2, &value, 2 );
        }
        else
        {
            const UInt16 value = (UInt16) ( std::min( std::max( values[ c ], 0.0f ), 1.0f ) * 65535.0 + 0.5 );
            memcpy( to + c * 2, &value, 2 );
        }
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CVertexPacker::PackUnitVector( const Float32 vector[ 3 ], Float32 handedness )
{GUCEF_TRACE;

    UInt32 packed = 0;
    for ( UInt32 c=0; c<3; ++c )
    {
        const Int32 value = (Int32) floor( std::min( std::max( vector[ c ], -1.0f ), 1.0f ) * 511.0 + 0.5 );
        packed |= ( (UInt32) value & 0x3FFu ) << ( 10 * c );
    }
    return packed | ( handedness < 0.0f ? 3u : 1u ) << 30;
}

/*-------------------------------------------------------------------------*/

void
CVertexPacker::Pack( Ogre::Mesh& mesh, size_t& bytesBefore, size_t& bytesAfter )
{GUCEF_TRACE;

    bytesBefore = 0;
    bytesAfter = 0;
    const bool packsFrame = !mesh.hasSkeleton() && 0 == mesh.getPoseCount() && !mesh.hasVertexAnimation();
    for ( size_t s=0; s<mesh.getNumSubMeshes(); ++s )
    {
        Ogre::VertexData* data = mesh.getSubMesh( s )->vertexData;
        if ( GUCEF_NULL == data || 0 == data->vertexCount || 0 != data->vertexStart )
            continue;
        const Ogre::VertexBufferBinding::VertexBufferBindingMap bindings = data->vertexBufferBinding->getBindings();
        for ( Ogre::VertexBufferBinding::VertexBufferBindingMap::const_iterator b = bindings.begin(); b != bindings.end(); ++b )
        {
            bytesBefore += (*b).second->getVertexSize() * data->vertexCount;
            PackBuffer( *data, (*b).first, packsFrame, bytesAfter );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CVertexPacker::PackBuffer( Ogre::VertexData& data, unsigned short source, bool packsFrame, size_t& bytesAfter )
{GUCEF_TRACE;

    const Ogre::HardwareVertexBufferSharedPtr buffer = data.vertexBufferBinding->getBuffer( source );
    const size_t stride = buffer->getVertexSize();
    const size_t vertexCount = data.vertexCount;
    bytesAfter += stride * vertexCount;
    if ( buffer->getNumVertices() < vertexCount )
        return;
    GUCEF::vector< UInt8 > vertices( stride * vertexCount );
    buffer->readData( 0, vertices.size(), &vertices[ 0 ] );

    const Ogre::VertexDeclaration::VertexElementList elements = data.vertexDeclaration->findElementsBySource( source );
    GUCEF::vector< Ogre::VertexElement > sources( elements.begin(), elements.end() );
    GUCEF::vector< Ogre::VertexElementType > types;
    GUCEF::vector< size_t > offsets;
    size_t packedStride = 0;
    bool changed = false;
    for ( size_t e=0; e<sources.size(); ++e )
    {
        const Ogre::VertexElementSemantic semantic = sources[ e ].getSemantic();
        Ogre::VertexElementType type = sources[ e ].getType();
        if ( packsFrame && ( ( Ogre::VES_NORMAL == semantic && Ogre::VET_FLOAT3 == type ) || ( Ogre::VES_TANGENT == semantic && Ogre::VET_FLOAT4 == type ) ) )
            type = Ogre::VET_INT_10_10_10_2_NORM;
        else
        if ( Ogre::VES_TEXTURE_COORDINATES == semantic && Ogre::VET_FLOAT2 == type )
            type = SelectUvType( &vertices[ 0 ], vertexCount, stride, sources[ e ].getOffset() );
        changed = changed || type != sources[ e ].getType();
        types.push_back( type );
        offsets.push_back( packedStride );
        packedStride += Ogre::VertexElement::getTypeSize( type );
    }
    if ( !changed )
        return;

    GUCEF::vector< UInt8 > packed( packedStride * vertexCount );
    for ( size_t v=0; v<vertexCount; ++v )
    {
        for ( size_t e=0; e<sources.size(); ++e )
        {
            const UInt8* const from = &vertices[ v * stride + sources[ e ].getOffset() ];
            UInt8* const to = &packed[ v * packedStride + offsets[ e ] ];
            if ( types[ e ] == sources[ e ].getType() )
                memcpy( to, from, Ogre::VertexElement::getTypeSize( types[ e ] ) );
            else
                WriteElement( from, sources[ e ].getType(), to, types[ e ] );
        }
    }
    Ogre::HardwareVertexBufferSharedPtr target = buffer->getManager()->createVertexBuffer( packedStride, vertexCount, buffer->getUsage(), buffer->hasShadowBuffer() );
    target->writeData( 0, packed.size(), &packed[ 0 ], true );
    data.vertexBufferBinding->setBinding( source, target );
    for ( unsigned short e=0; e<(unsigned short) data.vertexDeclaration->getElementCount(); ++e )
    {
        const Ogre::VertexElement element = *data.vertexDeclaration->getElement( e );
        if ( element.getSource() != source )
            continue;
        for ( size_t p=0; p<sources.size(); ++p )
            if ( sources[ p ].getSemantic() == element.getSemantic() && sources[ p ].getIndex() == element.getIndex() )
                data.vertexDeclaration->modifyElement( e, source, offsets[ p ], types[ p ], element.getSemantic(), element.getIndex() );
    }
    bytesAfter -= ( stride - packedStride ) * vertexCount;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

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

#include "OgreSubMesh.h"
#include "OgreHardwareBufferManager.h"
#include "OgreVertexIndexData.h"

#ifndef ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#include "AssetConverterLib_CSurfaceDeviation.h"
#define ASSETCONVERTERLIB_CSURFACEDEVIATION_H
#endif /* ASSETCONVERTERLIB_CSURFACEDEVIATION_H ? */

#include "assetcookerOGRE_CMeshDeviation.h"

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The positions of a vertex data block, 3 floats per vertex; false when it has no position element */
bool
ReadPositions( Ogre::VertexData* data, GUCEF::vector< Float32 >& positions )
{GUCEF_TRACE;

    if ( GUCEF_NULL == data )
        return false;
    const Ogre::VertexElement* element = data->vertexDeclaration->findElementBySemantic( Ogre::VES_POSITION );
    if ( GUCEF_NULL == element )
        return false;
    Ogre::HardwareVertexBufferSharedPtr buffer = data->vertexBufferBinding->getBuffer( element->getSource() );
    const size_t stride = buffer->getVertexSize();
    const UInt8* bytes = static_cast< const UInt8* >( buffer->lock( Ogre::HardwareBuffer::HBL_READ_ONLY ) );
    positions.resize( data->vertexCount * 3 );
    for ( size_t v=0; v<data->vertexCount; ++v )
    {
        const Float32* position = GUCEF_NULL;
        element->baseVertexPointerToElement( const_cast< UInt8* >( bytes ) + data->vertexStart * stride + v * stride, &position );
        positions[ v*3 ] = position[ 0 ];
        positions[ v*3+1 ] = position[ 1 ];
        positions[ v*3+2 ] = position[ 2 ];
    }
    buffer->unlock();
    return true;
}

/*-------------------------------------------------------------------------*/

/** The indices of an index data block */
void
ReadIndices( Ogre::IndexData* data, GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    indices.clear();
    if ( GUCEF_NULL == data || data->indexBuffer.isNull() )
        return;
    Ogre::HardwareIndexBufferSharedPtr buffer = data->indexBuffer;
    const bool wide = Ogre::HardwareIndexBuffer::IT_32BIT == buffer->getType();
    const void* bytes = buffer->lock( Ogre::HardwareBuffer::HBL_READ_ONLY );
    const size_t count = ( data->indexCount / 3 ) * 3;
    indices.reserve( count );
    for ( size_t i=0; i<count; ++i )
    {
        if ( wide )
            indices.push_back( static_cast< const UInt32* >( bytes )[ data->indexStart + i ] );
        else
            indices.push_back( static_cast< const UInt16* >( bytes )[ data->indexStart + i ] );
    }
    buffer->unlock();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CMeshDeviation::CollectLevel( const Ogre::Mesh& mesh, UInt32 lod, GUCEF::vector< Float32 >& positions, GUCEF::vector< UInt32 >& indices )
{GUCEF_TRACE;

    positions.clear();
    indices.clear();
    if ( lod >= mesh.getNumLodLevels() )
        return false;
    if ( lod > 0 && mesh.hasManualLodLevel() )
    {
        const Ogre::MeshLodUsage& usage = mesh.getLodLevel( (Ogre::ushort) lod );
        if ( usage.manualMesh.isNull() )
            return false;
        return CollectLevel( *usage.manualMesh, 0, positions, indices );
    }

    GUCEF::vector< Float32 > sharedPositions;
    bool sharedRead = false;
    for ( Ogre::ushort s=0; s<mesh.getNumSubMeshes(); ++s )
    {
        const Ogre::SubMesh* subMesh = mesh.getSubMesh( s );
        Ogre::IndexData* indexData = 0 == lod ? subMesh->indexData : ( lod - 1 < subMesh->mLodFaceList.size() ? subMesh->mLodFaceList[ lod - 1 ] : GUCEF_NULL );
        GUCEF::vector< UInt32 > subIndices;
        ReadIndices( indexData, subIndices );
        if ( subIndices.empty() )
            continue;
        GUCEF::vector< Float32 > ownPositions;
        const GUCEF::vector< Float32 >* source = GUCEF_NULL;
        if ( subMesh->useSharedVertices )
        {
            if ( !sharedRead )
            {
                ReadPositions( mesh.sharedVertexData, sharedPositions );
                sharedRead = true;
            }
            source = &sharedPositions;
        }
        else
        {
            if ( !ReadPositions( subMesh->vertexData, ownPositions ) )
                continue;
            source = &ownPositions;
        }

        ASSETCONVERTER::CSurfaceDeviation::AppendPart( *source, subIndices, positions, indices );
    }
    indices.resize( ( indices.size() / 3 ) * 3 );
    return !indices.empty();
}

/*-------------------------------------------------------------------------*/

Float32
CMeshDeviation::Compute( const Ogre::Mesh& reference, UInt32 lodA, const Ogre::Mesh& surface, UInt32 lodB )
{GUCEF_TRACE;

    GUCEF::vector< Float32 > referencePositions, surfacePositions;
    GUCEF::vector< UInt32 > referenceIndices, surfaceIndices;
    if ( !CollectLevel( reference, lodA, referencePositions, referenceIndices ) || !CollectLevel( surface, lodB, surfacePositions, surfaceIndices ) )
        return -1.0f;
    return ASSETCONVERTER::CSurfaceDeviation::Compute( &referencePositions[ 0 ], (UInt32) ( referencePositions.size() / 3 ), &surfacePositions[ 0 ], (UInt32) ( surfacePositions.size() / 3 ), &surfaceIndices[ 0 ], (UInt32) surfaceIndices.size() );
}

/*-------------------------------------------------------------------------*/

Float32
CMeshDeviation::Compute( const Ogre::Mesh& mesh, UInt32 lodA, UInt32 lodB )
{GUCEF_TRACE;

    return Compute( mesh, lodA, mesh, lodB );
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

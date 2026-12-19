/*
 *  assetcookerOGRENEXT_TestApp: Test application for the OgreNext cooker of the asset converter (assetcookerOGRENEXT)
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

#include "OgreMesh2Serializer.h"
#include "OgreMeshManager.h"
#include "OgreMeshManager2.h"
#include "OgreMeshSerializer.h"
#include "Vao/OgreAsyncTicket.h"

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#include "pluginglueOGRECOMMON_CIOAccessToOgreDataStream.h"
#define GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_CIOACCESSTOOGREDATASTREAM_H ? */

#include "TestOgreNextReadMesh.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETCOOKER::OGRENEXT;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTestOgreNextReadMesh::CTestOgreNextReadMesh( const COgreNextCookEnvironment& environment, const CORE::CString& vfsPath )
    : m_mesh()
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) )
        return;
    m_mesh = Ogre::MeshManager::getSingleton().createManual( ( vfsPath + ".read" ).STL_String(), COgreNextCookEnvironment::ResourceGroupName.STL_String() );
    m_mesh->_setVaoManager( environment.GetVaoManager() );
    CORE::CDynamicBufferAccess access( bytes );
    access.Setpos( 0 );
    Ogre::DataStreamPtr stream( OGRE_NEW PLUGINGLUE::OGRENEXTCOMMON::CIOAccessToOgreDataStream( access, vfsPath, true ) );
    Ogre::MeshSerializer serializer( environment.GetVaoManager() );
    serializer.importMesh( stream, m_mesh.get() );
}

/*-------------------------------------------------------------------------*/

CTestOgreNextReadMesh::~CTestOgreNextReadMesh()
{GUCEF_TRACE;

    if ( m_mesh )
        Ogre::MeshManager::getSingleton().remove( m_mesh->getHandle() );
}

/*-------------------------------------------------------------------------*/

const Ogre::MeshPtr&
CTestOgreNextReadMesh::Get( void ) const
{GUCEF_TRACE;

    return m_mesh;
}

/*-------------------------------------------------------------------------*/

const Ogre::VertexArrayObject*
CTestOgreNextReadMesh::GetVao( UInt32 subMesh, UInt32 level ) const
{GUCEF_TRACE;

    return m_mesh->getSubMesh( subMesh )->mVao[ Ogre::VpNormal ][ level ];
}

/*-------------------------------------------------------------------------*/

UInt32
CTestOgreNextReadMesh::GetVertexCount( UInt32 subMesh ) const
{GUCEF_TRACE;

    return (UInt32) GetVao( subMesh )->getBaseVertexBuffer()->getNumElements();
}

/*-------------------------------------------------------------------------*/

GUCEF::vector< UInt32 >
CTestOgreNextReadMesh::GetIndices( UInt32 subMesh, UInt32 level ) const
{GUCEF_TRACE;

    const Ogre::VertexArrayObject* vao = GetVao( subMesh, level );
    Ogre::IndexBufferPacked* buffer = vao->getIndexBuffer();
    GUCEF::vector< UInt32 > indices;
    if ( GUCEF_NULL == buffer || 0 == vao->getPrimitiveCount() )
        return indices;
    Ogre::AsyncTicketPtr ticket = buffer->readRequest( vao->getPrimitiveStart(), vao->getPrimitiveCount() );
    const void* data = ticket->map();
    const bool wide = Ogre::IndexBufferPacked::IT_32BIT == buffer->getIndexType();
    for ( size_t i=0; i<vao->getPrimitiveCount(); ++i )
        indices.push_back( wide ? static_cast< const UInt32* >( data )[ i ] : static_cast< const UInt16* >( data )[ i ] );
    ticket->unmap();
    return indices;
}

/*-------------------------------------------------------------------------*/

bool
CTestOgreNextReadMesh::GetElement( UInt32 subMesh, Ogre::VertexElementSemantic semantic, UInt32 index, Ogre::VertexElementType& type, GUCEF::vector< UInt8 >& data ) const
{GUCEF_TRACE;

    Ogre::VertexBufferPacked* buffer = GetVao( subMesh )->getBaseVertexBuffer();
    const Ogre::VertexElement2Vec& elements = buffer->getVertexElements();
    size_t offset = 0;
    UInt32 found = 0;
    for ( size_t e=0; e<elements.size(); ++e )
    {
        const size_t size = Ogre::v1::VertexElement::getTypeSize( elements[ e ].mType );
        if ( elements[ e ].mSemantic == semantic && found++ == index )
        {
            type = elements[ e ].mType;
            data.resize( size * buffer->getNumElements() );
            Ogre::AsyncTicketPtr ticket = buffer->readRequest( 0, buffer->getNumElements() );
            const UInt8* vertices = static_cast< const UInt8* >( ticket->map() );
            for ( size_t v=0; v<buffer->getNumElements(); ++v )
                memcpy( &data[ v * size ], vertices + v * buffer->getBytesPerElement() + offset, size );
            ticket->unmap();
            return true;
        }
        offset += size;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

GUCEF::vector< Float32 >
CTestOgreNextReadMesh::GetFloats( UInt32 subMesh, Ogre::VertexElementSemantic semantic, UInt32 index ) const
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > data;
    GUCEF::vector< Float32 > values;
    Ogre::VertexElementType type = Ogre::VET_FLOAT1;
    if ( !GetElement( subMesh, semantic, index, type, data ) || type < Ogre::VET_FLOAT1 || type > Ogre::VET_FLOAT4 || data.empty() )
        return values;
    values.resize( data.size() / sizeof( Float32 ) );
    memcpy( &values[ 0 ], &data[ 0 ], data.size() );
    return values;
}

/*-------------------------------------------------------------------------*/

bool
CTestOgreNextReadMesh::HasElement( UInt32 subMesh, Ogre::VertexElementSemantic semantic, UInt32 index ) const
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > data;
    Ogre::VertexElementType type = Ogre::VET_FLOAT1;
    return GetElement( subMesh, semantic, index, type, data );
}

/*-------------------------------------------------------------------------*/

Ogre::v1::MeshPtr
ReadTestV1Mesh( const COgreNextCookEnvironment& environment, const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( bytes, vfsPath, "rb" ) )
        return Ogre::v1::MeshPtr();
    Ogre::v1::MeshPtr mesh = Ogre::v1::MeshManager::getSingleton().createManual( ( vfsPath + ".read" ).STL_String(), COgreNextCookEnvironment::ResourceGroupName.STL_String() );
    mesh->setHardwareBufferManager( environment.GetHardwareBufferManager() );
    CORE::CDynamicBufferAccess access( bytes );
    access.Setpos( 0 );
    Ogre::DataStreamPtr stream( OGRE_NEW PLUGINGLUE::OGRENEXTCOMMON::CIOAccessToOgreDataStream( access, vfsPath, true ) );
    Ogre::v1::MeshSerializer serializer;
    serializer.importMesh( stream, mesh.get() );
    return mesh;
}

/*-------------------------------------------------------------------------*/

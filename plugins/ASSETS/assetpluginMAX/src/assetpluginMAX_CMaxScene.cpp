/*
 *  assetpluginMAX: the objects of the Scene stream of a 3ds Max file with their classes and references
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

#include "assetpluginMAX_Ids.h"

#include "assetpluginMAX_CMaxScene.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

bool
IsObjectListChunk( UInt16 id )
{
    switch ( id )
    {
        case ChunkObjectList:
        case ChunkObjectList2011:
        case ChunkObjectList2013:
        case ChunkObjectList2017:
        case ChunkObjectList2019:
        case ChunkObjectList2020:
        case ChunkObjectList2021:
        case ChunkObjectList2022:
        case ChunkObjectList2023:
            return true;
        default:
            return false;
    }
}

}

/*-------------------------------------------------------------------------*/

CMaxScene::CMaxScene( void )
    : m_classStream()
    , m_sceneStream()
    , m_classTree()
    , m_sceneTree()
    , m_classes()
    , m_objectList( -1 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMaxScene::Load( const CORE::CDynamicBuffer& classDirectory, const CORE::CDynamicBuffer& scene, CORE::CString& error )
{GUCEF_TRACE;

    m_classTree.Clear();
    m_sceneTree.Clear();
    m_classes.clear();
    m_objectList = -1;
    m_classStream = classDirectory;
    m_sceneStream = scene;

    CORE::CString problem;
    if ( !m_classTree.Parse( m_classStream, problem ) )
    {
        error = "ClassDirectory3: " + problem;
        return false;
    }
    if ( !LoadClasses( error ) )
        return false;
    if ( !m_sceneTree.Parse( m_sceneStream, problem ) )
    {
        error = "Scene: " + problem;
        return false;
    }
    const CMaxChunkTree::TChunkIndexVector& roots = m_sceneTree.GetRoots();
    for ( size_t r=0; r<roots.size(); ++r )
    {
        if ( IsObjectListChunk( m_sceneTree.GetChunk( roots[ r ] ).GetId() ) )
        {
            m_objectList = (Int32) roots[ r ];
            break;
        }
    }
    if ( m_objectList < 0 )
    {
        CORE::CString found;
        for ( size_t r=0; r<roots.size(); ++r )
            found += ( found.IsNULLOrEmpty() ? "0x" : ", 0x" ) + CORE::UInt64ToLowerHexString( m_sceneTree.GetChunk( roots[ r ] ).GetId(), 4 );
        error = "Scene: the chunk with the objects is missing: the top chunks are " + ( found.IsNULLOrEmpty() ? CORE::CString( "none" ) : found ) +
                ", the layouts that are read have the top chunk 0x2011, 0x2013, 0x2017, 0x2019, 0x2020, 0x2021, 0x2022, 0x2023 or 0x2029";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMaxScene::LoadClasses( CORE::CString& error )
{GUCEF_TRACE;

    const CMaxChunkTree::TChunkIndexVector& roots = m_classTree.GetRoots();
    for ( size_t r=0; r<roots.size(); ++r )
    {
        if ( ChunkClassContainer != m_classTree.GetChunk( roots[ r ] ).GetId() )
            continue;
        CMaxClass entry;
        const Int32 ids = m_classTree.FindChild( roots[ r ], ChunkClassIds );
        if ( ids < 0 || !m_classTree.ReadInt32( (UInt32) ids, 0, entry.dllIndex ) || !m_classTree.ReadUInt32( (UInt32) ids, 4, entry.classIdA ) ||
             !m_classTree.ReadUInt32( (UInt32) ids, 8, entry.classIdB ) || !m_classTree.ReadUInt32( (UInt32) ids, 12, entry.superClassId ) )
        {
            error = "ClassDirectory3: the class " + CORE::UInt32ToString( (UInt32) m_classes.size() ) + " has no class identifiers";
            return false;
        }
        const Int32 name = m_classTree.FindChild( roots[ r ], ChunkClassName );
        if ( name >= 0 )
            entry.name = m_classTree.ReadUtf16String( (UInt32) name );
        m_classes.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaxScene::GetObjectCount( void ) const
{GUCEF_TRACE;

    if ( m_objectList < 0 )
        return 0;
    return (UInt32) m_sceneTree.GetChunk( (UInt32) m_objectList ).GetChildren().size();
}

/*-------------------------------------------------------------------------*/

bool
CMaxScene::IsDerivedObject( UInt32 objectIndex ) const
{GUCEF_TRACE;

    const Int32 chunk = GetObjectChunk( objectIndex );
    return chunk >= 0 && ChunkDerivedObject == m_sceneTree.GetChunk( (UInt32) chunk ).GetId();
}

/*-------------------------------------------------------------------------*/

Int32
CMaxScene::GetObjectChunk( UInt32 objectIndex ) const
{GUCEF_TRACE;

    if ( m_objectList < 0 )
        return -1;
    const CMaxChunk::TChunkIndexVector& children = m_sceneTree.GetChunk( (UInt32) m_objectList ).GetChildren();
    return objectIndex < children.size() ? (Int32) children[ objectIndex ] : -1;
}

/*-------------------------------------------------------------------------*/

const CMaxClass*
CMaxScene::GetObjectClass( UInt32 objectIndex ) const
{GUCEF_TRACE;

    const Int32 chunk = GetObjectChunk( objectIndex );
    if ( chunk < 0 )
        return GUCEF_NULL;
    const UInt32 classIndex = m_sceneTree.GetChunk( (UInt32) chunk ).GetId();
    return classIndex < m_classes.size() ? &m_classes[ classIndex ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Int32
CMaxScene::FindObjectChunk( UInt32 objectIndex, UInt16 chunkId ) const
{GUCEF_TRACE;

    const Int32 chunk = GetObjectChunk( objectIndex );
    return chunk < 0 ? -1 : m_sceneTree.FindChild( (UInt32) chunk, chunkId );
}

/*-------------------------------------------------------------------------*/

void
CMaxScene::GetReferences( UInt32 objectIndex, TReferenceVector& references ) const
{GUCEF_TRACE;

    references.clear();
    const Int32 list = FindObjectChunk( objectIndex, ChunkReferenceList );
    if ( list >= 0 )
    {
        const UInt32 count = (UInt32) ( m_sceneTree.GetDataSize( (UInt32) list ) / 4 );
        for ( UInt32 r=0; r<count; ++r )
        {
            Int32 reference = -1;
            m_sceneTree.ReadInt32( (UInt32) list, (UInt64) r * 4, reference );
            references.push_back( reference );
        }
        return;
    }

    // the slots that are in use only: the number of slots, then pairs of slot and object
    const Int32 slots = FindObjectChunk( objectIndex, ChunkReferenceSlots );
    UInt32 slotCount = 0;
    if ( slots < 0 || !m_sceneTree.ReadUInt32( (UInt32) slots, 0, slotCount ) )
        return;
    const UInt32 pairs = (UInt32) ( ( m_sceneTree.GetDataSize( (UInt32) slots ) - 4 ) / 8 );
    UInt32 size = slotCount;
    for ( UInt32 p=0; p<pairs; ++p )
    {
        Int32 slot = 0;
        m_sceneTree.ReadInt32( (UInt32) slots, 4 + (UInt64) p * 8, slot );
        if ( slot >= 0 && (UInt32) slot >= size )
            size = (UInt32) slot + 1;
    }
    references.assign( size, -1 );
    for ( UInt32 p=0; p<pairs; ++p )
    {
        Int32 slot = 0;
        Int32 reference = -1;
        m_sceneTree.ReadInt32( (UInt32) slots, 4 + (UInt64) p * 8, slot );
        m_sceneTree.ReadInt32( (UInt32) slots, 8 + (UInt64) p * 8, reference );
        if ( slot >= 0 )
            references[ (size_t) slot ] = reference;
    }
}

/*-------------------------------------------------------------------------*/

Int32
CMaxScene::GetReference( UInt32 objectIndex, UInt32 slot ) const
{GUCEF_TRACE;

    TReferenceVector references;
    GetReferences( objectIndex, references );
    return slot < references.size() ? references[ slot ] : -1;
}

/*-------------------------------------------------------------------------*/

bool
CMaxScene::IsObjectOfFamily( Int32 objectIndex, UInt32 superClass, UInt32 classIdA ) const
{GUCEF_TRACE;

    if ( objectIndex < 0 )
        return false;
    const CMaxClass* objectClass = GetObjectClass( (UInt32) objectIndex );
    return GUCEF_NULL != objectClass && objectClass->IsOfFamily( superClass, classIdA );
}

/*-------------------------------------------------------------------------*/

const CMaxChunkTree&
CMaxScene::GetTree( void ) const
{GUCEF_TRACE;

    return m_sceneTree;
}

/*-------------------------------------------------------------------------*/

UInt32
CMaxScene::GetClassCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_classes.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

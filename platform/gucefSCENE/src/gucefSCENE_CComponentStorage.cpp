/*
 *  gucefSCENE: GUCEF unified entity, component, hierarchy, and prefab scene model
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

#include "gucefSCENE_CComponentStorage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSparseComponentPool                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

CSparseComponentPool::CSparseComponentPool( const SComponentTypeDesc& desc )
    : m_desc( desc )
    , m_sparseToDense()
    , m_denseEntities()
    , m_denseData()
{
}

CSparseComponentPool::~CSparseComponentPool()
{
    Clear();
}

void
CSparseComponentPool::EnsureSparseCapacity( UInt32 entityIndex )
{
    if ( entityIndex >= m_sparseToDense.size() )
    {
        m_sparseToDense.resize( static_cast< size_t >( entityIndex ) + 1U, GUCEF_UINT32MAX );
    }
}

bool
CSparseComponentPool::Has( UInt32 entityIndex ) const
{
    return entityIndex < m_sparseToDense.size() && GUCEF_UINT32MAX != m_sparseToDense[ entityIndex ];
}

void*
CSparseComponentPool::Get( UInt32 entityIndex )
{
    if ( !Has( entityIndex ) )
        return GUCEF_NULL;
    const size_t row = static_cast< size_t >( m_sparseToDense[ entityIndex ] );
    return &m_denseData[ row * m_desc.byteSize ];
}

const void*
CSparseComponentPool::Get( UInt32 entityIndex ) const
{
    if ( !Has( entityIndex ) )
        return GUCEF_NULL;
    const size_t row = static_cast< size_t >( m_sparseToDense[ entityIndex ] );
    return &m_denseData[ row * m_desc.byteSize ];
}

void*
CSparseComponentPool::AddOrGet( UInt32 entityIndex, bool& outAdded )
{
    if ( Has( entityIndex ) )
    {
        outAdded = false;
        return Get( entityIndex );
    }

    EnsureSparseCapacity( entityIndex );
    const UInt32 row = static_cast< UInt32 >( m_denseEntities.size() );
    m_sparseToDense[ entityIndex ] = row;
    m_denseEntities.push_back( entityIndex );

    const size_t oldSize = m_denseData.size();
    m_denseData.resize( oldSize + m_desc.byteSize, 0U );
    void* mem = &m_denseData[ oldSize ];
    if ( GUCEF_NULL != m_desc.constructFn )
        m_desc.constructFn( mem );
    outAdded = true;
    return mem;
}

bool
CSparseComponentPool::Remove( UInt32 entityIndex )
{
    if ( !Has( entityIndex ) )
        return false;

    const UInt32 row = m_sparseToDense[ entityIndex ];
    const UInt32 lastRow = static_cast< UInt32 >( m_denseEntities.size() ) - 1U;
    void* rowPtr = &m_denseData[ static_cast< size_t >( row ) * m_desc.byteSize ];

    if ( GUCEF_NULL != m_desc.destructFn )
        m_desc.destructFn( rowPtr );

    if ( row != lastRow )
    {
        const UInt32 movedEntity = m_denseEntities[ lastRow ];
        void* lastPtr = &m_denseData[ static_cast< size_t >( lastRow ) * m_desc.byteSize ];
        if ( GUCEF_NULL != m_desc.constructFn && GUCEF_NULL != m_desc.copyFn && GUCEF_NULL != m_desc.destructFn )
        {
            m_desc.constructFn( rowPtr );
            m_desc.copyFn( rowPtr, lastPtr );
            m_desc.destructFn( lastPtr );
        }
        else
        {
            memcpy( rowPtr, lastPtr, m_desc.byteSize );
        }
        m_denseEntities[ row ] = movedEntity;
        m_sparseToDense[ movedEntity ] = row;
    }

    m_denseEntities.pop_back();
    m_denseData.resize( static_cast< size_t >( lastRow ) * m_desc.byteSize );
    m_sparseToDense[ entityIndex ] = GUCEF_UINT32MAX;
    return true;
}

void
CSparseComponentPool::Clear( void )
{
    if ( GUCEF_NULL != m_desc.destructFn )
    {
        for ( size_t i = 0U; i < m_denseEntities.size(); ++i )
        {
            m_desc.destructFn( &m_denseData[ i * m_desc.byteSize ] );
        }
    }
    m_denseEntities.clear();
    m_denseData.clear();
    for ( size_t i = 0U; i < m_sparseToDense.size(); ++i )
        m_sparseToDense[ i ] = GUCEF_UINT32MAX;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CArchetypeChunkTable                                               //
//                                                                         //
//-------------------------------------------------------------------------*/

CArchetypeChunkTable::CArchetypeChunkTable( void )
    : m_columns()
    , m_entities()
    , m_sparseToRow()
{
}

CArchetypeChunkTable::~CArchetypeChunkTable()
{
    Clear();
}

void
CArchetypeChunkTable::AddColumn( const SComponentTypeDesc& desc )
{
    if ( HasColumn( desc.typeId ) )
        return;
    SColumn col;
    col.desc = desc;
    m_columns.push_back( col );
}

bool
CArchetypeChunkTable::HasColumn( TComponentTypeId typeId ) const
{
    for ( size_t i = 0U; i < m_columns.size(); ++i )
    {
        if ( m_columns[ i ].desc.typeId == typeId )
            return true;
    }
    return false;
}

UInt32
CArchetypeChunkTable::FindRow( UInt32 entityIndex ) const
{
    if ( entityIndex >= m_sparseToRow.size() )
        return GUCEF_UINT32MAX;
    return m_sparseToRow[ entityIndex ];
}

void*
CArchetypeChunkTable::GetColumnData( TComponentTypeId typeId, UInt32 row )
{
    if ( row >= m_entities.size() )
        return GUCEF_NULL;
    for ( size_t i = 0U; i < m_columns.size(); ++i )
    {
        if ( m_columns[ i ].desc.typeId == typeId )
            return &m_columns[ i ].data[ static_cast< size_t >( row ) * m_columns[ i ].desc.byteSize ];
    }
    return GUCEF_NULL;
}

const void*
CArchetypeChunkTable::GetColumnData( TComponentTypeId typeId, UInt32 row ) const
{
    if ( row >= m_entities.size() )
        return GUCEF_NULL;
    for ( size_t i = 0U; i < m_columns.size(); ++i )
    {
        if ( m_columns[ i ].desc.typeId == typeId )
            return &m_columns[ i ].data[ static_cast< size_t >( row ) * m_columns[ i ].desc.byteSize ];
    }
    return GUCEF_NULL;
}

UInt32
CArchetypeChunkTable::InsertEntity( UInt32 entityIndex )
{
    const UInt32 existing = FindRow( entityIndex );
    if ( GUCEF_UINT32MAX != existing )
        return existing;

    if ( entityIndex >= m_sparseToRow.size() )
        m_sparseToRow.resize( static_cast< size_t >( entityIndex ) + 1U, GUCEF_UINT32MAX );

    const UInt32 row = static_cast< UInt32 >( m_entities.size() );
    m_entities.push_back( entityIndex );
    m_sparseToRow[ entityIndex ] = row;

    for ( size_t c = 0U; c < m_columns.size(); ++c )
    {
        SColumn& col = m_columns[ c ];
        const size_t off = col.data.size();
        col.data.resize( off + col.desc.byteSize, 0U );
        if ( GUCEF_NULL != col.desc.constructFn )
            col.desc.constructFn( &col.data[ off ] );
    }
    return row;
}

bool
CArchetypeChunkTable::RemoveEntitySwapPop( UInt32 entityIndex, UInt32& outMovedEntityIndex )
{
    outMovedEntityIndex = GUCEF_UINT32MAX;
    const UInt32 row = FindRow( entityIndex );
    if ( GUCEF_UINT32MAX == row )
        return false;

    const UInt32 lastRow = static_cast< UInt32 >( m_entities.size() ) - 1U;
    for ( size_t c = 0U; c < m_columns.size(); ++c )
    {
        SColumn& col = m_columns[ c ];
        void* rowPtr = &col.data[ static_cast< size_t >( row ) * col.desc.byteSize ];
        if ( GUCEF_NULL != col.desc.destructFn )
            col.desc.destructFn( rowPtr );

        if ( row != lastRow )
        {
            void* lastPtr = &col.data[ static_cast< size_t >( lastRow ) * col.desc.byteSize ];
            if ( GUCEF_NULL != col.desc.constructFn && GUCEF_NULL != col.desc.copyFn && GUCEF_NULL != col.desc.destructFn )
            {
                col.desc.constructFn( rowPtr );
                col.desc.copyFn( rowPtr, lastPtr );
                col.desc.destructFn( lastPtr );
            }
            else
            {
                memcpy( rowPtr, lastPtr, col.desc.byteSize );
            }
        }
        col.data.resize( static_cast< size_t >( lastRow ) * col.desc.byteSize );
    }

    if ( row != lastRow )
    {
        outMovedEntityIndex = m_entities[ lastRow ];
        m_entities[ row ] = outMovedEntityIndex;
        m_sparseToRow[ outMovedEntityIndex ] = row;
    }

    m_entities.pop_back();
    m_sparseToRow[ entityIndex ] = GUCEF_UINT32MAX;
    return true;
}

void
CArchetypeChunkTable::Clear( void )
{
    for ( size_t c = 0U; c < m_columns.size(); ++c )
    {
        SColumn& col = m_columns[ c ];
        if ( GUCEF_NULL != col.desc.destructFn )
        {
            for ( size_t i = 0U; i < m_entities.size(); ++i )
                col.desc.destructFn( &col.data[ i * col.desc.byteSize ] );
        }
        col.data.clear();
    }
    m_entities.clear();
    for ( size_t i = 0U; i < m_sparseToRow.size(); ++i )
        m_sparseToRow[ i ] = GUCEF_UINT32MAX;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

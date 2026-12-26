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

#ifndef GUCEF_SCENE_CCOMPONENTSTORAGE_H
#define GUCEF_SCENE_CCOMPONENTSTORAGE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_SCENE_CCOMPONENTSCHEMA_H
#include "gucefSCENE_CComponentSchema.h"
#define GUCEF_SCENE_CCOMPONENTSCHEMA_H
#endif /* GUCEF_SCENE_CCOMPONENTSCHEMA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Type-erased paged sparse-set component pool.
 *  Adding/removing a component never triggers archetype migration.
 *  Supports fast swap-and-pop removal OR deterministic sorted iteration.
 */
class GUCEF_SCENE_PUBLIC_CPP CSparseComponentPool
{
    public:

    explicit CSparseComponentPool( const SComponentTypeDesc& desc );
    ~CSparseComponentPool();

    TComponentTypeId GetTypeId( void ) const { return m_desc.typeId; }
    const SComponentTypeDesc& GetTypeDesc( void ) const { return m_desc; }

    bool   Has( UInt32 entityIndex ) const;
    void*  Get( UInt32 entityIndex );
    const void* Get( UInt32 entityIndex ) const;

    void*  AddOrGet( UInt32 entityIndex, bool& outAdded );
    bool   Remove( UInt32 entityIndex );
    void   Clear( void );

    UInt32 GetCount( void ) const { return static_cast< UInt32 >( m_denseEntities.size() ); }
    UInt32 GetEntityIndexAt( UInt32 denseRow ) const { return m_denseEntities[ denseRow ]; }
    void*  GetDataAt( UInt32 denseRow ) { return &m_denseData[ static_cast< size_t >( denseRow ) * m_desc.byteSize ]; }
    const void* GetDataAt( UInt32 denseRow ) const { return &m_denseData[ static_cast< size_t >( denseRow ) * m_desc.byteSize ]; }

    private:

    CSparseComponentPool( const CSparseComponentPool& src );
    CSparseComponentPool& operator=( const CSparseComponentPool& src );

    void EnsureSparseCapacity( UInt32 entityIndex );

    SComponentTypeDesc m_desc;
    GUCEF::vector< UInt32 > m_sparseToDense;
    GUCEF::vector< UInt32 > m_denseEntities;
    GUCEF::vector< UInt8 >  m_denseData;
};

/*-------------------------------------------------------------------------*/

/**
 *  Contiguous SoA component table for hot archetype-like iteration.
 *  Each entity row stores one dense slot across all columns of this table.
 */
class GUCEF_SCENE_PUBLIC_CPP CArchetypeChunkTable
{
    public:

    CArchetypeChunkTable( void );
    ~CArchetypeChunkTable();

    void   AddColumn( const SComponentTypeDesc& desc );
    bool   HasColumn( TComponentTypeId typeId ) const;
    void*  GetColumnData( TComponentTypeId typeId, UInt32 row );
    const void* GetColumnData( TComponentTypeId typeId, UInt32 row ) const;

    UInt32 InsertEntity( UInt32 entityIndex );
    bool   RemoveEntitySwapPop( UInt32 entityIndex, UInt32& outMovedEntityIndex );
    UInt32 FindRow( UInt32 entityIndex ) const;
    UInt32 GetEntityCount( void ) const { return static_cast< UInt32 >( m_entities.size() ); }
    UInt32 GetEntityAtRow( UInt32 row ) const { return m_entities[ row ]; }
    void   Clear( void );

    private:

    // GUCEF_STRUCT_JUSTIFIED: contiguous byte storage for one SoA column
    struct SColumn
    {
        SComponentTypeDesc desc;
        GUCEF::vector< UInt8 > data;
    };

    GUCEF::vector< SColumn > m_columns;
    GUCEF::vector< UInt32 >  m_entities;
    GUCEF::vector< UInt32 >  m_sparseToRow;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_CCOMPONENTSTORAGE_H ? */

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

#ifndef GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#define GUCEF_SCENE_CPREFABANDSERIALIZATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_SCENE_CTSCENEWORLD_H
#include "gucefSCENE_CTSceneWorld.h"
#define GUCEF_SCENE_CTSCENEWORLD_H
#endif /* GUCEF_SCENE_CTSCENEWORLD_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      PREFAB TYPES                                                       //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EPrefabOverrideOp
{
    PREFABOP_SET_FIELD = 0        ,
    PREFABOP_ADD_COMPONENT        ,
    PREFABOP_REMOVE_COMPONENT     ,
    PREFABOP_ADD_CHILD_ENTITY     ,
    PREFABOP_REMOVE_ENTITY        ,
    PREFABOP_REPARENT_ENTITY      ,
    PREFABOP_SET_TRANSFORM        ,
    PREFABOP_REPLACE_NESTED_ASSET ,
    PREFABOP_RESET_TO_BASE
};
typedef enum EPrefabOverrideOp TPrefabOverrideOp;

// GUCEF_STRUCT_JUSTIFIED: serialized component entry inside a prefab slot
struct SPrefabComponentEntry
{
    CORE::CString typeName;
    CORE::CDataNode data;

    SPrefabComponentEntry( void ) : typeName(), data( "Component" ) {}
};

// GUCEF_STRUCT_JUSTIFIED: cross-entity slot reference needing remap upon prefab instantiation
struct SPrefabLinkEntry
{
    CORE::CString sourceComponentType;
    CORE::CString sourceFieldName;
    UInt32 targetSlotId;

    SPrefabLinkEntry( void ) : sourceComponentType(), sourceFieldName(), targetSlotId( GUCEF_UINT32MAX ) {}
};

// GUCEF_STRUCT_JUSTIFIED: one entity slot template within a prefab asset
struct SPrefabSlotDef
{
    UInt32 slotId;
    UInt32 parentSlotId; /**< GUCEF_UINT32MAX for root */
    CORE::CString name;
    CORE::CString socketName;
    Float64 localPos[ 3 ];
    Float64 localRotXYZW[ 4 ];
    Float64 localScale[ 3 ];
    GUCEF::vector< SPrefabComponentEntry > components;
    GUCEF::vector< SPrefabLinkEntry > links;

    SPrefabSlotDef( void )
        : slotId( 0U )
        , parentSlotId( GUCEF_UINT32MAX )
        , name()
        , socketName()
        , components()
        , links()
    {
        localPos[ 0 ] = localPos[ 1 ] = localPos[ 2 ] = 0.0;
        localRotXYZW[ 0 ] = localRotXYZW[ 1 ] = localRotXYZW[ 2 ] = 0.0;
        localRotXYZW[ 3 ] = 1.0;
        localScale[ 0 ] = localScale[ 1 ] = localScale[ 2 ] = 1.0;
    }
};

// GUCEF_STRUCT_JUSTIFIED: nested prefab reference inside a parent prefab
struct SNestedPrefabRef
{
    UInt32 anchorSlotId;
    UInt32 parentSlotId;
    CORE::CString nestedPrefabId;
    Float64 offsetPos[ 3 ];

    SNestedPrefabRef( void ) : anchorSlotId( 0U ), parentSlotId( GUCEF_UINT32MAX ), nestedPrefabId()
    {
        offsetPos[ 0 ] = offsetPos[ 1 ] = offsetPos[ 2 ] = 0.0;
    }
};

// GUCEF_STRUCT_JUSTIFIED: single override record inside a CPrefabOverridePatch
struct SPrefabOverrideRecord
{
    TPrefabOverrideOp op;
    UInt32 targetSlotId;
    UInt32 secondarySlotId; /**< new parent for REPARENT or added child slotId */
    CORE::CString componentType;
    CORE::CString fieldName;
    CORE::CDataNode valueNode;
    Float64 transformPos[ 3 ];
    Float64 transformRotXYZW[ 4 ];
    Float64 transformScale[ 3 ];

    SPrefabOverrideRecord( void )
        : op( PREFABOP_SET_FIELD )
        , targetSlotId( 0U )
        , secondarySlotId( GUCEF_UINT32MAX )
        , componentType()
        , fieldName()
        , valueNode( "Value" )
    {
        transformPos[ 0 ] = transformPos[ 1 ] = transformPos[ 2 ] = 0.0;
        transformRotXYZW[ 0 ] = transformRotXYZW[ 1 ] = transformRotXYZW[ 2 ] = 0.0;
        transformRotXYZW[ 3 ] = 1.0;
        transformScale[ 0 ] = transformScale[ 1 ] = transformScale[ 2 ] = 1.0;
    }
};

// GUCEF_STRUCT_JUSTIFIED: diagnostic record for an override whose target slot/component no longer exists
struct SOrphanedOverrideRecord
{
    UInt32 overrideIndex;
    TPrefabOverrideOp op;
    UInt32 targetSlotId;
    CORE::CString reason;

    SOrphanedOverrideRecord( void ) : overrideIndex( 0U ), op( PREFABOP_SET_FIELD ), targetSlotId( 0U ), reason() {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Reusable prefab asset definition supporting nested prefabs and slotId-based cross-entity links */
class GUCEF_SCENE_PUBLIC_CPP CPrefabDefinition
{
    public:

    CPrefabDefinition( void );
    explicit CPrefabDefinition( const CORE::CString& prefabId, UInt32 revision = 1U );

    const CORE::CString& GetPrefabId( void ) const { return m_prefabId; }
    void SetPrefabId( const CORE::CString& id ) { m_prefabId = id; }

    UInt32 GetRevision( void ) const { return m_revision; }
    void SetRevision( UInt32 rev ) { m_revision = rev; }

    UInt32 AddSlot( const SPrefabSlotDef& slot );
    UInt32 GetSlotCount( void ) const { return static_cast< UInt32 >( m_slots.size() ); }
    const SPrefabSlotDef* FindSlot( UInt32 slotId ) const;
    SPrefabSlotDef* FindSlotMutable( UInt32 slotId );
    const SPrefabSlotDef& GetSlotAt( UInt32 index ) const { return m_slots[ index ]; }

    void AddNestedPrefab( const SNestedPrefabRef& nested );
    UInt32 GetNestedPrefabCount( void ) const { return static_cast< UInt32 >( m_nested.size() ); }
    const SNestedPrefabRef& GetNestedPrefabAt( UInt32 index ) const { return m_nested[ index ]; }

    void Clear( void );

    private:

    CORE::CString m_prefabId;
    UInt32 m_revision;
    GUCEF::vector< SPrefabSlotDef > m_slots;
    GUCEF::vector< SNestedPrefabRef > m_nested;
};

/*-------------------------------------------------------------------------*/

/** Ordered list of override operations applied on top of a base prefab definition */
class GUCEF_SCENE_PUBLIC_CPP CPrefabOverridePatch
{
    public:

    CPrefabOverridePatch( void );

    void AddRecord( const SPrefabOverrideRecord& rec );
    UInt32 GetRecordCount( void ) const { return static_cast< UInt32 >( m_records.size() ); }
    const SPrefabOverrideRecord& GetRecordAt( UInt32 index ) const { return m_records[ index ]; }
    void Clear( void );

    private:

    GUCEF::vector< SPrefabOverrideRecord > m_records;
};

/*-------------------------------------------------------------------------*/

/** Library of prefabs resolved by prefabId during nested flattening */
class GUCEF_SCENE_PUBLIC_CPP CPrefabLibrary
{
    public:

    CPrefabLibrary( void );

    void RegisterPrefab( const CPrefabDefinition& def );
    const CPrefabDefinition* FindPrefab( const CORE::CString& prefabId ) const;
    UInt32 GetCount( void ) const { return static_cast< UInt32 >( m_prefabs.size() ); }
    void Clear( void ) { m_prefabs.clear(); }

    private:

    GUCEF::vector< CPrefabDefinition > m_prefabs;
};

/*-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: maps a prefab slotId to the instantiated runtime SEntityId
struct SSlotToEntityMapping
{
    UInt32 slotId;
    SEntityId entity;
};

/** Flattens nested prefabs, applies override patches, records orphans, and remaps cross-entity links */
class GUCEF_SCENE_PUBLIC_CPP CPrefabInstantiator
{
    public:

    static TSceneResult Instantiate(
        CSceneWorld& world,
        const CPrefabLibrary& library,
        const CORE::CString& rootPrefabId,
        const CPrefabOverridePatch* overridePatch,
        SEntityId& outRootEntity,
        GUCEF::vector< SSlotToEntityMapping >& outSlotMap,
        GUCEF::vector< SOrphanedOverrideRecord >& outOrphans );
};

/*-------------------------------------------------------------------------*/

/**
 *  Scene serialization to/from CORE::CDataNode (JSON/XML/INI codec agnostic)
 *  and compact deterministic binary snapshots via CORE::CBinaryWireWriter/Reader.
 */
class GUCEF_SCENE_PUBLIC_CPP CSceneSerializer
{
    public:

    static const UInt32 BinarySnapshotMagic = 0x53434E31U; /* 'SCN1' */
    static const UInt32 BinarySnapshotVersion = 2U;
    static const UInt32 BinarySnapshotVersionV1 = 1U;
    static const UInt32 GupSceneSchemaVersion = 1U;

    static const char* const GupSceneBinaryExtension;
    static const char* const GupSceneJsonExtension;
    static const char* const GupPrefabBinaryExtension;
    static const char* const GupPrefabJsonExtension;

    static bool IsGupSceneFileName( const CORE::CString& path );
    static bool IsGupSceneJsonFileName( const CORE::CString& path );
    static CORE::CString StripSceneExtension( const CORE::CString& path );

    /* CDataNode DOM round-trip (.gupscene.json schema) */
    static bool SaveWorldToDataNode( const CSceneWorld& world, CORE::CDataNode& outRoot );
    static bool LoadWorldFromDataNode( CSceneWorld& world, const CORE::CDataNode& inRoot );

    /* JSON & auto-detecting .gupscene / .gupscene.json buffer helpers */
    static bool SaveWorldToGupSceneJson( const CSceneWorld& world, CORE::CDynamicBuffer& outBuffer );
    static bool LoadWorldFromGupSceneBuffer( CSceneWorld& world, const CORE::CDynamicBuffer& inBuffer, const CORE::CString& fileNameHint = CORE::CString::Empty );

    /* Binary snapshot round-trip (used for .gupscene, network baselines, undo checkpoints & PIE) */
    static bool SaveWorldToBinary( const CSceneWorld& world, CORE::CDynamicBuffer& outBuffer );
    static bool LoadWorldFromBinary( CSceneWorld& world, const CORE::CDynamicBuffer& inBuffer );

    /* Fixed-point world binary snapshot for deterministic lockstep */
    static bool SaveFixedWorldToBinary( const CSceneWorldFixed& world, CORE::CDynamicBuffer& outBuffer );
    static bool LoadFixedWorldFromBinary( CSceneWorldFixed& world, const CORE::CDynamicBuffer& inBuffer );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_CPREFABANDSERIALIZATION_H ? */

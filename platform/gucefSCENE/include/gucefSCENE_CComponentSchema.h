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

#ifndef GUCEF_SCENE_CCOMPONENTSCHEMA_H
#define GUCEF_SCENE_CCOMPONENTSCHEMA_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_SCENE_SENTITYID_H
#include "gucefSCENE_SEntityId.h"
#define GUCEF_SCENE_SENTITYID_H
#endif /* GUCEF_SCENE_SENTITYID_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef UInt32 TComponentTypeId;

enum EComponentStorageKind
{
    COMPONENTSTORAGE_ARCHETYPE_HOT = 0 ,
    COMPONENTSTORAGE_SPARSE_POOL
};
typedef enum EComponentStorageKind TComponentStorageKind;

enum EComponentFlags
{
    COMPONENTFLAG_NONE         = 0      ,
    COMPONENTFLAG_SERIALIZABLE = 1 << 0 ,
    COMPONENTFLAG_REPLICATED   = 1 << 1 ,
    COMPONENTFLAG_HASHABLE     = 1 << 2 ,
    COMPONENTFLAG_EDITOR_ONLY  = 1 << 3 ,
    COMPONENTFLAG_TRANSIENT    = 1 << 4
};
typedef UInt32 TComponentFlags;

enum ESceneFieldType
{
    SCENEFIELD_UNKNOWN = 0 ,
    SCENEFIELD_BOOL        ,
    SCENEFIELD_INT32       ,
    SCENEFIELD_UINT32      ,
    SCENEFIELD_INT64       ,
    SCENEFIELD_UINT64      ,
    SCENEFIELD_FLOAT32     ,
    SCENEFIELD_FLOAT64     ,
    SCENEFIELD_VEC3_F32    ,
    SCENEFIELD_VEC3_F64    ,
    SCENEFIELD_QUAT_F32    ,
    SCENEFIELD_QUAT_F64    ,
    SCENEFIELD_STRING      ,
    SCENEFIELD_ENTITY_REF  ,
    SCENEFIELD_ASSET_REF
};
typedef enum ESceneFieldType TSceneFieldType;

enum ESceneFieldFlags
{
    SCENEFIELDFLAG_NONE      = 0      ,
    SCENEFIELDFLAG_READ_ONLY = 1 << 0 ,
    SCENEFIELDFLAG_NO_NET    = 1 << 1
};
typedef UInt32 TSceneFieldFlags;

// GUCEF_STRUCT_JUSTIFIED: schema metadata describing one reflected component field
struct SComponentFieldDesc
{
    CORE::CString name;
    TSceneFieldType fieldType;
    TSceneFieldFlags flags;
    UInt32 byteOffset;
    UInt32 byteSize;
    Float64 minValue;
    Float64 maxValue;

    SComponentFieldDesc( void )
        : name()
        , fieldType( SCENEFIELD_UNKNOWN )
        , flags( SCENEFIELDFLAG_NONE )
        , byteOffset( 0U )
        , byteSize( 0U )
        , minValue( 0.0 )
        , maxValue( 0.0 )
    {
    }
};

typedef void ( *TComponentConstructFn )( void* mem );
typedef void ( *TComponentDestructFn )( void* mem );
typedef void ( *TComponentCopyFn )( void* dst, const void* src );
typedef bool ( *TComponentSerializeFn )( const void* mem, CORE::CDataNode& outNode );
typedef bool ( *TComponentDeserializeFn )( void* mem, const CORE::CDataNode& inNode );

// GUCEF_STRUCT_JUSTIFIED: schema descriptor registering a component type with CComponentRegistry
struct SComponentTypeDesc
{
    TComponentTypeId typeId;
    CORE::CString name;
    UInt32 byteSize;
    UInt32 alignment;
    TComponentStorageKind storageKind;
    TComponentFlags flags;
    GUCEF::vector< SComponentFieldDesc > fields;

    TComponentConstructFn constructFn;
    TComponentDestructFn destructFn;
    TComponentCopyFn copyFn;
    TComponentSerializeFn serializeFn;
    TComponentDeserializeFn deserializeFn;

    SComponentTypeDesc( void )
        : typeId( 0U )
        , name()
        , byteSize( 0U )
        , alignment( 8U )
        , storageKind( COMPONENTSTORAGE_SPARSE_POOL )
        , flags( COMPONENTFLAG_SERIALIZABLE )
        , fields()
        , constructFn( GUCEF_NULL )
        , destructFn( GUCEF_NULL )
        , copyFn( GUCEF_NULL )
        , serializeFn( GUCEF_NULL )
        , deserializeFn( GUCEF_NULL )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Static-safe schema registry mapping deterministic FNV-1a TComponentTypeId values
 *  to component storage, lifecycle callbacks, and field reflection metadata.
 */
class GUCEF_SCENE_PUBLIC_CPP CComponentRegistry
{
    public:

    static TComponentTypeId ComputeTypeId( const char* typeName );

    CComponentRegistry( void );
    ~CComponentRegistry();

    TSceneResult RegisterType( const SComponentTypeDesc& desc );
    bool         IsRegistered( TComponentTypeId typeId ) const;
    const SComponentTypeDesc* FindById( TComponentTypeId typeId ) const;
    const SComponentTypeDesc* FindByName( const char* typeName ) const;
    UInt32       GetRegisteredTypeCount( void ) const;
    const SComponentTypeDesc* GetTypeAt( UInt32 index ) const;
    void         Clear( void );

    /* Generic reflection read/write over CDataNode for prefabs, inspectors & scripting */
    bool ReadFieldToNode( TComponentTypeId typeId, const void* componentMem, const char* fieldName, CORE::CDataNode& outNode ) const;
    bool WriteFieldFromNode( TComponentTypeId typeId, void* componentMem, const char* fieldName, const CORE::CDataNode& inNode ) const;

    private:

    mutable MT::CMutex m_lock;
    GUCEF::vector< SComponentTypeDesc > m_types;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_CCOMPONENTSCHEMA_H ? */

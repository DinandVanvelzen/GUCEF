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

#ifndef GUCEF_SCENE_CSCEENCOMMANDBUFFER_H
#define GUCEF_SCENE_CSCEENCOMMANDBUFFER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_SCENE_SENTITYID_H
#include "gucefSCENE_SEntityId.h"
#define GUCEF_SCENE_SENTITYID_H
#endif /* GUCEF_SCENE_SENTITYID_H ? */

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
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

enum ESceneCommandType
{
    SCENECMD_DESTROY_ENTITY = 0 ,
    SCENECMD_SET_PARENT         ,
    SCENECMD_SET_LOCAL_POS      ,
    SCENECMD_SET_ACTIVE         ,
    SCENECMD_REMOVE_COMPONENT
};
typedef enum ESceneCommandType TSceneCommandType;

// GUCEF_STRUCT_JUSTIFIED: deferred structural/transform command queued for deterministic phase-boundary flush
struct SSceneCommand
{
    TSceneCommandType type;
    SEntityId entity;
    SEntityId targetParent;
    TComponentTypeId componentTypeId;
    Float64 pos[ 3 ];
    bool flag;
    CORE::CString text;

    SSceneCommand( void )
        : type( SCENECMD_DESTROY_ENTITY )
        , entity( SEntityId::Invalid() )
        , targetParent( SEntityId::Invalid() )
        , componentTypeId( 0U )
        , flag( false )
        , text()
    {
        pos[ 0 ] = pos[ 1 ] = pos[ 2 ] = 0.0;
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Deferred command buffer for safe structural mutations during tick phases.
 *  Flushed deterministically in FIFO order at SCENEPHASE_COMMAND_FLUSH_PRE.
 */
class GUCEF_SCENE_PUBLIC_CPP CSceneCommandBuffer
{
    public:

    CSceneCommandBuffer( void );
    ~CSceneCommandBuffer();

    void EnqueueDestroy( SEntityId entity );
    void EnqueueSetParent( SEntityId child, SEntityId parent, const CORE::CString& socketName = CORE::CString::Empty );
    void EnqueueSetLocalPosition( SEntityId entity, Float64 x, Float64 y, Float64 z );
    void EnqueueSetActive( SEntityId entity, bool active );
    void EnqueueRemoveComponent( SEntityId entity, TComponentTypeId componentTypeId );

    UInt32 GetCount( void ) const { return static_cast< UInt32 >( m_commands.size() ); }
    const SSceneCommand& GetAt( UInt32 index ) const { return m_commands[ index ]; }
    void Clear( void ) { m_commands.clear(); }

    private:

    GUCEF::vector< SSceneCommand > m_commands;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_CSCEENCOMMANDBUFFER_H ? */

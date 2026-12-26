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

#include "gucefSCENE_CSceneCommandBuffer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneCommandBuffer::CSceneCommandBuffer( void )
    : m_commands()
{
}

CSceneCommandBuffer::~CSceneCommandBuffer()
{
}

void
CSceneCommandBuffer::EnqueueDestroy( SEntityId entity )
{
    SSceneCommand cmd;
    cmd.type = SCENECMD_DESTROY_ENTITY;
    cmd.entity = entity;
    m_commands.push_back( cmd );
}

void
CSceneCommandBuffer::EnqueueSetParent( SEntityId child, SEntityId parent, const CORE::CString& socketName )
{
    SSceneCommand cmd;
    cmd.type = SCENECMD_SET_PARENT;
    cmd.entity = child;
    cmd.targetParent = parent;
    cmd.text = socketName;
    m_commands.push_back( cmd );
}

void
CSceneCommandBuffer::EnqueueSetLocalPosition( SEntityId entity, Float64 x, Float64 y, Float64 z )
{
    SSceneCommand cmd;
    cmd.type = SCENECMD_SET_LOCAL_POS;
    cmd.entity = entity;
    cmd.pos[ 0 ] = x;
    cmd.pos[ 1 ] = y;
    cmd.pos[ 2 ] = z;
    m_commands.push_back( cmd );
}

void
CSceneCommandBuffer::EnqueueSetActive( SEntityId entity, bool active )
{
    SSceneCommand cmd;
    cmd.type = SCENECMD_SET_ACTIVE;
    cmd.entity = entity;
    cmd.flag = active;
    m_commands.push_back( cmd );
}

void
CSceneCommandBuffer::EnqueueRemoveComponent( SEntityId entity, TComponentTypeId componentTypeId )
{
    SSceneCommand cmd;
    cmd.type = SCENECMD_REMOVE_COMPONENT;
    cmd.entity = entity;
    cmd.componentTypeId = componentTypeId;
    m_commands.push_back( cmd );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

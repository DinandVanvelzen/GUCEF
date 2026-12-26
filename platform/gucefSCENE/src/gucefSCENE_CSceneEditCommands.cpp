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

#include <stdlib.h>
#include <string.h>

#include "gucefSCENE_CSceneEditCommands.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSceneUndoRedoStack                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CSceneUndoRedoStack::CSceneUndoRedoStack( UInt32 maxHistory )
    : m_maxHistory( maxHistory )
    , m_undoStack()
    , m_redoStack()
{
}

CSceneUndoRedoStack::~CSceneUndoRedoStack()
{
    Clear();
}

bool
CSceneUndoRedoStack::ExecuteAndPush( CSceneWorld& world, ISceneEditCommand* cmd, bool allowMerge )
{
    if ( GUCEF_NULL == cmd )
        return false;

    if ( !cmd->Execute( world ) )
    {
        cmd->DestroySelf();
        return false;
    }

    for ( size_t i = 0U; i < m_redoStack.size(); ++i )
        m_redoStack[ i ]->DestroySelf();
    m_redoStack.clear();

    if ( allowMerge && !m_undoStack.empty() && m_undoStack.back()->TryMergeWith( *cmd ) )
    {
        cmd->DestroySelf();
        return true;
    }

    if ( m_maxHistory > 0U && m_undoStack.size() >= m_maxHistory )
    {
        m_undoStack.front()->DestroySelf();
        m_undoStack.erase( m_undoStack.begin() );
    }

    m_undoStack.push_back( cmd );
    return true;
}

bool
CSceneUndoRedoStack::Undo( CSceneWorld& world )
{
    if ( m_undoStack.empty() )
        return false;
    ISceneEditCommand* cmd = m_undoStack.back();
    m_undoStack.pop_back();
    const bool ok = cmd->Undo( world );
    m_redoStack.push_back( cmd );
    return ok;
}

bool
CSceneUndoRedoStack::Redo( CSceneWorld& world )
{
    if ( m_redoStack.empty() )
        return false;
    ISceneEditCommand* cmd = m_redoStack.back();
    m_redoStack.pop_back();
    const bool ok = cmd->Execute( world );
    m_undoStack.push_back( cmd );
    return ok;
}

void
CSceneUndoRedoStack::Clear( void )
{
    for ( size_t i = 0U; i < m_undoStack.size(); ++i )
        m_undoStack[ i ]->DestroySelf();
    m_undoStack.clear();

    for ( size_t i = 0U; i < m_redoStack.size(); ++i )
        m_redoStack[ i ]->DestroySelf();
    m_redoStack.clear();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSetTransformEditCommand                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

CSetTransformEditCommand::CSetTransformEditCommand( const SEntityGuid& targetGuid,
                                                    const CSceneWorld::TPos3& newPos,
                                                    const CSceneWorld::TQuat& newRot,
                                                    const CSceneWorld::TVec3& newScale )
    : m_targetGuid( targetGuid )
    , m_oldPos()
    , m_oldRot()
    , m_oldScale()
    , m_newPos( newPos )
    , m_newRot( newRot )
    , m_newScale( newScale )
    , m_capturedOld( false )
{
}

bool
CSetTransformEditCommand::Execute( CSceneWorld& world )
{
    const SEntityId id = world.FindEntityByGuid( m_targetGuid );
    if ( !id.IsValid() )
        return false;
    if ( !m_capturedOld )
    {
        const CSceneWorld::TTransformData& td = world.GetTransforms().GetTransform( id.index );
        m_oldPos = td.localPos;
        m_oldRot = td.localRot;
        m_oldScale = td.localScale;
        m_capturedOld = true;
    }
    world.SetLocalTransform( id, m_newPos, m_newRot, m_newScale );
    world.PropagateTransforms();
    return true;
}

bool
CSetTransformEditCommand::Undo( CSceneWorld& world )
{
    const SEntityId id = world.FindEntityByGuid( m_targetGuid );
    if ( !id.IsValid() || !m_capturedOld )
        return false;
    world.SetLocalTransform( id, m_oldPos, m_oldRot, m_oldScale );
    world.PropagateTransforms();
    return true;
}

bool
CSetTransformEditCommand::TryMergeWith( const ISceneEditCommand& next )
{
    if ( strcmp( next.GetCommandName(), GetCommandName() ) != 0 )
        return false;
    const CSetTransformEditCommand& other = static_cast< const CSetTransformEditCommand& >( next );
    if ( other.m_targetGuid != m_targetGuid )
        return false;
    m_newPos = other.m_newPos;
    m_newRot = other.m_newRot;
    m_newScale = other.m_newScale;
    return true;
}

void
CSetTransformEditCommand::DestroySelf( void )
{
    this->~CSetTransformEditCommand();
    free( this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CCreateEntityEditCommand                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

CCreateEntityEditCommand::CCreateEntityEditCommand( const SEntityGuid& guid, const CORE::CString& name )
    : m_guid( guid )
    , m_name( name )
{
}

bool
CCreateEntityEditCommand::Execute( CSceneWorld& world )
{
    if ( world.FindEntityByGuid( m_guid ).IsValid() )
        return false;
    const SEntityId id = world.CreateEntity( m_guid );
    world.ActivateEntity( id );
    if ( !m_name.IsNULLOrEmpty() )
    {
        SNameTagComponent* nt = world.AddOrGetComponent< SNameTagComponent >( id, "NameTag" );
        if ( GUCEF_NULL != nt )
            nt->name = m_name;
    }
    return true;
}

bool
CCreateEntityEditCommand::Undo( CSceneWorld& world )
{
    const SEntityId id = world.FindEntityByGuid( m_guid );
    if ( !id.IsValid() )
        return false;
    return SCENERESULT_SUCCESS == world.DestroyEntityImmediate( id );
}

void
CCreateEntityEditCommand::DestroySelf( void )
{
    this->~CCreateEntityEditCommand();
    free( this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CDestroyEntityEditCommand                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CDestroyEntityEditCommand::CDestroyEntityEditCommand( const SEntityGuid& guid )
    : m_guid( guid )
    , m_parentGuid()
    , m_savedPos()
    , m_savedRot()
    , m_savedScale()
    , m_savedName()
    , m_hadName( false )
    , m_captured( false )
{
}

bool
CDestroyEntityEditCommand::Execute( CSceneWorld& world )
{
    const SEntityId id = world.FindEntityByGuid( m_guid );
    if ( !id.IsValid() )
        return false;
    if ( !m_captured )
    {
        const SEntityId parent = world.GetParent( id );
        m_parentGuid = parent.IsValid() ? world.GetEntityGuid( parent ) : SEntityGuid::Invalid();
        const CSceneWorld::TTransformData& td = world.GetTransforms().GetTransform( id.index );
        m_savedPos = td.localPos;
        m_savedRot = td.localRot;
        m_savedScale = td.localScale;
        const SNameTagComponent* nt = world.GetComponent< SNameTagComponent >( id, "NameTag" );
        if ( GUCEF_NULL != nt )
        {
            m_savedName = nt->name;
            m_hadName = true;
        }
        m_captured = true;
    }
    return SCENERESULT_SUCCESS == world.DestroyEntityImmediate( id );
}

bool
CDestroyEntityEditCommand::Undo( CSceneWorld& world )
{
    if ( !m_captured )
        return false;
    const SEntityId id = world.CreateEntity( m_guid );
    world.ActivateEntity( id );
    world.SetLocalTransform( id, m_savedPos, m_savedRot, m_savedScale );
    if ( m_hadName )
    {
        SNameTagComponent* nt = world.AddOrGetComponent< SNameTagComponent >( id, "NameTag" );
        if ( GUCEF_NULL != nt )
            nt->name = m_savedName;
    }
    if ( m_parentGuid.IsValid() )
    {
        const SEntityId parent = world.FindEntityByGuid( m_parentGuid );
        if ( parent.IsValid() )
            world.SetParent( id, parent );
    }
    world.PropagateTransforms();
    return true;
}

void
CDestroyEntityEditCommand::DestroySelf( void )
{
    this->~CDestroyEntityEditCommand();
    free( this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CSetComponentFieldEditCommand                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

CSetComponentFieldEditCommand::CSetComponentFieldEditCommand( const SEntityGuid& guid,
                                                              const CORE::CString& componentType,
                                                              const CORE::CString& fieldName,
                                                              const CORE::CDataNode& newValueNode )
    : m_guid( guid )
    , m_componentType( componentType )
    , m_fieldName( fieldName )
    , m_oldValueNode( fieldName )
    , m_newValueNode( newValueNode )
    , m_capturedOld( false )
{
}

bool
CSetComponentFieldEditCommand::Execute( CSceneWorld& world )
{
    const SEntityId id = world.FindEntityByGuid( m_guid );
    if ( !id.IsValid() )
        return false;
    const TComponentTypeId tid = CComponentRegistry::ComputeTypeId( m_componentType.C_String() );
    void* mem = world.GetComponentRaw( id, tid );
    if ( GUCEF_NULL == mem )
        return false;
    if ( !m_capturedOld )
    {
        world.GetComponentRegistry().ReadFieldToNode( tid, mem, m_fieldName.C_String(), m_oldValueNode );
        m_capturedOld = true;
    }
    return world.GetComponentRegistry().WriteFieldFromNode( tid, mem, m_fieldName.C_String(), m_newValueNode );
}

bool
CSetComponentFieldEditCommand::Undo( CSceneWorld& world )
{
    const SEntityId id = world.FindEntityByGuid( m_guid );
    if ( !id.IsValid() || !m_capturedOld )
        return false;
    const TComponentTypeId tid = CComponentRegistry::ComputeTypeId( m_componentType.C_String() );
    void* mem = world.GetComponentRaw( id, tid );
    if ( GUCEF_NULL == mem )
        return false;
    return world.GetComponentRegistry().WriteFieldFromNode( tid, mem, m_fieldName.C_String(), m_oldValueNode );
}

void
CSetComponentFieldEditCommand::DestroySelf( void )
{
    this->~CSetComponentFieldEditCommand();
    free( this );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CScenePieController                                                //
//                                                                         //
//-------------------------------------------------------------------------*/

CScenePieController::CScenePieController( void )
    : m_isPlaying( false )
    , m_snapshot()
{
}

bool
CScenePieController::EnterPlayMode( CSceneWorld& world )
{
    if ( m_isPlaying )
        return false;
    if ( !CSceneSerializer::SaveWorldToBinary( world, m_snapshot ) )
        return false;
    m_isPlaying = true;
    return true;
}

bool
CScenePieController::ExitPlayMode( CSceneWorld& world )
{
    if ( !m_isPlaying )
        return false;
    const bool ok = CSceneSerializer::LoadWorldFromBinary( world, m_snapshot );
    m_isPlaying = false;
    m_snapshot.Clear();
    return ok;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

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

#ifndef GUCEF_SCENE_CSCENEEDITCOMMANDS_H
#define GUCEF_SCENE_CSCENEEDITCOMMANDS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#include "gucefSCENE_CPrefabAndSerialization.h"
#define GUCEF_SCENE_CPREFABANDSERIALIZATION_H
#endif /* GUCEF_SCENE_CPREFABANDSERIALIZATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SCENE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      INTERFACES                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Reversible scene edit command keyed by persistent SEntityGuid */
class GUCEF_SCENE_PUBLIC_CPP ISceneEditCommand
{
    public:

    virtual ~ISceneEditCommand() {}

    virtual const char* GetCommandName( void ) const = 0;
    virtual bool Execute( CSceneWorld& world ) = 0;
    virtual bool Undo( CSceneWorld& world ) = 0;
    virtual bool TryMergeWith( const ISceneEditCommand& next ) { (void) next; return false; }
    virtual void DestroySelf( void ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Undo/redo history stack supporting drag/scrub merging via TryMergeWith() */
class GUCEF_SCENE_PUBLIC_CPP CSceneUndoRedoStack
{
    public:

    explicit CSceneUndoRedoStack( UInt32 maxHistory = 128U );
    ~CSceneUndoRedoStack();

    /** Takes ownership of cmd (allocated via placement or heap) and executes it */
    bool ExecuteAndPush( CSceneWorld& world, ISceneEditCommand* cmd, bool allowMerge = true );
    bool Undo( CSceneWorld& world );
    bool Redo( CSceneWorld& world );

    UInt32 GetUndoCount( void ) const { return static_cast< UInt32 >( m_undoStack.size() ); }
    UInt32 GetRedoCount( void ) const { return static_cast< UInt32 >( m_redoStack.size() ); }
    void Clear( void );

    private:

    CSceneUndoRedoStack( const CSceneUndoRedoStack& src );
    CSceneUndoRedoStack& operator=( const CSceneUndoRedoStack& src );

    UInt32 m_maxHistory;
    GUCEF::vector< ISceneEditCommand* > m_undoStack;
    GUCEF::vector< ISceneEditCommand* > m_redoStack;
};

/*-------------------------------------------------------------------------*/

/** Merges consecutive transform drags targeting the same entity GUID */
class GUCEF_SCENE_PUBLIC_CPP CSetTransformEditCommand : public ISceneEditCommand
{
    public:

    CSetTransformEditCommand( const SEntityGuid& targetGuid,
                              const CSceneWorld::TPos3& newPos,
                              const CSceneWorld::TQuat& newRot,
                              const CSceneWorld::TVec3& newScale );

    virtual const char* GetCommandName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "SetTransform"; }
    virtual bool Execute( CSceneWorld& world ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Undo( CSceneWorld& world ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool TryMergeWith( const ISceneEditCommand& next ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void DestroySelf( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    SEntityGuid m_targetGuid;
    CSceneWorld::TPos3 m_oldPos;
    CSceneWorld::TQuat m_oldRot;
    CSceneWorld::TVec3 m_oldScale;
    CSceneWorld::TPos3 m_newPos;
    CSceneWorld::TQuat m_newRot;
    CSceneWorld::TVec3 m_newScale;
    bool m_capturedOld;
};

/*-------------------------------------------------------------------------*/

class GUCEF_SCENE_PUBLIC_CPP CCreateEntityEditCommand : public ISceneEditCommand
{
    public:

    explicit CCreateEntityEditCommand( const SEntityGuid& guid, const CORE::CString& name = CORE::CString::Empty );

    virtual const char* GetCommandName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "CreateEntity"; }
    virtual bool Execute( CSceneWorld& world ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Undo( CSceneWorld& world ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void DestroySelf( void ) GUCEF_VIRTUAL_OVERRIDE;

    SEntityGuid GetGuid( void ) const { return m_guid; }

    private:

    SEntityGuid m_guid;
    CORE::CString m_name;
};

/*-------------------------------------------------------------------------*/

class GUCEF_SCENE_PUBLIC_CPP CDestroyEntityEditCommand : public ISceneEditCommand
{
    public:

    explicit CDestroyEntityEditCommand( const SEntityGuid& guid );

    virtual const char* GetCommandName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "DestroyEntity"; }
    virtual bool Execute( CSceneWorld& world ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Undo( CSceneWorld& world ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void DestroySelf( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    SEntityGuid m_guid;
    SEntityGuid m_parentGuid;
    CSceneWorld::TPos3 m_savedPos;
    CSceneWorld::TQuat m_savedRot;
    CSceneWorld::TVec3 m_savedScale;
    CORE::CString m_savedName;
    bool m_hadName;
    bool m_captured;
};

/*-------------------------------------------------------------------------*/

class GUCEF_SCENE_PUBLIC_CPP CSetComponentFieldEditCommand : public ISceneEditCommand
{
    public:

    CSetComponentFieldEditCommand( const SEntityGuid& guid,
                                   const CORE::CString& componentType,
                                   const CORE::CString& fieldName,
                                   const CORE::CDataNode& newValueNode );

    virtual const char* GetCommandName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "SetComponentField"; }
    virtual bool Execute( CSceneWorld& world ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Undo( CSceneWorld& world ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void DestroySelf( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    SEntityGuid m_guid;
    CORE::CString m_componentType;
    CORE::CString m_fieldName;
    CORE::CDataNode m_oldValueNode;
    CORE::CDataNode m_newValueNode;
    bool m_capturedOld;
};

/*-------------------------------------------------------------------------*/

/** Play-In-Editor (PIE) controller cloning editor world to binary snapshot and restoring on stop */
class GUCEF_SCENE_PUBLIC_CPP CScenePieController
{
    public:

    CScenePieController( void );

    bool IsPlaying( void ) const { return m_isPlaying; }
    bool EnterPlayMode( CSceneWorld& world );
    bool ExitPlayMode( CSceneWorld& world );
    UInt32 GetSnapshotByteSize( void ) const { return m_snapshot.GetDataSize(); }

    private:

    bool m_isPlaying;
    CORE::CDynamicBuffer m_snapshot;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace SCENE */
} /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SCENE_CSCENEEDITCOMMANDS_H ? */

/*
 *  gucefVECTORGFX: the history of a scene document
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

#ifndef GUCEF_VECTORGFX_CSCENEUNDOSTACK_H
#define GUCEF_VECTORGFX_CSCENEUNDOSTACK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENEOPERATION_H
#include "gucefVECTORGFX_CSceneOperation.h"
#define GUCEF_VECTORGFX_CSCENEOPERATION_H
#endif /* GUCEF_VECTORGFX_CSCENEOPERATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSceneDocument;

/*-------------------------------------------------------------------------*/

/**
 *  The history of the local changes of a document. Undo applies the inverse of a change as a new operation; what others
 *  changed since stays. Not used for a document whose application has a history of its own (CIBoardUndoSource).
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneUndoStack
{
    public:

    /** The oldest step goes when there are more */
    static const UInt32 MaxSteps = 1000;

    CSceneUndoStack( void );

    ~CSceneUndoStack();

    /** An operation of the user as Apply() returned it */
    void Record( const CSceneOperation& applied );

    bool Undo( CSceneDocument& document );

    bool Redo( CSceneDocument& document );

    bool CanUndo( void ) const;

    bool CanRedo( void ) const;

    CORE::CString GetUndoLabel( void ) const;

    CORE::CString GetRedoLabel( void ) const;

    void Clear( void );

    private:

    CSceneUndoStack( const CSceneUndoStack& src );              /**< not implemented */
    CSceneUndoStack& operator=( const CSceneUndoStack& src );   /**< not implemented */

    TSceneOperationVector m_undo;
    TSceneOperationVector m_redo;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEUNDOSTACK_H ? */

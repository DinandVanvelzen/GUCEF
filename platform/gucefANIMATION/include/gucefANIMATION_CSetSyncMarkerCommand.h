/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CSETSYNCMARKERCOMMAND_H
#define GUCEF_ANIMATION_CSETSYNCMARKERCOMMAND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H
#include "gucefANIMATION_CIAnimationEditCommand.h"
#define GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H
#endif /* GUCEF_ANIMATION_CIANIMATIONEDITCOMMAND_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H
#include "gucefANIMATION_CAnimationClipEditor.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPEDITOR_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Adds, changes (moves) or deletes a sync marker of the clip. The sync markers stay ordered by time.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSetSyncMarkerCommand : public CIAnimationEditCommand
{
    public:

    /** Adds a sync marker */
    explicit CSetSyncMarkerCommand( const CAnimationClipEditor::SMarker& added );

    /** Replaces sync marker 'index' (in time order): a move, a rename, other values */
    CSetSyncMarkerCommand( UInt32 index, const CAnimationClipEditor::SMarker& replacement );

    /** Deletes sync marker 'index' (in time order) */
    explicit CSetSyncMarkerCommand( UInt32 index );

    virtual ~CSetSyncMarkerCommand() GUCEF_VIRTUAL_OVERRIDE;

    /** Refused for an index out of range and a negative or non-finite time */
    virtual bool Do( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Undo( CAnimationClipEditor& editor ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetDescription( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    enum EOperation
    {
        OPERATION_ADD = 0   ,
        OPERATION_REPLACE   ,
        OPERATION_DELETE
    };

    EOperation m_operation;
    UInt32 m_index;
    CAnimationClipEditor::SMarker m_value;
    bool m_done;
    CAnimationClipEditor::TMarkerVector m_before;
    Float32 m_changeFrom;
    Float32 m_changeTo;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSETSYNCMARKERCOMMAND_H ? */

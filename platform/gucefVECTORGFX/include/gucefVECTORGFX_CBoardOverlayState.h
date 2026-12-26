/*
 *  gucefVECTORGFX: the live state that a board shows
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

#ifndef GUCEF_VECTORGFX_CBOARDOVERLAYSTATE_H
#define GUCEF_VECTORGFX_CBOARDOVERLAYSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDMARK_H
#include "gucefVECTORGFX_CBoardMark.h"
#define GUCEF_VECTORGFX_CBOARDMARK_H
#endif /* GUCEF_VECTORGFX_CBOARDMARK_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTSTATE_H
#include "gucefVECTORGFX_CBoardElementState.h"
#define GUCEF_VECTORGFX_CBOARDELEMENTSTATE_H
#endif /* GUCEF_VECTORGFX_CBOARDELEMENTSTATE_H ? */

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

typedef GUCEF::map< UInt64, CBoardElementState > TBoardElementStateMap;

/**
 *  The live states and marks above a document. SetState() can be called from any thread and at any rate; Apply() takes
 *  what was collected, once per frame, on the thread of the view. The document never changes.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardOverlayState
{
    public:

    CBoardOverlayState( void );

    ~CBoardOverlayState();

    void SetState( const CBoardElementState& state );

    void ClearStates( void );

    /** The number of elements whose state is another one than before */
    UInt32 Apply( GUCEF::vector< UInt64 >& changedElementIds );

    /** Of the applied states */
    const CBoardElementState* FindState( UInt64 elementId ) const;

    void SetMarks( const TBoardMarkVector& marks );

    const TBoardMarkVector& GetMarks( void ) const;

    /** Rises when Apply() or SetMarks() changed something */
    UInt64 GetRevision( void ) const;

    /** Whether states wait for Apply() */
    bool HasPending( void ) const;

    /** Whether a state with progress, or one that fades, is shown at the time */
    bool IsFading( UInt64 timeInMs ) const;

    /** 1 at the time of the activity, 0 after FadeTimeInMs */
    static Float32 GetActivity( const CBoardElementState& state, UInt64 timeInMs );

    static const UInt32 FadeTimeInMs = 1500;

    private:

    CBoardOverlayState( const CBoardOverlayState& src );              /**< not implemented */
    CBoardOverlayState& operator=( const CBoardOverlayState& src );   /**< not implemented */

    mutable MT::CMutex m_lock;
    TBoardElementStateMap m_pending;
    TBoardElementStateMap m_states;
    TBoardMarkVector m_marks;
    bool m_clearPending;
    UInt64 m_newestActivity;
    UInt64 m_revision;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDOVERLAYSTATE_H ? */

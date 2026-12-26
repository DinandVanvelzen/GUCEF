/*
 *  gucefVECTORGFX: the live state of an element of a board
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

#ifndef GUCEF_VECTORGFX_CBOARDELEMENTSTATE_H
#define GUCEF_VECTORGFX_CBOARDELEMENTSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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

/** the live state of an element of a board */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardElementState
{
    public:

    CBoardElementState( void );

    UInt64 GetElementId( void ) const { return m_elementId; }
    void SetElementId( UInt64 value ) { m_elementId = value; }

    /** Of a CBoardStateType, empty for none */
    const CORE::CString& GetStateId( void ) const { return m_stateId; }
    void SetStateId( const CORE::CString& value ) { m_stateId = value; }

    const CORE::CString& GetText( void ) const { return m_text; }
    void SetText( const CORE::CString& value ) { m_text = value; }

    /** 0 to 1, below 0 for none */
    Float32 GetProgress( void ) const { return m_progress; }
    void SetProgress( Float32 value ) { m_progress = value; }

    /** Of the last activity, for the fading: CTimestamp::NowUTCTime().ToMillisecondsSinceEpoch(); 0 for none */
    UInt64 GetActivityTimeInMs( void ) const { return m_activityTimeInMs; }
    void SetActivityTimeInMs( UInt64 value ) { m_activityTimeInMs = value; }

    bool IsActiveConnection( void ) const { return m_isActiveConnection; }
    void SetIsActiveConnection( bool value ) { m_isActiveConnection = value; }

    /** The direction of an active connection */
    bool IsReversed( void ) const { return m_isReversed; }
    void SetIsReversed( bool value ) { m_isReversed = value; }

    private:

    UInt64 m_elementId;
    CORE::CString m_stateId;
    CORE::CString m_text;
    Float32 m_progress;
    UInt64 m_activityTimeInMs;
    bool m_isActiveConnection;
    bool m_isReversed;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CBoardElementState > TBoardElementStateVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDELEMENTSTATE_H ? */

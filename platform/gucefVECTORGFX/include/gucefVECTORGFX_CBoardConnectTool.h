/*
 *  gucefVECTORGFX: makes connections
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTTOOL_H
#define GUCEF_VECTORGFX_CBOARDCONNECTTOOL_H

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

#ifndef GUCEF_VECTORGFX_CIBOARDTOOL_H
#include "gucefVECTORGFX_CIBoardTool.h"
#define GUCEF_VECTORGFX_CIBOARDTOOL_H
#endif /* GUCEF_VECTORGFX_CIBOARDTOOL_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#include "gucefVECTORGFX_CBoardConnectorEnd.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOREND_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDPLACE_H
#include "gucefVECTORGFX_CBoardPlace.h"
#define GUCEF_VECTORGFX_CBOARDPLACE_H
#endif /* GUCEF_VECTORGFX_CBOARDPLACE_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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

class CBoardController;
class CBoardInputEvent;

/*-------------------------------------------------------------------------*/

/** Drags a connection from a port, shows the allowed targets, and offers fitting nodes for a drop on empty space. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardConnectTool : public CIBoardTool
{
    public:

    static const CORE::CString ToolId;

    CBoardConnectTool( void );

    virtual ~CBoardConnectTool() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetId( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool OnEvent( CBoardController& controller, const CBoardInputEvent& event ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsBusy( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnDeactivate( CBoardController& controller ) GUCEF_VIRTUAL_OVERRIDE;

    /** The connection runs from the end, or changes an end of the connector, by keyboard: arrows choose, Enter connects */
    bool StartKeyboard( CBoardController& controller, UInt64 elementId );

    /** The end that Enter connects to; false when the pointer leads */
    bool GetChosenEnd( CBoardConnectorEnd& end ) const;

    private:

    bool Start( CBoardController& controller, const CBoardConnectorEnd& fixedEnd, bool fixedIsSource, UInt64 connectorId );
    void Show( CBoardController& controller, const CBoardConnectorEnd& freeEnd );
    bool FindAllowed( const CBoardController& controller, const CBoardPlace& place, CBoardConnectorEnd& end ) const;
    void Finish( CBoardController& controller, const CBoardConnectorEnd& freeEnd );
    void Reset( CBoardController& controller );

    bool m_isActive;
    bool m_byKeyboard;
    CBoardConnectorEnd m_fixedEnd;
    bool m_fixedIsSource;
    UInt64 m_connectorId;                           /**< of a connector that changes, 0 for a new one */
    GUCEF::vector< CBoardConnectorEnd > m_allowed;
    size_t m_chosen;
    GUCEF::vector< CBoardConnectorEnd > m_starts;   /**< the outputs to choose from by keyboard */
    size_t m_start;

    CBoardConnectTool( const CBoardConnectTool& src );              /**< not implemented */
    CBoardConnectTool& operator=( const CBoardConnectTool& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDCONNECTTOOL_H ? */

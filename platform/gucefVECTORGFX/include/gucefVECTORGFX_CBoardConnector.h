/*
 *  gucefVECTORGFX: a connection of a board as it is read from its element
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOR_H
#define GUCEF_VECTORGFX_CBOARDCONNECTOR_H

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

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#include "gucefVECTORGFX_CSceneElement.h"
#define GUCEF_VECTORGFX_CSCENEELEMENT_H
#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#include "gucefVECTORGFX_CBoardConnectorEnd.h"
#define GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOREND_H ? */

#ifndef GUCEF_VECTORGFX_ESCENETYPES_H
#include "gucefVECTORGFX_ESceneTypes.h"
#define GUCEF_VECTORGFX_ESCENETYPES_H
#endif /* GUCEF_VECTORGFX_ESCENETYPES_H ? */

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

/** Reads the element of a connector: its ends, its order and its style. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardConnector
{
    public:

    CBoardConnector( void );

    UInt64 GetId( void ) const { return m_id; }
    void SetId( UInt64 value ) { m_id = value; }

    const CBoardConnectorEnd& GetSource( void ) const { return m_source; }
    CBoardConnectorEnd& GetSource( void ) { return m_source; }
    void SetSource( const CBoardConnectorEnd& value ) { m_source = value; }

    const CBoardConnectorEnd& GetTarget( void ) const { return m_target; }
    CBoardConnectorEnd& GetTarget( void ) { return m_target; }
    void SetTarget( const CBoardConnectorEnd& value ) { m_target = value; }

    /** Among the connections of an ordered output port */
    const CORE::CString& GetOrder( void ) const { return m_order; }
    void SetOrder( const CORE::CString& value ) { m_order = value; }

    TBoardRouteStyle GetRouteStyle( void ) const { return m_routeStyle; }
    void SetRouteStyle( TBoardRouteStyle value ) { m_routeStyle = value; }

    const CORE::CString& GetLabel( void ) const { return m_label; }
    void SetLabel( const CORE::CString& value ) { m_label = value; }

    /** False for an element that is no connector */
    static bool FromElement( const CSceneElement& element, CBoardConnector& connector );

    static CSceneElement MakeElement( UInt64 id, const CBoardConnectorEnd& source, const CBoardConnectorEnd& target, const CORE::CString& order );

    private:

    UInt64 m_id;
    CBoardConnectorEnd m_source;
    CBoardConnectorEnd m_target;
    CORE::CString m_order;
    TBoardRouteStyle m_routeStyle;
    CORE::CString m_label;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CBoardConnector > TBoardConnectorVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOR_H ? */

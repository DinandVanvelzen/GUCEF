/*
 *  gucefVECTORGFX: an end of a connector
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTOREND_H
#define GUCEF_VECTORGFX_CBOARDCONNECTOREND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

#ifndef GUCEF_VECTORGFX_CSCENEVALUE_H
#include "gucefVECTORGFX_CSceneValue.h"
#define GUCEF_VECTORGFX_CSCENEVALUE_H
#endif /* GUCEF_VECTORGFX_CSCENEVALUE_H ? */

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

/** An end of a connector: a port of an element, a side of an element, or a free point. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardConnectorEnd
{
    public:

    CBoardConnectorEnd( void );

    /** 0 for a free point */
    UInt64 GetElementId( void ) const { return m_elementId; }
    void SetElementId( UInt64 value ) { m_elementId = value; }

    /** Empty for a side */
    const CORE::CString& GetPortId( void ) const { return m_portId; }
    CORE::CString& GetPortId( void ) { return m_portId; }
    void SetPortId( const CORE::CString& value ) { m_portId = value; }

    TBoardSide GetSide( void ) const { return m_side; }
    void SetSide( TBoardSide value ) { m_side = value; }

    /** Of a free point */
    Float64 GetX( void ) const { return m_x; }
    void SetX( Float64 value ) { m_x = value; }

    Float64 GetY( void ) const { return m_y; }
    void SetY( Float64 value ) { m_y = value; }

    static CBoardConnectorEnd AtPort( UInt64 elementId, const CORE::CString& portId );

    static CBoardConnectorEnd AtPoint( Float64 x, Float64 y );

    bool operator==( const CBoardConnectorEnd& other ) const;

    CSceneValue ToValue( void ) const;

    static bool FromValue( const CSceneValue* value, CBoardConnectorEnd& end );

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    UInt64 m_elementId;
    CORE::CString m_portId;
    TBoardSide m_side;
    Float64 m_x;
    Float64 m_y;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDCONNECTOREND_H ? */

/*
 *  gucefVECTORGFX: a port or an attachment of a measured element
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

#ifndef GUCEF_VECTORGFX_CBOARDMEASUREDPART_H
#define GUCEF_VECTORGFX_CBOARDMEASUREDPART_H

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

#ifndef GUCEF_VECTORGFX_ESCENETYPES_H
#include "gucefVECTORGFX_ESceneTypes.h"
#define GUCEF_VECTORGFX_ESCENETYPES_H
#endif /* GUCEF_VECTORGFX_ESCENETYPES_H ? */

#ifndef GUCEF_VECTORGFX_CSCENERECT_H
#include "gucefVECTORGFX_CSceneRect.h"
#define GUCEF_VECTORGFX_CSCENERECT_H
#endif /* GUCEF_VECTORGFX_CSCENERECT_H ? */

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

/** a port or an attachment of a measured element */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardMeasuredPart
{
    public:

    CBoardMeasuredPart( void );

    /** The attachment, or the element of the port */
    UInt64 GetElementId( void ) const { return m_elementId; }
    void SetElementId( UInt64 value ) { m_elementId = value; }

    /** Empty for an attachment */
    const CORE::CString& GetPortId( void ) const { return m_portId; }
    void SetPortId( const CORE::CString& value ) { m_portId = value; }

    const CORE::CString& GetZoneId( void ) const { return m_zoneId; }
    void SetZoneId( const CORE::CString& value ) { m_zoneId = value; }

    TBoardSide GetSide( void ) const { return m_side; }
    void SetSide( TBoardSide value ) { m_side = value; }

    /** Relative to the element; for a port of no size, its middle */
    const CSceneRect& GetRect( void ) const { return m_rect; }
    CSceneRect& GetRect( void ) { return m_rect; }
    void SetRect( const CSceneRect& value ) { m_rect = value; }

    private:

    UInt64 m_elementId;
    CORE::CString m_portId;
    CORE::CString m_zoneId;
    TBoardSide m_side;
    CSceneRect m_rect;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CBoardMeasuredPart > TBoardMeasuredPartVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDMEASUREDPART_H ? */

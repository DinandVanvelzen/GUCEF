/*
 *  gucefVECTORGFX: a place on a board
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

#ifndef GUCEF_VECTORGFX_CBOARDPLACE_H
#define GUCEF_VECTORGFX_CBOARDPLACE_H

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

/** What is at a point of a board: for the tools, for drops and for the marks and badges that report a click. */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardPlace
{
    public:

    CBoardPlace( void );

    TBoardPlaceKind GetKind( void ) const { return m_kind; }
    void SetKind( TBoardPlaceKind value ) { m_kind = value; }

    /** The node, attachment or connector */
    UInt64 GetElementId( void ) const { return m_elementId; }
    void SetElementId( UInt64 value ) { m_elementId = value; }

    const CORE::CString& GetPortId( void ) const { return m_portId; }
    void SetPortId( const CORE::CString& value ) { m_portId = value; }

    const CORE::CString& GetZoneId( void ) const { return m_zoneId; }
    void SetZoneId( const CORE::CString& value ) { m_zoneId = value; }

    UInt32 GetZoneIndex( void ) const { return m_zoneIndex; }
    void SetZoneIndex( UInt32 value ) { m_zoneIndex = value; }

    /** Of an end of a connector */
    bool IsSourceEnd( void ) const { return m_isSourceEnd; }
    void SetIsSourceEnd( bool value ) { m_isSourceEnd = value; }

    /** Of a mark */
    const CORE::CString& GetMarkType( void ) const { return m_markType; }
    void SetMarkType( const CORE::CString& value ) { m_markType = value; }

    /** In the scene */
    Float64 GetX( void ) const { return m_x; }
    void SetX( Float64 value ) { m_x = value; }

    Float64 GetY( void ) const { return m_y; }
    void SetY( Float64 value ) { m_y = value; }

    private:

    TBoardPlaceKind m_kind;
    UInt64 m_elementId;
    CORE::CString m_portId;
    CORE::CString m_zoneId;
    UInt32 m_zoneIndex;
    bool m_isSourceEnd;
    CORE::CString m_markType;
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

#endif /* GUCEF_VECTORGFX_CBOARDPLACE_H ? */

/*
 *  gucefVECTORGFX: a port of a type of nodes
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

#ifndef GUCEF_VECTORGFX_CBOARDPORT_H
#define GUCEF_VECTORGFX_CBOARDPORT_H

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

/** a port of a type of nodes */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardPort
{
    public:

    CBoardPort( void );

    /** Unique in the node, stable */
    const CORE::CString& GetId( void ) const { return m_id; }
    void SetId( const CORE::CString& value ) { m_id = value; }

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    TBoardDirection GetDirection( void ) const { return m_direction; }
    void SetDirection( TBoardDirection value ) { m_direction = value; }

    /** Of a CBoardPortType */
    const CORE::CString& GetTypeId( void ) const { return m_typeId; }
    void SetTypeId( const CORE::CString& value ) { m_typeId = value; }

    TBoardSide GetSideSetting( void ) const { return m_side; }
    void SetSideSetting( TBoardSide value ) { m_side = value; }

    /** The most connections, 0 for no limit */
    UInt32 GetCapacity( void ) const { return m_capacity; }
    void SetCapacity( UInt32 value ) { m_capacity = value; }

    bool IsRequired( void ) const { return m_required; }
    void SetIsRequired( bool value ) { m_required = value; }

    /** Of a port that belongs to an attachment: its zone; empty for the node */
    const CORE::CString& GetZoneId( void ) const { return m_zoneId; }
    void SetZoneId( const CORE::CString& value ) { m_zoneId = value; }

    /** The port exists as long as this property says so, empty for always */
    const CORE::CString& GetFromProperty( void ) const { return m_fromProperty; }
    void SetFromProperty( const CORE::CString& value ) { m_fromProperty = value; }

    const CORE::CString& GetTooltip( void ) const { return m_tooltip; }
    void SetTooltip( const CORE::CString& value ) { m_tooltip = value; }

    /** The side, with that of the direction for "auto": left for an input, right for an output */
    EBoardSide GetSide( void ) const;

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_id;
    CORE::CString m_name;
    TBoardDirection m_direction;
    CORE::CString m_typeId;
    TBoardSide m_side;
    UInt32 m_capacity;
    bool m_required;
    CORE::CString m_zoneId;
    CORE::CString m_fromProperty;
    CORE::CString m_tooltip;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CBoardPort > TBoardPortVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDPORT_H ? */

/*
 *  gucefVECTORGFX: a live state of an element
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

#ifndef GUCEF_VECTORGFX_CBOARDSTATETYPE_H
#define GUCEF_VECTORGFX_CBOARDSTATETYPE_H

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

/** a live state of an element */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardStateType
{
    public:

    CBoardStateType( void );

    const CORE::CString& GetId( void ) const { return m_id; }
    void SetId( const CORE::CString& value ) { m_id = value; }

    /** The word that is shown */
    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    const CORE::CString& GetSymbol( void ) const { return m_symbol; }
    void SetSymbol( const CORE::CString& value ) { m_symbol = value; }

    const CORE::CString& GetColour( void ) const { return m_colour; }
    void SetColour( const CORE::CString& value ) { m_colour = value; }

    /** Of the states under a folded node the highest is shown */
    UInt32 GetPriority( void ) const { return m_priority; }
    void SetPriority( UInt32 value ) { m_priority = value; }

    /** "follow" keeps such an element in view */
    bool IsActive( void ) const { return m_isActive; }
    void SetIsActive( bool value ) { m_isActive = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_id;
    CORE::CString m_name;
    CORE::CString m_symbol;
    CORE::CString m_colour;
    UInt32 m_priority;
    bool m_isActive;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CBoardStateType > TBoardStateTypeVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDSTATETYPE_H ? */

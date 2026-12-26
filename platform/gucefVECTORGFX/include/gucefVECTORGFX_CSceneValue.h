/*
 *  gucefVECTORGFX: a value of a property of an element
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

#ifndef GUCEF_VECTORGFX_CSCENEVALUE_H
#define GUCEF_VECTORGFX_CSCENEVALUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

/** a value of a property of an element */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneValue
{
    public:

    CSceneValue( void );

    ~CSceneValue();

    static CSceneValue FromBoolean( bool value );

    static CSceneValue FromNumber( Float64 value );

    static CSceneValue FromText( const CORE::CString& value );

    static CSceneValue FromPair( Float64 x, Float64 y );

    static CSceneValue FromNode( const CORE::CDataNode& value );

    ESceneValueType GetType( void ) const;

    bool GetBoolean( bool defaultValue = false ) const;

    Float64 GetNumber( Float64 defaultValue = 0.0 ) const;

    /** Empty for a value that is no text */
    CORE::CString GetText( void ) const;

    bool GetPair( Float64& x, Float64& y ) const;

    const CORE::CDataNode* GetNode( void ) const;

    /** "true", "1.5" or "1.5 -2" with the shortest numbers that read back the same, or the text; empty for a node */
    CORE::CString ToText( void ) const;

    /** Reads what ToText() gave for a value of the type; false, with nothing changed, for a text that is no such value */
    static bool Parse( ESceneValueType type, const CORE::CString& text, CSceneValue& value );

    /** Numbers have to be finite */
    bool IsValid( void ) const;

    bool operator==( const CSceneValue& other ) const;

    bool operator!=( const CSceneValue& other ) const;

    private:

    TSceneValueType m_type;
    bool m_boolean;
    Float64 m_x;
    Float64 m_y;
    CORE::CString m_text;
    GUCEF::vector< CORE::CDataNode > m_node;   /**< empty or one */
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CSceneValue > TSceneValueVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEVALUE_H ? */

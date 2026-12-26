/*
 *  gucefVECTORGFX: an element of a scene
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

#ifndef GUCEF_VECTORGFX_CSCENEELEMENT_H
#define GUCEF_VECTORGFX_CSCENEELEMENT_H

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

#ifndef GUCEF_VECTORGFX_CSCENEVALUE_H
#include "gucefVECTORGFX_CSceneValue.h"
#define GUCEF_VECTORGFX_CSCENEVALUE_H
#endif /* GUCEF_VECTORGFX_CSCENEVALUE_H ? */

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

typedef GUCEF::map< CORE::CString, CSceneValue > TScenePropertyMap;

/** An element of a scene. It changes only by operations of its document. An element of a type that is not registered is kept with all of its properties. */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneElement
{
    public:

    explicit CSceneElement( UInt64 id = 0, const CORE::CString& typeId = CORE::CString::Empty );

    /** The properties of another element under an id and a type of its own */
    CSceneElement( UInt64 id, const CSceneElement& src );

    ~CSceneElement();

    UInt64 GetId( void ) const;

    const CORE::CString& GetTypeId( void ) const;

    void SetTypeId( const CORE::CString& typeId );

    UInt32 GetTypeVersion( void ) const;

    void SetTypeVersion( UInt32 version );

    /** 0 at the top */
    UInt64 GetParentId( void ) const;

    const CORE::CString& GetOrder( void ) const;

    const CSceneValue* FindProperty( const CORE::CString& name ) const;

    const TScenePropertyMap& GetProperties( void ) const;

    /**
     *  For the document and for elements that are not in one yet; a value of the type none removes the property. The parent
     *  and the order follow their properties
     */
    void SetProperty( const CORE::CString& name, const CSceneValue& value );

    bool GetPosition( Float64& x, Float64& y ) const;

    private:

    UInt64 m_id;
    CORE::CString m_typeId;
    UInt32 m_typeVersion;
    UInt64 m_parentId;
    CORE::CString m_order;
    TScenePropertyMap m_properties;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CSceneElement > TSceneElementVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEELEMENT_H ? */

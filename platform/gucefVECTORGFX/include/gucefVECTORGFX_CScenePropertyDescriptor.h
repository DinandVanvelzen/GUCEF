/*
 *  gucefVECTORGFX: describes a property of a type of elements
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

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTYDESCRIPTOR_H
#define GUCEF_VECTORGFX_CSCENEPROPERTYDESCRIPTOR_H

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

/** describes a property of a type of elements */
class GUCEF_VECTORGFX_PUBLIC_CPP CScenePropertyDescriptor
{
    public:

    CScenePropertyDescriptor( void );

    const CORE::CString& GetName( void ) const { return m_name; }
    void SetName( const CORE::CString& value ) { m_name = value; }

    const CORE::CString& GetDisplayName( void ) const { return m_displayName; }
    void SetDisplayName( const CORE::CString& value ) { m_displayName = value; }

    const CORE::CString& GetDescription( void ) const { return m_description; }
    void SetDescription( const CORE::CString& value ) { m_description = value; }

    TSceneValueType GetType( void ) const { return m_type; }
    void SetType( TSceneValueType value ) { m_type = value; }

    const CSceneValue& GetDefaultValue( void ) const { return m_defaultValue; }
    void SetDefaultValue( const CSceneValue& value ) { m_defaultValue = value; }

    /** A hint for an editor: "enum", "colour", "slider", "multiline"; empty for that of the type */
    const CORE::CString& GetEditor( void ) const { return m_editor; }
    void SetEditor( const CORE::CString& value ) { m_editor = value; }

    const CORE::CString::StringVector& GetChoices( void ) const { return m_choices; }
    CORE::CString::StringVector& GetChoices( void ) { return m_choices; }

    Float64 GetMinimum( void ) const { return m_minimum; }
    void SetMinimum( Float64 value ) { m_minimum = value; }

    /** Not above the minimum: no limits */
    Float64 GetMaximum( void ) const { return m_maximum; }
    void SetMaximum( Float64 value ) { m_maximum = value; }

    bool IsReadOnly( void ) const { return m_readOnly; }
    void SetIsReadOnly( bool value ) { m_readOnly = value; }

    /** The element is measured again when the property changes */
    bool ChangesSize( void ) const { return m_changesSize; }
    void SetChangesSize( bool value ) { m_changesSize = value; }

    bool ChangesPorts( void ) const { return m_changesPorts; }
    void SetChangesPorts( bool value ) { m_changesPorts = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_name;
    CORE::CString m_displayName;
    CORE::CString m_description;
    TSceneValueType m_type;
    CSceneValue m_defaultValue;
    CORE::CString m_editor;
    CORE::CString::StringVector m_choices;
    Float64 m_minimum;
    Float64 m_maximum;
    bool m_readOnly;
    bool m_changesSize;
    bool m_changesPorts;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CScenePropertyDescriptor > TScenePropertyDescriptorVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEPROPERTYDESCRIPTOR_H ? */

/*
 *  assetpluginMAYA: CMayaAttribute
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAATTRIBUTE_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAATTRIBUTE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#include "assetpluginMAYA_macros.h"
#define GUCEF_ASSETPLUGIN_MAYA_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The value of one attribute of a node, as a scene file states it: the type given with the value ("double3", "string",
 *  "polyFaces", ... or empty), numbers (stored per element, 'components' numbers each), strings, and the text of the types whose
 *  content is a command language of its own (the faces of a mesh). An attribute that is an array (".vt[0:7]") is one value with
 *  an element for every index; the elements that no command set are zero.
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaAttribute
{
    public:

    CMayaAttribute( void );

    ~CMayaAttribute();

    const CORE::CString& GetType( void ) const;

    void SetType( const CORE::CString& type );

    /** The number of numbers of one element */
    UInt32 GetComponentCount( void ) const;

    /** The number of elements: the highest index that was set, plus one */
    UInt32 GetElementCount( void ) const;

    /** Stores 'count' elements of 'components' numbers, from the element 'first' on */
    void SetNumbers( UInt32 first, UInt32 count, UInt32 components, const GUCEF::vector< Float64 >& numbers );

    /** The number at the component of an element; 'fallback' when the element or the component does not exist */
    Float64 GetNumber( UInt32 element, UInt32 component, Float64 fallback ) const;

    const GUCEF::vector< Float64 >& GetNumbers( void ) const;

    void SetStrings( const CORE::CString::StringVector& strings );

    const CORE::CString::StringVector& GetStrings( void ) const;

    /** The text of the value for the types that are a language of their own; one entry per token */
    void SetTokens( const CORE::CString::StringVector& tokens );

    const CORE::CString::StringVector& GetTokens( void ) const;

    private:

    CORE::CString m_type;
    UInt32 m_components;
    UInt32 m_elements;
    GUCEF::vector< Float64 > m_numbers;
    CORE::CString::StringVector m_strings;
    CORE::CString::StringVector m_tokens;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAATTRIBUTE_H ? */

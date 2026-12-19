/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDPATH_H
#define GUCEF_ASSETPLUGIN_USD_CUSDPATH_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The address of a spec in a layer: "/" is the pseudo root (layer metadata), "/World/Mesh" a prim, "/World/Mesh.points"
 *  a property, "/World{shape=round}Child" a prim below a variant selection, "/World{shape=round}" a variant and
 *  "/World{shape=}" a variant set, "/World.rel[/Target]" a relationship target. The path is kept as its text.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdPath
{
    public:

    CUsdPath( void );

    CUsdPath( const CORE::CString& text );

    CUsdPath( const char* text );

    static CUsdPath AbsoluteRoot( void );

    const CORE::CString& GetText( void ) const;

    bool IsEmpty( void ) const;

    bool IsAbsoluteRoot( void ) const;

    /** True when the last element is a property or a target of a relationship */
    bool IsPropertyPath( void ) const;

    /** True when the path names a prim (also below variant selections) */
    bool IsPrimPath( void ) const;

    /** The path of a child prim: "/a" and "b" give "/a/b" */
    CUsdPath AppendChild( const CORE::CString& primName ) const;

    /** The path of a property: "/a" and "p" give "/a.p" */
    CUsdPath AppendProperty( const CORE::CString& propertyName ) const;

    /**
     *  The path with one element token appended as a crate file stores them: "{set=name}" a variant selection and
     *  "[/target]" a relationship target are appended as they are, any other token is a prim name
     */
    CUsdPath AppendElementToken( const CORE::CString& token ) const;

    /** The path without its last element; empty for the root and for an empty path */
    CUsdPath GetParentPath( void ) const;

    /** The last element: the name of a prim or a property, the selection of a variant */
    CORE::CString GetName( void ) const;

    bool operator==( const CUsdPath& other ) const;

    bool operator!=( const CUsdPath& other ) const;

    bool operator<( const CUsdPath& other ) const;

    private:

    CORE::CString m_text;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDPATH_H ? */

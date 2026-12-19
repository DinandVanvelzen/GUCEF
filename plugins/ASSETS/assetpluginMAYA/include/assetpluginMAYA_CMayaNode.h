/*
 *  assetpluginMAYA: CMayaNode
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#define GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYAATTRIBUTE_H
#include "assetpluginMAYA_CMayaAttribute.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYAATTRIBUTE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYAATTRIBUTE_H ? */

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
 *  A node of a Maya scene: its type ("transform", "mesh", "lambert", ...), its name, the name of its parent for the nodes of
 *  the hierarchy, and its attributes by key. The key of an attribute is its short name, with the indices of the segments but
 *  the last: "t", "uvst[0].uvsp", "wl[3].w".
 */
class GUCEF_ASSETPLUGIN_MAYA_EXPORT_CPP CMayaNode
{
    public:

    typedef GUCEF::map< CORE::CString, CMayaAttribute > TAttributeMap;

    CMayaNode( void );

    CMayaNode( const CORE::CString& type, const CORE::CString& name, const CORE::CString& parent );

    ~CMayaNode();

    const CORE::CString& GetType( void ) const;

    void SetType( const CORE::CString& type );

    const CORE::CString& GetName( void ) const;

    void SetName( const CORE::CString& name );

    /** The name of the parent as the scene file gives it, empty for a node without one */
    const CORE::CString& GetParentName( void ) const;

    void SetParentName( const CORE::CString& parent );

    /** The name with the names of its parents, "|group1|pCube1" */
    const CORE::CString& GetPath( void ) const;

    void SetPath( const CORE::CString& path );

    const TAttributeMap& GetAttributes( void ) const;

    /** Whether the file marks the node as shared: the nodes that every scene has, such as the start up cameras */
    bool IsShared( void ) const;

    void SetShared( bool shared );

    /** The attribute of the key; created when it has none */
    CMayaAttribute& GetOrAddAttribute( const CORE::CString& key );

    const CMayaAttribute* FindAttribute( const CORE::CString& key ) const;

    /** The first number of the attribute, or the fallback */
    Float64 GetNumber( const CORE::CString& key, Float64 fallback ) const;

    /** The numbers of an element of the attribute into 'out'; false when the attribute has no such element */
    bool GetVector( const CORE::CString& key, UInt32 element, UInt32 count, Float64* out ) const;

    CORE::CString GetString( const CORE::CString& key, const CORE::CString& fallback ) const;

    bool GetBool( const CORE::CString& key, bool fallback ) const;

    private:

    CORE::CString m_type;
    CORE::CString m_name;
    CORE::CString m_parent;
    CORE::CString m_path;
    bool m_shared;
    TAttributeMap m_attributes;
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

#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H ? */

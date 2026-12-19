/*
 *  assetpluginUNITY: a UI component of a node of a scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H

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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#include "assetpluginUNITY_CUnityReference.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H
#include "assetpluginUNITY_CUnityUiScriptTable.h"
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUISCRIPTTABLE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A UI component of a node as the importer of prefabs and scenes kept it in the extras of the node ("components"): the kind it
 *  was told as, the file ID of its document and its properties, the mapping of the YAML document with the references to assets
 *  of the package given as paths. The properties belong to the scene that was read: the component does not outlive it.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityUiComponent
{
    public:

    EUnityUiKind kind;
    CORE::CString typeName;                 /**< the class of the document: "Canvas", "MonoBehaviour", ... */
    CORE::CString scriptName;               /**< MonoBehaviour: the class name of its script when the file tells it, else empty */
    Int64 fileId;                           /**< the file ID of the document, 0 when the entry does not have it */
    const CORE::CDataNode* properties;      /**< the object of the document */

    CUnityUiComponent( void );

    /** Reads an entry of the extras "components"; false for an entry without properties */
    bool Read( const CORE::CDataNode& entry );

    /** m_Enabled of the component, true when it has none */
    bool IsEnabled( void ) const;

    Float32 GetFloat( const char* name, Float32 defaultValue ) const;
    Int32 GetInt( const char* name, Int32 defaultValue ) const;
    bool GetBool( const char* name, bool defaultValue ) const;
    CORE::CString GetString( const char* name ) const;
    CUnityReference GetReference( const char* name ) const;

    /** The member (a mapping or a sequence) of the properties, NULL when it has none */
    const CORE::CDataNode* FindMember( const char* name ) const;

    /** The components of a mapping member ({r: 1, g: 1, b: 1, a: 1}): false when the member is missing */
    bool GetComponents( const char* name, const char* components, Float32* values ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYUICOMPONENT_H ? */

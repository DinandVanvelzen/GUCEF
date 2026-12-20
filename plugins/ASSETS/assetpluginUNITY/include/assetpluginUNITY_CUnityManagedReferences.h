/*
 *  assetpluginUNITY: the managed references of an object of a Unity file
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYMANAGEDREFERENCES_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYMANAGEDREFERENCES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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
 *  The objects that a serialised object of Unity holds by reference ([SerializeReference]): the list "references/RefIds" of
 *  the object, with the class and the data of each. A member that refers to one is a mapping with its number, "rid".
 *  Refers to the nodes of the YAML document, which has to outlive it.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityManagedReferences
{
    public:

    static const Int64 NullId;      /**< the number of no object, -2 */

    explicit CUnityManagedReferences( const CORE::CDataNode& body );

    /** The number that a member refers to: the attribute "rid" of the child 'member'; NullId when there is none */
    static Int64 GetId( const CORE::CDataNode& mapping, const CORE::CString& member );

    /** The number of a reference node itself, an item of a list for example */
    static Int64 GetId( const CORE::CDataNode* reference );

    bool Has( const Int64 id ) const;

    /** The class without its namespace, "Blackboard" */
    CORE::CString GetClassName( const Int64 id ) const;

    CORE::CString GetNamespace( const Int64 id ) const;

    /** "<namespace>.<class>" */
    CORE::CString GetFullClassName( const Int64 id ) const;

    /** The members of the object, GUCEF_NULL when there is no such object */
    const CORE::CDataNode* GetData( const Int64 id ) const;

    /** The numbers of the objects in the order of the file */
    const GUCEF::vector< Int64 >& GetIds( void ) const;

    private:

    typedef GUCEF::map< Int64, const CORE::CDataNode* >     TNodeMap;

    CORE::CString GetTypeMember( const Int64 id, const CORE::CString& member ) const;

    TNodeMap m_objects;
    GUCEF::vector< Int64 > m_ids;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYMANAGEDREFERENCES_H ? */

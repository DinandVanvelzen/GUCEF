/*
 *  assetpluginABC: CAbcObject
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

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCOBJECT_H
#define GUCEF_ASSETPLUGIN_ABC_CABCOBJECT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H
#include "assetpluginABC_CAbcMetaData.h"
#define GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H
#endif /* GUCEF_ASSETPLUGIN_ABC_CABCMETADATA_H ? */

#ifndef GUCEF_ASSETPLUGIN_ABC_MACROS_H
#include "assetpluginABC_macros.h"
#define GUCEF_ASSETPLUGIN_ABC_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_ABC_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace ABC {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One object of the hierarchy of an archive: its name and full path, its parent and children as indices into the object
 *  list of the archive, its meta data (the schema it holds is in there) and the position of the group that holds its
 *  properties and children.
 */
class GUCEF_ASSETPLUGIN_ABC_EXPORT_CPP CAbcObject
{
    public:

    CAbcObject( void );

    ~CAbcObject();

    const CORE::CString& GetName( void ) const;
    void SetName( const CORE::CString& name );

    const CORE::CString& GetFullName( void ) const;
    void SetFullName( const CORE::CString& fullName );

    /** The index of the parent, -1 for the top object */
    Int32 GetParent( void ) const;
    void SetParent( Int32 parent );

    const GUCEF::vector< UInt32 >& GetChildren( void ) const;
    void AddChild( UInt32 child );

    const CAbcMetaData& GetMetaData( void ) const;
    CAbcMetaData& GetMetaData( void );

    UInt64 GetGroup( void ) const;
    void SetGroup( UInt64 group );

    /** The schema of the object, such as "AbcGeom_PolyMesh_v1"; empty for an object without one */
    CORE::CString GetSchema( void ) const;

    /** Whether the schema is of the family ("AbcGeom_PolyMesh" for every version of that schema) */
    bool IsSchema( const char* family ) const;

    private:

    CORE::CString m_name;
    CORE::CString m_fullName;
    Int32 m_parent;
    GUCEF::vector< UInt32 > m_children;
    CAbcMetaData m_metaData;
    UInt64 m_group;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ABC */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_ABC_CABCOBJECT_H ? */

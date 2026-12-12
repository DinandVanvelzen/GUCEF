/*
 *  assetpluginUNREAL: The tagged properties of the exports of packages, read once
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Keeps the tagged properties of exports that were read, by package and export index, so that readers that look at the same
 *  export from several places (a distribution used by many modules, the template of a component, a movie scene track) read it once.
 *  A cache belongs to the packages it was used with: it keeps their addresses as keys, call Clear() before a package is closed
 *  and another one is opened. An export whose properties cannot be read is remembered as failed and is not read again.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealExportPropertyCache
{
    public:

    CUnrealExportPropertyCache( void );

    ~CUnrealExportPropertyCache();

    /**
     *  The properties of the export (the root node holds one child per property, see CUnrealObjectProperties), or NULL when the
     *  index is not an export of the package or its properties cannot be read (GetError() says why). The node stays valid until
     *  Clear() or the destruction of the cache.
     */
    const CORE::CDataNode* Get( CUnrealPackage& package, Int32 exportIndex );

    /** The number of exports that were read from packages (hits of the cache are not counted) */
    UInt32 GetReadCount( void ) const;

    /** The reason of the last failed Get() */
    const CORE::CString& GetError( void ) const;

    void Clear( void );

    private:

    typedef GUCEF::map< CORE::CString, CORE::CDataNode* > TNodeMap;

    CUnrealExportPropertyCache( const CUnrealExportPropertyCache& src );            /**< not implemented */
    CUnrealExportPropertyCache& operator=( const CUnrealExportPropertyCache& src ); /**< not implemented */

    static CORE::CString MakeKey( const CUnrealPackage& package, Int32 exportIndex );

    TNodeMap m_nodes;           /**< a NULL value marks an export that could not be read */
    UInt32 m_readCount;
    CORE::CString m_error;
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTPROPERTYCACHE_H ? */

/*
 *  AssetConverterLib: where the operations on pack projects find projects and services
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

#ifndef ASSETCONVERTERLIB_CIPACKPROJECTHOST_H
#define ASSETCONVERTERLIB_CIPACKPROJECTHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CIPackBuildKeySource;
class CIPackBuildSourceResolver;
class CIPackPublishReceiver;
class CPackProject;

/*-------------------------------------------------------------------------*/

/** What a host gives the operations: the folders projects may be in, the sources, the keys and, in the workbench, the project that is open there. */
class ASSETCONVERTERLIB_PUBLIC_CPP CIPackProjectHost
{
    public:

    CIPackProjectHost( void );

    virtual ~CIPackProjectHost();

    /** The VFS path of a project a caller names; false outside of the allowed folders */
    virtual bool ResolveProjectPath( const CORE::CString& project, CORE::CString& vfsPath, CORE::CString& reason ) = 0;

    virtual void GetProjectFolders( CORE::CString::StringVector& vfsFolders ) const = 0;

    virtual bool GetOutputFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason ) = 0;

    virtual bool GetCacheFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder ) = 0;

    /** The VFS folder of the storage location of an asset store that projects are published to; a host without one says why */
    virtual bool GetPublishFolder( const CORE::CString& projectVfsPath, CORE::CString& vfsFolder, CORE::CString& reason );

    /** The way to an asset store that this program cannot write itself, when there is no folder to publish to; owned by the host, NULL for none */
    virtual CIPackPublishReceiver* GetPublishReceiver( void );

    /** Owned by the host, valid until the operation ends */
    virtual CIPackBuildSourceResolver* GetSourceResolver( const CPackProject& project, const CORE::CString& projectVfsPath ) = 0;

    virtual CIPackBuildKeySource* GetKeySource( void ) = 0;

    /** Whether the caller may have a build use the key. 'isDevelopment' is what the project says about it, which is no proof */
    virtual bool MayUseKey( const CORE::CString& name, bool isDevelopment ) const = 0;

    /** The open project of a workbench before the file */
    virtual bool LoadProject( const CORE::CString& vfsPath, CPackProject& project, CORE::CString& revision, TPackProjectProblemVector& problems ) = 0;

    virtual bool StoreProject( const CORE::CString& vfsPath, const CPackProject& project, const CORE::CString& expectedRevision, const CORE::CString& author, const CORE::CString& description, CORE::CString& revision, TPackProjectProblemVector& problems ) = 0;

    private:

    CIPackProjectHost( const CIPackProjectHost& src );              /**< not implemented */
    CIPackProjectHost& operator=( const CIPackProjectHost& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CIPACKPROJECTHOST_H ? */

/*
 *  AssetConverterLib: finds the sources of items in folders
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H
#define ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H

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

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#include "AssetConverterLib_CPackBuildSourceCandidate.h"
#define ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSOURCECANDIDATE_H ? */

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

class CIPackBuildObserver;
class CPackBuildSource;
class CPackProjectItem;
class CPackProjectLink;
class CPackProjectMount;

/*-------------------------------------------------------------------------*/

/**
 *  Finds sources in mounted folders, also in the mounted copy of a store without its service: originals by path and
 *  digest, intermediates and cooked files by the cache entries and sidecars of the converter. A file outside of a store
 *  is its own original.
 *
 *  A folder is taken as a store when it has "<area>/<source pack>/..." with an "intermediate/<source pack>" beside it; the
 *  areas are "original", "intermediate" and one per cook target. The roots and areas are set before the first use, after
 *  that the calls can come from several threads.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildFolderSourceResolver : public CIPackBuildSourceResolver
{
    public:

    CPackBuildFolderSourceResolver( void );

    virtual ~CPackBuildFolderSourceResolver() GUCEF_VIRTUAL_OVERRIDE;

    /** The VFS folder that a mount of the project stands for; a mount can have several (the locations of a store) */
    void AddRoot( const CPackProjectMount& mount, const CORE::CString& vfsFolder );

    /** The cook target of the files of a cooked area; without it the target comes from the cache entry of the converter */
    void SetAreaTarget( const CORE::CString& area, const CORE::CString& target );

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Trace( const CORE::CString& mount, const CORE::CString& path, bool exactFile, CPackProjectLink& link, CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Resolve( const CPackProjectLink& link, CPackBuildSource& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Fetch( const CPackProjectLink& link, CIPackBuildObserver* observer, CPackBuildSource& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool MakeIntermediate( const CPackProjectLink& link, CIPackBuildObserver* observer, CPackBuildSource& source ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Suggest( const CPackProjectItem& item, UInt32 maxCount, TPackBuildSourceCandidateVector& candidates ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CPackBuildFolderSourceResolver( const CPackBuildFolderSourceResolver& src );              /**< not implemented */
    CPackBuildFolderSourceResolver& operator=( const CPackBuildFolderSourceResolver& src );   /**< not implemented */

    CORE::CDataNode m_roots;    /**< a child "root" per folder: "mount", "folder", "store" */
    CORE::CDataNode m_areas;    /**< cooked area: cook target */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDFOLDERSOURCERESOLVER_H ? */

/*
 *  AssetConverterLib: reads and writes the files of pack projects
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H
#define ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H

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

class CPackProject;

/*-------------------------------------------------------------------------*/

/**
 *  Reads and writes project files of the VFS. Loading checks the format version, refuses members that look like secrets
 *  and validates against CPackProjectSchema. Saving writes a new file beside the old one and replaces it then.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectStorage
{
    public:

    /** 'revision' gets the SHA-256 of the file, which Save() and the operations compare */
    static bool Load( const CORE::CString& vfsPath, CPackProject& project, CORE::CString& revision, TPackProjectProblemVector& problems );

    static bool Parse( const CORE::CString& text, CPackProject& project, TPackProjectProblemVector& problems );

    /** The bytes that Save() writes */
    static CORE::CString ToText( const CPackProject& project );

    /**
     *  False with the code "revision" when the file changed since 'expectedRevision'; an empty 'expectedRevision' makes a new
     *  file and refuses to replace one
     */
    static bool Save( const CORE::CString& vfsPath, const CPackProject& project, const CORE::CString& expectedRevision, CORE::CString& revision, TPackProjectProblemVector& problems );

    /** The place of the first member whose name says that it is a secret */
    static bool FindSecretMember( const CORE::CDataNode& document, CORE::CString& place );

    /** The full path of a folder of the disk, with '/' as separator and without "." and ".." */
    static CORE::CString GetFullDiskPath( const CORE::CString& diskFolder );

    /**
     *  Where the VFS has the folder of a project: "pack-projects/" and the name of the folder. The paths of the VFS are a
     *  part of the keys of conversions, so every program that opens project files of the disk mounts them there.
     */
    static CORE::CString GetFolderMountPoint( const CORE::CString& diskFolder );

    /** Where the VFS has a source folder that is not below the folder of the project */
    static CORE::CString GetSourceMountPoint( const CORE::CString& projectVfsFolder, const CORE::CString& mountName );

    private:

    CPackProjectStorage( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTSTORAGE_H ? */

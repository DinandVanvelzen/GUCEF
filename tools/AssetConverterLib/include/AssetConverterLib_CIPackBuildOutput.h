/*
 *  AssetConverterLib: writes the staged content of an output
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

#ifndef ASSETCONVERTERLIB_CIPACKBUILDOUTPUT_H
#define ASSETCONVERTERLIB_CIPACKBUILDOUTPUT_H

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

class CPackBuildMountDescription;
class CPackBuildOutputRequest;
class CPackBuildOutputResult;

/*-------------------------------------------------------------------------*/

/** Writes staged content in one form, and checks what was written the way an application reads it. */
class ASSETCONVERTERLIB_PUBLIC_CPP CIPackBuildOutput
{
    public:

    CIPackBuildOutput( void );

    virtual ~CIPackBuildOutput();

    virtual CORE::CString GetName( void ) const = 0;

    /** Whether every key that the configuration names is there and is the right one, before any step runs */
    virtual bool CheckKeys( const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems ) = 0;

    /** The file that Write() puts beside an output: the path of the output with ".mount.json" after it */
    static CORE::CString GetMountDescriptionPath( const CORE::CString& outputVfsPath );

    /**
     *  Writes, verifies and renames; a result that does not verify stays beside it with "failed" in its name.
     *  The progress given to the observer counts the files of the output. A cancelled write leaves nothing behind.
     */
    virtual bool Write( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result ) = 0;

    /** Mounts what is there with its mount description and reads every entry against the digests */
    virtual bool Verify( const CPackBuildOutputRequest& request, CPackBuildOutputResult& result ) = 0;

    protected:

    static void AddError( TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& text, const CORE::CString& path = CORE::CString::Empty );

    /** The checks that every output starts with: something to write, a place for it and a way to read it back */
    static bool CheckRequest( const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems );

    /**
     *  Mounts the file or folder at a path of its own with the description, the way an application does, and compares every
     *  entry with the size and the digest of the staged content; an entry that is not in the content is an error too
     */
    static bool CompareMounted( const CPackBuildMountDescription& description, const CORE::CString& vfsPath, const CPackBuildOutputRequest& request, TPackProjectProblemVector& problems );

    /** Mounts it at 'mountPath', which is unique; the archive has that name. The reason of a refusal is that of the VFS */
    static bool Mount( const CPackBuildMountDescription& description, const CORE::CString& vfsPath, CORE::CString& mountPath, CORE::CString& reason );

    static void Unmount( const CORE::CString& mountPath );

    /** The paths of all files of a mount, as they are in the archive */
    static void GetMountedFiles( const CORE::CString& mountPath, CORE::CString::StringVector& paths );

    /**
     *  Moves files or folders to their final names and deletes 'surplus'. What had those names is set aside first and comes
     *  back when a move fails.
     */
    static bool Replace( const CORE::CString::StringVector& from, const CORE::CString::StringVector& to, const CORE::CString::StringVector& surplus, CORE::CString& reason );

    /** Deletes a file or a folder with everything in it; true when it is gone */
    static bool Remove( const CORE::CString& vfsPath );

    private:

    CIPackBuildOutput( const CIPackBuildOutput& src );              /**< not implemented */
    CIPackBuildOutput& operator=( const CIPackBuildOutput& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CIPACKBUILDOUTPUT_H ? */

/*
 *  gucefPATCHER: GUCEF module providing a release distribution and update engine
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

#ifndef GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H
#define GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PATCHER_CCONTENTUPDATEOUTCOME_H
#include "gucefPATCHER_CContentUpdateOutcome.h"
#define GUCEF_PATCHER_CCONTENTUPDATEOUTCOME_H
#endif /* GUCEF_PATCHER_CCONTENTUPDATEOUTCOME_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFS { class CVFS; }
namespace PATCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How the update engine treats one kind of content (notes of the delta packs, section 12.2) that can be updated by a
 *  delta instead of being fetched whole: a pack format is the case that this was made for. gucefPATCHER knows no format;
 *  an application that links a library for one registers an implementation of the kind in a CContentUpdateRegistry,
 *  and hands the registry to the updater (client side) and to the publisher (publisher side).
 *
 *  Paths are VFS paths. An implementation reaches the files through the file system mounts of the VFS
 *  (VFS::CVFS::GetNativePath()) and the file access of its own library; one that cannot (a path in an archive that is
 *  no directory) answers FAILURE_NOT_NATIVE. Every method that a role does not need keeps a default that refuses, as the
 *  file access seam of the pack library does, so an implementation has only the methods of its role.
 *
 *  Versions are strings: the logical version of a file of the kind, as 64 lower case hex digits. Two physical files that
 *  are the same logical version give the same string.
 *
 *  Implementations have to be usable from several threads at once for different files.
 */
class GUCEF_PATCHER_EXPORT_CPP IContentUpdateStrategy
{
    public:

    IContentUpdateStrategy( void );
    virtual ~IContentUpdateStrategy();

    /** The kind that the implementation handles: an identifier, the "kind" of a pack of a release manifest */
    virtual const CORE::CString& GetKind( void ) const = 0;

    /** The logical version of the file at the path. False, with the outcome saying why, when the file is not of the kind */
    virtual bool Identify( VFS::CVFS& vfs, const CORE::CString& vfsPath, CORE::CString& version, CContentUpdateOutcome& outcome );

    /**
     *  Applies the delta file to the installed file and writes the result to the output path, a different file: the
     *  installed file is not changed in any case. The delta has been checked against the digests of the signed
     *  manifest before this is called; the implementation checks what the format carries (its signature, that it fits
     *  the installed version, the result). On a failure nothing is left at the output path.
     */
    virtual bool ApplyDelta( VFS::CVFS& vfs                         ,
                             const CORE::CString& installedVfsPath  ,
                             const CORE::CString& deltaVfsPath      ,
                             const CORE::CString& outputVfsPath     ,
                             CContentUpdateOutcome& outcome         );

    /** Completes or takes back an update of the file that was cut; true with nothing to do when there is nothing to recover */
    virtual bool Recover( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, CContentUpdateOutcome& outcome );

    /**
     *  Publisher side: makes the delta file that turns the base file into the new file. The outcome has the versions of
     *  both and the size of the delta
     */
    virtual bool GenerateDelta( VFS::CVFS& vfs                      ,
                                const CORE::CString& baseVfsPath    ,
                                const CORE::CString& newVfsPath     ,
                                const CORE::CString& deltaVfsPath   ,
                                CContentUpdateOutcome& outcome      );

    /** Whether the installed file wants local maintenance (a compaction); true when the question could be answered */
    virtual bool EvaluateMaintenance( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, bool& wanted, CContentUpdateOutcome& outcome );

    /** The local maintenance, safe against a cut as the update is */
    virtual bool Maintain( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, CContentUpdateOutcome& outcome );

    private:

    IContentUpdateStrategy( const IContentUpdateStrategy& src );                /**< not implemented */
    IContentUpdateStrategy& operator=( const IContentUpdateStrategy& src );     /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_ICONTENTUPDATESTRATEGY_H ? */

/*
 *  vfspluginGIT: GUCEF VFS plugin presenting a Git repository as a VFS archive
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

#ifndef GUCEF_VFSPLUGIN_GIT_CGITBLOCKSOURCE_H
#define GUCEF_VFSPLUGIN_GIT_CGITBLOCKSOURCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VFS_CIVFSBLOCKSOURCE_H
#include "gucefVFS_CIVfsBlockSource.h"
#define GUCEF_VFS_CIVFSBLOCKSOURCE_H
#endif /* GUCEF_VFS_CIVFSBLOCKSOURCE_H ? */

#include "vfspluginGIT_CGitRepository.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VFSPLUGIN {
namespace GIT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The bytes of one blob of a repository: a stream of the repository backend (for the git program a 'git cat-file blob' process) that is read from the start. A read that continues where
 *  the previous one ended (what the block cache does) continues the stream; a read at an earlier offset starts the process
 *  again; a read further on skips what is in between. The content of a blob is never held in memory as a whole. A blob that the
 *  repository has not fetched yet (a partial clone) is fetched by git from the remote as the process starts.
 *
 *  Used by one thread at a time, as the interface says.
 */
class GUCEF_VFSPLUGIN_GIT_EXPORT_CPP CGitBlockSource : public VFS::CIVfsBlockSource
{
    public:

    CGitBlockSource( const CGitRepositoryPtr& repository    ,
                     const CORE::CString& blobId            ,
                     UInt64 size                            ,
                     const TGitShutdownFlagPtr& shutdown    );

    virtual ~CGitBlockSource() GUCEF_VIRTUAL_OVERRIDE;

    virtual VFS::CVfsCallResult FetchRange( UInt64 offset, UInt32 length, void* buffer, UInt32& bytesRead ) GUCEF_VIRTUAL_OVERRIDE;

    /** How often the process had to be started: the first read and every read that went back */
    UInt32 GetStartCount( void ) const;

    private:

    CGitBlockSource( const CGitBlockSource& src );              /**< not implemented */
    CGitBlockSource& operator=( const CGitBlockSource& src );   /**< not implemented */

    bool Restart( VFS::CVfsCallResult& result );
    void Stop( void );
    /** Reads up to 'length' bytes; 0 at the end of the stream, on a failure or a stall */
    UInt32 ReadStream( void* buffer, UInt32 length, VFS::CVfsCallResult& result );

    CGitRepositoryPtr m_repository;
    CORE::CString m_blobId;
    UInt64 m_size;
    TGitShutdownFlagPtr m_shutdown;
    CGitBlobReader* m_reader;
    UInt64 m_position;
    UInt32 m_startCount;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GIT */
}; /* namespace VFSPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VFSPLUGIN_GIT_CGITBLOCKSOURCE_H ? */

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

#ifndef GUCEF_PATCHER_CSOURCETREEWALKER_H
#define GUCEF_PATCHER_CSOURCETREEWALKER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H
#include "gucefPATCHER_CReleasePublisherSettings.h"
#define GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H
#endif /* GUCEF_PATCHER_CRELEASEPUBLISHERSETTINGS_H ? */

#ifndef GUCEF_PATCHER_MACROS_H
#include "gucefPATCHER_macros.h"
#define GUCEF_PATCHER_MACROS_H
#endif /* GUCEF_PATCHER_MACROS_H ? */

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
 *  Lists the files of a source tree of the VFS for the publisher, with a policy for the symbolic links in it
 *  (CReleasePublisherSettings::TSymlinkPolicy). The tree is read through the VFS; a link is recognised on the native
 *  path of the VFS path of a file system mount (CORE::IsSymbolicLink), so a mount that is no directory of the file system
 *  has no links.
 *
 *  A link to a file is listed as a file: its content is that of its target. A link to a directory is followed by this
 *  class itself and not by the mount (the file system archive does not enter links to directories unless it is told
 *  to), so the result does not depend on that setting: the files below the link are listed with the path they have
 *  through the link, as a copy of the tree. A link is followed only while that cannot go around in a circle: a link
 *  whose target is the directory that holds it or one of its parents is a cycle, found by the resolved paths (links
 *  resolved with CORE::ReadLink), and never entered; links in links are followed to the depth of the settings.
 *
 *  What is not listed is named, with the reason, in the skipped entries: links under the policy skip, a link that leads
 *  nowhere, a cycle, a link beyond the depth, and what the file system lists as neither a file nor a directory (a
 *  device, a pipe, a socket). Under the policy error every link is an error naming its path, and the listing fails.
 *  A link that leads nowhere is a warning under copy and skip, and an error under error.
 */
class GUCEF_PATCHER_EXPORT_CPP CSourceTreeWalker
{
    public:

    enum TSkipKind
    {
        SKIP_FILE_LINK = 0      ,   /**< a link to a file, left out by the policy skip */
        SKIP_DIRECTORY_LINK     ,   /**< a link to a directory, left out by the policy skip */
        SKIP_BROKEN_LINK        ,   /**< a link whose target is not there */
        SKIP_LINK_CYCLE         ,   /**< a link to a directory that holds it or to one of its parents */
        SKIP_LINK_TOO_DEEP      ,   /**< a link in more links than the settings allow */
        SKIP_SPECIAL_FILE           /**< neither a file nor a directory nor a link: a device, a pipe or a socket */
    };

    struct GUCEF_PATCHER_EXPORT_CPP SSkipped
    {
        CORE::CString path;                 /**< relative to the source, '/' separated */
        TSkipKind kind;
        CORE::CString detail;               /**< where the link leads, or why */

        SSkipped( void );
        SSkipped( const CORE::CString& path, TSkipKind kind, const CORE::CString& detail );
    };
    typedef GUCEF::vector< SSkipped > TSkippedVector;

    struct GUCEF_PATCHER_EXPORT_CPP SListing
    {
        CORE::CString::StringVector files;  /**< relative paths, '/' separated, in no particular order */
        TSkippedVector skipped;
        CORE::CString::StringVector errors;
        CORE::CString::StringVector warnings;
        UInt32 linkedFiles;                 /**< listed files that are links to files */
        UInt32 linkedDirectories;           /**< directory links that were followed */

        SListing( void );
    };

    static const char* SkipKindToString( TSkipKind kind );

    /**
     *  Lists the files below a directory of the VFS (all of them, including those of the reserved directory: the caller
     *  selects)
     *
     *  @return false when the tree cannot be listed or the policy is error and a link was found; the listing then
     *          holds the errors
     */
    static bool List( VFS::CVFS& vfs                                                    ,
                      const CORE::CString& sourceVfsPath                                ,
                      CReleasePublisherSettings::TSymlinkPolicy policy                  ,
                      UInt32 maxLinkDepth                                               ,
                      SListing& listing                                                 );

    /**
     *  The path with every link in it resolved, as realpath() gives it (links read with CORE::ReadLink, '.' and '..'
     *  segments resolved, at most 40 links on the way). '/' separated. False when a link loops or cannot be read
     */
    static bool ResolveLinks( const CORE::CString& nativePath, CORE::CString& resolvedPath );

    private:

    CSourceTreeWalker( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PATCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PATCHER_CSOURCETREEWALKER_H ? */

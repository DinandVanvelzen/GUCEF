/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPLIBRARY_H
#define GUCEF_ANIMATION_CANIMATIONCLIPLIBRARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPLIBRARYENTRY_H
#include "gucefANIMATION_CAnimationClipLibraryEntry.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPLIBRARYENTRY_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPLIBRARYENTRY_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONCLIPTAGNODE_H
#include "gucefANIMATION_CAnimationClipTagNode.h"
#define GUCEF_ANIMATION_CANIMATIONCLIPTAGNODE_H
#endif /* GUCEF_ANIMATION_CANIMATIONCLIPTAGNODE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H
#include "gucefANIMATION_CAnimationTagVocabulary.h"
#define GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H
#endif /* GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An index of the binary clips (.gucanim) at and below one or more VFS folders: what each clip
 *  is, read without its keys (CGucAnimBinaryCodec::ReadClipInfo()), a tag tree and queries. It knows nothing of the
 *  asset store: an application mounts the store, or a folder of its own, into the VFS and adds it as a root. Clips in
 *  the JSON form are not indexed.
 *
 *  Roots and the paths of the clips are kept '/' separated without a leading or trailing '/'.
 *
 *  The index changes only by Rescan(), which reads on the calling thread; a file whose size and modification time are
 *  as they were is not read again. Entries are shared and immutable: what a query handed out stays valid.
 *
 *  Thread-safe; one rescan runs at a time and queries are answered from the index of the last one meanwhile.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationClipLibrary
{
    public:

    typedef CORE::CString::StringVector TStringVector;
    typedef GUCEF::vector< TAnimationClipLibraryEntryPtr > TEntryVector;
    typedef GUCEF::vector< CAnimationClipTagNode > TTagNodeVector;

    /** The filters of a query, combined with '|'; every one that is set has to hold */
    enum EQueryFlag
    {
        QUERYFLAG_LOOPING = 0x01            ,
        QUERYFLAG_NOT_LOOPING = 0x02        ,
        QUERYFLAG_ROOT_MOTION = 0x04        ,
        QUERYFLAG_NO_ROOT_MOTION = 0x08     ,
        QUERYFLAG_ADDITIVE = 0x10           ,
        QUERYFLAG_NOT_ADDITIVE = 0x20       ,
        QUERYFLAG_ROLE_SPACE = 0x40         ,
        QUERYFLAG_SKELETON_SPACE = 0x80
    };

    explicit CAnimationClipLibrary( bool useBuiltInVocabularies = true );

    ~CAnimationClipLibrary();

    /** Adds a VFS folder; its clips come with the next Rescan(). False for an empty path or one that is a root already */
    bool AddRoot( const CORE::CString& vfsPath );

    /** Takes out the root and the clips found under it */
    bool RemoveRoot( const CORE::CString& vfsPath );

    void ObtainRoots( TStringVector& vfsPaths ) const;

    /** Takes out every root and clip; the vocabularies stay */
    void Clear( void );

    /**
     *  Brings the index up to date with the folders. A file that cannot be read is reported and left out; a root that
     *  cannot be listed is reported and keeps the clips it had, so a mount that is away for a moment loses nothing.
     *
     *  @param problems     receives a line per file or root that failed
     *  @param filesRead    receives the number of files that were read (new, changed, or all of them)
     *  @param readAll      reads every file again, also those that look unchanged
     *  @return             true when nothing failed
     */
    bool Rescan( TStringVector* problems = GUCEF_NULL, UInt32* filesRead = GUCEF_NULL, bool readAll = false );

    UInt32 GetClipCount( void ) const;

    bool TryGetClip( const CORE::CString& vfsPath, TAnimationClipLibraryEntryPtr& entry ) const;

    /**
     *  The clips that pass every filter, sorted by path
     *
     *  @param profileId    the rig profile of role space clips; empty for any clip
     *  @param tagPrefix    a tag the clip has, or one below which one of its tags is; with a profile it may be given
     *                      without the profile segment. Empty for any
     *  @param flags        EQueryFlag
     *  @param text         words that each occur, whatever the case, in the name, the path below the root, a tag or the source
     */
    void Query( const CORE::CString& profileId, const CORE::CString& tagPrefix, UInt32 flags, const CORE::CString& text, TEntryVector& out ) const;

    /** The rig profiles that clips of the index have, sorted */
    void ObtainProfileIds( TStringVector& profileIds ) const;

    /**
     *  The tags of the clips of a profile (of every clip without one) and of its vocabulary, with their counts, a node
     *  ahead of those below it
     */
    void GetTagTree( const CORE::CString& profileId, TTagNodeVector& nodes ) const;

    /** Adds a vocabulary or replaces the one of its profile; false for one without a profile */
    bool SetTagVocabulary( const CAnimationTagVocabulary& vocabulary );

    bool TryGetTagVocabulary( const CORE::CString& profileId, CAnimationTagVocabulary& vocabulary ) const;

    /** Sets every vocabulary of the *.tags.json files in a VFS folder; false when the folder cannot be listed or a file failed */
    bool LoadTagVocabulariesFromVfsPath( const CORE::CString& vfsPath, TStringVector* problems = GUCEF_NULL );

    private:

    CAnimationClipLibrary( const CAnimationClipLibrary& src );              /**< not implemented */
    CAnimationClipLibrary& operator=( const CAnimationClipLibrary& src );   /**< not implemented */

    private:

    typedef GUCEF::map< CORE::CString, TAnimationClipLibraryEntryPtr > TEntryMap;
    typedef GUCEF::map< CORE::CString, CAnimationTagVocabulary > TVocabularyMap;

    mutable MT::CMutex m_lock;
    MT::CMutex m_scanLock;
    TStringVector m_roots;
    TEntryMap m_entries;
    TVocabularyMap m_vocabularies;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONCLIPLIBRARY_H ? */

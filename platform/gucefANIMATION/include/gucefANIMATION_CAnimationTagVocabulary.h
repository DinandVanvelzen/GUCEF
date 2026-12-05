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

#ifndef GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H
#define GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  The canonical tag tree of a rig profile: tag paths such as
 *  "humanoid/locomotion/run" whose first segment is the profile id, each with the other words that mean it ("jog",
 *  "running"). A library browser filters by it, and names derived from files and takes are brought to its spelling.
 *  Tags of clips are not limited to it.
 *
 *  Paths are compared in their normal form: lower case, the words of a segment joined by '-', no empty segments. The
 *  functions that take a path accept it with or without the leading profile id.
 *
 *  As a document (.tags.json): format "tagvocabulary", version 1, "profile", and "tags", an object with per path below
 *  the profile the list of its aliases.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CAnimationTagVocabulary : public CORE::CIDataNodeSerializable
{
    public:

    typedef CORE::CString::StringVector TStringVector;
    typedef GUCEF::map< CORE::CString, TStringVector > TTagMap;

    static const char* const FormatName;        /**< "tagvocabulary" */
    static const UInt32 FormatVersion = 1;

    CAnimationTagVocabulary( void );

    explicit CAnimationTagVocabulary( const CORE::CString& profileId );

    virtual ~CAnimationTagVocabulary() GUCEF_VIRTUAL_OVERRIDE;

    /** No profile and no tags */
    void Clear( void );

    /** Sets the profile the tags are of; takes out the tags that are there */
    void SetProfileId( const CORE::CString& profileId );

    const CORE::CString& GetProfileId( void ) const;

    /** Adds the tag and the nodes above it, or the aliases to a tag that is there. False without a profile or for an empty path */
    bool AddTag( const CORE::CString& tagPath, const TStringVector& aliases );

    bool AddTag( const CORE::CString& tagPath );

    UInt32 GetTagCount( void ) const;

    bool Contains( const CORE::CString& tagPath ) const;

    /** The full paths of the tags, a tag ahead of those below it */
    void ObtainTags( TStringVector& tagPaths ) const;

    bool TryGetAliases( const CORE::CString& tagPath, TStringVector& aliases ) const;

    /**
     *  The tag of the vocabulary that the path names: the path itself, or the one it names when segments are taken as
     *  aliases ("Humanoid/Locomotion/Jog" gives "humanoid/locomotion/run"). False when there is none; 'canonical' is
     *  then the normal form of the path as it was given
     */
    bool Canonicalize( const CORE::CString& tagPath, CORE::CString& canonical ) const;

    /**
     *  The tags that a name of a file or a take speaks of ("Armature|Dodge_Roll_Back" gives
     *  "humanoid/combat/dodge-roll"): those whose last segment or an alias occurs in the words of the name. Where the
     *  words of two matches overlap the longer match wins, and a tag is left out when one below it matched. Sorted
     */
    void SuggestTags( const CORE::CString& name, TStringVector& tagPaths ) const;

    /** The normal form of a tag path */
    static CORE::CString NormalizeTagPath( const CORE::CString& tagPath );

    /** The words of a name in lower case: split at everything that is not a letter or digit, at a change to upper case and around digits */
    static void SplitWords( const CORE::CString& name, TStringVector& words );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The normal form with the profile as its first segment */
    CORE::CString MakeFullPath( const CORE::CString& tagPath ) const;

    private:

    CORE::CString m_profileId;
    TTagMap m_tags;             /**< full path to the aliases; the profile itself is no entry */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CANIMATIONTAGVOCABULARY_H ? */

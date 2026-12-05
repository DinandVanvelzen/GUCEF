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

#ifndef GUCEF_ANIMATION_CRIGSYNONYMTABLE_H
#define GUCEF_ANIMATION_CRIGSYNONYMTABLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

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
 *  The generic body words, independent of naming families: which words mean the same ("thigh", "up leg", "upper
 *  leg"), which words say nothing ("jnt"), which words stop a partial match ("twist", "ik") and which numbered names
 *  count through a series of roles ("spine_01", "spine_02" to Spine, Chest).
 *
 *  Words are lower case. A synonym of several words is stored without the blanks.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigSynonymTable : public CORE::CIDataNodeSerializable
{
    public:

    typedef CORE::CString::StringVector TStringVector;
    typedef GUCEF::map< CORE::CString, TStringVector > TStringListMap;

    /** The value of the format member of the DataNode form (.rigsynonyms.json) */
    static const char* const FormatName;

    static const UInt32 FormatVersion = 1;

    CORE::CString id;

    CRigSynonymTable( void );

    CRigSynonymTable( const CRigSynonymTable& src );

    virtual ~CRigSynonymTable() GUCEF_VIRTUAL_OVERRIDE;

    CRigSynonymTable& operator=( const CRigSynonymTable& src );

    /** Adds synonyms of a word; 'synonyms' holds them separated by '|'. The word is a synonym of itself */
    void AddSynonyms( const CORE::CString& word, const CORE::CString& synonyms );

    /** Words separated by '|' that carry no meaning in a bone name */
    void AddNoiseWords( const CORE::CString& words );

    /** Words separated by '|' that make a name something else than the role the rest of it names */
    void AddExclusionWords( const CORE::CString& words );

    /** A series: names with the words 'base' and rising numbers take the roles in order. The role names are words separated by blanks, the roles separated by '|' */
    void AddSeries( const CORE::CString& base, const CORE::CString& roles );

    /**
     *  The meaning of the words of a name: noise words removed, every longest run of words that is a synonym replaced
     *  by its word, the result sorted, so the order of the words does not matter
     */
    void Canonicalize( const TStringVector& words, TStringVector& canonical ) const;

    /** The canonical words joined by blanks */
    CORE::CString GetKey( const TStringVector& words ) const;

    static CORE::CString JoinWords( const TStringVector& words );

    bool IsExclusionWord( const CORE::CString& word ) const;

    /** The keys of the roles of the series of names with the key 'baseKey'; false when there is none */
    bool FindSeries( const CORE::CString& baseKey, TStringVector& roleKeys ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /** Invalid data fails and leaves this table unchanged */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< CORE::CString, CORE::CString > TStringToStringMap;
    typedef GUCEF::set< CORE::CString > TStringSet;

    void AddSynonym( const CORE::CString& word, const CORE::CString& synonym );

    CORE::CString GetKeyOfText( const CORE::CString& text ) const;

    private:

    TStringListMap m_synonymsOfWord;
    TStringToStringMap m_wordOfSynonym;
    TStringVector m_noise;
    TStringVector m_exclusions;
    TStringSet m_noiseSet;
    TStringSet m_exclusionSet;
    TStringListMap m_series;
};

/*-------------------------------------------------------------------------*/

/** A shared, immutable synonym table */
typedef CORE::CTSharedPtr< const CRigSynonymTable, MT::CMutex > TRigSynonymTablePtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGSYNONYMTABLE_H ? */

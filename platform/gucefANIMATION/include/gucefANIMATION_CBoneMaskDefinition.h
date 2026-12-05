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

#ifndef GUCEF_ANIMATION_CBONEMASKDEFINITION_H
#define GUCEF_ANIMATION_CBONEMASKDEFINITION_H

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
 *  A mask by names: roles or bones with a weight each, optionally with their subtrees. It becomes a CBoneMask of one
 *  skeleton with CBoneMaskBuilder. Entries apply in order, a later one overrides an earlier one on the bones both name.
 *  Bones that no entry names have the weight 0.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CBoneMaskDefinition : public CORE::CIDataNodeSerializable
{
    public:

    struct SEntry
    {
        CORE::CString role;     /**< a role of a rig profile; exactly one of role and bone is set */
        CORE::CString bone;     /**< a bone name */
        Float32 weight;         /**< in [0, 1] */
        bool subtree;           /**< the descendants too */
        UInt32 falloff;         /**< bones over which the weight fades in down the subtree or chain */

        SEntry( void ) : role(), bone(), weight( 1.0f ), subtree( false ), falloff( 0 ) {}
    };
    typedef GUCEF::vector< SEntry > TEntryVector;

    /** The value of the format member of the stand-alone DataNode form (.bonemask.json) */
    static const char* const FormatName;

    static const UInt32 FormatVersion = 1;

    CORE::CString id;
    CORE::CString profileId;    /**< when set, roles are looked up in the mapping bindings of this profile only */
    TEntryVector include;

    CBoneMaskDefinition( void );

    CBoneMaskDefinition( const CBoneMaskDefinition& src );

    virtual ~CBoneMaskDefinition() GUCEF_VIRTUAL_OVERRIDE;

    CBoneMaskDefinition& operator=( const CBoneMaskDefinition& src );

    void AddRole( const CORE::CString& role, Float32 weight = 1.0f, bool subtree = false, UInt32 falloff = 0 );

    void AddBone( const CORE::CString& bone, Float32 weight = 1.0f, bool subtree = false, UInt32 falloff = 0 );

    /** Every entry names exactly one role or bone and has a weight in [0, 1] */
    bool Validate( CORE::CString& problem ) const;

    /** Writes the array "include" only, the form used inside a rig profile */
    bool SerializeEntries( CORE::CDataNode& node ) const;

    /** Reads the array "include". False, leaving this definition unchanged, for malformed entries */
    bool DeserializeEntries( const CORE::CDataNode& node );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

/** A shared, immutable mask definition */
typedef CORE::CTSharedPtr< const CBoneMaskDefinition, MT::CMutex > TBoneMaskDefinitionPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CBONEMASKDEFINITION_H ? */

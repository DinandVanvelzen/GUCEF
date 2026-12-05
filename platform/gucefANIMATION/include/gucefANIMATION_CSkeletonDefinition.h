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

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H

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

#ifndef GUCEF_MATH_MATRICES_H
#include "gucefMATH_matrices.h"
#define GUCEF_MATH_MATRICES_H
#endif /* GUCEF_MATH_MATRICES_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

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

class CSkeletonDefinitionBuilder;
class CPose;

/*-------------------------------------------------------------------------*/

/**
 *  The bones of a skeleton with their bind transforms, stored parent-first: the parent of a bone always has a lower
 *  index than the bone itself. Several roots are allowed (props attached to a character skeleton). Bone names are
 *  unique.
 *
 *  A definition is made with CSkeletonDefinitionBuilder, or read from a DataNode tree, and does not change after that;
 *  it can be shared between threads through TSkeletonDefinitionPtr.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSkeletonDefinition : public CORE::CIDataNodeSerializable
{
    public:

    struct SBone
    {
        CORE::CString name;
        Int32 parent;                              /**< -1 for a root; always < own index */
        MATH::TFloat32Transform3D bindLocal;       /**< relative to the parent bone */
        MATH::TFloat32Matrix4D inverseBind;        /**< model space to bone space at bind */
        CORE::CString roleHint;                    /**< importer-supplied role (Unity avatar, Godot bone map), may be empty */

        SBone( void ) : name(), parent( -1 ), bindLocal(), inverseBind(), roleHint() {}
    };
    typedef GUCEF::vector< SBone > TBoneVector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** The value of the format member of the DataNode form */
    static const char* const FormatName;

    /** The version of the DataNode form that is written, and the highest that is read */
    static const UInt32 FormatVersion = 1;

    CSkeletonDefinition( void );

    CSkeletonDefinition( const CSkeletonDefinition& src );

    virtual ~CSkeletonDefinition() GUCEF_VIRTUAL_OVERRIDE;

    CSkeletonDefinition& operator=( const CSkeletonDefinition& src );

    UInt32 GetBoneCount( void ) const;

    /** 'index' must be below GetBoneCount() */
    const SBone& GetBone( UInt32 index ) const;

    /** The index of the bone with this name, -1 when there is none. A map lookup, not for the hot path */
    Int32 FindBone( const CORE::CString& name ) const;

    /** The parent index of every bone, contiguous. NULL for a skeleton without bones */
    const Int32* GetParentArray( void ) const;

    /** Stable id, for example the VFS path of the source */
    const CORE::CString& GetId( void ) const;

    /** A hash over the bone names, parents and bind transforms; the same in every build and on every platform */
    UInt64 GetContentHash( void ) const;

    /** 'out' receives the bone and all its descendants in ascending order; it is empty for an index out of range */
    void GetSubtree( UInt32 bone, TUInt32Vector& out ) const;

    /**
     *  Writes the bind transforms (bindLocal) of all bones into 'pose' and clears its flags. The pose is resized when
     *  its bone count differs (that allocates); with the right bone count the call is realtime-safe.
     */
    void GetBindPose( CPose& pose ) const;

    /**
     *  Writes the format, version, id and the array bones, each with name, parent, position, rotation, scale,
     *  inverseBind and, when it has one, roleHint
     */
    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Reads the form Serialize() writes. Bones may be in any order (parent indices refer to the order in the data);
     *  a bone without inverseBind gets it computed from the bind pose. Invalid data fails and leaves this definition
     *  unchanged.
     */
    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:
    friend class CSkeletonDefinitionBuilder;

    typedef GUCEF::map< CORE::CString, UInt32 > TNameToIndexMap;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    /** Takes over 'parentFirstBones' (it is left empty) and derives the parent array, name map and content hash */
    void Assign( TBoneVector& parentFirstBones, const CORE::CString& id );

    private:

    TBoneVector m_bones;
    TInt32Vector m_parents;
    TNameToIndexMap m_nameToIndex;
    CORE::CString m_id;
    UInt64 m_contentHash;
};

/*-------------------------------------------------------------------------*/

/** A shared, immutable skeleton definition */
typedef CORE::CTSharedPtr< const CSkeletonDefinition, MT::CMutex > TSkeletonDefinitionPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */
